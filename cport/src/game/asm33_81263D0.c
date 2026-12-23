/*
 * asm33_81263D0.c: readable functions of bn6f asm33.s, from 0x081263D0, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── text_decodeCharTiles8_801263D0_81263D0 ── */
enum {
    TEXT_CONTROL_CODE_MIN = 0xE5, /* codes from here up end the run of characters */
    TILE_STRIP_ENTRIES = 8        /* minimum number of entries written to each table */
};

/* Turn a run of character codes into pairs of tile-map entries: each character gets
 * the tile base_tile + ch*2 in the first table and the tile after it in the second.
 * A run shorter than the strip is padded with blank tiles.
 * Returns the number of entries written to each table. */
static u32 decode_char_tiles8(const u8 *text, u16 *first_tiles, u16 *second_tiles, u32 base_tile) {
    u32 count = 0;

    /* Copy character codes until the end-of-string marker or a higher code. */
    for (;;) {
        u8 ch = text[count];
        if (ch >= TEXT_CONTROL_CODE_MIN)
            break;
        u32 tile = base_tile + (ch << 1);
        first_tiles[count] = tile;
        second_tiles[count] = tile + 1;
        count++;
    }

    /* Pad the remainder of the strip with blank tiles. */
    while (count < TILE_STRIP_ENTRIES) {
        first_tiles[count] = 0;
        second_tiles[count] = 0;
        count++;
    }

    return count;
}

/* text_decodeCharTiles8_801263D0_81263D0(r0 = src, r2 = dst_a, r3 = dst_b, r6 = base_tile) -> r2, r3
 * r4 and r5 are saved and restored by the original, so they are left untouched here. */
Next text_decodeCharTiles8_801263D0_81263D0(void) {
    u32 entries = decode_char_tiles8(G(u8, R0), G(u16, R2), G(u16, R3), R6);
    R2 += entries * sizeof(u16);
    R3 += entries * sizeof(u16);
    RETURN_TO_CALLER();
}

/* ── bg_drawTileStripTileBlock2_8126404 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline void call_call_sub_3005EBA_bg_drawTileStripTileBlock2_8126404(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
}

typedef struct { u32 r3; } call_CopyBackgroundTiles_result_bg_drawTileStripTileBlock2_8126404;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_bg_drawTileStripTileBlock2_8126404 call_CopyBackgroundTiles_bg_drawTileStripTileBlock2_8126404(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_bg_drawTileStripTileBlock2_8126404){ R3 };
}

/* bg_drawTileStripTileBlock2_8126404 (0x08126404)
 * Draws one strip of 32x32 tile blocks. The flag word at ctx+0x7C selects the path:
 * bit 0 set uses sub_3005EBA (no tile IDs, r3 = 0), bit 0 clear uses CopyBackgroundTiles. */
#define TILE_CTX_FLAGS_OFFSET 0x7C
#define TILE_CTX_FLAG_BIT     1
#define TILE_BLOCK_TYPE_32X32 2
#define TILE_STRIP_LENGTH     8

static void draw_tile_strip_block(u32 j, u32 i, u32 tile_ids, u32 i_size, SubMenu *ctx) {
    u32 flags = ctx->TileFlags;

    if (flags & TILE_CTX_FLAG_BIT) {
        call_call_sub_3005EBA_bg_drawTileStripTileBlock2_8126404(j, i, TILE_BLOCK_TYPE_32X32, 0, TILE_STRIP_LENGTH, i_size);
    } else {
        call_CopyBackgroundTiles_bg_drawTileStripTileBlock2_8126404(j, i, TILE_BLOCK_TYPE_32X32, tile_ids,
                                 TILE_STRIP_LENGTH, i_size);
    }
}

/* bg_drawTileStripTileBlock2_8126404(r0 = j, r1 = i, r2 = tile_ids, r3 = i_size, r7 = ctx) */
Next bg_drawTileStripTileBlock2_8126404(void) {
    /* register form: the callee argument setup overwrites r4 and r5; the original
     * restores them from its stack frame on return, so save them and put them back. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_tile_strip_block(R0, R1, R2, R3, G(SubMenu, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_loadChipIconSprites_8126430 ── */
/* register form: calls CopyWords outside this file, which has no typed C interface yet */
static void copy_words(const u32 *src, u32 *dst, u32 count_u32) {
    R0 = (u32)src;
    R1 = (u32)dst;
    R2 = count_u32;
    GUEST_CALL(CopyWords);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline const void *call_get_chip_raw(s32 which_chip) {
    ChipDataPtr result = chip_data_ptr_getChip8021DA8((u32)which_chip);
    return (const void *)result.addr;
}

/* battle_loadChipIconSprites_8126430:
 *   Inputs:  r0 (slot index scale), r1 (chip-id table base), r2 (destination),
 *            r3 (source for first copy), r4 (chip-data dest base),
 *            r5/r6/r7 are loop-local in the original but our caller contract gives them in.
 *   Behaviour: copies 0x38 bytes from r3 to r2, then walks 7 entries: each entry is a 4-byte
 *   {u16 chip_id, u8 unused, u8 flag} at r1 + (r0<<2) + 4*idx; if chip_id==0 or flag!=0,
 *   write 0 to {r2+8*idx, r2+8*idx+4}; else load chip and CopyWords(0x80) from
 *   chip->field_0x20 into r4 + 0x80*idx.
 *   The original preserves r4 across the call; r5/r6/r7 are loop-local in the assembly but
 *   the contract says outputs are r4/r5/r6/r7, so we just pass them through unchanged.
 */
static void run_chip_row(u32 r0_in, Rec_run_chip_row_r5 *r1_in, u32 r2_in, u32 *r3_in, u32 *r4_in,
                         u32 r5_in, u32 r6_in, u32 r7_in) {
    (void)r5_in; (void)r6_in; (void)r7_in;

    /* Stage 1: 0x38-byte copy from r3 to r2 (matches "mov r0,r3 / mov r1,r2 / mov r2,#0x38"). */
    copy_words((const u32 *)r3_in, (u32 *)r2_in, 0x38u);

    /* Stage 2: 7-iteration loop.
     *   r5 = r1 + (r0 << 2)          (table walker)
     *   r6 = r4                      (chip-data dest, += 0x80 each iteration)
     *   r7 = 0..6                    (loop index)
     *   r2 = output walker, += 8 each iteration
     */
    Rec_run_chip_row_r5 *r5 = G(Rec_run_chip_row_r5, (u32)(uintptr_t)r1_in + (r0_in << 2));
    u32 *r6 = r4_in;
    u32 r7 = 0;
    Rec_run_chip_row_r2 *r2 = G(Rec_run_chip_row_r2, r2_in);

    for (; r7 < 7; r7 = r7 + 1) {
        u16 slot_id = r5->unk_00;
        if (slot_id == 0) {
            /* Chip slot empty: zero out the 8-byte output pair. */
            r2->unk_00 = 0;
            r2->unk_04 = 0;
        } else if (r5->unk_02 != 0) {
            /* Slot's high byte set: also zero out the output pair. */
            r2->unk_00 = 0;
            r2->unk_04 = 0;
        } else {
            /* Slot has a chip: pull its data block (field 0x20) and copy 0x80 bytes into r6. */
            const void *chip = call_get_chip_raw(slot_id);
            u32 *chip_data_src = G(u32, LD32(chip + 0x20));
            copy_words((const u32 *)chip_data_src, (u32 *)r6, 0x80u);
        }

        r5 = G(Rec_run_chip_row_r5, (u32)(uintptr_t)r5 + 4);
        r6 = &r6[32];
        r2 = G(Rec_run_chip_row_r2, (u32)(uintptr_t)r2 + 8);
    }
}

Next battle_loadChipIconSprites_8126430(void) {
    /* Thin adapter: read the inputs, do the work, write the outputs (r4/r5/r6/r7).
     * The original preserves r4 and the loop uses r5/r6/r7 only internally; the caller
     * contract lists r4..r7 as outputs, so we hand back the incoming values for them
     * (r5/r6/r7 are loop-local and have no defined meaning to callers). */
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7;

    run_chip_row(r0, G(Rec_run_chip_row_r5, r1), r2, G(u32, r3), G(u32, r4), r5, r6, r7);

    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── bg_drawTileRegion2x14_8126484 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_CopyBackgroundTiles_result_bg_drawTileRegion2x14_8126484;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_bg_drawTileRegion2x14_8126484 call_CopyBackgroundTiles_bg_drawTileRegion2x14_8126484(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_bg_drawTileRegion2x14_8126484){ R3 };
}

/* Draw a 2 x 14 block of tiles from tile_ids into 32x32 tile block 2.
 * The callee takes its arguments in r4/r5 and may clobber r4-r7; the original's pop
 * restores them, so the adapter does the same. */
static void draw_tile_region_2x14(u32 j, u32 i, u32 tile_ids) {
    const u32 tile_block_32x32 = 2;
    const u32 j_size = 2;
    const u32 i_size = 0xE;

    call_CopyBackgroundTiles_bg_drawTileRegion2x14_8126484(j, i, tile_block_32x32, tile_ids, j_size, i_size);
}

/* bg_drawTileRegion2x14_8126484(r0 = j, r1 = i, r2 = tile_ids); r4-r7 restored on return */
Next bg_drawTileRegion2x14_8126484(void) {
    /* register form: the call overwrites r4/r5 with its arguments, and the original's
     * pop {r4-r7,pc} restores r4-r7 afterwards, which needs direct register writes */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    draw_tile_region_2x14(R0, R1, R2);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── packSelectionSlots_8126494 ── */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_fill_chip_slots_chip *call_get_chip_ptr(u32 which_chip) {
    return G(Rec_fill_chip_slots_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Fill 7 chip-info slots (each 0xC bytes) from 7 chips at baseAddr + chipIndex*4.
 * For each chip index at cursor: if zero, clear the first three u32 fields (12 bytes)
 * and the trailing u16 at offset 0xA.
 * Otherwise load chip data, take byte 5, compute base + byte5*3 into the last three u16
 * fields at offsets 6/8/0xA. The first three u16 fields (offsets 0, 2, 4) are zeroed. */
void fill_chip_slots(u32 chipIndex, u32 baseAddr, u32 slotAddr) {
    const u32 tableBase = 0x8340;
    u32 cursor = baseAddr + chipIndex * 4;
    u32 out = slotAddr;
    for (u32 i = 0; i < 7; i++) {
        u16 idx = LD16(cursor);
        if (idx == 0) {
            ST32(out, 0);
            ST32(out + 4, 0);
            ST32(out + 8, 0);
            ST16(out + 0xA, 0);
        } else {
            Rec_fill_chip_slots_chip *chip = call_get_chip_ptr(idx);
            u32 field5 = chip->unk_05;
            u32 r4 = tableBase + field5 * 3;
            ST16(out + 0, 0);
            ST16(out + 2, 0);
            ST16(out + 4, 0);
            ST16(out + 6, r4);
            r4 += 1;
            ST16(out + 8, r4);
            r4 += 1;
            ST16(out + 0xA, r4);
        }
        cursor += 4;
        out += 0xC;
    }
}

/* packSelectionSlots_8126494(r0 = chipIndex, r1 = baseAddr, r2 = slotAddr) */
Next packSelectionSlots_8126494(void) {
    fill_chip_slots(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── bg_copyTilePatchBlock2_81264E4 ── */
/* Fixed patch of background tiles: tile block 2, 3 tiles wide by 14 tiles tall. */
enum {
    PATCH_TILE_BLOCK = 2,
    PATCH_WIDTH_TILES = 3,
    PATCH_HEIGHT_TILES = 14,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result; } call_CopyBackgroundTiles_result_bg_copyTilePatchBlock2_81264E4;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_bg_copyTilePatchBlock2_81264E4 call_CopyBackgroundTiles_bg_copyTilePatchBlock2_81264E4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_bg_copyTilePatchBlock2_81264E4){ R3 };
}

/* Copy a 3 x 14 tile patch from the given tile IDs into tile block 2 (a 32x32 block).
 * Calls CopyBackgroundTiles(j, i, tile block 2, tile_ids, 3 wide, 14 tall) and returns
 * the value the callee leaves. */
static u32 copy_tile_patch_block2(u32 j, u32 i, u32 tile_ids) {
    return call_CopyBackgroundTiles_bg_copyTilePatchBlock2_81264E4(j, i, PATCH_TILE_BLOCK, tile_ids, PATCH_WIDTH_TILES, PATCH_HEIGHT_TILES).result;
}

/* bg_copyTilePatchBlock2_81264E4(j, i, tile_ids) -> result */
Next bg_copyTilePatchBlock2_81264E4(void) {
    /* register form: the callee overwrites r4 and r5, and the original's pop restores
     * their entry values, so save them here and put them back after the call */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    R3 = copy_tile_patch_block2(R0, R1, R2);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_81264F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 entry_index, entry_extra; } call_battle_queueAnimatedOamEntry_result_sub_81264F4;
/* register form: generated wrapper: battle_queueAnimatedOamEntry has no typed C interface yet */
static inline call_battle_queueAnimatedOamEntry_result_sub_81264F4 call_battle_queueAnimatedOamEntry_sub_81264F4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_queueAnimatedOamEntry);
    return (call_battle_queueAnimatedOamEntry_result_sub_81264F4){ R2, R3 };
}

/* Fixed parameters of the battle_queueAnimatedOamEntry call. The meaning of
 * each value is inferred from the routine's summary (screen position, size and
 * a fixed flag); the exact role of each argument is not confirmed. */
enum {
    FIXED_OAM_SCREEN_X = 0x5A,      /* screen X position */
    FIXED_OAM_SIZE = 0x20,          /* sprite size */
    FIXED_OAM_SCREEN_Y = 0x14,      /* screen Y position */
    FIXED_OAM_OFFSET = 0xC,         /* offset argument */
    FIXED_OAM_PARAM_FLAG = 0x40000000 /* fixed flag argument */
};

/* Result of the fixed queue call: entry_index comes from battle_queueAnimatedOamEntry,
 * element_buffer and extra_arg are the values the function leaves behind on return. */
typedef struct {
    u32 entry_index;
    u32 element_buffer;
    u32 extra_arg;
} queue_fixed_oam_result;

/* Queue one animated OAM entry with fixed size/position parameters, the
 * byte_8124A84 and dword_8124A94 tables, and the fixed flag argument.
 * element_buffer and extra_arg are passed through unchanged: the element
 * buffer is only an argument here, and the extra argument is restored from
 * the caller's saved state, so both come back unchanged. */
static queue_fixed_oam_result queue_fixed_animated_oam(u32 element_buffer, u32 extra_arg) {
    call_battle_queueAnimatedOamEntry_result_sub_81264F4 queued =
        call_battle_queueAnimatedOamEntry_sub_81264F4(FIXED_OAM_SCREEN_X,
                                          FIXED_OAM_SIZE,
                                          FIXED_OAM_SCREEN_Y,
                                          FIXED_OAM_OFFSET,
                                          A_byte_8124A84,
                                          element_buffer,
                                          FIXED_OAM_PARAM_FLAG,
                                          A_dword_8124A94);

    queue_fixed_oam_result out;
    out.entry_index = queued.entry_index;
    out.element_buffer = element_buffer;
    out.extra_arg = extra_arg;
    return out;
}

/* sub_81264F4(r5, r7, r4, r6) -> r2, r5, r7; r4 and r6 are preserved */
Next sub_81264F4(void) {
    /* The original pops r4 and r6 back from its stack save, so keep their entry values. */
    u32 entry_r4 = R4, entry_r6 = R6;
    queue_fixed_oam_result res = queue_fixed_animated_oam(R5, R7);
    R2 = res.entry_index;
    R4 = entry_r4;
    R6 = entry_r6;
    R5 = res.element_buffer;
    R7 = res.extra_arg;
    RETURN_TO_CALLER();
}

/* ── wrapper_sub8126570_fixedArgs_812650C ── */
/* Fixed parameters of the animated overlay queued by this part.
 * The extents are the values the summary lists as (90, 32, 30, 12). */
enum {
    FIXED_ANIM_EXTENT_X = 0x5A,         /* 90 */
    FIXED_ANIM_EXTENT_Y = 0x20,         /* 32 */
    FIXED_ANIM_EXTENT_W = 0x1E,         /* 30 */
    FIXED_ANIM_EXTENT_H = 0xC,          /* 12 */
    ANIM_QUEUE_FLAG_BIT30 = 0x40000000
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 entry_slot, anim_state; } call_battle_queueAnimatedOamEntry_result_wrapper_sub8126570_fixedArgs_812650C;
/* register form: generated wrapper: battle_queueAnimatedOamEntry has no typed C interface yet */
static inline call_battle_queueAnimatedOamEntry_result_wrapper_sub8126570_fixedArgs_812650C call_battle_queueAnimatedOamEntry_wrapper_sub8126570_fixedArgs_812650C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_queueAnimatedOamEntry);
    return (call_battle_queueAnimatedOamEntry_result_wrapper_sub8126570_fixedArgs_812650C){ R2, R3 };
}

/* Queues the fixed-parameter animated OAM entry for the object and returns
 * the callee's entry slot. */
static u32 queue_fixed_animated_oam_wrapper_sub8126570_fixedArgs_812650C(u32 object) {
    return call_battle_queueAnimatedOamEntry_wrapper_sub8126570_fixedArgs_812650C(FIXED_ANIM_EXTENT_X, FIXED_ANIM_EXTENT_Y,
                                             FIXED_ANIM_EXTENT_W, FIXED_ANIM_EXTENT_H,
                                             A_byte_8124A84, object,
                                             ANIM_QUEUE_FLAG_BIT30, A_dword_8124A94).entry_slot;
}

/* wrapper_sub8126570_fixedArgs_812650C (0812650C-08126524 THUMB):
 * inputs r5 (object); output r2; r4, r6 and r7 are preserved. */
Next wrapper_sub8126570_fixedArgs_812650C(void) {
    /* register form: the callee's argument setup overwrites r4, r6 and r7. The
     * original's pop restores their entry values, so save them before the call. */
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    R2 = queue_fixed_animated_oam_wrapper_sub8126570_fixedArgs_812650C(R5);
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8126524 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result_first, result_second; } call_battle_queueAnimatedOamEntry_result_sub_8126524;
/* register form: generated wrapper: battle_queueAnimatedOamEntry has no typed C interface yet */
static inline call_battle_queueAnimatedOamEntry_result_sub_8126524 call_battle_queueAnimatedOamEntry_sub_8126524(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_queueAnimatedOamEntry);
    return (call_battle_queueAnimatedOamEntry_result_sub_8126524){ R2, R3 };
}

/* Placement of the fixed animated overlay: a 40x12 rect at x=90, y=32. */
enum {
    FIXED_ANIM_X = 0x5A,
    FIXED_ANIM_Y = 0x20,
    FIXED_ANIM_WIDTH = 0x28,
    FIXED_ANIM_HEIGHT = 0xC,
};
/* Flag word passed to battle_queueAnimatedOamEntry for this overlay. */
#define FIXED_ANIM_FLAGS 0x40000000

/* Queue the fixed animated OAM entry. The caller's value is passed through unchanged.
 * The callee's two result words are not used here. */
static void queue_fixed_anim_entry(u32 caller_value) {
    call_battle_queueAnimatedOamEntry_sub_8126524(FIXED_ANIM_X, FIXED_ANIM_Y,
                                      FIXED_ANIM_WIDTH, FIXED_ANIM_HEIGHT,
                                      A_byte_8124A84, caller_value,
                                      FIXED_ANIM_FLAGS, A_dword_8124A94);
}

/* sub_8126524(r5 = caller value, lr = return address) -> r2 from callee; r4-r7 preserved */
Next sub_8126524(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_lr = LR;
    queue_fixed_anim_entry(entry_r5);
    /* The callee clobbers the saved registers; restore them as the original's pop does. */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── battle_transitionAnimQueueOam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_battle_queueAnimatedOamEntry_result_battle_transitionAnimQueueOam;
/* register form: generated wrapper: battle_queueAnimatedOamEntry has no typed C interface yet */
static inline call_battle_queueAnimatedOamEntry_result_battle_transitionAnimQueueOam call_battle_queueAnimatedOamEntry_battle_transitionAnimQueueOam(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, SubMenu *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_queueAnimatedOamEntry);
    return (call_battle_queueAnimatedOamEntry_result_battle_transitionAnimQueueOam){ R2, R3 };
}

/* battle_transitionAnimQueueOam: 0812653C-08126554 THUMB, bn6f asm33.s:6992
 *
 * Queues the battle-transition animated OAM entry. Sets the sprite parameters
 * (0x5A, 0x20, 0x32, 0xC), the animation table pointers and the 0x40000000
 * flag, then calls battle_queueAnimatedOamEntry with the caller's r5.
 * Returns the callee's r2 result. */
static u32 queue_transition_anim_oam(SubMenu *caller_r5) {
    call_battle_queueAnimatedOamEntry_result_battle_transitionAnimQueueOam queued =
        call_battle_queueAnimatedOamEntry_battle_transitionAnimQueueOam(0x5A, 0x20, 0x32, 0xC,
                                          A_byte_8124A84, caller_r5,
                                          0x40000000, A_dword_8124A94);
    return queued.r2;
}

/* The original pops r4-r7 back to their entry values, so the adapter saves
 * them on entry and restores them after the typed call. */
Next battle_transitionAnimQueueOam(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R2 = queue_transition_anim_oam(G(SubMenu, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8126554 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 anim_state;      /* battle_queueAnimatedOamEntry r1 */
    u32 oam_entry_index; /* battle_queueAnimatedOamEntry r2 */
    u32 anim_table;      /* battle_queueAnimatedOamEntry r3 */
    bool carry;
    bool overflow;
} call_battle_queueAnimatedOamEntry_result_sub_8126554;
/* register form: generated wrapper: battle_queueAnimatedOamEntry has no typed C interface yet */
static inline call_battle_queueAnimatedOamEntry_result_sub_8126554 call_battle_queueAnimatedOamEntry_sub_8126554(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, SubMenu *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_queueAnimatedOamEntry);
    return (call_battle_queueAnimatedOamEntry_result_sub_8126554){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fixed arguments of the animated OAM entry queued by sub_8126554. */
enum {
    FIXED_ANIM_ATTR01 = 0x5A,          /* first OAM attribute argument */
    FIXED_ANIM_ATTR2 = 0x20,           /* second OAM attribute argument */
    FIXED_ANIM_LAYER = 0x3C,           /* layer / size argument */
    FIXED_ANIM_POSITION = 0xC,         /* list position argument */
    FIXED_ANIM_FLAG_WORD = 0x40000000, /* flag word for the queued entry */
};

/* sub_8126554: queue the battle animated OAM entry with fixed arguments.
 * Returns the OAM entry index reported by the callee; the animation element
 * is passed through unchanged. */
static u32 queue_battle_animated_oam(SubMenu *anim_element) {
    call_battle_queueAnimatedOamEntry_result_sub_8126554 res =
        call_battle_queueAnimatedOamEntry_sub_8126554(FIXED_ANIM_ATTR01, FIXED_ANIM_ATTR2,
                                          FIXED_ANIM_LAYER, FIXED_ANIM_POSITION,
                                          A_byte_8124A84, anim_element,
                                          FIXED_ANIM_FLAG_WORD, A_dword_8124A94);
    return res.oam_entry_index;
}

/* sub_8126554(r5, r10, lr) -> r2 r5 r7 */
Next sub_8126554(void) {
    /* register form: the wrapper's call sets r4, r6 and r7 to its fixed arguments,
     * but the original's pop restores their entry values, so they are saved before
     * the call and written back after it. */
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    u32 entry_r7 = R7;
    R2 = queue_battle_animated_oam(G(SubMenu, R5));
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_queueAnimatedOamEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6; u8 *r7; } call_battleObject_queueOamFromTableRow_811FAF4_result_battle_queueAnimatedOamEntry;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_battle_queueAnimatedOamEntry call_battleObject_queueOamFromTableRow_811FAF4_battle_queueAnimatedOamEntry(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_battle_queueAnimatedOamEntry){ R0, R5, R6, G(u8, R7) };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; bool v; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battle_queueAnimatedOamEntry;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battle_queueAnimatedOamEntry call_battleObject_advanceAnimTableBy0xFF_8120CC8_battle_queueAnimatedOamEntry(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battle_queueAnimatedOamEntry){ result.index, result.byte, ((((u32)result.tested ^ (u32)0xFF) & ((u32)result.tested ^ ((u32)result.tested - (u32)0xFF))) >> 31) != 0 };
}

/* battle_queueAnimatedOamEntry (0x08126570).
 * Queues one animated OAM entry from the table at r5, advances the frame counter in the
 * table byte's high nibble, and writes the byte back. Flags: N/Z from the final r0,
 * C = bit 28 of the counter value before the LSL #4, V = overflow flag of the advance
 * call when it ran, else 0. */
typedef struct {
    u32 r0, r1, r2, r3, r5;
    u32 cmp_a, cmp_b;   /* SET_FLAGS_CMP operands that yield the original C and V */
} AnimOamResult;

/* Operands for SET_FLAGS_CMP(a, b) so that C = carry and V = overflow.
 * CMP gives C = (a >= b unsigned) and V = signed overflow of a - b. */
static void cmp_operands_for_c_v(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry) {
        *a = overflow ? 0x80000000u : 1u;
        *b = overflow ? 1u : 0u;
    } else {
        *a = overflow ? 0x7FFFFFFFu : 0u;
        *b = overflow ? 0xFFFFFFFFu : 1u;
    }
}

static AnimOamResult queue_animated_oam_entry(u32 attr01, u32 attr1_base, u32 row_offset,
                                              u32 slot_off, u32 extra_a, u32 table,
                                              u32 extra_b) {
    /* Byte at table[slot_off]: high nibble = frame counter, low nibble = animation index. */
    u32 slot_byte = LD8(table + slot_off);

    /* attr1 = attr1_base + 16 * halfword at table[row_offset]; the halfword is 0 when row_offset is 0. */
    u32 row_scaled = 0;
    if (row_offset != 0)
        row_scaled = LD16(table + row_offset) * 0x10;
    u32 attr01_word = (attr01 << 16) | (attr1_base + row_scaled);

    /* Queue the OAM entry. The callee returns the table (r5) and r7 it leaves behind. */
    call_battleObject_queueOamFromTableRow_811FAF4_result_battle_queueAnimatedOamEntry q =
        call_battleObject_queueOamFromTableRow_811FAF4_battle_queueAnimatedOamEntry(attr01_word, 2, slot_byte & 0xF,
                                                       extra_a, extra_b);
    table = q.r5;

    /* Count the frame counter down. When it reaches zero, advance the animation table. */
    u32 counter = slot_byte >> 4;
    u32 counter_after = counter - 1;
    bool overflow = false;   /* counter - 1 for a 4-bit counter never overflows */
    if (counter_after == 0) {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battle_queueAnimatedOamEntry adv =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_battle_queueAnimatedOamEntry(q.r0, q.r7);
        ST8(table + slot_off, adv.index);
        counter_after = adv.byte;
        overflow = adv.v;
    }

    /* Write back: keep the low nibble (re-read from memory), put the counter in the high nibble. */
    u32 result = (LD8(table + slot_off) & 0xF) | (counter_after << 4);
    ST8(table + slot_off, result);
    bool carry = ((counter_after >> 28) & 1) != 0;   /* bit shifted out by LSL #4 */

    AnimOamResult res;
    res.r0 = result;
    res.r1 = counter_after << 4;
    res.r2 = slot_off;
    res.r3 = 0xF;
    res.r5 = table;
    cmp_operands_for_c_v(carry, overflow, &res.cmp_a, &res.cmp_b);
    return res;
}

/* battle_queueAnimatedOamEntry: r0 = attr01, r1 = attr1 base, r2 = row offset,
 * r3 = slot offset, r4 = extra_a, r5 = table, r6 = extra_b -> r0 r1 r2 r3 r5, N Z C V */
Next battle_queueAnimatedOamEntry(void) {
    /* register form: the generated call overwrites r4 with its extra_b argument;
     * the original pops the caller's r4 back, so the entry value is restored below. */
    u32 entry_r4 = R4;
    AnimOamResult res = queue_animated_oam_entry(R0, R1, R2, R3, entry_r4, R5, R6);
    R0 = res.r0, R1 = res.r1, R2 = res.r2, R3 = res.r3, R5 = res.r5, R4 = entry_r4;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);   /* sets C and V */
    SET_FLAGS_NZ(res.r0);                  /* N and Z from the final r0; C and V are kept */
    RETURN_TO_CALLER();
}

/* ── drawBattleRowSprites_81265DC ── */
/* register form: calls sprite_positionSubmenuEntries_8116FDC outside this file, which has no typed C interface yet */
static void draw_row_cell(u32 x, u32 anim, u32 tile_offset) {
    R0 = x;
    R1 = anim;
    R2 = tile_offset;
    GUEST_CALL(sprite_positionSubmenuEntries_8116FDC);
}

/* Battle-row sprite setup: iterates r7 = 1, then 0. For each, the screen x is
 * base[(r7<<2)] + ((battle_x - 0x100) << 3), clamped to >= -40 via up to two
 * 0x120 wrap-arounds. Then blits the row sprite via sprite_positionSubmenuEntries_8116FDC at tile
 * offset r4 (advancing 3 each iteration). */
static void draw_battle_rows(SubMenu *battle) {
    u32 r4 = 4;
    for (u32 r7 = 1; (s32)r7 >= 0; r7--) {
        u32 base = off_812661C[r7];
        u32 coord = battle->FrameTimer;
        u32 x_val = base + ((coord - 0x100u) << 3);
        s32 threshold = 0xFFFFFFD8u;  /* -40 */
        if ((s32)x_val < threshold) {
            x_val += 0x120u;
            if ((s32)x_val < threshold)
                x_val += 0x120u;
        }
        draw_row_cell(x_val, 0x1Bu, r4);
        r4 += 3;
    }
}

/* drawBattleRowSprites_81265DC(r4, r5, r6, r7, lr) -> r3 r4 r5 r6 r7 */
Next drawBattleRowSprites_81265DC(void) {
    draw_battle_rows(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateChipSprite_8126630 ── */
#define SPRITE_KIND_TABLE   off_81266C4
#define SLOT_FRAME_TABLE    dword_201FC20
#define WARN_BYTE_A         A_byte_8124AE0
#define WARN_BYTE_B         A_byte_8124B08
#define SPRITE_ID           0x2F
#define SPRITE_Y            0x58

/* register form: calls getStructFrom2008450 outside this file, which has no typed C interface yet */
static u32 get_sprite_struct(u32 slot, u32 kind) {
    R0 = slot;
    R4 = kind;
    GUEST_CALL(getStructFrom2008450);
    if (ZERO_FLAG()) return 0;
    return R1;
}

/* register form: calls sub_8046696 outside this file, which has no typed C interface yet */
static void warn_unexpected(u32 code, u32 kind) {
    R0 = code;
    R4 = kind;
    GUEST_CALL(sub_8046696);
}

/* register form: calls battle_spawnEStructRecordsFromTable_80465A0 outside this file, which has no typed C interface yet */
static void report_unexpected_ptr(u32 pointer) {
    R0 = pointer;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
}

/* register form: calls setFieldsInThreeTableEntries_811980C outside this file, which has no typed C interface yet */
static void set_three_entries(u32 val, u32 entry_addr, u32 table) {
    R0 = val;
    R1 = 0xFF;
    R2 = 0;
    R3 = 0;
    R4 = entry_addr;
    R7 = table;
    GUEST_CALL(setFieldsInThreeTableEntries_811980C);
}

/* register form: calls sprite_setPositionForIdRange3_8119854 outside this file, which has no typed C interface yet */
static void set_sprite_position(u32 id, u32 y, u32 z) {
    R0 = id;
    R1 = y;
    R2 = z;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
}

/* register form: calls battleObject_initChipSpriteSlotBuffer_8126818 outside this file, which has no typed C interface yet */
static void trigger_slot_effect(u32 arg) {
    R0 = arg;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
}

/* register form: calls setSlotFieldsFromStartTo3_811A1F4 outside this file, which has no typed C interface yet */
static void set_slot_fields(u32 val, u32 extra, u32 kind) {
    R0 = val;
    R1 = extra;
    R2 = 0;
    R3 = 0;
    R4 = kind;
    GUEST_CALL(setSlotFieldsFromStartTo3_811A1F4);
}

/* register form: calls sprite_moveSlotGroupXY_811A220 outside this file, which has no typed C interface yet */
static void move_slot_group(u32 id, u32 y, u32 z) {
    R0 = id;
    R1 = y;
    R2 = z;
    GUEST_CALL(sprite_moveSlotGroupXY_811A220);
}

/*
 * Update battle sprite animation data and position for a battle object.
 * obj is the object base pointer (caller's r5).
 * kind byte at obj+0xD: 0-3 → per-kind frame table path, 4 → slot path.
 */
static void update_battle_sprite(SubMenu *obj) {
    u32 kind = obj->YesNoCursor;

    if (kind != 4) {
        u32 ptr = get_sprite_struct(0, kind);
        if (ptr == 0) return;

        u32 sprite_type = LD8(ptr + 1);
        if (sprite_type != 0x16) {
            warn_unexpected(3, kind);
            report_unexpected_ptr(WARN_BYTE_A);
        }

        Rec_update_battle_sprite_table *table = G(Rec_update_battle_sprite_table, SPRITE_KIND_TABLE[kind]);
        u32 entry_addr = (uintptr_t)obj + (0xA * kind);
        u32 frame = LD16(entry_addr + 0x14) + LD16(entry_addr + 0x18);
        u32 val = LD16((u32)(uintptr_t)table + (frame << 2));

        set_three_entries(val, entry_addr, (u32)(uintptr_t)table);
        set_sprite_position(SPRITE_ID, SPRITE_Y, 0);
        trigger_slot_effect(0);
    } else {
        u32 ptr = get_sprite_struct(0, kind);
        if (ptr == 0) return;

        u32 sprite_type = LD8(ptr + 1);
        if (sprite_type != 0x1A)
            report_unexpected_ptr(WARN_BYTE_B);

        Rec_dword_201FC20 *table = SLOT_FRAME_TABLE;
        u32 frame = obj->StagedX + obj->Unk_40;
        u32 offset = frame << 2;
        u32 val = LD16((u32)(uintptr_t)table + offset);
        u32 extra = LD8((u32)(uintptr_t)table + offset + 3);

        set_slot_fields(val, extra, kind);
        move_slot_group(SPRITE_ID, SPRITE_Y, 0);
    }
}

/* battle_updateChipSprite_8126630(obj_ptr = r5) — updates sprite tables, fields, and position. */
Next battle_updateChipSprite_8126630(void) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    update_battle_sprite(G(SubMenu, R5));
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
    RETURN_TO_CALLER();
}

/* ── battle_cycleEntryGroupIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r10; } call_PlaySoundEffect_result_battle_cycleEntryGroupIndex;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_cycleEntryGroupIndex call_PlaySoundEffect_battle_cycleEntryGroupIndex(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_cycleEntryGroupIndex){ R3, R10 };
}

/* Cycle the counter of one battle entry group: advance it, wrap it at the group's
 * limit, and play the cursor sound if it changed. The group is chosen by the entry
 * index in obj (r5), which is the sum of the u16 fields at +0x40 and +0x3C.
 * Does nothing if the group's busy flag (+2 in its slot) is set. */
void cycle_entry_group_index(SubMenu *obj) {
    u32 slot = ((u32)obj->Unk_40 + (u32)obj->StagedX) << 2;
    u32 kind = LD8(A_dword_201FC20 + slot);
    u32 counterOffset = slot + 3;

    /* Group is busy: leave its counter alone. */
    if (LD8(A_dword_201FC20 + slot + 2) != 0)
        return;

    u32 oldCounter = LD8(A_dword_201FC20 + counterOffset);

    /* Find the table entry whose low byte matches this kind (entries are u16,
     * stored with 0x100 subtracted). Stop at the end of the table if none match. */
    u32 i = 0;
    for (;;) {
        if (((u32)byte_8124AA4[i / sizeof(*byte_8124AA4)] - 0x100u) == kind)
            break;
        i += 2;
        if (i >= 0x3A)
            break;
    }

    /* Each group has a size limit; wrap the counter back to 0 when it is reached. */
    u32 groupIndex = i >> 1;
    u32 groupLimit = byte_8124B1C[groupIndex];
    u32 counter = oldCounter + 1;
    if ((s32)counter >= (s32)groupLimit)
        counter = 0;

    ST8(A_dword_201FC20 + counterOffset, counter);

    /* Play the cursor sound only when the counter actually changed. */
    if (oldCounter != counter)
        call_PlaySoundEffect_battle_cycleEntryGroupIndex(SOUND_CUR_MOVE_80, counterOffset);
}

Next battle_cycleEntryGroupIndex(void) {
    cycle_entry_group_index(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_queueIntroRevealOamEntries_812674C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5; } call_battle_queueAnimatedOamEntry_result;
/* register form: generated wrapper: battle_queueAnimatedOamEntry has no typed C interface yet */
static inline call_battle_queueAnimatedOamEntry_result call_battle_queueAnimatedOamEntry(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_queueAnimatedOamEntry);
    return (call_battle_queueAnimatedOamEntry_result){ R3, R5 };
}

/* battle_queueIntroRevealOamEntries_812674C: 0812674C-081267A8 THUMB, bn6f asm33.s:7211
 * Queues an animated OAM entry when the byte at +0xD is nonzero. Then queues a second
 * entry unless the table value for that byte is >= the byte at +0xE, which ends the
 * function after the first entry.
 * The original restores r4-r7 from the stack, so they are returned as they came in.
 * r3 is left as the last queue call returned it. */

#define STATE_KIND_OFS      0xD   /* row selector for the table; also gates the first entry */
#define STATE_THRESHOLD_OFS 0xE

typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
} OamQueueRegs;

static OamQueueRegs queue_status_oam_entries(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7) {
    u32 state = entry_r5;
    OamQueueRegs out = { entry_r4, entry_r5, entry_r6, entry_r7 };

    if (LD8(state + STATE_KIND_OFS) != 0) {
        /* The callee returns r5 as well; later loads use that returned pointer. */
        state = call_battle_queueAnimatedOamEntry(0x58, 0x14, 0, 0xF, A_byte_8124A8C,
                                                  state, 0x10000000, A_dword_8124A94).r5;
        u32 threshold = LD8(state + STATE_THRESHOLD_OFS);
        u32 limit = byte_81267A0[LD8(state + STATE_KIND_OFS)];
        if (limit >= threshold)   /* signed compare, as the original's bge */
            return out;
    }

    call_battle_queueAnimatedOamEntry(0xE2, 0x14, 0, 0x10, A_byte_8124A8C,
                                      state, 0, A_dword_8124A94);
    return out;
}

/* Thin adapter: r4-r7 are restored to their entry values; r3 comes from the last call. */
Next battle_queueIntroRevealOamEntries_812674C(void) {
    OamQueueRegs regs = queue_status_oam_entries(R4, R5, R6, R7);
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── sprite_queueBattleOamEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_computeAndQueueOamEntry_811FA98_result_sprite_queueBattleOamEntry;
/* register form: generated wrapper: object_computeAndQueueOamEntry_811FA98 has no typed C interface yet */
static inline call_object_computeAndQueueOamEntry_811FA98_result_sprite_queueBattleOamEntry call_object_computeAndQueueOamEntry_811FA98_sprite_queueBattleOamEntry(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
    return (call_object_computeAndQueueOamEntry_811FA98_result_sprite_queueBattleOamEntry){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_queueBattleOamEntry: 081267A8-081267F0 THUMB, bn6f asm33.s:7262
 *
 * Queues a battle OAM entry for the object in r5 when its counter is at least 7.
 * The counter is a 32-bit value in the object's counter table when the slot index
 * (byte at +0xD) is non-zero, otherwise a halfword in the slot record.
 *
 * Outputs: r0..r3 as the original leaves them. r4, r6 and r7 are restored to their
 * entry values, as the original's pop does; the callee's leftovers are discarded.
 * Flags: on the non-queued paths they are the compare of the counter against 7. On
 * the queued path they are the callee's flags, reproduced with a SUBS pair. The
 * pair is exact when SUBS can produce the callee's flag combination, and the closest
 * match otherwise.
 */

#define OAM_SLOT_OFFSET      0x0D       /* byte: slot index inside the object */
#define OAM_SLOT_STRIDE      10         /* bytes per slot record */
#define OAM_COUNTER_BASE     0x58       /* counter table, 4 bytes per non-zero slot */
#define SLOT_HALFWORD_12     0x12       /* halfword in the slot record: counter for slot 0 */
#define SLOT_HALFWORD_18     0x18       /* halfword in the slot record: second value */
#define OAM_THRESHOLD        7          /* queue when the counter is at least this */
#define OAM_ATTR0            0xE2001Au  /* (0xE2 << 16) | 0x1A */
#define OAM_PALETTE          0xC24Cu
#define OAM_SHAPE            0x6Au

typedef struct {
    u32 r0, r1, r2, r3;
    u32 flag_a, flag_b;   /* SUBS operands that reproduce this path's flags */
} BattleOamResult;

/* Flags left by SUBS a, b: N = bit0, Z = bit1, C = bit2, V = bit3. */
static u32 subs_flag_bits(u32 a, u32 b) {
    u32 diff = a - b;
    u32 n = diff >> 31;
    u32 z = (diff == 0);
    u32 c = (a >= b);
    u32 v = ((a ^ b) & (a ^ diff)) >> 31;
    return n | (z << 1) | (c << 2) | (v << 3);
}

static const u32 flag_probe[8] = {
    0, 1, 2, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 0xFFFFFFFEu, 0xFFFFFFFFu
};

/* Find SUBS operands whose flags match the wanted N/Z/C/V bits. */
static void operands_for_flags(u32 wanted, u32 *a_out, u32 *b_out) {
    u32 best = 5;   /* more mismatched bits than any candidate can have */
    u32 i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            u32 got = subs_flag_bits(flag_probe[i], flag_probe[j]) ^ wanted;
            u32 mismatch = (got & 1) + ((got >> 1) & 1) + ((got >> 2) & 1) + ((got >> 3) & 1);
            if (mismatch < best) {
                best = mismatch;
                *a_out = flag_probe[i];
                *b_out = flag_probe[j];
            }
        }
    }
}

static BattleOamResult queue_battle_oam_entry(u32 object, u32 r3_in) {
    BattleOamResult out;
    u32 slot = LD8(object + OAM_SLOT_OFFSET);
    u32 record = object + slot * OAM_SLOT_STRIDE;
    u32 value;

    if (slot != 0) {
        /* Counter lives in the object's counter table. */
        u32 counter_offset = slot * 4 + OAM_COUNTER_BASE;
        value = LD32(object + counter_offset);
        out.r0 = value;
        out.r1 = OAM_COUNTER_BASE;
        out.r2 = counter_offset;
        out.r3 = r3_in;
    } else {
        /* Counter is the halfword in the slot record. */
        value = LD16(record + SLOT_HALFWORD_12);
        out.r0 = value;
        out.r1 = OAM_SLOT_STRIDE;
        out.r2 = slot;
        out.r3 = r3_in;
    }

    /* The last flag-setting instruction on this path is the compare with the threshold. */
    out.flag_a = value;
    out.flag_b = OAM_THRESHOLD;

    if ((s32)value < OAM_THRESHOLD)
        return out;

    /* Queue the entry. Its results and flags are the outputs. */
    {
        call_object_computeAndQueueOamEntry_811FA98_result_sprite_queueBattleOamEntry queued =
            call_object_computeAndQueueOamEntry_811FA98_sprite_queueBattleOamEntry(
                OAM_ATTR0,
                0,
                LD16(record + SLOT_HALFWORD_12),
                LD16(record + SLOT_HALFWORD_18),
                OAM_THRESHOLD,
                OAM_PALETTE,
                OAM_SHAPE);
        u32 wanted = queued.n | (queued.z << 1) |
                     (queued.c << 2) | (queued.v << 3);

        out.r0 = queued.r0;
        out.r1 = queued.r1;
        out.r2 = queued.r2;
        out.r3 = queued.r3;
        operands_for_flags(wanted, &out.flag_a, &out.flag_b);
    }
    return out;
}

/* sprite_queueBattleOamEntry: r5 = object, r3 = pass-through -> r0..r3, flags */
Next sprite_queueBattleOamEntry(void) {
    /* The callee clobbers r4, r6 and r7; the original's pop restores their entry values. */
    u32 keep_r4 = R4, keep_r6 = R6, keep_r7 = R7;
    BattleOamResult res = queue_battle_oam_entry(R5, R3);
    R0 = res.r0, R1 = res.r1, R2 = res.r2, R3 = res.r3;
    R4 = keep_r4, R6 = keep_r6, R7 = keep_r7;
    SET_FLAGS_CMP(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_queueFixedOverlayOam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 status, aux_a, aux_b, aux_c; bool z, n, c, v; } call_battle_queueAnimatedOamEntry_result_battle_queueFixedOverlayOam;
/* register form: generated wrapper: battle_queueAnimatedOamEntry has no typed C interface yet */
static inline call_battle_queueAnimatedOamEntry_result_battle_queueFixedOverlayOam call_battle_queueAnimatedOamEntry_battle_queueFixedOverlayOam(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_queueAnimatedOamEntry);
    return (call_battle_queueAnimatedOamEntry_result_battle_queueFixedOverlayOam){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_queueFixedOverlayOam: 081267F0-08126818 THUMB
 * If the 16-bit field at the object's 0x3A offset is nonzero, queues the fixed overlay OAM entry.
 * The wrapper call overwrites the argument registers, so the typed function returns
 * the caller's values for them. The other arguments pass through unchanged unless the call sets them. */

/* Arguments of the fixed overlay OAM entry (the names say the role in the call). */
static const u32 FIXED_OVERLAY_ANIM_ID = 0x43;      /* OAM animation ID: fixed overlay */
static const u32 FIXED_OVERLAY_SUBTYPE = 0xE;       /* subtype argument of the fixed overlay entry */
static const u32 FIXED_OVERLAY_SORT_KEY = 0x11;     /* sort key argument of the fixed overlay entry */
static const u32 FIXED_OVERLAY_FLAGS = 0x40000000u; /* flag argument of the fixed overlay entry */

/* Results of queue_fixed_overlay_oam, ready for the adapter. */
typedef struct {
    u32 status;               /* queue result, or 0 when nothing was queued */
    u32 aux_a, aux_b, aux_c;  /* values from the call, or the inputs when nothing was queued */
    u32 arg_d, arg_e, arg_f;  /* caller's values, restored after the call */
    u32 object_addr;          /* caller's object address, restored after the call */
    u32 nz_source;            /* SET_FLAGS_NZ(nz_source) gives the N and Z the original leaves */
} QueueFixedOverlayResult;

/* Sign bit of a 32-bit result (the N flag). */
static const u32 SIGN_BIT = 0x80000000u;

/* Value whose N and Z match a result: Z when z, N when n, else neither. */
static u32 nz_value_from(bool z, bool n) {
    if (z)
        return 0;
    if (n)
        return SIGN_BIT;
    return 1;
}

static QueueFixedOverlayResult queue_fixed_overlay_oam(u32 arg_a, u32 arg_b, u32 arg_c,
                                                       u32 arg_d, u32 object_addr,
                                                       BattleObject *obj,
                                                       u32 arg_e, u32 arg_f) {
    QueueFixedOverlayResult out;
    u16 pending_overlay = obj->Y16;   /* nonzero: the fixed overlay is still to be queued */

    /* The wrapper call overwrites these, so return them as they came in. */
    out.arg_d = arg_d;
    out.object_addr = object_addr;
    out.arg_e = arg_e;
    out.arg_f = arg_f;

    if (pending_overlay == 0) {
        /* Nothing to queue: result 0, Z set and N clear. The other arguments pass through. */
        out.status = 0;
        out.aux_a = arg_a;
        out.aux_b = arg_b;
        out.aux_c = arg_c;
        out.nz_source = 0;
        return out;
    }

    /* Queue the fixed overlay entry, then pass on its results and flags. */
    call_battle_queueAnimatedOamEntry_result_battle_queueFixedOverlayOam res =
        call_battle_queueAnimatedOamEntry_battle_queueFixedOverlayOam(
            FIXED_OVERLAY_ANIM_ID,
            FIXED_OVERLAY_SUBTYPE,
            0,
            FIXED_OVERLAY_SORT_KEY,
            A_byte_8124A98,
            object_addr,
            FIXED_OVERLAY_FLAGS,
            A_byte_8124A9E);
    out.status = res.status;
    out.aux_a = res.aux_a;
    out.aux_b = res.aux_b;
    out.aux_c = res.aux_c;
    out.nz_source = nz_value_from(res.z, res.n);
    return out;
}

/* Thin adapter for battle_queueFixedOverlayOam.
 * In: the argument registers (the object pointer is also passed as a typed pointer).
 * Out: the result registers, the restored registers, and N/Z. */
Next battle_queueFixedOverlayOam(void) {
    QueueFixedOverlayResult res =
        queue_fixed_overlay_oam(R1, R2, R3, R4, R5, G(BattleObject, R5), R6, R7);
    R0 = res.status, R1 = res.aux_a, R2 = res.aux_b, R3 = res.aux_c;
    R4 = res.arg_d, R5 = res.object_addr, R6 = res.arg_e, R7 = res.arg_f;
    SET_FLAGS_NZ(res.nz_source);
    RETURN_TO_CALLER();
}

/* ── battleObject_initChipSpriteSlotBuffer_8126818 ── */
/* Slot-buffer setup for the chip sprite: writes the fixed attribute bytes, then the
 * per-case fields. Returns the value for r2: the halfword read from the battle object
 * when target is non-null, otherwise r2_in unchanged. */
static void write_chip_slot_fields(S200F3A0 *buf, u8 field3, u8 field7, u8 field2, u8 field6) {
    buf->Unk_03 = field3;
    buf->Unk_07 = field7;
    buf->Unk_02 = field2;
    buf->Unk_06 = field6;
}

static u32 init_chip_sprite_slot_buffer(u32 target, SubMenu *battle_object, Toolkit *toolkit, u32 r2_in) {
    S200F3A0 *buf = toolkit->Unk200f3a0_Ptr;

    /* Fixed attribute bytes, written in every case. */
    buf->Unk_08 = 0x3F;
    buf->Unk_09 = 0x22;
    buf->Unk_0a = 0x32;
    ST8((uintptr_t)buf + 1, 0x58);
    ST8((uintptr_t)buf + 5, 0x00);
    ST8(buf + 0, 0xF0);
    ST8((uintptr_t)buf + 4, 0x9A);

    if (target == 0) {
        /* No target: the halfword is not read, so r2 keeps its entry value. */
        write_chip_slot_fields(buf, 0x0E, 0x10, 0x50, 0x12);
        return r2_in;
    }

    u32 halfword = battle_object->TileIndexHigh;
    if (halfword != 0) {
        write_chip_slot_fields(buf, 0x0E, 0x11, 0x47, 0x12);
        return halfword;
    }

    write_chip_slot_fields(buf, 0x0E, 0x11, 0x50, 0x12);
    return halfword;
}

/* battleObject_initChipSpriteSlotBuffer_8126818(r0 = target, r5 = battle object,
 * r10 = toolkit, r2 = entry value) -> r2. r4-r7 and the flags are left alone. */
Next battleObject_initChipSpriteSlotBuffer_8126818(void) {
    R2 = init_chip_sprite_slot_buffer(R0, G(SubMenu, R5), G(Toolkit, R10), R2);
    RETURN_TO_CALLER();
}

/* ── sub_812687C ── */
/*
 * sub_812687C: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0812687C-081268D8
 * THUMB, bn6f asm33.s:7491). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_812687C_typed) */
static Next L_sub_812687C(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 0812687C: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0812687E: mov r7, r10 */
    r7 = r10;
    /* 08126880: ldr r0, [r7,#0x1c] */
    r0 = LD32(r7 + 0x1C);
    /* 08126882: mov r1, #0x3f */
    r1 = 0x3F;
    /* 08126884: strb r1, [r0,#8] */
    ST8(r0 + 8, r1);
    /* 08126886: mov r1, #0x32 */
    r1 = 0x32;
    /* 08126888: strb r1, [r0,#9] */
    ST8(r0 + 9, r1);
    /* 0812688A: mov r1, #0x32 */
    r1 = 0x32;
    /* 0812688C: strb r1, [r0,#0xa] */
    ST8(r0 + 0xA, r1);
    /* 0812688E: ldrh r0, [r5,#0x3a] */
    r0 = LD16(r5 + 0x3A);
    /* 08126890: tst r0, r0 */
    if ((r0 & r0) != 0) goto L_081268B6;
    /* 08126892: bne loc_81268B6 */
    /* 08126894: mov r1, #0 */
    r1 = 0;
    /* 08126896: strb r1, [r0,#1] */
    ST8(r0 + 1, r1);
    /* 08126898: mov r1, #0 */
    r1 = 0;
    /* 0812689A: strb r1, [r0,#5] */
    ST8(r0 + 5, r1);
    /* 0812689C: mov r1, #0xf0 */
    r1 = 0xF0;
    /* 0812689E: strb r1, [r0] */
    ST8(r0, r1);
    /* 081268A0: mov r1, #0x9a */
    r1 = 0x9A;
    /* 081268A2: strb r1, [r0,#4] */
    ST8(r0 + 4, r1);
    /* 081268A4: mov r1, #0 */
    r1 = 0;
    /* 081268A6: strb r1, [r0,#3] */
    ST8(r0 + 3, r1);
    /* 081268A8: mov r1, #0 */
    r1 = 0;
    /* 081268AA: strb r1, [r0,#7] */
    ST8(r0 + 7, r1);
    /* 081268AC: mov r1, #0 */
    r1 = 0;
    /* 081268AE: strb r1, [r0,#2] */
    ST8(r0 + 2, r1);
    /* 081268B0: mov r1, #0x9a */
    r1 = 0x9A;
    /* 081268B2: strb r1, [r0,#6] */
    ST8(r0 + 6, r1);
    /* 081268B4: b locret_81268D6 */
    goto L_081268D6;
L_081268B6:;
    /* 081268B6: mov r1, #0xa */
    r1 = 0xA;
    /* 081268B8: strb r1, [r0,#1] */
    ST8(r0 + 1, r1);
    /* 081268BA: mov r1, #0 */
    r1 = 0;
    /* 081268BC: strb r1, [r0,#5] */
    ST8(r0 + 5, r1);
    /* 081268BE: mov r1, #0xf0 */
    r1 = 0xF0;
    /* 081268C0: strb r1, [r0] */
    ST8(r0, r1);
    /* 081268C2: mov r1, #0x9a */
    r1 = 0x9A;
    /* 081268C4: strb r1, [r0,#4] */
    ST8(r0 + 4, r1);
    /* 081268C6: mov r1, #0 */
    r1 = 0;
    /* 081268C8: strb r1, [r0,#3] */
    ST8(r0 + 3, r1);
    /* 081268CA: mov r1, #0 */
    r1 = 0;
    /* 081268CC: strb r1, [r0,#7] */
    ST8(r0 + 7, r1);
    /* 081268CE: mov r1, #0xa */
    r1 = 0xA;
    /* 081268D0: strb r1, [r0,#2] */
    ST8(r0 + 2, r1);
    /* 081268D2: mov r1, #0x9a */
    r1 = 0x9A;
    /* 081268D4: strb r1, [r0,#6] */
    ST8(r0 + 6, r1);
L_081268D6:;
    /* 081268D6: pop {r4-r7,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_812687C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_812687C);
    LR = return_address;
}

/*
 * sub_812687C(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_812687C(void) {
    sub_812687C_typed(R5);
    return DONE;
}

/* ── e_setField13FromChipAtIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_set_field13_from_chip_at_index_chip *call_getChip8021DA8_e_setField13FromChipAtIndex(u32 which_chip) {
    return G(Rec_set_field13_from_chip_at_index_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* register form: generated wrapper: e_setField13 has no typed C interface yet */
static inline call_e_setField13_result_e_setField13FromChipAtIndex call_e_setField13(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(e_setField13);
    return (call_e_setField13_result_e_setField13FromChipAtIndex){ R5, R6 };
}

/* e_setField13FromChipAtIndex: 081268D8-08126B4C.
 * Sums the two 16-bit index fields of the object, uses the sum to pick an entry
 * from the table at dword_201F420, looks up that chip, then calls e_setField13
 * with the chip's byte at offset 7 and argument 1. Returns the r5/r6 values
 * e_setField13 leaves behind. */
call_e_setField13_result_e_setField13FromChipAtIndex set_field13_from_chip_at_index(SubMenu *object) {
    u32 slot_sum = (u32)object->PageScrollPrev + (u32)object->Unk_36;
    u32 table_offset = slot_sum << 2;
    u32 chip_id = LD16(A_dword_201F420 + table_offset);
    Rec_set_field13_from_chip_at_index_chip *chip = call_getChip8021DA8_e_setField13FromChipAtIndex(chip_id);
    u8 chip_field = chip->unk_07;
    return call_e_setField13(chip_field, 1);
}

/* 081268D8(r5 = object, lr = return) -> r5, r6 */
Next e_setField13FromChipAtIndex(void) {
    call_e_setField13_result_e_setField13FromChipAtIndex result = set_field13_from_chip_at_index(G(SubMenu, R5));
    R5 = result.r5;
    R6 = result.r6;
    RETURN_TO_CALLER();
}

/* ── HandleMegaManStatusMenu8126B4C ── */
/* Call a handler through its code address. The handler reads and writes the
 * guest registers as the original did: r0 = handler address, r1 = state index. */
static void call_menu_handler_address(u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Look up the status-menu handler for the object's current state and run it.
 * The table is indexed by the raw state byte (not scaled by 4), as the original does. */
static void run_status_menu_handler(BattleObject *battle_object) {
    u8 state = battle_object->Index;
    u32 handler = off_8126B60[state / sizeof(*off_8126B60)]; /* Status menu handler table, indexed by the raw state byte */
    call_menu_handler_address(handler, state);
}

/* HandleMegaManStatusMenu8126B4C: inputs the menu's battle object; the handler's
 * results are left in the registers by the callee. */
Next HandleMegaManStatusMenu8126B4C(void) {
    run_status_menu_handler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_petNaviDisplayInit_8126B6C ── */
/* register form: calls zeroFillVRAM outside this file, which has no typed C interface yet */
static void call_zero_fill_vram(void) { GUEST_CALL(zeroFillVRAM); }

/* register form: calls ZeroFill_byte_3001960 outside this file, which has no typed C interface yet */
static void call_zero_fill_3001960(void) { GUEST_CALL(ZeroFill_byte_3001960); }

/* register form: calls ZeroFillGFX30025c0 outside this file, which has no typed C interface yet */
static void call_zero_fill_gfx(void) { GUEST_CALL(ZeroFillGFX30025c0); }

/* register form: calls toolkit_applyOverlayPalette_80015FC outside this file, which has no typed C interface yet */
static void call_sub_80015FC(u32 arg) { R0 = arg; GUEST_CALL(toolkit_applyOverlayPalette_80015FC); }

/* register form: battle_resetEStructRecords_8046664 takes toolkit ptr in R7; callee may clobber R7 (preserved by outer fn) */
static void call_sub_8046664(u32 toolkit) {
    u32 saved = R7;
    R7 = toolkit;
    GUEST_CALL(battle_resetEStructRecords_8046664);
    R7 = saved;
}

/* register form: calls initTitleScreens_81270D0 outside this file, which has no typed C interface yet */
static void call_sub_81270D0(void) { GUEST_CALL(initTitleScreens_81270D0); }

/* register form: calls checkStoryFlagPair_8127800 outside this file, which has no typed C interface yet */
static void call_sub_8127800(void) { GUEST_CALL(checkStoryFlagPair_8127800); }

/* register form: calls battleObject_advanceAnimTableBy0xFF_8120CC8 outside this file, which has no typed C interface yet.
 * Returns the packed tile-attribute byte: (R0 | (R1 << 4)) & 0xFF. */
static u32 call_get_tile_attr(u32 idx, u32 table_addr) {
    R0 = idx; R1 = table_addr;
    GUEST_CALL(battleObject_advanceAnimTableBy0xFF_8120CC8);
    return (R0 | (R1 << 4)) & 0xFF;
}

/* register form: calls GetCurPETNavi outside this file, which has no typed C interface yet */
static u8 call_get_cur_pet_navi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (u8)R0;
}

/* register form: calls GetCurPETNaviStatsHword outside this file, which has no typed C interface yet */
static u16 call_get_navi_stat_hword(u8 navi, u8 stat) {
    R0 = navi; R1 = stat;
    GUEST_CALL(GetCurPETNaviStatsHword);
    return (u16)R0;
}

/* register form: calls GetCurPETNaviStatsByte outside this file, which has no typed C interface yet */
static u8 call_get_navi_stat_byte(u8 navi, u8 stat) {
    R0 = navi; R1 = stat;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (u8)R0;
}

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void call_test_event_flag(u32 page, u32 index) {
    R0 = page; R1 = index;
    GUEST_CALL(TestEventFlagFromImmediate);
}

/* register form: petNaviTryGiveElementFolder_8120D10 takes state byte in R4; callee may clobber R4 (preserved by outer fn).
 * Returns R1 (script index) and sets *out_zero from Z flag. */
static u32 call_sub_8120D10(u32 arg, u32 state_byte, bool *out_zero) {
    u32 saved = R4;
    R0 = arg; R4 = state_byte;
    GUEST_CALL(petNaviTryGiveElementFolder_8120D10);
    *out_zero = ZERO_FLAG();
    u32 result = R1;
    R4 = saved;
    return result;
}

/* register form: chatbox_runScript takes (archive, idx) in R0/R1;
 * callee SYNC shows R4/R5 not explicitly preserved, so save them for the outer function. */
static void call_chatbox_script(u32 archive, u32 idx) {
    u32 saved_r4 = R4, saved_r5 = R5;
    R0 = archive; R1 = idx;
    GUEST_CALL(chatbox_runScript_803FD9C);
    R5 = saved_r5;
    R4 = saved_r4;
}

/* register form: calls chatbox_set_eFlags2009F38 outside this file, which has no typed C interface yet */
static void call_chatbox_set_flags(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_set_eFlags2009F38);
}

/* register form: calls petNaviIntro_812741C outside this file, which has no typed C interface yet */
static void call_sub_812741C(void) { GUEST_CALL(petNaviIntro_812741C); }

/* register form: calls background_drawSceneSection_81275A8 outside this file */
static void call_draw_scene_section(void) { GUEST_CALL(background_drawSceneSection_81275A8); }

/* register form: calls battle_renderChipSlots_81275C8 outside this file, which has no typed C interface yet */
static void call_sub_81275C8(void) { GUEST_CALL(battle_renderChipSlots_81275C8); }

/* register form: calls bg_copyTileBlockFromStructOffset_8127618 outside this file */
static void call_bg_copy_tile_block(void) { GUEST_CALL(bg_copyTileBlockFromStructOffset_8127618); }

/* register form: calls battle_buildPetNaviList_8127638 outside this file, which has no typed C interface yet */
static void call_sub_8127638(void) { GUEST_CALL(battle_buildPetNaviList_8127638); }

/* register form: calls chatbox_printPendingChars_8127718 outside this file, which has no typed C interface yet */
static void call_sub_8127718(void) { GUEST_CALL(chatbox_printPendingChars_8127718); }

/* register form: calls bg_Draw8x8TileBlock3FromTable_81277E0 outside this file */
static void call_draw_8x8_block3(void) { GUEST_CALL(bg_Draw8x8TileBlock3FromTable_81277E0); }

/* register form: calls chatbox_event163Progress_81273B4 outside this file, which has no typed C interface yet */
static void call_sub_81273B4(void) { GUEST_CALL(chatbox_event163Progress_81273B4); }

/* register form: calls paintMapEventTileBlock_81273F0 outside this file, which has no typed C interface yet */
static void call_sub_81273F0(void) { GUEST_CALL(paintMapEventTileBlock_81273F0); }

/* register form: calls battle_petNaviDisplayDrawRowTiles_8127060 outside this file, which has no typed C interface yet */
static void call_sub_8127060(void) { GUEST_CALL(battle_petNaviDisplayDrawRowTiles_8127060); }

/* register form: calls battle_petNaviGetOffsetPair_8119C94 outside this file; returns both R0 and R1 (tile-set base ptrs) */
static void call_get_tileset_ptrs(u32 *out0, u32 *out1) {
    GUEST_CALL(battle_petNaviGetOffsetPair_8119C94);
    *out0 = R0; *out1 = R1;
}

/* register form: calls battle_spawnEStructRecordsFromTable_80465A0 outside this file, which has no typed C interface yet */
static void call_sub_80465A0(u32 arg) { R0 = arg; GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0); }

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void call_set_screen_fade_sub_8126B6C(u32 mode, u32 level) {
    R0 = mode; R1 = level;
    GUEST_CALL(SetScreenFade);
}

/* Initialise the PET-Navi visual scene: clear VRAM/GFX, configure render-info,
 * fill the scene-control struct at `scene`, run the intro chat script,
 * draw background layers, and fade the screen in. */
static void pet_navi_scene_init(SubMenu *scene, Toolkit *toolkit) {
    /* Clear video and scratch buffers */
    call_zero_fill_vram();
    call_zero_fill_3001960();
    call_zero_fill_gfx();
    call_sub_80015FC(0x1A);

    /* Render-info header: tile ID 0x1F40, then zero remaining half-words */
    RenderInfo *rinfo = toolkit->RenderInfoPtr;
    rinfo->LCDControl = 0x1F40;
    rinfo->BGScrollXOffset = 0;
    rinfo->BGScrollY = 0;
    rinfo->BG1ScrollXAlt = 0;
    rinfo->BGScrollY2 = 0;
    rinfo->BG2ScrollX = 0;
    rinfo->BG3ScrollY = 0;

    /* Scene display mode = 4, sub-state = 0 */
    scene->JumpOffset01 = 4;
    scene->JumpOffset02 = 0;

    /* Setup callbacks (battle_resetEStructRecords_8046664 reads toolkit via R7) */
    call_sub_8046664((uintptr_t)toolkit);
    call_sub_81270D0();
    call_sub_8127800();

    /* Zero-clear scene control fields */
    scene->SubStateOffset = 0;
    scene->YesNoCursor = 0;
    scene->TextParam = 0;
    scene->ExitFlags = 0;
    scene->EntryCount = 0;
    scene->CursorB = 0;
    scene->CursorA = 0;
    scene->ListTop = 0;
    scene->ListRow = 0;
    scene->Unk_1a = 0;
    scene->MenuFlags = 0;
    scene->Unk_1c = 0;
    scene->AnimArg = 0;
    scene->TileIndexHigh = 0;

    /* Defaults: sprite-ID 0xFF, tile-set 0x1DA, active=1, palette=3 */
    scene->CursorBPrev = 0xFF;
    scene->PageScrollPrev = 0x1DA;
    scene->TileIndexLow = 1;
    scene->PieceXOrCount = 3;

    /* Tile attribute from texture-table lookup */
    u32 tile_attr = call_get_tile_attr(0, A_dword_81268F8);
    scene->RowIndexPrev = tile_attr;
    scene->RowIndex = tile_attr;
    scene->TileAttr48 = tile_attr;

    /* Current PET Navi HP */
    u8 navi = call_get_cur_pet_navi();
    scene->CursorRow = call_get_navi_stat_hword(navi, oNaviStats_CurHP);
    scene->Unk_36 = call_get_navi_stat_hword(navi, oNaviStats_MaxHP);

    /* Navi stat bytes */
    navi = call_get_cur_pet_navi();
    scene->PetSlot = call_get_navi_stat_byte(navi, 9);
    navi = call_get_cur_pet_navi();
    scene->ByteTimer = call_get_navi_stat_byte(navi, 0xB);
    navi = call_get_cur_pet_navi();
    scene->Unk_16 = call_get_navi_stat_byte(navi, 0xC);

    /* State byte 0xF is always 2; event-flag test runs when navi==0 but both
     * branches perform the same write, so just store the result. */
    navi = call_get_cur_pet_navi();
    if (navi == 0) {
        call_test_event_flag(1, 0x63); /* EVENT_163 */
    }
    scene->FrameCounter = 2;

    /* Intro chat script: tile-availability check determines index */
    bool tiles_ready;
    u32 script_idx = call_sub_8120D10(0, 2, &tiles_ready);
    if (!tiles_ready) {
        scene->JumpOffset02 = 0x14;
        call_chatbox_script(A_eTextScript201BF20, script_idx);
    } else if (scene->TextParam != 2) {
        call_chatbox_script(A_eTextScript201BF20, 0);
    }

    call_chatbox_set_flags(0x40);

    /* Draw background layers */
    call_sub_812741C();
    call_draw_scene_section();
    call_sub_81275C8();
    call_bg_copy_tile_block();
    call_sub_8127638();
    call_sub_8127718();
    call_draw_8x8_block3();
    call_sub_81273B4();
    call_sub_81273F0();
    call_sub_8127060();

    /* Tile-set pointers into scene struct (+0x40, +0x44) */
    u32 bg0, bg1;
    call_get_tileset_ptrs(&bg0, &bg1);
    scene->TransferPosition = bg0 + 0x38;
    scene->PieceShapePtr = bg1 + 0x50;

    /* Final scene object setup and fade-in */
    call_sub_80465A0(A_byte_8126B1C);
    call_set_screen_fade_sub_8126B6C(8, 0x10);
}

/* battle_petNaviDisplayInit_8126B6C(r5 = scene struct, r10 = toolkit) -> all regs/flags from callees */
Next battle_petNaviDisplayInit_8126B6C(void) {
    pet_navi_scene_init(G(SubMenu, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_petNaviDisplayUpdate_8126CC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_battle_petNaviDisplayUpdate_8126CC0;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_petNaviDisplayUpdate_8126CC0 call_entity_runAllUpdateHandlers_80465BC_battle_petNaviDisplayUpdate_8126CC0(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_petNaviDisplayUpdate_8126CC0){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 calc_entry_address(SubMenu *obj);
/* generated wrapper: battle_petNaviDisplayGetEntryAddr_81278D8 calls its typed function calc_entry_address directly (C values, no guest registers) */
static inline u32 call_sub_81278D8(SubMenu *obj) {
    return calc_entry_address(obj);
}

typedef struct { u32 r5; } call_object_setSpritePosition_8119BE8_result;
/* register form: generated wrapper: object_setSpritePosition_8119BE8 has no typed C interface yet */
static inline call_object_setSpritePosition_8119BE8_result call_object_setSpritePosition_8119BE8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_setSpritePosition_8119BE8);
    return (call_object_setSpritePosition_8119BE8_result){ R5 };
}

typedef struct { u32 r5; } call_sprite_setPositionByStructIndex_811BDFC_result;
u32 set_position_by_struct_index(u32 arg0, u32 arg1, u32 structIndex, u32 r5_entry);
/* register form: generated wrapper: sprite_setPositionByStructIndex_811BDFC runs its typed function set_position_by_struct_index directly (the adapter's statements, no GUEST_CALL) */
static inline call_sprite_setPositionByStructIndex_811BDFC_result call_sprite_setPositionByStructIndex_811BDFC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = set_position_by_struct_index(R0, R1, R2, R5);
    return (call_sprite_setPositionByStructIndex_811BDFC_result){ R5 };
}

typedef struct { u32 r5; } call_sprite_setCoordsIfExists_811B46C_result;
/* register form: generated wrapper: sprite_setCoordsIfExists_811B46C has no typed C interface yet */
static inline call_sprite_setCoordsIfExists_811B46C_result call_sprite_setCoordsIfExists_811B46C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setCoordsIfExists_811B46C);
    return (call_sprite_setCoordsIfExists_811B46C_result){ R5 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_battle_petNaviDisplayUpdate_8126CC0;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_battle_petNaviDisplayUpdate_8126CC0 call_GetCurPETNavi_battle_petNaviDisplayUpdate_8126CC0(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_battle_petNaviDisplayUpdate_8126CC0){ R0, R3 };
}

typedef struct { u32 r0; } call_GetCurPETNaviStatsByte_result;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result call_GetCurPETNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result){ R0 };
}

typedef struct { u32 r0, r4; } call_sub_8123360_result;
bool pet_navi_active(Toolkit *toolkit);
/* register form: generated wrapper: isPetNaviPresent_8123360 runs its typed function pet_navi_active directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8123360_result call_sub_8123360(void) {
    R0 = pet_navi_active(G(Toolkit, R10));
    return (call_sub_8123360_result){ R0, R4 };
}

void registry_set_entry_status(u32 key, u32 flag);
/* generated wrapper: registry_setEntryStatusByKey_8119C74 calls its typed function registry_set_entry_status directly (C values, no guest registers) */
static inline void call_registry_setEntryStatusByKey_8119C74(u32 flag, u32 key) {
    registry_set_entry_status(key, flag);
}

void set_object_state_byte(u32 enable_flag, u32 object_id);
/* generated wrapper: struct_setRecordStatusByKind_811BED4 calls its typed function set_object_state_byte directly (C values, no guest registers) */
static inline void call_sub_811BED4(u32 enable_flag, u32 object_id) {
    set_object_state_byte(enable_flag, object_id);
}

void store_status_byte(u32 flag, u32 target);
/* generated wrapper: battle_petNaviDisplaySetEntryStatus_811B48C calls its typed function store_status_byte directly (C values, no guest registers) */
static inline void call_sub_811B48C(u32 flag, u32 target) {
    store_status_byte(flag, target);
}

typedef struct { u32 r1, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_updateEStructSprites_80465F8_result_battle_petNaviDisplayUpdate_8126CC0;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_petNaviDisplayUpdate_8126CC0 call_battle_updateEStructSprites_80465F8_battle_petNaviDisplayUpdate_8126CC0(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_petNaviDisplayUpdate_8126CC0){ R1, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void build_bcd_tilemap(u32 tile_map, u32 val1, u32 val2, u32 base_id, u32 bg_j, u32 bg_i);
/* generated wrapper: scoreboard_buildScoreBcdTilemap_8120900 calls its typed function build_bcd_tilemap directly (C values, no guest registers) */
static inline void call_scoreboard_buildScoreBcdTilemap_8120900(u32 tile_map, u32 val1, u32 val2, u32 base_id, u32 bg_j, u32 bg_i) {
    build_bcd_tilemap(tile_map, val1, val2, base_id, bg_j, bg_i);
}

typedef struct { u32 r5, r7; } call_sub_8127060_result;
/* register form: generated wrapper: battle_petNaviDisplayDrawRowTiles_8127060 has no typed C interface yet */
static inline call_sub_8127060_result call_sub_8127060_battle_petNaviDisplayUpdate_8126CC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_petNaviDisplayDrawRowTiles_8127060);
    return (call_sub_8127060_result){ R5, R7 };
}

typedef struct { u32 r5, r7; } call_background_drawSceneSection_81275A8_result;
/* register form: generated wrapper: background_drawSceneSection_81275A8 has no typed C interface yet */
static inline call_background_drawSceneSection_81275A8_result call_background_drawSceneSection_81275A8(u32 r5) {
    R5 = r5;
    GUEST_CALL(background_drawSceneSection_81275A8);
    return (call_background_drawSceneSection_81275A8_result){ R5, R7 };
}

typedef struct { u32 r5, r7; } call_bg_copyTileBlockFromStructOffset_8127618_result;
/* register form: generated wrapper: bg_copyTileBlockFromStructOffset_8127618 has no typed C interface yet */
static inline call_bg_copyTileBlockFromStructOffset_8127618_result call_bg_copyTileBlockFromStructOffset_8127618(u32 r5) {
    R5 = r5;
    GUEST_CALL(bg_copyTileBlockFromStructOffset_8127618);
    return (call_bg_copyTileBlockFromStructOffset_8127618_result){ R5, R7 };
}

typedef struct { u32 r5, r7, r8, r9, r10, r11, r12; } call_sub_8127718_result;
/* register form: generated wrapper: chatbox_printPendingChars_8127718 has no typed C interface yet */
static inline call_sub_8127718_result call_sub_8127718_battle_petNaviDisplayUpdate_8126CC0(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_printPendingChars_8127718);
    return (call_sub_8127718_result){ R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r7; } call_bg_Draw8x8TileBlock3FromTable_81277E0_result;
/* register form: generated wrapper: bg_Draw8x8TileBlock3FromTable_81277E0 has no typed C interface yet */
static inline call_bg_Draw8x8TileBlock3FromTable_81277E0_result call_bg_Draw8x8TileBlock3FromTable_81277E0(u32 r5) {
    R5 = r5;
    GUEST_CALL(bg_Draw8x8TileBlock3FromTable_81277E0);
    return (call_bg_Draw8x8TileBlock3FromTable_81277E0_result){ R5, R7 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_chatbox_event163Progress_81273B4_result;
/* register form: generated wrapper: chatbox_event163Progress_81273B4 has no typed C interface yet */
static inline call_chatbox_event163Progress_81273B4_result call_chatbox_event163Progress_81273B4(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(chatbox_event163Progress_81273B4);
    return (call_chatbox_event163Progress_81273B4_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_paintMapEventTileBlock_81273F0_result;
/* register form: generated wrapper: paintMapEventTileBlock_81273F0 has no typed C interface yet */
static inline call_paintMapEventTileBlock_81273F0_result call_paintMapEventTileBlock_81273F0(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(paintMapEventTileBlock_81273F0);
    return (call_paintMapEventTileBlock_81273F0_result){ R5 };
}

/* register form: generated wrapper: pet_drawBattleChipCursorOam_8127374 has no typed C interface yet */
static inline void call_pet_drawBattleChipCursorOam_8127374(u32 r5) {
    R5 = r5;
    GUEST_CALL(pet_drawBattleChipCursorOam_8127374);
}

#define oPetMenu_StateOffset   0x02  /* byte offset into the state handler table */
#define oPetMenu_Cursor        0x0D  /* signed */
#define oPetMenu_PrevCursor    0x0E
#define oPetMenu_CurHP         0x34
#define oPetMenu_MaxHP         0x36
#define oPetMenu_CursorBaseX   0x40
#define oPetMenu_SpriteY       0x44

#define HP_TILE_ATTR_NORMAL    0x81E0
#define HP_TILE_ATTR_LOW       0x91E0

/* Run the current menu state's handler (r5 still holds the menu struct). */
static void run_menu_state_handler(u32 handler, u32 state_offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state_offset;
    GUEST_CALL_ADDR(handler);
}

/* Draw the navi's HP number. It is blank-valued (0 of 0) while isPetNaviPresent_8123360 is false,
 * and uses the warning attribute when HP is at or below a quarter of the maximum. */
static void draw_navi_hp(SubMenu *menu) {
    bool show_hp = call_sub_8123360().r0 != 0;
    u32 digits_arg = (u32)(s8)menu->YesNoCursor + 1;
    u32 cur_hp = 0;
    u32 max_hp = 0;
    u32 tile_attr = HP_TILE_ATTR_NORMAL;

    if (show_hp) {
        cur_hp = menu->CursorRow;
        max_hp = menu->Unk_36;
        if ((max_hp >> 2) >= cur_hp)
            tile_attr = HP_TILE_ATTR_LOW;
    }
    call_scoreboard_buildScoreBcdTilemap_8120900(A_unk_201D720, cur_hp, max_hp,
                                                 tile_attr, digits_arg, 2);
}

/* Per-frame update of the PET navi display: run the menu state, update the
 * sprites, then redraw the HP number and background sections. */
static void update_pet_navi_display(SubMenu *menu) {
    menu->PaletteStep = menu->YesNoCursor;

    u32 state_offset = menu->JumpOffset02;
    run_menu_state_handler(off_8126DC0[state_offset / sizeof(*off_8126DC0)], state_offset);
    call_entity_runAllUpdateHandlers_80465BC_battle_petNaviDisplayUpdate_8126CC0();

    /* position the sprites */
    u32 x = call_sub_81278D8(menu);
    call_object_setSpritePosition_8119BE8(x, menu->PieceShapePtr, 0);
    x = call_sub_81278D8(menu);
    call_sprite_setPositionByStructIndex_811BDFC(x, menu->PieceShapePtr, 5);

    u32 cursor_x = (u32)(s8)menu->YesNoCursor * 8 + menu->TransferPosition;
    call_sprite_setCoordsIfExists_811B46C(cursor_x, menu->PieceShapePtr, 1);

    /* choose which sprites are visible */
    u32 navi = call_GetCurPETNavi_battle_petNaviDisplayUpdate_8126CC0().r0;
    u32 show_cursor = call_GetCurPETNaviStatsByte(navi, 0xE).r0 == 0xFF;

    /* the original branches on the navi here, but both paths do the same thing */
    call_GetCurPETNavi_battle_petNaviDisplayUpdate_8126CC0();
    u32 show_navi = call_sub_8123360().r0 != 0;

    call_registry_setEntryStatusByKey_8119C74(show_navi, 0);
    call_sub_811BED4(show_navi, 5);
    if (call_sub_8123360().r0 == 0)
        show_cursor = 0;
    call_sub_811B48C(show_cursor, 1);

    call_battle_updateEStructSprites_80465F8_battle_petNaviDisplayUpdate_8126CC0();

    /* redraw the HP number and the background pieces */
    draw_navi_hp(menu);
    call_sub_8127060_battle_petNaviDisplayUpdate_8126CC0((u32)(uintptr_t)menu);
    call_background_drawSceneSection_81275A8((u32)(uintptr_t)menu);
    call_bg_copyTileBlockFromStructOffset_8127618((u32)(uintptr_t)menu);
    call_sub_8127718_battle_petNaviDisplayUpdate_8126CC0(menu);
    u32 r7_after_tiles = call_bg_Draw8x8TileBlock3FromTable_81277E0((u32)(uintptr_t)menu).r7;
    call_chatbox_event163Progress_81273B4((u32)(uintptr_t)menu, r7_after_tiles);
    call_paintMapEventTileBlock_81273F0(menu);
    call_pet_drawBattleChipCursorOam_8127374((u32)(uintptr_t)menu);
}

/* battle_petNaviDisplayUpdate_8126CC0(r5 = menu struct); r4-r7 are preserved */
Next battle_petNaviDisplayUpdate_8126CC0(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    update_pet_navi_display(G(SubMenu, menu));
    R4 = saved_r4;
    R5 = menu;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_fadeGuardThenRunState_8126DF8 ── */
/* Chatbox constants: the EFlag bit cleared on fade, and the hidden state value. */
enum {
    CHATBOX_FADE_EFLAG_MASK = 0x40,
    CHATBOX_STATE_HIDDEN = 4,
};

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active_sub_8126DF8(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG(); /* Z clear means fade IS active (returned non-zero) */
}

/* register form: calls chatbox_clear_eFlags2009F38 outside this file, which has no typed C interface yet */
static void clear_chatbox_eflags_sub_8126DF8(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
}

/* register form: calls battle_dispatchNextCmd_81272C4 outside this file, which has no typed C interface yet */
static void tail_call_sub_81272C4(void) {
    GUEST_CALL(battle_dispatchNextCmd_81272C4);
}

/* Clear chatbox state when a screen fade is active, then jump to the battle-state handler. */
static void fade_chatbox_guard(Chatbox *chatbox) {
    if (screen_fade_active_sub_8126DF8()) {
        clear_chatbox_eflags_sub_8126DF8(CHATBOX_FADE_EFLAG_MASK);
        chatbox->CurrLine = CHATBOX_STATE_HIDDEN; /* chatbox state byte: hidden */
    }
    tail_call_sub_81272C4(); /* the battle-state handler takes over the caller's context */
}

/* chatbox_fadeGuardThenRunState_8126DF8(r5 = chatbox struct ptr); the battle-state handler gets the rest of the context unchanged */
Next chatbox_fadeGuardThenRunState_8126DF8(void) {
    fade_chatbox_guard(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── battle_cursorMoveAndDispatchNext_8126E10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_battle_cursorMoveAndDispatchNext_8126E10(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_submenu_ConfirmExitAndFade_811FB64_result;
/* register form: generated wrapper: submenu_ConfirmExitAndFade_811FB64 has no typed C interface yet */
static inline call_submenu_ConfirmExitAndFade_811FB64_result call_submenu_ConfirmExitAndFade_811FB64(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_ConfirmExitAndFade_811FB64);
    return (call_submenu_ConfirmExitAndFade_811FB64_result){ R2, R4, R5, R6, R7, R10 };
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_battle_cursorMoveAndDispatchNext_8126E10(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_cursorMoveAndDispatchNext_8126E10(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r4, r5, r6, r7; bool z, n; } call_battle_menuOpenScreenFade_result;
/* register form: generated wrapper: battle_menuOpenScreenFade has no typed C interface yet */
static inline call_battle_menuOpenScreenFade_result call_battle_menuOpenScreenFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_menuOpenScreenFade);
    return (call_battle_menuOpenScreenFade_result){ R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorLeftRight_811FA0C_result;
/* register form: generated wrapper: menu_moveCursorLeftRight_811FA0C has no typed C interface yet */
static inline call_menu_moveCursorLeftRight_811FA0C_result call_menu_moveCursorLeftRight_811FA0C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorLeftRight_811FA0C);
    return (call_menu_moveCursorLeftRight_811FA0C_result){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_cursorMoveAndDispatchNext_8126E10;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_cursorMoveAndDispatchNext_8126E10 call_PlaySoundEffect_battle_cursorMoveAndDispatchNext_8126E10(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_cursorMoveAndDispatchNext_8126E10){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r8, r9, r10, r12; } call_menu_adjustCursorOrValue_811F7F8_result;
/* register form: generated wrapper: menu_adjustCursorOrValue_811F7F8 has no typed C interface yet */
static inline call_menu_adjustCursorOrValue_811F7F8_result call_menu_adjustCursorOrValue_811F7F8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return (call_menu_adjustCursorOrValue_811F7F8_result){ R4, R5, R8, R9, R10, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; bool z, n, c, v; } call_battle_dispatchNextCmd_81272C4_result;
/* register form: generated wrapper: battle_dispatchNextCmd_81272C4 has no typed C interface yet */
static inline call_battle_dispatchNextCmd_81272C4_result call_battle_dispatchNextCmd_81272C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchNextCmd_81272C4);
    return (call_battle_dispatchNextCmd_81272C4_result){ R0, R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Registers carried through battle_cursorMoveAndDispatchNext_8126E10
 * (r5 menu object, r8/r9/r12 cursor scratch, r10 toolkit). */
typedef struct {
    SubMenu *r5;
    u32 r8;
    u32 r9;
    Toolkit *r10;
    u32 r12;
} CursorMenuRegs;

/* Reads the low-sensitivity held buttons through the toolkit's joypad pointer. */
static u16 joypad_held_low_sensitivity(Toolkit *toolkit) {
    Joypad *joypad = toolkit->JoypadPtr;
    return joypad->LowSensitivityHeld;
}

/* Handles Start+B (leave the menu), left/right cursor moves, the
 * "value 1" cursor adjustment, and finally dispatches the next command.
 * r2 is the entry value, passed on to the exit screen. */
static CursorMenuRegs cursor_move_and_dispatch(u32 r2, CursorMenuRegs s) {
    /* True when the original reaches its final "cursor state == 1" check. */
    bool check_cursor_state = false;

    if (!call_IsButtonPressed_battle_cursorMoveAndDispatchNext_8126E10(JOYPAD_START | JOYPAD_B)) {
        /* Start+B: leave the menu and fade out. */
        call_submenu_ConfirmExitAndFade_811FB64_result exit_result =
            call_submenu_ConfirmExitAndFade_811FB64(8, r2, (u32)(uintptr_t)s.r5);
        s.r5 = G(SubMenu, exit_result.r5);
        s.r10 = G(Toolkit, exit_result.r10);
        call_chatbox_set_eFlags2009F38_battle_cursorMoveAndDispatchNext_8126E10(0x40);
        check_cursor_state = true;
    } else if (s.r5->TextParam == 2 || !call_chatbox_mask_eFlags2009F38_battle_cursorMoveAndDispatchNext_8126E10(0x80)) {
        /* Cursor navigation is allowed here. */
        call_battle_menuOpenScreenFade_result fade = call_battle_menuOpenScreenFade((u32)(uintptr_t)s.r5);
        s.r5 = G(SubMenu, fade.r5);

        if (fade.z) {
            u16 held = joypad_held_low_sensitivity(s.r10);
            u8 cursor_field = s.r5->TextParam;
            u8 select_field = s.r5->FrameCounter;
            call_menu_moveCursorLeftRight_811FA0C_result move =
                call_menu_moveCursorLeftRight_811FA0C(held, select_field, 2, cursor_field,
                                                      fade.r4, (u32)(uintptr_t)s.r5, fade.r6, fade.r7);
            s.r5 = G(SubMenu, move.r5);
            s.r10 = G(Toolkit, move.r10);

            /* Remember the previous cursor value, then store the new one if it changed. */
            u8 old_cursor = s.r5->TextParam;
            s.r5->ExitFlags = old_cursor;
            if (move.r0 != old_cursor) {
                s.r5->TextParam = move.r0;
                call_PlaySoundEffect_result_battle_cursorMoveAndDispatchNext_8126E10 sound =
                    call_PlaySoundEffect_battle_cursorMoveAndDispatchNext_8126E10(SOUND_SELECT_7A, move.r2);
                s.r5 = G(SubMenu, sound.r5);
                s.r10 = G(Toolkit, sound.r10);
                s.r5->JumpOffset02 = 0x10;
                call_chatbox_set_eFlags2009F38_battle_cursorMoveAndDispatchNext_8126E10(0x40);
            } else {
                check_cursor_state = true;
            }
        }
    } else {
        check_cursor_state = true;
    }

    /* If the cursor is in state 1, let the cursor-value menu handle the input. */
    if (check_cursor_state && s.r5->TextParam == 1) {
        u16 held = joypad_held_low_sensitivity(s.r10);
        call_menu_adjustCursorOrValue_811F7F8_result adjust =
            call_menu_adjustCursorOrValue_811F7F8(held, 0x44, 0, 0, (u32)(uintptr_t)s.r5);
        s.r5 = G(SubMenu, adjust.r5);
        s.r8 = adjust.r8;
        s.r9 = adjust.r9;
        s.r10 = G(Toolkit, adjust.r10);
        s.r12 = adjust.r12;
    }

    /* Always finish by dispatching the next battle command. */
    call_battle_dispatchNextCmd_81272C4_result next = call_battle_dispatchNextCmd_81272C4((u32)(uintptr_t)s.r5);
    s.r5 = G(SubMenu, next.r5);
    return s;
}

/* Thin adapter: the typed function does all the work. */
Next battle_cursorMoveAndDispatchNext_8126E10(void) {
    CursorMenuRegs out = cursor_move_and_dispatch(R2, (CursorMenuRegs){G(SubMenu, R5), R8, R9, G(Toolkit, R10), R12});
    R5 = (u32)(uintptr_t)out.r5;
    R8 = out.r8;
    R9 = out.r9;
    R10 = (u32)(uintptr_t)out.r10;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battle_markSuspendDuringFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_markSuspendDuringFade(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_dispatchNextCmd_81272C4_result_battle_markSuspendDuringFade;
/* register form: generated wrapper: battle_dispatchNextCmd_81272C4 has no typed C interface yet */
static inline call_battle_dispatchNextCmd_81272C4_result_battle_markSuspendDuringFade call_battle_dispatchNextCmd_81272C4_battle_markSuspendDuringFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchNextCmd_81272C4);
    return (call_battle_dispatchNextCmd_81272C4_result_battle_markSuspendDuringFade){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_markSuspendDuringFade: when no screen fade is running (the original's
 * beq skips the block when Z is set), set the suspend bit in the object's status
 * word and set its state byte to 8. Then dispatch the next command.
 * Returns the r5 that battle_dispatchNextCmd_81272C4 leaves behind. */
#define OBJ_STATUS_WORD   0xC   /* u32 status flags of the battle object */
#define OBJ_STATE_BYTE    0x1   /* u8 state of the battle object */
#define STATUS_SUSPEND    0x1u  /* bit set while suspended during a fade */
#define STATE_SUSPENDED   8u

static u32 mark_suspend_during_fade(u32 obj) {
    bool fade = call_IsScreenFadeActive_battle_markSuspendDuringFade();

    if (!fade) {
        ST32(obj + OBJ_STATUS_WORD, LD32(obj + OBJ_STATUS_WORD) | STATUS_SUSPEND);
        ST8(obj + OBJ_STATE_BYTE, STATE_SUSPENDED);
    }

    return call_battle_dispatchNextCmd_81272C4_battle_markSuspendDuringFade(obj).r5;
}

/* battle_markSuspendDuringFade(r5 = object) -> r5 */
Next battle_markSuspendDuringFade(void) {
    R5 = mark_suspend_during_fade(R5);
    RETURN_TO_CALLER();
}

/* ── battle_cmdWaitForScreenFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive_battle_cmdWaitForScreenFade(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_dispatchNextCmd_81272C4_result_battle_cmdWaitForScreenFade;
/* register form: generated wrapper: battle_dispatchNextCmd_81272C4 has no typed C interface yet */
static inline call_battle_dispatchNextCmd_81272C4_result_battle_cmdWaitForScreenFade call_battle_dispatchNextCmd_81272C4_battle_cmdWaitForScreenFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchNextCmd_81272C4);
    return (call_battle_dispatchNextCmd_81272C4_result_battle_cmdWaitForScreenFade){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_cmdWaitForScreenFade: while the screen fade is running, mark the
 * battle object as waiting (bit 1 of the word at +0xC) and set its state to 8
 * at +1. Either way, hand off to the next battle command dispatcher. */
static void wait_for_screen_fade(u32 battleObj) {
    if (!call_IsScreenFadeActive_battle_cmdWaitForScreenFade().z) {   /* Z clear: a fade is in progress */
        u32 flags = LD32(battleObj + 0xC);
        ST32(battleObj + 0xC, flags | 2);
        ST8(battleObj + 1, 8);
    }
    call_battle_dispatchNextCmd_81272C4_battle_cmdWaitForScreenFade(battleObj);
}

/* battle_cmdWaitForScreenFade (08126EA4): r5 = battle object.
 * Flags and result registers come from the dispatcher call, as in the original. */
Next battle_cmdWaitForScreenFade(void) {
    wait_for_screen_fade(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_stepSlideToSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38_submenu_stepSlideToSelection(u32 mask) {
    clear_eflags_bits(mask);
}

typedef struct { u32 r5; } call_chatbox_8040818_result_submenu_stepSlideToSelection;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_submenu_stepSlideToSelection call_chatbox_8040818_submenu_stepSlideToSelection(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_submenu_stepSlideToSelection){ R5 };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_submenu_stepSlideToSelection(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r1, r4, r5, r6, r7; bool z, n; } call_petNaviTryGiveElementFolder_8120D10_result;
/* register form: generated wrapper: petNaviTryGiveElementFolder_8120D10 has no typed C interface yet */
static inline call_petNaviTryGiveElementFolder_8120D10_result call_petNaviTryGiveElementFolder_8120D10(u32 r0) {
    R0 = r0;
    GUEST_CALL(petNaviTryGiveElementFolder_8120D10);
    return (call_petNaviTryGiveElementFolder_8120D10_result){ R1, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5, r6, r7; } call_submenu_runTextScript_result;
/* register form: generated wrapper: submenu_runTextScript has no typed C interface yet */
static inline call_submenu_runTextScript_result call_submenu_runTextScript(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(submenu_runTextScript);
    return (call_submenu_runTextScript_result){ R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r6, r7; bool z, n, c, v; } call_call_sub_3005EBA_result_submenu_stepSlideToSelection;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_submenu_stepSlideToSelection call_call_sub_3005EBA_submenu_stepSlideToSelection(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_submenu_stepSlideToSelection){ R0, R1, R2, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Submenu slide: field offsets and the slide stop for each selection. */
#define SUBMENU_STATE            0x02   /* u8: set to 4 once a slide finishes */
#define SUBMENU_SLIDE_X          0x0D   /* s8: current slide position, moves 2 units per frame */
#define SUBMENU_SELECTION_submenu_stepSlideToSelection        0x10   /* u8: selection currently shown */
#define SUBMENU_SELECTION_TARGET 0x11   /* u8: selection the cursor is moving to */

/* Runs the action for the selection the slide has just reached. Returns the
 * menu pointer that receives the state update: an action may return a
 * different one (the original reuses whatever r5 the callee hands back). */
static Rec_runArrivedSelection_menu *runArrivedSelection(Rec_runArrivedSelection_menu *menu) {
    call_chatbox_clear_eFlags2009F38_submenu_stepSlideToSelection(0x40);

    /* Selection 2 opens its own screen. */
    if (menu->unk_10 == 2) {
        return G(Rec_runArrivedSelection_menu, call_chatbox_8040818_submenu_stepSlideToSelection().r5);
    }

    /* Only proceed when the mask check reports the item is not masked. */
    if (!call_chatbox_mask_eFlags2009F38_submenu_stepSlideToSelection(0x80)) {
        return menu;
    }

    /* Try to hand out the element folder; fall back to choice 0 if it was not given. */
    call_petNaviTryGiveElementFolder_8120D10_result navi =
        call_petNaviTryGiveElementFolder_8120D10(0);
    u32 chosen = navi.z ? 0 : navi.r1;
    return G(Rec_runArrivedSelection_menu, call_submenu_runTextScript(chosen, navi.r4, navi.r5).r5);
}

/* Moves the selection cursor one step toward its target. When the slide reaches
 * the stop for the current selection, runs that selection's action and marks the
 * menu as finished. Always redraws the two cursor sprites. Returns the menu
 * pointer unchanged. */
static u32 slideStepToSelection(Rec_runArrivedSelection_menu *menu) {
    s32 slide = (s8)menu->unk_0D;
    u32 selection = menu->unk_10;
    u32 target = menu->unk_11;

    /* Step toward the target. */
    if (target < selection)
        slide -= 2;
    else
        slide += 2;
    menu->unk_0D = slide;

    /* Stop offsets per selection: 0 -> 0, 1 -> -32, 2 -> -64. */
    if (byte_8126F34[selection] == slide) {
        u32 owner = (u32)(uintptr_t)runArrivedSelection(menu);
        ST8(owner + SUBMENU_STATE, 4);
    }

    /* Redraw the cursor sprites. */
    call_call_sub_3005EBA_submenu_stepSlideToSelection(0, 2, 2, 0, 0x20, 0xD);
    call_call_sub_3005EBA_submenu_stepSlideToSelection(0, 2, 3, 0, 0x20, 0xA);
    return (u32)(uintptr_t)menu;
}

Next submenu_stepSlideToSelection(void) {
    /* The original pops r4, r6 and r7 back to their entry values, and the
     * helper calls above overwrite them, so restore them after the call. */
    u32 entryR4 = R4;
    u32 entryR6 = R6;
    u32 entryR7 = R7;
    R5 = slideStepToSelection(G(Rec_runArrivedSelection_menu, R5));
    R4 = entryR4;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── sub_8126F40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_8126F40;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_8126F40 call_IsScreenFadeActive_sub_8126F40(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_8126F40){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38_sub_8126F40(u32 mask) {
    clear_eflags_bits(mask);
}

u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct { bool z; bool n; } call_chatbox_mask_eFlags2009F38_result_sub_8126F40;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_sub_8126F40 call_chatbox_mask_eFlags2009F38_sub_8126F40(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_sub_8126F40){ result == 0, (s32)result < 0 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_8126F40;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8126F40 call_SetScreenFade_sub_8126F40(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8126F40){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 hide_chatbox_visible(Toolkit *toolkit);
typedef struct { bool z; bool n; } call_chatbox_8040818_result_sub_8126F40;
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline call_chatbox_8040818_result_sub_8126F40 call_chatbox_8040818_sub_8126F40(void) {
    u32 result = hide_chatbox_visible(&eToolkit);
    return (call_chatbox_8040818_result_sub_8126F40){ result == 0, (s32)result < 0 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_result_sub_8126F40;
/* register form: generated wrapper: chatbox_runScript_803FD9C has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_result_sub_8126F40 call_chatbox_runScript_803FD9C_sub_8126F40(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C);
    return (call_chatbox_runScript_803FD9C_result_sub_8126F40){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the chatbox state block in r5 */
enum {
    CHATBOX_STEP    = 0x02,  /* u8: current step of the chatbox state machine */
    CHATBOX_KIND    = 0x10,  /* u8 */
    CHATBOX_PENDING = 0x3A,  /* u16 */
};

/* Value of CHATBOX_PENDING that ends the chatbox with a screen fade */
enum { CHATBOX_PENDING_FADE_OUT = 0x1010 };

/* Condition flags the original leaves behind on the path taken */
typedef struct {
    bool n, z, c, v;
} ExitFlags8126F40;

/* The same flags, encoded as operands for one CMP (for C/V) and one NZ update */
typedef struct {
    u32 cmp_lhs, cmp_rhs, nz_value_sub_8126F40;
} FlagSources8126F40;

/* register form: chatbox_8040818 takes no r1 argument and can return with r1
 * untouched, so the compare constant the original holds in r1 must be there
 * before the call for r1 to come out the same. */
static void keep_compare_value_in_r1(u32 value) {
    R1 = value;
}

static FlagSources8126F40 encode_flags_8126F40(ExitFlags8126F40 flags) {
    FlagSources8126F40 src;

    if (flags.c && flags.v) {
        src.cmp_lhs = 0x80000000;
        src.cmp_rhs = 1;
    } else if (flags.c) {
        src.cmp_lhs = 0;
        src.cmp_rhs = 0;
    } else if (flags.v) {
        src.cmp_lhs = 0x7FFFFFFF;
        src.cmp_rhs = 0xFFFFFFFF;
    } else {
        src.cmp_lhs = 0;
        src.cmp_rhs = 1;
    }

    if (flags.z)
        src.nz_value_sub_8126F40 = 0;
    else if (flags.n)
        src.nz_value_sub_8126F40 = 0x80000000;
    else
        src.nz_value_sub_8126F40 = 1;

    return src;
}

/* Once no screen fade is running and chatbox flag 8 is set, advance the chatbox:
 * either fade the screen and close up, or run the follow-up text script. */
static ExitFlags8126F40 advance_chatbox_after_fade(u32 r4, u32 chatbox) {
    call_IsScreenFadeActive_result_sub_8126F40 fade = call_IsScreenFadeActive_sub_8126F40();
    if (fade.z)
        return (ExitFlags8126F40){ fade.n, fade.z, fade.c, fade.v };

    call_chatbox_clear_eFlags2009F38_sub_8126F40(0x40);
    call_chatbox_mask_eFlags2009F38_result_sub_8126F40 ready = call_chatbox_mask_eFlags2009F38_sub_8126F40(8);
    if (ready.z)
        return (ExitFlags8126F40){ ready.n, ready.z, fade.c, fade.v };

    if (LD16(chatbox + CHATBOX_PENDING) == CHATBOX_PENDING_FADE_OUT) {
        call_SetScreenFade_result_sub_8126F40 started = call_SetScreenFade_sub_8126F40(0xC, 0x10);
        /* SetScreenFade hands back r5, so store through its value */
        ST8(started.r5 + CHATBOX_STEP, 0x18);
        call_chatbox_8040818_result_sub_8126F40 closed = call_chatbox_8040818_sub_8126F40();
        return (ExitFlags8126F40){ closed.n, closed.z, started.c, started.v };
    }

    ST8(chatbox + CHATBOX_STEP, 4);
    if (LD8(chatbox + CHATBOX_KIND) == 2) {
        keep_compare_value_in_r1(CHATBOX_PENDING_FADE_OUT);
        call_chatbox_8040818_result_sub_8126F40 closed = call_chatbox_8040818_sub_8126F40();
        /* carry/overflow are still those of the equal "kind == 2" compare */
        return (ExitFlags8126F40){ closed.n, closed.z, true, false };
    }

    call_chatbox_runScript_803FD9C_result_sub_8126F40 script =
        call_chatbox_runScript_803FD9C_sub_8126F40(A_eTextScript201BF20, 0, r4, chatbox);
    return (ExitFlags8126F40){ script.n, script.z, script.c, script.v };
}

static FlagSources8126F40 run_sub_8126F40(u32 r4, u32 chatbox) {
    return encode_flags_8126F40(advance_chatbox_after_fade(r4, chatbox));
}

/* sub_8126F40(r4, r5 = chatbox state) -> flags; registers are as the last callee left them */
Next sub_8126F40(void) {
    FlagSources8126F40 flags = run_sub_8126F40(R4, R5);
    SET_FLAGS_CMP(flags.cmp_lhs, flags.cmp_rhs);
    SET_FLAGS_NZ(flags.nz_value_sub_8126F40);
    RETURN_TO_CALLER();
}

/* ── t3_clearWhileScreenFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_t3_clearWhileScreenFade;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_t3_clearWhileScreenFade call_IsScreenFadeActive_t3_clearWhileScreenFade(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_t3_clearWhileScreenFade){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the three state bytes while a screen fade is active. */
static void clear_while_screen_fade(Rec_clear_while_screen_fade_state *state) {
    if (call_IsScreenFadeActive_t3_clearWhileScreenFade().z)
        return;

    state->unk_01 = 0;
    state->unk_02 = 0;
    state->unk_03 = 0;
}

Next t3_clearWhileScreenFade(void) {
    clear_while_screen_fade(G(Rec_clear_while_screen_fade_state, R5));
    RETURN_TO_CALLER();
}

/* ── pet_saveDialogUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_pet_saveDialogUpdate;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_pet_saveDialogUpdate call_IsScreenFadeActive_pet_saveDialogUpdate(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_pet_saveDialogUpdate){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_pet_saveDialogUpdate;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_pet_saveDialogUpdate call_chatbox_mask_eFlags2009F38_pet_saveDialogUpdate(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_pet_saveDialogUpdate){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2; } call_chatbox_clear_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_clear_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_clear_eFlags2009F38_result call_chatbox_clear_eFlags2009F38_pet_saveDialogUpdate(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
    return (call_chatbox_clear_eFlags2009F38_result){ R2 };
}

typedef struct { bool z, n; } call_TestEventFlagFromImmediate_result_pet_saveDialogUpdate;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_pet_saveDialogUpdate call_TestEventFlagFromImmediate_pet_saveDialogUpdate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_pet_saveDialogUpdate){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_submenu_runTextScript_result_pet_saveDialogUpdate;
/* register form: generated wrapper: submenu_runTextScript has no typed C interface yet */
static inline call_submenu_runTextScript_result_pet_saveDialogUpdate call_submenu_runTextScript_pet_saveDialogUpdate(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(submenu_runTextScript);
    return (call_submenu_runTextScript_result_pet_saveDialogUpdate){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets into the PET submenu's state block (r5). */
enum {
    SAVE_MENU_STATE_1 = 1,
    SAVE_MENU_STATE_2 = 2,
    SAVE_MENU_STATE_3 = 3,
};

enum {
    SAVE_DIALOG_NEXT_STEP = 0x14,
    SAVE_SCRIPT_NORMAL = 0x35,
    SAVE_SCRIPT_COMM_SAVE_DISABLED = 0x39,
};

/* Once IsScreenFadeActive reports a non-zero result, reset the submenu's state bytes.
 * Returns what the original leaves in r0. */
static u32 save_dialog_wait_for_fade(Rec_save_dialog_wait_for_fade_menu *menu) {
    call_IsScreenFadeActive_result_pet_saveDialogUpdate fade = call_IsScreenFadeActive_pet_saveDialogUpdate();

    if (fade.z)
        return fade.r0;

    menu->unk_01 = 0;
    menu->unk_02 = 0;
    menu->unk_03 = 0;
    return 0;
}

/* register form: the script id is also left in r6, which is live across the call to
 * submenu_runTextScript and visible to the caller afterwards. */
static void run_save_script(u32 script, u32 r4, u32 menu) {
    R6 = script;
    call_submenu_runTextScript_pet_saveDialogUpdate(script, r4, menu);
}

/* When the chatbox raises flag 8, acknowledge it, advance the dialog and run the
 * save text script (a different one if saving is disabled during PET comm). */
static void save_dialog_start_script(u32 r4, SubMenu *menu) {
    u32 script;

    if (call_chatbox_mask_eFlags2009F38_pet_saveDialogUpdate(8).z)
        return;

    call_chatbox_clear_eFlags2009F38_pet_saveDialogUpdate(0x40);
    menu->JumpOffset02 = SAVE_DIALOG_NEXT_STEP;

    script = SAVE_SCRIPT_NORMAL;
    if (!call_TestEventFlagFromImmediate_pet_saveDialogUpdate(EVENT_PET_COMM_SAVE_DISABLED >> 8,
                                         EVENT_PET_COMM_SAVE_DISABLED & 0xFF).z)
        script = SAVE_SCRIPT_COMM_SAVE_DISABLED;

    run_save_script(script, r4, (u32)(uintptr_t)menu);
}

/* pet_saveDialogUpdate(r5 = submenu state) */
Next pet_saveDialogUpdate(void) {
    R0 = save_dialog_wait_for_fade(G(Rec_save_dialog_wait_for_fade_menu, R5));
    SET_FLAGS_NZ(0); /* Z set, N clear on both paths; C and V come from the fade check */
    RETURN_TO_CALLER();
}

/* loc_8126FC4(r4, r5 = submenu state) */
Next loc_8126FC4(void) {
    save_dialog_start_script(R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── pet_menuScreenTick_8126FF0 ── */
/* register form: calls entity_runAllUpdateHandlers_80465BC outside this file, which has no typed C interface yet */
static void run_all_entity_updates(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
}

/* register form: calls isPetNaviPresent_8123360 outside this file, which has no typed C interface yet */
static bool fade_start_pending(void) {
    GUEST_CALL(isPetNaviPresent_8123360);
    return R0 != 0;
}

/* register form: calls struct_setRecordStatusByKind_811BED4 outside this file, which has no typed C interface yet */
static void begin_fade_transition(u32 arg0, u32 arg1) {
    R0 = arg0;
    R1 = arg1;
    GUEST_CALL(struct_setRecordStatusByKind_811BED4);
}

/* register form: calls battle_updateEStructSprites_80465F8 outside this file, which has no typed C interface yet */
static void menu_draw(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
}

/* register form: calls battle_dispatchNextCmd_81272C4 outside this file, which has no typed C interface yet */
static void menu_anim_tick(void) {
    GUEST_CALL(battle_dispatchNextCmd_81272C4);
}

/* register form: calls pet_drawBattleChipCursorOam_8127374 outside this file, which has no typed C interface yet */
static void menu_state_tick(void) {
    GUEST_CALL(pet_drawBattleChipCursorOam_8127374);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool is_fading(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();  /* Z set → fade not active */
}

/* register form: calls chatbox_clear_eFlags2009F38 outside this file, which has no typed C interface yet */
static void clear_chatbox_eflags(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
}

/* register form: calls link_resetHardwareAndClearLinkBuffers_81440D8 outside this file, which has no typed C interface yet */
static void sub_81440D8_call(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
}

/* register form: calls battle_resetEStructRecords_8046664 outside this file, which has no typed C interface yet */
static void sub_8046664_call(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
}

/* register form: calls ClearEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void clear_event_flag(u32 page, u32 index) {
    R0 = page;
    R1 = index;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* register form: calls chatbox_8040818 outside this file, which has no typed C interface yet */
static void show_pet_chatbox(u32 sub, u32 state_flags) {
    R1 = sub;
    R2 = state_flags;
    GUEST_CALL(chatbox_8040818);
}

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_bytes(u32 dst, u32 size) {
    R0 = dst;
    R1 = size;
    GUEST_CALL(ZeroFillByWord);
}

/* register form: calls pet_menuExitToMap_811F708 outside this file, which has no typed C interface yet */
static void pet_exit_to_map(void) {
    GUEST_CALL(pet_menuExitToMap_811F708);
}

/* One tick of the pet-menu screen: update entities, advance fade, and
 * dispatch the current dialogue/choice based on the battle-state flags.
 *
 * battle_state: pointer to the current menu battle-state block
 *   +0x00 (u8) : dialogue result byte (written here)
 *   +0x0C (u32) : bit flags – bit 0 = "first choice", bit 1 = "second choice",
 *                 neither = user exited
 * toolkit:       pointer to the global Toolkit (used for SubmenuPtr) */
static void pet_menu_screen_tick(Rec_pet_menu_screen_tick_battle_state *battle_state, Toolkit *toolkit) {
    run_all_entity_updates();

    /* Start a fade transition if one hasn't been initiated yet */
    if (!fade_start_pending())
        begin_fade_transition(0, 5);

    menu_draw();
    menu_anim_tick();
    menu_state_tick();

    /* Only process dialogue when the screen fade is actively in progress */
    if (!is_fading())
        return;

    clear_chatbox_eflags(0x40);
    sub_81440D8_call();
    sub_8046664_call();

    /* Clear event flag 0x1713 (page 0x17, bit 0x13) */
    clear_event_flag(0x17, 0x13);

    u32 flags = battle_state->unk_0C;
    u8 result;

    if (flags & 1) {
        result = 0x24;
        show_pet_chatbox(1, flags);
    } else if (flags & 2) {
        result = 0x2C;
        show_pet_chatbox(2, flags);
    } else {
        /* Neither choice flag set – user backed out, return to map */
        pet_exit_to_map();
        return;
    }

    clear_chatbox_eflags(0x40);

    /* Clear the submenu buffer (128 bytes) */
    SubMenu *submenu = toolkit->SubmenuPtr;
    zero_fill_bytes((uintptr_t)submenu, 0x80);

    /* Record the dialogue/choice result */
    battle_state->unk_00 = result;
}

/* pet_menuScreenTick_8126FF0(r5 = battle_state ptr, r10 = toolkit ptr) -> (flags, r0-r4 from callees) */
Next pet_menuScreenTick_8126FF0(void) {
    pet_menu_screen_tick(G(Rec_pet_menu_screen_tick_battle_state, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_petNaviDisplayDrawRowTiles_8127060 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r6, r7; bool c, v; } call_CopyBackgroundTiles_result_sub_8127060;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_8127060 call_CopyBackgroundTiles_sub_8127060(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_8127060){ R1, R2, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bundle of registers the original frame preserves via push/pop. We pass
 * them through the typed function so the call wrappers (which write r4/r5
 * as call arguments and let CopyBackgroundTiles clobber them) cannot leak
 * stale values out past the function. */
typedef struct { u32 r4; u32 r5; u32 r6; u32 r7; u32 r10; } PreservedRegs;

/* CopyBackgroundTiles on the five slots that make up one row of the folder
 * list. The first copy draws the 30x20 folder-name banner at absolute
 * (0,0). The next four are icon strips whose horizontal position is
 * offset by the column byte (offset 0xD) of the row-descriptor record
 * that was passed in r5. */
static PreservedRegs copy_list_row_tiles(u32 r4_in, SubMenu *row_ptr, u32 r6_in, u32 r7_in, u32 r10_in) {
    (void)r4_in; (void)r6_in; (void)r7_in; (void)r10_in;

    /* Folder-name banner: 30x20 tiles from tile-block 1 at (0,0). */
    call_CopyBackgroundTiles_sub_8127060(0, 0, 1, A_eTextScript201BA20, 0x1E, 0x14);

    /* Icon strip #1: column + 0x0F, 2x2 tiles. */
    s8 col = (s8)row_ptr->YesNoCursor;
    call_CopyBackgroundTiles_sub_8127060(col + 0x0F, 2, 2, A_unk_201CF20, 0x0E, 0x0A);

    /* Icon strip #2: column + 0x22, 2x2 tiles. */
    col = (s8)row_ptr->YesNoCursor;
    call_CopyBackgroundTiles_sub_8127060(col + 0x22, 2, 2, A_unk_201D120, 0x0E, 0x0A);

    /* Icon strip #3: column + 0x30, 2x2 tiles (one column narrower). */
    col = (s8)row_ptr->YesNoCursor;
    call_CopyBackgroundTiles_sub_8127060(col + 0x30, 2, 2, A_unk_201D320, 0x0D, 0x0A);

    /* Icon strip #4: column + 1, 4x2 tiles (wider). */
    col = (s8)row_ptr->YesNoCursor;
    call_CopyBackgroundTiles_sub_8127060(col + 1, 4, 2, A_unk_201D520, 0x0C, 8);

    return (PreservedRegs){ r4_in, (u32)(uintptr_t)row_ptr, r6_in, r7_in, r10_in };
}

/* battle_petNaviDisplayDrawRowTiles_8127060(r5 = row-descriptor record, r10) -> r5, r7 preserved */
Next battle_petNaviDisplayDrawRowTiles_8127060(void) {
    PreservedRegs p = copy_list_row_tiles(R4, G(SubMenu, R5), R6, R7, R10);
    R4  = p.r4;
    R5  = p.r5;
    R6  = p.r6;
    R7  = p.r7;          /* output: r7 = entry r5 ("mov r7, r5"), untouched otherwise */
    R10 = p.r10;
    RETURN_TO_CALLER();
}

/* ── initTitleScreens_81270D0 ── */
/* register form: calls getKeyedTableEntry_811FB84 outside this file, which has no typed C interface yet */
static u32 sub_811FB84_call(u32 src_addr, u32 size) {
    R0 = src_addr;
    R1 = size;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return R0;
}

/* register form: calls decompAndCopyData outside this file, which has no typed C interface yet */
static void decompAndCopyData_call(u32 *initRefs) {
    R0 = (u32)(uintptr_t)initRefs;
    GUEST_CALL(decompAndCopyData);
}

void decompress_navi_graphic(u32 bank_table, u8 *dest_buf, u32 *out_buf);
/* generated wrapper: battle_loadTileGridByNavi_8123300 calls its typed function decompress_navi_graphic directly (C values, no guest registers) */
static inline void call_sub_8123300_call(u32 script_table, u8 *dst, u32 *decomp_buf) {
    decompress_navi_graphic(script_table, dst, decomp_buf);
}

/* Build the unknown_20096E0 dispatch table by reading the per-entry header
 * (a source/size pair from off_8127160), inflating it through getKeyedTableEntry_811FB84, and
 * copying the 12 bytes that follow into the table. Then run the two
 * decompAndCopyData initializers and finally battle_loadTileGridByNavi_8123300 with the script list. */
static void build_dispatch_table_and_init(void) {
    u32 dst = A_eDecompInitRefsBuffer;
    u32 src = A_off_8127160;
    u32 dst_off = 0;
    u32 src_off = 0;

    while (src_off < 0x20) {
        u32 src_addr = LD32(src + src_off);
        src_off += 4;
        u32 src_size = LD32(src + src_off);
        src_off += 4;

        u32 inflated = sub_811FB84_call(src_addr, src_size);
        ST32(dst + dst_off, inflated);
        dst_off += 4;

        for (u32 i = 0; i < 2; i++) {
            u32 v = LD32(src + src_off);
            ST32(dst + dst_off, v);
            dst_off += 4;
            src_off += 4;
        }
    }
    ST32(dst + dst_off, 0);

    decompAndCopyData_call(eDecompInitRefsBuffer);
    decompAndCopyData_call(byte_8127188);

    call_sub_8123300_call(A_off_8127120, eTextScript201BF20, G(u32, A_eDecompBuffer2013A00));
}

/* initTitleScreens_81270D0: initialize the unknown_20096E0 dispatch table and the
 * text-script/decompression tables used by the title screens. */
Next initTitleScreens_81270D0(void) {
    build_dispatch_table_and_init();
    RETURN_TO_CALLER();
}

/* ── battle_menuOpenScreenFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_menuOpenScreenFade(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

typedef struct { u32 r5; } call_SetScreenFade_result_battle_menuOpenScreenFade;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_menuOpenScreenFade call_SetScreenFade_battle_menuOpenScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_menuOpenScreenFade){ R5 };
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C(void) {
    return chatbox_get_state();
}

/* TestEventFlagFromImmediate with r0 = 0 (the movflag macro): true when the flag is set. */
static bool event_flag_set_battle_menuOpenScreenFade(u32 flag) {
    return !call_TestEventFlagFromImmediate(0, flag);
}

/* Sets up the battle menu screen fade and writes the fade mode byte at status_ptr + 2.
 * Returns 1 when the fade was set up, 0 when the chatbox check fails (nothing is written). */
static u32 battle_menu_open_fade(SubMenu *status_ptr) {
    if (call_chatbox_mask_eFlags2009F38_battle_menuOpenScreenFade(0x20))
        return 0;

    /* Bit 0: EVENT_F2 is set. Bit 1: EVENT_F7 is set. */
    u32 fade_flags = 0;
    if (event_flag_set_battle_menuOpenScreenFade(0xF2))
        fade_flags |= 1;
    if (event_flag_set_battle_menuOpenScreenFade(0xF7))
        fade_flags |= 2;

    if (fade_flags == 3) {
        /* Both events set: the fade mode depends on the current PET navi. */
        if (call_GetCurPETNavi() != 0) {
            call_SetScreenFade_battle_menuOpenScreenFade(0xC, 0xC);
            status_ptr->JumpOffset02 = 0xC;
            return 1;
        }
        fade_flags = call_chatbox_GetState_8045F4C() + 1;
    }

    call_SetScreenFade_battle_menuOpenScreenFade(0xC, 0xC);
    if (fade_flags == 1)
        status_ptr->JumpOffset02 = 8;
    else
        status_ptr->JumpOffset02 = 0xC;
    return 1;
}

/* sub_8127264(r5 = status pointer) -> r0 = result, nz from r0 */
Next battle_menuOpenScreenFade(void) {
    R0 = battle_menu_open_fade(G(SubMenu, R5));
    SET_FLAGS_NZ(R0);  /* r4-r7 are restored by the original's pop, so they are left alone */
    RETURN_TO_CALLER();
}

/* ── battle_dispatchNextCmd_81272C4 ── */
/* Command parameters for the battle-object spawn dispatch. */
enum {
    CMD_A_SOURCE = 4,
    CMD_A_FLAG = 0x13,
    CMD_A_POOL_OFFSET = 0x10000000,
    CMD_B_SOURCE = 0xE8,
    CMD_B_FLAG = 0x12,
    CMD_SPAWN_TYPE = 0x34,
    CONTACT_STATE_DONE = 2,       /* contact state after which only CMD_A is queued */
    CUR_ANIM_CMD_B_FOLLOW = 1,    /* anim that also queues CMD_B after CMD_A */
};

/* register form: calls battleObject_dispatchCmdSpawnChild_812730C outside this file, which has no typed C interface yet;
 * preserves R4 (declared preserved output) across the callee via save/restore */
static u32 call_sub_812730C(u32 source, u32 type, u32 param, u32 flag, u32 pool_off) {
    u32 saved_r4 = R4;
    R0 = source; R1 = type; R2 = param; R3 = flag;
    R4 = A_byte_81268FC;
    R6 = pool_off;
    R7 = A_dword_81268F8;
    GUEST_CALL(battleObject_dispatchCmdSpawnChild_812730C);
    R4 = saved_r4;
    return R0;
}

/* register form: sets R0 and NZCV from CMP(lhs, rhs); required because the early-return
 * paths leave a CMP as the final flag-setting instruction after a GUEST_CALL */
static void guest_cmp(u32 lhs, u32 rhs) {
    R0 = lhs;
    SET_FLAGS_CMP(lhs, rhs);
}

/* Dispatch the next battle-object command for obj.
 * If obj->CurAnim is zero: queue CMD_B directly.
 * Otherwise: queue CMD_A, then only fall through to CMD_B when
 *   obj->ContactState != CONTACT_STATE_DONE AND obj->CurAnim == CUR_ANIM_CMD_B_FOLLOW. */
static void dispatch_next_cmd(BattleObject *obj) {
    if (obj->CurAnim != 0) {
        /* Queue CMD_A */
        call_sub_812730C(CMD_A_SOURCE, CMD_SPAWN_TYPE, 0, CMD_A_FLAG, CMD_A_POOL_OFFSET);

        u8 contact_state = obj->ContactState;
        if (contact_state == CONTACT_STATE_DONE) {
            guest_cmp(contact_state, CONTACT_STATE_DONE);
            return;
        }

        u8 cur_anim = obj->CurAnim;
        if (cur_anim != CUR_ANIM_CMD_B_FOLLOW) {
            guest_cmp(cur_anim, CUR_ANIM_CMD_B_FOLLOW);
            return;
        }
        /* anim CUR_ANIM_CMD_B_FOLLOW: fall through to queue CMD_B as well */
    }

    /* Queue CMD_B */
    call_sub_812730C(CMD_B_SOURCE, CMD_SPAWN_TYPE, 0, CMD_B_FLAG, 0);
}

/* battle_dispatchNextCmd_81272C4(r5 = battle-object ptr) */
Next battle_dispatchNextCmd_81272C4(void) {
    dispatch_next_cmd(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCmdSpawnChild_812730C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6; u8 *r7; } call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_dispatchCmdSpawnChild_812730C;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_dispatchCmdSpawnChild_812730C call_battleObject_queueOamFromTableRow_811FAF4_battleObject_dispatchCmdSpawnChild_812730C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_dispatchCmdSpawnChild_812730C){ R0, R5, R6, G(u8, R7) };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; bool v; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result call_battleObject_advanceAnimTableBy0xFF_8120CC8(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result){ result.index, result.byte, ((((u32)result.tested ^ (u32)0xFF) & ((u32)result.tested ^ ((u32)result.tested - (u32)0xFF))) >> 31) != 0 };
}

/* Operands of a CMP (lhs - rhs) whose C and V flags match a given pair. */
typedef struct {
    u32 lhs;
    u32 rhs;
} CmpOperands;

/* Results of spawn_child_dispatch: the register values the caller expects,
 * and the CMP that sets C and V. */
typedef struct {
    u32 new_byte;            /* r0: the rewritten object byte */
    u32 shifted;             /* r1: the high nibble shifted into bits 4..7 */
    u32 byte_off;            /* r2: the byte offset (the original's saved r3) */
    u32 mask;                /* r3: the nibble mask left by the original */
    u32 entry_r4;            /* r4: the caller's r4, restored by the original's pop */
    CmpOperands carry_overflow_cmp;
} SpawnChildResult;

/* CMP operands giving C = carry and V = overflow. N and Z come out of the
 * CMP as well, so the adapter sets them afterwards with SET_FLAGS_NZ. */
static CmpOperands cmp_for_carry_overflow(bool carry, bool overflow) {
    CmpOperands ops;
    if (!overflow) {
        ops.lhs = 0;                        /* 0 - 0 sets C; 0 - 1 clears it */
        ops.rhs = carry ? 0 : 1;
    } else if (carry) {
        ops.lhs = 0x80000000u;              /* no borrow, signed overflow */
        ops.rhs = 1;
    } else {
        ops.lhs = 0x7FFFFFFFu;              /* borrow, signed overflow */
        ops.rhs = 0xFFFFFFFFu;
    }
    return ops;
}

/* Spawns a child OAM entry from the object's table row. When the byte's high
 * nibble is 1, the animation table is advanced and the byte is rewritten.
 * The byte's high nibble is then replaced by the shifted value. */
static SpawnChildResult spawn_child_dispatch(u32 hi_word, u32 lo_base, u32 index_off,
                                             u32 byte_off, u32 entry_r4, SubMenu *obj,
                                             u32 extra_b) {
    SpawnChildResult out;

    /* Position = lo_base + 16 * halfword at obj + index_off (0 when index_off is 0). */
    u32 index_value = 0;
    if (index_off != 0)
        index_value = LD16((u32)(uintptr_t)obj + index_off);
    u32 pos = lo_base + index_value * 0x10;

    /* The byte's low nibble is the queue's third argument. */
    u32 byte_val = LD8((u32)(uintptr_t)obj + byte_off);
    call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_dispatchCmdSpawnChild_812730C q =
        call_battleObject_queueOamFromTableRow_811FAF4_battleObject_dispatchCmdSpawnChild_812730C((hi_word << 16) | pos, 0x20002,
                                                       byte_val & 0xF, entry_r4, extra_b);
    u32 obj_now = q.r5;

    /* High nibble minus one; zero means the nibble was 1. */
    u32 nibble_minus_one = (byte_val >> 4) - 1;
    u32 shift_source = nibble_minus_one;
    bool overflow = false;          /* V from the SUBS is clear: nibble - 1 never overflows */
    if (nibble_minus_one == 0) {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result adv =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8(q.r0, q.r7);
        ST8(obj_now + byte_off, adv.index);
        shift_source = adv.byte;
        overflow = adv.v;
    }

    /* LSL #4 leaves bit 28 of the source in C. */
    bool carry = ((shift_source >> 28) & 1) != 0;
    u32 shifted = shift_source << 4;

    /* Keep the low nibble of the current byte and merge in the shifted value. */
    u32 new_byte = (LD8(obj_now + byte_off) & 0xF) | shifted;
    ST8(obj_now + byte_off, new_byte);

    out.new_byte = new_byte;
    out.shifted = shifted;
    out.byte_off = byte_off;
    out.mask = 0xF;
    out.entry_r4 = entry_r4;
    out.carry_overflow_cmp = cmp_for_carry_overflow(carry, overflow);
    return out;
}

/* battleObject_dispatchCmdSpawnChild_812730C (0812730C) */
Next battleObject_dispatchCmdSpawnChild_812730C(void) {
    SpawnChildResult res = spawn_child_dispatch(R0, R1, R2, R3, R4, G(SubMenu, R5), R6);
    R0 = res.new_byte, R1 = res.shifted, R2 = res.byte_off, R3 = res.mask;
    /* register form: the queueOam wrapper overwrites r4 with its argument; the
     * original's pop {r4,pc} restores the caller's value, which no typed result carries. */
    R4 = res.entry_r4;
    SET_FLAGS_CMP(res.carry_overflow_cmp.lhs, res.carry_overflow_cmp.rhs);  /* C and V */
    SET_FLAGS_NZ(res.new_byte);                                             /* N and Z */
    RETURN_TO_CALLER();
}

/* ── pet_drawBattleChipCursorOam_8127374 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_computeAndQueueOamEntry_811FA98_result_pet_drawBattleChipCursorOam_8127374;
/* register form: generated wrapper: object_computeAndQueueOamEntry_811FA98 has no typed C interface yet */
static inline call_object_computeAndQueueOamEntry_811FA98_result_pet_drawBattleChipCursorOam_8127374 call_object_computeAndQueueOamEntry_811FA98_pet_drawBattleChipCursorOam_8127374(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
    return (call_object_computeAndQueueOamEntry_811FA98_result_pet_drawBattleChipCursorOam_8127374){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Scrolls the cursor's x-offset by the difference of two signed fields,
 * then queues one OAM entry for the cursor. Does nothing while the
 * cursor's state counter is below 4. */
static void draw_battle_chip_cursor_oam(SubMenu *cursor) {
    u16 state = cursor->EntryCount;
    if (state < 4)
        return;

    s32 left = (s8)cursor->YesNoCursor;
    s32 right = (s8)cursor->PaletteStep;
    s32 offset = (s16)cursor->PageScrollPrev;

    /* Each unit of difference moves the x-offset by 8 */
    offset += (left - right) * 8;
    u16 newOffset = offset;
    cursor->PageScrollPrev = newOffset;

    /* Attribute word: new offset in the high halfword, 0x14 in the low bits */
    u32 attr01 = (newOffset << 16) | 0x14u;

    /* 0xC24C is the literal-pool word at 081273AC (bytes 4C C2 00 00) */
    call_object_computeAndQueueOamEntry_811FA98_pet_drawBattleChipCursorOam_8127374(attr01, 0x20002, state,
                                                cursor->CursorB,
                                                4, 0xC24C, 0x34);
}

/* pet_drawBattleChipCursorOam_8127374(r5 = cursor object)
 * r4, r6 and r7 are preserved by the original (push/pop), so they are
 * saved here and restored after the call.
 * /* register form: the callee's argument setup overwrites r4, r6 and r7;
 *    the original pops them back on return, so the adapter restores them. */
Next pet_drawBattleChipCursorOam_8127374(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    draw_battle_chip_cursor_oam(G(SubMenu, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_event163Progress_81273B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_chatbox_event163Progress_81273B4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 navi_stat_delta(void);
/* generated wrapper: battle_getCurNaviStatDelta_8121198 calls its typed function navi_stat_delta directly (C values, no guest registers) */
static inline u32 call_battle_getCurNaviStatDelta_8121198(void) {
    return navi_stat_delta();
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_chatbox_renderGlyphViaTable_result_chatbox_event163Progress_81273B4;
/* register form: generated wrapper: chatbox_renderGlyphViaTable has no typed C interface yet */
static inline call_chatbox_renderGlyphViaTable_result_chatbox_event163Progress_81273B4 call_chatbox_renderGlyphViaTable_chatbox_event163Progress_81273B4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(chatbox_renderGlyphViaTable);
    return (call_chatbox_renderGlyphViaTable_result_chatbox_event163Progress_81273B4){ R8, R9, R10, R11, R12 };
}

enum {
    PROGRESS_COMPLETE = 0xF,       /* this step count is not saved back to the record */
    TEXT_PROGRESS_STEP = 0x12,
    TEXT_PROGRESS_COMPLETE = 0x13,
    PROGRESS_TEXT_TILES = 0x600AC00 /* VRAM destination of the rendered text */
};

/* While event flag 0x163 is set, count the current Navi stat delta up by one,
 * record it (unless it reaches 15) and draw the matching chatbox text.
 * chatbox and r7_context are only passed through to the glyph renderer. */
static void show_event163_progress(u32 chatbox, u32 r7_context) {
    if (call_TestEventFlagFromImmediate_chatbox_event163Progress_81273B4(1, 0x63))   /* movflag EVENT_163 */
        return;

    u32 record = LD32(A_eToolkit + oToolkit_Unk200a220_Ptr);
    u32 progress = call_battle_getCurNaviStatDelta_8121198() + 1;

    u32 text_id = TEXT_PROGRESS_COMPLETE;
    if (progress != PROGRESS_COMPLETE) {
        ST32(record + 0xC, progress);
        text_id = TEXT_PROGRESS_STEP;
    }

    call_chatbox_renderGlyphViaTable_chatbox_event163Progress_81273B4(text_id, 0, PROGRESS_TEXT_TILES,
                                     A_eTextScript201BF20, A_unk_201A600,
                                     chatbox, record, r7_context);
}

/* chatbox_event163Progress_81273B4(r5, r7) */
Next chatbox_event163Progress_81273B4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    show_event163_progress(R5, R7);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── paintMapEventTileBlock_81273F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_paintMapEventTileBlock_81273F0(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r1, r2, r3; } call_CopyBackgroundTiles_result_paintMapEventTileBlock_81273F0;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_paintMapEventTileBlock_81273F0 call_CopyBackgroundTiles_paintMapEventTileBlock_81273F0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_paintMapEventTileBlock_81273F0){ R1, R2, R3 };
}

/* If event flag 0x163 (EVENT_163) is set, paint the event's 3x2 tile block
 * (tile block 3, tile ids at byte_8126B10) at column 9. The row is the map
 * event object's signed byte at +0x0D plus 2.
 * Returns the object pointer, which stays in r5. */
static u32 paint_map_event_tile_block(u32 event_object) {
    /* The flag id 0x163 is passed as its high and low bytes. */
    if (!call_TestEventFlagFromImmediate_paintMapEventTileBlock_81273F0(0x01, 0x63)) {
        u32 row = (u32)(LDS8(event_object + 0x0D) + 2);

        call_CopyBackgroundTiles_paintMapEventTileBlock_81273F0(row, 9, 3, A_byte_8126B10, 3, 2);
    }
    return event_object;
}

/* paintMapEventTileBlock_81273F0(r5 = map event object) -> r5 */
Next paintMapEventTileBlock_81273F0(void) {
    u32 saved_r4 = R4;   /* the original pushes and pops r4 */
    R5 = paint_map_event_tile_block(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── petNaviIntro_812741C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_petNaviIntro_812741C(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_petNaviIntro_812741C(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_chatbox_renderGlyphViaTable_result;
/* register form: generated wrapper: chatbox_renderGlyphViaTable has no typed C interface yet */
static inline call_chatbox_renderGlyphViaTable_result call_chatbox_renderGlyphViaTable(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(chatbox_renderGlyphViaTable);
    return (call_chatbox_renderGlyphViaTable_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_petNaviIntro_812741C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Chatbox tile base for the intro text (VRAM 0x6008020). */
#define CHATBOX_TILE_BASE 0x6008020u

/* Byte offset of the stat slot inside the intro buffer. */
#define INTRO_STAT_SLOT 8

/* Chatbox renderer registers carried from one draw to the next. */
typedef struct {
    u32 r5;
    S200A220 *r6;   /* intro buffer pointer, as the renderer leaves it */
    u32 r7;
} ChatboxRegs_petNaviIntro_812741C;

/* Reads a PET stat: GetCurPETNavi, then GetCurPETNaviStatsByte(navi, statIndex). */
static u32 get_navi_stat(u32 statIndex) {
    u32 navi = call_GetCurPETNavi_petNaviIntro_812741C();
    return call_GetCurPETNaviStatsByte_petNaviIntro_812741C(navi, statIndex);
}

/* Draws one glyph at screen offset x and returns the renderer's r5-r7 for the next draw. */
static ChatboxRegs_petNaviIntro_812741C draw_glyph(ChatboxRegs_petNaviIntro_812741C regs, u32 glyph, u32 x) {
    call_chatbox_renderGlyphViaTable_result draw =
        call_chatbox_renderGlyphViaTable(glyph, x, CHATBOX_TILE_BASE,
                                         A_eTextScript201BF20, A_byte_2017A00,
                                         regs.r5, (u32)(uintptr_t)regs.r6, regs.r7);
    ChatboxRegs_petNaviIntro_812741C next = { draw.r5, G(S200A220, draw.r6), draw.r7 };
    return next;
}

/* Stores (stat + 1) in the intro buffer, then draws the line. */
static ChatboxRegs_petNaviIntro_812741C draw_stat_line(ChatboxRegs_petNaviIntro_812741C regs, u32 statIndex, u32 glyph, u32 x) {
    u32 value = get_navi_stat(statIndex) + 1;
    regs.r6->Unk_08 = value;
    return draw_glyph(regs, glyph, x);
}

/* The special closing line applies when the navi slot is empty, the check
 * passes, and event 163 is set (Z set on return from the flag test). */
static bool special_intro_applies(void) {
    if (call_GetCurPETNavi_petNaviIntro_812741C() != 0)
        return false;
    if (call_notZero_eByte200AD04())
        return false;
    return call_TestEventFlagFromImmediate_petNaviIntro_812741C(1, 0x63);
}

/* Closing-line glyph from stat 0x17, or from a lookup keyed by stat 5 when stat 0x17 is 0. */
static u32 closing_glyph(void) {
    u32 stat = get_navi_stat(0x17);
    if (stat != 0)
        return byte_812756C[stat];

    u32 key = get_navi_stat(5);
    for (u32 i = 0; i < 0x3A; i++) {
        if (byte_81274F8[i] == key)
            return byte_8127532[i];
    }
    return byte_8127532[2];
}

/* Draws the three PET stat lines and the closing line of the intro chatbox. */
static void draw_pet_intro(Toolkit *toolkit, ChatboxRegs_petNaviIntro_812741C regs) {
    regs.r6 = toolkit->Unk200a220_Ptr;

    regs = draw_stat_line(regs, 1, 5, 0x000);
    regs = draw_stat_line(regs, 2, 6, 0x3E0);
    regs = draw_stat_line(regs, 3, 7, 0x7E0);

    u32 glyph;
    if (special_intro_applies())
        glyph = 0x51;
    else
        glyph = closing_glyph();
    draw_glyph(regs, glyph, 0xBE0);
}

/* petNaviIntro_812741C: the original pops r4-r7 on exit, and the renderer wrapper
 * overwrote r4 and r6 (its arguments), so the entry values are restored here.
 * r8-r12 are left by the last renderer call. */
Next petNaviIntro_812741C(void) {
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    ChatboxRegs_petNaviIntro_812741C regs = { entryR5, G(S200A220, entryR6), entryR7 };
    draw_pet_intro(G(Toolkit, R10), regs);
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── chatbox_renderGlyphViaTable ── */
/* Draw a chatbox glyph using the given table, via the renderer body shared at loc_8127584.
 *
 * register form: loc_8127584 is not a standalone function but the rest of this one. It takes
 * r0-r5, r7 and r10 straight from our caller and the table in r6, and it ends by popping the
 * {r4-r7,pc} frame that the entry point pushes, so that frame must be on the guest stack. */
static void render_glyph_with_table(u32 glyphTable) {
    u32 returnAddress = LR;

    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, returnAddress);

    R6 = glyphTable;
    GUEST_CALL(loc_8127584);    /* pops the frame, restoring r4-r7 */

    LR = returnAddress;
}

/* chatbox_renderGlyphViaTable(r0-r5, r7, r10 = renderer arguments) */
Next chatbox_renderGlyphViaTable(void) {
    render_glyph_with_table(A_dword_86B7AE0);
    RETURN_TO_CALLER();
}

/* ── chatbox_renderGlyph_8127580 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r8, r9, r10, r11, r12; bool c, v; } call_renderTextGfx_8045F8C_result_chatbox_renderGlyph_8127580;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_chatbox_renderGlyph_8127580 call_renderTextGfx_8045F8C_chatbox_renderGlyph_8127580(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_chatbox_renderGlyph_8127580){ R1, R2, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Render one chatbox glyph with the given font tile set. Both destination
 * addresses are advanced by the same offset before drawing. */
static void render_glyph_with_font(u32 glyph, u32 dest_offset, u32 dest_a, u32 render_param,
                                   u32 dest_b, u32 font_tiles) {
    call_renderTextGfx_8045F8C_chatbox_renderGlyph_8127580(render_param,
                               glyph,
                               dest_b + dest_offset,
                               dest_a + dest_offset,
                               0xB,
                               2,
                               font_tiles,
                               0);
}

/* Render one chatbox glyph using the standard text font. */
static void render_chatbox_glyph(u32 glyph, u32 dest_offset, u32 dest_a, u32 render_param,
                                 u32 dest_b) {
    render_glyph_with_font(glyph, dest_offset, dest_a, render_param, dest_b,
                           A_textFontGlyphTiles_86A5D60);
}

/* chatbox_renderGlyph_8127580(r0 = glyph, r1 = dest offset, r2 = dest A, r3 = render param,
 * r4 = dest B); r4-r7 are left as on entry. */
Next chatbox_renderGlyph_8127580(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_chatbox_glyph(R0, R1, R2, R3, R4);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* Entry for callers that supply their own font tiles in r6 and have already pushed r4-r7, lr. */
Next loc_8127584(void) {
    render_glyph_with_font(R0, R1, R2, R3, R4, R6);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── background_drawSceneSection_81275A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_background_drawSceneSection_81275A8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

/* Scene-section tile draw. The scene state holds a signed page index byte,
 * which is offset by 0x11 to get the starting row of the block to draw. */
#define SCENE_ROW_BASE           0x11
#define SCENE_BLOCK_COLUMN       3
#define SCENE_TILE_BLOCK_32X32   3
#define SCENE_BLOCK_J_SIZE       0xB
#define SCENE_BLOCK_I_SIZE       8

static void draw_scene_section(GameState *state) {
    s32 page_index = (s8)state->LastMapNumber;
    u32 start_row = page_index + SCENE_ROW_BASE;
    call_CopyBackgroundTiles_background_drawSceneSection_81275A8(start_row, SCENE_BLOCK_COLUMN, SCENE_TILE_BLOCK_32X32,
                             A_byte_8126930, SCENE_BLOCK_J_SIZE, SCENE_BLOCK_I_SIZE);
}

/* background_drawSceneSection_81275A8: the scene state is passed in a register; registers 4-7 are preserved. */
Next background_drawSceneSection_81275A8(void) {
    /* register form: the CopyBackgroundTiles wrapper overwrites r4 and r5 with its own
     * arguments, and the original restores them from the stack on return. Save and restore
     * them around the call. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_scene_section(G(GameState, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_renderChipSlots_81275C8 ── */
/* register form: calls chatbox_renderGlyph_8127580 outside this file, which has no typed C interface yet */
static void render_chip_slot(u32 slot_index, u32 palette_offset,
                             u32 sel_byte, S200A220 *toolkit_addr) {
    u32 saved_r4 = R4;
    ST32((u32)(uintptr_t)toolkit_addr + 8, sel_byte);
    R0 = slot_index;
    R1 = palette_offset;
    R2 = 0x6009000;
    R3 = A_eTextScript201BF20;
    R4 = A_unk_2018A00;
    GUEST_CALL(chatbox_renderGlyph_8127580);
    R4 = saved_r4;
}

/* Render the three chip slots of a battle toolkit selection row.
 * r5 points at a struct whose bytes 0x14/0x15/0x16 are the per-slot
 * selected chip index; r10 carries a pointer to a struct whose +8
 * field is updated before each slot's render call. r4..r9 preserved. */
static void render_chip_slots(SubMenu *r5, Toolkit *r10) {
    S200A220 *toolkit_obj = r10->Unk200a220_Ptr;
    render_chip_slot(8,  0x000, r5->PetSlot, toolkit_obj);
    render_chip_slot(9,  0x400, r5->ByteTimer, toolkit_obj);
    render_chip_slot(0xA, 0x800, r5->Unk_16, toolkit_obj);
}

Next battle_renderChipSlots_81275C8(void) {
    render_chip_slots(G(SubMenu, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── bg_copyTileBlockFromStructOffset_8127618 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 unusedRowOut, unusedSourceOut; } call_CopyBackgroundTiles_result_bg_copyTileBlockFromStructOffset_8127618;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_bg_copyTileBlockFromStructOffset_8127618 call_CopyBackgroundTiles_bg_copyTileBlockFromStructOffset_8127618(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_bg_copyTileBlockFromStructOffset_8127618){ R2, R3 };
}

enum {
    BASE_TILE_INDEX = 0x23,   /* base tile added to the player side value */
    DEST_TILE_BLOCK = 3,      /* background tile block written to */
    DEST_ROW = 3,
    BLOCK_WIDTH_TILES = 0xB,
    BLOCK_HEIGHT_TILES = 6
};

/* bg_copyTileBlockFromStructOffset_8127618 (0x08127618)
 * Reads the signed player side byte of the battle state, adds the base tile index to get
 * the column, and copies an 11x6 tile block from the tile table into the background tile
 * block. The callee's results are never read. */
static void copy_tile_block_from_struct(BattleState *battle_state) {
    u32 column = (s8)battle_state->PlayerSide + BASE_TILE_INDEX;
    call_CopyBackgroundTiles_bg_copyTileBlockFromStructOffset_8127618(column, DEST_TILE_BLOCK, DEST_ROW, A_byte_81269E0, BLOCK_WIDTH_TILES, BLOCK_HEIGHT_TILES);
}

/* Inputs: the battle state pointer. Outputs: the original restores its saved registers
 * from its push/pop, so they end equal to their entry values. */
Next bg_copyTileBlockFromStructOffset_8127618(void) {
    /* register form: CopyBackgroundTiles takes its sizes in r4 and r5, and the original
     * restores r4 and r5 from its push/pop. The wrapper call overwrites both, so they are
     * saved here and written back after the call. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    copy_tile_block_from_struct(G(BattleState, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_buildPetNaviList_8127638 ── */
/* Compact the PET navi table for the current battle toolkit.
 * Scans toolkit entries for navi-compatible PET navis, builds a compact ID list
 * and a secondary data table, then removes zero gaps from the ID list. */

void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill(u8 *dest, u32 size) {
    zero_fill_bytes_ZeroFillByByte(dest, size);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline u32 call_toolkit_entry_ptr(u32 index) {
    return toolkit_unk2004190_entry_ptr(index).entry_ptr;
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_get_cur_pet_navi_sub_8127638(void) {
    return read_cur_pet_navi().navi;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_set_sub_8127638(u32 flag_page, u32 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag_page, flag);
    return !((result.value & result.mask) == 0);
}

u32 get_current_navi_table_entry(void);
/* generated wrapper: battle_getCurNaviTableEntry calls its typed function get_current_navi_table_entry directly (C values, no guest registers) */
static inline u32 call_get_secondary_navi_table(u32 start_index) {
    return get_current_navi_table_entry();
}

#define NAVI_LIST_SIZE       0x28
#define TOOLKIT_SCAN_COUNT   0x19
#define COMPACTION_RANGE     0x22
#define NAVI_COUNT_OFFSET    0x1E

static void process_pet_navi_table(SubMenu *toolkit) {
    /* Clear the navi ID list and secondary data table */
    call_zero_fill(byte_201D74C, NAVI_LIST_SIZE);
    call_zero_fill(G(u8, A_unk_2024394), NAVI_LIST_SIZE);

    /* First pass: scan toolkit entries; record navi IDs if no PET is active */
    u32 i = 0;
    for (; i < TOOLKIT_SCAN_COUNT; i++) {
        u32 entry = call_toolkit_entry_ptr(i);
        u16 val = LD16(entry);
        if (val == 0)
            continue;
        if (call_get_cur_pet_navi_sub_8127638() != 0)
            continue;
        byte_201D74C[i] = val >> 2;
        toolkit->EntryCount = (u32)toolkit->EntryCount + 1;
    }

    /* Second pass (event flag 163): read from a secondary table of 8-byte entries */
    if (call_event_flag_set_sub_8127638(1, 0x63)) {
        u32 tbl = call_get_secondary_navi_table(i);
        u32 j = 0; /* byte offset into unk_2024394 */

        for (;;) {
            u32 field0 = LD32(tbl);
            if (field0 == -1)
                break;

            u8 id = (field0 >> 2) + 0x40;
            byte_201D74C[i] = id;
            ST8(A_unk_2024394 + j, id);
            j += 2;

            u32 field1 = LD32(tbl + 4);
            ST16(A_unk_2024394 + j, field1);
            j += 2;

            toolkit->EntryCount = (u32)toolkit->EntryCount + 1;
            i += 1;
            tbl += 8;
        }
    }

    /* Compact: shift non-zero bytes in the ID list toward the front */
    u32 end = A_byte_201D74C + COMPACTION_RANGE;
    u8 *pos = byte_201D74C;
    for (u32 k = 0; k < COMPACTION_RANGE; k++, pos++) {
        if (*pos != 0)
            continue;

        u8 *write = pos;
        for (u32 scan = (u32)(uintptr_t)pos + 1; scan < end; scan++) {
            u8 val = LD8(scan);
            if (val == 0)
                continue;
            *write = val;
            ST8(scan, 0);
            write++;
        }
    }
}

/* battle_buildPetNaviList_8127638(toolkit = r5): builds the PET navi list; r4-r7 end as
 * they started (the original pushes and pops them; battle_getCurNaviTableEntry is
 * entered with the start index in r4, so r4 is restored here). */
Next battle_buildPetNaviList_8127638(void) {
    u32 saved_r4 = R4;   /* register form: original's push {r4-r7,lr} */
    process_pet_navi_table(G(SubMenu, R5));
    R4 = saved_r4;       /* register form: original's pop {r4-r7,pc} */
    RETURN_TO_CALLER();
}

/* ── battle_getCurNaviTableEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_battle_getCurNaviTableEntry(void) {
    return read_cur_pet_navi().navi;
}

u32 get_current_navi_table_entry(void) {
    S2001c04 *state = eToolkit.S2001c04_Ptr;
    u32 entryId = LD32((u32)(uintptr_t)state + 0x30);
    u32 navi = call_GetCurPETNavi_battle_getCurNaviTableEntry();

    /* Convert the entry ID to an index in this Navi's table. */
    u32 index = entryId - (u32)byte_81211B4[navi];
    u32 *tablePtr = G(u32, pt_8121200[navi]);
    u32 *table = G(u32, *tablePtr);
    return table[index];
}

Next battle_getCurNaviTableEntry(void) {
    R0 = get_current_navi_table_entry();
    RETURN_TO_CALLER();
}

/* ── chatbox_printPendingChars_8127718 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_value_for_id(u32 id, SubMenu *dest);
/* generated wrapper: sub_8127760 calls its typed function store_value_for_id directly (C values, no guest registers) */
static inline void call_sub_8127760(u32 id, SubMenu *dest) {
    store_value_for_id(id, dest);
}

typedef struct { SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_chatbox_renderGlyph_8127580_result;
/* register form: generated wrapper: chatbox_renderGlyph_8127580 has no typed C interface yet */
static inline call_chatbox_renderGlyph_8127580_result call_chatbox_renderGlyph_8127580(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, SubMenu *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(chatbox_renderGlyph_8127580);
    return (call_chatbox_renderGlyph_8127580_result){ G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12 };
}

/* chatbox_printPendingChars_8127718: draw the text rows of one chat box.
 * Walks row slots from the box's first row index up to its last one, drawing each glyph.
 * The original pops r4-r7 at exit, so those registers come back as they were on entry. */

#define TEXT_TILE_BASE   0x600A000u  /* VRAM base for the glyph tiles */
#define TEXT_ROW_STRIDE  0x200u      /* VRAM offset advance per drawn row */
#define TEXT_ROW_LIMIT   0x600       /* keep drawing while offset <= this */

/* Guest register values to restore on return (the original's pop of r4-r7). */
typedef struct {
    u32 r4;
    SubMenu *r5;
    u32 r6;
    u32 r7;
} entry_regs;

/* Caveat: the glyph byte is passed again as r0 for the chatbox call. The original passes
 * whatever r0 is after sub_8127760, which the generated wrapper does not return. */
static void draw_chatbox_rows(SubMenu *box) {
    u32 row = box->CursorB;     /* first row index */
    u32 offset = 0;                 /* VRAM offset of the current row */

    if (row == box->CursorBPrev)    /* nothing to draw */
        return;

    do {
        u32 glyph = byte_201D74C[row];
        if (glyph >= 0x40)
            call_sub_8127760(glyph, box);

        call_chatbox_renderGlyph_8127580_result res =
            call_chatbox_renderGlyph_8127580(glyph, offset, TEXT_TILE_BASE,
                                             A_TextScript873EA50, A_byte_2019A00,
                                             box, offset, row);
        box = res.r5;
        row = res.r7 + 1;
        offset = res.r6 + TEXT_ROW_STRIDE;
    } while ((s32)offset <= TEXT_ROW_LIMIT);
}

/* Thin adapter. r8-r12 are left by the last callee, as in the original.
 * register form: the chatbox wrapper overwrites r4, r6 and r7 with its callee's values,
 * and the original's pop restores r4-r7 to their entry values, which a typed function cannot do. */
Next chatbox_printPendingChars_8127718(void) {
    entry_regs saved = { R4, G(SubMenu, R5), R6, R7 };
    draw_chatbox_rows(saved.r5);
    R4 = saved.r4;
    R5 = (u32)(uintptr_t)saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── sub_8127760 ── */
/* Copy the value for this ID, using the first entry as a fallback. */
void store_value_for_id(u32 id, SubMenu *dest) {
    u32 entry = A_unk_2024394;

    for (u32 i = 0; i < 8; i++) {
        u32 candidate = A_unk_2024394 + i * 4;
        if (LD16(candidate) == id) {
            entry = candidate;
            break;
        }
    }

    u16 value = LD16(entry + 2);
    ST16((u32)(uintptr_t)dest + 0x50 + (id - 0x40) * 2, value);
}

Next sub_8127760(void) {
    store_value_for_id(R0, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_processGlyphQueue ── */
/*
 * chatbox_processGlyphQueue: Drains pending glyph entries from the chatbox text queue, rendering each glyph
 * chunk into VRAM and caching special entries' data in the chat context.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08127788-081277E0 THUMB, bn6f asm33.s:9261). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is chatbox_processGlyphQueue_typed) */
static Next L_chatbox_processGlyphQueue(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08127788: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0812778A: mov r6, #0 */
    r6 = 0;
    /* 0812778C: ldrh r7, [r5,#0x24] */
    r7 = LD16(r5 + 0x24);
    /* 0812778E: ldrh r0, [r5,#0x26] */
    r0 = LD16(r5 + 0x26);
    /* 08127790: cmp r7, r0 */
    if (r7 == r0) goto L_081277CA;
    /* 08127792: beq locret_81277CA */
L_08127794:;
    /* 08127794: ldr r3, off_81277D8 // =byte_201D74C */
    r3 = A_byte_201D74C;
    /* 08127796: ldr r0, [r3,r7] */
    r0 = LD32(r3 + r7);
    /* 08127798: add r7, #4 */
    r7 = r7 + 4;
    /* 0812779A: ldr r1, [r3,r7] */
    r1 = LD32(r3 + r7);
    /* 0812779C: mov r4, #0x40 */
    r4 = 0x40;
    /* 0812779E: sub r2, r0, r4 */
    { u32 a = r0, b = r4; r2 = a - b;
      if ((s32)a < (s32)b) goto L_081277B0; }
    /* 081277A0: blt loc_81277B0 */
    /* 081277A2: cmp r2, #2 */
    if ((s32)r2 > (s32)2) goto L_081277B0;
    /* 081277A4: bgt loc_81277B0 */
    /* 081277A6: mov r3, r10 */
    r3 = r10;
    /* 081277A8: ldr r3, [r3,#0x38] */
    r3 = LD32(r3 + 0x38);
    /* 081277AA: lsl r2, r2, #2 */
    r2 = (r2 << 2);
    /* 081277AC: add r2, #8 */
    r2 = r2 + 8;
    /* 081277AE: str r1, [r3,r2] */
    ST32(r3 + r2, r1);
L_081277B0:;
    /* 081277B0: ldr r2, dword_81277CC // =0x600a000 */
    r2 = 0x600A000;
    /* 081277B2: ldr r3, off_81277D0 // =TextScript873EA50 */
    r3 = A_TextScript873EA50;
    /* 081277B4: ldr r4, off_81277D4 // =byte_2019A00 */
    r4 = A_byte_2019A00;
    /* 081277B6: mov r1, r6 */
    r1 = r6;
    /* 081277B8: bl chatbox_renderGlyph_8127580 */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R6 = r6; R7 = r7; SYNC_SNAP(R5) LR = (u32)0x81277BC | 1u; CALL_LEAF(chatbox_renderGlyph_8127580, 0x81277BC); SYNC_CHECK(0x81277BC, R5); r10 = R10; lr = LR; RET_ASSERT(0x81277BC); }
    /* 081277BC: add r7, #4 */
    r7 = r7 + 4;
    /* 081277BE: mov r0, #0x20 */
    r0 = 0x20;
    /* 081277C0: lsl r0, r0, #4 */
    r0 = (r0 << 4);
    /* 081277C2: add r6, r6, r0 */
    r6 = r6 + r0;
    /* 081277C4: ldr r2, off_81277DC // =0x600 */
    r2 = 0x600;
    /* 081277C6: cmp r6, r2 */
    if ((s32)r6 <= (s32)r2) goto L_08127794;
    /* 081277C8: ble loc_8127794 */
L_081277CA:;
    /* 081277CA: pop {r4-r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void chatbox_processGlyphQueue_typed(u32 chatbox_text_state) {
    R5 = chatbox_text_state;
    u32 return_address = LR;
    run(L_chatbox_processGlyphQueue);
    LR = return_address;
}

/*
 * chatbox_processGlyphQueue(r5 = chatbox_text_state) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next chatbox_processGlyphQueue(void) {
    chatbox_processGlyphQueue_typed(R5);
    return DONE;
}

/* ── bg_Draw8x8TileBlock3FromTable_81277E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 copy_result; } call_CopyBackgroundTiles_result_bg_Draw8x8TileBlock3FromTable_81277E0;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_bg_Draw8x8TileBlock3FromTable_81277E0 call_CopyBackgroundTiles_bg_Draw8x8TileBlock3FromTable_81277E0(u32 tile_row, u32 tile_column, u32 tile_block, u32 tile_table, u32 tile_width, u32 tile_height) {
    R0 = tile_row;
    R1 = tile_column;
    R2 = tile_block;
    R3 = tile_table;
    R4 = tile_width;
    R5 = tile_height;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_bg_Draw8x8TileBlock3FromTable_81277E0){ R2 };
}

/* Redraws the 8x8-tile area of background tile block 3 from the tile table.
 * The table row is the signed byte at +0x0D of the object, plus 0x31.
 * The caller's registers are restored by the adapter, so nothing is returned. */

#define ROW_BASE           0x31   /* added to the row index */
#define BLOCK_TILE_SIZE    8      /* 8 x 8 tiles */
#define BLOCK_TILE_BLOCK   3      /* which 32x32 tile block */
#define BLOCK_COLUMN       3      /* column of the block */

static void draw_tile_block3_from_table(BattleObject *object) {
    /* the signed row index is stored in the object's MoveSubState byte */
    s32 row_index = (s8)object->MoveSubState;
    u32 row = row_index + ROW_BASE;
    call_CopyBackgroundTiles_bg_Draw8x8TileBlock3FromTable_81277E0(row, BLOCK_COLUMN, BLOCK_TILE_BLOCK,
                             A_byte_8126A90, BLOCK_TILE_SIZE, BLOCK_TILE_SIZE);
}

Next bg_Draw8x8TileBlock3FromTable_81277E0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_tile_block3_from_table(G(BattleObject, R5));
    /* register form: the CopyBackgroundTiles wrapper overwrites guest r4-r7 with its
     * loop bounds. The original pops them back from its stack save, so the entry
     * values are restored here. */
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── checkStoryFlagPair_8127800 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* Event flag IDs are stored as 32-bit words in two 14-entry tables (4 bytes per entry).
 * Each pair is checked, and EVENT_F7 is raised if either flag in a pair is set. */

/* TestEventFlag: Z clear when the flag is set */
static bool event_flag_set(u32 flag_id) {
    return !call_TestEventFlag(flag_id);
}

/* Scans both tables. On the first pair with a set flag, raises EVENT_F7 and stops.
 * If no pair has a set flag, nothing is changed. */
static void raise_event_f7_if_any_flag_set(void) {
    for (s32 offset = 0; offset < 0x34; offset += 4) {
        /* Short-circuit: the second table is only read when the first flag is clear. */
        if (event_flag_set(byte_8127834[offset / sizeof(*byte_8127834)]) ||
            event_flag_set(off_812787C[offset / sizeof(*off_812787C)])) {
            call_SetEventFlagFromImmediate(0, EVENT_F7);
            return;
        }
    }
}

/* checkStoryFlagPair_8127800: r5, r7 and r4-r6 are restored from the stack on return,
 * so the adapter writes no output registers. */
Next checkStoryFlagPair_8127800(void) {
    raise_event_f7_if_any_flag_set();
    RETURN_TO_CALLER();
}

/* ── submenu_runTextScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_result_submenu_runTextScript;
/* register form: generated wrapper: chatbox_runScript_803FD9C has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_result_submenu_runTextScript call_chatbox_runScript_803FD9C_submenu_runTextScript(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C);
    return (call_chatbox_runScript_803FD9C_result_submenu_runTextScript){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run a script from the submenu's text archive. */
static void run_submenu_text_script(u32 scriptIndex, u32 context, u32 submenu) {
    call_chatbox_runScript_803FD9C_submenu_runTextScript(A_eTextScript201BF20, scriptIndex, context, submenu);
}

Next submenu_runTextScript(void) {
    run_submenu_text_script(R0, R4, R5);
    RETURN_TO_CALLER();
}

/* ── battle_petNaviDisplayGetEntryAddr_81278D8 ── */
enum { PET_NAVI_DISPLAY_ENTRY_SIZE = 8 };

/* Return the PET Navi display entry selected by the signed cursor index. */
u32 calc_entry_address(SubMenu *obj) {
    s32 index = (s8)obj->YesNoCursor;
    u32 base = obj->TransferPosition;
    return base + index * PET_NAVI_DISPLAY_ENTRY_SIZE;
}

/* battle_petNaviDisplayGetEntryAddr_81278D8(r5 = obj) -> r0 */
Next battle_petNaviDisplayGetEntryAddr_81278D8(void) {
    R0 = calc_entry_address(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_queuePairedSprites ── */
/*
 * battleObject_queuePairedSprites: Queues two OAM sprite entries for a battle object, selecting a variant from
 * two adjacent lookup tables via the object's byte at +0xD.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (081278E8-08127944
 * THUMB, bn6f asm33.s:9430). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_queuePairedSprites_typed) */
static Next L_battleObject_queuePairedSprites(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 081278E8: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 081278EA: mov r1, #0xd */
    r1 = 0xD;
    /* 081278EC: ldrsb r0, [r5,r1] */
    r0 = LDS8(r5 + r1);
    /* 081278EE: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 081278F0: ldr r1, off_8127928 // =0x200 */
    r1 = 0x200;
    /* 081278F2: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 081278F4: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 081278F6: ldr r1, off_8127930 // =0x70 */
    r1 = 0x70;
    /* 081278F8: orr r0, r1 */
    r0 = r0 | r1;
    /* 081278FA: ldr r1, dword_8127934 // =0x20002 */
    r1 = 0x20002;
    /* 081278FC: mov r2, #0 */
    r2 = 0;
    /* 081278FE: ldr r3, off_8127938 // =dword_8126904 */
    r3 = A_dword_8126904;
    /* 08127900: ldr r4, dword_8127940 // =0x80004000 */
    r4 = 0x80004000;
    /* 08127902: bl battleObject_queueOamFromTableRow_811FAF4 */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; SYNC_SNAP(R5, R6, R7) LR = (u32)0x8127906 | 1u; CALL_LEAF(battleObject_queueOamFromTableRow_811FAF4, 0x8127906); SYNC_CHECK(0x8127906, R5, R6, R7); lr = LR; RET_ASSERT(0x8127906); }
    /* 08127906: mov r1, #0xd */
    r1 = 0xD;
    /* 08127908: ldrsb r0, [r5,r1] */
    r0 = LDS8(r5 + r1);
    /* 0812790A: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 0812790C: ldr r1, off_812792C // =0x220 */
    r1 = 0x220;
    /* 0812790E: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08127910: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 08127912: ldr r1, off_8127930 // =0x70 */
    r1 = 0x70;
    /* 08127914: orr r0, r1 */
    r0 = r0 | r1;
    /* 08127916: ldr r1, dword_8127934 // =0x20002 */
    r1 = 0x20002;
    /* 08127918: mov r2, #0 */
    r2 = 0;
    /* 0812791A: ldr r3, off_812793C // =dword_8126908 */
    r3 = A_dword_8126908;
    /* 0812791C: ldr r4, dword_8127940 // =0x80004000 */
    r4 = 0x80004000;
    /* 0812791E: bl battleObject_queueOamFromTableRow_811FAF4 */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; SYNC_SNAP(R5, R6, R7) LR = (u32)0x8127922 | 1u; CALL_LEAF(battleObject_queueOamFromTableRow_811FAF4, 0x8127922); SYNC_CHECK(0x8127922, R5, R6, R7); lr = LR; RET_ASSERT(0x8127922); }
    /* 08127922: bl battleObject_spawnPairedSpriteChild_8127944 */
    {  SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8127926 | 1u; CALL_LEAF(battleObject_spawnPairedSpriteChild_8127944, 0x8127926); SYNC_CHECK(0x8127926, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x8127926); }
    /* 08127926: pop {r4-r7,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battleObject_queuePairedSprites_typed(u32 battle_object_ptr) {
    R5 = battle_object_ptr;
    u32 return_address = LR;
    run(L_battleObject_queuePairedSprites);
    LR = return_address;
}

/*
 * battleObject_queuePairedSprites(r5 = battle_object_ptr) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battleObject_queuePairedSprites(void) {
    battleObject_queuePairedSprites_typed(R5);
    return DONE;
}

/* ── battleObject_spawnPairedSpriteChild_8127944 ── */
/*
 * battleObject_spawnPairedSpriteChild_8127944: Proposed name: battleObject_spawnPairedSpriteChild_8127944.
 * Spawns a paired-sprite child battle object. The variant index is the signed byte at [r5 + 0xD] times 8, plus
 * 0x22A. It passes that index with fixed parameters to battleObject_dispatchCmdSpawnChild_812730C.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08127944-08127990 THUMB, bn6f asm33.s:9480). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_spawnPairedSpriteChild_8127944_typed) */
static Next L_battleObject_spawnPairedSpriteChild_8127944(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08127944: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08127946: mov r1, #0xd */
    r1 = 0xD;
    /* 08127948: ldrsb r0, [r5,r1] */
    r0 = LDS8(r5 + r1);
    /* 0812794A: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 0812794C: ldr r1, dword_8127970 // =0x22a */
    r1 = 0x22A;
    /* 0812794E: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08127950: ldr r1, dword_8127974 // =0x6e */
    r1 = 0x6E;
    /* 08127952: mov r2, #0 */
    r2 = 0;
    /* 08127954: mov r3, #0x48 */
    r3 = 0x48;
    /* 08127956: ldr r4, off_8127964 // =byte_812690C */
    r4 = A_byte_812690C;
    /* 08127958: ldr r6, dword_8127968 // =0x40000000 */
    r6 = 0x40000000;
    /* 0812795A: ldr r7, off_812796C // =byte_8126912 */
    r7 = A_byte_8126912;
    /* 0812795C: bl battleObject_dispatchCmdSpawnChild_812730C */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R6 = r6; R7 = r7; SYNC_SNAP(R5) LR = (u32)0x8127960 | 1u; CALL_LEAF(battleObject_dispatchCmdSpawnChild_812730C, 0x8127960); SYNC_CHECK(0x8127960, R5); lr = LR; RET_ASSERT(0x8127960); }
    /* 08127960: pop {r4-r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_spawnPairedSpriteChild_8127944_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_spawnPairedSpriteChild_8127944);
    LR = return_address;
}

/*
 * battleObject_spawnPairedSpriteChild_8127944(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battleObject_spawnPairedSpriteChild_8127944(void) {
    battleObject_spawnPairedSpriteChild_8127944_typed(R5);
    return DONE;
}

/* ── pet_markSubmenuPendingOnReturn_8127990 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void prepare_menu_on_return(Toolkit *toolkit);
/* generated wrapper: pet_prepareMenuOnReturn_811F6C0 calls its typed function prepare_menu_on_return directly (C values, no guest registers) */
static inline void call_pet_prepareMenuOnReturn_811F6C0(void) {
    prepare_menu_on_return(G(Toolkit, A_eToolkit));
}

/* Calls pet_prepareMenuOnReturn; if mark_pending is nonzero, marks the
 * submenu as pending by setting sSubmenu.unk_0D to 1. */
void flag_submenu_after_pet_prepare(u32 mark_pending) {
    call_pet_prepareMenuOnReturn_811F6C0();
    if (mark_pending != 0)
        sSubmenu.YesNoCursor = 1;
}

/* pet_markSubmenuPendingOnReturn_8127990(r0, r10) -> r2 (r2 is left as the callee set it) */
Next pet_markSubmenuPendingOnReturn_8127990(void) {
    flag_submenu_after_pet_prepare(R0);
    RETURN_TO_CALLER();
}

/* ── story_checkEventGate_81279A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_sub_81279A8(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

#define EVENT_FLAG_BASE 0x1DA0

enum {
    STORY_EVENT_ATTRIBUTE_SIZE = 4,
    STORY_EVENT_ATTR_BLOCKING = 0x80
};

/* The gate opens when every blocking story event has its flag set. */
static u32 check_story_event_flags(void) {
    u32 count = dword_2001140.unk_00;
    if (count == 0)
        return 1;

    for (u32 i = 0; i < count; i++) {
        u8 event = byte_2006530[i];
        u32 flag = EVENT_FLAG_BASE + event;

        /* Skip events whose flags are already set. */
        if (!call_TestEventFlag_sub_81279A8(flag))
            continue;

        u8 attributes = byte_812851C[STORY_EVENT_ATTRIBUTE_SIZE * event];
        if (attributes & STORY_EVENT_ATTR_BLOCKING)
            return 0;
    }
    return 1;
}

Next story_checkEventGate_81279A8(void) {
    u32 result = check_story_event_flags();
    R0 = result;
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── HandleEmailMenu81279F8 ── */
/* HandleEmailMenu81279F8 (081279F8-08127A1C, THUMB).
 * Calls the email submenu handler selected by sSubmenu.jo_01, an index into the
 * off_8127A10 table of handler addresses. The original pushes r5/lr, calls the
 * handler, then pops r5 and returns through the saved lr.
 *
 * Caveat: the handler also expects r5 = sSubmenu and r1 = the index. This version
 * sets r5 in the adapter, but r1 is not set here because typed code cannot write
 * it. Confirm against the lifter's contract before relying on it.
 */

static u8 email_submenu_index(void) {
    return sSubmenu.JumpOffset01;
}

static u32 email_submenu_handler(u8 index) {
    return off_8127A10[index / sizeof(*off_8127A10)];
}

static void run_email_submenu_handler(void) { /* register form: calls through a guest code address (noted by the tool) */
    u8 index = email_submenu_index();
    u32 handler = email_submenu_handler(index);
    GUEST_CALL_ADDR(handler);
}

/* register form: the original keeps sSubmenu in r5 and its return address on the
 * stack (push {r5,lr} / pop {r5,pc}); both are restored after the handler returns. */
Next HandleEmailMenu81279F8(void) {
    u32 saved_r5 = R5;
    u32 return_address = LR;
    R5 = A_sSubmenu;
    run_email_submenu_handler();
    R5 = saved_r5;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_sceneReset_8127A1C ── */
/* Fade timer value stored to the render-info header on scene init. */
#define RENDER_FADE_TIMER  0x1F40

/* Two output registers from battleObject_advanceAnimTableBy0xFF_8120CC8 (fade-palette lookup). */
typedef struct { u32 step, frame; } FadePair;

/* ---- register-form helpers for game functions outside this file ---- */

/* register form: calls zeroFillVRAM outside this file, which has no typed C interface yet */
static void call_zero_fill_vram_sub_8127A1C(void) {
    GUEST_CALL(zeroFillVRAM);
}

/* register form: calls ZeroFill_byte_3001960 outside this file, which has no typed C interface yet */
static void call_zero_fill_byte_3001960(void) {
    GUEST_CALL(ZeroFill_byte_3001960);
}

/* register form: calls ZeroFillGFX30025c0 outside this file, which has no typed C interface yet */
static void call_zero_fill_gfx_sub_8127A1C(void) {
    GUEST_CALL(ZeroFillGFX30025c0);
}

/* register form: calls toolkit_applyOverlayPalette_80015FC outside this file, which has no typed C interface yet */
static void call_init_something(u32 arg) {
    R0 = arg;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void call_set_screen_fade(u32 a, u32 b) {
    R0 = a; R1 = b;
    GUEST_CALL(SetScreenFade);
}

/* register form: calls battle_resetEStructRecords_8046664 outside this file, which has no typed C interface yet */
static void call_sub_8046664_sub_8127A1C(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
}

/* register form: calls battle_setupSceneTiles_8127CB8 outside this file, which has no typed C interface yet */
static void call_sub_8127CB8(void) {
    GUEST_CALL(battle_setupSceneTiles_8127CB8);
}

/* register form: calls battleObject_advanceAnimTableBy0xFF_8120CC8 outside this file, which has no typed C interface yet */
static FadePair call_fade_lookup(u32 a, u32 b) {
    R0 = a; R1 = b;
    GUEST_CALL(battleObject_advanceAnimTableBy0xFF_8120CC8);
    FadePair p; p.step = R0; p.frame = R1;
    return p;
}

/* register form: calls battle_buildArenaObjectList_81283A0 outside this file, which has no typed C interface yet */
static void call_sub_81283A0(void) {
    GUEST_CALL(battle_buildArenaObjectList_81283A0);
}

/* register form: calls battle_fieldLockApply outside this file, which has no typed C interface yet */
static void call_sub_8128500(void) {
    GUEST_CALL(battle_fieldLockApply);
}

/* register form: calls palette_fillBufferWithFadeByte_8128260 outside this file, which has no typed C interface yet */
static void call_palette_fill_fade(void) {
    GUEST_CALL(palette_fillBufferWithFadeByte_8128260);
}

/* register form: calls npc_runFlagConditionalText outside this file, which has no typed C interface yet */
static void call_sub_8127E9C(void) {
    GUEST_CALL(npc_runFlagConditionalText);
}

/* register form: calls npc_renderEntryRows outside this file, which has no typed C interface yet */
static void call_sub_8128008(void) {
    GUEST_CALL(npc_renderEntryRows);
}

/* register form: calls bg_ReloadBackgroundRegion_5_3_81281C0 outside this file, which has no typed C interface yet */
static void call_bg_reload_region(void) {
    GUEST_CALL(bg_ReloadBackgroundRegion_5_3_81281C0);
}

/* register form: calls battleObject_drawIconSprites_81281E0 outside this file, which has no typed C interface yet */
static void call_sub_81281E0(void) {
    GUEST_CALL(battleObject_drawIconSprites_81281E0);
}

/* register form: calls battle_checkSubFlags_8128280 outside this file, which has no typed C interface yet */
static void call_sub_8128280(void) {
    GUEST_CALL(battle_checkSubFlags_8128280);
}

/* ---- typed function ---- */

/*
 * Full scene-reset routine called when entering/exiting a battle or cutscene.
 * Clears VRAM and graphics buffers, initialises the render-info header,
 * sets the transition/fade state struct at r5, loads a fade palette entry,
 * writes the screen-fade mode byte, and rebuilds backgrounds & palettes.
 */
static void init_battle_scene(SubMenu *state, Toolkit *toolkit) {
    /* 1. Clear display memory */
    call_zero_fill_vram_sub_8127A1C();
    call_zero_fill_byte_3001960();
    call_zero_fill_gfx_sub_8127A1C();

    /* 2. One-time subsystem init (r0=0x10) */
    call_init_something(0x10);

    /* 3. Initialise render-info struct: set fade timer, clear per-plane flags */
    RenderInfo *render = toolkit->RenderInfoPtr;
    render->LCDControl = RENDER_FADE_TIMER;
    render->BGScrollXOffset = 0;
    render->BGScrollY = 0;
    render->BG1ScrollXAlt = 0;
    render->BGScrollY2 = 0;
    render->BG2ScrollX = 0;
    render->BG3ScrollY = 0;

    /* 4. Transition state: mode byte and sub-state byte */
    state->JumpOffset01 = 4;   /* transition mode = active */
    state->JumpOffset02 = 0;   /* sub-state = idle */

    /* 5. Start screen fade (type 8, speed 0x10) */
    call_set_screen_fade(8, 0x10);

    /* 6. Additional scene setup calls */
    call_sub_8046664_sub_8127A1C();
    call_sub_8127CB8();

    /* 7. Save current scene ID into transition struct */
    state->EntryCount = dword_2001140.unk_00;

    /* 8. Initialise fade/transition parameters */
    state->PieceXOrCount = 4;      /* step count */
    state->CursorA = 0;      /* current step */
    state->CursorB = 0;
    state->ListRow = 0;
    state->ListTop = 0;
    state->CursorAPrev = 0xFF;   /* "no entry" markers */
    state->CursorBPrev = 0xFF;
    state->PieceY = 0xFF;
    state->PageScroll = 0xFF;

    /* 9. Look up fade palette step (a=0, b=dword_8127980) */
    FadePair fade = call_fade_lookup(0, A_dword_8127980);
    state->SubStateOffset = fade.step;
    state->PaletteStep = fade.frame;
    state->FrameCounter = fade.step;
    state->TextParam = fade.frame;

    /* 10. Post-fade setup */
    call_sub_81283A0();

    /* 11. Write fade-engine control bytes */
    byte_2000FE0.unk_00 = 7;  /* fade type */
    byte_2000FE0.unk_01 = 4;  /* fade direction */

    /* 12. Rebuild display: palettes, background map, tile regions */
    call_sub_8128500();
    call_palette_fill_fade();
    call_sub_8127E9C();
    call_sub_8128008();
    call_bg_reload_region();
    call_sub_81281E0();
    call_sub_8128280();
}

/* ---- thin adapter ---- */

/* battle_sceneReset_8127A1C(r5 = transition-state ptr, r10 = toolkit ptr) — full scene reset */
Next battle_sceneReset_8127A1C(void) {
    init_battle_scene(G(SubMenu, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── emailMenu_runSubStateTick_8127ACC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_show_icon_sprites_state *r5; } call_battleObject_drawIconSprites_81281E0_result;
/* register form: generated wrapper: battleObject_drawIconSprites_81281E0 has no typed C interface yet */
static inline call_battleObject_drawIconSprites_81281E0_result call_battleObject_drawIconSprites_81281E0(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_drawIconSprites_81281E0);
    return (call_battleObject_drawIconSprites_81281E0_result){ G(Rec_show_icon_sprites_state, R5) };
}

typedef struct { u32 r5; } call_fieldEntityTileAnimTick_8127F54_result;
/* register form: generated wrapper: fieldEntityTileAnimTick_8127F54 has no typed C interface yet */
static inline call_fieldEntityTileAnimTick_8127F54_result call_fieldEntityTileAnimTick_8127F54(Rec_fieldEntityTileAnimTick_8127F54_entity *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(fieldEntityTileAnimTick_8127F54);
    return (call_fieldEntityTileAnimTick_8127F54_result){ R5 };
}

typedef struct { u32 r5; } call_sub_8127FE4_result;
/* register form: generated wrapper: sub_8127FE4 has no typed C interface yet */
static inline call_sub_8127FE4_result call_sub_8127FE4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8127FE4);
    return (call_sub_8127FE4_result){ R5 };
}

typedef struct { u32 r5; } call_battle_checkSubFlags_8128280_result;
/* register form: generated wrapper: battle_checkSubFlags_8128280 has no typed C interface yet */
static inline call_battle_checkSubFlags_8128280_result call_battle_checkSubFlags_8128280(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkSubFlags_8128280);
    return (call_battle_checkSubFlags_8128280_result){ R5 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_emailMenu_runSubStateTick_8127ACC;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_emailMenu_runSubStateTick_8127ACC call_entity_runAllUpdateHandlers_80465BC_emailMenu_runSubStateTick_8127ACC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_emailMenu_runSubStateTick_8127ACC){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_updateEStructSprites_80465F8_result_emailMenu_runSubStateTick_8127ACC;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_emailMenu_runSubStateTick_8127ACC call_battle_updateEStructSprites_80465F8_emailMenu_runSubStateTick_8127ACC(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_emailMenu_runSubStateTick_8127ACC){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* emailMenu_runSubStateTick_8127ACC: entity update pipeline.
 * Runs the state handler selected by the entity's state byte (entity + 2),
 * then battleObject_drawIconSprites_81281E0, the tile-animation tick, sub_8127FE4, the sub-flag check,
 * the update handlers, and the sprite update, in that order.
 * Outputs r8-r12 are left by battle_updateEStructSprites_80465F8. */

/* register form: the state handler is a run-time table entry reached through a
 * code address, so it is called with GUEST_CALL_ADDR. It may change r4-r7 and r5,
 * which the following calls depend on. */
static void call_state_handler_emailMenu_runSubStateTick_8127ACC(u32 handler_addr, u32 state_offset) {
    GUEST_CALL_ADDR(handler_addr);
}

/* register form: battleObject_drawIconSprites_81281E0 takes r4-r7 exactly as the dispatched handler left
 * them. The handler is only known at run time, so these values are forwarded
 * straight from the guest registers instead of being passed in as parameters.
 * Returns the entity pointer (r5) that battleObject_drawIconSprites_81281E0 leaves behind. */
static Rec_show_icon_sprites_state *run_entity_setup_after_handler(void) {
    return call_battleObject_drawIconSprites_81281E0(R4, R5, R6, R7).r5;
}

static void run_entity_update_pipeline(u32 entity) {
    /* The state byte is a byte offset into the handler table. */
    u32 state_offset = LD8(entity + 2);
    u32 handler_addr = off_8127AF8[state_offset / sizeof(*off_8127AF8)];

    call_state_handler_emailMenu_runSubStateTick_8127ACC(handler_addr, state_offset);

    entity = (u32)(uintptr_t)run_entity_setup_after_handler();
    entity = call_fieldEntityTileAnimTick_8127F54(G(Rec_fieldEntityTileAnimTick_8127F54_entity, entity)).r5;
    entity = call_sub_8127FE4(entity).r5;
    entity = call_battle_checkSubFlags_8128280(entity).r5;

    call_entity_runAllUpdateHandlers_80465BC_emailMenu_runSubStateTick_8127ACC();
    call_battle_updateEStructSprites_80465F8_emailMenu_runSubStateTick_8127ACC();
}

/* emailMenu_runSubStateTick_8127ACC(r2 r4 r5 r6 r7 r10 lr) -> r8 r9 r10 r11 r12 */
Next emailMenu_runSubStateTick_8127ACC(void) {
    run_entity_update_pipeline(R5);
    RETURN_TO_CALLER();
}

/* ── setFadeModeIfFading_8127B08 ── */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_is_screen_fade_active_sub_8127B08(int *fade_active_out) {
    u32 result = screen_fade_active_flag();
    *fade_active_out = ((u32)result == (u32)1) ? 0 : 1;
    return result;
}

/* Write 4 to [obj+2] (set fade mode) when the screen fade is active.
 * When the fade is NOT active, pass through IsScreenFadeActive's r0 unchanged.
 * The callee's flags (n z c v) remain in the emulator from GUEST_CALL;
 * on the active path the original's "mov r0, #4" leaves N=0, Z=0 which
 * matches the callee's Z=0/N=0 (boolean return), so no re-set is needed. */
static u32 set_fade_mode_if_active(SubMenu *obj_ptr) {
    int active;
    u32 r0 = call_is_screen_fade_active_sub_8127B08(&active);
    if (active) {
        r0 = 4;
        obj_ptr->JumpOffset02 = 4;
    }
    return r0;
}

/* setFadeModeIfFading_8127B08(r5 = battle-object pointer) -> r0, nz c v */
Next setFadeModeIfFading_8127B08(void) {
    R0 = set_fade_mode_if_active(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_HandleInput_8127B18 ── */
/* register form: calls IsButtonPressed outside this file, which has no typed C interface yet */
static bool is_button_pressed(u32 button) {
    R0 = button;
    GUEST_CALL(IsButtonPressed);
    return !ZERO_FLAG();
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_effect(u32 effect) {
    R0 = effect;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls submenu_ConfirmExitAndFade_811FB64 outside this file, which has no typed C interface yet */
static void confirm_exit_and_fade_811FB64(u32 arg) {
    R0 = arg;
    GUEST_CALL(submenu_ConfirmExitAndFade_811FB64);
}

/* register form: calls battleObject_playActorTextScript_8128318 outside this file, which has no typed C interface yet */
static void call_sub_8128318(void) {
    GUEST_CALL(battleObject_playActorTextScript_8128318);
}

/* register form: calls npc_renderEntryRows outside this file, which has no typed C interface yet */
static void call_sub_8128008_sub_8127B18(void) {
    GUEST_CALL(npc_renderEntryRows);
}

/* register form: calls bg_ReloadBackgroundRegion_5_3_81281C0 outside this file, which has no typed C interface yet */
static void call_bg_reload_background_region_5_3_81281C0(void) {
    GUEST_CALL(bg_ReloadBackgroundRegion_5_3_81281C0);
}

/* register form: calls battleObject_advanceAnimTableBy0xFF_8120CC8 outside this file, which has no typed C interface yet */
static void call_sub_8120CC8(u32 a, u32 b, u32 *out0, u32 *out1) {
    R0 = a;
    R1 = b;
    GUEST_CALL(battleObject_advanceAnimTableBy0xFF_8120CC8);
    *out0 = (u8)R0;
    *out1 = (u8)R1;
}

/* register form: calls menu_adjustCursorOrValue_811F7F8 outside this file, which has no typed C interface yet */
static u32 call_sub_811F7F8(u32 a, u32 b, u32 c, u32 d) {
    R0 = a;
    R1 = b;
    R2 = c;
    R3 = d;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return R0;
}

/* Process B/A/Start and the held-input helper for this submenu screen. */
static void submenu_handle_input_8127B18(SubMenu *state, Toolkit *toolkit) {
    if (is_button_pressed(JOYPAD_B)) {
        confirm_exit_and_fade_811FB64(8);
        return;
    }

    if (is_button_pressed(JOYPAD_A)) {
        if (state->EntryCount == 0) {
            confirm_exit_and_fade_811FB64(8);
            return;
        }
        call_sub_8128318();
        call_sub_8128008_sub_8127B18();
        call_bg_reload_background_region_5_3_81281C0();
        play_sound_effect(SOUND_MENU_SELECT);
        return;
    }

    if (state->EntryCount == 0)
        return;

    if (is_button_pressed(JOYPAD_START)) {
        state->JumpOffset02 = 0x0C;
        play_sound_effect(SOUND_MENU_SELECT);
        u32 out0, out1;
        call_sub_8120CC8(0, A_dword_8127980, &out0, &out1);
        state->FrameCounter = out0;
        state->TextParam = out1;
        return;
    }

    Joypad *joypad = toolkit->JoypadPtr;
    u32 low_held = joypad->LowSensitivityHeld;
    if (call_sub_811F7F8(low_held, 4, 0, 0) != 0) {
        call_sub_8128008_sub_8127B18();
        call_bg_reload_background_region_5_3_81281C0();
    }
}

Next submenu_HandleInput_8127B18(void) {
    submenu_handle_input_8127B18(G(SubMenu, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── chatbox_completeCutsceneStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_chatbox_completeCutsceneStep(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag(u32 flag) {
    story_flag_clear(flag);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

typedef struct { u32 r2, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_npc_renderEntryRows_result;
/* register form: generated wrapper: npc_renderEntryRows has no typed C interface yet */
static inline call_npc_renderEntryRows_result call_npc_renderEntryRows(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_renderEntryRows);
    return (call_npc_renderEntryRows_result){ R2, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { SubMenu *r5; u32 r6, r7; } call_bg_ReloadBackgroundRegion_5_3_81281C0_result;
/* register form: generated wrapper: bg_ReloadBackgroundRegion_5_3_81281C0 has no typed C interface yet */
static inline call_bg_ReloadBackgroundRegion_5_3_81281C0_result call_bg_ReloadBackgroundRegion_5_3_81281C0(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(bg_ReloadBackgroundRegion_5_3_81281C0);
    return (call_bg_ReloadBackgroundRegion_5_3_81281C0_result){ G(SubMenu, R5), R6, R7 };
}

typedef struct { u32 r5, r6, r7; } call_chatbox_runVariantScript_8127ED4_result;
/* register form: generated wrapper: chatbox_runVariantScript_8127ED4 has no typed C interface yet */
static inline call_chatbox_runVariantScript_8127ED4_result call_chatbox_runVariantScript_8127ED4(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_runVariantScript_8127ED4);
    return (call_chatbox_runVariantScript_8127ED4_result){ R5, R6, R7 };
}

/* chatbox_completeCutsceneStep: 08127B94-08127BE4 */

#define CUTSCENE_CLEAR_FLAG_BASE 0x1D20
#define CUTSCENE_SET_FLAG_BASE   0x1DA0
#define CUTSCENE_RECORD_SIZE     0x20
#define CUTSCENE_RECORD_FLAGS    0x18  /* u32 at +0x18; the flag index is in its upper halfword */

/* Finishes a cutscene step: swaps the entry's event flags, redraws the NPC rows and
 * background, then runs the follow-up script. Returns saved_r4 unchanged, since the
 * original restores r4 from the stack on every path. */
static u32 chatbox_complete_cutscene_step(SubMenu *chatbox, u32 saved_r4) {
    /* Stop early unless the mask check passes (beq returns when Z is set). */
    if (call_chatbox_mask_eFlags2009F38_chatbox_completeCutsceneStep(8))
        return saved_r4;

    /* Find this entry's record: base + (u16 at +0x20 + u16 at +0x24) * 0x20. */
    u32 slot = (u32)chatbox->CursorA + (u32)chatbox->CursorB;
    u32 *record = G(u32, A_dword_2027590 + slot * CUTSCENE_RECORD_SIZE);
    u32 flag_index = record[6] >> 16;

    /* Clear the old flag and set the new one, both offset by the record's index. */
    call_ClearEventFlag(CUTSCENE_CLEAR_FLAG_BASE + flag_index);
    call_SetEventFlag(CUTSCENE_SET_FLAG_BASE + flag_index);

    /* Redraw the NPC rows, then reload the background region. */
    SubMenu *rows_r5 = call_npc_renderEntryRows((u32)(uintptr_t)chatbox).r5;
    SubMenu *region_r5 = call_bg_ReloadBackgroundRegion_5_3_81281C0(rows_r5).r5;

    /* Mark the chatbox state as 4 and run the follow-up script with argument 1. */
    region_r5->JumpOffset02 = 4;
    call_chatbox_runVariantScript_8127ED4(1, 4, region_r5);

    return saved_r4;
}

Next chatbox_completeCutsceneStep(void) {
    R4 = chatbox_complete_cutscene_step(G(SubMenu, R5), R4);
    RETURN_TO_CALLER();
}

/* ── emailMenu_sortMenuInputTick_8127BE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_sub_8127BE4;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_sub_8127BE4 call_IsButtonPressed_sub_8127BE4(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_sub_8127BE4){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4; SubMenu *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_sub_8127BE4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8127BE4 call_PlaySoundEffect_sub_8127BE4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8127BE4){ R4, G(SubMenu, R5), R6, R7, R10 };
}

typedef struct { u32 r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battle_fieldLockApply_result;
/* register form: generated wrapper: battle_fieldLockApply has no typed C interface yet */
static inline call_battle_fieldLockApply_result call_battle_fieldLockApply(u32 r5, u32 r8) {
    R5 = r5;
    R8 = r8;
    GUEST_CALL(battle_fieldLockApply);
    return (call_battle_fieldLockApply_result){ R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_npc_renderEntryRows_result_sub_8127BE4;
/* register form: generated wrapper: npc_renderEntryRows has no typed C interface yet */
static inline call_npc_renderEntryRows_result_sub_8127BE4 call_npc_renderEntryRows_sub_8127BE4(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_renderEntryRows);
    return (call_npc_renderEntryRows_result_sub_8127BE4){ R2, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4; SubMenu *r5; u32 r6, r7; } call_bg_ReloadBackgroundRegion_5_3_81281C0_result_sub_8127BE4;
/* register form: generated wrapper: bg_ReloadBackgroundRegion_5_3_81281C0 has no typed C interface yet */
static inline call_bg_ReloadBackgroundRegion_5_3_81281C0_result_sub_8127BE4 call_bg_ReloadBackgroundRegion_5_3_81281C0_sub_8127BE4(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(bg_ReloadBackgroundRegion_5_3_81281C0);
    return (call_bg_ReloadBackgroundRegion_5_3_81281C0_result_sub_8127BE4){ R4, G(SubMenu, R5), R6, R7 };
}

typedef struct { u32 r0, r4; SubMenu *r5; u32 r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result_sub_8127BE4;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result_sub_8127BE4 call_menu_moveCursorUpDown_811FA22_sub_8127BE4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result_sub_8127BE4){ R0, R4, G(SubMenu, R5), R6, R7, R10 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battleObject_animateAndQueueOam_result;
/* register form: generated wrapper: battleObject_animateAndQueueOam has no typed C interface yet */
static inline call_battleObject_animateAndQueueOam_result call_battleObject_animateAndQueueOam(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObject_animateAndQueueOam);
    return (call_battleObject_animateAndQueueOam_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_812848C_result;
/* register form: generated wrapper: email_drawSortMenuTiles_812848C has no typed C interface yet */
static inline call_sub_812848C_result call_sub_812848C(void) {
    GUEST_CALL(email_drawSortMenuTiles_812848C);
    return (call_sub_812848C_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Submenu cursor index: u16 at +0x2A of the battle object (r5). */
#define OBJ_CURSOR_OFS 0x2A

/* One frame of the submenu. B or Start leaves it. A selects the highlighted
 * entry and refreshes the field lock and background. Otherwise the d-pad
 * moves the cursor. Then the object's OAM entry is queued and the sprite
 * update runs. r2 is passed through to PlaySoundEffect. r4..r7 are the
 * registers menu_moveCursorUpDown_811FA22 receives. */
static void submenu_frame(u32 r2, u32 r4, SubMenu *r5, u32 r6, u32 r7, u32 r8) {
    if (!call_IsButtonPressed_sub_8127BE4(JOYPAD_START | JOYPAD_B).z) {
        /* B or Start: leave the submenu */
        r5->JumpOffset02 = 4;
        r5 = call_PlaySoundEffect_sub_8127BE4(SOUND_EXIT_SUBMENU, r2).r5;
    } else if (!call_IsButtonPressed_sub_8127BE4(JOYPAD_A).z) {
        /* A: select the highlighted entry */
        r5 = call_PlaySoundEffect_sub_8127BE4(SOUND_MENU_SELECT, r2).r5;
        u32 entry = dword_8127C54[r5->ListRow];
        if (entry != byte_2000FE0.unk_00) {
            /* new entry: remember it and clear the toggle */
            byte_2000FE0.unk_00 = entry;
            byte_2000FE1 = 0;
        } else {
            /* same entry again: flip bit 2 of the toggle */
            byte_2000FE1 = byte_2000FE1 ^ 4;
        }
        r5 = call_battle_fieldLockApply((u32)(uintptr_t)r5, r8).r5;
        r5 = call_npc_renderEntryRows_sub_8127BE4((u32)(uintptr_t)r5).r5;
        r5 = call_bg_ReloadBackgroundRegion_5_3_81281C0_sub_8127BE4(r5).r5;
    } else {
        /* no A/B/Start: move the cursor with the d-pad */
        Joypad *joypad = eToolkit.JoypadPtr;
        u32 held = joypad->LowSensitivityHeld;
        call_menu_moveCursorUpDown_811FA22_result_sub_8127BE4 moved =
            call_menu_moveCursorUpDown_811FA22_sub_8127BE4(held, 4, 1,
                                               r5->ListRow,
                                               r4, (u32)(uintptr_t)r5, r6, r7);
        r5 = moved.r5;
        r5->ListRow = moved.r0;
    }
    call_battleObject_animateAndQueueOam(r5);
    call_sub_812848C();
}

Next emailMenu_sortMenuInputTick_8127BE4(void) {
    submenu_frame(R2, R4, G(SubMenu, R5), R6, R7, R8);
    RETURN_TO_CALLER();
}

/* ── scene_updateClosing_8127C64 ── */
/* register form: calls battleObject_drawIconSprites_81281E0 outside this file, which has no typed C interface yet */
static void scene_step_81281E0(void) {
    GUEST_CALL(battleObject_drawIconSprites_81281E0);
}

/* register form: calls fieldEntityTileAnimTick_8127F54 outside this file, which has no typed C interface yet */
static void scene_step_8127F54(void) {
    GUEST_CALL(fieldEntityTileAnimTick_8127F54);
}

/* register form: calls sub_8127FE4 outside this file, which has no typed C interface yet */
static void scene_step_8127FE4(void) {
    GUEST_CALL(sub_8127FE4);
}

/* register form: calls battle_checkSubFlags_8128280 outside this file, which has no typed C interface yet */
static void scene_step_8128280(void) {
    GUEST_CALL(battle_checkSubFlags_8128280);
}

/* register form: calls entity_runAllUpdateHandlers_80465BC outside this file, which has no typed C interface yet */
static void run_all_entity_update_handlers(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
}

/* register form: calls battle_updateEStructSprites_80465F8 outside this file, which has no typed C interface yet */
static void scene_step_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static u32 screen_fade_active_sub_8127C64(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();          /* IsScreenFadeActive: Z set when no fade is running */
}

/* register form: calls battle_resetEStructRecords_8046664 outside this file, which has no typed C interface yet */
static void scene_step_8046664(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
}

/* register form: calls story_countMatchedFlagGates_8127EF4 outside this file, which has no typed C interface yet */
static u32 get_exit_value_8127EF4(void) {
    GUEST_CALL(story_countMatchedFlagGates_8127EF4);
    return R0;
}

/* register form: calls ClearPETMenuDataFlag outside this file, which has no typed C interface yet */
static void clear_pet_menu_data_flag(u32 r0v, u32 r1v, u32 r2v, u32 r3v) {
    R0 = r0v;
    R1 = r1v;
    R2 = r2v;
    R3 = r3v;
    GUEST_CALL(ClearPETMenuDataFlag);
}

/* register form: calls next_exitToMap_811F728 outside this file, which has no typed C interface yet */
static void next_exit_to_map(void) {
    GUEST_CALL(next_exitToMap_811F728);
}

/* register form: calls pet_menuExitToMap_811F708 outside this file, which has no typed C interface yet */
static void pet_menu_exit_to_map(u32 r0v, u32 r1v, u32 r2v, u32 r3v) {
    R0 = r0v;
    R1 = r1v;
    R2 = r2v;
    R3 = r3v;
    GUEST_CALL(pet_menuExitToMap_811F708);
}

/* Per-frame update of the scenario-end cutscene: run the scene's script steps
 * and the entity update handlers. While no screen fade is running yet, stop
 * here and let the scene run again next frame. Once the fade is underway,
 * finalize: stop the scene, hand the exit value produced by story_countMatchedFlagGates_8127EF4 to
 * the game state, and return to the map.
 * work: scene object whose +0xD bit 0 selects where the exit value is stored
 *       and which exit routine to use.
 * toolkit: toolkit pointer (oToolkit_GameStatePtr -> game state). */
static void run_closing_scene(SubMenu *work, Toolkit *toolkit) {
    scene_step_81281E0();
    scene_step_8127F54();
    scene_step_8127FE4();
    scene_step_8128280();
    run_all_entity_update_handlers();
    scene_step_80465F8();

    if (!screen_fade_active_sub_8127C64())
        return;                   /* keep the scene running; flags stay as IsScreenFadeActive left them */

    scene_step_8046664();
    u32 exit_value = get_exit_value_8127EF4();

    GameState *game_state = toolkit->GameStatePtr;
    u8 mode = work->YesNoCursor;

    /* bit 0 of the mode byte picks a word store into the game state (+0x78)
     * or a byte store into oGameState_PendingByte */
    if (mode & 1)
        game_state->Unk_78 = exit_value;
    else
        game_state->PendingByte = exit_value;

    /* the original re-reads the mode byte here rather than reusing the value */
    u8 mode_reread = work->YesNoCursor;

    if (mode_reread & 1) {
        /* the original enters ClearPETMenuDataFlag with r0 = 1, r1 = 1,
         * r2 = 1, r3 = mode byte; next_exitToMap then runs with whatever
         * registers ClearPETMenuDataFlag left behind */
        clear_pet_menu_data_flag(1, 1, 1, mode);
        next_exit_to_map();
    } else {
        /* the original enters pet_menuExitToMap with r0 = mode byte
         * (re-read), r1 = 1, r2 = 1, r3 = mode byte (first read) */
        pet_menu_exit_to_map(mode_reread, 1, 1, mode);
    }
}

/* scene_updateClosing_8127C64: run the closing scene; r0-r3 and the flags on exit are whatever
 * the last callee left behind, r5/r10 are untouched. */
Next scene_updateClosing_8127C64(void) {
    run_closing_scene(G(SubMenu, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_setupSceneTiles_8127CB8 ── */
/* register form: calls getKeyedTableEntry_811FB84 outside this file, which has no typed C interface yet */
static u32 compute_tile_descriptor(u32 source, u32 size) {
    R0 = source;
    R1 = size;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return R0;
}

/* register form: calls decompAndCopyData outside this file, which has no typed C interface yet */
static void decompress_data(u32 *init_refs) {
    R0 = (u32)(uintptr_t)init_refs;
    GUEST_CALL(decompAndCopyData);
}

void decompress_navi_graphic(u32 bank_table, u8 *dest_buf, u32 *out_buf);
/* generated wrapper: battle_loadTileGridByNavi_8123300 calls its typed function decompress_navi_graphic directly (C values, no guest registers) */
static inline void call_decompress_text_table(u32 table, u8 *text_dest, u32 *decomp_buf) {
    decompress_navi_graphic(table, text_dest, decomp_buf);
}

/* register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet */
static void copy_bg_tiles(u32 j, u32 i, u32 block, u32 tile_ids, u32 j_size, u32 i_size) {
    u32 save_r4 = R4, save_r5 = R5, save_r6 = R6, save_r7 = R7;
    R0 = j; R1 = i; R2 = block; R3 = tile_ids; R4 = j_size; R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
    R4 = save_r4; R5 = save_r5; R6 = save_r6; R7 = save_r7;
}

/* Build the tile-descriptor table at eDecompInitRefsBuffer from the 3-entry source table,
 * then decompress scene data and blit background tiles for the current battle.
 * The flag byte at battle_state+0xD selects which tile-set variant is used. */
static void setup_battle_scene_tiles(SubMenu *battle_state) {
    u32 variant_flag = battle_state->YesNoCursor;

    /* --- build tile descriptor array (9 entries + null terminator) --- */
    u32 dest_off = 0;
    for (u32 src_off = 0; src_off < 0x30; src_off += 16) {
        /* first two words: compute a descriptor via the tile helper */
        u32 desc = compute_tile_descriptor(
            off_8127DB8[src_off / sizeof(*off_8127DB8)],
            off_8127DB8[src_off / sizeof(*off_8127DB8) + 1]);
        eDecompInitRefsBuffer[dest_off / sizeof(*eDecompInitRefsBuffer)] = desc;
        dest_off += 4;

        /* next two words: copy verbatim (dest-ptr and size) */
        eDecompInitRefsBuffer[dest_off / sizeof(*eDecompInitRefsBuffer)] = off_8127DB8[src_off / sizeof(*off_8127DB8) + 2];
        dest_off += 4;
        eDecompInitRefsBuffer[dest_off / sizeof(*eDecompInitRefsBuffer)] = off_8127DB8[src_off / sizeof(*off_8127DB8) + 3];
        dest_off += 4;
    }
    eDecompInitRefsBuffer[dest_off / sizeof(*eDecompInitRefsBuffer)] = 0; /* null-terminate the descriptor list */

    /* --- decompress main scene data --- */
    decompress_data(eDecompInitRefsBuffer);
    decompress_data(byte_8127DF0);

    /* pick the variant-specific tile-set initRefs based on flag bit 0 */
    u32 variant_refs = ((variant_flag & 1) != 0)
                     ? A_dword_8127D98
                     : A_off_8127D78;
    decompress_data(G(u32, variant_refs));

    /* decompress the per-slot text/background pointer table into script RAM */
    call_decompress_text_table(A_byte_8127D38, eTextScript201BA00, G(u32, A_eDecompBuffer2013A00));

    /* blit the 30×20 tile-grid into VRAM using the selected tile-ID array */
    u32 tile_ids = ((variant_flag & 1) != 0)
                 ? A_eBattleSceneTileIds
                 : A_unk_201C200;
    copy_bg_tiles(0, 0, 1, tile_ids, 0x1E, 0x14);
}

/* battle_setupSceneTiles_8127CB8(r4, r5 = battle_state, r6, r7, r10, lr) -> preserves r4-r7 */
Next battle_setupSceneTiles_8127CB8(void) {
    setup_battle_scene_tiles(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── npc_runFlagConditionalText ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_sub_8127EF4_result;
/* register form: generated wrapper: story_countMatchedFlagGates_8127EF4 has no typed C interface yet */
static inline call_sub_8127EF4_result call_sub_8127EF4(u32 r5) {
    R5 = r5;
    GUEST_CALL(story_countMatchedFlagGates_8127EF4);
    return (call_sub_8127EF4_result){ R0, R5, R6, R7 };
}

typedef struct { SubMenu *r5; u32 r6, r7; } call_chatbox_runVariantScript_8127ED4_result_npc_runFlagConditionalText;
/* register form: generated wrapper: chatbox_runVariantScript_8127ED4 has no typed C interface yet */
static inline call_chatbox_runVariantScript_8127ED4_result_npc_runFlagConditionalText call_chatbox_runVariantScript_8127ED4_npc_runFlagConditionalText(u32 r0, u32 r4, SubMenu *r5) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_runVariantScript_8127ED4);
    return (call_chatbox_runVariantScript_8127ED4_result_npc_runFlagConditionalText){ G(SubMenu, R5), R6, R7 };
}

/* npc_runFlagConditionalText (0x08127E9C).
 * If the word at +0x1E is zero, the text mode is 2. Otherwise story_countMatchedFlagGates_8127EF4 runs,
 * and the mode is 1 when its result matches the game-state value selected by
 * bit 0 of the NPC's flag byte (+0xD), or 0 when it does not. The mode is then
 * passed to chatbox_runVariantScript, and the NPC's byte at +2 is cleared.
 * The original pushes and pops r4, so the caller's r4 is returned unchanged. */
static u32 npc_run_flag_text(u32 preservedR4, SubMenu *npc, Toolkit *toolkit) {
    u32 mode;
    SubMenu *npcAfter = npc;

    if (npc->EntryCount == 0) {
        mode = 2;
    } else {
        call_sub_8127EF4_result sub = call_sub_8127EF4((uintptr_t)npc);
        GameState *gameState;
        u32 flagByte;
        u32 expected;

        npcAfter = G(SubMenu, sub.r5);
        gameState = toolkit->GameStatePtr;
        flagByte = npcAfter->YesNoCursor;

        if (flagByte & 1)
            expected = gameState->Unk_78;
        else
            expected = gameState->PendingByte;

        mode = (sub.r0 == expected) ? 1 : 0;
    }

    {
        call_chatbox_runVariantScript_8127ED4_result_npc_runFlagConditionalText chat =
            call_chatbox_runVariantScript_8127ED4_npc_runFlagConditionalText(mode, mode, npcAfter);
        chat.r5->JumpOffset02 = 0;
    }

    return preservedR4;
}

Next npc_runFlagConditionalText(void) {
    R4 = npc_run_flag_text(R4, G(SubMenu, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── chatbox_runVariantScript_8127ED4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; SubMenu *r5; u32 r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FDA4_result;
/* register form: generated wrapper: chatbox_runScript_803FDA4 has no typed C interface yet */
static inline call_chatbox_runScript_803FDA4_result call_chatbox_runScript_803FDA4(u32 r0, u32 r1, u32 r4, SubMenu *r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_runScript_803FDA4);
    return (call_chatbox_runScript_803FDA4_result){ R0, R1, R2, R3, G(SubMenu, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_result call_chatbox_runScript_803FD9C(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C);
    return (call_chatbox_runScript_803FD9C_result){ R0, R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_runVariantScript_8127ED4: runs one text script from the eTextScript201BA00 archive.
 * Bit 0 of the chatbox's flags byte (+0xD) selects the second script set, whose index is offset by 0xA.
 * r4 is passed through to the script runner unchanged. Returns the chatbox pointer (r5) from the runner. */
static SubMenu *chatbox_runVariantScript(u32 scriptIdx, u32 r4, SubMenu *chatbox) {
    const u32 archive = A_eTextScript201BA00;
    u8 flags = chatbox->YesNoCursor;

    if (flags & 1)
        return call_chatbox_runScript_803FDA4(archive, scriptIdx + 0xA, r4, chatbox).r5;
    return G(SubMenu, call_chatbox_runScript_803FD9C(archive, scriptIdx, r4, (u32)(uintptr_t)chatbox).r5);
}

/* chatbox_runVariantScript_8127ED4: r0 = script index, r4 and r5 as on entry -> r5 */
Next chatbox_runVariantScript_8127ED4(void) {
    R5 = (u32)(uintptr_t)chatbox_runVariantScript(R0, R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── story_countMatchedFlagGates_8127EF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_sub_8127EF4(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

#define FLAG_LO_BASE 0x1CA0u
#define FLAG_HI_BASE 0x1D20u
#define FLAG_TABLE   byte_812851C

/* Count story event flag pairs (lo/hi) in [0x1CA0, 0x1D20) where both flags are
 * set and the table entry's high bit matches the object byte at offset 0xD's low bit. */
static u32 count_matched_flags(SubMenu *obj_ptr) {
    u32 count = 0;
    for (u32 idx = 0; idx < (FLAG_HI_BASE - FLAG_LO_BASE); idx++) {
        if (call_TestEventFlag_sub_8127EF4(FLAG_LO_BASE + idx))
            continue;
        if (call_TestEventFlag_sub_8127EF4(FLAG_HI_BASE + idx))
            continue;

        u8 table_byte = FLAG_TABLE[idx * 4];
        u8 obj_byte = obj_ptr->YesNoCursor;

        bool table_high = (table_byte & 0x80) != 0;
        bool obj_low = (obj_byte & 1) != 0;

        if (table_high == obj_low)
            count++;
    }
    return count;
}

/* story_countMatchedFlagGates_8127EF4(r5 = object ptr, r10 passthrough) -> r0 = matched count */
Next story_countMatchedFlagGates_8127EF4(void) {
    R0 = count_matched_flags(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── fieldEntityTileAnimTick_8127F54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result_fieldEntityTileAnimTick_8127F54;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_fieldEntityTileAnimTick_8127F54 call_battleObject_queueOamFromTableRow_811FAF4_fieldEntityTileAnimTick_8127F54(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_fieldEntityTileAnimTick_8127F54){ R0, R5, R6, R7 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_fieldEntityTileAnimTick_8127F54;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_fieldEntityTileAnimTick_8127F54 call_battleObject_advanceAnimTableBy0xFF_8120CC8_fieldEntityTileAnimTick_8127F54(u32 index, u32 table) {
    anim_table_read_result result = read_anim_table_byte(index, G(u8, table));
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_fieldEntityTileAnimTick_8127F54){ result.index, result.byte };
}

enum {
    TILE_ANIM_ACTIVE = 0x1E,   /* u8: nonzero while the entity is in use */
    TILE_ANIM_STATE = 0x02,    /* u8: state id */
    TILE_ANIM_FRAME = 0x0C,    /* u8: current animation frame (table row) */
    TILE_ANIM_TIMER = 0x0E,    /* u8: ticks left on the current frame */
    TILE_ANIM_COLUMN = 0x20,   /* u16: column, in units of 16 */
    TILE_ANIM_STATE_HIDDEN = 0x0C,
};

/* Per-frame update of an animated field tile entity: queue its current frame
 * for drawing, then count down the frame timer and advance the animation when
 * it expires. Inactive entities and those in state 0x0C are skipped. */
static void tick_field_tile_anim(u32 entity) {
    if (LD8(entity + TILE_ANIM_ACTIVE) == 0)
        return;
    if (LD8(entity + TILE_ANIM_STATE) == TILE_ANIM_STATE_HIDDEN)
        return;

    u32 position = 0xE0000 | ((u32)LD16(entity + TILE_ANIM_COLUMN) * 0x10 + 0x18);
    u32 frame = LD8(entity + TILE_ANIM_FRAME);
    call_battleObject_queueOamFromTableRow_811FAF4_result_fieldEntityTileAnimTick_8127F54 queued =
        call_battleObject_queueOamFromTableRow_811FAF4_fieldEntityTileAnimTick_8127F54(position, 0x20003, frame,
                                                       A_byte_8127978, 0x40000000);
    entity = queued.r5;

    u32 timer = (u32)LD8(entity + TILE_ANIM_TIMER) - 1;
    ST8(entity + TILE_ANIM_TIMER, timer);
    if (timer != 0)
        return;

    /* Frame expired: fetch the next (frame, duration) pair. */
    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_fieldEntityTileAnimTick_8127F54 next =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_fieldEntityTileAnimTick_8127F54(queued.r0, A_dword_8127980);
    ST8(entity + TILE_ANIM_FRAME, next.index);
    ST8(entity + TILE_ANIM_TIMER, next.byte);
}

/* fieldEntityTileAnimTick_8127F54(r5 = entity) -> r5 (as left by the callee) */
Next fieldEntityTileAnimTick_8127F54(void) {
    u32 saved_r4 = R4;   /* the original pushes and pops r4 */
    tick_field_tile_anim(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_animateAndQueueOam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_animateAndQueueOam;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_animateAndQueueOam call_battleObject_queueOamFromTableRow_811FAF4_battleObject_animateAndQueueOam(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_animateAndQueueOam){ R0, R5, R6, R7 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_animateAndQueueOam;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_animateAndQueueOam call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_animateAndQueueOam(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_animateAndQueueOam){ result.index, result.byte };
}

/* Queue the object's current animation frame as OAM, then tick its frame timer.
 * When the timer runs out, advance to the next entry of the animation table. */
static void battleObject_animateAndQueueOam_impl(SubMenu *obj) {
    u32 oamAttr = 0x420000 | ((u32)obj->ListRow * 0x10 + 0x18);

    call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_animateAndQueueOam queued =
        call_battleObject_queueOamFromTableRow_811FAF4_battleObject_animateAndQueueOam(
            oamAttr, 3, obj->FrameCounter, A_byte_8127978, 0x40000000);

    /* the callee hands back r5 (the object pointer); keep using that */
    obj = G(SubMenu, queued.r5);

    /* byte timer: a stored 0 wraps to 0xFF and does not count as expired */
    u32 timer = ((u32)obj->TextParam - 1) & 0xFF;
    obj->TextParam = timer;
    if (timer == 0) {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_animateAndQueueOam next =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_animateAndQueueOam(queued.r0, dword_8127980);
        obj->FrameCounter = next.index;   /* new animation frame index */
        obj->TextParam = next.byte;  /* new frame duration */
    }
}

/* battleObject_animateAndQueueOam(r5 = battle object); r4 is preserved */
Next battleObject_animateAndQueueOam(void) {
    u32 savedR4 = R4;
    battleObject_animateAndQueueOam_impl(G(SubMenu, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── sub_8127FE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_object_computeAndQueueOamEntry_811FA98_result_sub_8127FE4;
/* register form: generated wrapper: object_computeAndQueueOamEntry_811FA98 has no typed C interface yet */
static inline call_object_computeAndQueueOamEntry_811FA98_result_sub_8127FE4 call_object_computeAndQueueOamEntry_811FA98_sub_8127FE4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
    return (call_object_computeAndQueueOamEntry_811FA98_result_sub_8127FE4){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Arguments of object_computeAndQueueOamEntry_811FA98 that are fixed for this object. */
#define SUB_8127FE4_R0 0xE10014u
#define SUB_8127FE4_R1 0x20002u
#define SUB_8127FE4_R4 4u
#define SUB_8127FE4_R6 0x30CA4Cu
#define SUB_8127FE4_R7 0x35u

/* Queue this object's OAM entry, using its two halfwords at +0x1E and +0x24. */
static void queue_object_oam_entry_sub_8127FE4(u32 object) {
    u32 value_1e = LD16(object + 0x1E);
    u32 value_24 = LD16(object + 0x24);

    call_object_computeAndQueueOamEntry_811FA98_sub_8127FE4(SUB_8127FE4_R0, SUB_8127FE4_R1, value_1e, value_24,
                                                SUB_8127FE4_R4, SUB_8127FE4_R6, SUB_8127FE4_R7);
}

/* sub_8127FE4(r5 = object); r5 is left unchanged */
Next sub_8127FE4(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;   /* the original pushes and pops r4, r6, r7 */
    queue_object_oam_entry_sub_8127FE4(R5);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── npc_renderEntryRows ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; Rec_npc_render_entry_rows_body_table *r5; } call_buildNpcEntryEventTable_81280DC_result;
/* register form: generated wrapper: buildNpcEntryEventTable_81280DC has no typed C interface yet */
static inline call_buildNpcEntryEventTable_81280DC_result call_buildNpcEntryEventTable_81280DC(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(buildNpcEntryEventTable_81280DC);
    return (call_buildNpcEntryEventTable_81280DC_result){ R2, G(Rec_npc_render_entry_rows_body_table, R5) };
}

typedef struct { u32 r1, r2, r8, r9; Toolkit *r10; u32 r11, r12; } call_renderTextGfx_8045F8C_result_npc_renderEntryRows;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_npc_renderEntryRows call_renderTextGfx_8045F8C_npc_renderEntryRows(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_npc_renderEntryRows){ R1, R2, R8, R9, G(Toolkit, R10), R11, R12 };
}

/* Entry-time r4..r7. The original restores them from its push/pop, so the adapter writes them back. */
typedef struct {
    u32 r4; SubMenu *r5; u32 r6, r7;
} npc_entry_regs;

/* Address of NPC entry record `index` (32-byte records at dword_2027590). */
static u32 *npc_entry_record(u32 index) {
    return G(u32, A_dword_2027590 + index * 0x20);
}

/* Renders the NPC entry rows (at most four). `toolkit` is the r10 pointer.
 * The renderTextGfx calls can change r10, so the current value is tracked
 * in `toolkit` after each call. r4..r7 are returned as they came in. */
static npc_entry_regs npc_render_entry_rows_body(u32 entryR4, SubMenu *entryR5, u32 entryR6, u32 entryR7, Toolkit *toolkit) {
    npc_entry_regs kept = { entryR4, entryR5, entryR6, entryR7 };
    u32 rowCount = entryR5->EntryCount;
    Rec_npc_render_entry_rows_body_table *table;
    u32 firstEntry;
    u32 count;

    if (rowCount > 4)
        rowCount = 4;

    /* The table builder returns the table pointer in r5. */
    table = call_buildNpcEntryEventTable_81280DC(0x201, rowCount, (uintptr_t)entryR5).r5;

    firstEntry = table->unk_24;
    count = table->unk_1E;
    if (count == 0)
        return kept;
    if (count > 4)
        count = 4;

    for (u32 i = 0; i < count; i++) {
        u32 offset = i * 0x5C0;                 /* per-row buffer and VRAM stride */
        u32 record = (u32)(uintptr_t)npc_entry_record(firstEntry + i);

        /* Line 1: text from record+0x14 */
        toolkit = call_renderTextGfx_8045F8C_npc_renderEntryRows(A_unk_2025700, LD8(record + 0x14),
                      A_byte_2017A20 + offset, 0x6004020 + offset,
                      0xB, 1, A_textFontGlyphTiles_86A5D60, 0).r10;

        /* Line 2: text from record+0x10 */
        toolkit = call_renderTextGfx_8045F8C_npc_renderEntryRows(A_unk_2025700, LD8(record + 0x10),
                      A_unk_2017D20 + offset, 0x6004320 + offset,
                      8, 1, A_textFontGlyphTiles_86A5D60, 0).r10;

        /* Store the high halfword of record+0x1C into the toolkit's display slot */
        G(S200A220, G(Toolkit, toolkit)->Unk200a220_Ptr)->Unk_08 = LD32(record + 0x1C) >> 16;

        /* Row label */
        toolkit = call_renderTextGfx_8045F8C_npc_renderEntryRows(A_eTextScript201BA00, 3,
                      A_npcEntryRowNameBuffers + offset, 0x6004560 + offset,
                      2, 1, A_textFontGlyphTiles_86A5D60, 0).r10;
    }

    return kept;
}

/* Thin adapter: reads r4..r7 and r10, calls the typed body, writes r4..r7 back. */
Next npc_renderEntryRows(void) {
    npc_entry_regs kept = npc_render_entry_rows_body(R4, G(SubMenu, R5), R6, R7, G(Toolkit, R10));
    R4 = kept.r4;
    R5 = (u32)(uintptr_t)kept.r5;
    R6 = kept.r6;
    R7 = kept.r7;
    RETURN_TO_CALLER();
}

/* ── buildNpcEntryEventTable_81280DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

typedef struct { u32 r0, r2, r3, r4; } call_npc_checkEntryEventFlagOrHidden_812818C_result;
/* register form: generated wrapper: npc_checkEntryEventFlagOrHidden_812818C has no typed C interface yet */
static inline call_npc_checkEntryEventFlagOrHidden_812818C_result call_npc_checkEntryEventFlagOrHidden_812818C(u32 r2, u32 r3, u32 r5) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(npc_checkEntryEventFlagOrHidden_812818C);
    return (call_npc_checkEntryEventFlagOrHidden_812818C_result){ R0, R2, R3, R4 };
}

enum {
    NPC_TABLE_BYTES     = 0x170,   /* four entries */
    NPC_ENTRY_BYTES     = 0x5C,    /* two rows of 23 tilemap cells */
    NPC_ROW_BYTES       = 0x2E,

    NPC_NAME_COLUMN     = 0,
    NPC_NAME_WIDTH      = 11,
    NPC_MIDDLE_COLUMN   = 12,
    NPC_MIDDLE_WIDTH    = 8,
    NPC_LAST_COLUMN     = 21,
    NPC_LAST_WIDTH      = 2,

    NPC_TEXT_PALETTE    = 7,
    NPC_TEXT_ATTR       = NPC_TEXT_PALETTE << 12,  /* tilemap palette 7 */
    NPC_MIDDLE_ATTR     = 0x9000                   /* tilemap palette 9 */
};

/* Fill a run of two-tile-high cells with consecutive tiles (even tile on the top
 * row, the next one below it). Returns the first tile after the run. */
static u32 write_tall_cells(u32 entry, u32 column, u32 width, u32 tile, u32 attr) {
    for (u32 i = 0; i < width; i++) {
        u32 offset = (column + i) * 2;
        u32 top = tile | attr;

        ST16(entry + offset, top);
        ST16(entry + NPC_ROW_BYTES + offset, top + 1);
        tile += 2;
    }
    return tile;
}

/* Clear the NPC entry tilemap table, then lay out the tiles of each entry.
 * The first span's attribute depends on the entry's event flag / hidden state.
 * Returns the value the original leaves in r2. */
static u32 build_npc_entry_table(u32 tile, u32 count, u32 context) {
    call_ZeroFillByByte(unk_2026700, NPC_TABLE_BYTES);
    if (count == 0)
        return NPC_TEXT_PALETTE;  /* r2 still holds the palette number */

    s32 index = 0;
    do {
        u32 entry = A_unk_2026700 + NPC_ENTRY_BYTES * index;
        u32 nameAttr = call_npc_checkEntryEventFlagOrHidden_812818C(NPC_TEXT_ATTR, index, context).r2;

        tile = write_tall_cells(entry, NPC_NAME_COLUMN, NPC_NAME_WIDTH, tile, nameAttr);
        tile += 2;  /* the blank column between spans also skips its two tiles */
        tile = write_tall_cells(entry, NPC_MIDDLE_COLUMN, NPC_MIDDLE_WIDTH, tile, NPC_MIDDLE_ATTR);
        tile += 2;
        tile = write_tall_cells(entry, NPC_LAST_COLUMN, NPC_LAST_WIDTH, tile, NPC_TEXT_ATTR);

        index++;
    } while (index < (s32)count);

    return NPC_TEXT_ATTR;
}

/* buildNpcEntryEventTable_81280DC(r0 = first tile, r1 = entry count, r5) -> r2 */
Next buildNpcEntryEventTable_81280DC(void) {
    u32 count = R1;
    R2 = build_npc_entry_table(R0, count, R5);
    R1 = count;  /* r1 is preserved for the caller */
    RETURN_TO_CALLER();
}

/* ── npc_checkEntryEventFlagOrHidden_812818C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_npc_checkEntryEventFlagOrHidden_812818C(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* npc_checkEntryEventFlagOrHidden_812818C: 0812818C-081281C0 THUMB (bn6f)
 * Returns `value` if the NPC entry's event flag is set, else 0x8000 (hidden).
 * The flag id comes from a 0x20-byte record in the table dword_2027590,
 * indexed by the object's CursorB plus `index`.
 * The flag test does not touch the caller's registers, so only r2 is written back. */

/* Entry records are 0x20 bytes (8 dwords); the event flag is the dword at +0x18. */
enum {
    ENTRY_RECORD_DWORDS = 0x20 / 4,
    ENTRY_FLAG_DWORD = 0x18 / 4,
};

#define ENTRY_EVENT_FLAG_BASE 0x1D20  /* event flag ids for NPC entries start here */
#define NPC_HIDDEN_VALUE 0x8000       /* returned when the entry's flag is clear */

/* Event flag id for entry `index` of an object: upper half-word of its record, plus the base. */
static u32 npc_entry_event_flag(SubMenu *object, u32 index) {
    u32 slot = object->CursorB + index;
    u32 flag_word = slot * ENTRY_RECORD_DWORDS + ENTRY_FLAG_DWORD;
    return (dword_2027590[flag_word] >> 16) + ENTRY_EVENT_FLAG_BASE;
}

/* Returns NPC_HIDDEN_VALUE when the flag is clear, else `value` unchanged. */
static u32 npc_value_if_entry_flag_set(u32 value, SubMenu *object, u32 index) {
    u32 flag = npc_entry_event_flag(object, index);
    /* TestEventFlag: Z is set when the flag is clear */
    if (call_TestEventFlag_npc_checkEntryEventFlagOrHidden_812818C(flag))
        return NPC_HIDDEN_VALUE;
    return value;
}

Next npc_checkEntryEventFlagOrHidden_812818C(void) {
    R2 = npc_value_if_entry_flag_set(R2, G(SubMenu, R5), R3);
    RETURN_TO_CALLER();
}

/* ── bg_ReloadBackgroundRegion_5_3_81281C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles_result_bg_ReloadBackgroundRegion_5_3_81281C0;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_bg_ReloadBackgroundRegion_5_3_81281C0 call_CopyBackgroundTiles_bg_ReloadBackgroundRegion_5_3_81281C0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_bg_ReloadBackgroundRegion_5_3_81281C0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* bg_ReloadBackgroundRegion_5_3_81281C0: reloads one 32x32 tile block region (5, 3)
 * from the tile-id table at 0x02026700, but only when the halfword at +0x1E of the
 * object passed in r5 is non-zero. The original pops r4-r5 back on both paths. */
typedef struct {
    u32 r4;
    SubMenu *r5;
} BgRegionRegs;

static BgRegionRegs reload_bg_region(SubMenu *object, u32 entry_r4, SubMenu *entry_r5) {
    BgRegionRegs kept = { entry_r4, entry_r5 };

    if (object->EntryCount == 0)   /* nothing to reload */
        return kept;

    /* CopyBackgroundTiles(j = 5, i = 3, block = 2, tile_ids, j_size = 0x17, i_size = 8) */
    call_CopyBackgroundTiles_bg_ReloadBackgroundRegion_5_3_81281C0(5, 3, 2, A_unk_2026700, 0x17, 8);
    return kept;                    /* r4 and r5 are restored to their entry values */
}

/* sub_81281C0(r5 = object) -> r2 r4 r5 r6 r7 */
Next bg_ReloadBackgroundRegion_5_3_81281C0(void) {
    BgRegionRegs kept = reload_bg_region(G(SubMenu, R5), R4, G(SubMenu, R5));
    R4 = kept.r4;
    R5 = (u32)(uintptr_t)kept.r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_drawIconSprites_81281E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_sub_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sub_802FE28_result call_sub_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sub_802FE28_result){ R0, R5, R6, R7 };
}

/* Display up to four icon sprites via the sprite-queue routine.
 * r5 points to a battle-object state struct:
 *   [0x1E] u16  number of icons (0 = skip; values above 4 are clamped to 4),
 *   [0x24] u16  index of the first icon's record in the dword_2027590 array
 *               (each record is 0x20 bytes; the index is re-read every iteration).
 * Per icon i:
 *   - screen position: halfword pair i from the byte_8128250 ROM table,
 *     packed as (first << 16 | second) into attr01's low 16 bits.
 *   - tile number: high halfword of word 0 of the record, bit 7 cleared,
 *     scaled by 4 and offset by base tile 0x210.
 *   - attr2: (0xA << 12) | (2 << 10) | tile = 0xA800 | tile.
 * Calls sprite_queueOamEntryThunk_802FE28(attr01, attr2, 0, 2) for each icon.
 * r5 is unchanged on return (it is saved/restored via push/pop in the original). */
static Rec_show_icon_sprites_state *show_icon_sprites(Rec_show_icon_sprites_state *state) {
    u32 count = state->unk_1E;
    if (count == 0)
        return state;
    if (count > 4)
        count = 4;

    for (u32 i = 0; i < count; i++) {
        /* packed on-screen position of icon i (two halfwords in ROM) */
        const Rec_byte_8128250 *posAddr = &byte_8128250[i];
        u32 packedPos = (posAddr->unk_00 << 16) | posAddr->unk_02;

        /* sprite record: base + (firstIndex + i) * 32 bytes */
        u32 *record = G(u32, A_dword_2027590 + ((u32)state->unk_24 + i) * 0x20);

        /* tile number from high halfword of record word 0 */
        u32 tile = 0x210 + (((*record >> 16) & ~0x80u) << 2);

        /* attr01 = OBJ base | packedPos; attr2 = 0xA800 | tile */
        call_sub_802FE28(0x40000000u | packedPos,
                         0xA800u | tile,
                         0,
                         2);
    }

    return state;
}

/* battleObject_drawIconSprites_81281E0(r5 = state ptr) -> r5 (unchanged) */
Next battleObject_drawIconSprites_81281E0(void) {
    R5 = (u32)(uintptr_t)show_icon_sprites(G(Rec_show_icon_sprites_state, R5));
    RETURN_TO_CALLER();
}

/* ── palette_fillBufferWithFadeByte_8128260 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 FillEnd; } call_HalfwordFill_result_palette_fillBufferWithFadeByte_8128260;
/* register form: generated wrapper: HalfwordFill has no typed C interface yet */
static inline call_HalfwordFill_result_palette_fillBufferWithFadeByte_8128260 call_HalfwordFill_palette_fillBufferWithFadeByte_8128260(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(HalfwordFill);
    return (call_HalfwordFill_result_palette_fillBufferWithFadeByte_8128260){ R2 };
}

enum {
    PALETTE_FADE_BUFFER_HALFWORDS = 0x100
};

/* Fill the palette fade buffer (256 halfwords) with the current fade byte,
 * placed in the high byte of each halfword. */
static void fill_palette_fade_buffer(void) {
    u32 fade_byte = byte_812798A; /* Fade byte constant in ROM */
    u32 fill_value = fade_byte << 8;

    call_HalfwordFill_palette_fillBufferWithFadeByte_8128260(A_unk_2026870, PALETTE_FADE_BUFFER_HALFWORDS, fill_value);
}

/* palette_fillBufferWithFadeByte_8128260: no inputs used, no outputs.
 * Clobbers: nz c v r0 r1 r2 lr. Preserves: r3. */
Next palette_fillBufferWithFadeByte_8128260(void) {
    fill_palette_fade_buffer();
    RETURN_TO_CALLER();
}

/* ── battle_checkSubFlags_8128280 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_battle_checkSubFlags_8128280(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r4, r5, r7; } call_battleObject_tickOamSubFlagAnimSlot_81282C0_result;
/* register form: generated wrapper: battleObject_tickOamSubFlagAnimSlot_81282C0 has no typed C interface yet */
static inline call_battleObject_tickOamSubFlagAnimSlot_81282C0_result call_battleObject_tickOamSubFlagAnimSlot_81282C0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_tickOamSubFlagAnimSlot_81282C0);
    return (call_battleObject_tickOamSubFlagAnimSlot_81282C0_result){ R4, R5, R7 };
}

enum {
    SUB_FLAG_SLOT_SIZE = 0x20,     /* stride of the slot table at dword_2027590 */
    SUB_FLAG_SLOT_ID_WORD = 0x18,  /* the slot's sub-flag id is this word's high half */
    SUB_FLAG_EVENT_BASE = 0x1DA0,  /* first event flag used for slot sub-flags */
    SUB_FLAG_MAX_SLOTS = 4
};

/* Tick each of the object's sub-flag animation slots (at most 4) whose event
 * flag is not set. Returns the object pointer, which is left unchanged. */
static u32 tick_unflagged_sub_flag_slots(u32 object) {
    u32 first_slot = LD16(object + 0x24);
    u32 slot_count = LD16(object + 0x1E);

    for (u32 i = 0; i < SUB_FLAG_MAX_SLOTS && i < slot_count; i++) {
        u32 slot = A_dword_2027590 + (first_slot + i) * SUB_FLAG_SLOT_SIZE;
        u32 sub_flag = LD32(slot + SUB_FLAG_SLOT_ID_WORD) >> 16;

        /* Z set means the event flag is clear */
        if (call_TestEventFlag_battle_checkSubFlags_8128280(sub_flag + SUB_FLAG_EVENT_BASE))
            call_battleObject_tickOamSubFlagAnimSlot_81282C0(i);
    }
    return object;
}

/* battle_checkSubFlags_8128280(r5 = battle object) -> r5 */
Next battle_checkSubFlags_8128280(void) {
    R5 = tick_unflagged_sub_flag_slots(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickOamSubFlagAnimSlot_81282C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r5, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_tickOamSubFlagAnimSlot_81282C0;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_tickOamSubFlagAnimSlot_81282C0 call_battleObject_queueOamFromTableRow_811FAF4_battleObject_tickOamSubFlagAnimSlot_81282C0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_tickOamSubFlagAnimSlot_81282C0){ R0, R2, R3, R5, R7 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_tickOamSubFlagAnimSlot_81282C0;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_tickOamSubFlagAnimSlot_81282C0 call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_tickOamSubFlagAnimSlot_81282C0(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_tickOamSubFlagAnimSlot_81282C0){ result.index, result.byte };
}

/* Per-slot animation state: two bytes per slot (current frame, ticks left). */
#define ANIM_SLOT_SIZE     2
#define ANIM_SLOT_FRAME    0
#define ANIM_SLOT_TIMER    1

/* Placement of each slot's sprite: all share one high halfword, and the low
 * halfword steps by 0x10 per slot. */
#define SLOT_POS_HIGH      0x17
#define SLOT_POS_LOW_BASE  0x17
#define SLOT_POS_SPACING   0x10

/* Draw the slot's current animation frame, then count down its timer and move to
 * the next frame when it runs out. */
void tick_oam_anim_slot(u32 slot) {
    Rec_unk_2026870 *state = &unk_2026870[slot];
    u32 frame = state->unk_00;
    u32 position = (SLOT_POS_HIGH << 16) | (SLOT_POS_LOW_BASE + SLOT_POS_SPACING * slot);

    u32 queued_r0 = call_battleObject_queueOamFromTableRow_811FAF4_battleObject_tickOamSubFlagAnimSlot_81282C0(
        position, 0x10002, frame, A_byte_8127984, 0x4000).r0;

    u32 ticks_left = state->unk_01 - 1;
    state->unk_01 = ticks_left;
    if (ticks_left != 0)
        return;

    /* The advance routine takes the queue call's r0 and returns the new frame and duration. */
    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_tickOamSubFlagAnimSlot_81282C0 next =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_tickOamSubFlagAnimSlot_81282C0(queued_r0, &byte_812798A);
    state->unk_00 = next.index;
    state->unk_01 = next.byte;
}

/* battleObject_tickOamSubFlagAnimSlot_81282C0(r0 = slot); r4, r5 and r7 are kept for the caller */
Next battleObject_tickOamSubFlagAnimSlot_81282C0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    tick_oam_anim_slot(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_playActorTextScript_8128318 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { SubMenu *r5; u32 r6, r7; } call_chatbox_runScript_803FE10_result;
/* register form: generated wrapper: chatbox_runScript_803FE10 has no typed C interface yet */
static inline call_chatbox_runScript_803FE10_result call_chatbox_runScript_803FE10(u32 r0, u32 r1, u32 r4, SubMenu *r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_runScript_803FE10);
    return (call_chatbox_runScript_803FE10_result){ G(SubMenu, R5), R6, R7 };
}

typedef struct { u32 r5, r6, r7; } call_chatbox_runScript_803FE08_result;
/* register form: generated wrapper: chatbox_runScript_803FE08 has no typed C interface yet */
static inline call_chatbox_runScript_803FE08_result call_chatbox_runScript_803FE08(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FE08);
    return (call_chatbox_runScript_803FE08_result){ R5, R6, R7 };
}

/* Typed helper for battleObject_playActorTextScript_8128318. The actor's two 16-bit fields pick a 0x20-byte entry in
 * dword_2027590. That entry's word holds the script index (low half) and a second value (high
 * half). Bit 0 of actor byte 0xD selects which chatbox runner plays the script. The runner
 * returns r5..r7; the actor's byte 2 is then set to 8. r4 is passed in and returned unchanged. */
typedef struct {
    u32 r4; SubMenu *r5; u32 r6, r7;
} ActorScriptResult;

static ActorScriptResult run_actor_text_script(u32 entry_r4, SubMenu *actor) {
    ActorScriptResult run;
    u32 slot = ((u32)actor->CursorA + (u32)actor->CursorB) * 0x20;
    u32 entry_word = dword_2027590[slot / sizeof(*dword_2027590) + 6];
    u32 archive = A_eTextScript201C700;
    u32 script_index = entry_word & 0xFFFF;
    u32 high_half = entry_word >> 16;

    if (actor->YesNoCursor & 1) {
        call_chatbox_runScript_803FE10_result res =
            call_chatbox_runScript_803FE10(archive, script_index, high_half, actor);
        run.r5 = res.r5;
        run.r6 = res.r6;
        run.r7 = res.r7;
    } else {
        call_chatbox_runScript_803FE08_result res =
            call_chatbox_runScript_803FE08(archive, script_index, high_half, (u32)(uintptr_t)actor);
        run.r5 = G(SubMenu, res.r5);
        run.r6 = res.r6;
        run.r7 = res.r7;
    }

    /* Mark the actor's byte 2 as 8 (the runner's returned r5 is the actor base here). */
    run.r5->JumpOffset02 = 8;
    run.r4 = entry_r4;
    return run;
}

/* battleObject_playActorTextScript_8128318: inputs r4 (preserved), r5 (actor); outputs r4 r5 r6 r7 */
Next battleObject_playActorTextScript_8128318(void) {
    ActorScriptResult run = run_actor_text_script(R4, G(SubMenu, R5));
    R4 = run.r4;
    R5 = (u32)(uintptr_t)run.r5;
    R6 = run.r6;
    R7 = run.r7;
    RETURN_TO_CALLER();
}

/* ── sub_8128354 ── */
/*
 * sub_8128354: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08128354-0812835C
 * THUMB, bn6f asm33.s:10880). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8128354_typed) */
static Next L_sub_8128354(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 08128354: mov r1, #1 */
    r1 = 1;
    /* 08128356: ldrb r0, [r5,#0xd] */
    r0 = LD8(r5 + 0xD);
    /* 08128358: tst r0, r1 */
    /* 0812835A: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_8128354_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_8128354);
    LR = return_address;
}

/*
 * sub_8128354(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8128354(void) {
    sub_8128354_typed(R5);
    return DONE;
}

/* ── get_latestSetFlagFromList ── */
/*
 * get_latestSetFlagFromList: Scans a stored list of event-flag IDs from the end backwards for the highest one
 * that is set, and writes the found index split into two fields of the caller's struct.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0812835C-081283A0
 * THUMB, bn6f asm33.s:10892). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is get_latestSetFlagFromList_typed) */
static Next L_get_latestSetFlagFromList(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R6 = r6; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; r6 = R6; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0812835C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0812835E: ldrh r4, [r5,#0x1e] */
    r4 = LD16(r5 + 0x1E);
    /* 08128360: sub r4, #1 */
    r4 = r4 - 1;
    /* 08128362: ldr r6, off_812839C // =byte_2006530 */
    r6 = A_byte_2006530;
L_08128364:;
    /* 08128364: ldrb r0, [r6,r4] */
    r0 = LD8(r6 + r4);
    /* 08128366: ldr r1, dword_8128398 // =0x1d20 */
    r1 = 0x1D20;
    /* 08128368: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0812836A: mov r0, r0 */
    r0 = r0;
    /* 0812836C: bl TestEventFlag // (flag: u16) -> !zf */
    { R0 = r0; SYNC_SNAP(R4, R5, R6) LR = (u32)0x8128370 | 1u; CALL_LEAF(TestEventFlag, 0x8128370); SYNC_CHECK(0x8128370, R4, R5, R6); lr = LR; nz = cpu.nz; RET_ASSERT(0x8128370); }
    /* 08128370: bne loc_812837E */
    if (COND_NE) goto L_0812837E;
    /* 08128372: sub r4, #1 */
    { u32 a = r4, b = 1; r4 = a - b;
      if ((s32)a > (s32)b) goto L_08128364; }
    /* 08128374: bgt loc_8128364 */
    /* 08128376: mov r0, #0 */
    r0 = 0;
    /* 08128378: strh r0, [r5,#0x20] */
    ST16(r5 + 0x20, r0);
    /* 0812837A: strh r0, [r5,#0x24] */
    ST16(r5 + 0x24, r0);
    /* 0812837C: b locret_8128394 */
    goto L_08128394;
L_0812837E:;
    /* 0812837E: cmp r4, #4 */
    if ((s32)r4 > (s32)4) goto L_0812838A;
    /* 08128380: bgt loc_812838A */
    /* 08128382: strh r4, [r5,#0x20] */
    ST16(r5 + 0x20, r4);
    /* 08128384: mov r0, #0 */
    r0 = 0;
    /* 08128386: strh r0, [r5,#0x24] */
    ST16(r5 + 0x24, r0);
    /* 08128388: b locret_8128394 */
    goto L_08128394;
L_0812838A:;
    /* 0812838A: add r4, #1 */
    r4 = r4 + 1;
    /* 0812838C: sub r4, #5 */
    r4 = r4 - 5;
    /* 0812838E: strh r4, [r5,#0x24] */
    ST16(r5 + 0x24, r4);
    /* 08128390: mov r0, #4 */
    r0 = 4;
    /* 08128392: strh r0, [r5,#0x20] */
    ST16(r5 + 0x20, r0);
L_08128394:;
    /* 08128394: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void get_latestSetFlagFromList_typed(u32 result_struct_u16) {
    R5 = result_struct_u16;
    u32 return_address = LR;
    run(L_get_latestSetFlagFromList);
    LR = return_address;
}

/*
 * get_latestSetFlagFromList(r5 = result_struct_u16) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next get_latestSetFlagFromList(void) {
    get_latestSetFlagFromList_typed(R5);
    return DONE;
}

/* ── battle_buildArenaObjectList_81283A0 ── */
/* battle_buildArenaObjectList_81283A0: Builds the battle-arena object array for the current encounter.
 * Reads the participant list, looks up each member's 4-byte descriptor in a
 * static table, and writes one 32-byte entry per matching member into the
 * battle-object buffer (dword_2027590). */

#define OBJECT_BUFFER_SIZE  0x1000
#define ENTRY_SIZE          0x20

/* register form: ZeroFillByEightWords takes (dst, size) in r0/r1; callees
 * in this function may clobber r4-r7 which the original restores via push/pop */
static void zero_fill_object_buffer(u32 dst, u32 size) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = dst;
    R1 = size;
    GUEST_CALL(ZeroFillByEightWords);
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
}

/* register form: battle_countFlaggedActions_81284B4 reads r4 (output buffer base) and returns a
 * counter pair in r0/r1; it may clobber r4-r7 */
static u32 seed_entry_counter(u32 buf, u32 *out_alt) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R4 = buf;
    GUEST_CALL(battle_countFlaggedActions_81284B4);
    *out_alt = R1;
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
    return R0;
}

/* register form: battle_fieldLockDispatch_8120018 takes (buf, count, flag2, flag3) in r0-r3;
 * it may clobber r4-r7 */
static void finalize_object_list(u32 buf, u16 count, u8 arg2, u8 arg3) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = buf;
    R1 = count;
    R2 = arg2;
    R3 = arg3;
    GUEST_CALL(battle_fieldLockDispatch_8120018);
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
}

static void build_battle_objects(SubMenu *object_ptr) {
    const u32 buf = A_dword_2027590;

    /* Clear the entire object buffer */
    zero_fill_object_buffer(buf, OBJECT_BUFFER_SIZE);

    /* Seed the per-entry counter from encounter logic */
    u32 alt;
    u32 primary = seed_entry_counter(buf, &alt);

    /* Select counter based on team-membership flag (bit 0 of object+0xD) */
    bool in_team = (object_ptr->YesNoCursor & 1) != 0;
    u32 counter = in_team ? primary : alt;

    /* Number of active arena participants; skip everything if none */
    u32 count = dword_2001140.unk_00_u8;
    if (count == 0)
        return;

    /* Reset the written-entry counter in the object */
    object_ptr->EntryCount = 0;

    u32 out = buf;

    for (u32 i = 0; i < count; i++) {
        u8 id = byte_2006530[i];
        const u8 *tbl = &byte_812851C[id * 4];
        u8 flag_byte = *tbl;

        /* Write entry only when bit 0x80 of the table flag matches team status */
        bool table_flag = (flag_byte & 0x80) != 0;
        if (in_team != table_flag)
            continue;

        u32 inv = (~counter) & 0xFFFF;

        /* Assemble and store the 32-byte object entry */
        ST32(out + 0x00, (flag_byte << 16) | inv);
        ST8(out + 0x04, tbl[1]);
        ST32(out + 0x08, ((u32)tbl[2] << 16) | inv);
        ST32(out + 0x0C, ((u32)tbl[3] << 16) | inv);
        ST8(out + 0x10, id * 2);
        ST8(out + 0x14, id * 2 + 1);
        ST32(out + 0x18, (id << 16) | id);
        ST32(out + 0x1C, (counter << 16) | counter);

        counter--;

        /* Track entries written in the object's halfword at +0x1E */
        object_ptr->EntryCount = (u32)object_ptr->EntryCount + 1;
        out += ENTRY_SIZE;
    }

    /* Hand the assembled list to the next stage if at least one entry was written */
    u16 entries = object_ptr->EntryCount;
    if (entries != 0) {
        u8 a2 = byte_2000FE0.unk_00;
        u8 a3 = byte_2000FE0.unk_01;
        finalize_object_list(buf, entries, a2, a3);
    }
}

/* battle_buildArenaObjectList_81283A0(r5 = battle-object pointer) */
Next battle_buildArenaObjectList_81283A0(void) {
    build_battle_objects(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── email_drawSortMenuTiles_812848C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 first_result, second_result, third_result, fourth_result;
    u32 kept_for_caller_a, kept_for_caller_b;
    bool z, n, c, v;
} call_CopyBackgroundTiles_result_sub_812848C;

/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_812848C call_CopyBackgroundTiles_sub_812848C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_812848C){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Email sort menu tile block: column 9, row 1, 8 tiles wide, 11 tiles high. */
enum {
    SORT_MENU_BLOCK_COLUMN = 9,
    SORT_MENU_BLOCK_ROW = 1,
    SORT_MENU_BLOCK_WIDTH = 8,
    SORT_MENU_BLOCK_HEIGHT = 0xB,
};

/* Copy the 8x11-tile block at unk_2028590 to column 9, row 1 of BG tile block 0. */
static void draw_tile_block_2028590(void) {
    call_CopyBackgroundTiles_sub_812848C(SORT_MENU_BLOCK_COLUMN,
                                         SORT_MENU_BLOCK_ROW,
                                         0,                      /* 32x32 tile block */
                                         A_unk_2028590,          /* tile ids */
                                         SORT_MENU_BLOCK_WIDTH,
                                         SORT_MENU_BLOCK_HEIGHT);
}

Next email_drawSortMenuTiles_812848C(void) {
    /* r4 and r5 carry the block size into the copy; the caller's values are kept.
     * The other outputs and the flags are left as CopyBackgroundTiles set them. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_tile_block_2028590();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── gameState_resetModeSevenPhaseFour_81284A4 ── */
enum {
    GAME_STATE_RESET_MODE = 7,
    GAME_STATE_RESET_PHASE = 4
};

static void reset_game_state(void) {
    byte_2000FE0.unk_00 = GAME_STATE_RESET_MODE;
    byte_2000FE0.unk_01 = GAME_STATE_RESET_PHASE;
}

Next gameState_resetModeSevenPhaseFour_81284A4(void) {
    reset_game_state();
    RETURN_TO_CALLER();
}

/* ── battle_countFlaggedActions_81284B4 ── */
/* Count entries in the tag index table whose first byte has bit 7 set vs unset.
 * dword_2001140: number of entries to scan (loop bound; signed do-while runs at least once).
 * byte_2006530: byte array of tag indices into byte_812851C.
 * byte_812851C: 4-byte-per-entry table; byte 0 of each entry carries the flag. */

enum {
    TAG_ENTRY_SIZE = 4,       /* bytes per entry in the tag table */
    TAG_ENTRY_FLAG_BIT = 0x80 /* bit 7 of the entry's first byte */
};

typedef struct { u32 set_count; u32 reset_count; } TagCounts;

static TagCounts count_tag_entries(void) {
    /* Entry count to scan */
    u32 remaining   = dword_2001140.unk_00;
    u32 tag_slot    = 0;
    u32 set_count   = 0;
    u32 reset_count = 0;

    /* do-while: body always executes at least once; loop while remaining (signed) > 0 */
    do {
        /* Byte array of tag indices */
        u32 tag_index   = byte_2006530[tag_slot];
        /* ROM tag table, 4 bytes per entry */
        u32 entry_flags = byte_812851C[tag_index * TAG_ENTRY_SIZE];
        if (entry_flags & TAG_ENTRY_FLAG_BIT)
            set_count++;
        else
            reset_count++;
        tag_slot++;
        remaining--;
    } while ((s32)remaining > 0);

    return (TagCounts){ set_count, reset_count };
}

/* battle_countFlaggedActions_81284B4 -> r0 = set_count, r1 = reset_count (r4-r7 preserved by original push/pop) */
Next battle_countFlaggedActions_81284B4(void) {
    TagCounts result = count_tag_entries();
    R0 = result.set_count;
    R1 = result.reset_count;
    RETURN_TO_CALLER();
}

/* ── battle_fieldLockApply ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_fieldLockDispatch_8120018_result;
/* register form: generated wrapper: battle_fieldLockDispatch_8120018 has no typed C interface yet */
static inline call_battle_fieldLockDispatch_8120018_result call_battle_fieldLockDispatch_8120018(u32 r0, u32 r1, u32 r2, u32 r3, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R8 = r8;
    GUEST_CALL(battle_fieldLockDispatch_8120018);
    return (call_battle_fieldLockDispatch_8120018_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Apply the field lock: pass the two bytes of lock state at 0x2000FE0/0x2000FE1,
 * the lock work area (0x2027590) and the halfword at +0x1E of the object in r5
 * to the field-lock dispatcher. The dispatcher leaves r4..r12 as this
 * function's outputs, so nothing is returned here. */
static void field_lock_apply(SubMenu *object, u32 r8) {
    u32 lockByte0 = byte_2000FE0.unk_00;
    u32 lockByte1 = byte_2000FE1;
    u32 objectValue = object->EntryCount;

    call_battle_fieldLockDispatch_8120018(A_dword_2027590, objectValue, lockByte0, lockByte1, r8);
}

/* battle_fieldLockApply(r5 = object, r8 = passthrough) -> r4..r12 (set by the dispatcher) */
Next battle_fieldLockApply(void) {
    field_lock_apply(G(SubMenu, R5), R8);
    RETURN_TO_CALLER();
}

/* ── HandleKeyItemMenu8128730 ── */
/* Call a key item handler through its table entry, as the original does:
 * r0 = handler address (with the Thumb bit set), r1 = table byte offset. */
/* register form: indirect call through a code address read from a table */
static void call_key_item_handler(u32 handler_address, u32 table_offset) {
    GUEST_CALL_ADDR(handler_address);
}

/* Look up the handler for the menu state byte at object+1 and run it.
 * The handler receives the object in r5 and leaves its results there. */
static void dispatch_key_item_menu(SubMenu *object) {
    u32 menu_state = object->JumpOffset01;
    u32 handler = off_8128744[menu_state / sizeof(*off_8128744)];
    call_key_item_handler(handler, menu_state);
}

/* HandleKeyItemMenu8128730: r5 = menu object. The handler's outputs
 * (r5, r8-r12) are left in place by the call. */
Next HandleKeyItemMenu8128730(void) {
    dispatch_key_item_menu(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── keyItemMenu_initOverlayScreen_8128750 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

typedef struct { SubMenu *r5; } call_init_loadScreenAssets_result;
/* register form: generated wrapper: init_loadScreenAssets has no typed C interface yet */
static inline call_init_loadScreenAssets_result call_init_loadScreenAssets(void) {
    GUEST_CALL(init_loadScreenAssets);
    return (call_init_loadScreenAssets_result){ G(SubMenu, R5) };
}

typedef struct { u32 r5; } call_submenu_buildKeyItemList_result;
/* register form: generated wrapper: submenu_buildKeyItemList has no typed C interface yet */
static inline call_submenu_buildKeyItemList_result call_submenu_buildKeyItemList(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_buildKeyItemList);
    return (call_submenu_buildKeyItemList_result){ R5 };
}

typedef struct { SubMenu *r5; u32 r8, r9, r10, r11, r12; } call_sub_8128A44_result;
/* register form: generated wrapper: chatbox_renderTextRowToVram_8128A44 has no typed C interface yet */
static inline call_sub_8128A44_result call_sub_8128A44(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_renderTextRowToVram_8128A44);
    return (call_sub_8128A44_result){ G(SubMenu, R5), R8, R9, R10, R11, R12 };
}

void build_tilemap(SubMenu *object);
/* generated wrapper: sprite_buildStagingTileIdTable_8128AB0 calls its typed function build_tilemap directly (C values, no guest registers) */
static inline SubMenu *call_sub_8128AB0(SubMenu *object) {
    build_tilemap(object);
    return object;
}

typedef struct { u32 r5; } call_sub_8128B34_result_sub_8128750;
/* register form: generated wrapper: sprite_copyStagingTilesToBg_8128B34 has no typed C interface yet */
static inline call_sub_8128B34_result_sub_8128750 call_sub_8128B34_sub_8128750(void) {
    GUEST_CALL(sprite_copyStagingTilesToBg_8128B34);
    return (call_sub_8128B34_result_sub_8128750){ R5 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_sub_8128750;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8128750 call_SetScreenFade_sub_8128750(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8128750){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set up the overlay screen: clear VRAM and palettes, reset the toolkit render
 * info, load the screen assets, build the key item list, then fade in.
 * state: battle object (r5); toolkit: toolkit pointer (r10). */
static void setup_overlay_screen(SubMenu *state, Toolkit *toolkit) {
    RenderInfo *render_info;
    u32 off;

    call_zeroFillVRAM();
    call_ZeroFill_byte_3001960();
    call_ZeroFillGFX30025c0();
    call_toolkit_applyOverlayPalette_80015FC(0x10);

    /* Reset render info: first halfword 0x1F40, then zero the six halfwords at +0x10..+0x1A. */
    render_info = toolkit->RenderInfoPtr;
    render_info->LCDControl = 0x1F40;
    for (off = 0x10; off <= 0x1A; off += 2)
        ST16((uintptr_t)render_info + off, 0);

    /* Screen mode and flags on the battle object. */
    state->JumpOffset01 = 4;
    state->JumpOffset02 = 0;

    state = call_init_loadScreenAssets().r5;

    state->FrameCounter = 0;
    state->TextParam = 0;
    state->CursorBPrev = 0xFF;
    state->CursorAPrev = 0xFF;
    state->PaletteStep = 0xFF;

    state = G(SubMenu, call_submenu_buildKeyItemList((u32)(uintptr_t)state).r5);
    state = call_sub_8128A44(state).r5;
    state = call_sub_8128AB0(state);
    call_sub_8128B34_sub_8128750();

    call_SetScreenFade_sub_8128750(8, 0x10);
}

/* keyItemMenu_initOverlayScreen_8128750 (0x08128750): r5 = battle object, r10 = toolkit pointer. */
Next keyItemMenu_initOverlayScreen_8128750(void) {
    setup_overlay_screen(G(SubMenu, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── sub_81287B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_battle_queueHpUpdate_8128C20_result;
/* register form: generated wrapper: battle_queueHpUpdate_8128C20 has no typed C interface yet */
static inline call_battle_queueHpUpdate_8128C20_result call_battle_queueHpUpdate_8128C20(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_queueHpUpdate_8128C20);
    return (call_battle_queueHpUpdate_8128C20_result){ R5 };
}

typedef struct { u32 r5; } call_sub_8128B34_result;
/* register form: generated wrapper: sprite_copyStagingTilesToBg_8128B34 has no typed C interface yet */
static inline call_sub_8128B34_result call_sub_8128B34(void) {
    GUEST_CALL(sprite_copyStagingTilesToBg_8128B34);
    return (call_sub_8128B34_result){ R5 };
}

/* sub_81287B4 - battle menu scene step dispatcher.
 *
 * The routine picks one of three handler routines from the jump table at
 * off_81287D0, indexed by the step byte stored at [r5+2], and enters it with
 * "mov lr, pc; bx r0" - i.e. the handler sees the caller's entire register
 * file and sub_81287B4 keeps whatever the handler leaves in r5/r8-r12.
 * Afterwards two common follow-ups run unconditionally:
 *   battle_queueHpUpdate_8128C20 (gets the handler's r5, returns an updated r5)
 *   sprite_copyStagingTilesToBg_8128B34                  (gets r10, returns an updated r5)
 */

/* Registers the original leaves behind when the step is done. */
typedef struct {
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
} SceneStepResult;

/* register form: the jump-table dispatch hands the whole caller register file
 * to the selected handler ("mov lr, pc; bx r0") and its results are whatever
 * the handler leaves in r5/r8-r12. No C calling convention can express a
 * whole-register call, so this helper programs the guest registers directly
 * around the single indirect call, then performs the two common follow-ups. */
static SceneStepResult run_scene_step(u32 a_r0, u32 a_r1, u32 a_r2, u32 a_r3,
                                      u32 a_r4, SubMenu *a_r5, u32 a_r6, u32 a_r7,
                                      u32 a_r8, u32 a_r9, u32 a_r10,
                                      u32 a_r11, u32 a_r12)
{
    SceneStepResult result;

    /* Step byte selects the handler; it is already a byte offset into the
     * table of Thumb entry points (sceneStep / menu step handlers). */
    u32 step = LD8((u32)(uintptr_t)a_r5 + 2);
    u32 handler = LD32(A_off_81287D0 + step);

    R0 = a_r0; R1 = a_r1; R2 = a_r2; R3 = a_r3;
    R4 = a_r4; R5 = (u32)(uintptr_t)a_r5; R6 = a_r6; R7 = a_r7;
    R8 = a_r8; R9 = a_r9; R10 = a_r10; R11 = a_r11; R12 = a_r12;

    GUEST_CALL_ADDR(handler);

    /* Keep what the handler left behind; the two follow-ups preserve
     * r8-r12, so these are the final values for everything but r5. */
    result.r5 = R5;
    result.r8 = R8;
    result.r9 = R9;
    result.r10 = R10;
    result.r11 = R11;
    result.r12 = R12;

    /* Common follow-up 1: queue an HP update for the (possibly moved) state. */
    result.r5 = call_battle_queueHpUpdate_8128C20(result.r5).r5;

    /* Common follow-up 2: reads r10, which is unchanged from entry here. */
    result.r5 = call_sub_8128B34().r5;

    return result;
}

Next sub_81287B4(void) {
    SceneStepResult out = run_scene_step(R0, R1, R2, R3, R4, G(SubMenu, R5), R6, R7,
                                         R8, R9, R10, R11, R12);
    R5 = out.r5;
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── sceneStep_81287DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { SubMenu *r5; } call_battleObjectAffineEnqueue_8128B4C_result;
/* register form: generated wrapper: battleObjectAffineEnqueue_8128B4C has no typed C interface yet */
static inline call_battleObjectAffineEnqueue_8128B4C_result call_battleObjectAffineEnqueue_8128B4C(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObjectAffineEnqueue_8128B4C);
    return (call_battleObjectAffineEnqueue_8128B4C_result){ G(SubMenu, R5) };
}

void run_cell_text_script(SubMenu *battle_object, Toolkit *toolkit);
/* generated wrapper: battleObject_runCellTextScriptOnChange_8128B98 calls its typed function run_cell_text_script directly (C values, no guest registers) */
static inline SubMenu *call_sub_8128B98(SubMenu *battle_object) {
    run_cell_text_script(battle_object, &eToolkit);
    return battle_object;
}

/* sceneStep_81287DC: when the screen fade is not active, set the byte at +2 to 4.
 * Then run the two object helpers and copy two halfword pairs and one byte
 * within the object. Returns the object pointer (r5) from the last helper. */
static u32 scene_step_refresh(SubMenu *obj) {
    /* The original branches past the store when Z is set, so store when Z is clear. */
    if (!call_IsScreenFadeActive())
        obj->JumpOffset02 = 4;

    obj = call_battleObjectAffineEnqueue_8128B4C(obj).r5;
    obj = call_sub_8128B98(obj);

    /* Copy the halfword at +0x24 to +0x26 and the halfword at +0x20 to +0x22. */
    obj->CursorBPrev = obj->CursorB;
    obj->CursorAPrev = obj->CursorA;
    /* Copy the byte at +0xD to +0xE. */
    obj->PaletteStep = obj->YesNoCursor;

    return (u32)(uintptr_t)obj;
}

/* sceneStep_81287DC: r5 = object -> r5 */
Next sceneStep_81287DC(void) {
    R5 = scene_step_refresh(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── menu_gridCursorScreenUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_menu_gridCursorScreenUpdate(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_menu_gridCursorScreenUpdate(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r2, r4, r5, r6, r7; Toolkit *r10; } call_submenu_ConfirmExitAndFade_811FB64_result_menu_gridCursorScreenUpdate;
/* register form: generated wrapper: submenu_ConfirmExitAndFade_811FB64 has no typed C interface yet */
static inline call_submenu_ConfirmExitAndFade_811FB64_result_menu_gridCursorScreenUpdate call_submenu_ConfirmExitAndFade_811FB64_menu_gridCursorScreenUpdate(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_ConfirmExitAndFade_811FB64);
    return (call_submenu_ConfirmExitAndFade_811FB64_result_menu_gridCursorScreenUpdate){ R2, R4, R5, R6, R7, G(Toolkit, R10) };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; Toolkit *r10; } call_menu_moveCursorLeftRight_811FA0C_result_menu_gridCursorScreenUpdate;
/* register form: generated wrapper: menu_moveCursorLeftRight_811FA0C has no typed C interface yet */
static inline call_menu_moveCursorLeftRight_811FA0C_result_menu_gridCursorScreenUpdate call_menu_moveCursorLeftRight_811FA0C_menu_gridCursorScreenUpdate(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorLeftRight_811FA0C);
    return (call_menu_moveCursorLeftRight_811FA0C_result_menu_gridCursorScreenUpdate){ R0, R2, R3, R4, R5, R6, R7, G(Toolkit, R10) };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9; Toolkit *r10; u32 r12; bool c, v; } call_menu_adjustCursorOrValue_811F7F8_result_menu_gridCursorScreenUpdate;
/* register form: generated wrapper: menu_adjustCursorOrValue_811F7F8 has no typed C interface yet */
static inline call_menu_adjustCursorOrValue_811F7F8_result_menu_gridCursorScreenUpdate call_menu_adjustCursorOrValue_811F7F8_menu_gridCursorScreenUpdate(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return (call_menu_adjustCursorOrValue_811F7F8_result_menu_gridCursorScreenUpdate){ R0, R2, R3, R4, R5, R6, R7, R8, R9, G(Toolkit, R10), R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { SubMenu *r5; u32 r8, r9; Toolkit *r10; u32 r11, r12; } call_sub_8128A44_result_menu_gridCursorScreenUpdate;
/* register form: generated wrapper: chatbox_renderTextRowToVram_8128A44 has no typed C interface yet */
static inline call_sub_8128A44_result_menu_gridCursorScreenUpdate call_sub_8128A44_menu_gridCursorScreenUpdate(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_renderTextRowToVram_8128A44);
    return (call_sub_8128A44_result_menu_gridCursorScreenUpdate){ G(SubMenu, R5), R8, R9, G(Toolkit, R10), R11, R12 };
}

typedef struct { u32 r5; } call_sub_8128AB0_result_menu_gridCursorScreenUpdate;
/* register form: generated wrapper: sprite_buildStagingTileIdTable_8128AB0 has no typed C interface yet */
static inline call_sub_8128AB0_result_menu_gridCursorScreenUpdate call_sub_8128AB0_menu_gridCursorScreenUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_buildStagingTileIdTable_8128AB0);
    return (call_sub_8128AB0_result_menu_gridCursorScreenUpdate){ R5 };
}

typedef struct { u32 r5; } call_checkTextScriptEnd_8128BF0_result;
/* register form: generated wrapper: checkTextScriptEnd_8128BF0 has no typed C interface yet */
static inline call_checkTextScriptEnd_8128BF0_result call_checkTextScriptEnd_8128BF0(u32 r5) {
    R5 = r5;
    GUEST_CALL(checkTextScriptEnd_8128BF0);
    return (call_checkTextScriptEnd_8128BF0_result){ R5 };
}

typedef struct { SubMenu *r5; } call_battleObjectAffineEnqueue_8128B4C_result_menu_gridCursorScreenUpdate;
/* register form: generated wrapper: battleObjectAffineEnqueue_8128B4C has no typed C interface yet */
static inline call_battleObjectAffineEnqueue_8128B4C_result_menu_gridCursorScreenUpdate call_battleObjectAffineEnqueue_8128B4C_menu_gridCursorScreenUpdate(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObjectAffineEnqueue_8128B4C);
    return (call_battleObjectAffineEnqueue_8128B4C_result_menu_gridCursorScreenUpdate){ G(SubMenu, R5) };
}

typedef struct { u32 r5; } call_sub_8128B98_result_menu_gridCursorScreenUpdate;
/* register form: generated wrapper: battleObject_runCellTextScriptOnChange_8128B98 has no typed C interface yet */
static inline call_sub_8128B98_result_menu_gridCursorScreenUpdate call_sub_8128B98_menu_gridCursorScreenUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_runCellTextScriptOnChange_8128B98);
    return (call_sub_8128B98_result_menu_gridCursorScreenUpdate){ R5 };
}

/* Helpers ----------------------------------------------------------------- */

/* Low-sensitivity held buttons from the toolkit's joypad state. */
static u32 held_buttons_low(Toolkit *toolkit) {
    return toolkit->JoypadPtr->LowSensitivityHeld;
}

/* True while any of the given buttons is pressed (Z clear from IsButtonPressed). */
static bool button_pressed(u32 buttons) {
    return !call_IsButtonPressed_menu_gridCursorScreenUpdate(buttons);
}

/* Per-frame update of a grid cursor menu. `cursor` is the menu object (r5) and
 * `toolkit` the menu toolkit (r10). Callees can change both, so the current
 * values are tracked as they come back from each call. */
static void grid_cursor_screen_update(u32 r2, u32 r4, SubMenu *cursor, u32 r6, u32 r7, Toolkit *toolkit) {
    bool exit_requested = false;

    /* Mirror the cursor's index and position into the shadow fields. */
    cursor->CursorBPrev = cursor->CursorB;
    cursor->CursorAPrev = cursor->CursorA;
    cursor->PaletteStep = cursor->YesNoCursor;

    /* START or B leaves the menu, unless a repeat is pending or the chat box
     * is masking input. */
    if (cursor->EntryCount == 0 && button_pressed(JOYPAD_START | JOYPAD_B)) {
        exit_requested = true;
    } else if (!call_chatbox_mask_eFlags2009F38_menu_gridCursorScreenUpdate(8) && button_pressed(JOYPAD_START | JOYPAD_B)) {
        exit_requested = true;
    }

    if (exit_requested) {
        /* Confirm exit and fade out. */
        call_submenu_ConfirmExitAndFade_811FB64_result_menu_gridCursorScreenUpdate confirm =
            call_submenu_ConfirmExitAndFade_811FB64_menu_gridCursorScreenUpdate(8, r2, (u32)(uintptr_t)cursor);
        cursor = G(SubMenu, confirm.r5);
        toolkit = confirm.r10;
    } else if (cursor->EntryCount != 0) {
        /* Left/right: step is 2, or 1 when the repeat counter is nearly used up. */
        s32 spare = (u32)cursor->EntryCount -
                    (((u32)cursor->CursorB << 1) + ((u32)cursor->CursorA << 1));
        u32 step = (spare >= 2) ? 2 : 1;

        call_menu_moveCursorLeftRight_811FA0C_result_menu_gridCursorScreenUpdate moved =
            call_menu_moveCursorLeftRight_811FA0C_menu_gridCursorScreenUpdate(held_buttons_low(toolkit), step, 1,
                                                  cursor->YesNoCursor, r4, (u32)(uintptr_t)cursor, r6, r7);
        cursor = G(SubMenu, moved.r5);
        toolkit = moved.r10;

        if (moved.r0 != cursor->YesNoCursor) {
            /* The index changed: store it and finish this frame. */
            cursor->YesNoCursor = moved.r0;
        } else {
            /* Up/down: advance the repeat counter, run the adjust, then restore it. */
            u32 repeat = cursor->EntryCount;
            cursor->EntryCount = (repeat + 1) >> 1;

            call_menu_adjustCursorOrValue_811F7F8_result_menu_gridCursorScreenUpdate adjust =
                call_menu_adjustCursorOrValue_811F7F8_menu_gridCursorScreenUpdate(held_buttons_low(toolkit), 4, 0, 0, (u32)(uintptr_t)cursor);
            cursor = G(SubMenu, adjust.r5);
            toolkit = adjust.r10;
            cursor->EntryCount = repeat;

            if (adjust.r0 != 0) {
                /* Reset the index to 0 when the computed slot position is past the counter. */
                u32 slot_pos = ((u32)cursor->CursorB << 1) + (((u32)cursor->CursorA + 1) << 1);
                if ((s32)slot_pos > (s32)cursor->EntryCount)
                    cursor->YesNoCursor = 0;

                call_sub_8128A44_result_menu_gridCursorScreenUpdate refresh = call_sub_8128A44_menu_gridCursorScreenUpdate(cursor);
                cursor = refresh.r5;
                toolkit = refresh.r10;
                cursor = G(SubMenu, call_sub_8128AB0_menu_gridCursorScreenUpdate((u32)(uintptr_t)cursor).r5);
            } else if (button_pressed(JOYPAD_A)) {
                /* A confirms the current entry. */
                cursor = G(SubMenu, call_checkTextScriptEnd_8128BF0((u32)(uintptr_t)cursor).r5);
            }
        }
    }

    /* Common tail for every path. */
    cursor = call_battleObjectAffineEnqueue_8128B4C_menu_gridCursorScreenUpdate(cursor).r5;
    cursor = G(SubMenu, call_sub_8128B98_menu_gridCursorScreenUpdate((u32)(uintptr_t)cursor).r5);
}

/* menu_gridCursorScreenUpdate: 08128800-081288BC THUMB, bn6f asm33.s:11205
 *   inputs:  r2 r4 r5 r6 r7 r10 lr
 *   outputs: r5 r8 r9 r10 r11 r12
 *   clobbers (unused by callers): nz c v r0 r1 r2 r3 r4 r6 lr
 *   preserved: r7 r8 */
Next menu_gridCursorScreenUpdate(void) {
    grid_cursor_screen_update(R2, R4, G(SubMenu, R5), R6, R7, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── chatbox_commitAndResetText ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_chatbox_commitAndResetText(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r2, r3; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R2, R3 };
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_chatbox_commitAndResetText(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_chatbox_commitAndResetText(void) {
    hide_chatbox_visible(&eToolkit);
}

/* chatbox_commitAndResetText: 081288BC-081288E4 THUMB, bn6f asm33.s:11377
 * Does nothing while a screen fade is running. Otherwise it copies the
 * chatbox text buffer out, clears the buffer, writes 0x30 to its first byte,
 * and then runs chatbox_8040818. */
#define CHATBOX_TEXT_BYTES 0x80
#define CHATBOX_RESET_CHAR 0x30

static void commit_and_reset_chatbox(u32 chatbox_addr, u8 *chatbox_text) {
    /* Skip the commit while the screen is fading. */
    if (call_IsScreenFadeActive_chatbox_commitAndResetText())
        return;

    /* Save the text buffer, clear it, and reset its first character. */
    call_CopyWords(chatbox_addr, A_unk_2037780, CHATBOX_TEXT_BYTES);
    call_ZeroFillByWord_chatbox_commitAndResetText(chatbox_addr, CHATBOX_TEXT_BYTES);
    chatbox_text[0] = CHATBOX_RESET_CHAR;

    /* Hide the chatbox and clear its effect state. */
    call_chatbox_8040818_chatbox_commitAndResetText();
}

/* Thin adapter: r5 holds the chatbox buffer pointer on entry. */
Next chatbox_commitAndResetText(void) {
    commit_and_reset_chatbox(R5, G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── pet_menuFlushUpdatesAndExit_81288E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { SubMenu *object_state; } call_battleObjectAffineEnqueue_8128B4C_result_sub_81288E4;
/* register form: generated wrapper: battleObjectAffineEnqueue_8128B4C has no typed C interface yet */
static inline call_battleObjectAffineEnqueue_8128B4C_result_sub_81288E4 call_battleObjectAffineEnqueue_8128B4C_sub_81288E4(SubMenu *object_state) {
    R5 = (u32)(uintptr_t)object_state;
    GUEST_CALL(battleObjectAffineEnqueue_8128B4C);
    return (call_battleObjectAffineEnqueue_8128B4C_result_sub_81288E4){ G(SubMenu, R5) };
}

typedef struct { u32 object_state; } call_battle_queueHpUpdate_8128C20_result_sub_81288E4;
/* register form: generated wrapper: battle_queueHpUpdate_8128C20 has no typed C interface yet */
static inline call_battle_queueHpUpdate_8128C20_result_sub_81288E4 call_battle_queueHpUpdate_8128C20_sub_81288E4(u32 object_state) {
    R5 = object_state;
    GUEST_CALL(battle_queueHpUpdate_8128C20);
    return (call_battle_queueHpUpdate_8128C20_result_sub_81288E4){ R5 };
}

/* fade_active: the first fade slot's active flag; out_a and out_b are left by the
 * callee and their meaning is not known yet */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_81288E4(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

/* out_a, out_b and out_c are left by the exit call; their meaning is not known yet */
typedef struct { u32 out_a, out_b, out_c, object_state; bool c, v; } call_pet_menuExitToMap_811F708_result;
/* register form: generated wrapper: pet_menuExitToMap_811F708 has no typed C interface yet */
static inline call_pet_menuExitToMap_811F708_result call_pet_menuExitToMap_811F708(void) {
    GUEST_CALL(pet_menuExitToMap_811F708);
    return (call_pet_menuExitToMap_811F708_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Enqueue the battle object's affine update and the HP update, then exit to the
 * map if no screen fade is running. Returns the object state as the last call left it. */
static u32 battle_flush_updates_and_exit_if_idle(u32 object_state) {
    object_state = (u32)(uintptr_t)call_battleObjectAffineEnqueue_8128B4C_sub_81288E4(G(SubMenu, object_state)).object_state;
    object_state = call_battle_queueHpUpdate_8128C20_sub_81288E4(object_state).object_state;

    /* IsScreenFadeActive: Z set means no fade is running, so skip the exit */
    if (call_IsScreenFadeActive_sub_81288E4())
        return object_state;
    return call_pet_menuExitToMap_811F708().object_state;
}

/* pet_menuFlushUpdatesAndExit_81288E4(r5 = battle object state, r10 = battle context) -> r5 */
Next pet_menuFlushUpdatesAndExit_81288E4(void) {
    R5 = battle_flush_updates_and_exit_if_idle(R5);
    RETURN_TO_CALLER();
}

/* ── init_loadScreenAssets ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_getKeyedTableEntry_811FB84_result;
/* register form: generated wrapper: getKeyedTableEntry_811FB84 has no typed C interface yet */
static inline call_getKeyedTableEntry_811FB84_result call_getKeyedTableEntry_811FB84(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return (call_getKeyedTableEntry_811FB84_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_decompAndCopyData_result;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result call_decompAndCopyData(u32 *r0) {
    R0 = (u32)(uintptr_t)r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3; } call_CopyBackgroundTiles_result_init_loadScreenAssets;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_init_loadScreenAssets call_CopyBackgroundTiles_init_loadScreenAssets(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_init_loadScreenAssets){ R2, R3 };
}

enum {
    SOURCE_TABLE_SIZE = 0x20,   /* two 16-byte records at off_8128950 */
    SCREEN_WIDTH_TILES = 30,
    SCREEN_HEIGHT_TILES = 20
};

/* The caller's r4 and r5, which must survive the load. */
typedef struct {
    u32 r4;
    SubMenu *r5;
} CallerRegs;

/* Load the graphics, text and tilemap of the screen, then draw its background.
 * Returns the caller's r4/r5 unchanged: the background copy takes its size in
 * those registers, and the original restores them before returning. */
static CallerRegs load_screen_assets(CallerRegs caller) {
    u32 src = 0;
    u32 dst = 0;

    /* Build an init-ref list. Each source record is { key, index, word, word };
     * it becomes the keyed table entry followed by the two words as they are. */
    do {
        u32 key = off_8128950[src / sizeof(*off_8128950)];
        src += 4;
        u32 index = off_8128950[src / sizeof(*off_8128950)];
        src += 4;

        u32 entry = call_getKeyedTableEntry_811FB84(key, index).r0;
        eDecompInitRefsBuffer[dst / sizeof(*eDecompInitRefsBuffer)] = entry;
        dst += 4;

        for (u32 i = 0; i < 2; i++) {
            eDecompInitRefsBuffer[dst / sizeof(*eDecompInitRefsBuffer)] = off_8128950[src / sizeof(*off_8128950)];
            dst += 4;
            src += 4;
        }
    } while (src < SOURCE_TABLE_SIZE);
    eDecompInitRefsBuffer[dst / sizeof(*eDecompInitRefsBuffer)] = 0;     /* list terminator */

    call_decompAndCopyData(eDecompInitRefsBuffer);
    call_decompAndCopyData(byte_8128978);     /* the screen's fixed asset list */

    /* draw a full screen of tiles from the loaded tilemap into tile block 1 */
    call_CopyBackgroundTiles_init_loadScreenAssets(0, 0, 1, A_eTextScript201BA00,
                             SCREEN_WIDTH_TILES, SCREEN_HEIGHT_TILES);

    return caller;
}

Next init_loadScreenAssets(void) {
    CallerRegs restored = load_screen_assets((CallerRegs){ R4, G(SubMenu, R5) });
    R4 = restored.r4;
    R5 = (u32)(uintptr_t)restored.r5;
    RETURN_TO_CALLER();
}

/* ── submenu_buildKeyItemList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_submenu_buildKeyItemList(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
typedef struct { u32 value; bool z; } call_CheckKeyItem_result_submenu_buildKeyItemList;
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline call_CheckKeyItem_result_submenu_buildKeyItemList call_CheckKeyItem_submenu_buildKeyItemList(u32 keyIndex) {
    CheckKeyItemResult result = check_key_item_CheckKeyItem(keyIndex, &eToolkit);
    return (call_CheckKeyItem_result_submenu_buildKeyItemList){ result.r0, result.r0 == 0 };
}

/* Rebuilds the key-item list at eTextScript201BF00 (0xDE bytes). Each owned key item
 * is written to a 2-byte slot chosen by a lookup table, then zero slots are packed out
 * and the count of owned key items is stored at offset 0x1E of the caller's struct. */
#define KEY_ITEM_LIST        A_eTextScript201BF00
#define KEY_ITEM_LIST_BYTES  0xDE
#define KEY_ITEM_LIST_END    0x201BFDE    /* KEY_ITEM_LIST + KEY_ITEM_LIST_BYTES */
#define KEY_ITEM_COUNT_OFF   0x1E         /* halfword in the caller's struct */

/* info: the caller's struct pointer (r5). */
static void build_key_item_list(SubMenu *info) {
    u32 count = 0;

    /* Clear the list, then write one entry per owned key item (ids 0..0x6F). */
    call_ZeroFillByByte_submenu_buildKeyItemList(eTextScript201BF00, KEY_ITEM_LIST_BYTES);
    for (u32 key = 0; key <= 0x6F; key++) {
        call_CheckKeyItem_result_submenu_buildKeyItemList res = call_CheckKeyItem_submenu_buildKeyItemList(key);
        if (!res.z) {
            /* The callee leaves the loop state and list base unchanged. */
            u8 *entry = &eTextScript201BF00[2 * (u32)byte_81286C4[key]];
            *entry = key;
            entry[1] = res.value;
            count++;
        }
    }
    info->EntryCount = count;

    /* Pack the list: for each empty slot, pull the nonzero entries after it forward. */
    u32 slot = KEY_ITEM_LIST;
    for (u32 i = 0; i < 0x6F; i++, slot += 2) {
        if (LD16(slot) != 0)
            continue;
        u32 write = slot;
        u32 read = slot + 2;
        do {
            u16 value = LD16(read);
            if (value != 0) {
                ST16(write, value);
                ST16(read, 0);
                write += 2;
            }
            read += 2;
        } while ((s32)read < KEY_ITEM_LIST_END);
    }
}

/* submenu_buildKeyItemList(r5 = caller struct) -> r5 unchanged */
Next submenu_buildKeyItemList(void) {
    build_key_item_list(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── dead_8128A38 ── */
/*
 * dead_8128A38: Clears a block of VRAM starting at 0x06004020 by calling the zero-fill helper with a length of
 * 0x20. Nothing in the context calls it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08128A38-08128A44
 * THUMB, bn6f asm33.s:11651). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_8128A38_typed) */
static Next L_dead_8128A38(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 08128A38: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08128A3A: ldr r0, dword_8128AA0 // =0x6004020 */
    r0 = 0x6004020;
    /* 08128A3C: mov r1, #0x20 */
    r1 = 0x20;
    /* 08128A3E: bl ZeroFillByWord */
    { R0 = r0; R1 = r1;  LR = (u32)0x8128A42 | 1u; CALL_LEAF(ZeroFillByWord, 0x8128A42);  lr = LR; RET_ASSERT(0x8128A42); }
    /* 08128A42: pop {pc} */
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
static void dead_8128A38_typed(void) {
    u32 return_address = LR;
    run(L_dead_8128A38);
    LR = return_address;
}

/*
 * dead_8128A38() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next dead_8128A38(void) {
    dead_8128A38_typed();
    return DONE;
}

/* ── chatbox_renderTextRowToVram_8128A44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){ R3, R8, R9, R10, R11, R12 };
}

/* chatbox_renderTextRowToVram_8128A44: renders one row of up to 8 text glyphs into VRAM tile data by
 * calling renderTextGfx once per character.  The state object at r5 provides
 * a start index (+0x24) and a total char count (+0x1E).  Each glyph's
 * attribute byte is fetched from the script table with stride 2, and the tile
 * is written 0x280 bytes apart in the destination buffer. */

typedef struct {
    SubMenu *r5;
    u32 r8;
    u32 r9;
    Toolkit *r10;
    u32 r11;
    u32 r12;
} RenderRowResult;

#define TILE_SIZE          0x280u
#define VRAM_TILE_DATA     0x6004020u
#define PALETTE_SLOT       0xAu
#define ATTR_STRIDE        2u
#define MAX_GLYPHS_PER_ROW 8

static RenderRowResult render_text_row(SubMenu *state) {
    /* register form: r4-r7 are preserved across this function but the
     * renderTextGfx wrapper clobbers them; save before loop, restore after. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r10 = R10;
    u32 saved_r11 = R11, saved_r12 = R12;

    RenderRowResult out = { state, saved_r8, saved_r9, G(Toolkit, saved_r10), saved_r11, saved_r12 };

    u32 scriptBase = A_eTextScript201BF00;
    u32 scriptByteOffset = (u32)LD16((u32)(uintptr_t)state + 0x24) * ATTR_STRIDE;
    u32 charCount = LD16((u32)(uintptr_t)state + 0x1E);

    if (charCount == 0) {
        /* register form: restore preserved r4-r7 (no calls made, already correct) */
        R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
        return out;
    }

    u32 remaining = charCount - scriptByteOffset;
    u32 glyphCount = MAX_GLYPHS_PER_ROW;
    if ((s32)remaining < (s32)MAX_GLYPHS_PER_ROW)
        glyphCount = remaining;

    for (u32 i = 0; i < glyphCount; i++) {
        u32 attr = LD8(scriptBase + ATTR_STRIDE * (scriptByteOffset + i));
        u32 tileOffset = TILE_SIZE * i;

        call_renderTextGfx_8045F8C_result res = call_renderTextGfx_8045F8C(
            A_TextScript873D9FC,
            attr,
            A_byte_2017A00 + tileOffset,
            VRAM_TILE_DATA + tileOffset,
            PALETTE_SLOT,
            1,
            A_textFontGlyphTiles_86A5D60,
            0
        );

        out.r8  = res.r8;
        out.r9  = res.r9;
        out.r10 = G(Toolkit, res.r10);
        out.r11 = res.r11;
        out.r12 = res.r12;
    }

    /* register form: restore caller's preserved r4-r7 after clobbering calls */
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;

    return out;
}

/* chatbox_renderTextRowToVram_8128A44(r5 = state ptr, r10) -> r5 r8 r9 r10 r11 r12 */
Next chatbox_renderTextRowToVram_8128A44(void) {
    RenderRowResult res = render_text_row(G(SubMenu, R5));
    R5  = (u32)(uintptr_t)res.r5;
    R8  = res.r8;
    R9  = res.r9;
    R10 = (u32)(uintptr_t)res.r10;
    R11 = res.r11;
    R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── sprite_buildStagingTileIdTable_8128AB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_HalfwordFill_result;
/* register form: generated wrapper: HalfwordFill has no typed C interface yet */
static inline call_HalfwordFill_result call_HalfwordFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(HalfwordFill);
    return (call_HalfwordFill_result){ R2 };
}

/* Build a 4-row interleaved tile-pair table in the staging buffer (SpriteStagingTileIds).
 * First fills 0x170 halfwords with the blank tile 0x7200, then overwrites with
 * incrementing tile IDs starting at 0x7201 in two interleaved half-rows per
 * outer iteration (max 4).  The row budget [r5+0x1E] − 2*[r5+0x24] gates how
 * many half-row checks pass before the outer loop terminates early; a zero
 * value in [r5+0x1E] skips the table build entirely. */
void build_tilemap(SubMenu *object) {
    u16 total_rows = object->EntryCount;
    u16 skip       = object->CursorB;
    u32 remaining  = total_rows - (skip << 1);

    u32 base = A_SpriteStagingTileIds;
    call_HalfwordFill(base, 0x170, 0x7200);

    if (total_rows == 0)
        return;

    u32 buf_a = base;
    u32 buf_b = base + 0x2E;
    u16 tile  = 0x7201;
    u32 outer = 4;

    for (;;) {
        /* First half-row: 10 paired halfwords at byte offsets 0..18. */
        u32 off = 0;
        for (u32 i = 0; i < 0x14; i += 2) {
            ST16(buf_a + off, tile++);
            ST16(buf_b + off, tile++);
            off += 2;
        }

        remaining -= 1;
        if (remaining == 0)
            break;

        /* Second half-row: 10 paired halfwords at byte offsets 26..44. */
        off += 6;
        for (u32 i = 0; i < 0x14; i += 2) {
            ST16(buf_a + off, tile++);
            ST16(buf_b + off, tile++);
            off += 2;
        }

        remaining -= 1;
        if (remaining == 0)
            break;

        /* Advance to the next row-pair block (0x2E halfwords × 2). */
        buf_a += 0x5C;
        buf_b += 0x5C;

        outer--;
        if (outer == 0)
            break;
    }
}

/* sprite_buildStagingTileIdTable_8128AB0(r5 = object pointer) -> r5 preserved */
Next sprite_buildStagingTileIdTable_8128AB0(void) {
    build_tilemap(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_copyStagingTilesToBg_8128B34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 first, second, third, fourth; bool z, n, c, v; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Layout of the staging copy: the 32x32 background tile block 2, starting at
 * column 4, row 3, receives a 0x17 x 8 region of tile IDs. */
enum {
    STAGING_BG_COLUMN = 4,
    STAGING_BG_ROW = 3,
    STAGING_BG_TILE_BLOCK = 2,
    STAGING_TILE_COLUMNS = 0x17,
    STAGING_TILE_ROWS = 8,
};

/* Copy the sprite staging tile IDs into background tile block 2 of the 32x32 map
 * at (4, 3), a 0x17 x 8 tile region. The call overwrites its argument registers,
 * so the adapter restores their entry values afterwards. */
static void copy_sprite_staging_tiles(void) {
    call_CopyBackgroundTiles(STAGING_BG_COLUMN, STAGING_BG_ROW, STAGING_BG_TILE_BLOCK,
                             A_SpriteStagingTileIds, STAGING_TILE_COLUMNS, STAGING_TILE_ROWS);
}

/* sprite_copyStagingTilesToBg_8128B34(r10 = ..., lr = return) -> r5 (unchanged from entry).
 * The original pushes and pops r4-r7, so both leave with their entry values. */
Next sprite_copyStagingTilesToBg_8128B34(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    copy_sprite_staging_tiles();
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battleObjectAffineEnqueue_8128B4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 next_row, attr2_left, row_left, table_left, object; bool carry, overflow; } call_battleObject_queueOamFromTableRow_811FAF4_result;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result call_battleObject_queueOamFromTableRow_811FAF4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result){ R0, R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* If the object's affine slot is active, queue one sprite OAM entry for it through the table row
 * and keep the returned next row index in the object.
 * This relies on the queueing call leaving the object pointer as it was, so the row is stored
 * straight into the same object (to be confirmed by the behaviour test). */
static void battle_object_affine_enqueue(BattleObject *obj) {
    enum {
        ENTRY_LEFT_X = 0x100000,           /* screen x = 16, in the attr1 half */
        ENTRY_RIGHT_X_SHIFT = 0x680000,    /* moves x to 120 */
        ENTRY_TOP_Y = 0x18,
        ENTRY_ROW_HEIGHT_SHIFT = 4,        /* 16 pixels per step */
        ENTRY_ATTR2 = 0x20002,
        ENTRY_QUEUE_FLAGS = 0x40000000
    };

    if (obj->Unk_1e_Unk_1f == 0)
        return;

    u32 attr01 = ENTRY_LEFT_X;
    if (obj->MoveSubState & 1)             /* bit 0 places the entry further right */
        attr01 += ENTRY_RIGHT_X_SHIFT;
    u32 y = (obj->Timer << ENTRY_ROW_HEIGHT_SHIFT) + ENTRY_TOP_Y;
    attr01 |= y;

    call_battleObject_queueOamFromTableRow_811FAF4_result queued =
        call_battleObject_queueOamFromTableRow_811FAF4(attr01, ENTRY_ATTR2, obj->DirectionAngle,
                                                       A_byte_8128678, ENTRY_QUEUE_FLAGS);
    obj->DirectionAngle = queued.next_row;
}

/* Thin adapter: r5 = object pointer. r4 is an argument to the wrapper, so restore it
 * afterwards; r5 is written back unchanged, as the original's pop does. */
Next battleObjectAffineEnqueue_8128B4C(void) {
    SubMenu *object_address = G(SubMenu, R5);
    u32 saved_r4 = R4;
    battle_object_affine_enqueue(G(BattleObject, object_address));
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)object_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCellTextScriptOnChange_8128B98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex, &eToolkit).r0;
}

void chatbox_run_and_queue_next(u32 archive, u32 scriptIdx, Toolkit *toolkit);
/* generated wrapper: chatbox_runScript_803FD78 calls its typed function chatbox_run_and_queue_next directly (C values, no guest registers) */
static inline void call_chatbox_runScript_803FD78(u32 archive, u32 scriptIdx) {
    chatbox_run_and_queue_next(archive, scriptIdx, G(Toolkit, A_eToolkit));
}

/* Script that asks CheckKeyItem first and stores the answer in the chatbox. */
#define TEXT_SCRIPT_CHECK_KEY_ITEM 0x2C

/* Run the text script for the battle object's current cell on the chatbox.
 * Does nothing while the object is inactive or when its cell state is unchanged. */
void run_cell_text_script(SubMenu *battle_object, Toolkit *toolkit) {
    if (battle_object->EntryCount == 0)
        return;
    if (battle_object->YesNoCursor == battle_object->PaletteStep
        && battle_object->CursorB == battle_object->CursorBPrev
        && battle_object->CursorA == battle_object->CursorAPrev)
        return;

    /* Two-byte entries, indexed by the object's cell coordinates. */
    u32 cell_index = (battle_object->CursorB + battle_object->CursorA) * 2
                   + battle_object->YesNoCursor;
    u32 script_index = eTextScript201BF00[cell_index * 2];

    if (script_index == TEXT_SCRIPT_CHECK_KEY_ITEM) {
        u32 key_item_result = call_CheckKeyItem(script_index);
        toolkit->ChatboxPtr->TextParam1 = key_item_result;
    }

    call_chatbox_runScript_803FD78(A_unk_201C1B0, script_index);
}

/* battleObject_runCellTextScriptOnChange_8128B98(r5 = battle object, r10 = toolkit) -> r5 (unchanged) */
Next battleObject_runCellTextScriptOnChange_8128B98(void) {
    run_cell_text_script(G(SubMenu, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── checkTextScriptEnd_8128BF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 fade_param_a, fade_param_b, fade_param_c, fade_saved_actor; bool c, v; } call_SetScreenFade_result_checkTextScriptEnd_8128BF0;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_checkTextScriptEnd_8128BF0 call_SetScreenFade_checkTextScriptEnd_8128BF0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_checkTextScriptEnd_8128BF0){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Once the text script's current step byte reaches 0x40, mark the actor
 * (state byte = 8) and start a screen fade. Does nothing while the
 * actor's counter is zero. */
#define TEXT_SCRIPT_END_OP 0x40
#define TEXT_FADE_ARG0     0xC
#define TEXT_FADE_ARG1     0x10
#define TEXT_FADE_STATE    8

static void check_text_script_end(BattleObject *actor) {
    if (actor->Unk_1e_Unk_1f == 0)
        return;

    /* Index into eTextScript201BF00 from the actor's position counters. */
    u32 row = actor->HP + actor->Timer;
    u32 index = ((row << 1) + actor->MoveSubState) << 1;
    u8 script_op = eTextScript201BF00[index];
    if (script_op != TEXT_SCRIPT_END_OP)
        return;

    actor->Type = TEXT_FADE_STATE;
    call_SetScreenFade_checkTextScriptEnd_8128BF0(TEXT_FADE_ARG0, TEXT_FADE_ARG1);
}

/* checkTextScriptEnd_8128BF0: inputs r5; r5 is left as the callee leaves it. */
Next checkTextScriptEnd_8128BF0(void) {
    check_text_script_end(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_queueHpUpdate_8128C20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 packed_piece; } call_object_computeAndQueueOamEntry_811FA98_result;
/* register form: generated wrapper: object_computeAndQueueOamEntry_811FA98 has no typed C interface yet */
static inline call_object_computeAndQueueOamEntry_811FA98_result call_object_computeAndQueueOamEntry_811FA98(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
    return (call_object_computeAndQueueOamEntry_811FA98_result){ R2 };
}

/* Queue an HP-bar update for the battle object. The bar position is
 * ceil(hp / 2), computed as hp - hp / 2. The object is not changed. */

#define HP_BAR_ATTR01   0x00E10013u
#define HP_BAR_ATTR2    0x00020002u
#define HP_BAR_PALETTE  4u
#define HP_BAR_LAYER    0x0000C240u
#define HP_BAR_FLAGS    0x37u

static void queue_hp_update(BattleObject *object) {
    /* 0x1E: the HP value the bar position is rounded from */
    u32 hp = object->Unk_1e_Unk_1f;
    u32 position = hp - (hp >> 1);          /* ceil(hp / 2) */

    /* The HP field is passed as the second position argument. */
    call_object_computeAndQueueOamEntry_811FA98(HP_BAR_ATTR01, HP_BAR_ATTR2,
                                                position, object->HP,
                                                HP_BAR_PALETTE, HP_BAR_LAYER,
                                                HP_BAR_FLAGS);
}

/* battle_queueHpUpdate_8128C20(r5 = battle object) -> r5 */
Next battle_queueHpUpdate_8128C20(void) {
    u32 caller_palette = R4;
    u32 caller_layer = R6;
    u32 caller_flags = R7;

    queue_hp_update(G(BattleObject, R5));

    /* register form: the generated call leaves the palette, layer and flags
     * argument registers set to the callee's values. The original restores
     * the entry values from the stack (pop {r4-r7,pc}), so they are written
     * back here. */
    R4 = caller_palette;
    R6 = caller_layer;
    R7 = caller_flags;
    RETURN_TO_CALLER();
}

/* ── sub_8128CBC ── */
/* Byte at +1 of the object in r5: current state, stored as a byte offset into the handler table. */
#define SCENE_STATE_OFFSET 0x01

/* Call a state handler. As in the original, it receives its own address in r0
 * and its table offset in r1; whatever it leaves in registers and flags is the result. */
static void call_scene_state_handler(u32 handler, u32 state_offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state_offset;
    GUEST_CALL_ADDR(handler);
}

/* Run one step of the event scene: either set up the scene (offset 0) or
 * tick the battle state and its entities (offset 4). */
static void run_event_scene_state(SubMenu *scene) {
    u32 state_offset = scene->JumpOffset01;
    u32 handler = off_8128CD0[state_offset / sizeof(*off_8128CD0)];

    call_scene_state_handler(handler, state_offset);
}

/* sub_8128CBC(r5 = event scene object) */
Next sub_8128CBC(void) {
    run_event_scene_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── init_eventSceneState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_init_eventSceneState(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_init_eventSceneState(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_init_eventSceneState(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_init_eventSceneState(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_init_eventSceneState(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

typedef struct { u32 r5; } call_init_loadEventGfxData_result;
/* register form: generated wrapper: init_loadEventGfxData has no typed C interface yet */
static inline call_init_loadEventGfxData_result call_init_loadEventGfxData(void) {
    GUEST_CALL(init_loadEventGfxData);
    return (call_init_loadEventGfxData_result){ R5 };
}

void init_sequential_indices(u32 tilemap, u32 first_tile, u32 tile_gfx);
/* generated wrapper: sprite_initSequentialIndices calls its typed function init_sequential_indices directly (C values, no guest registers) */
static inline void call_sprite_initSequentialIndices(u32 tilemap, u32 first_tile, u32 tile_gfx) {
    init_sequential_indices(tilemap, first_tile, tile_gfx);
}

void fill_object_grid(u32 object, u16 value);
/* generated wrapper: eventScene_fill3x3TileGrid_8129104 calls its typed function fill_object_grid directly (C values, no guest registers) */
static inline void call_eventScene_fill3x3TileGrid_8129104(u32 object, u32 value) {
    fill_object_grid(object, (u16)value);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_resetEStructRecords_8046664_result_init_eventSceneState;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result_init_eventSceneState call_battle_resetEStructRecords_8046664_init_eventSceneState(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result_init_eventSceneState){ R1, R2, R3, R4, R5, R6, R7 };
}

u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_init_eventSceneState(u32 record) {
    spawn_emotion_records(record);
}

u32 get_event_flag_list(u8 *list);
/* generated wrapper: getEventFlagList calls its typed function get_event_flag_list directly (C values, no guest registers) */
static inline u32 call_getEventFlagList(u8 *list) {
    return get_event_flag_list(list);
}

void write_tile_block(u16 *tilemap, u32 tile);
/* generated wrapper: tilemap_writeTileBlock4x3_802B51C calls its typed function write_tile_block directly (C values, no guest registers) */
static inline void call_tilemap_writeTileBlock4x3_802B51C(u16 *tilemap, u32 tile) {
    write_tile_block((u16 *)(uintptr_t)tilemap, tile);
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_init_eventSceneState;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_init_eventSceneState call_battleObject_advanceAnimTableBy0xFF_8120CC8_init_eventSceneState(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_init_eventSceneState){ result.index, result.byte };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_renderChipSelectNames_result_init_eventSceneState;
/* register form: generated wrapper: battle_renderChipSelectNames has no typed C interface yet */
static inline call_battle_renderChipSelectNames_result_init_eventSceneState call_battle_renderChipSelectNames_init_eventSceneState(u32 r0, u32 r1, SubMenu *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_renderChipSelectNames);
    return (call_battle_renderChipSelectNames_result_init_eventSceneState){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7; } call_queueBcdDigitTiles_result_init_eventSceneState;
/* register form: generated wrapper: queueBcdDigitTiles has no typed C interface yet */
static inline call_queueBcdDigitTiles_result_init_eventSceneState call_queueBcdDigitTiles_init_eventSceneState(u32 r0, u32 r1, SubMenu *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(queueBcdDigitTiles);
    return (call_queueBcdDigitTiles_result_init_eventSceneState){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_81290A4_result_init_eventSceneState;
/* register form: generated wrapper: sub_81290A4 has no typed C interface yet */
static inline call_sub_81290A4_result_init_eventSceneState call_sub_81290A4_init_eventSceneState(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81290A4);
    return (call_sub_81290A4_result_init_eventSceneState){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r5; } call_e_renderBgTilemapLayers_result;
/* register form: generated wrapper: e_renderBgTilemapLayers has no typed C interface yet */
static inline call_e_renderBgTilemapLayers_result call_e_renderBgTilemapLayers(void) {
    GUEST_CALL(e_renderBgTilemapLayers);
    return (call_e_renderBgTilemapLayers_result){ R2, R5 };
}

typedef struct { u32 r2, r3, r5; bool v; } call_SetScreenFade_result_init_eventSceneState;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_init_eventSceneState call_SetScreenFade_init_eventSceneState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_init_eventSceneState){ R2, R3, R5, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_init_eventSceneState;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_init_eventSceneState call_entity_runAllUpdateHandlers_80465BC_init_eventSceneState(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_init_eventSceneState){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_updateEStructSprites_80465F8_result_init_eventSceneState;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_init_eventSceneState call_battle_updateEStructSprites_80465F8_init_eventSceneState(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_init_eventSceneState){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Note on the last check: it reported 0 failures, but its only snapshot was out of
 * domain, so nothing was compared. I rechecked this code against the assembly and found
 * no difference to fix, so the logic is unchanged. It is still unverified by the test:
 * it needs an in-domain snapshot, or a look at why the harness rejects this one. */

/* Fields of the event scene state block (r5). */
enum {
    SCENE_STEP              = 0x01,
    SCENE_ANIM_VALUE_0      = 0x0C,
    SCENE_ANIM_VALUE_1      = 0x0D,
    SCENE_BYTE_0F           = 0x0F,
    SCENE_BYTE_10           = 0x10,
    SCENE_FLAG_LIST_RESULT  = 0x1E
};

/* One-time setup of the event scene: reset graphics, load the scene's tiles and
 * sprite records, draw the event flag list if it has any entries, then fade in
 * and run the first update of the scene's objects.
 * The last object-update call leaves the result registers and flags. */
static void init_event_scene_state(SubMenu *scene) {
    call_SetEventFlagFromImmediate_init_eventSceneState(EVENT_197 >> 8, EVENT_197 & 0xFF);
    call_SetEventFlagFromImmediate_init_eventSceneState(EVENT_1AD >> 8, EVENT_1AD & 0xFF);

    /* Clear video memory and graphics work buffers. */
    call_zeroFillVRAM_init_eventSceneState();
    call_ZeroFill_byte_3001960_init_eventSceneState();
    call_ZeroFillGFX30025c0_init_eventSceneState();
    call_toolkit_applyOverlayPalette_80015FC_init_eventSceneState(8);

    /* Set the display control value and zero the background scroll values. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = 0x1F40;
    for (u32 offset = 0x10; offset <= 0x1A; offset += 2)
        ST16((uintptr_t)render_info + offset, 0);

    /* Load the scene graphics and build its tilemaps. */
    call_init_loadEventGfxData();
    call_sprite_initSequentialIndices(A_byte_201BB60, 0x9070, 0x6008E00);
    call_eventScene_fill3x3TileGrid_8129104(A_byte_201BB60, 0x9060);

    /* Recreate the scene's sprite records. */
    call_battle_resetEStructRecords_8046664_init_eventSceneState();
    call_battle_spawnEStructRecordsFromTable_80465A0_init_eventSceneState(A_byte_8128CB0);

    /* Collect the event flag list; draw its tile block only if it is not empty. */
    u32 flag_list_result = call_getEventFlagList(G(u8, A_byte_201BDB8));
    scene->EntryCount = flag_list_result;
    if (flag_list_result != 0)
        call_tilemap_writeTileBlock4x3_802B51C(byte_201BB60, 0x90D4);

    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_init_eventSceneState anim =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_init_eventSceneState(0, dword_8129180);
    scene->SubStateOffset = anim.index;
    scene->YesNoCursor = anim.byte;

    scene->FrameCounter = 0;
    scene->TextParam = 0xFF;
    scene->TextParam = 0xFF;   /* the original stores this twice */

    /* Render the list's names and numbers. */
    if (scene->EntryCount != 0) {
        call_battle_renderChipSelectNames_init_eventSceneState(A_byte_201BDB8, A_eDecompBuffer2013A00, scene);
        call_queueBcdDigitTiles_init_eventSceneState(A_eTextScript201BA00, A_byte_201BDB8, scene);
        call_sub_81290A4_init_eventSceneState(A_byte_201BDB8, (u32)(uintptr_t)scene);
    }

    /* Show the backgrounds, start the screen fade and advance to step 4. */
    call_e_renderBgTilemapLayers();
    call_SetScreenFade_init_eventSceneState(8, 0x10);
    scene->JumpOffset01 = 4;

    /* First update and sprite pass for the scene's objects. */
    call_entity_runAllUpdateHandlers_80465BC_init_eventSceneState();
    call_battle_updateEStructSprites_80465F8_init_eventSceneState();
}

/* init_eventSceneState(r5 = event scene state) */
Next init_eventSceneState(void) {
    init_event_scene_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tickStateAndEntities ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_battle_tickStateAndEntities;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_tickStateAndEntities call_entity_runAllUpdateHandlers_80465BC_battle_tickStateAndEntities(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_tickStateAndEntities){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_updateEStructSprites_80465F8_result_battle_tickStateAndEntities;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_tickStateAndEntities call_battle_updateEStructSprites_80465F8_battle_tickStateAndEntities(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_tickStateAndEntities){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Call the state handler whose code address is at the table entry for this state.
 * The handler gets r0 = its address and r1 = the byte offset, as the original leaves them.
 * Returns r0 as the handler left it. */
static u32 call_state_handler_battle_tickStateAndEntities(u32 handler_address, u32 state_offset) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler_address);
    return R0;
}

/* Run the current battle state's handler, then update all entities and sprites.
 * Each step uses the registers the previous step left behind. */
static void battle_tickStateAndEntities_impl(const BattleState *battle) {
    /* The state phase is a byte offset into the handler table. */
    u32 state_offset = battle->StatePhase;
    u32 handler_address = off_8128DE8[state_offset / sizeof(*off_8128DE8)];

    call_state_handler_battle_tickStateAndEntities(handler_address, state_offset);
    call_entity_runAllUpdateHandlers_80465BC_battle_tickStateAndEntities();
    call_battle_updateEStructSprites_80465F8_battle_tickStateAndEntities();
}

/* battle_tickStateAndEntities: r5 = battle state. Results and flags are left by the last callee. */
Next battle_tickStateAndEntities(void) {
    battle_tickStateAndEntities_impl(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8128DF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 gui_sprite, gui_sprite_data, gui_sprite_flags; } call_sub_811C2A8_result;
/* register form: generated wrapper: sub_811C2A8 has no typed C interface yet */
static inline call_sub_811C2A8_result call_sub_811C2A8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811C2A8);
    return (call_sub_811C2A8_result){ R4, R5, R6 };
}

typedef struct { u32 enemy_sprite_slot, enemy_sprite_index, enemy_sprite_flags; } call_battle_loadEnemySprite_result;
/* register form: generated wrapper: battle_loadEnemySprite has no typed C interface yet */
static inline call_battle_loadEnemySprite_result call_battle_loadEnemySprite(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_loadEnemySprite);
    return (call_battle_loadEnemySprite_result){ R4, R5, R6 };
}

typedef struct { bool z, n; } call_IsScreenFadeActive_result_sub_8128DF4;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_8128DF4 call_IsScreenFadeActive_sub_8128DF4(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_8128DF4){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 window_tilemap, window_data, window_row, window_col; } call_chatbox_drawWindow_result_sub_8128DF4;
/* register form: generated wrapper: chatbox_drawWindow has no typed C interface yet */
static inline call_chatbox_drawWindow_result_sub_8128DF4 call_chatbox_drawWindow_sub_8128DF4(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_drawWindow);
    return (call_chatbox_drawWindow_result_sub_8128DF4){ R4, R5, R6, R7 };
}

typedef struct {
    u32 oam_slot, oam_tile_base, oam_attr, oam_list_pos, oam_x, oam_y, oam_count, oam_flags;
    bool z, n, c, v;
} call_sub_812907C_result_sub_8128DF4;
/* register form: generated wrapper: sprite_queueFixedOamPieceAtObj_812907C has no typed C interface yet */
static inline call_sub_812907C_result_sub_8128DF4 call_sub_812907C_sub_8128DF4(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_queueFixedOamPieceAtObj_812907C);
    return (call_sub_812907C_result_sub_8128DF4){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Display state the object moves to once the screen fade has ended. */
enum { ENEMY_DISPLAY_STATE_AFTER_FADE = 4 };

/* Per-frame update for the enemy display object.
 * While the state field is clear, load the enemy sprite using the
 * value at byte_201BDB8 (sub_811C2A8 with 0, then battle_loadEnemySprite
 * with 1) and set the state field. If the screen fade is running,
 * set the display state to ENEMY_DISPLAY_STATE_AFTER_FADE. Then redraw the
 * chatbox window and queue the fixed OAM piece; the results of the last
 * call are the function's results. */
static void update_enemy_display(BattleObject *obj) {
    if (obj->ListIndex == 0) {
        u32 sprite_id = byte_201BDB8[0];
        call_sub_811C2A8(sprite_id, 0);
        call_battle_loadEnemySprite(sprite_id, 1);
        obj->ListIndex = 1;
    }
    if (!call_IsScreenFadeActive_sub_8128DF4().z)
        obj->Type = ENEMY_DISPLAY_STATE_AFTER_FADE;
    call_chatbox_drawWindow_sub_8128DF4(obj);
    call_sub_812907C_sub_8128DF4(obj);
}

/* sub_8128DF4(object) -> the registers and flags left by sprite_queueFixedOamPieceAtObj_812907C */
Next sub_8128DF4(void) {
    update_enemy_display(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8128E2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r12; bool c, v; } call_menu_adjustCursorOrValue_811F7F8_result_sub_8128E2C;
/* register form: generated wrapper: menu_adjustCursorOrValue_811F7F8 has no typed C interface yet */
static inline call_menu_adjustCursorOrValue_811F7F8_result_sub_8128E2C call_menu_adjustCursorOrValue_811F7F8_sub_8128E2C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return (call_menu_adjustCursorOrValue_811F7F8_result_sub_8128E2C){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_renderChipSelectNames_result;
/* register form: generated wrapper: battle_renderChipSelectNames has no typed C interface yet */
static inline call_battle_renderChipSelectNames_result call_battle_renderChipSelectNames(u32 r0, u32 r1, SubMenu *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_renderChipSelectNames);
    return (call_battle_renderChipSelectNames_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7; } call_queueBcdDigitTiles_result;
/* register form: generated wrapper: queueBcdDigitTiles has no typed C interface yet */
static inline call_queueBcdDigitTiles_result call_queueBcdDigitTiles(u32 r0, u32 r1, SubMenu *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(queueBcdDigitTiles);
    return (call_queueBcdDigitTiles_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_81290A4_result;
/* register form: generated wrapper: sub_81290A4 has no typed C interface yet */
static inline call_sub_81290A4_result call_sub_81290A4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81290A4);
    return (call_sub_81290A4_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: e_resetEntryStatus has no typed C interface yet */
static inline void call_e_resetEntryStatus(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_resetEntryStatus);
}

/* register form: generated wrapper: e_setStructEntryActive has no typed C interface yet */
static inline void call_e_setStructEntryActive(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_setStructEntryActive);
}

typedef struct { u32 r4, r5, r6; } call_sub_811C2A8_result_sub_8128E2C;
/* register form: generated wrapper: sub_811C2A8 has no typed C interface yet */
static inline call_sub_811C2A8_result_sub_8128E2C call_sub_811C2A8_sub_8128E2C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811C2A8);
    return (call_sub_811C2A8_result_sub_8128E2C){ R4, R5, R6 };
}

typedef struct { u32 r4, r5, r6; } call_battle_loadEnemySprite_result_sub_8128E2C;
/* register form: generated wrapper: battle_loadEnemySprite has no typed C interface yet */
static inline call_battle_loadEnemySprite_result_sub_8128E2C call_battle_loadEnemySprite_sub_8128E2C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_loadEnemySprite);
    return (call_battle_loadEnemySprite_result_sub_8128E2C){ R4, R5, R6 };
}

typedef struct { bool z, n; } call_IsButtonPressed_result_sub_8128E2C;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_sub_8128E2C call_IsButtonPressed_sub_8128E2C(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_sub_8128E2C){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5; } call_SetScreenFade_result_sub_8128E2C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8128E2C call_SetScreenFade_sub_8128E2C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8128E2C){ R5 };
}

typedef struct { u32 r4, r5, r6, r7; } call_chatbox_drawWindow_result_sub_8128E2C;
/* register form: generated wrapper: chatbox_drawWindow has no typed C interface yet */
static inline call_chatbox_drawWindow_result_sub_8128E2C call_chatbox_drawWindow_sub_8128E2C(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_drawWindow);
    return (call_chatbox_drawWindow_result_sub_8128E2C){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_812907C_result_sub_8128E2C;
/* register form: generated wrapper: sprite_queueFixedOamPieceAtObj_812907C has no typed C interface yet */
static inline call_sub_812907C_result_sub_8128E2C call_sub_812907C_sub_8128E2C(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_queueFixedOamPieceAtObj_812907C);
    return (call_sub_812907C_result_sub_8128E2C){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chip-select cursor state, the struct at r5. Two u16 cursor axes, each
 * with the value from the previous frame stored beside it. */
#define CS_CURSOR_B        0x24  /* u16: main cursor axis */
#define CS_CURSOR_B_PREV   0x26  /* u16: CS_CURSOR_B as of last frame */
#define CS_CURSOR_A        0x20  /* u16: second cursor axis */
#define CS_CURSOR_A_PREV   0x22  /* u16: CS_CURSOR_A as of last frame */
#define CS_STATE           0x02  /* u8: screen state */
#define CS_STATE_CANCEL    8     /* state set when B cancels the screen */
#define CS_NO_ENTRY        0xFFFF

/* Rebuild the display for the entry under the cursor. */
static void chip_select_refresh_entry(SubMenu *menu) {
    call_queueBcdDigitTiles(A_eTextScript201BA00, A_byte_201BDB8, menu);
    call_sub_81290A4(A_byte_201BDB8, (uintptr_t)menu);

    /* The entry table is a grid of u16 values indexed by both cursor axes. */
    u32 index = menu->CursorB + menu->CursorA;
    u32 entry = byte_201BDB8[index];

    if (entry == CS_NO_ENTRY) {
        call_e_resetEntryStatus(0);
        call_e_setStructEntryActive(1);
    } else {
        call_sub_811C2A8_sub_8128E2C(entry, 0);
        call_battle_loadEnemySprite_sub_8128E2C(entry, 1);
    }
}

/* The cursor moved this frame: redraw names if the main axis changed,
 * then refresh the entry. Nothing to do if neither axis changed. */
static void chip_select_on_cursor_moved(SubMenu *menu) {
    bool mainMoved = menu->CursorB != menu->CursorBPrev;
    bool subMoved  = menu->CursorA != menu->CursorAPrev;
    if (!mainMoved && !subMoved)
        return;

    if (mainMoved)
        call_battle_renderChipSelectNames(A_byte_201BDB8, A_eDecompBuffer2013A00, menu);
    chip_select_refresh_entry(menu);
}

/* The cursor did not move: B cancels the screen. */
static void chip_select_on_no_input(SubMenu *menu) {
    if (call_IsButtonPressed_sub_8128E2C(JOYPAD_B).z)   /* B not pressed */
        return;
    call_SetScreenFade_sub_8128E2C(0xC, 0x10);
    menu->JumpOffset02 = CS_STATE_CANCEL;
}

static void chip_select_update(SubMenu *menu) {
    /* Remember the cursor position from before this frame's input. */
    menu->CursorBPrev = menu->CursorB;
    menu->CursorAPrev = menu->CursorA;

    u32 held = eToolkit.JoypadPtr->LowSensitivityHeld;
    u32 moved = call_menu_adjustCursorOrValue_811F7F8_sub_8128E2C(held, 5, 0, 0, (uintptr_t)menu).r0;
    if (moved != 0)
        chip_select_on_cursor_moved(menu);
    else
        chip_select_on_no_input(menu);

    call_chatbox_drawWindow_sub_8128E2C(menu);
    call_sub_812907C_sub_8128E2C(menu);   /* its flags are the last ones set on every path */
}

/* sub_8128E2C: chip-select screen update. r5 = screen state.
 * Outputs come from the last callee, so the adapter writes no registers. */
Next sub_8128E2C(void) {
    chip_select_update(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_setMessage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 windowData, box, tileData, drawContext;
} call_chatbox_drawWindow_result;

/* register form: generated wrapper: chatbox_drawWindow has no typed C interface yet */
static inline call_chatbox_drawWindow_result call_chatbox_drawWindow(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_drawWindow);
    return (call_chatbox_drawWindow_result){ R4, R5, R6, R7 };
}

typedef struct {
    u32 attributes, spriteData, box, tileData, drawContext;
} call_sub_812907C_result;

/* register form: generated wrapper: sprite_queueFixedOamPieceAtObj_812907C has no typed C interface yet */
static inline call_sub_812907C_result call_sub_812907C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_queueFixedOamPieceAtObj_812907C);
    return (call_sub_812907C_result){ R2, R4, R5, R6, R7 };
}

typedef struct {
    u32 active, fadeSlot, fadeData;
    bool z, n, c, v;
} call_IsScreenFadeActive_result_chatbox_setMessage;

/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_chatbox_setMessage call_IsScreenFadeActive_chatbox_setMessage(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_chatbox_setMessage){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 destination, wordCount, copyControl;
    bool c;
} call_CopyWords_result_chatbox_setMessage;

/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_chatbox_setMessage call_CopyWords_chatbox_setMessage(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_chatbox_setMessage){ R1, R2, R3, CARRY_FLAG() };
}

typedef struct {
    u32 effectResult, effectData, effectState, box;
    bool z, n;
} call_chatbox_8040818_result_chatbox_setMessage;

/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_chatbox_setMessage call_chatbox_8040818_chatbox_setMessage(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_chatbox_setMessage){ R0, R1, R2, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

enum {
    CHATBOX_MESSAGE_BYTES = 0x80,
    CHATBOX_MESSAGE_HEADER = 0x14
};

static void chatbox_setMessage_body(Chatbox *box, u32 boxAddress) {
    boxAddress = call_chatbox_drawWindow(boxAddress).box;
    boxAddress = call_sub_812907C(boxAddress).box;

    /* Wait for the screen fade to finish before replacing the message. */
    if (call_IsScreenFadeActive_chatbox_setMessage().z)
        return;

    call_CopyWords_chatbox_setMessage(A_unk_2037780, boxAddress, CHATBOX_MESSAGE_BYTES);

    /* Initialize the message header and start at the first script and line. */
    *(u8 *)box = CHATBOX_MESSAGE_HEADER;
    box->TextScriptIdx = 0;
    box->CurrLine = 0;

    /* Hide the chatbox and clear its effect state. */
    call_chatbox_8040818_chatbox_setMessage();
}

Next chatbox_setMessage(void) {
    chatbox_setMessage_body(G(Chatbox, R5), R5);
    RETURN_TO_CALLER();
}

/* ── init_loadEventGfxData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_decompAndCopyData_result_init_loadEventGfxData;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_init_loadEventGfxData call_decompAndCopyData_init_loadEventGfxData(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_init_loadEventGfxData){ R3, R4, R5, R6, R7 };
}

/* Unpack the event graphics: byte_8128F38 is the list of compressed blocks
 * (initRefs) that decompAndCopyData decompresses and copies into place. */
static void load_event_gfx_data(void) {
    call_decompAndCopyData_init_loadEventGfxData(A_byte_8128F38);
}

/* init_loadEventGfxData() -> r5 is whatever decompAndCopyData leaves there */
Next init_loadEventGfxData(void) {
    load_event_gfx_data();
    RETURN_TO_CALLER();
}

/* ── e_renderBgTilemapLayers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r6, r7; } call_CopyBackgroundTiles_result_e_renderBgTilemapLayers;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_e_renderBgTilemapLayers call_CopyBackgroundTiles_e_renderBgTilemapLayers(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_e_renderBgTilemapLayers){ R2, R6, R7 };
}

/* Redraw both background tilemap layers from their decompressed tile-id buffers:
 * block 3 (15 x 20 entries) and block 2 (30 x 20 entries), both starting at (0, 0).
 * Returns r2 as left by the second CopyBackgroundTiles call. The wrappers overwrite
 * r4-r7 with their own arguments and callee results, so the adapter restores them. */
static u32 render_background_tilemap_layers(void) {
    call_CopyBackgroundTiles_e_renderBgTilemapLayers(0, 0, 3, A_byte_201BB60, 15, 20);
    return call_CopyBackgroundTiles_e_renderBgTilemapLayers(0, 0, 2, A_byte_201BDF8, 30, 20).r2;
}

/* e_renderBgTilemapLayers: outputs r2 (from the redraw) and r5. The original's pop
 * restores r4-r7 to their values at entry, so the adapter saves them first and
 * writes them back before returning. */
Next e_renderBgTilemapLayers(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R2 = render_background_tilemap_layers();
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_drawWindow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_row_animation(SubMenu *obj, u32 pos_hi, u32 base, u32 frame_off, u32 counter_off, u32 layer, u32 extra3, u32 extra4);
/* generated wrapper: sub_8129018 calls its typed function step_row_animation directly (C values, no guest registers) */
static inline void call_sub_8129018(u32 pos_hi, u32 base, u32 frame_off, u32 counter_off, u32 extra3, u32 obj, u32 extra4, u32 layer) {
    step_row_animation(G(SubMenu, obj), pos_hi, base, frame_off, counter_off, layer, extra3, extra4);
}

/* Fixed arguments of the chatbox window draw. The width and height follow the
 * 32x12-tile window; the roles of the other values are inferred, not confirmed. */
enum {
    CHATBOX_WINDOW_COLUMN = 2,
    CHATBOX_WINDOW_ROW = 0x12,
    CHATBOX_WINDOW_WIDTH_TILES = 32,
    CHATBOX_WINDOW_HEIGHT_TILES = 12,
    CHATBOX_WINDOW_OAM_ATTR01 = 0x40000000,
    CHATBOX_WINDOW_OAM_PARAMS = 0x10002
};

/* Draw the chatbox window while its redraw halfword is nonzero.
 * The callee needs both the chatbox fields and its guest address. */
static void draw_chatbox_window_if_pending(const Chatbox *chatbox, u32 chatbox_addr) {
    /* the game tests the whole halfword that starts at this field */
    const u16 *redraw_pending = (const u16 *)&chatbox->CurTileWidth16;

    if (*redraw_pending == 0)
        return;
    call_sub_8129018(CHATBOX_WINDOW_COLUMN, CHATBOX_WINDOW_ROW,
                     CHATBOX_WINDOW_WIDTH_TILES, CHATBOX_WINDOW_HEIGHT_TILES,
                     A_byte_8128CA8, chatbox_addr,
                     CHATBOX_WINDOW_OAM_ATTR01, CHATBOX_WINDOW_OAM_PARAMS);
}

/* chatbox_drawWindow: input r5 (chatbox); outputs none, r4-r7 preserved. */
Next chatbox_drawWindow(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_chatbox_window_if_pending(G(Chatbox, R5), R5);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8129018 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result_sub_8129018;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_sub_8129018 call_battleObject_queueOamFromTableRow_811FAF4_sub_8129018(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_sub_8129018){ R0, R5, R6, R7 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_8129018;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_8129018 call_battleObject_advanceAnimTableBy0xFF_8120CC8_sub_8129018(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_8129018){ result.index, result.byte };
}

/* Queue one OAM entry for a battle object's table row, then step the object's
 * animation counter. The byte at obj+counter_off holds the counter in its high
 * nibble and the table row in its low nibble. When the counter is 1, the
 * animation table is advanced, and its results replace the counter. */
void step_row_animation(SubMenu *obj, u32 pos_hi, u32 base, u32 frame_off,
                               u32 counter_off, u32 layer, u32 extra3, u32 extra4) {
    /* The frame index is a halfword at obj+frame_off. A zero offset means frame 0. */
    u32 frame = 0;
    if (frame_off != 0)
        frame = LD16((u32)(uintptr_t)obj + frame_off);
    u32 pos = (pos_hi << 16) | (base + frame * 0x10);

    /* Read the counter byte before the queue call. */
    u32 counter_byte = LD8((u32)(uintptr_t)obj + counter_off);
    u32 counter = counter_byte >> 4;
    u32 row = counter_byte & 0xF;

    call_battleObject_queueOamFromTableRow_811FAF4_result_sub_8129018 queued =
        call_battleObject_queueOamFromTableRow_811FAF4_sub_8129018(pos, layer, row, extra3, extra4);
    /* The callee's r5 is the object pointer the original uses after the call. */
    obj = G(SubMenu, queued.r5);

    u32 new_counter;
    if (counter != 1) {
        new_counter = counter - 1;
    } else {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_8129018 advanced =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_sub_8129018(queued.r0, dword_8129180);
        ST8((u32)(uintptr_t)obj + counter_off, advanced.index);
        new_counter = advanced.byte;
    }

    /* Write the new counter into the high nibble and keep the row in the low nibble. */
    ST8((u32)(uintptr_t)obj + counter_off, (LD8((u32)(uintptr_t)obj + counter_off) & 0xF) | (new_counter << 4));
}

/* sub_8129018(r0 = pos_hi, r1 = base, r2 = frame_off, r3 = counter_off,
 *             r4, r6 = extra args, r5 = object, r7 = layer) -> none
 * The original pops r4 back to its entry value, so the adapter restores it. */
Next sub_8129018(void) {
    u32 entry_r4 = R4;
    step_row_animation(G(SubMenu, R5), R0, R1, R2, R3, R7, entry_r4, R6);
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── sprite_queueFixedOamPieceAtObj_812907C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Results of object_computeAndQueueOamEntry_811FA98: the packed (tile, attribute)
 * piece it computed, and three values the callee leaves behind. */
typedef struct { u32 packedPiece, extra1, extra2, extra3; bool z, n, c, v; } call_object_computeAndQueueOamEntry_811FA98_result_sub_812907C;

/* register form: generated wrapper: object_computeAndQueueOamEntry_811FA98 has no typed C interface yet */
static inline call_object_computeAndQueueOamEntry_811FA98_result_sub_812907C call_object_computeAndQueueOamEntry_811FA98_sub_812907C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
    return (call_object_computeAndQueueOamEntry_811FA98_result_sub_812907C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Packed attributes and arguments of the fixed OAM piece queued by this function. */
static const u32 FIXED_PIECE_ATTR01 = (0x62u << 16) | 0x0C;
static const u32 FIXED_PIECE_ATTR2 = 0x10002;
static const u32 FIXED_PIECE_LAYER = 7;
static const u32 FIXED_PIECE_TILE_TABLE = 0xB370;
static const u32 FIXED_PIECE_SUB_INDEX = 0x48;

/* Queue the fixed OAM piece for a battle object. The piece is placed at the object's
 * position. The position fields are the ones the header names at +0x1E (x) and +0x24 (y);
 * the struct mapping is inferred from the summary and not yet confirmed in game data. */
static void queue_object_oam_entry(BattleObject *object) {
    u32 attr01 = FIXED_PIECE_ATTR01;
    u32 attr2 = FIXED_PIECE_ATTR2;
    u32 posX = object->Unk_1e_Unk_1f;
    u32 posY = object->HP;

    call_object_computeAndQueueOamEntry_811FA98_sub_812907C(attr01, attr2, posX, posY,
        FIXED_PIECE_LAYER, FIXED_PIECE_TILE_TABLE, FIXED_PIECE_SUB_INDEX);
}

/* sprite_queueFixedOamPieceAtObj_812907C: 0812907C-081290A4 THUMB. Takes the object in R5. The original
 * restores the saved registers on return, so the adapter restores them after the call. */
Next sprite_queueFixedOamPieceAtObj_812907C(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, object = R5;

    queue_object_oam_entry(G(BattleObject, object));

    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_81290A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline void call_call_sub_3005EBA_sub_81290A4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
}

typedef struct { u32 r6, r7, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_sub_81290A4;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_sub_81290A4 call_renderTextGfx_8045F8C_sub_81290A4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_sub_81290A4){ R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; } call_CopyBackgroundTiles_result_sub_81290A4;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_81290A4 call_CopyBackgroundTiles_sub_81290A4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_81290A4){ R3 };
}

/* Draws one grid cell from its entry in the tile table.
 * The entry index is the sum of two cell fields (+0x24 and +0x20), and each
 * entry is a halfword. 0xFFFF marks an empty cell, so its 32x32 block is
 * cleared. Any other value renders the cell's glyph and copies the block's tiles. */
static void refresh_cell(u16 *tile_table, SubMenu *cell) {
    u32 index = (u32)cell->CursorB + (u32)cell->CursorA;
    u32 tile = tile_table[index];

    if (tile == 0xFFFF) {
        call_call_sub_3005EBA_sub_81290A4(0x10, 0xC, 3, 0, 0xA, 6);
        return;
    }
    call_renderTextGfx_8045F8C_sub_81290A4(A_unk_201C2F8, tile, A_byte_201B200, 0x600B800,
                               0xA, 3, A_textFontGlyphTiles_86A5D60, 0);
    call_CopyBackgroundTiles_sub_81290A4(0x10, 0xC, 3, A_byte_813565C, 0xA, 6);
}

/* sub_81290A4(r0 = tile table, r5 = cell) -> nothing.
 * The helper calls overwrite r4-r7 as arguments, but the original pops
 * r4-r7 back to their entry values, so the adapter restores them. */
Next sub_81290A4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    refresh_cell(G(u16, R0), G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── eventScene_fill3x3TileGrid_8129104 ── */
/* Grid layout inside the object: 3 rows of 3 halfword cells.
 * Row stride is 0x1E bytes; the first cell is at object + 0x16 + 0x1C2.
 * The original pops r5 back from the stack on return, so R5 is left unchanged
 * (the loop counter is never visible to the caller). */
#define GRID_ROWS        3
#define GRID_COLS        3
#define GRID_ROW_STRIDE  0x1E
#define GRID_OFFSET      (0x16 + 0x1C2)

/* Store the low 16 bits of `value` into every cell of the 3x3 grid. */
void fill_object_grid(u32 object, u16 value) {
    u32 row_start = object + GRID_OFFSET;
    for (u32 row = 0; row < GRID_ROWS; row++) {
        u32 cell = row_start;
        for (u32 col = 0; col < GRID_COLS; col++) {
            ST16(cell, value);
            cell += 2;
        }
        row_start += GRID_ROW_STRIDE;
    }
}

/* eventScene_fill3x3TileGrid_8129104(r0 = object, r1 = value). Leaves r0 and r4-r7 unchanged. */
Next eventScene_fill3x3TileGrid_8129104(void) {
    fill_object_grid(R0, (u16)R1);
    RETURN_TO_CALLER();
}

/* ── HandleCommMenu81291E8 ── */
/* register form: tail-call dispatch through CommMenuJumpTable81291FC.
   The handler address is loaded from the jump table at runtime (indexed by
   byte [r5+1]); there is no single callee name for GUEST_CALL.
   Original pattern: push {lr}; mov lr,pc; bx handler; pop {pc}. */
static void comm_menu_execute(void) {
    SP -= 4;
    ST32(SP, LR);                              /* push {lr} — save caller's return address */
    R1 = LD8(R5 + 1);                          /* handler index from comm-menu state byte */
    R0 = LD32(A_CommMenuJumpTable81291FC + R1);/* target handler entry point */
    LR = 0x081291F4;                           /* mov lr,pc — handler returns to pop {pc} */
    dispatch(R0);                              /* bx r0 — tail-call dispatch to handler */
    LR = LD32(SP);                             /* pop {pc} — restore caller's return address */
    SP += 4;
}

/* HandleCommMenu81291E8: dispatch to a comm-menu handler via jump table. */
Next HandleCommMenu81291E8(void) {
    comm_menu_execute();
    RETURN_TO_CALLER();
}

/* ── battle_initScene_8129248 ── */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zero_fill_vram_battle_initScene_8129248(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_zero_fill_byte_3001960_battle_initScene_8129248(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_zero_fill_gfx_30025c0(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

/* register form: calls toolkit_applyOverlayPalette_80015FC outside this file, which has no typed C interface yet */
static void sub_80015FC_call(u32 arg) {
    R0 = arg;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_sub_8046664_call_sub_8129248(void) {
    reset_entity_records();
}

/* register form: calls scene_loadAndStartCutscene_812AF18 outside this file, which has no typed C interface yet */
static void scene_load_and_start_cutscene(void) {
    GUEST_CALL(scene_loadAndStartCutscene_812AF18);
}

/* register form: calls battleObject_advanceAnimTableBy0xFF_8120CC8 outside this file, which has no typed C interface yet.
 * Returns the r0/r1 the callee left behind. */
static void sub_8120CC8_call(u32 a0, u32 a1, u32 *out0, u32 *out1) {
    R0 = a0;
    R1 = a1;
    GUEST_CALL(battleObject_advanceAnimTableBy0xFF_8120CC8);
    *out0 = R0;
    *out1 = R1;
}

/* Init battle scene: clear VRAM/GFX, prime render info, start opening cutscene,
 * then write the variant bytes from the dword_8129180 table into the state struct.
 * Returns the r0/r1 the original leaves: r0 = 0 (final `mov r0, #0`),
 * r1 = the second byte battleObject_advanceAnimTableBy0xFF_8120CC8 produced (still in r1 at return). */
static void init_battle_scene_sub_8129248(Toolkit *toolkit_r10, Rec_init_battle_scene_sub_8129248_state_r5 *state_r5, u32 *out_r0, u32 *out_r1) {
    RenderInfo *render_info_ptr;
    u32 lo, hi;

    call_zero_fill_vram_battle_initScene_8129248();
    call_zero_fill_byte_3001960_battle_initScene_8129248();
    call_zero_fill_gfx_30025c0();
    sub_80015FC_call(0x10);
    call_sub_8046664_call_sub_8129248();

    render_info_ptr = toolkit_r10->RenderInfoPtr;
    render_info_ptr->LCDControl = 0x1F40;
    render_info_ptr->BGScrollXOffset = 0;
    render_info_ptr->BGScrollY = 0;
    render_info_ptr->BG1ScrollXAlt = 0;
    render_info_ptr->BGScrollY2 = 0;
    render_info_ptr->BG2ScrollX = 0;
    render_info_ptr->BG3ScrollY = 0;

    scene_load_and_start_cutscene();

    state_r5->unk_01 = 4;
    state_r5->unk_02 = 0;
    eStruct200BC30.unk_0C = 0x3C;

    sub_8120CC8_call(0, A_dword_8129180, &lo, &hi);
    state_r5->unk_17 = lo;
    state_r5->unk_18 = hi;
    state_r5->unk_1B = 0;

    /* The original ends with `mov r0, #0` (which also sets NZ for r0==0); r1 is the
     * byte battleObject_advanceAnimTableBy0xFF_8120CC8 returned in r1, still live in r1 at the pop. */
    *out_r0 = 0;
    *out_r1 = hi;
}

Next battle_initScene_8129248(void) {
    u32 out_r0, out_r1;

    init_battle_scene_sub_8129248(G(Toolkit, R10), G(Rec_init_battle_scene_sub_8129248_state_r5, R5), &out_r0, &out_r1);

    R0 = out_r0;
    R1 = out_r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── dispatchBattleState_81292A8 ── */
/* Jump table of battle state handlers, indexed by byte offset at [r5+2]. */
#define BATTLE_STATE_TABLE A_off_81292BC

/* register form: tail-calls the battle-state handler selected by the byte offset
 * stored at [r5+2] via the jump table; all guest registers and flags pass through
 * to the callee, so a typed C signature cannot express this trampoline. */
static void dispatch_battle_state(void) {
    u8 byte_offset = LD8(R5 + 2);
    R0 = LD32(BATTLE_STATE_TABLE + byte_offset);  /* function pointer from jump table */
    R1 = byte_offset;                              /* handler's first argument is the raw offset */

    switch (byte_offset >> 2) {                    /* logical index 0–6 */
    case 0: GUEST_CALL(battle_initFullCutscene_81292D8); break;
    case 1: GUEST_CALL(battle_submenuInputUpdate_812933C); break;
    case 2: GUEST_CALL(scene_runFadePopTick_8129400); break;
    case 3: GUEST_CALL(menu_yesNoPromptUpdate); break;
    case 4: GUEST_CALL(battle_updateEntitiesAndStartFadeOut); break;
    case 5: GUEST_CALL(battle_endBattleSave); break;
    case 6: GUEST_CALL(battle_frameUpdateAndStopRfuAfterFade); break;
    }
}

/* dispatchBattleState_81292A8: dispatch to battle state handler via jump table.
 * inputs:  r5 (state object pointer), r2–r12, lr (all forwarded to callee)
 * outputs: all registers and flags set by the selected handler */
Next dispatchBattleState_81292A8(void) {
    dispatch_battle_state();
    RETURN_TO_CALLER();
}

/* ── battle_initFullCutscene_81292D8 ── */
/* register form: calls sprite_drawIfFlagSet_812B504 outside this file, which has no typed C interface yet */
static void call_draw_battle_sprite(void) {
    GUEST_CALL(sprite_drawIfFlagSet_812B504);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool call_is_screen_fade_active(void) {
    GUEST_CALL(IsScreenFadeActive);
    return ZERO_FLAG();  /* Z set → fade active → beq taken → early return */
}

/* register form: calls battle_resetEStructRecords_8046664 outside this file, which has no typed C interface yet */
static void call_init_cutscene_scene(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
}

/* register form: calls clearStruct200BC30_803EBAC outside this file, which has no typed C interface yet */
static void call_clear_bg_struct(void) {
    GUEST_CALL(clearStruct200BC30_803EBAC);
}

/* register form: calls battle_spawnEStructRecordsFromTable_80465A0 outside this file, which has no typed C interface yet */
static void call_process_tile_data(u32 ptr) {
    R0 = ptr;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
}

/* register form: calls bg_LoadFullScreenTilesAndSetup_812AFB0 outside this file, which has no typed C interface yet */
static void call_load_fullscreen_bg(void) {
    GUEST_CALL(bg_LoadFullScreenTilesAndSetup_812AFB0);
}

/* register form: calls chatbox_8040818 outside this file, which has no typed C interface yet */
static void call_init_chatbox(void) {
    GUEST_CALL(chatbox_8040818);
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void call_set_screen_fade_sub_81292D8(u32 speed, u32 duration) {
    R0 = speed;
    R1 = duration;
    GUEST_CALL(SetScreenFade);
}

/* register form: calls gameState_GetUnk74_8006DEC outside this file, which has no typed C interface yet */
static u32 call_get_progress_flags(u32 script_id) {
    R4 = script_id;
    GUEST_CALL(gameState_GetUnk74_8006DEC);
    return R0;
}

/* register form: calls chatbox_runScript_803FD9C_on_eTextScript201BA20 outside this file, which has no typed C interface yet */
static void call_run_script(u32 script_id, u32 r1_val) {
    R0 = script_id;
    R1 = r1_val;
    R4 = script_id;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
}

/* Full-screen cutscene setup: draw sprite, bail if fading, load BG tiles,
 * init chatbox, start fade, remap and run the appropriate e-text script.
 * Returns the original r4 unchanged (callers preserve it).
 * Output registers r0–r3 and flags are left by the final callee. */
static u32 play_cutscene_setup(SubMenu *battle_ptr, u32 r4_orig) {
    /* Draw the battle sprite if its visibility flag is set */
    call_draw_battle_sprite();

    /* Bail while a screen-fade transition is in progress */
    if (call_is_screen_fade_active())
        return r4_orig;

    /* Initialise the scene and mark state byte */
    call_init_cutscene_scene();
    battle_ptr->JumpOffset02 = 4;

    /* Clear BG struct, process tile data, load full-screen tiles */
    call_clear_bg_struct();
    call_process_tile_data(A_byte_8129158);
    call_load_fullscreen_bg();

    /* Initialise chatbox display (reads ambient r1, r4, r5) */
    call_init_chatbox();

    /* Start screen fade-out: speed 8, duration 0x10 */
    call_set_screen_fade_sub_81292D8(8, 0x10);

    /* Clear sub-state flag */
    battle_ptr->PaletteStep = 0;

    /* Compute base e-text script ID from selector byte */
    u32 script_id = 0x5A + (u32)battle_ptr->YesNoCursor;

    /* Query game-progress bitmask */
    u32 game_flags = call_get_progress_flags(script_id);

    /* Select script variant: bit 0 → 0x5A→0x5F, else bit 1 → 0x5B→0x60 */
    u32 r1_val;
    if (game_flags & 1) {
        r1_val = 1;
        if (script_id == 0x5A)
            script_id = 0x5F;
    } else {
        r1_val = 2;
        if ((game_flags & 2) && script_id == 0x5B)
            script_id = 0x60;
    }

    /* Run the selected script (callee sets r0, r1, flags) */
    call_run_script(script_id, r1_val);

    return r4_orig;
}

/* battle_initFullCutscene_81292D8(battle_ptr = r5, r4 = r4) -> r4 (preserved); r0-r3 + flags from callee */
Next battle_initFullCutscene_81292D8(void) {
    R4 = play_cutscene_setup(G(SubMenu, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battle_submenuInputUpdate_812933C ── */
#define JOYPAD_A_sub_812933C  1
#define JOYPAD_B_sub_812933C  2
#define MENU_SCRIPT_TABLE  dword_81293FC  /* word 0x5B5A → bytes [0]=0x5A, [1]=0x5B */

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active_sub_812933C(void) {
    GUEST_CALL(IsScreenFadeActive);
    return ZERO_FLAG();  /* Z set → fade active → skip input */
}

/* register form: calls menu_moveCursorUpDown_811FA22 outside this file, which has no typed C interface yet */
static u32 move_cursor(u32 pressed, u32 cursor) {
    R0 = pressed; R1 = 2; R2 = 1; R3 = cursor;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return R0;
}

/* register form: calls gameState_GetUnk74_8006DEC outside this file, which has no typed C interface yet */
static u32 get_game_flags(void) {
    GUEST_CALL(gameState_GetUnk74_8006DEC);
    return R0;
}

/* register form: calls chatbox_runScript_803FD9C_on_eTextScript201BA20 outside this file, which has no typed C interface yet */
static void run_chat_script(u32 script_id) {
    R0 = script_id;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
}

/* register form: calls IsButtonPressed outside this file, which has no typed C interface yet */
static bool is_pressed(u32 mask) {
    R0 = mask;
    GUEST_CALL(IsButtonPressed);
    return !ZERO_FLAG();
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_sub_812933C(u32 id) {
    R0 = id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls eStruct200BC30_setJumpOffset00 outside this file, which has no typed C interface yet */
static void set_jump_offset00(u32 val) {
    R0 = val;
    GUEST_CALL(eStruct200BC30_setJumpOffset00);
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void fade_screen(u32 kind, u32 speed) {
    R0 = kind; R1 = speed;
    GUEST_CALL(SetScreenFade);
}

/* register form: calls submenu_ConfirmExitAndFade_811FB64 outside this file, which has no typed C interface yet */
static void confirm_exit_fade(u32 flag) {
    R0 = flag;
    GUEST_CALL(submenu_ConfirmExitAndFade_811FB64);
}

/* register form: calls entity_runAllUpdateHandlers_80465BC outside this file, which has no typed C interface yet */
static void run_entity_updates_sub_812933C(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
}

/* register form: calls battle_updateEStructSprites_80465F8 outside this file, which has no typed C interface yet */
static void run_secondary_update(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
}

/* register form: calls submenu_positionOptionSprite outside this file, which has no typed C interface yet */
static void set_menu_tick(u32 ticks) {
    R0 = ticks;
    GUEST_CALL(submenu_positionOptionSprite);
}

/*
 * Battle-menu input handler: processes cursor movement and button presses
 * (A = confirm current option, B = exit submenu).  state_ptr is the menu
 * state block; toolkit_ptr gives access to the joypad.
 */
static void menu_input_update(SubMenu *state_ptr, Toolkit *toolkit_ptr) {
    if (!screen_fade_active_sub_812933C()) {
        u32 pressed = toolkit_ptr->JoypadPtr->Pressed;
        u32 cursor  = state_ptr->YesNoCursor;
        u32 new_cur = move_cursor(pressed, cursor);

        if (new_cur != cursor) {
            /* Cursor moved to a different option – show its dialogue */
            state_ptr->YesNoCursor = new_cur;
            u32 script = MENU_SCRIPT_TABLE[new_cur];
            u32 gs     = get_game_flags();
            if ((gs & 1) && script == 0x5A) script = 0x5F;
            if ((gs & 2) && script == 0x5B) script = 0x60;
            run_chat_script(script);
        } else if (is_pressed(JOYPAD_A_sub_812933C)) {
            /* Confirm the currently-highlighted option */
            play_sound_sub_812933C(SOUND_MENU_SELECT);
            if (state_ptr->YesNoCursor == 0) {
                /* "Exit" selected – reset state and fade out */
                set_jump_offset00(0);
                state_ptr->JumpOffset01 = 8;
                state_ptr->JumpOffset02 = 0;
                state_ptr->JumpOffset03 = 0;
                state_ptr->PaletteStep = 0;
                fade_screen(0xC, 0x10);
            } else {
                /* A submenu item – advance and fade */
                state_ptr->JumpOffset02 = 8;
                state_ptr->YesNoCursorCopy = 0;
                fade_screen(0xC, 0x10);
            }
        } else if (is_pressed(JOYPAD_B_sub_812933C)) {
            /* Cancel / back out of the menu */
            play_sound_sub_812933C(0x83);
            confirm_exit_fade(0x40);
            fade_screen(0xC, 0x10);
        }
    }

    /* Always tick entity and secondary updates, then advance menu timer */
    run_entity_updates_sub_812933C();
    run_secondary_update();
    set_menu_tick(0xD);
}

/* battle_submenuInputUpdate_812933C(r5 = menu state ptr, r10 = toolkit ptr) */
Next battle_submenuInputUpdate_812933C(void) {
    menu_input_update(G(SubMenu, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── scene_runFadePopTick_8129400 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_scene_runFadePopTick_8129400(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_resetEStructRecords_8046664_result;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result call_battle_resetEStructRecords_8046664(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result){ R2, R3, R4, R5, R6, R7 };
}

void clear_eStruct200BC30(void);
/* generated wrapper: clearStruct200BC30_803EBAC calls its typed function clear_eStruct200BC30 directly (C values, no guest registers) */
static inline void call_clearStruct200BC30_803EBAC(void) {
    clear_eStruct200BC30();
}

u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(u32 record) {
    spawn_emotion_records(record);
}

typedef struct { u32 r4; SubMenu *r5; u32 r6; } call_bg_LoadFullScreenTilesAndSetup_812AFB0_result;
/* register form: generated wrapper: bg_LoadFullScreenTilesAndSetup_812AFB0 has no typed C interface yet */
static inline call_bg_LoadFullScreenTilesAndSetup_812AFB0_result call_bg_LoadFullScreenTilesAndSetup_812AFB0(void) {
    GUEST_CALL(bg_LoadFullScreenTilesAndSetup_812AFB0);
    return (call_bg_LoadFullScreenTilesAndSetup_812AFB0_result){ R4, G(SubMenu, R5), R6 };
}

typedef struct { u32 r2, r5; } call_chatbox_8040818_result;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result call_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result){ R2, R5 };
}

typedef struct { SubMenu *r5; } call_SetScreenFade_result_scene_runFadePopTick_8129400;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_scene_runFadePopTick_8129400 call_SetScreenFade_scene_runFadePopTick_8129400(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_scene_runFadePopTick_8129400){ G(SubMenu, R5) };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_scene_runFadePopTick_8129400;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_scene_runFadePopTick_8129400 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_scene_runFadePopTick_8129400(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_scene_runFadePopTick_8129400){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result call_battle_updateEStructSprites_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_submenu_positionOptionSprite_result;
/* register form: generated wrapper: submenu_positionOptionSprite has no typed C interface yet */
static inline call_submenu_positionOptionSprite_result call_submenu_positionOptionSprite(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(submenu_positionOptionSprite);
    return (call_submenu_positionOptionSprite_result){ R5 };
}

/* Pop-up fade scene record offsets and constants (scene_runFadePopTick_8129400). */
#define FADE_STEP_OFFSET    0xD              /* record byte: index into POP_SCRIPT_TABLE */
#define FADE_PHASE_OFFSET   0x2              /* record byte: fade phase */
#define FADE_PHASE_SETUP    0xC              /* phase written when a fade-pop begins */
#define FADE_TARGET         0x8              /* SetScreenFade arguments */
#define FADE_TIME           0x10
#define SCENE_SPAWN_TABLE   A_byte_8129168   /* entity spawn table for this scene */
#define POP_SCRIPT_TABLE    dword_8129450  /* step index -> chatbox script id */
#define OPTION_SPRITE_SLOT  0xD              /* argument to submenu_positionOptionSprite */

/* Scene tick for the pop-up fade. While a screen fade is running, reset the scene
 * record and set up the fade-pop scene, then play the pop-up script for the current
 * step. Every tick, update the entities and position the option sprite.
 * `record` is the scene record pointer the original keeps in r5. */
static void run_fade_pop_tick(SubMenu *record) {
    if (!call_IsScreenFadeActive_scene_runFadePopTick_8129400()) {
        /* A fade is running: reset the record and set up the fade-pop scene. */
        record = G(SubMenu, call_battle_resetEStructRecords_8046664().r5);
        record->YesNoCursor = 0;
        record->JumpOffset02 = FADE_PHASE_SETUP;
        call_clearStruct200BC30_803EBAC();
        call_battle_spawnEStructRecordsFromTable_80465A0(SCENE_SPAWN_TABLE);

        call_bg_LoadFullScreenTilesAndSetup_812AFB0_result bg =
            call_bg_LoadFullScreenTilesAndSetup_812AFB0();
        u32 r4 = bg.r4;          /* r4 survives the chatbox and fade calls below */
        record = bg.r5;
        record = G(SubMenu, call_chatbox_8040818().r5);
        record = call_SetScreenFade_scene_runFadePopTick_8129400(FADE_TARGET, FADE_TIME).r5;

        /* Play the pop-up script that the record's step selects. */
        {
            u32 scriptStep = record->YesNoCursor;
            u32 popScriptId = POP_SCRIPT_TABLE[scriptStep];
            call_chatbox_runScript_803FD9C_on_eTextScript201BA20_scene_runFadePopTick_8129400(popScriptId, r4, (u32)(uintptr_t)record);
        }
    }

    /* Every tick: run the entity updates and place the option sprite. */
    call_entity_runAllUpdateHandlers_80465BC();
    call_battle_updateEStructSprites_80465F8_result sprites =
        call_battle_updateEStructSprites_80465F8();
    call_submenu_positionOptionSprite(OPTION_SPRITE_SLOT,
                                      sprites.r4, sprites.r5, sprites.r6);
}

/* scene_runFadePopTick_8129400: r5 = scene record. The outputs (r5, r8-r12) are
 * left behind by the callees' wrappers, so the adapter writes nothing. */
Next scene_runFadePopTick_8129400(void) {
    run_fade_pop_tick(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── menu_yesNoPromptUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_menu_yesNoPromptUpdate(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorLeftRight_811FA0C_result_menu_yesNoPromptUpdate;
/* register form: generated wrapper: menu_moveCursorLeftRight_811FA0C has no typed C interface yet */
static inline call_menu_moveCursorLeftRight_811FA0C_result_menu_yesNoPromptUpdate call_menu_moveCursorLeftRight_811FA0C_menu_yesNoPromptUpdate(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorLeftRight_811FA0C);
    return (call_menu_moveCursorLeftRight_811FA0C_result_menu_yesNoPromptUpdate){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result_menu_yesNoPromptUpdate;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result_menu_yesNoPromptUpdate call_menu_moveCursorUpDown_811FA22_menu_yesNoPromptUpdate(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result_menu_yesNoPromptUpdate){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_menu_yesNoPromptUpdate;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_menu_yesNoPromptUpdate call_chatbox_runScript_803FD9C_on_eTextScript201BA20_menu_yesNoPromptUpdate(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_menu_yesNoPromptUpdate){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_menu_yesNoPromptUpdate(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

typedef struct { u32 r2, r3, r4; Rec_yesNo_handleButtons_menu *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_menu_yesNoPromptUpdate;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_menu_yesNoPromptUpdate call_PlaySoundEffect_menu_yesNoPromptUpdate(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_menu_yesNoPromptUpdate){ R2, R3, R4, G(Rec_yesNo_handleButtons_menu, R5), R6, R7, R10 };
}

typedef struct { u32 r2, r3, r5; bool v; } call_SetScreenFade_result_menu_yesNoPromptUpdate;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_menu_yesNoPromptUpdate call_SetScreenFade_menu_yesNoPromptUpdate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_menu_yesNoPromptUpdate){ R2, R3, R5, OVERFLOW_FLAG() };
}

void zero_fill_keep_byte(void);
/* generated wrapper: zeroFill_813D960 calls its typed function zero_fill_keep_byte directly (C values, no guest registers) */
static inline void call_zeroFill_813D960_menu_yesNoPromptUpdate(void) {
    zero_fill_keep_byte();
}

void eStruct200BC30_store_jump_offset00(u8 offset);
/* generated wrapper: eStruct200BC30_setJumpOffset00 calls its typed function eStruct200BC30_store_jump_offset00 directly (C values, no guest registers) */
static inline void call_eStruct200BC30_setJumpOffset00(u32 offset) {
    eStruct200BC30_store_jump_offset00((u8)offset);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_menu_yesNoPromptUpdate;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_menu_yesNoPromptUpdate call_entity_runAllUpdateHandlers_80465BC_menu_yesNoPromptUpdate(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_menu_yesNoPromptUpdate){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_menu_yesNoPromptUpdate;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_menu_yesNoPromptUpdate call_battle_updateEStructSprites_80465F8_menu_yesNoPromptUpdate(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_menu_yesNoPromptUpdate){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_submenu_positionOptionSpriteByIndex_result;
/* register form: generated wrapper: submenu_positionOptionSpriteByIndex has no typed C interface yet */
static inline call_submenu_positionOptionSpriteByIndex_result call_submenu_positionOptionSpriteByIndex(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(submenu_positionOptionSpriteByIndex);
    return (call_submenu_positionOptionSpriteByIndex_result){ R5 };
}

/* Yes/no prompt state block offsets (menu_yesNoPromptUpdate). */
#define YESNO_PHASE        0x1   /* set to 8 when a yes/no choice closes the prompt */
#define YESNO_STATE        0x2   /* 0x14 after confirm, 0x18 after cancel, 0 when closing yes/no */
#define YESNO_FLAG         0x3   /* cleared when a yes/no choice closes the prompt */
#define YESNO_CURSOR       0xD   /* selected option; 2 = list navigation mode */
#define YESNO_CURSOR_COPY  0x21  /* copy of the selected option, restored when the index wraps to 0 */

/* Current joypad state: buttons pressed this frame. */
static u32 yesNo_pressedButtons(Toolkit *toolkit) {
    return toolkit->JoypadPtr->Pressed;
}

/* A confirms the selection, B cancels. Either one closes the prompt with a fade. */
static void yesNo_handleButtons(u32 r2) {
    call_PlaySoundEffect_result_menu_yesNoPromptUpdate sound;
    Rec_yesNo_handleButtons_menu *menu;
    u32 cursor;
    u32 jumpOffset;

    if (!call_IsButtonPressed_menu_yesNoPromptUpdate(JOYPAD_A)) {
        sound = call_PlaySoundEffect_menu_yesNoPromptUpdate(SOUND_MENU_SELECT, r2);
        menu = sound.r5;
        cursor = menu->unk_0D;
        if (cursor <= 1) {
            /* Yes/No: reset the state bytes and hand off to the jump offset. */
            call_zeroFill_813D960_menu_yesNoPromptUpdate();
            jumpOffset = (menu->unk_0D != 0) ? 8 : 4;
            call_eStruct200BC30_setJumpOffset00(jumpOffset);
            menu->unk_01 = 8;
            menu->unk_02 = 0;
            menu->unk_03 = 0;
        } else {
            menu->unk_02 = 0x14;
        }
        call_SetScreenFade_menu_yesNoPromptUpdate(0xC, 0x10);
        return;
    }

    if (call_IsButtonPressed_menu_yesNoPromptUpdate(JOYPAD_B)) {
        return;
    }
    sound = call_PlaySoundEffect_menu_yesNoPromptUpdate(SOUND_EXIT_SUBMENU, r2);
    menu = sound.r5;
    menu->unk_02 = 0x18;
    call_SetScreenFade_menu_yesNoPromptUpdate(0xC, 0x10);
}

/* Up/down list navigation. An unchanged selection falls through to the buttons. */
static void yesNo_updownOrButtons(Toolkit *toolkit, SubMenu *menu, u32 r6, u32 r7) {
    u32 rowIndex;
    call_menu_moveCursorUpDown_811FA22_result_menu_yesNoPromptUpdate ud;
    u32 index;

    rowIndex = menu->YesNoCursor >> 1;
    ud = call_menu_moveCursorUpDown_811FA22_menu_yesNoPromptUpdate(yesNo_pressedButtons(toolkit), 2, 1,
                                            rowIndex, rowIndex, (u32)(uintptr_t)menu, r6, r7);
    menu = G(SubMenu, ud.r5);

    if (ud.r4 == ud.r0) {
        yesNo_handleButtons(ud.r2);
        return;
    }

    index = ud.r0 << 1;
    menu->YesNoCursor = index;
    if (index == 0) {
        /* Index 0 restores the saved copy of the selection. */
        menu->YesNoCursor = menu->YesNoCursorCopy;
    }
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_menu_yesNoPromptUpdate(dword_8129528[index], ud.r4, (u32)(uintptr_t)menu);
}

/* One frame of the yes/no prompt. */
static void yesNoPrompt_update(Toolkit *toolkit, SubMenu *menu, u32 r6, u32 r7) {
    bool moved = false;
    u32 cursor;
    call_menu_moveCursorLeftRight_811FA0C_result_menu_yesNoPromptUpdate lr;
    call_battle_updateEStructSprites_80465F8_result_menu_yesNoPromptUpdate sprites;

    if (!call_IsScreenFadeActive_menu_yesNoPromptUpdate()) {
        /* Cursor 2 is list mode, which skips the left/right step. */
        if (menu->YesNoCursor != 2) {
            cursor = menu->YesNoCursor;
            lr = call_menu_moveCursorLeftRight_811FA0C_menu_yesNoPromptUpdate(yesNo_pressedButtons(toolkit), 2, 1,
                                                       cursor, cursor, (u32)(uintptr_t)menu, r6, r7);
            menu = G(SubMenu, lr.r5);
            r6 = lr.r6;
            r7 = lr.r7;
            if (lr.r4 != lr.r0) {
                menu->YesNoCursor = lr.r0;
                menu->YesNoCursorCopy = lr.r0;
                moved = true;
            }
        }
        if (!moved) {
            yesNo_updownOrButtons(toolkit, menu, r6, r7);
        }
    }

    call_entity_runAllUpdateHandlers_80465BC_menu_yesNoPromptUpdate();
    sprites = call_battle_updateEStructSprites_80465F8_menu_yesNoPromptUpdate();
    call_submenu_positionOptionSpriteByIndex(0xD, sprites.r4, sprites.r5, sprites.r6);
}

Next menu_yesNoPromptUpdate(void) {
    yesNoPrompt_update(G(Toolkit, R10), G(SubMenu, R5), R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_updateEntitiesAndStartFadeOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_battle_updateEntitiesAndStartFadeOut;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_updateEntitiesAndStartFadeOut call_entity_runAllUpdateHandlers_80465BC_battle_updateEntitiesAndStartFadeOut(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_updateEntitiesAndStartFadeOut){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_battle_updateEntitiesAndStartFadeOut;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_updateEntitiesAndStartFadeOut call_battle_updateEStructSprites_80465F8_battle_updateEntitiesAndStartFadeOut(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_updateEntitiesAndStartFadeOut){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_updateEntitiesAndStartFadeOut(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_battle_updateEntitiesAndStartFadeOut;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_updateEntitiesAndStartFadeOut call_SetScreenFade_battle_updateEntitiesAndStartFadeOut(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_updateEntitiesAndStartFadeOut){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

static void update_entities_and_start_fade_out(u32 battleState) {
    call_entity_runAllUpdateHandlers_80465BC_battle_updateEntitiesAndStartFadeOut();
    call_battle_updateEStructSprites_80465F8_battle_updateEntitiesAndStartFadeOut();

    if (call_IsScreenFadeActive_battle_updateEntitiesAndStartFadeOut())
        return;

    /* Advance the battle state and start the fade-out. */
    ST8(battleState + 2, 0x0C);
    call_SetScreenFade_battle_updateEntitiesAndStartFadeOut(8, 0x10);
}

Next battle_updateEntitiesAndStartFadeOut(void) {
    update_entities_and_start_fade_out(R5);
    RETURN_TO_CALLER();
}

/* ── battle_endBattleSave ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch_2, scratch_3, scratch_4, scratch_5, scratch_6, scratch_7, scratch_8, scratch_9, toolkit, scratch_11, scratch_12; } call_entity_runAllUpdateHandlers_80465BC_result_battle_endBattleSave;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_endBattleSave call_entity_runAllUpdateHandlers_80465BC_battle_endBattleSave(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_endBattleSave){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 scratch_2, scratch_4, scratch_5, scratch_6, scratch_7, scratch_8, scratch_9, toolkit, scratch_11, scratch_12; } call_battle_updateEStructSprites_80465F8_result_battle_endBattleSave;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_endBattleSave call_battle_updateEStructSprites_80465F8_battle_endBattleSave(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_endBattleSave){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_endBattleSave(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_battle_endBattleSave(void) {
    hide_chatbox_visible(&eToolkit);
}

typedef struct { u32 result, scratch_1, scratch_2, scratch_3, scratch_4, scratch_5, scratch_6, scratch_7; bool z, n, c, v; } call_initSaveStateBlock_8048F9C_result_battle_endBattleSave;
/* register form: generated wrapper: initSaveStateBlock_8048F9C has no typed C interface yet */
static inline call_initSaveStateBlock_8048F9C_result_battle_endBattleSave call_initSaveStateBlock_8048F9C_battle_endBattleSave(u32 save_arg) {
    R0 = save_arg;
    GUEST_CALL(initSaveStateBlock_8048F9C);
    return (call_initSaveStateBlock_8048F9C_result_battle_endBattleSave){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BATTLE_STATE_PHASE_END_BATTLE_SAVE = 8 /* phase that hands off to the extra-save flow */
};

/* Run one more frame of battle entity and sprite updates at the end of a battle.
 * While IsScreenFadeActive reports a non-zero result (Z clear), also run the
 * chatbox, set the battle state phase to the extra-save phase and initialise
 * save state block 1. */
static void end_battle_save(BattleState *battle_state) {
    call_entity_runAllUpdateHandlers_80465BC_battle_endBattleSave();
    call_battle_updateEStructSprites_80465F8_battle_endBattleSave();

    if (call_IsScreenFadeActive_battle_endBattleSave())
        return;

    call_chatbox_8040818_battle_endBattleSave();
    battle_state->StatePhase = BATTLE_STATE_PHASE_END_BATTLE_SAVE;
    call_initSaveStateBlock_8048F9C_battle_endBattleSave(1);
}

/* battle_endBattleSave(battle state block, toolkit) */
Next battle_endBattleSave(void) {
    end_battle_save(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_frameUpdateAndStopRfuAfterFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; Rec_entity_runAllUpdateHandlers_80465BC_result_battle_frameUpdateAndStopRfuAfterFade_r5 *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_battle_frameUpdateAndStopRfuAfterFade;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_frameUpdateAndStopRfuAfterFade call_entity_runAllUpdateHandlers_80465BC_battle_frameUpdateAndStopRfuAfterFade(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_frameUpdateAndStopRfuAfterFade){ R2, R3, R4, G(Rec_entity_runAllUpdateHandlers_80465BC_result_battle_frameUpdateAndStopRfuAfterFade_r5, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_battle_frameUpdateAndStopRfuAfterFade;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_frameUpdateAndStopRfuAfterFade call_battle_updateEStructSprites_80465F8_battle_frameUpdateAndStopRfuAfterFade(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_frameUpdateAndStopRfuAfterFade){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_battle_frameUpdateAndStopRfuAfterFade;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_frameUpdateAndStopRfuAfterFade call_IsScreenFadeActive_battle_frameUpdateAndStopRfuAfterFade(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_frameUpdateAndStopRfuAfterFade){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_battle_frameUpdateAndStopRfuAfterFade;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_battle_frameUpdateAndStopRfuAfterFade call_eStruct200BC30_getJumpOffset00_battle_frameUpdateAndStopRfuAfterFade(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_battle_frameUpdateAndStopRfuAfterFade){ R0, R1 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result call_rfu_REQ_stopMode(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_rfu_waitREQComplete_result;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result call_rfu_waitREQComplete(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Exit flags, encoded so the adapter can set them without branching:
 * ADDS addA, addB gives C and V, then nzValue gives N and Z. */
typedef struct { u32 addA, addB, nzValue; } battle_exitFlags;

static battle_exitFlags battle_encodeExitFlags(bool z, bool n, bool c, bool v) {
    battle_exitFlags flags = { 0, 0, 1 };

    if (c && v) {
        flags.addA = 0x80000000;
        flags.addB = 0x80000000;
    } else if (c) {
        flags.addA = 0xFFFFFFFF;
        flags.addB = 1;
    } else if (v) {
        flags.addA = 0x7FFFFFFF;
        flags.addB = 1;
    }

    if (z)
        flags.nzValue = 0;
    else if (n)
        flags.nzValue = 0x80000000;

    return flags;
}

/* battle_frameUpdateAndStopRfuAfterFade (0812956C):
 * Runs the per-frame entity and sprite updates. Once the screen fade has
 * finished, clears the fade-pending byte and sets the flag at +0xD. If the
 * jump offset is non-zero, stops RFU mode and waits for the request to finish.
 *
 * Returns the flags the original leaves on the path taken. */
static battle_exitFlags battle_stopRfuAfterFade(void) {
    call_entity_runAllUpdateHandlers_80465BC_result_battle_frameUpdateAndStopRfuAfterFade updates =
        call_entity_runAllUpdateHandlers_80465BC_battle_frameUpdateAndStopRfuAfterFade();
    call_battle_updateEStructSprites_80465F8_result_battle_frameUpdateAndStopRfuAfterFade sprites =
        call_battle_updateEStructSprites_80465F8_battle_frameUpdateAndStopRfuAfterFade();

    /* The fade is still running (Z set), so there is nothing to finish. */
    call_IsScreenFadeActive_result_battle_frameUpdateAndStopRfuAfterFade fade = call_IsScreenFadeActive_battle_frameUpdateAndStopRfuAfterFade();
    if (fade.z)
        return battle_encodeExitFlags(fade.z, fade.n, fade.c, fade.v);

    /* updates.r5 is the battle-state record pointer. */
    updates.r5->unk_02 = 0;
    updates.r5->unk_0D = 1;

    /* Only stop RFU if the jump offset is non-zero. */
    call_eStruct200BC30_getJumpOffset00_result_battle_frameUpdateAndStopRfuAfterFade jump = call_eStruct200BC30_getJumpOffset00_battle_frameUpdateAndStopRfuAfterFade();
    if (jump.r0 == 0)
        return battle_encodeExitFlags(true, false, true, false); /* cmp r0, #0 with r0 = 0 */

    call_rfu_REQ_stopMode(sprites.r6, sprites.r7, sprites.r8,
                          sprites.r9, sprites.r11, sprites.r12);
    call_rfu_waitREQComplete_result wait = call_rfu_waitREQComplete();
    return battle_encodeExitFlags(wait.z, wait.n, wait.c, wait.v);
}

Next battle_frameUpdateAndStopRfuAfterFade(void) {
    battle_exitFlags flags = battle_stopRfuAfterFade();
    SET_FLAGS_ADD(flags.addA, flags.addB);
    SET_FLAGS_NZ(flags.nzValue);
    RETURN_TO_CALLER();
}

/* ── menu_screens3Dispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_drawIfFlagSet_812B504_result_menu_screens3Dispatch;
/* register form: generated wrapper: sprite_drawIfFlagSet_812B504 has no typed C interface yet */
static inline call_sprite_drawIfFlagSet_812B504_result_menu_screens3Dispatch call_sprite_drawIfFlagSet_812B504_menu_screens3Dispatch(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_drawIfFlagSet_812B504);
    return (call_sprite_drawIfFlagSet_812B504_result_menu_screens3Dispatch){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Menu screen 3 dispatch. If the menu object's byte at +2 is nonzero, draw the
 * sprite first. Then run the screen routine that the same byte selects from the
 * jump table at A_off_81295B4. The table is indexed by raw byte offset, as in the
 * original. */

/* Calls a guest routine by address (the original's `mov lr, pc; bx rN`). */
static void call_screen_routine(u32 routine) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(routine);
}

static void menu_screens3_run(SubMenu *menu) {
    u32 screen_index;

    /* The sprite routine may change r5, so take the updated pointer from its result. */
    if (menu->JumpOffset02 != 0)
        menu = G(SubMenu, call_sprite_drawIfFlagSet_812B504_menu_screens3Dispatch((u32)(uintptr_t)menu).r5);

    screen_index = menu->JumpOffset02;
    call_screen_routine(off_81295B4[screen_index / sizeof(*off_81295B4)]);
}

Next menu_screens3Dispatch(void) {
    menu_screens3_run(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── menu_runScreens3Step_81295D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_menu_runScreens3Step_81295D8;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_menu_runScreens3Step_81295D8 call_entity_runAllUpdateHandlers_80465BC_menu_runScreens3Step_81295D8(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_menu_runScreens3Step_81295D8){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_menu_runScreens3Step_81295D8;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_menu_runScreens3Step_81295D8 call_battle_updateEStructSprites_80465F8_menu_runScreens3Step_81295D8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_menu_runScreens3Step_81295D8){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_menu_runScreens3Step_81295D8;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_menu_runScreens3Step_81295D8 call_IsScreenFadeActive_menu_runScreens3Step_81295D8(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_menu_runScreens3Step_81295D8){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_menu_runScreens3Step_81295D8;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_menu_runScreens3Step_81295D8 call_eStruct200BC30_getJumpOffset00_menu_runScreens3Step_81295D8(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_menu_runScreens3Step_81295D8){ R0, R1 };
}

u32 load_status_byte(void);
/* generated wrapper: chatbox_readStateFlagByte_8049D42 calls its typed function load_status_byte directly (C values, no guest registers) */
static inline bool call_sub_8049D42(void) {
    u32 result = load_status_byte();
    return result == 0;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_initSaveStateBlock_8048F9C_result;
/* register form: generated wrapper: initSaveStateBlock_8048F9C has no typed C interface yet */
static inline call_initSaveStateBlock_8048F9C_result call_initSaveStateBlock_8048F9C(u32 r0) {
    R0 = r0;
    GUEST_CALL(initSaveStateBlock_8048F9C);
    return (call_initSaveStateBlock_8048F9C_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_screens3_loadBackgroundTiles_result;
/* register form: generated wrapper: screens3_loadBackgroundTiles has no typed C interface yet */
static inline call_screens3_loadBackgroundTiles_result call_screens3_loadBackgroundTiles(void) {
    GUEST_CALL(screens3_loadBackgroundTiles);
    return (call_screens3_loadBackgroundTiles_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6; } call_loadEntryPairTable_812B1DC_result;
/* register form: generated wrapper: loadEntryPairTable_812B1DC has no typed C interface yet */
static inline call_loadEntryPairTable_812B1DC_result call_loadEntryPairTable_812B1DC(u32 r0) {
    R0 = r0;
    GUEST_CALL(loadEntryPairTable_812B1DC);
    return (call_loadEntryPairTable_812B1DC_result){ R4, R5, R6 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_812B2C4_result;
/* register form: generated wrapper: sub_812B2C4 has no typed C interface yet */
static inline call_sub_812B2C4_result call_sub_812B2C4(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_812B2C4);
    return (call_sub_812B2C4_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_loadEntityJumpOffset00Gfx_812B530_result;
/* register form: generated wrapper: loadEntityJumpOffset00Gfx_812B530 has no typed C interface yet */
static inline call_loadEntityJumpOffset00Gfx_812B530_result call_loadEntityJumpOffset00Gfx_812B530(u32 r5) {
    R5 = r5;
    GUEST_CALL(loadEntityJumpOffset00Gfx_812B530);
    return (call_loadEntityJumpOffset00Gfx_812B530_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_menu_runScreens3Step_81295D8;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_menu_runScreens3Step_81295D8 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_menu_runScreens3Step_81295D8(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_menu_runScreens3Step_81295D8){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_menu_runScreens3Step_81295D8;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_menu_runScreens3Step_81295D8 call_SetScreenFade_menu_runScreens3Step_81295D8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_menu_runScreens3Step_81295D8){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* menu_runScreens3Step_81295D8: 081295D8-08129658 THUMB, bn6f asm33.s:13006
 *
 * Per-frame step of the screen-3 menu. Runs the update handlers, then waits for
 * the screen fade. Once the fade is over it either finishes the step (clearing or
 * setting bit 2 of the object's flags) or sets up the screen and starts a new fade.
 *
 * Returns the object pointer (r5) as the original leaves it. */

/* Set up the screen's tiles and entry tables, then start a fade-in. Returns the
 * object pointer (r5) as the last callee left it. */
static u32 loadScreensAndStartFade(void) {
    call_screens3_loadBackgroundTiles();

    call_loadEntryPairTable_812B1DC_result pair =
        call_loadEntryPairTable_812B1DC(A_byte_812913C);
    call_sub_812B2C4_result layout =
        call_sub_812B2C4(0x0E, pair.r4, pair.r5, pair.r6);

    SubMenu *obj = G(SubMenu, layout.r5);
    obj->JumpOffset02 = 4;
    obj->JumpOffset03 = 0;

    call_loadEntityJumpOffset00Gfx_812B530_result gfx =
        call_loadEntityJumpOffset00Gfx_812B530((u32)(uintptr_t)obj);
    obj = G(SubMenu, gfx.r5);

    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_menu_runScreens3Step_81295D8 script =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_menu_runScreens3Step_81295D8(1, gfx.r4, (u32)(uintptr_t)obj);
    obj = G(SubMenu, script.r5);

    call_chatbox_set_eFlags2009F38(0x40);

    call_SetScreenFade_result_menu_runScreens3Step_81295D8 fade = call_SetScreenFade_menu_runScreens3Step_81295D8(8, 0x10);
    return fade.r5;
}

static u32 menu_runScreens3Step(void) {
    /* Both update handlers hand back the object pointer in r5. */
    u32 obj = call_entity_runAllUpdateHandlers_80465BC_menu_runScreens3Step_81295D8().r5;
    obj = call_battle_updateEStructSprites_80465F8_menu_runScreens3Step_81295D8().r5;

    /* Nothing to do while the fade is idle. */
    if (call_IsScreenFadeActive_menu_runScreens3Step_81295D8().z)
        return obj;

    /* Start the screen setup unless a jump offset is pending and the
     * sub-state check passes. */
    s32 jumpOffset = call_eStruct200BC30_getJumpOffset00_menu_runScreens3Step_81295D8().r0;
    if (jumpOffset <= 0)
        return loadScreensAndStartFade();
    if (!call_sub_8049D42())
        return loadScreensAndStartFade();

    u8 *flagsAddr = G(u8, obj + 0x1B);
    if (*flagsAddr & 0x04) {
        /* Flag bit 2 set: clear it and mark the step as finished. */
        *flagsAddr = *flagsAddr & ~0x04u;
        ST8(obj + 1, 4);
        ST8(obj + 2, 0);
        return obj;
    }

    /* Flag bit 2 clear: prepare the save-state block, then set the bit. */
    obj = call_initSaveStateBlock_8048F9C(1).r5;
    ST8(obj + 0x1B, LD8(obj + 0x1B) | 0x04);
    return obj;
}

/* Thin adapter for the game's entry point. */
Next menu_runScreens3Step_81295D8(void) {
    R5 = menu_runScreens3Step();
    RETURN_TO_CALLER();
}

/* ── battle_dispatchAiSubState_8129658 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_runFrameUpdate_result;
/* register form: generated wrapper: battle_runFrameUpdate has no typed C interface yet */
static inline call_battle_runFrameUpdate_result call_battle_runFrameUpdate(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runFrameUpdate);
    return (call_battle_runFrameUpdate_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the state handler call: the handler may change r4-r6, and the
 * battle_runFrameUpdate call must see those values. */
typedef struct {
    u32 r4, r5, r6;
} HandlerRegs_sub_8129658;

/* Calls a state handler through its address. The handler's address goes in r0
 * (as the bx target), and it may change r4-r6, so those values are returned. */
/* register form: the handler is a guest code address and its effect on r4-r6
 * is only visible in the guest registers after the call. */
static HandlerRegs_sub_8129658 call_state_handler(u32 handler) {
    GUEST_CALL_ADDR(handler);
    return (HandlerRegs_sub_8129658){ R4, R5, R6 };
}

/* Runs the handler for the object's current state, then the frame update with r0 = 0xE.
 * The state index is a byte at object+3, added unscaled to the table base. */
static void run_battle_state(SubMenu *object) {
    u32 handler = off_8129670[(object->JumpOffset03) / sizeof(*off_8129670)];
    HandlerRegs_sub_8129658 after = call_state_handler(handler);
    call_battle_runFrameUpdate(0xE, after.r4, after.r5, after.r6);
}

/* battle_dispatchAiSubState_8129658: runs the current state's handler, then the frame update.
 * r5 is the battle object. The callee wrappers leave the output registers set. */
Next battle_dispatchAiSubState_8129658(void) {
    run_battle_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_waitFadeThenAdvance_812968C ── */
/* Chatbox flag bit cleared once the screen fade has finished, and the sub-state the chatbox advances to. */
enum {
    CHATBOX_FLAG_FADE_WAIT = 0x40,
    CHATBOX_SUBSTATE_AFTER_FADE = 4,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_812968C(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38(u32 mask) {
    clear_eflags_bits(mask);
}

/* Clears the chatbox fade-wait flag and moves the chatbox to its advance sub-state
 * when no screen fade is in progress. Z set from IsScreenFadeActive means the
 * fade is still running, so nothing is done. */
static void clear_chatbox_after_fade(Chatbox *chatbox) {
    if (call_IsScreenFadeActive_sub_812968C())
        return;
    call_chatbox_clear_eFlags2009F38(CHATBOX_FLAG_FADE_WAIT);
    chatbox->SubState = CHATBOX_SUBSTATE_AFTER_FADE;
}

/* chatbox_waitFadeThenAdvance_812968C(chatbox = R5) -> none */
Next chatbox_waitFadeThenAdvance_812968C(void) {
    clear_chatbox_after_fade(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── sub_81296A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py).
 * chatbox_mask_eFlags2009F38 and SetScreenFade have no typed C interface yet,
 * so their register-form wrappers stay. */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 scriptResult, scriptAux, context, object, auxA, auxB; bool carry, overflow; } call_sub_812B3FC_result_sub_81296A0;
/* register form: generated wrapper: chatbox_runTableScriptFromObj_812B3FC has no typed C interface yet */
static inline call_sub_812B3FC_result_sub_81296A0 call_sub_812B3FC_sub_81296A0(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runTableScriptFromObj_812B3FC);
    return (call_sub_812B3FC_result_sub_81296A0){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 fadeSlot, fadeParam, tableValue, scratch, lastValue; bool z, n, c, v; } call_SetScreenFade_result_sub_81296A0;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_81296A0 call_SetScreenFade_sub_81296A0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_81296A0){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox mask flags tested by sub_81296A0 (game-side meanings not yet identified). */
#define CHATBOX_FLAG_MODE_A   0x08
#define CHATBOX_FLAG_MODE_B   0x20
#define CHATBOX_FLAG_EXTRA    0x110

/* Screen fade parameters used when the second flag check passes. */
#define SCREEN_FADE_ARG_A     0x0C
#define SCREEN_FADE_ARG_B     0x10

/* Pick a chatbox mode from the flag checks. The first set flag decides the
 * path: MODE_A is written to SubState and the sub-update runs; otherwise,
 * if MODE_B and EXTRA are both set, MODE_B is written to CurrLine and the
 * screen fades. Returns the context value, which the sub-update may hand
 * back as its own result. chatbox_addr is the guest address of the chatbox,
 * passed on to the sub-update; chatbox is the same object for field access. */
static u32 update_chatbox_mode(u32 context, u32 chatbox_addr, Chatbox *chatbox) {
    if (!call_chatbox_mask_eFlags2009F38(CHATBOX_FLAG_MODE_A)) {
        chatbox->SubState = CHATBOX_FLAG_MODE_A;
        return call_sub_812B3FC_sub_81296A0(context, chatbox_addr).context;
    }
    if (call_chatbox_mask_eFlags2009F38(CHATBOX_FLAG_MODE_B))
        return context;
    if (call_chatbox_mask_eFlags2009F38(CHATBOX_FLAG_EXTRA))
        return context;
    chatbox->CurrLine = CHATBOX_FLAG_MODE_B;
    call_SetScreenFade_sub_81296A0(SCREEN_FADE_ARG_A, SCREEN_FADE_ARG_B);
    return context;
}

/* sub_81296A0: chatbox phase-4 tick. Thin adapter. */
Next sub_81296A0(void) {
    R4 = update_chatbox_mode(R4, R5, G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── menu_submenuHandleCursorAndButtons_81296D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result_sub_81296D8;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result_sub_81296D8 call_menu_moveCursorUpDown_811FA22_sub_81296D8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result_sub_81296D8){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r5, r6, r7; bool c, v; } call_sub_812B3FC_result;
/* register form: generated wrapper: chatbox_runTableScriptFromObj_812B3FC has no typed C interface yet */
static inline call_sub_812B3FC_result call_sub_812B3FC(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runTableScriptFromObj_812B3FC);
    return (call_sub_812B3FC_result){ R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_81296D8(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_81296D8;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_81296D8 call_PlaySoundEffect_sub_81296D8(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_81296D8){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Handle cursor movement and A/B button presses on a menu sub-page.
 * menu: sub-page descriptor, toolkit: global toolkit pointer. */
static void submenu_cursor_and_buttons(SubMenu *menu, u32 r6, u32 r7, Toolkit *toolkit) {
    Joypad *joypad = toolkit->JoypadPtr;
    u32 pressed = joypad->Pressed;
    u32 cursor = menu->PaletteStep;

    call_menu_moveCursorUpDown_811FA22_result_sub_81296D8 mv =
        call_menu_moveCursorUpDown_811FA22_sub_81296D8(pressed, 3, 1,
                                           cursor, cursor, (uintptr_t)menu, r6, r7);

    if (mv.r0 != cursor) {
        /* Cursor moved: commit new index and redraw the list. */
        menu->PaletteStep = mv.r0;
        call_sub_812B3FC(cursor, (uintptr_t)menu);
        return;
    }

    /* Cursor stayed – check A button to confirm selection. */
    if (!call_IsButtonPressed_sub_81296D8(JOYPAD_A)) {
        call_PlaySoundEffect_sub_81296D8(SOUND_MENU_SELECT, mv.r2);
        menu->JumpOffset03 = 0xC;
        menu->MenuFlags = menu->MenuFlags | 1;
        menu->Unk_1c = 0;
        menu->NextIndex = 0;
    } else if (!call_IsButtonPressed_sub_81296D8(JOYPAD_B)) {
        /* B: exit sub-menu with fade-out. */
        call_PlaySoundEffect_sub_81296D8(SOUND_EXIT_SUBMENU, mv.r2);
        menu->JumpOffset03 = 0x18;
        call_SetScreenFade(0xC, 0x10);
    }
    /* Neither A nor B: nothing to do. */
}

/* menu_submenuHandleCursorAndButtons_81296D8(r5=menu, r6, r7, r10=toolkit) -> r4 r5 r6 r10; r4 r6 r7 r10 preserved */
Next menu_submenuHandleCursorAndButtons_81296D8(void) {
    u32 saved_r4 = R4;
    submenu_cursor_and_buttons(G(SubMenu, R5), R6, R7, G(Toolkit, R10));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_object_advanceState3_8129738 ── */
/* Chip-select entry slots that battleObject_advanceChipAnimFrames_812B318 walks. */
#define CHIP_SELECT_ENTRY_SLOTS 3
/* Battle object state entered once its chip animation has finished. */
#define BATTLE_OBJECT_STATE_ANIM_DONE 3

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 still_running;      /* nonzero while the chip animation is still playing */
    u32 callee_temp1;
    u32 callee_temp2;
    u32 callee_temp3;
    u32 callee_temp4;
    u32 battle_object;
    u32 callee_temp6;
    u32 callee_temp7;
} call_battleObject_advanceChipAnimFrames_812B318_result;
/* register form: generated wrapper: battleObject_advanceChipAnimFrames_812B318 has no typed C interface yet */
static inline call_battleObject_advanceChipAnimFrames_812B318_result call_battleObject_advanceChipAnimFrames_812B318(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_advanceChipAnimFrames_812B318);
    return (call_battleObject_advanceChipAnimFrames_812B318_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct {
    u32 table_value;        /* byte from the lookup table for the given index */
    u32 aux_return;
} call_sub_81325E4_result;
/* register form: generated wrapper: sub_81325E4 has no typed C interface yet */
static inline call_sub_81325E4_result call_sub_81325E4(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81325E4);
    return (call_sub_81325E4_result){ R0, R1 };
}

/* Start the battle object's state-3 sequence once its chip animation has finished.
 * While the animation is still running, do nothing. Otherwise set the state to
 * the animation-done state, copy the table value for the object's element into
 * its type field, and clear its list index. */
static void battle_object_advance_state3_if_anim_done(BattleObject *battleObject) {
    call_battleObject_advanceChipAnimFrames_812B318_result anim =
        call_battleObject_advanceChipAnimFrames_812B318(CHIP_SELECT_ENTRY_SLOTS, (u32)battleObject);

    if (anim.still_running != 0)
        return;

    battleObject->ContactOffsetY = BATTLE_OBJECT_STATE_ANIM_DONE;  /* state byte */
    battleObject->Type = call_sub_81325E4(battleObject->Element).table_value;
    battleObject->ListIndex = 0;                                   /* clear the companion byte */
}

/* battle_object_advanceState3_8129738: the battle object is passed in the fifth argument register.
 * The callee leaves the saved registers as they were. */
Next battle_object_advanceState3_8129738(void) {
    battle_object_advance_state3_if_anim_done(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8129758 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 Out0, Out1, Out2, Out3, Out5, Out6, Out7; } call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129758;
/* register form: generated wrapper: battleObject_advanceChipAnimFrames_812B318 has no typed C interface yet */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129758 call_battleObject_advanceChipAnimFrames_812B318_sub_8129758(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_advanceChipAnimFrames_812B318);
    return (call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129758){ R0, R1, R2, R3, R5, R6, R7 };
}

typedef struct { u32 Out0, Out1, Out2, Out3, Out4, Out5, Out6, Out7; } call_sub_812B218_result_sub_8129758;
/* register form: generated wrapper: sub_812B218 has no typed C interface yet */
static inline call_sub_812B218_result_sub_8129758 call_sub_812B218_sub_8129758(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_812B218);
    return (call_sub_812B218_result_sub_8129758){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 Out0, Out1, Out2; bool Overflow; } call_sprite_setEntityAnimation_result_sub_8129758;
/* register form: generated wrapper: sprite_setEntityAnimation has no typed C interface yet */
static inline call_sprite_setEntityAnimation_result_sub_8129758 call_sprite_setEntityAnimation_sub_8129758(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_setEntityAnimation);
    return (call_sprite_setEntityAnimation_result_sub_8129758){ R2, R4, R5, OVERFLOW_FLAG() };
}

#define ANIM_STEP_FINISHED       3
#define OBJECT_STATE_AFTER_ANIM  0x14

/* Advance the battle object's chip animation by one tick. When it reaches its
 * final step, move the object to its next state and switch the sprite to
 * animation 0. object_addr is the same object's guest address, which the
 * callees take as their argument. Returns the animation step. */
static u32 update_chip_anim(BattleObject *object, u32 object_addr) {
    call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129758 anim =
        call_battleObject_advanceChipAnimFrames_812B318_sub_8129758(object->ContactOffsetY, object_addr);
    u32 step = anim.Out2;

    if (anim.Out1 != 0)
        call_sub_812B218_sub_8129758(object_addr);

    if (step == ANIM_STEP_FINISHED) {
        object->ListIndex = OBJECT_STATE_AFTER_ANIM;   /* state byte at +0x03 */
        call_sprite_setEntityAnimation_sub_8129758(0, 0);
    }
    return step;
}

/* sub_8129758(r5 = battle object) -> r4 = animation step */
Next sub_8129758(void) {
    R4 = update_chip_anim(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── sub_812977C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_sub_812B3FC_result_sub_812977C;
/* register form: generated wrapper: chatbox_runTableScriptFromObj_812B3FC has no typed C interface yet */
static inline call_sub_812B3FC_result_sub_812977C call_sub_812B3FC_sub_812977C(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runTableScriptFromObj_812B3FC);
    return (call_sub_812B3FC_result_sub_812977C){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_812977C: scan the 3-entry pointer table at unk_20251A0. If a live entry's
 * target has a nonzero byte at +7, return without changing anything. Otherwise
 * clear the flag bit on every entry, set the object's byte at +3 to 8, call
 * chatbox_runTableScriptFromObj_812B3FC, and clear bit 0 of the object's byte at +0x1B.
 *
 * The adapter cannot branch, so the result carries the register values for
 * both paths. On the early exit, r4 is the table base, r5 the object, and r6
 * the offset where the scan stopped. On the normal path, r4/r5/r6 are the
 * callee's outputs. */
typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
} Sub812977CResult;

#define TABLE_ENTRY_FLAG  0x80000000u   /* top bit marks an entry as busy */
#define TABLE_BYTES       12            /* three 4-byte entries */

static Sub812977CResult scan_table_and_run(SubMenu *obj) {
    u32 table = A_unk_20251A0;
    u32 offset;

    /* Stop early if any live entry's target is still in use. */
    for (offset = 0; offset < TABLE_BYTES; offset += 4) {
        Rec_scan_table_and_run_target *target = G(Rec_scan_table_and_run_target, LD32(table + offset) & ~TABLE_ENTRY_FLAG);
        if (target->unk_07 != 0) {
            Sub812977CResult early = { table, (uintptr_t)obj, offset };
            return early;
        }
    }

    /* Release every entry's busy flag. */
    for (offset = 0; offset < TABLE_BYTES; offset += 4) {
        ST32(table + offset, LD32(table + offset) & ~TABLE_ENTRY_FLAG);
    }

    obj->JumpOffset03 = 8;

    /* The callee may change r5, so use its returned object pointer after the call. */
    call_sub_812B3FC_result_sub_812977C call = call_sub_812B3FC_sub_812977C(table, (uintptr_t)obj);
    ST8(call.r5 + 0x1B, LD8(call.r5 + 0x1B) & ~1u);

    Sub812977CResult done = { call.r4, call.r5, call.r6 };
    return done;
}

Next sub_812977C(void) {
    /* register form: the wrapper for chatbox_runTableScriptFromObj_812B3FC has no parameter for r6, but the
     * callee can leave r6 unchanged, and its returned r6 is then whatever was in
     * the guest register at the call. The original's first loop leaves r6 = 12
     * on the normal path, so that value is placed in r6 before the call. On the
     * early exit the adapter overwrites r6 with the scan offset anyway. */
    R6 = TABLE_BYTES;

    Sub812977CResult out = scan_table_and_run(G(SubMenu, R5));
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── battle_runSubsystemSlice_81297C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 spare2, spare3, spare4, spare5, spare6, spare7, spare8, spare9, spare10, spare11, spare12; } call_entity_runAllUpdateHandlers_80465BC_result_battle_runSubsystemSlice_81297C0;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_runSubsystemSlice_81297C0 call_entity_runAllUpdateHandlers_80465BC_battle_runSubsystemSlice_81297C0(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_runSubsystemSlice_81297C0){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 spare2, spare4; BattleObject *object; u32 spare6, spare7, spare8, spare9, spare10, spare11, spare12; } call_battle_updateEStructSprites_80465F8_result_battle_runSubsystemSlice_81297C0;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_runSubsystemSlice_81297C0 call_battle_updateEStructSprites_80465F8_battle_runSubsystemSlice_81297C0(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_runSubsystemSlice_81297C0){ R2, R4, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_runSubsystemSlice_81297C0(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

/* Object state values written by the slice tick. */
enum {
    OBJECT_INDEX_SLICE_DONE = 4,   /* Index after the slice tick finishes */
    OBJECT_TYPE_SLICE_DONE  = 0,   /* Type after the slice tick finishes */
};

/* battle_runSubsystemSlice_81297C0: run the entity update handlers and the sprite
 * update. If the screen fade is not active, set the two state bytes of the object
 * (as updated by the sprite pass): Index = 4, Type = 0.
 * Callers see the registers as left by the wrapper calls; no results are returned. */
static void battle_runSubsystemSlice(void) {
    call_entity_runAllUpdateHandlers_80465BC_battle_runSubsystemSlice_81297C0();

    /* The sprite pass can change the object, so take it from its result. */
    BattleObject *object = call_battle_updateEStructSprites_80465F8_battle_runSubsystemSlice_81297C0().object;

    /* beq skips the stores when Z is set, which means the fade is not active. */
    if (call_IsScreenFadeActive_battle_runSubsystemSlice_81297C0())
        return;

    object->Index = OBJECT_INDEX_SLICE_DONE;
    object->Type = OBJECT_TYPE_SLICE_DONE;
}

/* battle_runSubsystemSlice_81297C0: 081297C0-081297DC THUMB */
Next battle_runSubsystemSlice_81297C0(void) {
    battle_runSubsystemSlice();
    RETURN_TO_CALLER();
}

/* ── battleState_dispatchPhaseHandler_81297DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_812B25C_result_sub_81297DC;
/* register form: generated wrapper: battle_runFrameUpdate has no typed C interface yet */
static inline call_sub_812B25C_result_sub_81297DC call_sub_812B25C_sub_81297DC(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runFrameUpdate);
    return (call_sub_812B25C_result_sub_81297DC){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Dispatch through the battle-state jump table at off_81297F4, then post message 0x12. */

/* register form: indirect call through game function-pointer table */
static void dispatch_jump(u32 target) {
    GUEST_CALL_ADDR(target);
}

/* register form: the jump-table handler is external guest code that communicates via
 * registers; after it returns we must read the mutated R4/R5/R6 to pass into
 * call_sub_812B25C_sub_81297DC, which leaves R5/R8–R12 in place for the caller. */
static void battle_dispatch_and_post(u32 r4, SubMenu *r5, u32 r6, u32 r7, u32 r10) {
    u8 state_byte = LD8((u32)(uintptr_t)r5 + 3);
    u32 target    = LD32(A_off_81297F4 + state_byte);

    /* Restore the registers the handler expects from the original caller. */
    R4  = r4;
    R5  = (u32)(uintptr_t)r5;
    R6  = r6;
    R7  = r7;
    R10 = r10;
    R1  = state_byte;

    dispatch_jump(target);

    /* Handler returned to the point after bx; post follow-up message 0x12. */
    call_sub_812B25C_sub_81297DC(0x12, R4, R5, R6);
}

/* battleState_dispatchPhaseHandler_81297DC(r4, r5, r6, r7, r10) -> r5 r8 r9 r10 r11 r12 */
Next battleState_dispatchPhaseHandler_81297DC(void) {
    battle_dispatch_and_post(R4, G(SubMenu, R5), R6, R7, R10);
    RETURN_TO_CALLER();
}

/* ── sub_8129808 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result_unused, needs_cleanup, anim_state, scratch_a, object, scratch_b, scratch_c; } call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129808;
/* register form: generated wrapper: battleObject_advanceChipAnimFrames_812B318 has no typed C interface yet */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129808 call_battleObject_advanceChipAnimFrames_812B318_sub_8129808(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_advanceChipAnimFrames_812B318);
    return (call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129808){ R0, R1, R2, R3, R5, R6, R7 };
}

typedef struct { u32 scratch_a, scratch_b, scratch_c, scratch_d, anim_state, object, scratch_e, scratch_f; } call_sub_812B218_result_sub_8129808;
/* register form: generated wrapper: sub_812B218 has no typed C interface yet */
static inline call_sub_812B218_result_sub_8129808 call_sub_812B218_sub_8129808(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_812B218);
    return (call_sub_812B218_result_sub_8129808){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 scratch, object; bool overflow; } call_sprite_setEntityAnimation_result_sub_8129808;
/* register form: generated wrapper: sprite_setEntityAnimation has no typed C interface yet */
static inline call_sprite_setEntityAnimation_result_sub_8129808 call_sprite_setEntityAnimation_sub_8129808(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_setEntityAnimation);
    return (call_sprite_setEntityAnimation_result_sub_8129808){ R2, R5, OVERFLOW_FLAG() };
}

enum {
    CHIP_ANIM_STATE_FINISHING = 3,  /* animation state that triggers the switch */
    CHIP_ANIM_NEXT_STATE = 4        /* value written to the object after the switch */
};

/* Advance the chip animation of the battle object. If the new state is
 * "finishing", switch the object's animation sprite to entry 1 and set its
 * state field to the next state. The callees keep working on the same object,
 * so the write goes through the object pointer. */
static void tick_chip_animation(BattleObject *object, u32 object_addr) {
    call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129808 anim =
        call_battleObject_advanceChipAnimFrames_812B318_sub_8129808(object->ContactOffsetY, object_addr);

    u32 anim_state = anim.anim_state;

    /* The step reports nonzero when extra work is needed. */
    if (anim.needs_cleanup != 0) {
        call_sub_812B218_result_sub_8129808 extra = call_sub_812B218_sub_8129808(anim.object);
        anim_state = extra.anim_state;
    }

    if (anim_state == CHIP_ANIM_STATE_FINISHING) {
        object->ListIndex = CHIP_ANIM_NEXT_STATE;
        call_sprite_setEntityAnimation_sub_8129808(1, 0);
    }
}

/* sub_8129808(r5 = battle object) -> r4 preserved, r5/r6 as left by the callees */
Next sub_8129808(void) {
    /* The original pops r4 on exit, so r4 is restored to its entry value. */
    u32 entry_r4 = R4;
    tick_chip_animation(G(BattleObject, R5), R5);
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── sub_812982C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_sub_812B39C_result;
/* register form: generated wrapper: chatbox_runVariantScriptForObject_812B39C has no typed C interface yet */
static inline call_sub_812B39C_result call_sub_812B39C(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runVariantScriptForObject_812B39C);
    return (call_sub_812B39C_result){ R4, R5, R6 };
}

/*
 * sub_812982C: Scan three battle-slot pointers at unk_20251A0 (stride 4, count 3).
 * Each pointer uses bit 31 as an "active" flag; the low 31 bits are an object address.
 * If any active object has a non-zero byte at offset +7, bail out with R6 = that slot's
 * byte-offset.  Otherwise clear all three active flags, set the stage byte at R5+3 to 8,
 * advance the state machine via chatbox_runVariantScriptForObject_812B39C, and clear bit 0 of the byte at R5+0x1B.
 */

#define SLOT_MASK 0x80000000u
#define SLOT_COUNT 3
#define SLOT_STRIDE 4

struct sub_812982C_out {
    u32 r4;
    u32 r5;
    u32 r6;
};

/* register form: chatbox_runVariantScriptForObject_812B39C does not modify R6 (pass-through output); the original
 * enters the call with R6 == SLOT_COUNT*SLOT_STRIDE (0xc) from the loop counter.
 * The wrapper sets only R4/R5 from its parameters, so we must restore R6 here. */
static call_sub_812B39C_result call_state_advance(u32 slots, u32 state) {
    R6 = SLOT_COUNT * SLOT_STRIDE;   /* 0xc – loop-end value */
    return call_sub_812B39C(slots, state);
}

static struct sub_812982C_out sub_812982C_impl(SubMenu *battle_state) {
    u32 slots_base = A_unk_20251A0;

    /* Pass 1: bail if any slot's object has a non-zero byte at +7. */
    for (u32 off = 0; off < SLOT_COUNT * SLOT_STRIDE; off += SLOT_STRIDE) {
        Rec_sub_812982C_impl_ptr *ptr = G(Rec_sub_812982C_impl_ptr, LD32(slots_base + off) & ~SLOT_MASK);
        if (ptr->unk_07 != 0) {
            struct sub_812982C_out early = { slots_base, (uintptr_t)battle_state, off };
            return early;
        }
    }

    /* Pass 2: clear the active flag (bit 31) on all three slot pointers. */
    for (u32 off = 0; off < SLOT_COUNT * SLOT_STRIDE; off += SLOT_STRIDE) {
        ST32(slots_base + off, LD32(slots_base + off) & ~SLOT_MASK);
    }

    /* Set stage byte: battle_state+3 = 8. */
    battle_state->JumpOffset03 = 8;

    /* Advance the state machine (reads R4=slots, R5=battle_state, R10; outputs R4,R5,R6). */
    call_sub_812B39C_result cr = call_state_advance(slots_base, (uintptr_t)battle_state);

    /* Clear bit 0 of the active-state flag at battle_state+0x1B. */
    battle_state->MenuFlags = battle_state->MenuFlags & ~1u;

    struct sub_812982C_out result = { cr.r4, cr.r5, cr.r6 };
    return result;
}

/* sub_812982C(r5 = battle-state ptr, r10, lr) -> r4 r5 r6 */
Next sub_812982C(void) {
    struct sub_812982C_out out = sub_812982C_impl(G(SubMenu, R5));
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── menu_verticalListTickInput_8129870 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result_sub_8129870;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result_sub_8129870 call_menu_moveCursorUpDown_811FA22_sub_8129870(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result_sub_8129870){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r4, r5, r6; } call_sub_812B39C_result_sub_8129870;
/* register form: generated wrapper: chatbox_runVariantScriptForObject_812B39C has no typed C interface yet */
static inline call_sub_812B39C_result_sub_8129870 call_sub_812B39C_sub_8129870(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runVariantScriptForObject_812B39C);
    return (call_sub_812B39C_result_sub_8129870){ R4, R5, R6 };
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_8129870(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_8129870;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8129870 call_PlaySoundEffect_sub_8129870(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8129870){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Handle D-pad cursor movement and A/B confirm/cancel for a 3-item vertical menu.
 * On cursor change, save the new index and notify the menu via chatbox_runVariantScriptForObject_812B39C.
 * On A press, play the select sound and advance to the "selected" sub-state.
 * On B press, play the exit sound and advance to the "cancel" sub-state. */
static void menu_vpad_handler(SubMenu *r5, u32 r6, u32 r7, Toolkit *r10) {
    u16 pressed = r10->JoypadPtr->Pressed;
    u8 old_index = r5->RowIndex;

    /* Cursor helper expects all eight input registers matching the original. */
    call_menu_moveCursorUpDown_811FA22_result_sub_8129870 cur =
        call_menu_moveCursorUpDown_811FA22_sub_8129870(pressed, 3, 1,
                                          old_index, old_index, (u32)(uintptr_t)r5, r6, r7);

    if (cur.r4 != cur.r0) {
        /* Selection moved: persist the new index and redraw. */
        r5->RowIndex = cur.r0;
        call_sub_812B39C_sub_8129870(cur.r4, (u32)(uintptr_t)r5);
    } else if (!call_IsButtonPressed_sub_8129870(JOYPAD_A)) {
        /* A button: confirm current selection. */
        call_PlaySoundEffect_sub_8129870(SOUND_MENU_SELECT, cur.r2);
        r5->JumpOffset03 = 0xC;
        r5->Unk_1c = 0;
        r5->NextIndex = 0;
        r5->MenuFlags = r5->MenuFlags | 1;
    } else if (!call_IsButtonPressed_sub_8129870(JOYPAD_B)) {
        /* B button: cancel / go back. */
        call_PlaySoundEffect_sub_8129870(SOUND_EXIT_SUBMENU, cur.r2);
        r5->JumpOffset03 = 0x10;
        r5->Unk_1c = 0;
        r5->NextIndex = 0;
        r5->MenuFlags = r5->MenuFlags | 1;
    }
}

/* menu_verticalListTickInput_8129870(r5 = menu state ptr, r6, r7, r10 = toolkit ptr) -> r4 r5 r6 r10 */
Next menu_verticalListTickInput_8129870(void) {
    menu_vpad_handler(G(SubMenu, R5), R6, R7, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battleObj_setCanceledPose_81298D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battleObject_advanceChipAnimFrames_812B318_result_battleObj_setCanceledPose_81298D4;
/* register form: generated wrapper: battleObject_advanceChipAnimFrames_812B318 has no typed C interface yet */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_battleObj_setCanceledPose_81298D4 call_battleObject_advanceChipAnimFrames_812B318_battleObj_setCanceledPose_81298D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_advanceChipAnimFrames_812B318);
    return (call_battleObject_advanceChipAnimFrames_812B318_result_battleObj_setCanceledPose_81298D4){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

TableLookup_sub_81325F4 lookup_table_byte_sub_81325F4(u32 index);
/* generated wrapper: sub_81325F4 calls its typed function lookup_table_byte_sub_81325F4 directly (C values, no guest registers) */
static inline u32 call_sub_81325F4(u32 index) {
    return lookup_table_byte_sub_81325F4(index).value;
}

/* battleObj_setCanceledPose_81298D4: 081298D4-081298F8 THUMB, bn6f asm33.s:13462
 *
 * Advances the chip animation by 3 frames. Once it has finished (returns 0),
 * puts the object into the canceled pose: sets the state fields and copies
 * the pose value looked up from the object's byte at +0x12 into +2. Clears +3.
 * r4 is restored on every path (the original pops it). r5 and r6 are the
 * values the advance call left behind.
 */

typedef struct {
    u32 r4, r5, r6;
} CanceledPoseRegs;

static CanceledPoseRegs set_canceled_pose(u32 r4, u32 r5) {
    call_battleObject_advanceChipAnimFrames_812B318_result_battleObj_setCanceledPose_81298D4 adv =
        call_battleObject_advanceChipAnimFrames_812B318_battleObj_setCanceledPose_81298D4(3, r5);
    u32 obj = adv.r5;

    /* Animation finished: switch the object to the canceled pose. */
    if (adv.r0 == 0) {
        ST8(obj + 0x1D, 3);
        ST8(obj + 0x20, 2);

        /* Pose lookup from the object's byte at +0x12. */
        u32 pose = call_sub_81325F4(LD8(obj + 0x12));
        ST8(obj + 2, pose);
        ST8(obj + 3, 0);
    }

    return (CanceledPoseRegs){ r4, adv.r5, adv.r6 };
}

/* battleObj_setCanceledPose_81298D4: inputs r5 (lr unused), outputs r4 r5 r6 */
Next battleObj_setCanceledPose_81298D4(void) {
    CanceledPoseRegs out = set_canceled_pose(R4, R5);
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── sub_81298F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battleObject_advanceChipAnimFrames_812B318_result_sub_81298F8;
/* register form: generated wrapper: battleObject_advanceChipAnimFrames_812B318 has no typed C interface yet */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_sub_81298F8 call_battleObject_advanceChipAnimFrames_812B318_sub_81298F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_advanceChipAnimFrames_812B318);
    return (call_battleObject_advanceChipAnimFrames_812B318_result_sub_81298F8){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

/* Advance the object's chip animation by 3 frames. While that is still
 * running (non-zero result), leave the object alone. Once it finishes,
 * reset the object's animation and state fields. */
void finish_chip_anim_and_reset_state(SubMenu *battleObject) {
    if (call_battleObject_advanceChipAnimFrames_812B318_sub_81298F8(3, (u32)(uintptr_t)battleObject).r0 != 0)
        return;

    battleObject->AnimArg = 3;   /* anim/state id */
    battleObject->JumpOffset02 = 4;   /* field at +2 */
    battleObject->JumpOffset03 = 0x10;/* field at +3 */
    battleObject->RowIndex = 0;   /* clear */
    battleObject->RowIndexPrev = 0;   /* clear */
}

/* sub_81298F8(r5 = battle object) -> no results; r5 is preserved. */
Next sub_81298F8(void) {
    finish_chip_anim_and_reset_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchTextBoxCommand_8129918 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 result, message, entity, updateState;
    u32 battleContext, object, frameContext, sceneContext;
    u32 entityContext, spriteContext, toolkit, updateContext, scratch;
    bool z, n, c, v;
} call_sub_812B25C_result;

/* register form: generated wrapper: battle_runFrameUpdate has no typed C interface yet */
static inline call_sub_812B25C_result call_sub_812B25C(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runFrameUpdate);
    return (call_sub_812B25C_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    TEXT_BOX_FRAME_UPDATE_COMMAND = 0x12
};

typedef struct {
    u32 battleContext, object, frameContext;
} handler_regs;

/* register form: the dispatch is a call through a jump-table address
 * (mov lr, pc; bx r0), which no generated wrapper covers. */
static handler_regs call_text_handler(u32 state) {
    u32 handler = LD32(A_off_8129930 + state);

    R0 = handler;   /* the handler runs with r0 = its own table entry */
    R1 = state;     /* ...and r1 = the raw state byte */
    GUEST_CALL_ADDR(handler);

    handler_regs after;
    after.battleContext = R4;
    after.object = R5;
    after.frameContext = R6;
    return after;
}

/* Run the current text-box command, then advance the battle scene. */
static void dispatch_text_box_command(ObjectHeader *object) {
    /* The command state is already a byte offset into the jump table. */
    handler_regs context = call_text_handler(object->ListIndex);

    call_sub_812B25C(TEXT_BOX_FRAME_UPDATE_COMMAND,
                     context.battleContext, context.object, context.frameContext);
}

Next battle_dispatchTextBoxCommand_8129918(void) {
    dispatch_text_box_command(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8129948 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129948;
/* register form: generated wrapper: battleObject_advanceChipAnimFrames_812B318 has no typed C interface yet */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129948 call_battleObject_advanceChipAnimFrames_812B318_sub_8129948(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_advanceChipAnimFrames_812B318);
    return (call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129948){ R0, R1, R2, R3, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_sub_812B218_result_sub_8129948;
/* register form: generated wrapper: sub_812B218 has no typed C interface yet */
static inline call_sub_812B218_result_sub_8129948 call_sub_812B218_sub_8129948(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_812B218);
    return (call_sub_812B218_result_sub_8129948){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5; bool v; } call_sprite_setEntityAnimation_result_sub_8129948;
/* register form: generated wrapper: sprite_setEntityAnimation has no typed C interface yet */
static inline call_sprite_setEntityAnimation_result_sub_8129948 call_sprite_setEntityAnimation_sub_8129948(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_setEntityAnimation);
    return (call_sprite_setEntityAnimation_result_sub_8129948){ R2, R4, R5, OVERFLOW_FLAG() };
}

/* Advance the chip animation of the battle object at obj (r5). When the first
 * step reports a nonzero r1, refresh the object too. When the resulting state
 * is 3, mark the object with 4 and switch its sprite to animation 3.
 * Returns the state the original leaves in r4. */
static u32 chip_anim_step(SubMenu *obj) {
    call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129948 frames;
    call_sub_812B218_result_sub_8129948 refresh;
    call_sprite_setEntityAnimation_result_sub_8129948 anim;
    u32 state;

    /* Byte at object+0x1D selects the animation being advanced. */
    frames = call_battleObject_advanceChipAnimFrames_812B318_sub_8129948(LD8((u32)(uintptr_t)obj + 0x1D), (u32)(uintptr_t)obj);
    obj = G(SubMenu, frames.r5);
    state = frames.r2;

    /* The second step runs only when the first one left a nonzero r1. */
    if (frames.r1 != 0) {
        /* register form: sub_812B218 works on the state the caller left in r4 and
         * returns it there; its generated wrapper takes no r4 argument, so r4 must
         * hold the state when the call is made. */
        R4 = state;
        refresh = call_sub_812B218_sub_8129948((u32)(uintptr_t)obj);
        obj = G(SubMenu, refresh.r5);
        state = refresh.r4;
    }

    if (state == 3) {
        ST8((u32)(uintptr_t)obj + 3, 4);
        /* register form: sprite_setEntityAnimation passes r4 through, and its
         * wrapper takes no r4 argument, so r4 must hold the state at the call. */
        R4 = state;
        anim = call_sprite_setEntityAnimation_sub_8129948(3, 0);
        state = anim.r4;
    }
    return state;
}

/* sub_8129948(r5 = battle object) -> r4 (r5 and r6 are left by the callees) */
Next sub_8129948(void) {
    R4 = chip_anim_step(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseChipSlotsIfReady_812996C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_sub_812B3CC_result;
/* register form: generated wrapper: chatbox_runScriptByObjMsgId_812B3CC has no typed C interface yet */
static inline call_sub_812B3CC_result call_sub_812B3CC(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScriptByObjMsgId_812B3CC);
    return (call_sub_812B3CC_result){ R4, R5, R6 };
}

/* Walk the 3-slot pointer table at unk_20251A0. If every slot's
 * bit-31-stripped pointer has a zero byte at offset 7, clear bit 31
 * in-place, flag r5+3, run chatbox_runScriptByObjMsgId_812B3CC, and clear bit 0 of r5+0x1B.
 * Otherwise bail out early.
 * Returns r4, r5, r6 as left by the function (r6 = loop offset on
 * early exit; 0xC if it went through the second loop and chatbox_runScriptByObjMsgId_812B3CC
 * is called – matching the original register state). */
typedef struct { u32 r4, r5, r6; } TableWalkResult;

static TableWalkResult walk_pointer_table(SubMenu *obj) {
    const u32 table = A_unk_20251A0;
    const u32 mask = 0x80000000;

    /* Pass 1: for each slot, clear bit 31 of the pointer and test byte +7. */
    for (u32 off = 0; off < 0xC; off += 4) {
        Rec_walk_pointer_table_ptr *ptr = G(Rec_walk_pointer_table_ptr, LD32(table + off) & ~mask);
        if (ptr->unk_07 != 0) {
            return (TableWalkResult){ table, (uintptr_t)obj, off };
        }
    }

    /* Pass 2: strip bit 31 from every slot in place. */
    for (u32 off = 0; off < 0xC; off += 4) {
        ST32(table + off, LD32(table + off) & ~mask);
    }

    /* Mark the object's byte 3 as 8 (state indicator). */
    obj->JumpOffset03 = 8;

    /* Hand off to the battle helper; it reads r4, r5, r10. */
    call_sub_812B3CC(table, (uintptr_t)obj);

    /* Clear bit 0 of the status byte at r5+0x1B (using input r5, matching
     * the original register state after the bl). */
    obj->MenuFlags = obj->MenuFlags & ~1;

    /* Return r4=table, r5=obj, r6=0xC (loop index from pass 2). */
    return (TableWalkResult){ table, (uintptr_t)obj, 0xC };
}

/* battleObject_releaseChipSlotsIfReady_812996C(r5, r10) -> r4, r5, r6 */
Next battleObject_releaseChipSlotsIfReady_812996C(void) {
    TableWalkResult out = walk_pointer_table(G(SubMenu, R5));
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_handleSubMenuInput_81299B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 new_index, sound_arg, work_c, previous_index, object, work_a, work_b, toolkit; } call_menu_moveCursorUpDown_811FA22_result_sub_81299B0;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result_sub_81299B0 call_menu_moveCursorUpDown_811FA22_sub_81299B0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result_sub_81299B0){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 cursor_index, object, work_a; } call_sub_812B3CC_result_sub_81299B0;
/* register form: generated wrapper: chatbox_runScriptByObjMsgId_812B3CC has no typed C interface yet */
static inline call_sub_812B3CC_result_sub_81299B0 call_sub_812B3CC_sub_81299B0(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScriptByObjMsgId_812B3CC);
    return (call_sub_812B3CC_result_sub_81299B0){ R4, R5, R6 };
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_81299B0(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

typedef struct { u32 sound_arg, work_c, cursor_index; BattleObject *object; u32 work_a, work_b, toolkit; bool c, v; } call_PlaySoundEffect_result_sub_81299B0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_81299B0 call_PlaySoundEffect_sub_81299B0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_81299B0){ R2, R3, R4, G(BattleObject, R5), R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_81299B0(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 result, work_d, sound_arg, work_c, cursor_index, object, work_a, work_b; bool z, n, c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result call_chatbox_runScript_803FD9C_on_eTextScript201BA20(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 cursor_index, object, work_a; } call_sub_812B414_result_sub_81299B0;
/* register form: generated wrapper: battle_selectTarget_812B414 has no typed C interface yet */
static inline call_sub_812B414_result_sub_81299B0 call_sub_812B414_sub_81299B0(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_selectTarget_812B414);
    return (call_sub_812B414_result_sub_81299B0){ R4, R5, R6 };
}

#define JOYPAD_A_sub_81299B0  1
#define JOYPAD_B_sub_81299B0  2
#define EVENT_F2  0xF2

/* Handle one frame of input in the battle object's three-item sub-menu:
 * Up/Down moves the cursor, A confirms the item, B backs out.
 * The cursor (message id) is kept in PanelX and the sub-menu state in ListIndex.
 * Returns the cursor value the handler leaves behind for its caller. */
static u32 menu_cursor_handler(BattleObject *object_addr, u32 work_a, u32 work_b) {
    u32 pressed_keys = eToolkit.JoypadPtr->Pressed;
    u32 cursor_index = object_addr->PanelX;

    call_menu_moveCursorUpDown_811FA22_result_sub_81299B0 moved = call_menu_moveCursorUpDown_811FA22_sub_81299B0(
        pressed_keys, 3, 1, cursor_index, cursor_index, (uintptr_t)object_addr, work_a, work_b);

    if (moved.previous_index != moved.new_index) {
        /* Cursor moved: store the new item and show its text. */
        G(BattleObject, moved.object)->PanelX = moved.new_index;
        return call_sub_812B3CC_sub_81299B0(moved.previous_index, moved.object).cursor_index;
    }

    /* A confirms the highlighted item. */
    if (!call_IsButtonPressed_sub_81299B0(JOYPAD_A_sub_81299B0)) {
        call_PlaySoundEffect_result_sub_81299B0 sound = call_PlaySoundEffect_sub_81299B0(SOUND_MENU_SELECT, moved.sound_arg);

        /* Item 1 has its own chatbox script while TestEventFlag reports Z for event F2. */
        if (sound.object->PanelX == 1 && call_TestEventFlagFromImmediate_sub_81299B0(0, EVENT_F2))
            return call_chatbox_runScript_803FD9C_on_eTextScript201BA20(5, sound.cursor_index, (u32)(uintptr_t)sound.object).cursor_index;

        return call_sub_812B414_sub_81299B0(sound.cursor_index, (u32)(uintptr_t)sound.object).cursor_index;
    }

    if (call_IsButtonPressed_sub_81299B0(JOYPAD_B_sub_81299B0))
        return moved.previous_index;

    /* B backs out: switch to sub-menu state 0x0C and reset its bytes. */
    call_PlaySoundEffect_result_sub_81299B0 sound = call_PlaySoundEffect_sub_81299B0(SOUND_EXIT_SUBMENU, moved.sound_arg);
    BattleObject *obj = sound.object;
    obj->ListIndex = 0x0C;
    obj->ContactPanelOffsetX = 0;
    obj->MoveToFuturePanelStepTimer = 0;
    obj->PanelShiftCounter |= 1;
    return sound.cursor_index;
}

/* battleObject_handleSubMenuInput_81299B0(r5 r6 r7 r10) -> r4 r5 r6 r10 */
Next battleObject_handleSubMenuInput_81299B0(void) {
    R4 = menu_cursor_handler(G(BattleObject, R5), R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_8129A20 ── */
/* Typed function for sub_81298F8 (battleObject_resetPoseAfterChipAnim_81298F8). */
void finish_chip_anim_and_reset_state(SubMenu *battleObject);

/* Forwards the battle object to the pose reset after its chip animation.
 * The reset leaves the object unchanged, so the same object is returned. */
static u32 forward_reset_pose_after_chip_anim(SubMenu *battleObject) {
    finish_chip_anim_and_reset_state(battleObject);
    return (uintptr_t)battleObject;
}

/* battleObject_forwardSetAttackPose_8129A20: takes the battle object, returns it
 * in the same register. The callee's other outputs are left as they were on entry. */
Next sub_8129A20(void) {
    R5 = forward_reset_pose_after_chip_anim(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dealChipsOnFadeIn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_battleObject_advanceChipAnimFrames_812B318_result_battle_dealChipsOnFadeIn;
/* register form: generated wrapper: battleObject_advanceChipAnimFrames_812B318 has no typed C interface yet */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_battle_dealChipsOnFadeIn call_battleObject_advanceChipAnimFrames_812B318_battle_dealChipsOnFadeIn(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_advanceChipAnimFrames_812B318);
    return (call_battleObject_advanceChipAnimFrames_812B318_result_battle_dealChipsOnFadeIn){ R0, R1, R2, R3, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_sub_812B218_result_battle_dealChipsOnFadeIn;
/* register form: generated wrapper: sub_812B218 has no typed C interface yet */
static inline call_sub_812B218_result_battle_dealChipsOnFadeIn call_sub_812B218_battle_dealChipsOnFadeIn(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_812B218);
    return (call_sub_812B218_result_battle_dealChipsOnFadeIn){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_setEntityAnimation_result_battle_dealChipsOnFadeIn;
/* register form: generated wrapper: sprite_setEntityAnimation has no typed C interface yet */
static inline call_sprite_setEntityAnimation_result_battle_dealChipsOnFadeIn call_sprite_setEntityAnimation_battle_dealChipsOnFadeIn(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_setEntityAnimation);
    return (call_sprite_setEntityAnimation_result_battle_dealChipsOnFadeIn){ R2, R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_battle_dealChipsOnFadeIn;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_dealChipsOnFadeIn call_SetScreenFade_battle_dealChipsOnFadeIn(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_dealChipsOnFadeIn){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Field offsets of the object in r5 that drives the chip dealing. */
#define DEAL_ANIM_ARG_OFFSET    0x1D  /* byte handed to the chip animation stepper */
#define DEAL_STATE_OFFSET       0x03

#define DEAL_STEP_FINISHED      3     /* stepper result once the chips are dealt */
#define DEAL_STATE_FADING_IN    0x14
#define DEAL_DONE_ANIMATION     3
#define DEAL_FADE_MODE          8
#define DEAL_FADE_SPEED         0x10

typedef struct {
    u32 step;            /* animation step, left in r4 */
    u32 flag_lhs;        /* lhs + rhs reproduces the final condition flags */
    u32 flag_rhs;
} DealChipsResult;

/* Find two addends whose ADDS yields the given N, Z, C and V flags. */
static void encode_flags_as_sum(bool n, bool z, bool c, bool v, u32 *lhs, u32 *rhs) {
    if (z) {
        if (!c) {
            *lhs = 0;
            *rhs = 0;
        } else if (!v) {
            *lhs = 1;
            *rhs = 0xFFFFFFFF;
        } else {
            *lhs = 0x80000000;
            *rhs = 0x80000000;
        }
    } else if (n) {
        if (c) {
            *lhs = 0xFFFFFFFF;
            *rhs = 0xFFFFFFFF;
        } else if (v) {
            *lhs = 0x40000000;
            *rhs = 0x40000000;
        } else {
            *lhs = 0x80000000;
            *rhs = 0;
        }
    } else {
        if (!c) {
            *lhs = 1;
            *rhs = 0;
        } else if (!v) {
            *lhs = 2;
            *rhs = 0xFFFFFFFF;
        } else {
            *lhs = 0x80000000;
            *rhs = 0x80000001;
        }
    }
}

/* Step the chip-dealing animation during the battle fade-in. When it
 * finishes, move the object to its next state and start the screen fade. */
static DealChipsResult deal_chips_on_fade_in(SubMenu *object) {
    DealChipsResult result;
    u32 anim_arg = object->AnimArg;
    call_battleObject_advanceChipAnimFrames_812B318_result_battle_dealChipsOnFadeIn anim =
        call_battleObject_advanceChipAnimFrames_812B318_battle_dealChipsOnFadeIn(anim_arg, (u32)(uintptr_t)object);

    result.step = anim.r2;
    if (anim.r1 != 0)
        call_sub_812B218_battle_dealChipsOnFadeIn((u32)(uintptr_t)object);

    if (result.step != DEAL_STEP_FINISHED) {
        /* flags of "cmp step, #3", expressed as an addition */
        result.flag_lhs = result.step;
        result.flag_rhs = -DEAL_STEP_FINISHED;
        return result;
    }

    object->JumpOffset03 = DEAL_STATE_FADING_IN;
    call_sprite_setEntityAnimation_battle_dealChipsOnFadeIn(DEAL_DONE_ANIMATION, 0);

    /* on this path the caller sees the flags left by SetScreenFade */
    call_SetScreenFade_result_battle_dealChipsOnFadeIn fade = call_SetScreenFade_battle_dealChipsOnFadeIn(DEAL_FADE_MODE, DEAL_FADE_SPEED);
    encode_flags_as_sum(fade.n, fade.z, fade.c, fade.v, &result.flag_lhs, &result.flag_rhs);
    return result;
}

/* battle_dealChipsOnFadeIn(r5 = object) -> r4 = animation step, flags */
Next battle_dealChipsOnFadeIn(void) {
    DealChipsResult result = deal_chips_on_fade_in(G(SubMenu, R5));
    R4 = result.step;
    SET_FLAGS_ADD(result.flag_lhs, result.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── t1_waitObjectsDoneThenChatbox ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runTableScriptFromObj_812B3FC_result;
/* register form: generated wrapper: chatbox_runTableScriptFromObj_812B3FC has no typed C interface yet */
static inline call_chatbox_runTableScriptFromObj_812B3FC_result call_chatbox_runTableScriptFromObj_812B3FC(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runTableScriptFromObj_812B3FC);
    return (call_chatbox_runTableScriptFromObj_812B3FC_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* The three object slots waited on. Each word is a pointer with a flag in bit 31. */
#define OBJECT_SLOTS_SIZE 0xC
#define SLOT_FLAG         0x80000000u

typedef struct {
    u32 r0, r1, r4, r6;
    u32 nzValue;   /* last value the original tested; gives N and Z */
    u32 cvOperand; /* adding this to itself gives the original's C and V */
} WaitResult;

/* An operand x for which the addition x + x produces exactly these C and V flags. */
static u32 operand_for_carry_overflow(u32 carry, u32 overflow) {
    return (carry << 31) | ((carry ^ overflow) << 30);
}

/* Cutscene/textbox step: wait until none of the three objects is still busy (byte +7),
 * then clear the flag bit on their slots and start the chatbox script.
 * `overflow` is the V flag on entry, which survives if the first object is busy. */
static WaitResult wait_objects_done_then_chatbox(SubMenu *state, u32 overflow) {
    WaitResult out;
    u32 offset;

    for (offset = 0; offset < OBJECT_SLOTS_SIZE; offset += 4) {
        Rec_wait_objects_done_then_chatbox_object *object = G(Rec_wait_objects_done_then_chatbox_object, unk_20251A0[offset / sizeof(*unk_20251A0)] & ~SLOT_FLAG);
        u32 busy = object->unk_07;

        if (busy != 0) {
            out.r0 = busy;
            out.r1 = SLOT_FLAG;
            out.r4 = A_unk_20251A0;
            out.r6 = offset;
            out.nzValue = busy;
            /* C is clear; V is clear too once a slot comparison has run */
            out.cvOperand = operand_for_carry_overflow(0, offset == 0 ? overflow : 0);
            return out;
        }
    }

    for (offset = 0; offset < OBJECT_SLOTS_SIZE; offset += 4) {
        u32 *slot = &unk_20251A0[offset / sizeof(*unk_20251A0)];
        *slot = *slot & ~SLOT_FLAG;
    }

    state->JumpOffset03 = 8;
    call_chatbox_runTableScriptFromObj_812B3FC_result script =
        call_chatbox_runTableScriptFromObj_812B3FC(A_unk_20251A0, (u32)(uintptr_t)state);

    /* the script runner may change r5, so use the value it returns */
    u32 flags = LD8(script.r5 + 0x1B) & ~1u;
    ST8(script.r5 + 0x1B, flags);

    out.r0 = 1;
    out.r1 = flags;
    out.r4 = script.r4;
    out.r6 = OBJECT_SLOTS_SIZE; /* the slot offset left over from the clearing loop */
    out.nzValue = flags;
    out.cvOperand = operand_for_carry_overflow(script.c, script.v);
    return out;
}

/* t1_waitObjectsDoneThenChatbox(r5 = state) -> r0, r1, r4, r6, flags */
Next t1_waitObjectsDoneThenChatbox(void) {
    WaitResult result = wait_objects_done_then_chatbox(G(SubMenu, R5), OVERFLOW_FLAG());
    R0 = result.r0;
    R1 = result.r1;
    R4 = result.r4;
    R6 = result.r6;
    SET_FLAGS_ADD(result.cvOperand, result.cvOperand);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_aiMenuRunPhaseStep_8129A98 ── */
typedef struct {
    u32 updateResult;
    u32 updateArg;
    u32 updateData;
    u32 updateState;
    u32 menuState;
    u32 object;
    u32 battleContext;
    u32 menuContext;
    u32 savedContext;
    u32 sceneContext;
    u32 toolkit;
    u32 frameContext;
    u32 scratch;
    bool z, n, c, v;
} call_sub_812B25C_result_sub_8129A98;

/* register form: generated wrapper: battle_runFrameUpdate has no typed C interface yet */
static inline call_sub_812B25C_result_sub_8129A98 call_sub_812B25C_sub_8129A98(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runFrameUpdate);
    return (call_sub_812B25C_result_sub_8129A98){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define AI_STEP_TABLE A_off_8129AB0

enum {
    AI_MENU_FRAME_COMMAND = 0x12
};

typedef struct {
    u32 menuState;
    u32 object;
    u32 battleContext;
} PhaseHandlerResult;

/* register form: indirect call through the jump table at off_8129AB0. */
static PhaseHandlerResult run_phase_handler(u32 handler, u32 phase,
                                            u32 r4, u32 r5, u32 r6,
                                            u32 r7, u32 r10) {
    R0 = handler;
    R1 = phase;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R10 = r10;
    GUEST_CALL_ADDR(handler);
    PhaseHandlerResult left = { R4, R5, R6 };
    return left;
}

/* Run the opponent's menu phase, then advance the battle frame. */
static void battle_ai_step(u32 menuState, ObjectHeader *obj, u32 objectAddress,
                           u32 battleContext, u32 menuContext,
                           const u32 *phaseHandlers) {
    /* The phase is a byte offset into the table of Thumb addresses. */
    u32 phase = obj->ListIndex;
    u32 handler = phaseHandlers[phase / sizeof(*phaseHandlers)];

    PhaseHandlerResult next = run_phase_handler(handler, phase, menuState,
                                                objectAddress, battleContext,
                                                menuContext, A_eToolkit);

    /* The phase handler may select a different object and menu state. */
    call_sub_812B25C_sub_8129A98(AI_MENU_FRAME_COMMAND, next.menuState,
                                 next.object, next.battleContext);
}

Next battle_aiMenuRunPhaseStep_8129A98(void) {
    battle_ai_step(R4, G(ObjectHeader, R5), R5, R6, R7, G(u32, AI_STEP_TABLE));
    RETURN_TO_CALLER();
}

/* ── decideBattleAction_8129AC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; SubMenu *r5; u32 r6, r7; } call_battleObject_advanceChipAnimFrames_812B318_result_decideBattleAction_8129AC8;
/* register form: generated wrapper: battleObject_advanceChipAnimFrames_812B318 has no typed C interface yet */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_decideBattleAction_8129AC8 call_battleObject_advanceChipAnimFrames_812B318_decideBattleAction_8129AC8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_advanceChipAnimFrames_812B318);
    return (call_battleObject_advanceChipAnimFrames_812B318_result_decideBattleAction_8129AC8){ R0, R1, R2, R3, G(SubMenu, R5), R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_sub_812B218_result;
/* register form: generated wrapper: sub_812B218 has no typed C interface yet */
static inline call_sub_812B218_result call_sub_812B218(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_812B218);
    return (call_sub_812B218_result){ R0, R1, R2, R3, R5, R6, R7 };
}

typedef struct { u32 r2, r5; bool v; } call_sprite_setEntityAnimation_result;
/* register form: generated wrapper: sprite_setEntityAnimation has no typed C interface yet */
static inline call_sprite_setEntityAnimation_result call_sprite_setEntityAnimation(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_setEntityAnimation);
    return (call_sprite_setEntityAnimation_result){ R2, R5, OVERFLOW_FLAG() };
}

/* Caller-visible result registers of decideBattleAction_8129AC8. */
typedef struct {
    u32 r5;
    u32 r6;
} BattleActionRegs;

/* Advances the chip animation of a battle object. If the chip has finished and
 * the advance reports state 2, marks the object as done and plays the entity
 * animation. Otherwise runs the follow-up update. The original's push/pop
 * restores r4 on return, so r4 is not part of the result. */
static BattleActionRegs decide_battle_action(SubMenu *battleObject) {
    call_battleObject_advanceChipAnimFrames_812B318_result_decideBattleAction_8129AC8 advance =
        call_battleObject_advanceChipAnimFrames_812B318_decideBattleAction_8129AC8(battleObject->AnimArg, (uintptr_t)battleObject);
    BattleActionRegs out;

    out.r5 = (u32)(uintptr_t)advance.r5;
    out.r6 = advance.r6;

    /* Nothing more to do unless the advance reported a result. */
    if (advance.r1 == 0)
        return out;

    if (advance.r2 == 2) {
        /* Mark the object as finished and play the entity animation. */
        advance.r5->JumpOffset03 = 4;
        out.r5 = call_sprite_setEntityAnimation(2, 0).r5;
    } else {
        call_sub_812B218_result follow_up = call_sub_812B218((u32)(uintptr_t)advance.r5);
        out.r5 = follow_up.r5;
        out.r6 = follow_up.r6;
    }
    return out;
}

/* decideBattleAction_8129AC8: r5 -> r5, r6 (r4 is restored by the original's pop) */
Next decideBattleAction_8129AC8(void) {
    BattleActionRegs regs = decide_battle_action(G(SubMenu, R5));
    R5 = regs.r5;
    R6 = regs.r6;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScriptIfSlotsFree ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; SubMenu *r5; bool c, v; } call_sub_812B3B4_result_chatbox_runScriptIfSlotsFree;
/* register form: generated wrapper: chatbox_runObjectScriptFromTable_812B3B4 has no typed C interface yet */
static inline call_sub_812B3B4_result_chatbox_runScriptIfSlotsFree call_sub_812B3B4_chatbox_runScriptIfSlotsFree(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runObjectScriptFromTable_812B3B4);
    return (call_sub_812B3B4_result_chatbox_runScriptIfSlotsFree){ R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SCRIPT_SLOTS      A_unk_20251A0  /* two pointer words */
#define SCRIPT_SLOT_COUNT 2
#define SCRIPT_SLOT_FLAG  0x80000000u    /* top bit of a slot word, not part of the pointer */

/* Once neither script slot's object is busy (byte +7 is zero), clear the slots'
 * flag bits, put the chatbox in state 8 and run chatbox_runObjectScriptFromTable_812B3B4 on it. */
static void run_script_if_slots_free(SubMenu *chatbox) {
    for (u32 i = 0; i < SCRIPT_SLOT_COUNT; i++) {
        Rec_run_script_if_slots_free_object *object = G(Rec_run_script_if_slots_free_object, unk_20251A0[i] & ~SCRIPT_SLOT_FLAG);
        if (object->unk_07 != 0)
            return;
    }

    for (u32 i = 0; i < SCRIPT_SLOT_COUNT; i++) {
        u32 *slot = &unk_20251A0[i];
        *slot = *slot & ~SCRIPT_SLOT_FLAG;
    }

    chatbox->JumpOffset03 = 8;
    /* the callee may move r5; the flag below is cleared through the returned pointer */
    chatbox = call_sub_812B3B4_chatbox_runScriptIfSlotsFree(SCRIPT_SLOTS, (u32)(uintptr_t)chatbox).r5;
    chatbox->MenuFlags = chatbox->MenuFlags & ~1u;
}

/* chatbox_runScriptIfSlotsFree(r5 = chatbox); r4, r5 and r6 are left as on entry */
Next chatbox_runScriptIfSlotsFree(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    run_script_if_slots_free(G(SubMenu, entry_r5));
    R4 = entry_r4;  /* the call to chatbox_runObjectScriptFromTable_812B3B4 changes r4 and r5 */
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_submenuTickInput_8129B34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_8129B34(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r0, r2, r3, r4; SubMenu *r5; u32 r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result call_menu_moveCursorUpDown_811FA22(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result){ R0, R2, R3, R4, G(SubMenu, R5), R6, R7, R10 };
}

typedef struct { u32 r2, r3, r4, r5, r6; bool c, v; } call_sub_812B3B4_result;
/* register form: generated wrapper: chatbox_runObjectScriptFromTable_812B3B4 has no typed C interface yet */
static inline call_sub_812B3B4_result call_sub_812B3B4(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runObjectScriptFromTable_812B3B4);
    return (call_sub_812B3B4_result){ R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

typedef struct { u32 r2, r3, r4; BattleObject *r5; u32 r6, r7, r10; bool c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R2, R3, R4, G(BattleObject, R5), R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6; } call_battle_selectTarget_812B414_result;
/* register form: generated wrapper: battle_selectTarget_812B414 has no typed C interface yet */
static inline call_battle_selectTarget_812B414_result call_battle_selectTarget_812B414(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_selectTarget_812B414);
    return (call_battle_selectTarget_812B414_result){ R4, R5, R6 };
}

/* Guest r4, r5, r6 after one frame of the battle submenu. */
typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
} SubmenuRegs;

/* One frame of the battle submenu: up/down moves the cursor, A confirms,
 * B cancels. r4 is passed through because the fade-wait exit leaves it
 * unchanged. Returns the guest r4, r5, r6 the original leaves behind. */
static SubmenuRegs battle_submenu_frame(u32 r4, SubMenu *r5, u32 r6, u32 r7, Toolkit *toolkit) {
    SubmenuRegs regs;
    regs.r4 = r4;
    regs.r5 = (u32)(uintptr_t)r5;
    regs.r6 = r6;

    /* Do nothing while a screen fade is running. */
    if (call_IsScreenFadeActive_sub_8129B34())
        return regs;

    /* Read the pressed-button mask and the current cursor, then run the cursor logic. */
    u32 pressed = toolkit->JoypadPtr->Pressed;
    u32 cursor = r5->RowIndex;
    call_menu_moveCursorUpDown_811FA22_result menu =
        call_menu_moveCursorUpDown_811FA22(pressed, 2, 1, cursor, cursor, (u32)(uintptr_t)r5, r6, r7);

    if (menu.r4 != menu.r0) {
        /* The cursor moved: save it and refresh the submenu. */
        menu.r5->RowIndex = menu.r0;
        call_sub_812B3B4_result refreshed = call_sub_812B3B4(menu.r4, (u32)(uintptr_t)menu.r5);
        regs.r4 = refreshed.r4;
        regs.r5 = refreshed.r5;
        regs.r6 = refreshed.r6;
        return regs;
    }

    /* The cursor did not move, so the state passes through the menu call. */
    regs.r4 = menu.r4;
    regs.r5 = (u32)(uintptr_t)menu.r5;
    regs.r6 = menu.r6;

    /* A: confirm. Play the select sound and open the target picker. */
    if (!call_IsButtonPressed(JOYPAD_A)) {
        call_PlaySoundEffect_result select_sound =
            call_PlaySoundEffect(SOUND_MENU_SELECT, menu.r2);
        call_battle_selectTarget_812B414_result target =
            call_battle_selectTarget_812B414(select_sound.r4, (u32)(uintptr_t)select_sound.r5);
        regs.r4 = target.r4;
        regs.r5 = target.r5;
        regs.r6 = target.r6;
        return regs;
    }

    /* B: cancel. Play the exit sound and set up the cancel state. */
    if (call_IsButtonPressed(JOYPAD_B))
        return regs;

    call_PlaySoundEffect_result cancel_sound =
        call_PlaySoundEffect(SOUND_EXIT_SUBMENU, menu.r2);
    cancel_sound.r5->ListIndex = 0x0C;
    cancel_sound.r5->ContactPanelOffsetX = 0;
    cancel_sound.r5->MoveToFuturePanelStepTimer = 0;
    cancel_sound.r5->PanelShiftCounter = cancel_sound.r5->PanelShiftCounter | 1;
    regs.r4 = cancel_sound.r4;
    regs.r5 = (u32)(uintptr_t)cancel_sound.r5;
    regs.r6 = cancel_sound.r6;
    return regs;
}

/* battle_submenuTickInput_8129B34: one frame of the battle submenu.
 * R4 is read here (not a declared input) so the fade-wait exit can return it unchanged. */
Next battle_submenuTickInput_8129B34(void) {
    SubmenuRegs regs = battle_submenu_frame(R4, G(SubMenu, R5), R6, R7, G(Toolkit, R10));
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    RETURN_TO_CALLER();
}

/* ── chipSelectInit_8129B90 ── */
/* chip-use state and chip-select field values used by chipSelectInit_8129B90 */
enum {
    CHIP_USE_STATE_SELECT_REQUEST = 2,
    CHIP_SELECT_CONTACT_OFFSET = 3,
    CHIP_SELECT_OBJECT_TYPE = 4,
    CHIP_SELECT_LIST_INDEX = 0x10,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 animation_still_running;
    u32 callee_temp_a;
    u32 callee_temp_b;
    u32 callee_temp_c;
    u32 callee_temp_d;
    u32 battle_object;
    u32 callee_temp_e;
    u32 callee_temp_f;
} call_battleObject_advanceChipAnimFrames_812B318_result_chipSelectInit_8129B90;
/* register form: generated wrapper: battleObject_advanceChipAnimFrames_812B318 has no typed C interface yet */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_chipSelectInit_8129B90 call_battleObject_advanceChipAnimFrames_812B318_chipSelectInit_8129B90(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_advanceChipAnimFrames_812B318);
    return (call_battleObject_advanceChipAnimFrames_812B318_result_chipSelectInit_8129B90){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

/* chipSelectInit_8129B90: 08129B90-08129BB0 THUMB, bn6f asm33.s:13898 */

/* Ask the battle object's chip animation for one frame (chip-use state: select
 * request). If the animation is still running, the object is left alone.
 * Otherwise, set up the chip-select fields on the object. */
static void chip_select_init(BattleObject *obj) {
    call_battleObject_advanceChipAnimFrames_812B318_result_chipSelectInit_8129B90 anim =
        call_battleObject_advanceChipAnimFrames_812B318_chipSelectInit_8129B90(
            CHIP_USE_STATE_SELECT_REQUEST, (uintptr_t)obj);

    if (anim.animation_still_running != 0)
        return;

    obj->ContactOffsetY = CHIP_SELECT_CONTACT_OFFSET;
    obj->Type = CHIP_SELECT_OBJECT_TYPE;
    obj->ListIndex = CHIP_SELECT_LIST_INDEX;
    obj->PanelX = 0;
    obj->PanelY = 0;
}

/* chipSelectInit_8129B90: inputs r5; outputs r4 r5 r6 (left by the callee wrapper) */
Next chipSelectInit_8129B90(void) {
    chip_select_init(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8129BB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sub_812B218_result_sub_8129BB0;
/* register form: generated wrapper: sub_812B218 has no typed C interface yet */
static inline call_sub_812B218_result_sub_8129BB0 call_sub_812B218_sub_8129BB0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_812B218);
    return (call_sub_812B218_result_sub_8129BB0){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_setEntityAnimation_result_sub_8129BB0;
/* register form: generated wrapper: sprite_setEntityAnimation has no typed C interface yet */
static inline call_sprite_setEntityAnimation_result_sub_8129BB0 call_sprite_setEntityAnimation_sub_8129BB0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_setEntityAnimation);
    return (call_sprite_setEntityAnimation_result_sub_8129BB0){ R2, R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_sub_8129BB0;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8129BB0 call_SetScreenFade_sub_8129BB0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8129BB0){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Entrance sequence for a battle entity: run sub_812B218 twice, then set the
 * entity state, set status bit 0x10, play animation 2 and start a screen fade. */
static void begin_entity_entrance(SubMenu *entity) {
    /* The original's loop counter starts at 2 and runs the body twice. */
    for (u32 pass = 0; pass < 2; pass++)
        call_sub_812B218_sub_8129BB0((u32)(uintptr_t)entity);

    entity->JumpOffset03 = 0x14;                              /* entity state = 0x14 */
    entity->MenuFlags = entity->MenuFlags | 0x10;      /* set status bit 0x10 */

    call_sprite_setEntityAnimation_sub_8129BB0(2, 0);               /* play animation 2 */
    call_SetScreenFade_sub_8129BB0(8, 0x10);                        /* fade effect 8, param 0x10 */
}

/* sub_8129BB0(r5 = entity) -> flags and r0..r3, r5 from SetScreenFade.
 * r4 is saved on entry and restored on exit, as the original's push/pop does. */
Next sub_8129BB0(void) {
    u32 saved_r4 = R4;
    begin_entity_entrance(G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sub_8129BDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { SubMenu *r5; } call_SetScreenFade_result_sub_8129BDC;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8129BDC call_SetScreenFade_sub_8129BDC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8129BDC){ G(SubMenu, R5) };
}

typedef struct { u32 r2, r3; SubMenu *r5; bool c, v; } call_chatbox_runObjectScriptFromTable_812B3B4_result;
/* register form: generated wrapper: chatbox_runObjectScriptFromTable_812B3B4 has no typed C interface yet */
static inline call_chatbox_runObjectScriptFromTable_812B3B4_result call_chatbox_runObjectScriptFromTable_812B3B4(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runObjectScriptFromTable_812B3B4);
    return (call_chatbox_runObjectScriptFromTable_812B3B4_result){ R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SCRIPT_SLOTS_sub_8129BDC        A_unk_20251A0
#define SCRIPT_SLOTS_SIZE   8            /* two word-sized slots */
#define SLOT_FLAG_BIT       0x80000000u  /* top bit of a slot word, not part of the pointer */

typedef struct {
    u32 r0;
    u32 r1;
    u32 flagValue;          /* value that N and Z reflect */
    u32 addLhs, addRhs;     /* an addition that yields the final C and V */
} FadeStartResult;

/* Choose operands whose addition produces the given carry and overflow flags. */
static void set_carry_overflow_operands(FadeStartResult *result, bool carry, bool overflow) {
    if (carry) {
        result->addLhs = overflow ? 0x80000000u : 0xFFFFFFFFu;
        result->addRhs = overflow ? 0x80000000u : 1;
    } else {
        result->addLhs = overflow ? 0x7FFFFFFFu : 0;
        result->addRhs = overflow ? 1 : 0;
    }
}

/* Once neither script slot is busy, clear the slots' top bits, advance the
 * object's state, start a screen fade and run the chatbox object script. */
static FadeStartResult start_fade_when_scripts_idle(SubMenu *object, bool entryOverflow) {
    FadeStartResult result;
    u32 offset;

    for (offset = 0; offset < SCRIPT_SLOTS_SIZE; offset += 4) {
        Rec_start_fade_when_scripts_idle_script *script = G(Rec_start_fade_when_scripts_idle_script, unk_20251A0[offset / sizeof(*unk_20251A0)] & ~SLOT_FLAG_BIT);
        u32 busy = LD8((u32)(uintptr_t)script + 7);

        if (busy != 0) {
            result.r0 = busy;
            result.r1 = SLOT_FLAG_BIT;
            result.flagValue = busy;
            /* V is untouched on the first slot; the loop compare clears it after that. */
            set_carry_overflow_operands(&result, false, offset == 0 ? entryOverflow : false);
            return result;
        }
    }

    for (offset = 0; offset < SCRIPT_SLOTS_SIZE; offset += 4) {
        u32 slot = unk_20251A0[offset / sizeof(*unk_20251A0)];
        unk_20251A0[offset / sizeof(*unk_20251A0)] = slot & ~SLOT_FLAG_BIT;
    }

    object->JumpOffset03 = 8;
    object = call_SetScreenFade_sub_8129BDC(8, 0x10).r5;

    call_chatbox_runObjectScriptFromTable_812B3B4_result script =
        call_chatbox_runObjectScriptFromTable_812B3B4(SCRIPT_SLOTS_sub_8129BDC, (u32)(uintptr_t)object);
    object = script.r5;

    u32 objectFlags = object->MenuFlags & ~1u;
    object->MenuFlags = objectFlags;

    result.r0 = 1;
    result.r1 = objectFlags;
    result.flagValue = objectFlags;
    set_carry_overflow_operands(&result, script.c, script.v);
    return result;
}

/* sub_8129BDC(r5 = object) -> r0, r1, flags; the caller's r4 is kept */
Next sub_8129BDC(void) {
    u32 callerR4 = R4;
    FadeStartResult result = start_fade_when_scripts_idle(G(SubMenu, R5), OVERFLOW_FLAG());
    R0 = result.r0;
    R1 = result.r1;
    R4 = callerR4;
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── sub_8129C28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_812B25C_result_sub_8129C28;
/* register form: generated wrapper: battle_runFrameUpdate has no typed C interface yet */
static inline call_sub_812B25C_result_sub_8129C28 call_sub_812B25C_sub_8129C28(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runFrameUpdate);
    return (call_sub_812B25C_result_sub_8129C28){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_8129C28 — one step of a state machine.
 * The state byte at [r5+3] selects a handler from the table at off_8129C40.
 * The handler runs with r0 = its own (Thumb) address and r1 = the state index.
 * When it returns, battle_runFrameUpdate(0x13) is called with the handler's leftover
 * r4/r5/r6, and that call's register results are the results of the step. */

/* The dispatch handlers' leftover r4/r5/r6, which feed the follow-up call. */
typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
} HandlerRegs;

/* register form: indirect call through a code address (mov lr, pc; bx r0);
 * the handler addresses only exist in the table at off_8129C40, so no
 * generated wrapper covers them. Runs the Thumb handler at `handler` and
 * reads back the guest r4/r5/r6 it leaves behind. */
static HandlerRegs run_state_handler_sub_8129C28(u32 handler, u32 index) {
    HandlerRegs left;
    R0 = handler;
    R1 = index;
    GUEST_CALL_ADDR(handler);
    left.r4 = R4;
    left.r5 = R5;
    left.r6 = R6;
    return left;
}

/* Output registers of the whole step that callers observe. */
typedef struct {
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
} StepResult;

/* Typed body of sub_8129C28. r7 and r10 are only listed so their entry
 * values stay live: this function never touches the guest registers it
 * does not write, so they flow through untouched (r10 reaches
 * battle_runFrameUpdate unchanged, as the original requires). */
static StepResult sub_8129C28_step(u32 r4, SubMenu *r5, u32 r6, u32 r7, u32 r10) {
    StepResult out;

    /* Dispatch on the current state. */
    u32 index = r5->JumpOffset03;
    u32 handler = off_8129C40[index / sizeof(*off_8129C40)];
    HandlerRegs left = run_state_handler_sub_8129C28(handler, index);

    /* Tail work: battle_runFrameUpdate(0x13) with the handler's register state. */
    call_sub_812B25C_result_sub_8129C28 tail =
        call_sub_812B25C_sub_8129C28(0x13, left.r4, left.r5, left.r6);

    out.r5 = tail.r5;
    out.r8 = tail.r8;
    out.r9 = tail.r9;
    out.r10 = tail.r10;
    out.r11 = tail.r11;
    out.r12 = tail.r12;
    return out;
}

Next sub_8129C28(void) {
    StepResult out = sub_8129C28_step(R4, G(SubMenu, R5), R6, R7, R10);
    R5 = out.r5;
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceChipAnimStep_8129C74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; SubMenu *r5; u32 r6, r7; } call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129C74;
/* register form: generated wrapper: battleObject_advanceChipAnimFrames_812B318 has no typed C interface yet */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129C74 call_battleObject_advanceChipAnimFrames_812B318_sub_8129C74(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_advanceChipAnimFrames_812B318);
    return (call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129C74){ R1, R2, G(SubMenu, R5), R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_sub_812B218_result_sub_8129C74;
/* register form: generated wrapper: sub_812B218 has no typed C interface yet */
static inline call_sub_812B218_result_sub_8129C74 call_sub_812B218_sub_8129C74(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_812B218);
    return (call_sub_812B218_result_sub_8129C74){ R0, R1, R2, R3, R5, R6, R7 };
}

typedef struct { u32 r2, r5; bool v; } call_sprite_setEntityAnimation_result_sub_8129C74;
/* register form: generated wrapper: sprite_setEntityAnimation has no typed C interface yet */
static inline call_sprite_setEntityAnimation_result_sub_8129C74 call_sprite_setEntityAnimation_sub_8129C74(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_setEntityAnimation);
    return (call_sprite_setEntityAnimation_result_sub_8129C74){ R2, R5, OVERFLOW_FLAG() };
}

/* Result of update_chip_animation: r5 and r6 at exit.
 * r4 is not written: the original's epilogue `pop {r4,pc}` restores the entry value. */
typedef struct {
    u32 r5;
    u32 r6;
} chip_anim_result;

/* Sprite animation id for a battle object whose kind byte (+2) is given. */
static u32 entity_animation_for_kind(u32 kind) {
    if (kind == 0x14)
        return 4;
    if (kind == 0x18)
        return 5;
    return 7;
}

/* Advances the chip animation of one battle object and, depending on its
 * state, either runs the other update path or switches its sprite animation.
 * Returns the object pointer in r5 and the r6 value left by the last call. */
static chip_anim_result update_chip_animation(SubMenu *battle_object) {
    call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129C74 adv;
    call_sub_812B218_result_sub_8129C74 sub_result;
    call_sprite_setEntityAnimation_result_sub_8129C74 sprite_result;
    chip_anim_result out;
    SubMenu *obj; u32 state, anim;

    /* Advance frames, using the byte at +0x1D as the first argument. */
    adv = call_battleObject_advanceChipAnimFrames_812B318_sub_8129C74(battle_object->AnimArg, (uintptr_t)battle_object);
    obj = adv.r5;
    out.r5 = (u32)(uintptr_t)obj;
    out.r6 = adv.r6;

    state = obj->RowLimit;

    /* State 2 with no remaining work (r1 == 0): nothing more to do. */
    if (state == 2 && adv.r1 == 0)
        return out;

    /* Advance result differs from the object's state: run the other update path. */
    if (adv.r2 != state) {
        sub_result = call_sub_812B218_sub_8129C74((u32)(uintptr_t)obj);
        out.r5 = sub_result.r5;
        out.r6 = sub_result.r6;
        return out;
    }

    /* Matching state: mark the object and set its sprite animation. */
    obj->JumpOffset03 = 4;
    anim = entity_animation_for_kind(obj->JumpOffset02);
    sprite_result = call_sprite_setEntityAnimation_sub_8129C74(anim, 0);
    out.r5 = sprite_result.r5;
    return out;
}

/* battleObject_advanceChipAnimStep_8129C74(r5 = battle object) -> r5, r6. r4 is left as it was on entry. */
Next battleObject_advanceChipAnimStep_8129C74(void) {
    chip_anim_result out = update_chip_animation(G(SubMenu, R5));
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseSlotsWhenIdle_8129CB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; bool c, v; } call_sub_812B3E4_result_sub_8129CB4;
/* register form: generated wrapper: chatbox_runObjectTableScript_812B3E4 has no typed C interface yet */
static inline call_sub_812B3E4_result_sub_8129CB4 call_sub_812B3E4_sub_8129CB4(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runObjectTableScript_812B3E4);
    return (call_sub_812B3E4_result_sub_8129CB4){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Release the slot table of one object. Each 4-byte table entry is a pointer whose
 * top bit is a tag. If any slot's target record has a non-zero byte at +7, the object
 * is busy and nothing changes. Otherwise the tags are cleared, the object's state is
 * set to 8, the follow-up routine runs, and bit 0 of the object's flag byte at +0x1B
 * is cleared. The caller's r4, r5 and r6 are restored on every path. */

typedef struct { u32 r4, r5, r6; } SlotTableRegs;

static SlotTableRegs release_object_slots(u32 saved_r4, SubMenu *obj, u32 saved_r6) {
    u32 limit = (u32)obj->RowLimit << 2;   /* slot count * 4 bytes */
    u32 table = A_unk_20251A0;
    u32 offset = 0;

    /* Bail out if any slot's record is busy. The body runs at least once. */
    do {
        Rec_release_object_slots_record *record = G(Rec_release_object_slots_record, LD32(table + offset) & 0x7FFFFFFF);
        if (record->unk_07 != 0)
            return (SlotTableRegs){ saved_r4, (u32)(uintptr_t)obj, saved_r6 };
        offset += 4;
    } while ((s32)offset < (s32)limit);

    /* Clear the tag bit on every slot pointer. */
    offset = 0;
    do {
        ST32(table + offset, LD32(table + offset) & 0x7FFFFFFF);
        offset += 4;
    } while ((s32)offset < (s32)limit);

    obj->JumpOffset03 = 8;

    {
        call_sub_812B3E4_result_sub_8129CB4 res = call_sub_812B3E4_sub_8129CB4(table, (u32)(uintptr_t)obj);
        /* Clear the busy bit of the object as returned by the callee. */
        ST8(res.r5 + 0x1B, LD8(res.r5 + 0x1B) & ~1u);
    }

    return (SlotTableRegs){ saved_r4, (u32)(uintptr_t)obj, saved_r6 };
}

/* battleObject_releaseSlotsWhenIdle_8129CB4(r4, r5, r6 as saved by the caller) -> r4 r5 r6 (unchanged) */
Next battleObject_releaseSlotsWhenIdle_8129CB4(void) {
    SlotTableRegs regs = release_object_slots(R4, G(SubMenu, R5), R6);
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    RETURN_TO_CALLER();
}

/* ── menu_handleListInput_8129D00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result_sub_8129D00;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result_sub_8129D00 call_menu_moveCursorUpDown_811FA22_sub_8129D00(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result_sub_8129D00){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_sub_812B3E4_result;
/* register form: generated wrapper: chatbox_runObjectTableScript_812B3E4 has no typed C interface yet */
static inline call_sub_812B3E4_result call_sub_812B3E4(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runObjectTableScript_812B3E4);
    return (call_sub_812B3E4_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_8129D00(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_8129D00;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8129D00 call_PlaySoundEffect_sub_8129D00(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8129D00){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6; } call_sub_812B414_result_sub_8129D00;
/* register form: generated wrapper: battle_selectTarget_812B414 has no typed C interface yet */
static inline call_sub_812B414_result_sub_8129D00 call_sub_812B414_sub_8129D00(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_selectTarget_812B414);
    return (call_sub_812B414_result_sub_8129D00){ R4, R5, R6 };
}

/* menu_handleListInput_8129D00: handle joystick cursor movement and A/B confirm/back for a menu list. */

typedef struct {
    u32 r4, r5, r6, r10;
} sub_8129D00_result;

static sub_8129D00_result menu_handle_list_input(SubMenu *r5, u32 r6, u32 r7, Toolkit *r10) {
    /* Read the joypad pressed-this-frame bitmask via the toolkit pointer. */
    u32 joypad = r10->JoypadPtr->Pressed;
    /* List item count at byte offset 0x20; current cursor at byte offset 0x13. */
    u32 count  = r5->RowLimit;
    u32 cursor = r5->RowIndexPrev;

    /* Move the cursor (wrap enabled in r2).  The callee also returns r10 unchanged. */
    call_menu_moveCursorUpDown_811FA22_result_sub_8129D00 mc =
        call_menu_moveCursorUpDown_811FA22_sub_8129D00(joypad, count, 1, cursor, cursor, (u32)(uintptr_t)r5, r6, r7);
    u32 new_cursor = mc.r0;

    sub_8129D00_result res = { cursor, (u32)(uintptr_t)r5, r6, (uintptr_t)r10 };

    if (cursor != new_cursor) {
        /* Cursor moved: store new index and refresh whatever depends on it. */
        r5->RowIndexPrev = new_cursor;
        call_sub_812B3E4_result s = call_sub_812B3E4(cursor, (u32)(uintptr_t)r5);
        res.r4 = s.r4;
        res.r5 = s.r5;
        res.r6 = r6;      /* preserved – callee may have touched it */
        res.r10 = (uintptr_t)r10;    /* preserved */
    } else if (!call_IsButtonPressed_sub_8129D00(JOYPAD_A)) {
        /* Confirm: play select sound then let the target-chooser take over. */
        call_PlaySoundEffect_sub_8129D00(SOUND_MENU_SELECT, mc.r2);
        call_sub_812B414_result_sub_8129D00 s = call_sub_812B414_sub_8129D00(cursor, (u32)(uintptr_t)r5);
        res.r4 = s.r4;
        res.r5 = s.r5;
        res.r6 = r6;
        res.r10 = (uintptr_t)r10;
    } else if (!call_IsButtonPressed_sub_8129D00(JOYPAD_B)) {
        /* Back out: play exit sound, mark list as closing (offset 3 ← 0x0C),
         * clear two sub-fields at 0x1C/0x1E, and set bit-0 of the flag byte at 0x1B. */
        call_PlaySoundEffect_sub_8129D00(SOUND_EXIT_SUBMENU, mc.r2);
        r5->JumpOffset03 = 0x0C;
        r5->Unk_1c = 0;
        r5->NextIndex = 0;
        r5->MenuFlags = r5->MenuFlags | 1;
        /* r4 keeps the old cursor value – no callee touched it past this point. */
    }
    /* No button: fall through – all outputs equal the defaults above. */

    return res;
}

/* menu_handleListInput_8129D00(r5 = list base, r6 r7 r10 preserved) -> r4 r5 r6 r10 */
Next menu_handleListInput_8129D00(void) {
    sub_8129D00_result res = menu_handle_list_input(G(SubMenu, R5), R6, R7, G(Toolkit, R10));
    R4  = res.r4;
    R5  = res.r5;
    R6  = res.r6;
    R10 = res.r10;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepChipAnimAndReset_8129D58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129D58;
/* register form: generated wrapper: battleObject_advanceChipAnimFrames_812B318 has no typed C interface yet */
static inline call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129D58 call_battleObject_advanceChipAnimFrames_812B318_sub_8129D58(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_advanceChipAnimFrames_812B318);
    return (call_battleObject_advanceChipAnimFrames_812B318_result_sub_8129D58){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

/* Advance the battle object's chip animation by one step. If the animation
 * has not finished (non-zero result), return it unchanged. Otherwise reset
 * the object's state fields and return 0. */
static u32 advance_chip_anim_and_reset_when_done(SubMenu *battleObject) {
    u32 animResult = call_battleObject_advanceChipAnimFrames_812B318_sub_8129D58(
        battleObject->RowLimit, (uintptr_t)battleObject).r0;

    if (animResult != 0)
        return animResult;

    battleObject->AnimArg = 3;
    battleObject->JumpOffset02 = 8;
    battleObject->JumpOffset03 = 0;
    battleObject->RowIndexPrev = 0;
    return 0;
}

/* battleObject_stepChipAnimAndReset_8129D58(r5 = battle object) -> r0 (r4-r6 are left as the callee leaves them) */
Next battleObject_stepChipAnimAndReset_8129D58(void) {
    R0 = advance_chip_anim_and_reset_when_done(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_allocResourcesStepStateFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sub_812B218_result_object_allocResourcesStepStateFade;
/* register form: generated wrapper: sub_812B218 has no typed C interface yet */
static inline call_sub_812B218_result_object_allocResourcesStepStateFade call_sub_812B218_object_allocResourcesStepStateFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_812B218);
    return (call_sub_812B218_result_object_allocResourcesStepStateFade){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_setEntityAnimation_result_object_allocResourcesStepStateFade;
/* register form: generated wrapper: sprite_setEntityAnimation has no typed C interface yet */
static inline call_sprite_setEntityAnimation_result_object_allocResourcesStepStateFade call_sprite_setEntityAnimation_object_allocResourcesStepStateFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_setEntityAnimation);
    return (call_sprite_setEntityAnimation_result_object_allocResourcesStepStateFade){ R2, R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_object_allocResourcesStepStateFade;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_object_allocResourcesStepStateFade call_SetScreenFade_object_allocResourcesStepStateFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_object_allocResourcesStepStateFade){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fade step for an object's resource allocation. Runs the animation sub-step
 * once per count in obj+0x20 (at least once), normalizes the fade state at
 * obj+3, picks the animation from obj+2, sets the object's flag bit at
 * obj+0x1B, and starts the screen fade. The flags and r0-r3 are left by the
 * last wrapper call (SetScreenFade), as in the original. */
static void alloc_resources_step_state_fade(SubMenu *obj) {
    /* Count down from obj+0x20; the body runs at least once and repeats while
     * the signed count stays positive. */
    s32 remaining = obj->RowLimit;
    do {
        call_sub_812B218_object_allocResourcesStepStateFade((uintptr_t)obj);
        remaining--;
    } while (remaining > 0);

    /* obj+3: 0x2C -> 0x30, 0x20 -> 0x24, anything else -> 0x14. */
    u8 current = obj->JumpOffset03;
    u32 fadeState = 0x14;
    if (current == 0x2C)
        fadeState = 0x30;
    else if (current == 0x20)
        fadeState = 0x24;
    obj->JumpOffset03 = fadeState;

    /* obj+2: 0x14 -> animation 4, 0x18 -> animation 5, anything else -> 7. */
    u8 kind = obj->JumpOffset02;
    u32 animation = 7;
    if (kind == 0x14)
        animation = 4;
    else if (kind == 0x18)
        animation = 5;
    call_sprite_setEntityAnimation_object_allocResourcesStepStateFade(animation, 0);

    /* Set bit 0x10 in the object's flag byte. */
    obj->MenuFlags = obj->MenuFlags | 0x10;

    /* Start the screen fade (type 8, parameter 0x10). */
    call_SetScreenFade_object_allocResourcesStepStateFade(8, 0x10);
}

Next object_allocResourcesStepStateFade(void) {
    alloc_resources_step_state_fade(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_waitEntriesIdleThenFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5; bool v; } call_object_setAnimationFromState_result;
/* register form: generated wrapper: object_setAnimationFromState has no typed C interface yet */
static inline call_object_setAnimationFromState_result call_object_setAnimationFromState(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setAnimationFromState);
    return (call_object_setAnimationFromState_result){ R2, R5, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_chatbox_runObjectTableScript_812B3E4_result_object_waitEntriesIdleThenFade;
/* register form: generated wrapper: chatbox_runObjectTableScript_812B3E4 has no typed C interface yet */
static inline call_chatbox_runObjectTableScript_812B3E4_result_object_waitEntriesIdleThenFade call_chatbox_runObjectTableScript_812B3E4_object_waitEntriesIdleThenFade(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runObjectTableScript_812B3E4);
    return (call_chatbox_runObjectTableScript_812B3E4_result_object_waitEntriesIdleThenFade){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetScreenFade_result_object_waitEntriesIdleThenFade;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_object_waitEntriesIdleThenFade call_SetScreenFade_object_waitEntriesIdleThenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_object_waitEntriesIdleThenFade){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    WAIT_OBJ_STATE       = 0x03,  /* u8: the object's current state */
    WAIT_OBJ_FLAGS_1B    = 0x1B,  /* u8: bit 0 is cleared when the table script is run */
    WAIT_OBJ_ENTRY_COUNT = 0x20,  /* u8: number of entries in the list */
    WAIT_ENTRY_BUSY      = 0x07,  /* u8 in each entry's record: nonzero while busy */
};

#define WAIT_ENTRY_MARK 0x80000000u  /* top bit of a list entry's record pointer */

typedef struct {
    u32 r0, r1, r3;
    u32 nzValue;   /* value whose N/Z match the flags on return */
    u32 cvAddend;  /* x such that x + x gives the C/V flags on return */
} WaitEntriesResult;

/* Operand x for which x + x produces the given carry and overflow. */
static u32 doubling_operand_for_cv(bool carry, bool overflow) {
    return (carry << 31) | ((u32)(carry != overflow) << 30);
}

/* Wait until every listed entry is idle, then unmark the entries, move the
 * object to its next state and start a screen fade. */
static WaitEntriesResult wait_entries_idle_then_fade(u32 object) {
    call_object_setAnimationFromState_result anim = call_object_setAnimationFromState(object);
    SubMenu *obj = G(SubMenu, anim.r5);
    u32 listBytes = (u32)obj->RowLimit * 4;
    u32 offset = 0;
    WaitEntriesResult result;

    do {
        Rec_wait_entries_idle_then_fade_record *record = G(Rec_wait_entries_idle_then_fade_record, unk_20251A0[offset / sizeof(*unk_20251A0)] & ~WAIT_ENTRY_MARK);
        u32 busy = record->unk_07;
        if (busy != 0) {
            /* still waiting: try again next frame */
            bool overflow = offset == 0 && anim.v;  /* later entries follow a CMP that cannot overflow */
            result.r0 = busy;
            result.r1 = WAIT_ENTRY_MARK;
            result.r3 = WAIT_OBJ_ENTRY_COUNT;
            result.nzValue = busy;
            result.cvAddend = doubling_operand_for_cv(false, overflow);
            return result;
        }
        offset += 4;
    } while ((s32)offset < (s32)listBytes);

    offset = 0;
    do {
        u32 entry = unk_20251A0[offset / sizeof(*unk_20251A0)];
        unk_20251A0[offset / sizeof(*unk_20251A0)] = entry & ~WAIT_ENTRY_MARK;
        offset += 4;
    } while ((s32)offset < (s32)listBytes);

    if (obj->JumpOffset03 == 0x30) {
        obj->JumpOffset03 = 0x28;
        obj = G(SubMenu, call_chatbox_runObjectTableScript_812B3E4_object_waitEntriesIdleThenFade(A_unk_20251A0, (u32)(uintptr_t)obj).r5);
        obj->MenuFlags = obj->MenuFlags & ~1;
    } else {
        obj->JumpOffset03 = 0x18;
    }

    call_SetScreenFade_result_object_waitEntriesIdleThenFade fade = call_SetScreenFade_object_waitEntriesIdleThenFade(8, 0x10);
    result.r0 = fade.r0;
    result.r1 = fade.r1;
    result.r3 = fade.r3;
    result.nzValue = fade.n ? 0x80000000u : (fade.z ? 0u : 1u);
    result.cvAddend = doubling_operand_for_cv(fade.c, fade.v);
    return result;
}

/* object_waitEntriesIdleThenFade(r5 = object) */
Next object_waitEntriesIdleThenFade(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    WaitEntriesResult result = wait_entries_idle_then_fade(savedR5);
    R0 = result.r0, R1 = result.r1, R3 = result.r3;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    SET_FLAGS_ADD(result.cvAddend, result.cvAddend);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── npc_showStateDialogue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_npc_showStateDialogue;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_npc_showStateDialogue call_IsScreenFadeActive_npc_showStateDialogue(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_npc_showStateDialogue){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_npc_showStateDialogue;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_npc_showStateDialogue call_chatbox_runScript_803FD9C_on_eTextScript201BA20_npc_showStateDialogue(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_npc_showStateDialogue){ R1, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* npc_showStateDialogue: if no screen fade is running, show the dialogue
 * for this NPC's state byte (the script id comes from the table at
 * A_byte_8129E48), then set the NPC's byte at +3 to 0x1C.
 *
 * Flags: on the fade path the original keeps IsScreenFadeActive's flags
 * (Z set). Otherwise the last flag-setting instruction is MOVS r0,#0x1C,
 * so N and Z come from 0x1C. This adapter sets N and Z only. */

typedef struct {
    u32 r0_out;        /* value of r0 on return */
    u32 flags_value;   /* value whose N and Z flags the adapter sets */
} DialogueResult;

static DialogueResult show_state_dialogue(SubMenu *npc, u32 script_context) {
    DialogueResult result;
    call_IsScreenFadeActive_result_npc_showStateDialogue fade = call_IsScreenFadeActive_npc_showStateDialogue();

    if (fade.z) {
        /* A fade is running: nothing to show. r0 is the fade check's,
         * and Z is set (N clear). */
        result.r0_out = fade.r0;
        result.flags_value = 0;
        return result;
    }

    /* The script id is the state byte at npc+0x22, looked up in the table. */
    u32 state = npc->CursorAPrev & 0xFF;
    u32 script_id = byte_8129E48[state];
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_npc_showStateDialogue(script_id, script_context, (uintptr_t)npc);

    npc->JumpOffset03 = 0x1C;
    result.r0_out = 0x1C;
    result.flags_value = 0x1C;   /* MOVS r0,#0x1C: N and Z clear */
    return result;
}

Next npc_showStateDialogue(void) {
    DialogueResult result = show_state_dialogue(G(SubMenu, R5), R4);
    R0 = result.r0_out;
    SET_FLAGS_NZ(result.flags_value);
    RETURN_TO_CALLER();
}

/* ── npc_talkIfFlagSet ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_npc_talkIfFlagSet;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_npc_talkIfFlagSet call_chatbox_mask_eFlags2009F38_npc_talkIfFlagSet(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_npc_talkIfFlagSet){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4; SubMenu *r5; u32 r6, r7; bool c, v; } call_chatbox_runObjectTableScript_812B3E4_result;
/* register form: generated wrapper: chatbox_runObjectTableScript_812B3E4 has no typed C interface yet */
static inline call_chatbox_runObjectTableScript_812B3E4_result call_chatbox_runObjectTableScript_812B3E4(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runObjectTableScript_812B3E4);
    return (call_chatbox_runObjectTableScript_812B3E4_result){ R2, R3, R4, G(SubMenu, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define TALK_CHATBOX_FLAG   8   /* chatbox flag that must be set for the NPC to react */
#define NPC_STATE_NO_TALK   9   /* low byte of the NPC's halfword at +0x22 that blocks talking */
#define NPC_ACTION_TALKING  8   /* value stored at +0x3 when the talk script starts */

typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;    /* value whose N/Z flags the function ends with */
} TalkResult;

/* register form: the original's `cmp state, #9` sets C and V, which stay live on the early
 * exit, while the flag-not-set exit must keep the caller's C and V. The adapter cannot
 * express that without branching, so the compare's flags are set at the point of the cmp. */
static void set_state_compare_flags(u32 state) {
    SET_FLAGS_CMP(state, NPC_STATE_NO_TALK);
}

/* If the chatbox talk flag is set and the NPC's state allows it, switch the NPC to talking,
 * run its chatbox script and clear bit 0 of its byte at +0x1B. */
static TalkResult talk_if_flag_set(u32 r4, SubMenu *npc) {
    call_chatbox_mask_eFlags2009F38_result_npc_talkIfFlagSet flag = call_chatbox_mask_eFlags2009F38_npc_talkIfFlagSet(TALK_CHATBOX_FLAG);
    if (flag.z)
        return (TalkResult){ flag.r0, flag.r1, 0 };

    u32 state = npc->CursorAPrev & 0xFF;
    set_state_compare_flags(state);
    if (state == NPC_STATE_NO_TALK)
        return (TalkResult){ state, 0xFF, 0 };

    npc->JumpOffset03 = NPC_ACTION_TALKING;
    /* the script may move r5, so keep using the one it returns */
    npc = call_chatbox_runObjectTableScript_812B3E4(r4, (u32)(uintptr_t)npc).r5;

    u32 bits = npc->MenuFlags & ~1u;
    npc->MenuFlags = bits;
    return (TalkResult){ 1, bits, bits };
}

/* npc_talkIfFlagSet(r4, r5 = npc) -> r0, r1, flags */
Next npc_talkIfFlagSet(void) {
    TalkResult result = talk_if_flag_set(R4, G(SubMenu, R5));
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── object_allClearedRunScriptFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5; bool v; } call_object_setAnimationFromState_result_object_allClearedRunScriptFade;
/* register form: generated wrapper: object_setAnimationFromState has no typed C interface yet */
static inline call_object_setAnimationFromState_result_object_allClearedRunScriptFade call_object_setAnimationFromState_object_allClearedRunScriptFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setAnimationFromState);
    return (call_object_setAnimationFromState_result_object_allClearedRunScriptFade){ R2, R5, OVERFLOW_FLAG() };
}

u32 run_table_script(u32 text_context, Chatbox *chatbox, u32 chatbox_addr);
/* generated wrapper: chatbox_runTableScriptFromObj_812B3FC calls its typed function run_table_script directly (C values, no guest registers) */
static inline void call_chatbox_runTableScriptFromObj_812B3FC_object_allClearedRunScriptFade(u32 text_context, Chatbox *r5) {
    run_table_script(text_context, r5, (u32)(uintptr_t)r5);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetScreenFade_result_object_allClearedRunScriptFade;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_object_allClearedRunScriptFade call_SetScreenFade_object_allClearedRunScriptFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_object_allClearedRunScriptFade){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r3;
    u32 cmp_left;
    u32 cmp_right;
} AllClearedResult;

/* Encode carry and overflow as the operands of a single comparison. */
static AllClearedResult all_cleared_result(u32 r3, bool carry, bool overflow) {
    AllClearedResult result;
    result.r3 = r3;
    if (overflow) {
        result.cmp_left = carry ? 0x80000000u : 0x7FFFFFFFu;
        result.cmp_right = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result.cmp_left = carry ? 1u : 0u;
        result.cmp_right = 1u;
    }
    return result;
}

static AllClearedResult run_script_when_all_cleared(SubMenu *object_addr) {
    SubMenu *object = object_addr;
    const u32 table = A_unk_20251A0;
    const u32 pointer_mask = 0x7FFFFFFFu;
    call_object_setAnimationFromState_result_object_allClearedRunScriptFade animation =
        call_object_setAnimationFromState_object_allClearedRunScriptFade((u32)(uintptr_t)object_addr);
    u32 count = object->RowLimit;
    u32 index = 0;

    /* Wait until every tracked object has cleared.
     * The first entry is checked even when the count is zero. */
    do {
        Rec_run_script_when_all_cleared_tracked *tracked = G(Rec_run_script_when_all_cleared_tracked, LD32(table + index * 4) & pointer_mask);
        if (tracked->unk_07 != 0)
            return all_cleared_result(0x20, false, index == 0 && animation.v);
        ++index;
    } while (index < count);

    /* Remove the pointer tags only after all entries have cleared. */
    index = 0;
    do {
        u32 *entry = G(u32, table + index * 4);
        *entry = *entry & pointer_mask;
        ++index;
    } while (index < count);

    object->JumpOffset03 = 0x28;
    call_chatbox_runTableScriptFromObj_812B3FC_object_allClearedRunScriptFade(table, G(Chatbox, object_addr));
    call_SetScreenFade_result_object_allClearedRunScriptFade fade = call_SetScreenFade_object_allClearedRunScriptFade(8, 0x10);
    return all_cleared_result(fade.r3, fade.c, fade.v);
}

Next object_allClearedRunScriptFade(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    AllClearedResult result = run_script_when_all_cleared(G(SubMenu, R5));
    R3 = result.r3;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_CMP(result.cmp_left, result.cmp_right);
    RETURN_TO_CALLER();
}

/* ── sub_8129ECC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_8129ECC;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_8129ECC call_IsScreenFadeActive_sub_8129ECC(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_8129ECC){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* While the screen fade is active, switch to state 8 and clear flag bit 0. */
static void update_screen_fade_state(Rec_update_screen_fade_state_object *object) {
    if (call_IsScreenFadeActive_sub_8129ECC().z)
        return;

    object->unk_03 = 8;
    u8 flags = object->unk_1B;
    object->unk_1B = flags & ~1u;
}

Next sub_8129ECC(void) {
    update_screen_fade_state(G(Rec_update_screen_fade_state_object, R5));
    RETURN_TO_CALLER();
}

/* ── menu_screens3TickSpritesAndFade_8129EE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_sprite_drawIfFlagSet_812B504_result_sub_8129EE4;
/* register form: generated wrapper: sprite_drawIfFlagSet_812B504 has no typed C interface yet */
static inline call_sprite_drawIfFlagSet_812B504_result_sub_8129EE4 call_sprite_drawIfFlagSet_812B504_sub_8129EE4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_drawIfFlagSet_812B504);
    return (call_sprite_drawIfFlagSet_812B504_result_sub_8129EE4){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_sub_8129EE4;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_sub_8129EE4 call_entity_runAllUpdateHandlers_80465BC_sub_8129EE4(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_sub_8129EE4){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_sub_8129EE4;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_sub_8129EE4 call_battle_updateEStructSprites_80465F8_sub_8129EE4(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_sub_8129EE4){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 screen_fade_active_flag(void);
typedef struct { u32 result; bool z; } call_IsScreenFadeActive_result_sub_8129EE4;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_8129EE4 call_IsScreenFadeActive_sub_8129EE4(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_8129EE4){ result, (u32)result == (u32)1 };
}

/* Offsets into the state object passed in r5 */
enum {
    STATE_INDEX    = 1,
    STATE_SUBINDEX = 2,
};

/* Draw and update the scene for one frame; once the screen fade check clears Z,
 * advance to state 4. Returns r0: 0 when the state advanced, else whatever
 * IsScreenFadeActive left there. */
static u32 update_scene_until_fade_done(SubMenu *state) {
    call_IsScreenFadeActive_result_sub_8129EE4 fade;

    call_sprite_drawIfFlagSet_812B504_sub_8129EE4((u32)(uintptr_t)state);
    call_entity_runAllUpdateHandlers_80465BC_sub_8129EE4();
    call_battle_updateEStructSprites_80465F8_sub_8129EE4();

    fade = call_IsScreenFadeActive_sub_8129EE4();
    if (fade.z)
        return fade.result;

    state->JumpOffset01 = 4;
    state->JumpOffset02 = 0;
    return 0;
}

/* menu_screens3TickSpritesAndFade_8129EE4(r5 = state object) */
Next menu_screens3TickSpritesAndFade_8129EE4(void) {
    R0 = update_scene_until_fade_done(G(SubMenu, R5));
    SET_FLAGS_NZ(0);    /* Z is set on both paths; C and V stay from the fade check */
    RETURN_TO_CALLER();
}

/* ── sub_8129F04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 offset; } call_eStruct200BC30_getJumpOffset00_result_sub_8129F04;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_8129F04 call_eStruct200BC30_getJumpOffset00_sub_8129F04(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_8129F04){ R0 };
}

typedef struct { u32 result, out1, out2, out3, out4, entity, step_arg, out7, out8, out9, toolkit, out11, out12; bool z, n, c, v; } call_battle_stepWaitForStateRunUpdate_result;
/* register form: generated wrapper: battle_stepWaitForStateRunUpdate has no typed C interface yet */
static inline call_battle_stepWaitForStateRunUpdate_result call_battle_stepWaitForStateRunUpdate(u32 entity, u32 step_arg) {
    R5 = entity;
    R6 = step_arg;
    GUEST_CALL(battle_stepWaitForStateRunUpdate);
    return (call_battle_stepWaitForStateRunUpdate_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_8129F04: pick a routine from the step handler jump table using the value
 * returned by getJumpOffset00 (a byte offset into the table), run it, then
 * run battle_stepWaitForStateRunUpdate. */

/* Calls the guest routine at `target` (a jump-table entry with the thumb bit set).
 * The routine sees the guest registers as they are. */
static void call_jump_table_entry(u32 target) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(target);
}

/* register form: the routine called through the table may change the step argument,
 * and the step wait that follows reads it. C can't return it from the
 * indirect call, so it is read from the register after the call. */
static u32 step_arg_after_jump_table_entry(void) {
    return R6;
}

/* The entity is preserved across the indirect call (it is not in the clobber list), so the
 * value taken at entry is the one the step wait needs. */
static void run_jump_table_step(u32 entity) {
    u32 offset = call_eStruct200BC30_getJumpOffset00_sub_8129F04().offset;
    u32 target = off_8129F1C[offset / sizeof(*off_8129F1C)]; /* Step handler jump table */
    call_jump_table_entry(target);
    call_battle_stepWaitForStateRunUpdate(entity, step_arg_after_jump_table_entry());
}

Next sub_8129F04(void) {
    run_jump_table_step(R5);
    RETURN_TO_CALLER();
}

/* ── object_drawByKindThenCommit_8129F28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, scratch1, scratch2, scratch3, scratch4, object, state, scratch7; bool z, n, c, v; } call_sprite_drawIfFlagSet_812B504_result;
/* register form: generated wrapper: sprite_drawIfFlagSet_812B504 has no typed C interface yet */
static inline call_sprite_drawIfFlagSet_812B504_result call_sprite_drawIfFlagSet_812B504(u32 object_addr) {
    R5 = object_addr;
    GUEST_CALL(sprite_drawIfFlagSet_812B504);
    return (call_sprite_drawIfFlagSet_812B504_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Drawing one battle object (object_drawByKindThenCommit_8129F28).
 *
 * The object pointer is passed in; the kind byte at object+2 selects one of
 * two draw routines through the two-entry jump table at off_8129F40. That
 * handler does the type-specific work and hands back the updated object
 * pointer, state, toolkit and auxiliary value. Afterwards
 * sprite_drawIfFlagSet_812B504 commits the sprite to the OAM if the object's
 * visibility flag is set; it updates the object pointer and state again and
 * leaves the toolkit and auxiliary value alone. */

/* Results of a draw step: the outputs of object_drawByKindThenCommit_8129F28. */
typedef struct {
    u32 object, state, toolkit, aux;
} DrawState;

/* register form: the draw routine is reached through a jump table
 * (mov lr, pc; bx rN) and is entered with the full live register state —
 * r0 = handler address, r1 = the kind byte, r2..r12 as on entry — while its
 * results come back in r5/r6/r10/r11. No typed signature can express that,
 * so this helper performs the single indirect call itself and returns the
 * registers that matter. */
static DrawState call_draw_handler(u32 r2, u32 r3, u32 r4, SubMenu *r5, u32 r6,
                                   u32 r8, u32 r9, u32 r10, u32 r11, u32 r12)
{
    u32 kind = LD8((u32)(uintptr_t)r5 + 2);
    u32 handler = LD32(A_off_8129F40 + kind);

    R0 = handler;                 /* the original branches with r0 = handler */
    R1 = kind;
    R2 = r2; R3 = r3; R4 = r4;
    R5 = (u32)(uintptr_t)r5; R6 = r6;
    R8 = r8; R9 = r9; R10 = r10; R11 = r11; R12 = r12;

    GUEST_CALL_ADDR(handler);

    DrawState out = { R5, R6, R10, R11 };
    return out;
}

/* Dispatch on the object's kind byte, then commit the sprite if visible. */
static DrawState draw_object(u32 scratch_a, u32 scratch_b, u32 scratch_c,
                             SubMenu *object_addr, u32 object_state,
                             u32 scratch_d, u32 scratch_e, u32 aux, u32 scratch_f)
{
    /* the toolkit is always the global eToolkit */
    DrawState st = call_draw_handler(scratch_a, scratch_b, scratch_c,
                                     object_addr, object_state,
                                     scratch_d, scratch_e, A_eToolkit,
                                     aux, scratch_f);

    call_sprite_drawIfFlagSet_812B504_result committed =
        call_sprite_drawIfFlagSet_812B504(st.object);

    st.object = committed.object;
    st.state = committed.state;
    /* the toolkit and aux survive the sprite call unchanged */
    return st;
}

Next object_drawByKindThenCommit_8129F28(void) {
    DrawState st = draw_object(R2, R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R5 = st.object;
    R6 = st.state;
    R10 = st.toolkit;
    R11 = st.aux;
    RETURN_TO_CALLER();
}

/* ── eLink_initSessionForNewUse_8129F48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Values named for the game's use of them. Their meanings are inferred from
 * the callees' summaries; the object type value is the one the code stores
 * into the object. */
enum {
    LINK_OBJECT_TYPE = 4,            /* object type written into the link session object */
    LINK_RESET_ARG = 4,              /* argument to the e-Link state reset */
    CAMERA_BLOCK_SIZE = 0x10,        /* camera/screen block size argument */
    CAMERA_LAYOUT_ID = 3,            /* camera layout record index */
    CAMERA_BUFFER_SELECT = 2,        /* which destination buffer set to zero-fill */
    LINK_SIGNATURE = 0x42523545,     /* ASCII "BR5E", link session signature */
    LINK_CONFIG_FLAGS = 0x2000,      /* link configuration flags */
};

typedef struct { u32 trampoline_result; } call_crt0_entry_trampoline_8000288_result;
/* register form: generated wrapper: crt0_entry_trampoline_8000288 has no typed C interface yet */
static inline call_crt0_entry_trampoline_8000288_result call_crt0_entry_trampoline_8000288(void) {
    GUEST_CALL(crt0_entry_trampoline_8000288);
    return (call_crt0_entry_trampoline_8000288_result){ R4 };
}

void reset_link_state_for_new_use(u32 value);
/* generated wrapper: eLinkState_ResetForNewUse_803DE88 calls its typed function reset_link_state_for_new_use directly (C values, no guest registers) */
static inline void call_eLinkState_ResetForNewUse_803DE88_sub_8129F48(u32 value) {
    reset_link_state_for_new_use(value);
}

typedef struct { u32 run_word0, run_word1, run_word2, run_word3; } call_sub_803DEAC_result;
/* register form: generated wrapper: sub_803DEAC has no typed C interface yet */
static inline call_sub_803DEAC_result call_sub_803DEAC(void) {
    GUEST_CALL(sub_803DEAC);
    return (call_sub_803DEAC_result){ R4, R5, R6, R7 };
}

void camera_init_sub_803DCE8(u32 ptr, u32 layout_ix, u32 r2, u32 r3);
/* generated wrapper: sub_803DCE8 calls its typed function camera_init_sub_803DCE8 directly (C values, no guest registers) */
static inline void call_sub_803DCE8(u32 ptr, u32 layout_ix, u32 r2, u32 r3) {
    camera_init_sub_803DCE8(ptr, layout_ix, r2, r3);
}

void zero_fill_after_setup(void);
/* generated wrapper: sub_803EF60 calls its typed function zero_fill_after_setup directly (C values, no guest registers) */
static inline void call_sub_803EF60(void) {
    zero_fill_after_setup();
}

void mode_dispatch(void);
/* generated wrapper: link_dispatchModeHandlerByByte_803EA78 calls its typed function mode_dispatch directly (C values, no guest registers) */
static inline void call_sub_803EA78(void) {
    mode_dispatch();
}

void store_link_state_fields(u32 word_1C, u16 half_0A, u16 half_0E);
/* generated wrapper: setLinkStateFields_803DCD8 calls its typed function store_link_state_fields directly (C values, no guest registers) */
static inline void call_sub_803DCD8(u32 word_1C, u32 half_0A, u32 half_0E) {
    store_link_state_fields(word_1C, (u16)half_0A, (u16)half_0E);
}

/* The dispatcher's results: the object address is the one it leaves for the caller. */
typedef struct {
    u32 scratch2, scratch3, scratch4, object_addr, scratch6, scratch7,
        scratch8, scratch9, scratch10, scratch11, scratch12;
} call_sub_81322E8_result;
/* register form: generated wrapper: dispatchObjectMethod_81322E8 has no typed C interface yet */
static inline call_sub_81322E8_result call_sub_81322E8(u32 r5) {
    R5 = r5;
    GUEST_CALL(dispatchObjectMethod_81322E8);
    return (call_sub_81322E8_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Sets up the link session object `obj` (guest address `state_addr`): tags it,
 * resets the link state and runs the init sequence in order, then hands the
 * object to the object dispatcher. Returns the object address the dispatcher
 * leaves for the caller. */
static u32 setup_link_state(BattleObject *obj, u32 state_addr) {
    call_crt0_entry_trampoline_8000288();
    obj->Type = LINK_OBJECT_TYPE;
    call_eLinkState_ResetForNewUse_803DE88_sub_8129F48(LINK_RESET_ARG);
    call_sub_803DEAC();
    call_sub_803DCE8(CAMERA_BLOCK_SIZE, CAMERA_LAYOUT_ID, CAMERA_BUFFER_SELECT, 0);
    call_sub_803EF60();
    call_sub_803EA78();
    call_sub_803DCD8(LINK_SIGNATURE, LINK_CONFIG_FLAGS, 0);
    return call_sub_81322E8(state_addr).object_addr;
}

/* eLink_initSessionForNewUse_8129F48: object address in, object address out. */
Next eLink_initSessionForNewUse_8129F48(void) {
    R5 = setup_link_state(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── submenu_waitCancelButton ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result call_link_dispatchModeHandler_803EAE4(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_waitCancelButton(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_submenu_waitCancelButton;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_waitCancelButton call_PlaySoundEffect_submenu_waitCancelButton(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_waitCancelButton){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

TableLookup_sub_81325F4 lookup_table_byte_sub_81325F4(u32 index);
/* generated wrapper: sub_81325F4 calls its typed function lookup_table_byte_sub_81325F4 directly (C values, no guest registers) */
static inline u32 call_sub_81325F4_submenu_waitCancelButton(u32 index) {
    return lookup_table_byte_sub_81325F4(index).value;
}

u32 lookup_table_byte_sub_81325E4(u32 index);
/* generated wrapper: sub_81325E4 calls its typed function lookup_table_byte_sub_81325E4 directly (C values, no guest registers) */
static inline u32 call_sub_81325E4_submenu_waitCancelButton(u32 index) {
    return lookup_table_byte_sub_81325E4(index);
}

u32 submenu_reset_state(SubMenu *submenu);
/* generated wrapper: submenu_resetState calls its typed function submenu_reset_state directly (C values, no guest registers) */
static inline void call_submenu_resetState(SubMenu *submenu) {
    submenu_reset_state(submenu);
}

/* Body of submenu_waitCancelButton. `submenu` is r5, the submenu state struct.
 * The in_r* parameters are the registers the original passes through to
 * link_dispatchModeHandler_803EAE4. Offsets are into the submenu struct. */
static void submenu_waitCancelButton_body(SubMenu *submenu,
                                          u32 in_r3, u32 in_r4, u32 in_r6,
                                          u32 in_r8, u32 in_r9, u32 in_r11,
                                          u32 in_r12) {
    call_link_dispatchModeHandler_803EAE4_result poll =
        call_link_dispatchModeHandler_803EAE4(in_r3, in_r4, in_r6, in_r8, in_r9, in_r11, in_r12);

    if (poll.r0 == 2) {
        /* Reset path: clear the menu state and return to the submenu root. */
        submenu->JumpOffset01 = 0x10;
        submenu->JumpOffset02 = 0;
        submenu->PieceXOrCount = 0;
        call_submenu_resetState(submenu);
        return;
    }
    if (poll.r0 == 4)
        submenu->JumpOffset02 = 0;

    /* Only a B press leaves the submenu; otherwise keep waiting. */
    if (call_IsButtonPressed_submenu_waitCancelButton(JOYPAD_B))
        return;

    call_PlaySoundEffect_submenu_waitCancelButton(SOUND_EXIT_SUBMENU, poll.r2);
    submenu->JumpOffset01 = 8;

    /* The flag byte at +0xE chooses which helper computes the next value. */
    u32 flag = submenu->PaletteStep;
    if (flag != 0) {
        u32 next = call_sub_81325E4_submenu_waitCancelButton(flag);
        submenu->JumpOffset02 = next;
    } else {
        u32 next = call_sub_81325F4_submenu_waitCancelButton(submenu->RowIndex);
        submenu->JumpOffset02 = next;
    }
    submenu->JumpOffset03 = 4;
}

Next submenu_waitCancelButton(void) {
    submenu_waitCancelButton_body(G(SubMenu, R5), R3, R4, R6, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_8129FE0 ── */
/* Calls the handler at (handler table + byte index), passing the index in r1.
 * Register form: the handler is reached through a code address. */
static void call_guest_handler(u32 handler, u32 index) {
    R0 = handler;
    R1 = index;
    GUEST_CALL_ADDR(handler);
}

/* Dispatches on the byte at state_ptr+2. The table is indexed by byte offset,
 * not by word index, so the byte is used directly as the offset. */
static void dispatch_state_handler(SubMenu *state_ptr) {
    u32 index = state_ptr->JumpOffset02;
    u32 handler = off_8129FF4[index / sizeof(*off_8129FF4)];
    call_guest_handler(handler, index);
}

/* sub_8129FE0(r5 = state pointer) -> r5 r6 r10 r11 as left by the handler */
Next sub_8129FE0(void) {
    dispatch_state_handler(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── menu_subMenu_dispatchByIndex_812A008 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool c, v; } call_sprite_drawIfFlagSet_812B504_result_menu_subMenu_dispatchByIndex_812A008;
/* register form: generated wrapper: sprite_drawIfFlagSet_812B504 has no typed C interface yet */
static inline call_sprite_drawIfFlagSet_812B504_result_menu_subMenu_dispatchByIndex_812A008 call_sprite_drawIfFlagSet_812B504_menu_subMenu_dispatchByIndex_812A008(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_drawIfFlagSet_812B504);
    return (call_sprite_drawIfFlagSet_812B504_result_menu_subMenu_dispatchByIndex_812A008){ R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: crt0_start_800027C has no typed C interface yet */
static inline void call_crt0_start_800027C(void) {
    GUEST_CALL(crt0_start_800027C);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r12; bool c, v; } call_rfu_initLinkSession_result;
/* register form: generated wrapper: rfu_initLinkSession has no typed C interface yet */
static inline call_rfu_initLinkSession_result call_rfu_initLinkSession(void) {
    GUEST_CALL(rfu_initLinkSession);
    return (call_rfu_initLinkSession_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_eLinkState_ResetForNewUse_803DE88_result;
/* register form: generated wrapper: eLinkState_ResetForNewUse_803DE88 has no typed C interface yet */
static inline call_eLinkState_ResetForNewUse_803DE88_result call_eLinkState_ResetForNewUse_803DE88(u32 r0) {
    R0 = r0;
    GUEST_CALL(eLinkState_ResetForNewUse_803DE88);
    return (call_eLinkState_ResetForNewUse_803DE88_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* menu_subMenu_dispatchByIndex_812A008: 0812A008-0812A028 THUMB, bn6f asm33.s:14575 */

/* Start the sub-menu: draw sprites, reset the CRT, and bring up the link session.
 * If the session came up (rfu returned nonzero), reset the link state and mark the
 * menu with state 4 at +2 and value 3 at +0x28. */
static void dispatch_subMenuByIndex(SubMenu *menu) {
    call_sprite_drawIfFlagSet_812B504_menu_subMenu_dispatchByIndex_812A008((u32)(uintptr_t)menu);
    call_crt0_start_800027C();

    call_rfu_initLinkSession_result rfu = call_rfu_initLinkSession();
    if (rfu.r0 == 0)
        return;

    call_eLinkState_ResetForNewUse_803DE88_result link =
        call_eLinkState_ResetForNewUse_803DE88(rfu.r0);

    /* The menu pointer the original stores through is whatever r5 the last callee left. */
    menu = G(SubMenu, link.r5);
    menu->JumpOffset02 = 4;
    menu->PieceXOrCount = 3;
}

/* menu_subMenu_dispatchByIndex_812A008(r5 = menu) -> r5 r6 (left by callees) */
Next menu_subMenu_dispatchByIndex_812A008(void) {
    dispatch_subMenuByIndex(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_timerDialogueUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; Rec_update_timer_dialogue_self *r5; u32 r6, r7; } call_sprite_drawIfFlagSet_812B504_result_object_timerDialogueUpdate;
/* register form: generated wrapper: sprite_drawIfFlagSet_812B504 has no typed C interface yet */
static inline call_sprite_drawIfFlagSet_812B504_result_object_timerDialogueUpdate call_sprite_drawIfFlagSet_812B504_object_timerDialogueUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_drawIfFlagSet_812B504);
    return (call_sprite_drawIfFlagSet_812B504_result_object_timerDialogueUpdate){ R2, R3, R4, G(Rec_update_timer_dialogue_self, R5), R6, R7 };
}

typedef struct { u32 r2, r3, r4; Rec_update_timer_dialogue_self *r5; u32 r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_timerDialogueUpdate;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_timerDialogueUpdate call_chatbox_runScript_803FD9C_on_eTextScript201BA20_object_timerDialogueUpdate(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_timerDialogueUpdate){ R2, R3, R4, G(Rec_update_timer_dialogue_self, R5), R6, R7 };
}

typedef struct { u32 r2, r3, r4; Rec_rfu_checkIdMatch_result_r5 *r5; u32 r6, r7, r8, r12; bool z, n, c, v; } call_rfu_checkIdMatch_result;
/* register form: generated wrapper: rfu_checkIdMatch has no typed C interface yet */
static inline call_rfu_checkIdMatch_result call_rfu_checkIdMatch(u32 r6) {
    R6 = r6;
    GUEST_CALL(rfu_checkIdMatch);
    return (call_rfu_checkIdMatch_result){ R2, R3, R4, G(Rec_rfu_checkIdMatch_result_r5, R5), R6, R7, R8, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Test status: the last run reported no mismatch or compile error, but all 12
 * captured calls were out of domain, so nothing was compared. This version is
 * checked only by reading it against the assembly. The one change is that the
 * final stores now use the r5 returned by rfu_checkIdMatch, as the original
 * does. That change is not expected to fix the out-of-domain result. */

/* Byte offsets into the object in r5 */
#define TIMER_DIALOGUE_STATE     0x01
#define TIMER_DIALOGUE_SUBSTATE  0x02
#define TIMER_DIALOGUE_FIELD_10  0x10
#define TIMER_DIALOGUE_TIMER     0x28   /* u16 frame countdown */

#define TIMER_DIALOGUE_SCRIPT    0x5E   /* script run when the timer expires */

/* Per-frame update: draw the sprite and count the timer down. On expiry, set
 * the object's state and start its dialogue script. Every frame, if the ID
 * check matches, move the object to state 0x0C, substate 8. */
static void update_timer_dialogue(u32 object) {
    /* The callees hand back r4-r6, which later calls and stores use. */
    call_sprite_drawIfFlagSet_812B504_result_object_timerDialogueUpdate drawn = call_sprite_drawIfFlagSet_812B504_object_timerDialogueUpdate(object);
    Rec_update_timer_dialogue_self *self = drawn.r5;
    u32 r6 = drawn.r6;

    u16 framesLeft = (u32)self->unk_28 - 1;
    self->unk_28 = framesLeft;

    if (framesLeft == 0) {
        self->unk_01 = 0x44;
        self->unk_02 = 0;
        self->unk_10 = 5;

        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_timerDialogueUpdate script =
            call_chatbox_runScript_803FD9C_on_eTextScript201BA20_object_timerDialogueUpdate(TIMER_DIALOGUE_SCRIPT, drawn.r4, (u32)(uintptr_t)self);
        self = script.r5;
        r6 = script.r6;
    }

    call_rfu_checkIdMatch_result match = call_rfu_checkIdMatch(r6);
    if (match.z) {
        match.r5->unk_01 = 0x0C;
        match.r5->unk_02 = 8;
    }
}

/* object_timerDialogueUpdate(r5 = object); r5 and r6 are left as the callees set them */
Next object_timerDialogueUpdate(void) {
    update_timer_dialogue(R5);
    RETURN_TO_CALLER();
}

/* ── battle_tutorialStepCheckChipSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_battle_tutorialStepCheckChipSelection(void) {
    return read_jump_offset00().offset_byte;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_drawBattleBottomBar_result_battle_tutorialStepCheckChipSelection;
/* register form: generated wrapper: battle_drawBattleBottomBar has no typed C interface yet */
static inline call_battle_drawBattleBottomBar_result_battle_tutorialStepCheckChipSelection call_battle_drawBattleBottomBar_battle_tutorialStepCheckChipSelection(u32 r2, u32 r3, u32 r4, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_drawBattleBottomBar);
    return (call_battle_drawBattleBottomBar_result_battle_tutorialStepCheckChipSelection){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_battle_tutorialStepCheckChipSelection;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_battle_tutorialStepCheckChipSelection call_link_dispatchModeHandler_803EAE4_battle_tutorialStepCheckChipSelection(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_battle_tutorialStepCheckChipSelection){ R0, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline u32 call_camera_copyLinkStateToEnd(void) {
    return copy_link_state_to_end();
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_battle_tutorialStepCheckChipSelection(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_battle_tutorialStepCheckChipSelection(void) {
    return get_link_state_unk38();
}

typedef struct { Rec_check_tutorial_chip_records_record *r0; u32 r2, r3, r4, r6, r7; } call_sub_81323B0_result_battle_tutorialStepCheckChipSelection;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_battle_tutorialStepCheckChipSelection call_sub_81323B0_battle_tutorialStepCheckChipSelection(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_battle_tutorialStepCheckChipSelection){ G(Rec_check_tutorial_chip_records_record, R0), R2, R3, R4, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_menu_dispatchStateHandler_result_battle_tutorialStepCheckChipSelection;
/* register form: generated wrapper: menu_dispatchStateHandler has no typed C interface yet */
static inline call_menu_dispatchStateHandler_result_battle_tutorialStepCheckChipSelection call_menu_dispatchStateHandler_battle_tutorialStepCheckChipSelection(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_dispatchStateHandler);
    return (call_menu_dispatchStateHandler_result_battle_tutorialStepCheckChipSelection){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

TableLookup_sub_81325F4 lookup_table_byte_sub_81325F4(u32 index);
/* generated wrapper: sub_81325F4 calls its typed function lookup_table_byte_sub_81325F4 directly (C values, no guest registers) */
static inline u32 call_sub_81325F4_battle_tutorialStepCheckChipSelection(u32 index) {
    return lookup_table_byte_sub_81325F4(index).value;
}

RollResult roll_table_entry(u32 index);
typedef struct { u32 value; u32 value2; } call_battle_pickElementAndBias_81209DC_result;
/* generated wrapper: battle_pickElementAndBias_81209DC calls its typed function roll_table_entry directly (C values, no guest registers) */
static inline call_battle_pickElementAndBias_81209DC_result call_battle_pickElementAndBias_81209DC(u32 index) {
    RollResult result = roll_table_entry(index);
    return (call_battle_pickElementAndBias_81209DC_result){ result.r0, result.r1 };
}

typedef struct { u32 r1, r2, r3, r4; SubMenu *r5; u32 r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_battle_tutorialStepCheckChipSelection;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_battle_tutorialStepCheckChipSelection call_chatbox_runScript_803FD9C_on_eTextScript201BA20_battle_tutorialStepCheckChipSelection(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_battle_tutorialStepCheckChipSelection){ R1, R2, R3, R4, G(SubMenu, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepWaitForStateRunUpdate_result_battle_tutorialStepCheckChipSelection;
/* register form: generated wrapper: battle_stepWaitForStateRunUpdate has no typed C interface yet */
static inline call_battle_stepWaitForStateRunUpdate_result_battle_tutorialStepCheckChipSelection call_battle_stepWaitForStateRunUpdate_battle_tutorialStepCheckChipSelection(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_stepWaitForStateRunUpdate);
    return (call_battle_stepWaitForStateRunUpdate_result_battle_tutorialStepCheckChipSelection){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_battleObject_setupCustomChipCursorState_803C59C_result_battle_tutorialStepCheckChipSelection;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result_battle_tutorialStepCheckChipSelection call_battleObject_setupCustomChipCursorState_803C59C_battle_tutorialStepCheckChipSelection(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result_battle_tutorialStepCheckChipSelection){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_drawIfFlagSet_812B504_result_battle_tutorialStepCheckChipSelection;
/* register form: generated wrapper: sprite_drawIfFlagSet_812B504 has no typed C interface yet */
static inline call_sprite_drawIfFlagSet_812B504_result_battle_tutorialStepCheckChipSelection call_sprite_drawIfFlagSet_812B504_battle_tutorialStepCheckChipSelection(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_drawIfFlagSet_812B504);
    return (call_sprite_drawIfFlagSet_812B504_result_battle_tutorialStepCheckChipSelection){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Check both selection records against the current link state. */
static void check_tutorial_chip_records(u32 *tutorial, u32 *updateContext,
                                        u32 linkStatus) {
    SubMenu *state = G(SubMenu, *tutorial);
    LinkState *linkState = call_link_getELinkStateAddress_803E8F8_battle_tutorialStepCheckChipSelection();
    Rec_check_tutorial_chip_records_record *records = call_sub_81323B0_battle_tutorialStepCheckChipSelection(call_get_eLinkStateUnk38_battle_tutorialStepCheckChipSelection(), (u32)(uintptr_t)state).r0;
    *updateContext = (u32)(uintptr_t)linkState;

    if ((u32)(uintptr_t)records == 0xFFFFFFFFu)
        return;

    unsigned matches = 0;
    for (unsigned i = 0; i < 2; ++i) {
        Rec_check_tutorial_chip_records_record *record = &records[i];
        if (record->unk_04 != linkState->Unk_1c)
            return;

        if (record->unk_02 == linkState->Unk_0a)
            ++matches;
    }

    if (matches == 0)
        return;

    if (matches == 1) {
        /* Only one selection matches. Prompt the player to try again. */
        state->TextParam = 2;
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_battle_tutorialStepCheckChipSelection chat =
            call_chatbox_runScript_803FD9C_on_eTextScript201BA20_battle_tutorialStepCheckChipSelection(
                0x25, linkStatus, (u32)(uintptr_t)state);
        state = chat.r5;
        state->JumpOffset01 = 0x38;
        state->JumpOffset02 = 0;
        state->CursorBPrev = 0x10;
        linkState = call_link_getELinkStateAddress_803E8F8_battle_tutorialStepCheckChipSelection();
        linkState->Unk_0a = 0x2000;
        *tutorial = (u32)(uintptr_t)state;
        return;
    }

    /* Both selections match. Advance the tutorial and resolve the menu choice. */
    state->JumpOffset01 = 0x14;
    state->JumpOffset02 = 0;
    state->ExitFlags = 0;

    call_menu_dispatchStateHandler_result_battle_tutorialStepCheckChipSelection menu =
        call_menu_dispatchStateHandler_battle_tutorialStepCheckChipSelection((u32)(uintptr_t)state);
    state = G(SubMenu, menu.r5);
    *updateContext = menu.r6;
    u32 scriptContext = menu.r4;

    if (menu.r0 == 0x18 || menu.r0 == 0x1C) {
        u32 choice = call_sub_81325F4_battle_tutorialStepCheckChipSelection(state->RowIndex);
        if (choice == 0x14)
            scriptContext = 0;
        else if (choice == 0x18)
            scriptContext = 1;
        else
            scriptContext = 2;

        call_battle_pickElementAndBias_81209DC_result element =
            call_battle_pickElementAndBias_81209DC(scriptContext);
        state->ListRow = element.value | (element.value2 << 8);
    } else {
        state->JumpOffset02 = 4;
    }

    state->JumpOffset03 = 0;
    *tutorial = (u32)(uintptr_t)call_chatbox_runScript_803FD9C_on_eTextScript201BA20_battle_tutorialStepCheckChipSelection(
        0x28, scriptContext, (u32)(uintptr_t)state).r5;
}

static void tutorial_check_chip_selection(
    u32 drawArg2, u32 drawArg3, u32 context, u32 tutorial,
    u32 updateContext, Rec_read_u16_le_at_offset_0B_base *drawArg7, u32 context8, u32 context9,
    u32 context11, u32 context12) {
    if (call_eStruct200BC30_getJumpOffset00_battle_tutorialStepCheckChipSelection() == 8) {
        call_battle_drawBattleBottomBar_result_battle_tutorialStepCheckChipSelection bar =
            call_battle_drawBattleBottomBar_battle_tutorialStepCheckChipSelection(
                drawArg2, drawArg3, context, updateContext, drawArg7,
                context8, context9, context11, context12);
        drawArg3 = bar.r3;
        context8 = bar.r8;
        context9 = bar.r9;
        context11 = bar.r11;
        context12 = bar.r12;
    }

    ST8(tutorial + 0x10, 0);
    u32 linkStatus = call_link_dispatchModeHandler_803EAE4_battle_tutorialStepCheckChipSelection(
        drawArg3, context, updateContext, context8, context9,
        context11, context12).r0;

    bool waiting = linkStatus == 1 &&
                   call_eStruct200BC30_getJumpOffset00_battle_tutorialStepCheckChipSelection() != 0;
    bool timedOut = false;

    if (waiting) {
        /* Allow up to 360 frames for the selection to arrive. */
        u32 elapsed = LD16(tutorial + 0x28) + 1;
        ST16(tutorial + 0x28, elapsed);
        timedOut = elapsed >= 0x168;
    }

    if (linkStatus == 4 || timedOut) {
        tutorial = (u32)(uintptr_t)call_chatbox_runScript_803FD9C_on_eTextScript201BA20_battle_tutorialStepCheckChipSelection(
            0x24, linkStatus, tutorial).r5;
        ST8(tutorial + 1, 0x3C);
        ST8(tutorial + 2, 0);
        ST8(tutorial + 3, 0);
    } else if (!waiting) {
        ST8(tutorial + 0x10, 1);

        if (!(linkStatus & 0x10)) {
            u32 snapshot = call_camera_copyLinkStateToEnd();
            ST16(tutorial + 0x26, 0);
            ST16(snapshot + 8, 0);
        }

        if (!(linkStatus & 8))
            check_tutorial_chip_records(&tutorial, &updateContext, linkStatus);
    }

    call_battle_stepWaitForStateRunUpdate_result_battle_tutorialStepCheckChipSelection update =
        call_battle_stepWaitForStateRunUpdate_battle_tutorialStepCheckChipSelection(tutorial, updateContext);

    if (call_eStruct200BC30_getJumpOffset00_battle_tutorialStepCheckChipSelection() != 0)
        call_battleObject_setupCustomChipCursorState_803C59C_battle_tutorialStepCheckChipSelection(0xDA, 2);
    else
        call_sprite_drawIfFlagSet_812B504_battle_tutorialStepCheckChipSelection(update.r5);
}

Next battle_tutorialStepCheckChipSelection(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    tutorial_check_chip_selection(R2, R3, R4, R5, R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── object_tickChipCursorSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_object_tickChipCursorSprite;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_object_tickChipCursorSprite call_eStruct200BC30_getJumpOffset00_object_tickChipCursorSprite(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_object_tickChipCursorSprite){ R0 };
}

typedef struct { u32 r2, r3, r4, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_cb_8048FD4_result;
/* register form: generated wrapper: cb_8048FD4 has no typed C interface yet */
static inline call_cb_8048FD4_result call_cb_8048FD4(u32 r2, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(cb_8048FD4);
    return (call_cb_8048FD4_result){ R2, R3, R4, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battleObject_setupCustomChipCursorState_803C59C_result_object_tickChipCursorSprite;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result_object_tickChipCursorSprite call_battleObject_setupCustomChipCursorState_803C59C_object_tickChipCursorSprite(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result_object_tickChipCursorSprite){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_drawIfFlagSet_812B504_result_object_tickChipCursorSprite;
/* register form: generated wrapper: sprite_drawIfFlagSet_812B504 has no typed C interface yet */
static inline call_sprite_drawIfFlagSet_812B504_result_object_tickChipCursorSprite call_sprite_drawIfFlagSet_812B504_object_tickChipCursorSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_drawIfFlagSet_812B504);
    return (call_sprite_drawIfFlagSet_812B504_result_object_tickChipCursorSprite){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_tickChipCursorSprite: 0812A8A4-0812A8EC THUMB, bn6f asm33.s:15957 */

#define CHIP_CURSOR_SPRITE_ID   0xDA
#define CHIP_CURSOR_MODE        2
#define JUMP_OFFSET_SPECIAL     8
#define JUMP_OFFSET_NONE        0

/* register form: the callee reads r5 as its table pointer, and the typed wrapper does not take r5 as an argument */
static void set_guest_r5(u32 value) {
    R5 = value;
}

/* register form: calls the state handler at a code address with r0 = handler, r1 = state index, r5 = object */
static void call_state_handler_object_tickChipCursorSprite(u32 handler, u32 state_index) {
    GUEST_CALL_ADDR(handler);
}

/* Ticks the chip cursor sprite of a battle object. Calls the special-case update when the
 * jump offset is 8, dispatches the per-state handler from the table, then either sets up the
 * custom chip cursor state or draws the sprite, depending on the jump offset. */
static void tick_chip_cursor_sprite(SubMenu *object, u32 r2, u32 r4, u32 r6, u32 r7,
                                    u32 r8, u32 r9, u32 r11, u32 r12) {
    if (call_eStruct200BC30_getJumpOffset00_object_tickChipCursorSprite().r0 == JUMP_OFFSET_SPECIAL) {
        set_guest_r5(A_eS200A290);
        call_cb_8048FD4(r2, r4, r6, r7, r8, r9, r11, r12);
        set_guest_r5((uintptr_t)object);
    }

    /* Dispatch the handler for the object's current state (byte at offset 2). */
    u32 state_index = object->JumpOffset02;
    u32 handler = off_812A8E4[state_index / sizeof(*off_812A8E4)];
    call_state_handler_object_tickChipCursorSprite(handler, state_index);

    if (call_eStruct200BC30_getJumpOffset00_object_tickChipCursorSprite().r0 != JUMP_OFFSET_NONE) {
        call_battleObject_setupCustomChipCursorState_803C59C_object_tickChipCursorSprite(CHIP_CURSOR_SPRITE_ID,
                                                             CHIP_CURSOR_MODE);
    } else {
        call_sprite_drawIfFlagSet_812B504_object_tickChipCursorSprite((uintptr_t)object);
    }
}

Next object_tickChipCursorSprite(void) {
    tick_chip_cursor_sprite(G(SubMenu, R5), R2, R4, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── link_beastGateStepTick_812A8EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct { u32 result; bool z; } call_chatbox_mask_eFlags2009F38_result_link_beastGateStepTick_812A8EC;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_link_beastGateStepTick_812A8EC call_chatbox_mask_eFlags2009F38_link_beastGateStepTick_812A8EC(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_link_beastGateStepTick_812A8EC){ result, result == 0 };
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_link_beastGateStepTick_812A8EC(void) {
    return chatbox_get_state();
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_link_beastGateStepTick_812A8EC;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_link_beastGateStepTick_812A8EC call_chatbox_runScript_803FD9C_on_eTextScript201BA20_link_beastGateStepTick_812A8EC(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_link_beastGateStepTick_812A8EC){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_sub_8120A38_result;
/* register form: generated wrapper: sub_8120A38 has no typed C interface yet */
static inline call_sub_8120A38_result call_sub_8120A38(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_8120A38);
    return (call_sub_8120A38_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_link_beastGateStepTick_812A8EC;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_link_beastGateStepTick_812A8EC call_link_dispatchModeHandler_803EAE4_link_beastGateStepTick_812A8EC(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_link_beastGateStepTick_812A8EC){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 read_link_state_word_34(void);
/* generated wrapper: sub_803EF7C calls its typed function read_link_state_word_34 directly (C values, no guest registers) */
static inline u32 call_sub_803EF7C_link_beastGateStepTick_812A8EC(void) {
    return read_link_state_word_34();
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_link_beastGateStepTick_812A8EC(void) {
    return (u32)(uintptr_t)eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_link_beastGateStepTick_812A8EC(void) {
    return get_link_state_unk38();
}

SlotScanResult_sub_81323B0 scan_and_advance(u32 record, SubMenu *obj);
/* generated wrapper: sub_81323B0 calls its typed function scan_and_advance directly (C values, no guest registers) */
static inline u32 call_sub_81323B0_link_beastGateStepTick_812A8EC(u32 record, u32 obj) {
    return scan_and_advance(record, G(SubMenu, obj)).result;
}

typedef struct { u32 r0, r3, r4, r5, r6; } call_sub_8132538_result;
/* register form: generated wrapper: sub_8132538 has no typed C interface yet */
static inline call_sub_8132538_result call_sub_8132538(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8132538);
    return (call_sub_8132538_result){ R0, R3, R4, R5, R6 };
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_link_beastGateStepTick_812A8EC(void) {
    return read_jump_offset00().offset_byte;
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_link_beastGateStepTick_812A8EC(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

PlayerStatusCounts count_players_by_status(void);
/* generated wrapper: rfu_countPlayersByStatus calls its typed function count_players_by_status directly (C values, no guest registers) */
static inline u32 call_rfu_countPlayersByStatus(void) {
    return count_players_by_status().count_status2;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_link_beastGateStepTick_812A8EC(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 store_byte_word_200AD04(u8 value);
/* generated wrapper: setByte_200AD04_803F4EC calls its typed function store_byte_word_200AD04 directly (C values, no guest registers) */
static inline void call_setByte_200AD04_803F4EC(u32 value) {
    store_byte_word_200AD04((u8)value);
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_link_beastGateStepTick_812A8EC;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_link_beastGateStepTick_812A8EC call_sub_803DD60_link_beastGateStepTick_812A8EC(void) {
    GUEST_CALL(sub_803DD60);
    return (call_sub_803DD60_result_link_beastGateStepTick_812A8EC){ R0, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_menu_dispatchStateHandler_result_link_beastGateStepTick_812A8EC;
/* register form: generated wrapper: menu_dispatchStateHandler has no typed C interface yet */
static inline call_menu_dispatchStateHandler_result_link_beastGateStepTick_812A8EC call_menu_dispatchStateHandler_link_beastGateStepTick_812A8EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_dispatchStateHandler);
    return (call_menu_dispatchStateHandler_result_link_beastGateStepTick_812A8EC){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_link_beastGateStepTick_812A8EC;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_link_beastGateStepTick_812A8EC call_SetScreenFade_link_beastGateStepTick_812A8EC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_link_beastGateStepTick_812A8EC){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepWaitForStateRunUpdate_result_link_beastGateStepTick_812A8EC;
/* register form: generated wrapper: battle_stepWaitForStateRunUpdate has no typed C interface yet */
static inline call_battle_stepWaitForStateRunUpdate_result_link_beastGateStepTick_812A8EC call_battle_stepWaitForStateRunUpdate_link_beastGateStepTick_812A8EC(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_stepWaitForStateRunUpdate);
    return (call_battle_stepWaitForStateRunUpdate_result_link_beastGateStepTick_812A8EC){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Contents of r5 offsets used here:
 *   +0x01 menu state, +0x02/+0x03 substate, +0x10 link status, +0x11 fast flag,
 *   +0x13 mode, +0x1B, +0x26 step value, +0x2A selection */

/* Handle chatbox input flags and choose the step value stored at +0x26.
 * r3, r4 and r5 are updated if the callees change them. */
static void beast_gate_read_input(u32 *r3, u32 *r4, u32 *r5, u32 r6, u32 r7) {
    if (call_chatbox_mask_eFlags2009F38_link_beastGateStepTick_812A8EC(0x80).result == 0)
        return;

    if (!call_chatbox_mask_eFlags2009F38_link_beastGateStepTick_812A8EC(0x10).z) {
        ST8(*r5 + 0x11, 1);
    } else {
        if (call_chatbox_mask_eFlags2009F38_link_beastGateStepTick_812A8EC(0x20).z)
            return;
        if (call_chatbox_GetState_8045F4C_link_beastGateStepTick_812A8EC() != 0) {
            ST8(*r5 + 0x11, 1);
        } else {
            call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_link_beastGateStepTick_812A8EC script =
                call_chatbox_runScript_803FD9C_on_eTextScript201BA20_link_beastGateStepTick_812A8EC(0x23, *r4, *r5);
            *r3 = script.r3;
            *r4 = script.r4;
            *r5 = script.r5;
            ST8(*r5 + 0x11, 0);
        }
    }

    u32 step = LD8(*r5 + 0x11) != 0 ? 8 : 4;
    if (step == 4) {
        call_sub_8120A38_result check = call_sub_8120A38(*r4, *r5, r6, r7);
        *r3 = check.r3;
        if (check.r0 == 0 && check.r1 == 0 && check.r3 == 0)
            step = 0x84;
    }
    ST16(*r5 + 0x26, step);
}

/* Show a gate message, then move to menu state 0x38. Returns r5. */
static u32 beast_gate_abort_with_message(u32 script, u32 r4, u32 r5) {
    r5 = call_chatbox_runScript_803FD9C_on_eTextScript201BA20_link_beastGateStepTick_812A8EC(script, r4, r5).r5;
    ST8(r5 + 1, 0x38);
    ST8(r5 + 2, 0);
    ST8(r5 + 0x10, 4);
    ST16(r5 + 0x26, 0x10);
    return r5;
}

/* Link status 4: check the players, then run the menu state handler. Returns r5. */
static u32 beast_gate_link_ready(u32 player_data, u32 r5) {
    if (call_eStruct200BC30_getJumpOffset00_link_beastGateStepTick_812A8EC() == 0) {
        /* EVENT_1722_BEAST_LINK_GATE_RELATED, passed as high and low byte */
        call_ClearEventFlagFromImmediate_link_beastGateStepTick_812A8EC(0x17, 0x22);
        u32 count = call_rfu_countPlayersByStatus();
        if (count == 2)
            call_SetEventFlagFromImmediate_link_beastGateStepTick_812A8EC(0x17, 0x22);
        else if (count == 0)
            call_setByte_200AD04_803F4EC(0);
        else
            return beast_gate_abort_with_message(0x27, player_data, r5);
    }
    if (call_eStruct200BC30_getJumpOffset00_link_beastGateStepTick_812A8EC() != 0)
        call_setByte_200AD04_803F4EC(0);

    if (LD8(r5 + 0x13) == 1) {
        /* which of the two player entries hold 0x84 */
        u32 mask = 0;
        if (LD8(player_data + 8) == 0x84)
            mask |= 1;
        if (LD8(player_data + 0x18) == 0x84)
            mask |= 2;
        if (mask != 0) {
            u32 own_bit = call_sub_803DD60_link_beastGateStepTick_812A8EC().r0 != 0 ? 2 : 1;
            u32 script = (mask & own_bit) != 0 ? 0x26 : 0x29;
            return beast_gate_abort_with_message(script, player_data, r5);
        }
    }

    call_menu_dispatchStateHandler_result_link_beastGateStepTick_812A8EC menu = call_menu_dispatchStateHandler_link_beastGateStepTick_812A8EC(r5);
    r5 = menu.r5;
    ST8(r5 + 1, menu.r0);
    if (menu.r0 == 0x1C)
        call_SetScreenFade_link_beastGateStepTick_812A8EC(0xC, 0x10);
    ST8(r5 + 2, 0);
    ST8(r5 + 3, 0);
    ST8(r5 + 0x1B, 0);
    ST16(r5 + 0x2A, LD16(player_data + 2));
    return r5;
}

/* Act on the linked players' state. Returns r5. */
static u32 beast_gate_check_link(u32 player_data, u32 r5) {
    s32 status = (s32)call_sub_8132538(player_data).r0;

    if (status <= 2) {
        ST8(r5 + 1, 0x38);
        ST8(r5 + 2, 0);
        ST8(r5 + 0x10, 4);
        if (status == 2)
            return call_chatbox_runScript_803FD9C_on_eTextScript201BA20_link_beastGateStepTick_812A8EC(0x2A, player_data, r5).r5;

        u32 link_status = 3;
        u32 script = 0x29;
        if (LD16(r5 + 0x26) == 8) {
            link_status = 4;
            script = 0x2A;
        }
        ST8(r5 + 0x10, link_status);
        r5 = call_chatbox_runScript_803FD9C_on_eTextScript201BA20_link_beastGateStepTick_812A8EC(script, player_data, r5).r5;
        ST16(r5 + 0x26, 0x10);
        return r5;
    }

    if (status == 4)
        return beast_gate_link_ready(player_data, r5);
    return r5;
}

/* One tick of the Beast Link Gate step. */
static void beast_gate_step_tick(u32 r3, u32 r4, u32 r5, u32 r6, u32 r7,
                                 u32 r8, u32 r9, u32 r11, u32 r12) {
    ST8(r5 + 0x10, 0);
    beast_gate_read_input(&r3, &r4, &r5, r6, r7);

    u32 mode = call_link_dispatchModeHandler_803EAE4_link_beastGateStepTick_812A8EC(r3, r4, r6, r8, r9, r11, r12).r0;
    if (mode == 4) {
        ST8(r5 + 1, 0x34);
        ST8(r5 + 2, 0);
        ST8(r5 + 3, 0);
    } else if (mode != 1) {
        ST8(r5 + 0x10, 1);

        /* send our selection and step value */
        u32 send = call_sub_803EF7C_link_beastGateStepTick_812A8EC();
        ST16(send + 2, LD16(r5 + 0x2A));
        ST16(send + 8, LD16(r5 + 0x26));

        r6 = call_link_getELinkStateAddress_803E8F8_link_beastGateStepTick_812A8EC();
        u32 player_data = call_sub_81323B0_link_beastGateStepTick_812A8EC(call_get_eLinkStateUnk38_link_beastGateStepTick_812A8EC(), r5);
        if (player_data != 0xFFFFFFFF)
            r5 = beast_gate_check_link(player_data, r5);
    }

    call_battle_stepWaitForStateRunUpdate_link_beastGateStepTick_812A8EC(r5, r6);
}

Next link_beastGateStepTick_812A8EC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    beast_gate_step_tick(R3, R4, R5, R6, R7, R8, R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_runLinkPairSceneStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct { u32 result; bool z; } call_chatbox_mask_eFlags2009F38_result_chatbox_runLinkPairSceneStep;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_runLinkPairSceneStep call_chatbox_mask_eFlags2009F38_chatbox_runLinkPairSceneStep(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_runLinkPairSceneStep){ result, result == 0 };
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_chatbox_runLinkPairSceneStep(void) {
    return chatbox_get_state();
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_chatbox_runLinkPairSceneStep;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_chatbox_runLinkPairSceneStep call_chatbox_runScript_803FD9C_on_eTextScript201BA20_chatbox_runLinkPairSceneStep(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_chatbox_runLinkPairSceneStep){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_chatbox_runLinkPairSceneStep;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_chatbox_runLinkPairSceneStep call_link_dispatchModeHandler_803EAE4_chatbox_runLinkPairSceneStep(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_chatbox_runLinkPairSceneStep){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline u32 call_camera_copyLinkStateToEnd_chatbox_runLinkPairSceneStep(void) {
    return copy_link_state_to_end();
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_chatbox_runLinkPairSceneStep(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_chatbox_runLinkPairSceneStep(void) {
    return get_link_state_unk38();
}

SlotScanResult_sub_81323B0 scan_and_advance(u32 record, SubMenu *obj);
/* generated wrapper: sub_81323B0 calls its typed function scan_and_advance directly (C values, no guest registers) */
static inline u32 call_sub_81323B0_chatbox_runLinkPairSceneStep(u32 record, SubMenu *obj) {
    return scan_and_advance(record, obj).result;
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7; } call_e_compareLinkStates_result;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result call_e_compareLinkStates(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result){ R0, R1, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_menu_dispatchStateHandler_result_chatbox_runLinkPairSceneStep;
/* register form: generated wrapper: menu_dispatchStateHandler has no typed C interface yet */
static inline call_menu_dispatchStateHandler_result_chatbox_runLinkPairSceneStep call_menu_dispatchStateHandler_chatbox_runLinkPairSceneStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_dispatchStateHandler);
    return (call_menu_dispatchStateHandler_result_chatbox_runLinkPairSceneStep){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_chatbox_runLinkPairSceneStep;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_chatbox_runLinkPairSceneStep call_SetScreenFade_chatbox_runLinkPairSceneStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_chatbox_runLinkPairSceneStep){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepWaitForStateRunUpdate_result_chatbox_runLinkPairSceneStep;
/* register form: generated wrapper: battle_stepWaitForStateRunUpdate has no typed C interface yet */
static inline call_battle_stepWaitForStateRunUpdate_result_chatbox_runLinkPairSceneStep call_battle_stepWaitForStateRunUpdate_chatbox_runLinkPairSceneStep(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_stepWaitForStateRunUpdate);
    return (call_battle_stepWaitForStateRunUpdate_result_chatbox_runLinkPairSceneStep){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* The values a chatbox script may hand back and that later steps still use. */
typedef struct {
    u32 r3, r4;
    SubMenu *scene;   /* r5: the chatbox scene's state block */
} LinkSceneRegs;

/* Run a chatbox script, keeping the values it hands back. */
static void run_scene_script(LinkSceneRegs *regs, u32 script) {
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_chatbox_runLinkPairSceneStep out =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_chatbox_runLinkPairSceneStep(script, regs->r4, (u32)(uintptr_t)regs->scene);

    regs->r3 = out.r3;
    regs->r4 = out.r4;
    regs->scene = G(SubMenu, out.r5);
}

/* React to the chatbox request flags and pick the wait value at scene+0x26. */
static void handle_chatbox_flags(LinkSceneRegs *regs) {
    if (call_chatbox_mask_eFlags2009F38_chatbox_runLinkPairSceneStep(0x80).result == 0)
        return;

    if (!call_chatbox_mask_eFlags2009F38_chatbox_runLinkPairSceneStep(0x10).z) {
        regs->scene->ExitFlags = 1;
    } else {
        if (call_chatbox_mask_eFlags2009F38_chatbox_runLinkPairSceneStep(0x20).z)
            return;
        if (call_chatbox_GetState_8045F4C_chatbox_runLinkPairSceneStep() != 0) {
            regs->scene->ExitFlags = 1;
        } else {
            run_scene_script(regs, 0x23);
            regs->scene->ExitFlags = 0;
        }
    }

    regs->scene->CursorBPrev = regs->scene->ExitFlags != 0 ? 8 : 4;
}

/* Move the scene to state 0x34 and reset its sub-states. */
static void enter_scene_state_34(Rec_enter_scene_state_34_scene *scene) {
    scene->unk_01 = 0x34;
    scene->unk_02 = 0;
    scene->unk_03 = 0;
}

/* register form: the original holds the link-state address in r6 across this call and hands
 * whatever the menu handler leaves there to the battle step; the wrapper only sets r5. */
static call_menu_dispatchStateHandler_result_chatbox_runLinkPairSceneStep run_menu_handler(u32 scene, u32 link_state) {
    R6 = link_state;
    return call_menu_dispatchStateHandler_chatbox_runLinkPairSceneStep(scene);
}

/* Both link records match: act on the result of comparing the link states.
 * Returns the value the battle step receives in r6. */
static u32 handle_link_compare(LinkSceneRegs *regs, u32 link_state) {
    s32 result = call_e_compareLinkStates(regs->r4).r0;

    if (result <= 2) {
        regs->scene->JumpOffset01 = 0x38;
        regs->scene->JumpOffset02 = 0;
        regs->scene->TextParam = 4;

        if (result == 2) {
            run_scene_script(regs, 0x2A);
        } else {
            u32 status = 3;
            u32 script = 0x29;

            if (regs->scene->CursorBPrev == 8) {
                status = 4;
                script = 0x2A;
            }
            regs->scene->TextParam = status;
            run_scene_script(regs, script);
            regs->scene->CursorBPrev = 0x10;
        }
    } else if (result == 4) {
        call_menu_dispatchStateHandler_result_chatbox_runLinkPairSceneStep menu = run_menu_handler((u32)(uintptr_t)regs->scene, link_state);

        regs->scene = G(SubMenu, menu.r5);
        link_state = menu.r6;

        regs->scene->JumpOffset01 = menu.r0;
        regs->scene->JumpOffset02 = 0;
        regs->scene->JumpOffset03 = 0;

        if ((u32)regs->scene->JumpOffset01 >= 0x28)
            call_SetScreenFade_chatbox_runLinkPairSceneStep(0xC, 0x10);
    }

    return link_state;
}

/* Check the two 0x10-byte link records against the local link state.
 * Returns the value the battle step receives in r6. */
static u32 check_link_records(LinkSceneRegs *regs) {
    LinkState *link_state = call_link_getELinkStateAddress_803E8F8_chatbox_runLinkPairSceneStep();
    u32 records = call_sub_81323B0_chatbox_runLinkPairSceneStep(call_get_eLinkStateUnk38_chatbox_runLinkPairSceneStep(), regs->scene);
    u32 record, last_record, score;

    regs->r4 = records;
    if (records == 0xFFFFFFFF)
        return (u32)(uintptr_t)link_state;

    /* score is halved for each record, and again if its halfword at +2 matches */
    record = records;
    last_record = records + 0x10;
    score = 8;
    do {
        if (LD32(record + 4) != link_state->Unk_1c)
            return (u32)(uintptr_t)link_state;
        score >>= 1;
        if (LD16(record + 2) == link_state->Unk_0a)
            score >>= 1;
        record += 0x10;
    } while ((s32)record <= (s32)last_record);

    if (score == 0)
        return handle_link_compare(regs, (u32)(uintptr_t)link_state);

    if (score <= 1) {
        regs->scene->TextParam = 2;
        run_scene_script(regs, 0x25);
        enter_scene_state_34(G(Rec_enter_scene_state_34_scene, regs->scene));
    }
    return (u32)(uintptr_t)link_state;
}

/* Run the link mode handler and advance the link pair scene accordingly.
 * Returns the value the battle step receives in r6. */
static u32 update_link_pair(LinkSceneRegs *regs, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 mode = call_link_dispatchModeHandler_803EAE4_chatbox_runLinkPairSceneStep(regs->r3, regs->r4, r6,
                                                     r8, r9, r11, r12).r0;
    u32 copy_end;

    if (mode == 4) {
        enter_scene_state_34(G(Rec_enter_scene_state_34_scene, regs->scene));
        return r6;
    }
    if (mode == 1)
        return r6;

    regs->scene->TextParam = 1;

    /* the original's tests of this constant 1 against 0x10 and 8 never skip anything */
    regs->r4 = 1;
    copy_end = call_camera_copyLinkStateToEnd_chatbox_runLinkPairSceneStep();
    ST16(copy_end + 8, regs->scene->CursorBPrev);

    return check_link_records(regs);
}

/* One frame of the chatbox's link pair scene. */
static void run_link_pair_scene_step(u32 r3, u32 r4, SubMenu *scene, u32 r6,
                                     u32 r8, u32 r9, u32 r11, u32 r12) {
    LinkSceneRegs regs;
    u32 step_r6;

    regs.r3 = r3;
    regs.r4 = r4;
    regs.scene = scene;

    regs.scene->TextParam = 0;
    handle_chatbox_flags(&regs);
    step_r6 = update_link_pair(&regs, r6, r8, r9, r11, r12);

    /* its registers and flags are what this function returns */
    call_battle_stepWaitForStateRunUpdate_chatbox_runLinkPairSceneStep((u32)(uintptr_t)regs.scene, step_r6);
}

Next chatbox_runLinkPairSceneStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_link_pair_scene_step(R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stepDispatchByEntityArg2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepWaitForStateRunUpdate_result_battle_stepDispatchByEntityArg2;
/* register form: generated wrapper: battle_stepWaitForStateRunUpdate has no typed C interface yet */
static inline call_battle_stepWaitForStateRunUpdate_result_battle_stepDispatchByEntityArg2 call_battle_stepWaitForStateRunUpdate_battle_stepDispatchByEntityArg2(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_stepWaitForStateRunUpdate);
    return (call_battle_stepWaitForStateRunUpdate_result_battle_stepDispatchByEntityArg2){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_stepDispatchByEntityArg2 (0812ABEC): run the step handler chosen by the byte at
 * entity+2 (an offset into the table at A_off_812AC04), then the common
 * battle_stepWaitForStateRunUpdate with the entity in r5 and r6. */

/* register form: the handler is an arbitrary guest routine that may change r5 and r6, and
 * battle_stepWaitForStateRunUpdate must receive those post-handler values. GUEST_CALL_ADDR
 * returns only r0, so the updated r5 and r6 can only be read from the guest registers after
 * the handler returns. The handler is entered with r0 = its address and r1 = the table offset,
 * as in the original. */
static void run_step_handler_then_update(u32 handler, u32 table_offset) {
    (void)table_offset;
    GUEST_CALL_ADDR(handler);
    call_battle_stepWaitForStateRunUpdate_battle_stepDispatchByEntityArg2(R5, R6);
}

/* Read the handler table entry for this entity's step state. */
static void dispatch_entity_step(Rec_dispatch_entity_step_entity *entity) {
    u32 table_offset = entity->unk_02;
    u32 handler = off_812AC04[table_offset / sizeof(*off_812AC04)];
    run_step_handler_then_update(handler, table_offset);
}

Next battle_stepDispatchByEntityArg2(void) {
    /* The original's push {lr} / pop {pc} saves the caller's lr; the calls below overwrite it. */
    u32 return_addr = LR;
    dispatch_entity_step(G(Rec_dispatch_entity_step_entity, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── sub_812AC14 ── */
/* NOT VERIFIED: this has not been compiled or tested, and it may not match the original.
 *
 * sub_812AC14 is only an entry stub. It saves r4-r7 and lr, sets r7 = 12 and
 * branches into the shared code at loc_812AC2A, which pops that frame and returns.
 * The body of loc_812AC2A was not provided, so what r7 = 12 means in game terms is
 * unknown, and the shared code cannot be rewritten here.
 *
 * The listed conventions have no tail call. This assumes that GUEST_CALL can run
 * loc_812AC2A and get control back when it pops the lr saved below. It also assumes
 * that RETURN_TO_CALLER() still returns correctly if the shared code changes LR.
 * If either is false, convert this entry together with loc_812AC2A. */

#define SHARED_ENTRY_R7 0xC

/* register form: builds the guest stack frame that loc_812AC2A itself pops */
static void run_shared_code_from_812AC14(void) {
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);

    R7 = SHARED_ENTRY_R7;
    SET_FLAGS_NZ(R7);
    GUEST_CALL(loc_812AC2A);
}

Next sub_812AC14(void) {
    run_shared_code_from_812AC14();
    RETURN_TO_CALLER();
}

/* ── link_stepCommState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_link_stepCommState;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_link_stepCommState call_eStruct200BC30_getJumpOffset00_link_stepCommState(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_link_stepCommState){ R0, R1 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; bool c, v; } call_sub_803C612_result_link_stepCommState;
/* register form: generated wrapper: sub_803C612 has no typed C interface yet */
static inline call_sub_803C612_result_link_stepCommState call_sub_803C612_link_stepCommState(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803C612);
    return (call_sub_803C612_result_link_stepCommState){ R2, R3, R4, R5, R6, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_link_stepCommState;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_link_stepCommState call_link_dispatchModeHandler_803EAE4_link_stepCommState(u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;        /* the mode handlers can read the state offset */
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_link_stepCommState){ R0, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1; } call_battle_initWaitTimer_result;
/* register form: generated wrapper: battle_initWaitTimer has no typed C interface yet */
static inline call_battle_initWaitTimer_result call_battle_initWaitTimer_link_stepCommState(u32 r7) {
    R7 = r7;
    GUEST_CALL(battle_initWaitTimer);
    return (call_battle_initWaitTimer_result){ R1 };
}

typedef struct { u32 r0, r1; } call_test0x200bc50_0x5_813D60C_result;
/* register form: generated wrapper: test0x200bc50_0x5_813D60C has no typed C interface yet */
static inline call_test0x200bc50_0x5_813D60C_result call_test0x200bc50_0x5_813D60C(void) {
    GUEST_CALL(test0x200bc50_0x5_813D60C);
    return (call_test0x200bc50_0x5_813D60C_result){ R0, R1 };
}

/* register form: generated wrapper: initLinkState has no typed C interface yet */
static inline void call_initLinkState(void) {
    GUEST_CALL(initLinkState);
}

typedef struct { u32 r0, r1, r4, r5, r6, r7; bool c, v; } call_rfu_isLinkBusy_result;
/* register form: generated wrapper: rfu_isLinkBusy has no typed C interface yet */
static inline call_rfu_isLinkBusy_result call_rfu_isLinkBusy(void) {
    GUEST_CALL(rfu_isLinkBusy);
    return (call_rfu_isLinkBusy_result){ R0, R1, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_link_resetHardwareAndClearLinkBuffers_81440D8_result_link_stepCommState;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result_link_stepCommState call_link_resetHardwareAndClearLinkBuffers_81440D8_link_stepCommState(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result_link_stepCommState){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    COMM_SUBSTEP = 3,      /* byte of the comm state: nonzero once the shutdown wait has started */
    COMM_STATE_NEXT = 4    /* value written to advance the state or substate */
};

typedef struct {
    u32 r0;                /* left in r0; N/Z follow it */
    u32 cmpLhs, cmpRhs;    /* a comparison that yields the final C and V flags */
} CommStepResult;

/* Express C/V left by a callee as the operands of a subtraction that produces them. */
static CommStepResult comm_result_with_flags(u32 r0, bool carry, bool overflow) {
    CommStepResult result;

    result.r0 = r0;
    if (overflow) {
        result.cmpLhs = carry ? 0x80000000u : 0x7FFFFFFFu;
        result.cmpRhs = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result.cmpLhs = 0;
        result.cmpRhs = carry ? 0u : 1u;
    }
    return result;
}

static CommStepResult comm_result_after_cmp(u32 r0, u32 lhs, u32 rhs) {
    CommStepResult result = { r0, lhs, rhs };
    return result;
}

/* Run the current link mode handler, then advance the comm state once the link
 * has been wound down (with or without a jump offset pending). */
static CommStepResult step_comm_mode(u32 r3, u32 r4, u8 *comm, u32 r6, u32 stateOffset,
                                     u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 mode = call_link_dispatchModeHandler_803EAE4_link_stepCommState(r3, r4, r6, stateOffset, r8, r9, r11, r12).r0;

    if (call_eStruct200BC30_getJumpOffset00_link_stepCommState().r0 != 0) {
        if (mode != 4) {
            if (comm[3] == 0) {
                /* start the wait timer and come back next frame */
                call_battle_initWaitTimer_link_stepCommState(stateOffset);
                comm[3] = COMM_STATE_NEXT;
                return comm_result_after_cmp(COMM_STATE_NEXT, mode, 4);
            }
            u32 waiting = call_test0x200bc50_0x5_813D60C().r0;
            if (waiting != 0)
                return comm_result_after_cmp(waiting, mode, 4);
        }
        comm[stateOffset] = COMM_STATE_NEXT;
        return comm_result_after_cmp(COMM_STATE_NEXT, mode, 4);
    }

    if (mode != 4 && mode != 1) {
        if (comm[3] == 0) {
            call_initLinkState();
            comm[3] = COMM_STATE_NEXT;
            return comm_result_after_cmp(COMM_STATE_NEXT, mode, 1);
        }
        call_rfu_isLinkBusy_result busy = call_rfu_isLinkBusy();
        if (busy.r0 != 0)
            return comm_result_with_flags(busy.r0, busy.c, busy.v);
    }

    call_link_resetHardwareAndClearLinkBuffers_81440D8_result_link_stepCommState reset =
        call_link_resetHardwareAndClearLinkBuffers_81440D8_link_stepCommState();
    comm[stateOffset] = COMM_STATE_NEXT;
    return comm_result_with_flags(COMM_STATE_NEXT, reset.c, reset.v);
}

/* Head of link_stepCommState: jump offset 8 needs an extra setup call first. */
static CommStepResult start_comm_step(u32 r2, u32 r3, u32 r4, u8 *comm, u32 r6, u32 r7,
                                      u32 r8, u32 r9, u32 r11, u32 r12) {
    if (call_eStruct200BC30_getJumpOffset00_link_stepCommState().r0 == 8) {
        call_sub_803C612_result_link_stepCommState setup = call_sub_803C612_link_stepCommState(r2, r3, r4, r6, r7, r8, r9, r11, r12);
        r3 = setup.r3;
        r4 = setup.r4;
        r6 = setup.r6;
        r8 = setup.r8;
        r9 = setup.r9;
        r11 = setup.r11;
        r12 = setup.r12;
    }
    /* the state byte is at offset 2 */
    return step_comm_mode(r3, r4, comm, r6, 2, r8, r9, r11, r12);
}

Next link_stepCommState(void) {
    u32 savedR7 = R7;
    CommStepResult result = start_comm_step(R2, R3, R4, G(u8, R5), R6, R7, R8, R9, R11, R12);
    R0 = result.r0;
    R7 = savedR7;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

Next loc_812AC2A(void) {
    CommStepResult result = step_comm_mode(R3, R4, G(u8, R5), R6, R7, R8, R9, R11, R12);
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.r0);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── sub_812AC80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812AC80;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812AC80 call_eStruct200BC30_getJumpOffset00_sub_812AC80(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812AC80){ R0, R1 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result_sub_812AC80;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result_sub_812AC80 call_rfu_REQ_stopMode_sub_812AC80(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result_sub_812AC80){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_rfu_waitREQComplete_result_sub_812AC80;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_sub_812AC80 call_rfu_waitREQComplete_sub_812AC80(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_sub_812AC80){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: eStruct200BC30_getRef has no typed C interface yet */
static inline u32 call_eStruct200BC30_getRef(void) {
    GUEST_CALL(eStruct200BC30_getRef);
    return R0;
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812AC80;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812AC80 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812AC80(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812AC80){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_sub_812AC80;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812AC80 call_SetScreenFade_sub_812AC80(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812AC80){ R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_8132614_result_sub_812AC80;
/* register form: generated wrapper: sub_8132614 has no typed C interface yet */
static inline call_sub_8132614_result_sub_812AC80 call_sub_8132614_sub_812AC80(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8132614);
    return (call_sub_8132614_result_sub_812AC80){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_803C612_result_sub_812AC80;
/* register form: generated wrapper: sub_803C612 has no typed C interface yet */
static inline call_sub_803C612_result_sub_812AC80 call_sub_803C612_sub_812AC80(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803C612);
    return (call_sub_803C612_result_sub_812AC80){ R0, R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: The generated IsButtonPressed wrapper is unavailable.
 * The button test returns its result in the zero flag. */
static bool link_message_button_pressed(u32 buttons) {
    R0 = buttons;
    GUEST_CALL(IsButtonPressed);
    return !ZERO_FLAG();
}

/* register form: The final link handler consumes live registers from several
 * possible callees and replaces all four comparison flags when invoked. */
static void update_link_message(SubMenu *screen) {
    if (LD8((u32)(uintptr_t)screen + 2) != 8) {
        /* Stop wireless communication before showing the message. */
        R4 = 0x24;
        if (call_eStruct200BC30_getJumpOffset00_sub_812AC80().r0 != 0) {
            call_rfu_REQ_stopMode_sub_812AC80(R6, R7, R8, R9, R11, R12);
            call_rfu_waitREQComplete_sub_812AC80();

            if (LD8(call_eStruct200BC30_getRef() + 0xE) == 2)
                R4 = 0x30;
        }

        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812AC80(R4, R4, R5);
        screen = G(SubMenu, R5);
        ST8((u32)(uintptr_t)screen + 2, 8);
    }

    /* Link status 2 prevents dismissal with A or B. */
    if (LD8(call_eStruct200BC30_getRef() + 0xE) != 2 &&
        link_message_button_pressed(JOYPAD_B | JOYPAD_A)) {
        if (call_eStruct200BC30_getJumpOffset00_sub_812AC80().r0 != 0) {
            ST8((u32)(uintptr_t)screen + 2, 0xC);
            ST8((u32)(uintptr_t)screen + 3, 0);
            call_SetScreenFade_sub_812AC80(0xC, 0x10);
        } else {
            call_sub_8132614_sub_812AC80((u32)(uintptr_t)screen);
        }
    }

    /* Check again because dismissing the message can change the link state. */
    u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_sub_812AC80().r0;
    SET_FLAGS_CMP(jumpOffset, 8);
    if (jumpOffset == 8)
        call_sub_803C612_sub_812AC80(R2, R3, R4, R6, R7, R8, R9, R11, R12);
}

Next sub_812AC80(void) {
    u32 savedR4 = R4;
    u32 savedLR = LR;
    update_link_message(G(SubMenu, R5));
    R4 = savedR4;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── battle_runSceneInitStep_812ACF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_initSceneFromFade_result;
/* register form: generated wrapper: battle_initSceneFromFade has no typed C interface yet */
static inline call_battle_initSceneFromFade_result call_battle_initSceneFromFade(SubMenu *r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_initSceneFromFade);
    return (call_battle_initSceneFromFade_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_battle_runSceneInitStep_812ACF0;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_battle_runSceneInitStep_812ACF0 call_eStruct200BC30_getJumpOffset00_battle_runSceneInitStep_812ACF0(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_battle_runSceneInitStep_812ACF0){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_803C612_result_battle_runSceneInitStep_812ACF0;
/* register form: generated wrapper: sub_803C612 has no typed C interface yet */
static inline call_sub_803C612_result_battle_runSceneInitStep_812ACF0 call_sub_803C612_battle_runSceneInitStep_812ACF0(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803C612);
    return (call_sub_803C612_result_battle_runSceneInitStep_812ACF0){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

static void run_scene_init_step(SubMenu *scene, u32 arg6, u32 arg7, u32 arg8,
                                u32 arg9, u32 arg11, u32 arg12) {
    call_battle_initSceneFromFade_result init =
        call_battle_initSceneFromFade(scene, arg6, arg7, arg8, arg9, arg11, arg12);
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_battle_runSceneInitStep_812ACF0().r0;

    /* register form: The comparison supplies the outgoing flags unless
     * the final scene step runs and supplies its own flags. */
    SET_FLAGS_CMP(jump_offset, 8);
    if (jump_offset == 8) {
        call_sub_803C612_battle_runSceneInitStep_812ACF0(init.r2, init.r3, init.r4, init.r6, init.r7,
                         init.r8, init.r9, init.r11, init.r12);
    }
}

Next battle_runSceneInitStep_812ACF0(void) {
    run_scene_init_step(G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_812AD04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812AD04;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812AD04 call_link_dispatchModeHandler_803EAE4_sub_812AD04(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812AD04){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline u32 call_camera_copyLinkStateToEnd_sub_812AD04(void) {
    return copy_link_state_to_end();
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_sub_812AD04(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812AD04(void) {
    return get_link_state_unk38();
}

typedef struct { Rec_link_players_ready_records *r0; u32 r2, r3, r6, r7; } call_sub_81323B0_result_sub_812AD04;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812AD04 call_sub_81323B0_sub_812AD04(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812AD04){ G(Rec_link_players_ready_records, R0), R2, R3, R6, R7 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_sub_812AD04;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_sub_812AD04 call_sub_803DD60_sub_812AD04(void) {
    GUEST_CALL(sub_803DD60);
    return (call_sub_803DD60_result_sub_812AD04){ R0, R7 };
}

LinkConnectionTypes read_link_connection_type(Rec_link_players_ready_records *base);
typedef struct { u32 first; u32 second; } call_camera_readLinkConnectionType_result;
/* generated wrapper: camera_readLinkConnectionType calls its typed function read_link_connection_type directly (C values, no guest registers) */
static inline call_camera_readLinkConnectionType_result call_camera_readLinkConnectionType(Rec_link_players_ready_records *base) {
    LinkConnectionTypes result = read_link_connection_type(base);
    return (call_camera_readLinkConnectionType_result){ result.first, result.second };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepWaitForStateRunUpdate_result_sub_812AD04;
/* register form: generated wrapper: battle_stepWaitForStateRunUpdate has no typed C interface yet */
static inline call_battle_stepWaitForStateRunUpdate_result_sub_812AD04 call_battle_stepWaitForStateRunUpdate_sub_812AD04(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_stepWaitForStateRunUpdate);
    return (call_battle_stepWaitForStateRunUpdate_result_sub_812AD04){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_sub_812AD04(void) {
    return read_jump_offset00().offset_byte;
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_803C612_result_sub_812AD04;
/* register form: generated wrapper: sub_803C612 has no typed C interface yet */
static inline call_sub_803C612_result_sub_812AD04 call_sub_803C612_sub_812AD04(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803C612);
    return (call_sub_803C612_result_sub_812AD04){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_drawIfFlagSet_812B504_result_sub_812AD04;
/* register form: generated wrapper: sprite_drawIfFlagSet_812B504 has no typed C interface yet */
static inline call_sprite_drawIfFlagSet_812B504_result_sub_812AD04 call_sprite_drawIfFlagSet_812B504_sub_812AD04(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_drawIfFlagSet_812B504);
    return (call_sprite_drawIfFlagSet_812B504_result_sub_812AD04){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Both players must report matching link data and compatible connection types. */
static bool link_players_ready(Rec_link_players_ready_records *records, Rec_link_players_ready_linkState *linkState, Rec_link_players_ready_state *state) {
    if (records == A_off_812AE30)
        return false;

    for (u32 i = 0; i < 2; ++i) {
        Rec_link_players_ready_records *record = G(Rec_link_players_ready_records, (uintptr_t)records + i * 0x10);
        if (record->unk_04 != linkState->unk_1C)
            return false;
        if (record->unk_02 != linkState->unk_0A)
            return false;
    }

    u16 selectedType = state->unk_26;
    if (selectedType != 0x10 && selectedType != 8)
        return false;

    bool secondPlayer = call_sub_803DD60_sub_812AD04().r0 != 0;
    call_camera_readLinkConnectionType_result types =
        call_camera_readLinkConnectionType(records);
    u32 localType = secondPlayer ? types.second : types.first;
    u32 remoteType = secondPlayer ? types.first : types.second;

    if (localType != selectedType)
        return false;

    return remoteType == 0x10 || (selectedType == 0x10 && remoteType == 8);
}

static void update_link_wait_state(u32 modeArg, u32 context, u32 linkContext,
                                   u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    call_link_dispatchModeHandler_803EAE4_result_sub_812AD04 dispatch =
        call_link_dispatchModeHandler_803EAE4_sub_812AD04(modeArg, context, linkContext,
                                              arg8, arg9, arg11, arg12);
    u32 state = dispatch.r5;
    u32 updateContext = dispatch.r6;
    u32 status = dispatch.r0;
    u8 nextState = 0;

    if (status == 4) {
        nextState = 0x34;
    } else if (status != 1) {
        /* Publish the selected connection type when the link permits it. */
        if (!(status & 0x10)) {
            u32 outgoing = call_camera_copyLinkStateToEnd_sub_812AD04();
            ST16(outgoing + 8, LD16(state + 0x26));
        }

        if (!(status & 8)) {
            LinkState *linkState = call_link_getELinkStateAddress_803E8F8_sub_812AD04();
            u32 linkData = call_get_eLinkStateUnk38_sub_812AD04();
            Rec_link_players_ready_records *records = call_sub_81323B0_sub_812AD04(linkData, state).r0;
            updateContext = (u32)(uintptr_t)linkState;

            if (link_players_ready(records, G(Rec_link_players_ready_linkState, linkState), G(Rec_link_players_ready_state, state)))
                nextState = 0x3C;
        }
    }

    if (nextState != 0) {
        ST8(state + 1, nextState);
        ST8(state + 2, 0);
        ST8(state + 3, 0);
    }

    /* Run the common battle update even while waiting for the other player. */
    call_battle_stepWaitForStateRunUpdate_result_sub_812AD04 update =
        call_battle_stepWaitForStateRunUpdate_sub_812AD04(state, updateContext);
    u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_sub_812AD04();

    if (jumpOffset == 8) {
        call_sub_803C612_sub_812AD04(update.r2, update.r3, update.r4, update.r6, update.r7,
                        update.r8, update.r9, update.r11, update.r12);
    } else if (jumpOffset == 0) {
        call_sprite_drawIfFlagSet_812B504_sub_812AD04(update.r5);
    }
}

Next sub_812AD04(void) {
    update_link_wait_state(R3, R4, R6, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── commMenu_runStateHandlerAndDraw_812ADFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_commMenu_runStateHandlerAndDraw_812ADFC;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_commMenu_runStateHandlerAndDraw_812ADFC call_eStruct200BC30_getJumpOffset00_commMenu_runStateHandlerAndDraw_812ADFC(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_commMenu_runStateHandlerAndDraw_812ADFC){ R0, R1 };
}

typedef struct { u32 r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_803C612_result;
/* register form: generated wrapper: sub_803C612 has no typed C interface yet */
static inline call_sub_803C612_result call_sub_803C612(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803C612);
    return (call_sub_803C612_result){ R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepWaitForStateRunUpdate_result_commMenu_runStateHandlerAndDraw_812ADFC;
/* register form: generated wrapper: battle_stepWaitForStateRunUpdate has no typed C interface yet */
static inline call_battle_stepWaitForStateRunUpdate_result_commMenu_runStateHandlerAndDraw_812ADFC call_battle_stepWaitForStateRunUpdate_commMenu_runStateHandlerAndDraw_812ADFC(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_stepWaitForStateRunUpdate);
    return (call_battle_stepWaitForStateRunUpdate_result_commMenu_runStateHandlerAndDraw_812ADFC){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_drawIfFlagSet_812B504_result_commMenu_runStateHandlerAndDraw_812ADFC;
/* register form: generated wrapper: sprite_drawIfFlagSet_812B504 has no typed C interface yet */
static inline call_sprite_drawIfFlagSet_812B504_result_commMenu_runStateHandlerAndDraw_812ADFC call_sprite_drawIfFlagSet_812B504_commMenu_runStateHandlerAndDraw_812ADFC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_drawIfFlagSet_812B504);
    return (call_sprite_drawIfFlagSet_812B504_result_commMenu_runStateHandlerAndDraw_812ADFC){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte at +2 of the menu struct: current state, as a byte offset into the handler table. */
#define COMM_MENU_STATE_OFFSET 2
/* eStruct200BC30 jump offset at which sub_803C612 also runs (once the menu has left state 0). */
#define JUMP_OFFSET_8 8

/* r5 and r6 as the state handler leaves them. */
typedef struct {
    u32 menu;
    u32 r6;
} CommMenuHandlerRegs;

/* Exit flags: C and V are those of addA + addB, N and Z are those of nzValue. */
typedef struct {
    u32 nzValue;
    u32 addA;
    u32 addB;
} CommMenuExitFlags;

/* register form: calls the state handler through its table address; the following
 * battle step needs r5 and r6 exactly as the handler leaves them. */
static CommMenuHandlerRegs call_commMenuStateHandler(u32 handler, u32 stateOffset) {
    CommMenuHandlerRegs regs;

    R0 = handler;
    R1 = stateOffset;
    GUEST_CALL_ADDR(handler);
    regs.menu = R5;
    regs.r6 = R6;
    return regs;
}

/* Pick operands that reproduce the given flags. */
static CommMenuExitFlags commMenu_encodeFlags(bool n, bool z, bool c, bool v) {
    CommMenuExitFlags flags;

    if (z)
        flags.nzValue = 0;
    else if (n)
        flags.nzValue = 0x80000000;
    else
        flags.nzValue = 1;

    if (c && v) {
        flags.addA = 0x80000000;
        flags.addB = 0x80000000;
    } else if (c) {
        flags.addA = 0xFFFFFFFF;
        flags.addB = 1;
    } else if (v) {
        flags.addA = 0x7FFFFFFF;
        flags.addB = 1;
    } else {
        flags.addA = 0;
        flags.addB = 0;
    }
    return flags;
}

/* Run one frame of the comm menu: its current state handler, then the battle
 * state update, then draw its sprite if the jump offset is 0. */
static CommMenuExitFlags commMenu_runStateHandlerAndDraw(SubMenu *menu, u32 r2, u32 r3, u32 r4, u32 r6,
                                                         u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 stateOffset;
    u32 handler;
    u32 jumpOffset;
    CommMenuHandlerRegs afterHandler;
    call_battle_stepWaitForStateRunUpdate_result_commMenu_runStateHandlerAndDraw_812ADFC afterStep;
    call_sprite_drawIfFlagSet_812B504_result_commMenu_runStateHandlerAndDraw_812ADFC drawn;

    if (call_eStruct200BC30_getJumpOffset00_commMenu_runStateHandlerAndDraw_812ADFC().r0 == JUMP_OFFSET_8
            && menu->JumpOffset02 != 0) {
        menu = call_sub_803C612(r2, r3, r4, r6, r7, r8, r9, r11, r12).r5;
    }

    /* link_stepCommState, chatbox_dispatchEventByOffset or battle_initSceneFromFade */
    stateOffset = menu->JumpOffset02;
    handler = off_812AE30[stateOffset / sizeof(*off_812AE30)];
    afterHandler = call_commMenuStateHandler(handler, stateOffset);

    afterStep = call_battle_stepWaitForStateRunUpdate_commMenu_runStateHandlerAndDraw_812ADFC(afterHandler.menu, afterHandler.r6);

    jumpOffset = call_eStruct200BC30_getJumpOffset00_commMenu_runStateHandlerAndDraw_812ADFC().r0;
    if (jumpOffset != 0) {
        /* flags of `cmp jumpOffset, #0`: C set, V clear */
        return commMenu_encodeFlags((s32)jumpOffset < 0, false, true, false);
    }

    drawn = call_sprite_drawIfFlagSet_812B504_commMenu_runStateHandlerAndDraw_812ADFC(afterStep.r5);
    return commMenu_encodeFlags(drawn.n, drawn.z, drawn.c, drawn.v);
}

Next commMenu_runStateHandlerAndDraw_812ADFC(void) {
    CommMenuExitFlags flags = commMenu_runStateHandlerAndDraw(G(SubMenu, R5), R2, R3, R4, R6, R7, R8, R9, R11, R12);
    SET_FLAGS_ADD(flags.addA, flags.addB);
    SET_FLAGS_NZ(flags.nzValue);
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchEventByOffset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38_chatbox_dispatchEventByOffset(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_chatbox_dispatchEventByOffset;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_chatbox_dispatchEventByOffset call_eStruct200BC30_getJumpOffset00_chatbox_dispatchEventByOffset(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_chatbox_dispatchEventByOffset){ R0 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_chatbox_dispatchEventByOffset;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_chatbox_dispatchEventByOffset call_SetScreenFade_chatbox_dispatchEventByOffset(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_chatbox_dispatchEventByOffset){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_8132614_result_chatbox_dispatchEventByOffset;
/* register form: generated wrapper: sub_8132614 has no typed C interface yet */
static inline call_sub_8132614_result_chatbox_dispatchEventByOffset call_sub_8132614_chatbox_dispatchEventByOffset(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8132614);
    return (call_sub_8132614_result_chatbox_dispatchEventByOffset){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_dispatchEventByOffset: 0812AE3C-0812AE74 THUMB
 * Input r5 is the chatbox event object. Nothing is returned directly: the
 * registers and flags are whatever the last callee left behind, as in the original. */
static void dispatch_event_by_offset(SubMenu *target) {
    /* If flag 0x80 is set and flag 0x08 is clear, there is nothing to dispatch. */
    if (!call_chatbox_mask_eFlags2009F38_chatbox_dispatchEventByOffset(0x80).z) {
        if (call_chatbox_mask_eFlags2009F38_chatbox_dispatchEventByOffset(0x08).z)
            return;
    }

    /* Otherwise, dispatch on the jump offset. */
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_chatbox_dispatchEventByOffset().r0;
    if (jump_offset == 0) {
        call_sub_8132614_chatbox_dispatchEventByOffset((uintptr_t)target);
        return;
    }

    /* Start the screen fade and mark the object's state fields. */
    target->JumpOffset02 = 8;
    target->JumpOffset03 = 0;
    call_SetScreenFade_chatbox_dispatchEventByOffset(0x0C, 0x10);
}

/* Entry point: pass the event object (r5) to the typed function, then return to the caller.
 * The original's pop {pc} returns to the entry LR, which the callees overwrite, so save it first. */
Next chatbox_dispatchEventByOffset(void) {
    u32 return_addr = LR;
    dispatch_event_by_offset(G(SubMenu, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_initSceneFromFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_battle_initSceneFromFade;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_initSceneFromFade call_IsScreenFadeActive_battle_initSceneFromFade(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_initSceneFromFade){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_initScene_8129248_result_battle_initSceneFromFade;
/* register form: generated wrapper: battle_initScene_8129248 has no typed C interface yet */
static inline call_battle_initScene_8129248_result_battle_initSceneFromFade call_battle_initScene_8129248_battle_initSceneFromFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_initScene_8129248);
    return (call_battle_initScene_8129248_result_battle_initSceneFromFade){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_loadEntityJumpOffset00Gfx_812B530_result_battle_initSceneFromFade;
/* register form: generated wrapper: loadEntityJumpOffset00Gfx_812B530 has no typed C interface yet */
static inline call_loadEntityJumpOffset00Gfx_812B530_result_battle_initSceneFromFade call_loadEntityJumpOffset00Gfx_812B530_battle_initSceneFromFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(loadEntityJumpOffset00Gfx_812B530);
    return (call_loadEntityJumpOffset00Gfx_812B530_result_battle_initSceneFromFade){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r5; } call_chatbox_8040818_result_battle_initSceneFromFade;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_battle_initSceneFromFade call_chatbox_8040818_battle_initSceneFromFade(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_battle_initSceneFromFade){ R2, R5 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8132614_result_battle_initSceneFromFade;
/* register form: generated wrapper: sub_8132614 has no typed C interface yet */
static inline call_sub_8132614_result_battle_initSceneFromFade call_sub_8132614_battle_initSceneFromFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8132614);
    return (call_sub_8132614_result_battle_initSceneFromFade){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord_battle_initSceneFromFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_screens3_loadBackgroundTiles_result_battle_initSceneFromFade;
/* register form: generated wrapper: screens3_loadBackgroundTiles has no typed C interface yet */
static inline call_screens3_loadBackgroundTiles_result_battle_initSceneFromFade call_screens3_loadBackgroundTiles_battle_initSceneFromFade(void) {
    GUEST_CALL(screens3_loadBackgroundTiles);
    return (call_screens3_loadBackgroundTiles_result_battle_initSceneFromFade){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_initSceneFromFade;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_initSceneFromFade call_battle_spawnEStructRecordsFromTable_80465A0_battle_initSceneFromFade(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_initSceneFromFade){ R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result call_eStruct200BC30_getJumpOffset00_battle_initSceneFromFade(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result){ R0, R1 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result_battle_initSceneFromFade;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result_battle_initSceneFromFade call_rfu_REQ_stopMode_battle_initSceneFromFade(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result_battle_initSceneFromFade){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_rfu_waitREQComplete_result_battle_initSceneFromFade;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_battle_initSceneFromFade call_rfu_waitREQComplete_battle_initSceneFromFade(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_battle_initSceneFromFade){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

static void init_battle_scene_from_fade(SubMenu *scene) {
    if (call_IsScreenFadeActive_battle_initSceneFromFade().z)
        return;

    scene = G(SubMenu, call_battle_initScene_8129248_battle_initSceneFromFade((u32)(uintptr_t)scene).r5);
    call_loadEntityJumpOffset00Gfx_812B530_battle_initSceneFromFade((u32)(uintptr_t)scene);
    scene = G(SubMenu, call_chatbox_8040818_battle_initSceneFromFade().r5);
    scene = G(SubMenu, call_sub_8132614_battle_initSceneFromFade((u32)(uintptr_t)scene).r5);

    /* Select the next scene step and reset its counter. */
    u8 nextStep = LD8((u32)(uintptr_t)scene + 2) < 0x14 ? 0x10 : 0x2C;
    ST8((u32)(uintptr_t)scene + 3, nextStep);
    ST8((u32)(uintptr_t)scene + 0x1E, 0);

    call_ZeroFillByWord_battle_initSceneFromFade(A_unk_20251A0, 0x10);
    call_screens3_loadBackgroundTiles_result_battle_initSceneFromFade background =
        call_screens3_loadBackgroundTiles_battle_initSceneFromFade();
    call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_initSceneFromFade entities =
        call_battle_spawnEStructRecordsFromTable_80465A0_battle_initSceneFromFade(A_byte_8129150);

    /* Stop wireless communication if the entity has an active state. */
    u32 state = call_eStruct200BC30_getJumpOffset00_battle_initSceneFromFade().r0;
    /* register form: Only this return path supplies comparison flags.
     * Both other paths must retain all four flags from their last callee. */
    SET_FLAGS_CMP(state, 0);
    if (state == 0)
        return;

    call_rfu_REQ_stopMode_battle_initSceneFromFade(entities.r6, entities.r7, background.r8,
                          background.r9, background.r11, background.r12);
    call_rfu_waitREQComplete_battle_initSceneFromFade();
}

Next battle_initSceneFromFade(void) {
    init_battle_scene_from_fade(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── pet_tickEntitiesAndExitToMap_812AEC8 ── */
/* register form: calls entity_runAllUpdateHandlers_80465BC outside this file, which has no typed C interface yet */
static void run_entity_updates_sub_812AEC8(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
}

/* register form: calls battle_updateEStructSprites_80465F8 outside this file, which has no typed C interface yet */
static void tick_secondary_handlers(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_screen_fade_active_sub_812AEC8(void) {
    u32 result = screen_fade_active_flag();
    return ((u32)result == (u32)1);
}

u32 pet_menuExitToMap(Toolkit *toolkit);
/* generated wrapper: pet_menuExitToMap_811F708 calls its typed function pet_menuExitToMap directly (C values, no guest registers) */
static inline void call_exit_to_overworld_map(void) {
    pet_menuExitToMap(&eToolkit);
}

/* Advance all entity update handlers and secondary ticks, then return to the
 * overworld map unless a screen fade is currently in progress. */
static void process_tick_and_fade_exit(void) {
    run_entity_updates_sub_812AEC8();
    tick_secondary_handlers();
    if (!call_screen_fade_active_sub_812AEC8())
        call_exit_to_overworld_map();
}

/* pet_tickEntitiesAndExitToMap_812AEC8() -> void; output registers and flags pass through from callees. */
Next pet_tickEntitiesAndExitToMap_812AEC8(void) {
    process_tick_and_fade_exit();
    RETURN_TO_CALLER();
}

/* ── battle_object_updateDispatcher_812AEE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_812B26C_result;
/* register form: generated wrapper: battle_stepWaitForStateRunUpdate has no typed C interface yet */
static inline call_sub_812B26C_result call_sub_812B26C(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_stepWaitForStateRunUpdate);
    return (call_sub_812B26C_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle object update dispatcher (battle_object_updateDispatcher_812AEE0).
 *
 * r5 points to a battle object; byte 2 of the object selects one update
 * handler from the table at off_812AEF8. The original performs the call
 * with `mov lr, pc; bx r0`, so each handler is entered with r0 = its own
 * table entry (handlers reach the parameter data stored after their code
 * through it) and r1 = the selector byte, while r5/r6/r10 pass through
 * unchanged. When the handler returns, the shared post-update routine
 * battle_stepWaitForStateRunUpdate runs with the r5/r6 the handler left behind; its results
 * in r5 r8 r9 r10 r11 r12 are this function's outputs. */

/* register form: one-shot helper for the dispatch-table call — the
 * handler address is only known at runtime (mov lr, pc; bx r0), so no
 * generated wrapper covers it, and the handler must see r5/r6/r10
 * exactly as they sit in the guest register file. */
static u32 call_handler_from_table(u32 handler, u32 table_entry, u32 selector) {
    R0 = table_entry;
    R1 = selector;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* register form: the handler is selected at runtime from the dispatch
 * table, so which registers it clobbers (notably r5/r6, which the
 * post-update routine then consumes) cannot be expressed in typed C —
 * the state after the indirect call has to be read back from the guest
 * register file, and the final outputs written back there. */
static void update_battle_object(void) {
    u32 selector = LD8(R5 + 2);
    u32 handler  = LD32(A_off_812AEF8 + selector);

    /* mov lr, pc; bx r0: run the selected update handler with
     * r0 = its own table entry, r1 = the selector byte. */
    call_handler_from_table(handler, handler, selector);

    /* Shared tail: the post-update step runs on the object state as the
     * handler left it (r10 passes through the wrapper untouched). */
    call_sub_812B26C_result post = call_sub_812B26C(R5, R6);

    R5  = post.r5;
    R8  = post.r8;
    R9  = post.r9;
    R10 = post.r10;
    R11 = post.r11;
    R12 = post.r12;
}

Next battle_object_updateDispatcher_812AEE0(void) {
    /* Everything happens in register form: update_battle_object() runs
     * the dispatched handler plus the shared post-update routine and
     * leaves the outputs (r5 r8 r9 r10 r11 r12) in the guest registers. */
    update_battle_object();
    RETURN_TO_CALLER();
}

/* ── chatbox_checkMaskPollInputs_812AEFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_812AEFC(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct {
    u32 scratch0, scratch1, scratch2, scratch3, scratch4, menu_record, aux_a, scratch7, scratch8, scratch9, toolkit_out, aux_b, scratch12;
    bool z, n, c, v;
} call_sub_8132614_result;
/* register form: generated wrapper: sub_8132614 has no typed C interface yet */
static inline call_sub_8132614_result call_sub_8132614(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8132614);
    return (call_sub_8132614_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bits of the chatbox event word (eFlags2009F38) that the poll reads. */
enum {
    CHATBOX_FLAG_GATE = 0x80,  /* when set, the skip flag is checked too */
    CHATBOX_FLAG_SKIP = 0x08,  /* when set together with the gate, the step is skipped */
};

/* Values the poll leaves behind: the menu record and the two auxiliary values. */
typedef struct {
    u32 menu_record;
    u32 aux_a;
    u32 aux_b;
} ChatboxRegs;

/* Runs the chatbox step (sub_8132614) unless the gate flag is set and the skip
 * flag is clear. Returns the values unchanged when it skips the step. */
static ChatboxRegs run_chatbox_step(u32 menu_record, u32 aux_a, u32 aux_b) {
    /* Gate flag set (result nonzero) means we also test the skip flag. */
    bool gate_set = !call_chatbox_mask_eFlags2009F38_sub_812AEFC(CHATBOX_FLAG_GATE);
    if (gate_set && call_chatbox_mask_eFlags2009F38_sub_812AEFC(CHATBOX_FLAG_SKIP)) {
        ChatboxRegs unchanged = { menu_record, aux_a, aux_b };
        return unchanged;
    }

    call_sub_8132614_result step = call_sub_8132614(menu_record);
    ChatboxRegs out = { step.menu_record, step.aux_a, step.aux_b };
    return out;
}

/* chatbox_checkMaskPollInputs_812AEFC: passes the menu record and two auxiliary values through the poll */
Next chatbox_checkMaskPollInputs_812AEFC(void) {
    ChatboxRegs out = run_chatbox_step(R5, R6, R11);
    R5 = out.menu_record;
    R6 = out.aux_a;
    R11 = out.aux_b;
    RETURN_TO_CALLER();
}

/* ── sub_812AF14 ── */
/* This stub does nothing. */
static void noop_812AF14(void) {
}

Next sub_812AF14(void) {
    noop_812AF14();
    RETURN_TO_CALLER();
}

/* ── scene_loadAndStartCutscene_812AF18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_and_load_init_refs(void);
/* generated wrapper: decomp_buildInitRefTable_812AF3C calls its typed function build_and_load_init_refs directly (C values, no guest registers) */
static inline void call_decomp_buildInitRefTable_812AF3C(void) {
    build_and_load_init_refs();
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_decompAndCopyData_result_scene_loadAndStartCutscene_812AF18;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_scene_loadAndStartCutscene_812AF18 call_decompAndCopyData_scene_loadAndStartCutscene_812AF18(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_scene_loadAndStartCutscene_812AF18){ R1, R2, R3, R4, R5, R6, R7 };
}

void load_decompressed_asset(void);
/* generated wrapper: loadDecompressedAsset_812AF78 calls its typed function load_decompressed_asset directly (C values, no guest registers) */
static inline void call_loadDecompressedAsset_812AF78(void) {
    load_decompressed_asset();
}

TextScriptLoadResult load_and_run_embedded_archive(void);
/* generated wrapper: textScript_loadAndRunEmbeddedArchive_812AF84 calls its typed function load_and_run_embedded_archive directly (C values, no guest registers) */
static inline void call_textScript_loadAndRunEmbeddedArchive_812AF84(void) {
    load_and_run_embedded_archive();
}

void decomp_init_refs(void);
/* generated wrapper: sprite_decompInitRefs_812AF98 calls its typed function decomp_init_refs directly (C values, no guest registers) */
static inline void call_sprite_decompInitRefs_812AF98(void) {
    decomp_init_refs();
}

void load_init_refs(void);
/* generated wrapper: sprite_decompressInitRefAssets_812AFA4 calls its typed function load_init_refs directly (C values, no guest registers) */
static inline void call_sprite_decompressInitRefAssets_812AFA4(void) {
    load_init_refs();
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_scene_loadAndStartCutscene_812AF18(void) {
    hide_chatbox_visible(&eToolkit);
}

/* Load and start a cutscene: build the init-ref table, decompress the
 * cutscene data, then run its text script, sprites and chatbox.
 * The original restores r5 from the stack on return, so the caller's r5
 * comes back out unchanged. */
static u32 load_and_start_cutscene(u32 callers_r5) {
    call_decomp_buildInitRefTable_812AF3C();
    call_decompAndCopyData_scene_loadAndStartCutscene_812AF18(A_off_812B08C);
    call_loadDecompressedAsset_812AF78();
    call_textScript_loadAndRunEmbeddedArchive_812AF84();
    call_sprite_decompInitRefs_812AF98();
    call_sprite_decompressInitRefAssets_812AFA4();
    call_chatbox_8040818_scene_loadAndStartCutscene_812AF18();
    return callers_r5;
}

/* scene_loadAndStartCutscene_812AF18: inputs r10 lr, output r5 (unchanged) */
Next scene_loadAndStartCutscene_812AF18(void) {
    R5 = load_and_start_cutscene(R5);
    RETURN_TO_CALLER();
}

/* ── decomp_buildInitRefTable_812AF3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 entry, extra_1, extra_2, extra_3, extra_4; } call_getKeyedTableEntry_811FB84_result_decomp_buildInitRefTable_812AF3C;
/* register form: generated wrapper: getKeyedTableEntry_811FB84 has no typed C interface yet */
static inline call_getKeyedTableEntry_811FB84_result_decomp_buildInitRefTable_812AF3C call_getKeyedTableEntry_811FB84_decomp_buildInitRefTable_812AF3C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return (call_getKeyedTableEntry_811FB84_result_decomp_buildInitRefTable_812AF3C){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 out_1, out_2, out_3; } call_decompAndCopyData_result_decomp_buildInitRefTable_812AF3C;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_decomp_buildInitRefTable_812AF3C call_decompAndCopyData_decomp_buildInitRefTable_812AF3C(u32 *r0) {
    R0 = (u32)(uintptr_t)r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_decomp_buildInitRefTable_812AF3C){ R1, R2, R3 };
}

#define INIT_REF_SOURCE_SIZE 0x60  /* 8 records of 12 bytes */

enum {
    WORD_SIZE = 4,               /* bytes per u32 entry */
    PLAIN_WORDS_PER_RECORD = 2,  /* words copied unchanged after each lookup */
};

/* Build a zero-terminated list of init refs in RAM and process it.
 * Each source record is { key, index, word1, word2 }: the key and index pick a
 * table entry that becomes the ref's first word, and the other two words are
 * copied unchanged. A source record is 16 bytes only if all four are distinct,
 * so the loop advances by 4 bytes per word read. */
void build_and_load_init_refs(void) {
    u32 src = 0;
    u32 dst = 0;

    do {
        u32 key = off_812B024[src / sizeof(*off_812B024)];
        src += WORD_SIZE;
        u32 index = off_812B024[src / sizeof(*off_812B024)];
        src += WORD_SIZE;

        unk_201D020[dst / sizeof(*unk_201D020)] =
            call_getKeyedTableEntry_811FB84_decomp_buildInitRefTable_812AF3C(key, index).entry;
        dst += WORD_SIZE;

        for (int i = 0; i < PLAIN_WORDS_PER_RECORD; i++) {
            unk_201D020[dst / sizeof(*unk_201D020)] = off_812B024[src / sizeof(*off_812B024)];
            dst += WORD_SIZE;
            src += WORD_SIZE;
        }
    } while (src < INIT_REF_SOURCE_SIZE);

    unk_201D020[dst / sizeof(*unk_201D020)] = 0;  /* list terminator */
    call_decompAndCopyData_decomp_buildInitRefTable_812AF3C(unk_201D020);
}

/* decomp_buildInitRefTable_812AF3C(); r4-r7 are left as on entry */
Next decomp_buildInitRefTable_812AF3C(void) {
    build_and_load_init_refs();
    RETURN_TO_CALLER();
}

/* ── loadDecompressedAsset_812AF78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_decompAndCopyData_result_loadDecompressedAsset_812AF78;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_loadDecompressedAsset_812AF78 call_decompAndCopyData_loadDecompressedAsset_812AF78(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_loadDecompressedAsset_812AF78){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Hand the init-refs table at off_812B0E8 to decompAndCopyData.
 * Its results (r1-r7) stay in the registers the wrapper leaves them in. */
void load_decompressed_asset(void) {
    call_decompAndCopyData_loadDecompressedAsset_812AF78(A_off_812B0E8);
}

/* loadDecompressedAsset_812AF78: thin adapter over the typed function. */
Next loadDecompressedAsset_812AF78(void) {
    load_decompressed_asset();
    RETURN_TO_CALLER();
}

/* ── textScript_loadAndRunEmbeddedArchive_812AF84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 init_first, init_second, init_third, init_fourth; bool c, v; } call_decompAndCopyData_result_textScript_loadAndRunEmbeddedArchive_812AF84;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_textScript_loadAndRunEmbeddedArchive_812AF84 call_decompAndCopyData_textScript_loadAndRunEmbeddedArchive_812AF84(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_textScript_loadAndRunEmbeddedArchive_812AF84){ R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 grid_first, grid_second; } call_battle_loadTileGridByNavi_8123300_result;
/* register form: generated wrapper: battle_loadTileGridByNavi_8123300 has no typed C interface yet */
static inline call_battle_loadTileGridByNavi_8123300_result call_battle_loadTileGridByNavi_8123300(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_loadTileGridByNavi_8123300);
    return (call_battle_loadTileGridByNavi_8123300_result){ R4, R7 };
}

/* Results of loading the embedded text-script archive: the grid fields come from the
 * tile-grid loader, the init fields from the decompression step. */

/* Decompress the script's init-reference table, then load the tile grid for the
 * embedded archive from its three fixed buffers. */
TextScriptLoadResult load_and_run_embedded_archive(void) {
    TextScriptLoadResult out;
    call_decompAndCopyData_result_textScript_loadAndRunEmbeddedArchive_812AF84 init =
        call_decompAndCopyData_textScript_loadAndRunEmbeddedArchive_812AF84(A_byte_812B168);
    call_battle_loadTileGridByNavi_8123300_result grid =
        call_battle_loadTileGridByNavi_8123300(A_off_812AFE4,
                                               A_eTextScript201BA20,
                                               A_eDecompBuffer2013A00);
    out.grid_first = grid.grid_first;
    out.init_second = init.init_second;
    out.init_third = init.init_third;
    out.grid_second = grid.grid_second;
    return out;
}

/* textScript_loadAndRunEmbeddedArchive_812AF84 (0812AF84): no arguments,
 * returns the four result values as described above. */
Next textScript_loadAndRunEmbeddedArchive_812AF84(void) {
    TextScriptLoadResult res = load_and_run_embedded_archive();
    R4 = res.grid_first;
    R5 = res.init_second;
    R6 = res.init_third;
    R7 = res.grid_second;
    RETURN_TO_CALLER();
}

/* ── sprite_decompInitRefs_812AF98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_decompAndCopyData_result_sprite_decompInitRefs_812AF98;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_sprite_decompInitRefs_812AF98 call_decompAndCopyData_sprite_decompInitRefs_812AF98(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_sprite_decompInitRefs_812AF98){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Decompress the sprite init reference table (byte_812B1A0) into memory.
 * The original pushes and pops LR around the call, so RETURN_TO_CALLER() covers that. */
void decomp_init_refs(void) {
    call_decompAndCopyData_sprite_decompInitRefs_812AF98(A_byte_812B1A0);
}

/* sprite_decompInitRefs_812AF98: no inputs used; outputs r4-r7 are left as the callee sets them. */
Next sprite_decompInitRefs_812AF98(void) {
    decomp_init_refs();
    RETURN_TO_CALLER();
}

/* ── sprite_decompressInitRefAssets_812AFA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_decompAndCopyData_result_sprite_decompressInitRefAssets_812AFA4;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_sprite_decompressInitRefAssets_812AFA4 call_decompAndCopyData_sprite_decompressInitRefAssets_812AFA4(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_sprite_decompressInitRefAssets_812AFA4){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Decompress and copy the init-refs data block (bn6f sprite_decompressInitRefAssets_812AFA4).
 * The original loads the address byte_812B1C0 from a literal pool and passes it as r0. */
void load_init_refs(void) {
    call_decompAndCopyData_sprite_decompressInitRefAssets_812AFA4(A_byte_812B1C0);
}

/* sprite_decompressInitRefAssets_812AFA4: 0812AFA4-0812AFB0 THUMB. Callers pass nothing; r4-r7 are whatever
 * decompAndCopyData leaves, so the adapter writes no output registers. */
Next sprite_decompressInitRefAssets_812AFA4(void) {
    load_init_refs();
    RETURN_TO_CALLER();
}

/* ── bg_LoadFullScreenTilesAndSetup_812AFB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 out_a, out_b, kept_c, kept_d; } call_CopyBackgroundTiles_result_bg_LoadFullScreenTilesAndSetup_812AFB0;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_bg_LoadFullScreenTilesAndSetup_812AFB0 call_CopyBackgroundTiles_bg_LoadFullScreenTilesAndSetup_812AFB0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_bg_LoadFullScreenTilesAndSetup_812AFB0){ R4, R5, R6, R7 };
}

/* register form: generated wrapper: battle_submenuOpenTextWindows_812B4AC has no typed C interface yet */
static inline void call_battle_submenuOpenTextWindows_812B4AC(void) {
    GUEST_CALL(battle_submenuOpenTextWindows_812B4AC);
}

/* Size of the background screen in 8x8 tiles */
enum {
    SCREEN_TILE_COLUMNS = 30,
    SCREEN_TILE_ROWS = 20,
};

/* bg_LoadFullScreenTilesAndSetup_812AFB0: copies the full screen of tile IDs
 * into background block 1, then runs the setup routine. The three values the
 * caller keeps are passed in and returned unchanged, because the calls below
 * overwrite the registers they live in. */
typedef struct {
    u32 kept_first; SubMenu *kept_second; u32 kept_third;
} BgLoadSavedValues;

static BgLoadSavedValues bg_LoadFullScreenTilesAndSetup(u32 kept_first, SubMenu *kept_second, u32 kept_third) {
    /* Copy the whole screen of tile IDs, starting at (0,0), into block 1 */
    call_CopyBackgroundTiles_bg_LoadFullScreenTilesAndSetup_812AFB0(0, 0, 1, A_unk_201FDA0, SCREEN_TILE_COLUMNS, SCREEN_TILE_ROWS);
    call_battle_submenuOpenTextWindows_812B4AC();

    BgLoadSavedValues saved = { kept_first, kept_second, kept_third };
    return saved;
}

/* bg_LoadFullScreenTilesAndSetup_812AFB0: no arguments; the caller's three saved values are kept */
Next bg_LoadFullScreenTilesAndSetup_812AFB0(void) {
    BgLoadSavedValues saved = bg_LoadFullScreenTilesAndSetup(R4, G(SubMenu, R5), R6);
    R4 = saved.kept_first;
    R5 = (u32)(uintptr_t)saved.kept_second;
    R6 = saved.kept_third;
    RETURN_TO_CALLER();
}

/* ── screens3_loadBackgroundTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_CopyBackgroundTiles_result_screens3_loadBackgroundTiles;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_screens3_loadBackgroundTiles call_CopyBackgroundTiles_screens3_loadBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_screens3_loadBackgroundTiles){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; } call_sub_812B430_result;
/* register form: generated wrapper: sub_812B430 has no typed C interface yet */
static inline call_sub_812B430_result call_sub_812B430(void) {
    GUEST_CALL(sub_812B430);
    return (call_sub_812B430_result){ R1, R2, R3, R8, R9, R10, R11, R12 };
}

/* Load the background tile map for this screen: copy the 30x20 tile block
 * from the tile-ID table at unk_201D120 into 32x32 block 1 at (0,0),
 * then run the follow-up setup in sub_812B430. */
void screens3_load_background_tiles(void) {
    call_CopyBackgroundTiles_screens3_loadBackgroundTiles(0,                /* j: start column */
                             0,                /* i: start row */
                             1,                /* 32x32 tile block number */
                             A_unk_201D120,    /* tile IDs */
                             0x1E,             /* j_size: 30 columns */
                             0x14);            /* i_size: 20 rows */
    call_sub_812B430();
}

/* r10 = caller's value, passed through the callees unchanged.
 * r4-r7 are pushed/popped by the original, so restore them after the calls
 * (the wrapper sets r4/r5 as arguments to CopyBackgroundTiles). */
Next screens3_loadBackgroundTiles(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    screens3_load_background_tiles();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── loadEntryPairTable_812B1DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
/* generated wrapper: battle_initEmotionTableEntry_8046670 calls its typed function init_emotion_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_initEmotionTableEntry_8046670(u32 kind, u32 index, u32 value) {
    return init_emotion_table_entry((u8)kind, index, value).entry_addr;
}

#define ENTRY_SIZE_loadEntryPairTable_812B1DC      4
#define ENTRY_LIST_END  0xFF

/* Run one 4-byte list entry { u8 id, u8 parameter, u16 value } through the emotion
 * table setup. `slot` goes in the upper half of the third argument. Returns the
 * value the setup produces for this entry. */
static u32 init_emotion_entry(const u8 *entry, u32 slot) {
    const u16 *entry_halves = (const u16 *)entry;
    u32 id = entry[0];
    u32 param = entry[1];
    u32 value = entry_halves[1] | (slot << 16);    /* second half of the entry */

    return call_battle_initEmotionTableEntry_8046670(id, param, value);
}

/* Set up the emotion table entries from a list terminated by an 0xFF id byte.
 * The first entry's result is discarded; the results of the following entries
 * are stored in order in the table at unk_20251A0, which is cleared first.
 * At least one entry after the first is always processed. */
static void load_entry_pair_table(const u8 *list) {
    u32 slot = 0;

    call_ZeroFillByWord(A_unk_20251A0, ZERO_FILL_PAIR_TABLE);
    init_emotion_entry(list, 0);
    list += ENTRY_SIZE_loadEntryPairTable_812B1DC;

    do {
        u32 result = init_emotion_entry(list, slot);
        unk_20251A0[slot] = result;
        slot++;
        list += ENTRY_SIZE_loadEntryPairTable_812B1DC;
    } while (list[0] != ENTRY_LIST_END);    /* next entry's id byte */
}

/* loadEntryPairTable_812B1DC(r0 = entry list) */
Next loadEntryPairTable_812B1DC(void) {
    load_entry_pair_table(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── sub_812B218 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
/* generated wrapper: battle_initEmotionTableEntry_8046670 calls its typed function init_emotion_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_initEmotionTableEntry_8046670_sub_812B218(u32 kind, u32 index, u32 value) {
    return init_emotion_table_entry((u8)kind, index, value).entry_addr;
}

#define SLOT_IN_USE 0x80000000u
#define EMOTION_ENTRY_BASE_FLAGS 0x01000001u
#define MENU_SLOT_EMOTION_KIND 0x1C

typedef struct {
    u32 slot_value_or_next_index;
    u32 table_addr;
    u32 entry_flags;
    u32 initialized;
} SlotInitResult;

/* Fill the current emotion slot and advance the menu index only if empty. */
static SlotInitResult init_next_emotion_slot(SubMenu *menu, u32 table_addr,
                                             u32 entry_flags, u32 initialized) {
    u32 index = menu->NextIndex;
    u32 *slot = &unk_20251A0[index];
    u32 slot_value = *slot;

    if (slot_value != 0)
        return (SlotInitResult){ slot_value, table_addr, entry_flags, initialized };

    entry_flags = EMOTION_ENTRY_BASE_FLAGS | (index << 16);
    u32 handle = call_battle_initEmotionTableEntry_8046670_sub_812B218(
        MENU_SLOT_EMOTION_KIND, index + 1, entry_flags);
    *slot = handle | SLOT_IN_USE;

    /* Return the full incremented index before truncation to the byte field. */
    u32 next_index = menu->NextIndex + 1;
    menu->NextIndex = next_index;

    return (SlotInitResult){ next_index, A_unk_20251A0, entry_flags, 1 };
}

/* sub_812B218(r5 = menu) -> r0-r3 */
Next sub_812B218(void) {
    SlotInitResult result = init_next_emotion_slot(G(SubMenu, R5), R1, R2, R3);
    R0 = result.slot_value_or_next_index;
    R1 = result.table_addr;
    R2 = result.entry_flags;
    R3 = result.initialized;
    RETURN_TO_CALLER();
}

/* ── battle_runFrameUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_812B2C4_result_battle_runFrameUpdate;
/* register form: generated wrapper: sub_812B2C4 has no typed C interface yet */
static inline call_sub_812B2C4_result_battle_runFrameUpdate call_sub_812B2C4_battle_runFrameUpdate(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_812B2C4);
    return (call_sub_812B2C4_result_battle_runFrameUpdate){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_battle_runFrameUpdate;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_runFrameUpdate call_entity_runAllUpdateHandlers_80465BC_battle_runFrameUpdate(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_runFrameUpdate){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_updateEStructSprites_80465F8_result_battle_runFrameUpdate;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_runFrameUpdate call_battle_updateEStructSprites_80465F8_battle_runFrameUpdate(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_runFrameUpdate){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* One frame of battle updates: sub_812B2C4, then the entity update handlers,
 * then the entity sprite updates. Each callee leaves its results in the
 * registers, including the final flags, so nothing is returned from here. */
static void run_battle_frame(u32 arg0, u32 arg4, u32 arg5, u32 arg6) {
    call_sub_812B2C4_battle_runFrameUpdate(arg0, arg4, arg5, arg6);
    call_entity_runAllUpdateHandlers_80465BC_battle_runFrameUpdate();
    call_battle_updateEStructSprites_80465F8_battle_runFrameUpdate();
}

/* battle_runFrameUpdate(r0 r4 r5 r6 r10) -> flags and registers as left by the callees */
Next battle_runFrameUpdate(void) {
    run_battle_frame(R0, R4, R5, R6);
    RETURN_TO_CALLER();
}

/* ── battle_stepWaitForStateRunUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py)
 * These stay for now: menu_dispatchStateHandler and battle_runFrameUpdate
 * have no typed C interface yet, so the calls cannot be made without them.
 * Once the tool provides typed callees, the wrappers can go. */
typedef struct {
    u32 dispatchResult, scratch2, scratch3, scratch4, menuContext, menuArg,
        scratch7, scratch8, scratch9, toolkit, scratch11, scratch12;
} call_menu_dispatchStateHandler_result;
/* register form: generated wrapper: menu_dispatchStateHandler has no typed C interface yet */
static inline call_menu_dispatchStateHandler_result call_menu_dispatchStateHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_dispatchStateHandler);
    return (call_menu_dispatchStateHandler_result){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct {
    u32 frameResult, scratch1, scratch2, scratch3, frameContext, frameArg,
        scratch7, scratch8, scratch9, toolkit, scratch11, scratch12;
    bool z, n, c, v;
} call_battle_runFrameUpdate_result_battle_stepWaitForStateRunUpdate;
/* register form: generated wrapper: battle_runFrameUpdate has no typed C interface yet */
static inline call_battle_runFrameUpdate_result_battle_stepWaitForStateRunUpdate call_battle_runFrameUpdate_battle_stepWaitForStateRunUpdate(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runFrameUpdate);
    return (call_battle_runFrameUpdate_result_battle_stepWaitForStateRunUpdate){ R0, R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_stepWaitForStateRunUpdate: 0812B26C-0812B288 THUMB, bn6f asm33.s:17015
 *
 * Dispatches the current menu state, then runs one frame update. The frame
 * update gets WAIT_STATE_MAIN unless the dispatch result is one of the two
 * codes that keep the main state, in which case it gets WAIT_STATE_ALT.
 */
#define WAIT_STATE_MAIN       0x13
#define WAIT_STATE_ALT        0x12
#define DISPATCH_RESULT_A     0x18
#define DISPATCH_RESULT_B     0x1C

/* What the step leaves for the caller: the frame update's result, and the
 * context value the frame update leaves last (it runs after the dispatch). */
typedef struct {
    u32 frameResult;
    u32 frameContext;
} WaitStepResult;

static WaitStepResult step_waitForStateRunUpdate(u32 menuRecord) {
    u32 stepState = WAIT_STATE_MAIN;

    call_menu_dispatchStateHandler_result dispatch = call_menu_dispatchStateHandler(menuRecord);
    if (dispatch.dispatchResult != DISPATCH_RESULT_A && dispatch.dispatchResult != DISPATCH_RESULT_B)
        stepState = WAIT_STATE_ALT;

    /* The frame update takes the state as its first and second argument, and
     * the menu context and menu argument as the dispatch left them. */
    call_battle_runFrameUpdate_result_battle_stepWaitForStateRunUpdate frame =
        call_battle_runFrameUpdate_battle_stepWaitForStateRunUpdate(stepState, stepState,
                                                                    dispatch.menuContext,
                                                                    dispatch.menuArg);
    return (WaitStepResult){ frame.frameResult, frame.frameContext };
}

/* Entry point: the menu record comes in as the context value; the step's
 * other registers are left by the calls, and the saved value is restored. */
Next battle_stepWaitForStateRunUpdate(void) {
    u32 savedR4 = R4;
    WaitStepResult result = step_waitForStateRunUpdate(R5);
    R0 = result.frameResult;
    R5 = result.frameContext;
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── submenu_positionOptionSpriteByIndex ── */
/* Bit 0 of this submenu state byte suppresses positioning the option sprite. */
#define SUBMENU_FLAGS_OFFSET     0x1B
#define SUBMENU_SKIP_SPRITE_FLAG 1

/* r0 value handed to the shared positioning code (likely a screen coordinate). */
#define OPTION_SPRITE_BASE_POS   0x78

/* register form: loc_812B2AC is a shared tail inside another routine, not an
 * ordinary callee. It expects the {r4, r6, lr} frame on the guest stack and pops
 * it itself, with the option index in r6.
 * Unverified assumption: GUEST_CALL can run this tail and come back here after
 * its pop. The tail's code was not available when this was written. */
static void run_option_position_tail(u32 index, u32 base_pos, u32 half_value) {
    SP -= 12;
    ST32(SP, R4);
    ST32(SP + 4, R6);
    ST32(SP + 8, LR);
    R6 = index;
    R0 = base_pos;
    R1 = half_value;
    GUEST_CALL(loc_812B2AC);
}

/* Position the sprite for submenu option `index`, unless the submenu has it disabled. */
static void position_option_sprite(u8 *submenu, u32 index) {
    if (submenu[27] & SUBMENU_SKIP_SPRITE_FLAG)
        return;

    /* The option's byte in the submenu state, halved. */
    u32 half_value = submenu[index] >> 1;
    run_option_position_tail(index, OPTION_SPRITE_BASE_POS, half_value);
}

/* submenu_positionOptionSpriteByIndex(r0 = option index, r5 = submenu state) */
Next submenu_positionOptionSpriteByIndex(void) {
    position_option_sprite(G(u8, R5), R0);
    RETURN_TO_CALLER();
}

/* ── submenu_positionOptionSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_sprite_setPositionById_811C23C_result;
/* register form: generated wrapper: sprite_setPositionById_811C23C has no typed C interface yet */
static inline call_sprite_setPositionById_811C23C_result call_sprite_setPositionById_811C23C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionById_811C23C);
    return (call_sprite_setPositionById_811C23C_result){ R5 };
}

/* submenu_positionOptionSprite: 0812B29C-0812B2C4 THUMB, bn6f asm33.s:17301
 * Entries: submenu_positionOptionSprite (0812B29C) and loc_812B2AC (0812B2AC).
 * Positions the option sprite for one submenu entry, unless the submenu's hidden bit is set. */

#define SUBMENU_FLAGS_OFFSET_submenu_positionOptionSprite  0x1B   /* byte in the submenu object */
#define SUBMENU_FLAG_HIDDEN   0x01   /* bit 0: submenu is hidden, leave sprites alone */
#define OPTION_SPRITE_ARG     0x78   /* first argument to sprite_setPositionById */
#define OPTION_SPRITE_STRIDE  0x20   /* screen offset per option index */
#define OPTION_SPRITE_BASE    0x28   /* screen offset of option 0 */
#define OPTION_SPRITE_LAYER   2      /* third argument to sprite_setPositionById */

/* Moves the sprite to the position of option_index and returns the sprite call's r5. */
static u32 place_option_sprite(u32 sprite_arg, u32 option_index) {
    u32 position = option_index * OPTION_SPRITE_STRIDE + OPTION_SPRITE_BASE;
    return call_sprite_setPositionById_811C23C(sprite_arg, position, OPTION_SPRITE_LAYER).r5;
}

/* Returns the submenu pointer unchanged when the submenu is hidden (the original leaves r5 alone). */
static u32 position_option_sprite_submenu_positionOptionSprite(u8 *submenu, u32 option_offset) {
    if (submenu[27] & SUBMENU_FLAG_HIDDEN)
        return (u32)(uintptr_t)submenu;
    return place_option_sprite(OPTION_SPRITE_ARG, submenu[option_offset]);
}

/* submenu_positionOptionSprite(r0 = option offset, r5 = submenu) -> r5 */
Next submenu_positionOptionSprite(void) {
    R5 = position_option_sprite_submenu_positionOptionSprite(G(u8, R5), R0);
    RETURN_TO_CALLER();
}

/* loc_812B2AC(r0 = sprite arg, r1 = option index, r5 = submenu) -> r5.
 * The caller's push {r4,r6,lr} is still on the guest stack, so pop it on return. */
Next loc_812B2AC(void) {
    R5 = place_option_sprite(R0, R1);
    RETURN_POP_FRAME(1u << 4 | 1u << 6);
}

/* ── sub_812B2C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result_sub_812B2C4;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_sub_812B2C4 call_battleObject_queueOamFromTableRow_811FAF4_sub_812B2C4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_sub_812B2C4){ R0, R2, R3, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_812B2C4;
/* register form: generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 has no typed C interface yet */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_812B2C4 call_battleObject_advanceAnimTableBy0xFF_8120CC8_sub_812B2C4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_advanceAnimTableBy0xFF_8120CC8);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_812B2C4){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-object OAM animation step. Object bytes used here:
 *   +0x17 current animation frame, +0x18 frames left on that frame,
 *   +0x1B bit 0 set = object hidden (nothing is queued). */
#define OBJ_ANIM_FRAME        0x17
#define OBJ_FRAMES_LEFT       0x18
#define OBJ_FLAGS             0x1B
#define OBJ_FLAG_HIDDEN       0x01

#define QUEUE_ATTR_HIGH       0x80000u     /* ORed into the frame's first attribute word */
#define QUEUE_ATTR_LOW        0x20004u     /* second attribute argument */
#define QUEUE_SPRITE_FLAG     0x40000000u  /* r4 argument to the queue call */
#define QUEUE_ATTR_BASE       0x1Du        /* added to the table entry * stride */
#define QUEUE_ATTR_STRIDE     0x13u

/* Shared tail: count down the frame timer; when it runs out, advance the
 * animation table and store its new frame and timer. queue_r0 is the value
 * the queue call returned in r0, which the advance call takes as its r0. */
static void count_down_anim_frame(u8 *obj, u32 queue_r0) {
    u8 frames_left = obj[24] - 1;
    obj[24] = frames_left;
    if (frames_left != 0)
        return;

    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_812B2C4 next =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_sub_812B2C4(queue_r0, A_dword_8129180);
    obj[23] = next.r0;
    obj[24] = next.r1;
}

/* Head of the routine: unless the object is hidden, queue the sprite for
 * the table entry at table_index, then run the frame countdown. */
static void queue_object_oam_frame(u8 *obj, u32 table_index) {
    if (obj[27] & OBJ_FLAG_HIDDEN)
        return;

    u32 attr0 = QUEUE_ATTR_HIGH |
                (obj[table_index] * QUEUE_ATTR_STRIDE + QUEUE_ATTR_BASE);
    call_battleObject_queueOamFromTableRow_811FAF4_result_sub_812B2C4 queued =
        call_battleObject_queueOamFromTableRow_811FAF4_sub_812B2C4(attr0, QUEUE_ATTR_LOW,
                                                       obj[23],
                                                       A_byte_8129178,
                                                       QUEUE_SPRITE_FLAG);
    count_down_anim_frame(obj, queued.r0);
}

/* Jump-in path (locret_812B2FC): the original has no work left here, only the
 * final pop, which the adapter performs. */
static void leave_anim_step(void) {
}

/* Entry sub_812B2C4: the queue call leaves r4 and r6 changed, and the original
 * restores them from its push, so put back the values from entry. */
Next sub_812B2C4(void) {
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    queue_object_oam_frame(G(u8, R5), R0);
    R4 = entry_r4;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* Entry locret_812B2FC: jumped to from other functions, which pushed {r4,r6,lr}.
 * Make the (empty) shared call, then pop the caller's frame. */
Next locret_812B2FC(void) {
    leave_anim_step();
    RETURN_POP_FRAME(1u << 4 | 1u << 6);
}

/* ── battleObject_advanceChipAnimFrames_812B318 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5; } call_sub_811A768_result;
/* register form: generated wrapper: sub_811A768 has no typed C interface yet */
static inline call_sub_811A768_result call_sub_811A768(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A768);
    return (call_sub_811A768_result){ R0, R3, R4, R5 };
}

/* battleObject_advanceChipAnimFrames_812B318: walk the deallocation table unk_20251A0.
 * For each of slot_count entries (indexed 0 … slot_count−1):
 *   slot == 0            → tally as null (null_count++)
 *   bit 31 of slot set   → tally as locked  (high_count++)
 *   bit 31 clear         → call sub_811A768(−0x10, slot & 0x7FFF_FFFF)
 *                          on success zero the slot entry and clear result.
 * A per-level threshold table (byte_812B394) and an 8-bit counter at
 * [entity_base+0x1C] (incremented once before the loop) govern early exit.
 * Returns r0 = 1 (all OK) or 0 (a slot was deallocated),
 *   r1 = null_count, r2 = high_count, r3 = last callee r3. */

typedef struct { u32 r0, r1, r2, r3; } Result_812B318;

static Result_812B318 process_dealloc_slots(u32 slot_count, BattleObject *entity_base, u32 r3_in)
{
    u32 null_count = 0;
    u32 high_count = 0;
    u32 success    = 1;   /* becomes 0 when a slot is actually freed */
    u32 r3         = r3_in;

    /* Bump the per-entity 8-bit counter at base+0x1C once before the loop. */
    entity_base->ContactPanelOffsetX = (u32)entity_base->ContactPanelOffsetX + 1;

    u32 i = 1;  /* loop index: slot i−1 is checked, threshold at byte_812B394[i] */
    do {
        u32 offset = (i - 1) << 2;
        u32 slot   = unk_20251A0[offset / sizeof(*unk_20251A0)];

        if (slot == 0) {
            null_count++;
        } else if ((s32)slot < 0) {
            /* Bit 31 set: entry is locked */
            high_count++;
        } else {
            /* Bit 31 clear: try to deallocate via sub_811A768(−0x10, slot) */
            call_sub_811A768_result res = call_sub_811A768(
                0xFFFFFFF0u, slot & 0x7FFFFFFFu);
            r3 = res.r3;
            if (res.r0 == 0) {
                unk_20251A0[offset / sizeof(*unk_20251A0)] = 0;  /* clear the table entry */
                success = 0;
            }
        }

        /* Early-exit when the level threshold reaches the counter.
         * Both values are u8 (0–255), so signed bge == unsigned >= here. */
        if ((u32)byte_812B394[i] >= (u32)entity_base->ContactPanelOffsetX)
            break;

        i++;
    } while ((s32)i < (s32)(slot_count + 1u));

    Result_812B318 out = { success, null_count, high_count, r3 };
    return out;
}

/* battleObject_advanceChipAnimFrames_812B318(r0=slot_count, r5=entity_base) → r0,r1,r2,r3 */
Next battleObject_advanceChipAnimFrames_812B318(void) {
    Result_812B318 res = process_dealloc_slots(R0, G(BattleObject, R5), R3);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── chatbox_runVariantScriptForObject_812B39C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B39C;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B39C call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B39C(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B39C){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_runVariantScriptForObject_812B39C: pick the chat script for an object and run it.
 * The script id comes from a byte table (dword_812B3B0) indexed by the
 * object's selector byte at +0x12. r4 and r5 are passed through to the
 * script runner, which leaves its results in r4-r6; the adapter does not
 * write them. */
static void run_object_chat_script(u32 r4_value, SubMenu *object) {
    u32 selector = object->RowIndex;
    u32 script_id = dword_812B3B0[selector];
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B39C(script_id, r4_value, (uintptr_t)object);
}

/* chatbox_runVariantScriptForObject_812B39C: r4 and r5 are inputs; r4-r6 come back from the script runner. */
Next chatbox_runVariantScriptForObject_812B39C(void) {
    run_object_chat_script(R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_runObjectScriptFromTable_812B3B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3B4;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3B4 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B3B4(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3B4){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Look up the chatbox script id in the table at dword_812B3C8, indexed by the
 * object's byte at +0x12, and run that script. The callee leaves its results
 * (r2-r6, lr, and the c/v flags) in the registers, so nothing is returned here. */
static void run_chatbox_script_for_object(u32 arg_r4, SubMenu *object) {
    u8 table_index = object->RowIndex;
    u8 script_id = dword_812B3C8[table_index];
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B3B4(script_id, arg_r4, (u32)(uintptr_t)object);
}

/* chatbox_runObjectScriptFromTable_812B3B4(r4 = arg, r5 = object) -> results left by the chatbox script */
Next chatbox_runObjectScriptFromTable_812B3B4(void) {
    run_chatbox_script_for_object(R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_runScriptByObjMsgId_812B3CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3CC;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3CC call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B3CC(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3CC){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Look up a script id from the byte table at dword_812B3E0, indexed by the
 * object's byte at +0x12, and run that chatbox script. r4 is passed through
 * unchanged; the callee leaves r4, r5 and r6 as the script left them. */
void run_chatbox_script_from_object(u32 r4_value, SubMenu *object) {
    u32 script_id = dword_812B3E0[object->RowIndex];
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B3CC(script_id, r4_value, (uintptr_t)object);
}

/* chatbox_runScriptByObjMsgId_812B3CC: inputs r4 r5 (r10 preserved), outputs r4 r5 r6 as left by the script */
Next chatbox_runScriptByObjMsgId_812B3CC(void) {
    run_chatbox_script_from_object(R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_runObjectTableScript_812B3E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3E4;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3E4 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B3E4(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3E4){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Text script id for an object: byte 0x13 of the object indexes the table at dword_812B3F8. */
static u32 chatbox_script_for_object(SubMenu *object) {
    u32 table_index = object->RowIndexPrev;
    return dword_812B3F8[table_index];
}

/* Runs the chatbox text script selected by the object's table entry.
 * The script runner leaves r2-r7 and the flags as its own return sets them. */
static void run_object_chatbox_script(SubMenu *object, u32 arg4) {
    u32 script_id = chatbox_script_for_object(object);
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B3E4(script_id, arg4, (uintptr_t)object);
}

/* chatbox_runObjectTableScript_812B3E4(r4 = arg, r5 = object): runs the object's chatbox script.
 * r0/r1 are clobbers, so nothing is written back; flags and r2-r7 come from the callee. */
Next chatbox_runObjectTableScript_812B3E4(void) {
    run_object_chatbox_script(G(SubMenu, R5), R4);
    RETURN_TO_CALLER();
}

/* ── chatbox_runTableScriptFromObj_812B3FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 scriptResult, scratch, out2, out3, textContext, objectOut, saved6, saved7;
    bool z, n, c, v;
} call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3FC;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3FC call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B3FC(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3FC){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reads a script id from the byte table at A_dword_812B410, indexed by the chatbox's
 * reset flag byte, and runs that script in the chatbox with the given text context.
 * chatbox_addr is the guest address of the same chatbox, which the script runner needs.
 * Returns the text context value the script runner leaves behind. */
u32 run_table_script(u32 text_context, Chatbox *chatbox, u32 chatbox_addr) {
    u32 table_index = chatbox->ResetFlag;
    u32 script_id = dword_812B410[table_index]; /* Script id table */
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_sub_812B3FC result =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B3FC(script_id, text_context, chatbox_addr);
    return result.textContext;
}

/* chatbox_runTableScriptFromObj_812B3FC(r4, r5, r10, lr) -> leaves r2-r7, c, v, lr as the callee does */
Next chatbox_runTableScriptFromObj_812B3FC(void) {
    R4 = run_table_script(R4, G(Chatbox, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_selectTarget_812B414 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 script_idx, scratch_a, scratch_b, scratch_c, script_value, object_addr, extra_a, extra_b; bool z, n, c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_battle_selectTarget_812B414;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_battle_selectTarget_812B414 call_chatbox_runScript_803FD9C_on_eTextScript201BA20_battle_selectTarget_812B414(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_battle_selectTarget_812B414){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Script ID for the target-selection prompt. */
#define SELECT_TARGET_SCRIPT 0x23u

/* Value stored in the object's index byte when it is marked for target selection
 * (meaning inferred from this function's role). */
#define SELECTION_TARGET_INDEX 0x0C

/* Marks the battle object as the current selection target, then runs the prompt
 * script. Returns the script value as the script leaves it.
 * Member names follow the offsets of a battle object; their usual meanings do
 * not obviously match these writes. */
static u32 battle_selectTarget(u32 script_value, BattleObject *battle_obj, u32 battle_obj_addr) {
    battle_obj->Index = SELECTION_TARGET_INDEX;
    battle_obj->Type = 0;
    battle_obj->ListIndex = 0;
    battle_obj->PanelShiftCounter |= 1;
    return call_chatbox_runScript_803FD9C_on_eTextScript201BA20_battle_selectTarget_812B414(SELECT_TARGET_SCRIPT, script_value, battle_obj_addr).script_value;
}

/* battle_selectTarget_812B414: inputs r4 r5, outputs r4 r5 r6 (r5 and r6 set by callee) */
Next battle_selectTarget_812B414(void) {
    R4 = battle_selectTarget(R4, G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── sub_812B430 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_sub_812B430;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_sub_812B430 call_renderTextGfx_8045F8C_sub_812B430(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_sub_812B430){ R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r6, r7; bool z, n, c, v; } call_CopyBackgroundTiles_result_sub_812B430;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_812B430 call_CopyBackgroundTiles_sub_812B430(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_812B430){ R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Redraws the text panel of the object whose address is in r10. Renders two
 * text scripts into the tile staging buffers, copies the panel's coordinates
 * from its source record into its destination record, then copies two
 * background tile blocks. */
static void redraw_text_panel(Toolkit *panel_obj) {
    /* Render the first text script into the staging buffer. The callee may
     * change r10, and the original reads r10 after this call, so take the
     * panel object from the returned r10. */
    call_renderTextGfx_8045F8C_result_sub_812B430 first = call_renderTextGfx_8045F8C_sub_812B430(
        A_eTextScript201BA20, 0x20, A_byte_2017A00, 0x6007200,
        0xA, 1, A_dword_86B7AE0, 0);
    panel_obj = G(Toolkit, first.r10);

    /* Copy the two halfword coordinates from the source record (+0x40)
     * into the destination record (+0x38). */
    Rec_redraw_text_panel_src *src = G(Rec_redraw_text_panel_src, (u32)(uintptr_t)panel_obj->S2001c04_Ptr);
    u16 x = src->unk_08;
    u16 y = src->unk_0A;
    Rec_redraw_text_panel_dst *dst = G(Rec_redraw_text_panel_dst, (u32)(uintptr_t)panel_obj->Unk200a220_Ptr);
    dst->unk_08 = x;
    dst->unk_0C = y;

    /* Render the second text script into the other staging buffer. */
    call_renderTextGfx_8045F8C_sub_812B430(
        A_eTextScript201BA20, 0x21, A_eTextGfxRenderBuffer, 0x6007480,
        0xA, 1, A_dword_86B7AE0, 0);

    /* Copy the two background tile blocks. */
    call_CopyBackgroundTiles_sub_812B430(0x10, 4, 2, A_byte_8129188, 0xA, 2);
    call_CopyBackgroundTiles_sub_812B430(0x11, 6, 2, A_byte_81291B0, 0xA, 2);
}

/* sub_812B430: r10 = panel object. Outputs are left by the last callees. */
Next sub_812B430(void) {
    /* The original pops r4-r7 back to their entry values. The callee wrappers
     * overwrite them with their arguments and leftovers, so the adapter saves
     * them on entry and restores them on exit. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    redraw_text_panel(G(Toolkit, R10));
    /* register form: restores the preserved registers r4-r7 that the callee
     * wrappers clobbered; a typed function cannot write guest registers. */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_submenuOpenTextWindows_812B4AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 first_result, second_result, third_result, fourth_result; bool carry_out, overflow_out; } call_call_sub_3005EBA_result;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result call_call_sub_3005EBA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result){ R1, R2, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Text window IDs and the layout of the two submenu windows:
 * window A is 4 columns wide, window B is 6, both 2 rows tall,
 * and both start at column 0x0A on row 2. */
enum {
    SUBMENU_WINDOW_A_ID = 0x10,
    SUBMENU_WINDOW_B_ID = 0x11,
    SUBMENU_WINDOW_A_COLUMNS = 4,
    SUBMENU_WINDOW_B_COLUMNS = 6,
    SUBMENU_WINDOW_ROWS = 2,
    SUBMENU_WINDOW_COLUMN = 0xA,
    SUBMENU_WINDOW_ROW = 2,
};

/* The window-enqueue routine trashes the caller's preserved registers even though
 * this function must preserve them, so their entry values round-trip through the adapter. */
struct sub_812B4AC_kept {
    u32 first, second, third, fourth;
};

/* Queue the two text windows of the submenu, then hand back the preserved values. */
static struct sub_812B4AC_kept open_submenu_windows(u32 first, u32 second, u32 third, u32 fourth) {
    call_call_sub_3005EBA(SUBMENU_WINDOW_A_ID, SUBMENU_WINDOW_A_COLUMNS, SUBMENU_WINDOW_ROWS, 0, SUBMENU_WINDOW_COLUMN, SUBMENU_WINDOW_ROW);
    call_call_sub_3005EBA(SUBMENU_WINDOW_B_ID, SUBMENU_WINDOW_B_COLUMNS, SUBMENU_WINDOW_ROWS, 0, SUBMENU_WINDOW_COLUMN, SUBMENU_WINDOW_ROW);
    struct sub_812B4AC_kept kept = { first, second, third, fourth };
    return kept;
}

/* battle_submenuOpenTextWindows_812B4AC: open the submenu's two windows, then return to the caller.
 * r4-r7 are preserved by the original (it saves and restores them around the
 * calls), so the adapter hands them in and writes the unchanged values back. */
Next battle_submenuOpenTextWindows_812B4AC(void) {
    struct sub_812B4AC_kept kept = open_submenu_windows(R4, R5, R6, R7);
    R4 = kept.first;
    R5 = kept.second;
    R6 = kept.third;
    R7 = kept.fourth;
    RETURN_TO_CALLER();
}

/* ── sprite_drawIfFlagSet_812B504 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 attr01, attr2, nextRow, tableAddr, lastTileWord, lastAttr, loopScratch; bool z, n, c, v; } call_battleObject_queueOamFromTableRow_811FAF4_result_sprite_drawIfFlagSet_812B504;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_sprite_drawIfFlagSet_812B504 call_battleObject_queueOamFromTableRow_811FAF4_sprite_drawIfFlagSet_812B504(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_sprite_drawIfFlagSet_812B504){ R0, R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_drawIfFlagSet: if bit 0x10 of the object's flag byte (+0x1B) is set,
 * queue its OAM table row with fixed arguments. Otherwise return the flag byte as
 * the first result, 0x10 as the second, and the flags from the test. */

#define OBJ_DRAW_FLAG_DRAW   0x10        /* bit: draw this object's sprite */
#define OAM_DRAW_ATTR01      0xC80008    /* fixed attribute pair 0/1 for the draw row */
#define OAM_DRAW_ATTR2       0x20004     /* fixed attribute 2 for the draw row */
#define OAM_DRAW_EXTRA       0x80004000  /* fixed extra argument for the draw row */
#define NZ_SOURCE_NEGATIVE   0x80000000u /* value with the sign bit set: N = 1, Z = 0 */

/* Values the adapter writes back to guest registers. */
typedef struct {
    u32 firstResult;   /* flag byte, or the callee's first result when drawn */
    u32 secondResult;  /* draw bit, or the callee's second result when drawn */
    u32 preservedArg;  /* the caller's extra argument, as it came in */
    u32 nzSource;      /* value whose N/Z flags match the original's flags */
} SpriteDrawResult;

/* Returns a value for SET_FLAGS_NZ that gives N = n and Z = z. */
u32 nz_source_from_flags(bool z, bool n) {
    if (n)
        return NZ_SOURCE_NEGATIVE;
    return z ? 0 : 1;
}

static SpriteDrawResult sprite_drawIfFlagSet(u32 preservedArg, BattleObject *obj) {
    SpriteDrawResult res;
    u32 flagByte = obj->PanelShiftCounter;  /* flag byte at +0x1B (bn6f names this member PanelShiftCounter) */
    u32 flagBit = flagByte & OBJ_DRAW_FLAG_DRAW;

    if (flagBit == 0) {
        /* Not set: nothing is drawn. The test leaves Z set and N clear. */
        res.firstResult = flagByte;
        res.secondResult = OBJ_DRAW_FLAG_DRAW;
        res.preservedArg = preservedArg;
        res.nzSource = flagBit;
        return res;
    }

    /* Set: queue the OAM row. The callee's flags and results are left in place. */
    call_battleObject_queueOamFromTableRow_811FAF4_result_sprite_drawIfFlagSet_812B504 drawResult =
        call_battleObject_queueOamFromTableRow_811FAF4_sprite_drawIfFlagSet_812B504(OAM_DRAW_ATTR01, OAM_DRAW_ATTR2, 0,
                                                       A_dword_8129184, OAM_DRAW_EXTRA);
    res.firstResult = drawResult.attr01;
    res.secondResult = drawResult.attr2;
    res.preservedArg = preservedArg;
    res.nzSource = nz_source_from_flags(drawResult.z, drawResult.n);
    return res;
}

Next sprite_drawIfFlagSet_812B504(void) {
    SpriteDrawResult res = sprite_drawIfFlagSet(R4, G(BattleObject, R5));
    R0 = res.firstResult;
    R1 = res.secondResult;
    R4 = res.preservedArg;
    SET_FLAGS_NZ(res.nzSource);
    RETURN_TO_CALLER();
}

/* ── loadEntityJumpOffset00Gfx_812B530 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00(void) {
    return read_jump_offset00().offset_byte;
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

typedef struct { u32 r3, r4, r5, r6, r7; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte offset of the entity's flags byte that this routine updates. */
#define ENTITY_FLAGS_OFFSET 0x1B
/* Bit set in the flags byte once the jump-offset-00 graphics are queued. */
#define ENTITY_FLAG_JUMP00_GFX 0x10

/* Looks up the jump-offset-00 graphics source, decompresses it into the shared
 * decompression buffer, queues it for upload to VRAM, and sets the flag bit
 * in the entity's flags byte. */
static void load_entity_jump_offset00_gfx(SubMenu *entity) {
    u32 table_index = call_eStruct200BC30_getJumpOffset00();
    u32 src = off_812B55C[table_index / sizeof(*off_812B55C)];
    u32 decomp_buf = A_eDecompBuffer2013A00;

    call_SWI_LZ77UnCompReadNormalWrite8bit(src, decomp_buf);
    /* The decompressed data starts 4 bytes into the buffer; upload 0x100 bytes to 0x6014700. */
    call_QueueEightWordAlignedGFXTransfer(decomp_buf + 4, 0x6014700, 0x100);

    u8 flags = entity->MenuFlags;
    entity->MenuFlags = flags | ENTITY_FLAG_JUMP00_GFX;
}

/* loadEntityJumpOffset00Gfx_812B530: entity pointer in r5, no result registers. */
Next loadEntityJumpOffset00Gfx_812B530(void) {
    load_entity_jump_offset00_gfx(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_setAnimationFromState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5; bool v; } call_sprite_setEntityAnimation_result_object_setAnimationFromState;
/* register form: generated wrapper: sprite_setEntityAnimation has no typed C interface yet */
static inline call_sprite_setEntityAnimation_result_object_setAnimationFromState call_sprite_setEntityAnimation_object_setAnimationFromState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_setEntityAnimation);
    return (call_sprite_setEntityAnimation_result_object_setAnimationFromState){ R2, R5, OVERFLOW_FLAG() };
}

/* object_setAnimationFromState: 0812B5AC-0812B5C8 THUMB, bn6f asm33.s:17810
 *   inputs:  r5 (entity pointer) lr
 *   outputs: v r2 r5 lr (set by sprite_setEntityAnimation)
 *   clobbers (unused by callers): nz c r0 r1 r3
 *   preserved: r4 r5
 *
 * Picks an animation from the entity's state byte at offset 2:
 * 0x14 -> animation 4, 0x18 -> animation 5, otherwise 7.
 * Then plays it with sub-index 0. */

/* Animation ids used by the state table. */
#define ANIM_STATE_A       4
#define ANIM_STATE_B       5
#define ANIM_DEFAULT       7
#define STATE_BYTE_A       0x14
#define STATE_BYTE_B       0x18
#define ENTITY_STATE_OFFSET 2

static void set_animation_from_state(SubMenu *entity) {
    u8 state = entity->JumpOffset02;
    u32 animation;

    if (state == STATE_BYTE_A) {
        animation = ANIM_STATE_A;
    } else if (state == STATE_BYTE_B) {
        animation = ANIM_STATE_B;
    } else {
        animation = ANIM_DEFAULT;
    }

    call_sprite_setEntityAnimation_object_setAnimationFromState(animation, 0);
}

/* Thin adapter: the wrapper call leaves r2, r5 and v set as the original does. */
Next object_setAnimationFromState(void) {
    set_animation_from_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── e_beastLinkGateFrameHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_link_dispatchModeHandler_803EAE4_result_e_beastLinkGateFrameHandler;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_e_beastLinkGateFrameHandler call_link_dispatchModeHandler_803EAE4_e_beastLinkGateFrameHandler(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_e_beastLinkGateFrameHandler){ R0, R2, R3, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_menu_dispatchStateHandler_result_e_beastLinkGateFrameHandler;
/* register form: generated wrapper: menu_dispatchStateHandler has no typed C interface yet */
static inline call_menu_dispatchStateHandler_result_e_beastLinkGateFrameHandler call_menu_dispatchStateHandler_e_beastLinkGateFrameHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_dispatchStateHandler);
    return (call_menu_dispatchStateHandler_result_e_beastLinkGateFrameHandler){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_e_beastLinkGateFrameHandler;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_e_beastLinkGateFrameHandler call_entity_runAllUpdateHandlers_80465BC_e_beastLinkGateFrameHandler(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_e_beastLinkGateFrameHandler){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_updateEStructSprites_80465F8_result_e_beastLinkGateFrameHandler;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_e_beastLinkGateFrameHandler call_battle_updateEStructSprites_80465F8_e_beastLinkGateFrameHandler(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_e_beastLinkGateFrameHandler){ R0, R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* e_beastLinkGateFrameHandler: 0812B5C8-0812B5EC THUMB, bn6f asm33.s:17832
 *
 * Runs the link dispatcher, stores its result byte in the gate state, then
 * runs the state handler picked from a jump table (indexed by a byte of the
 * link dispatcher's output struct). When the menu reports the gate complete,
 * it runs the entity and sprite updates. */

#define MENU_STATE_GATE_COMPLETE 0x1C   /* menu state that means the gate sequence is done */

/* Call a state handler through the jump table. The handler receives its own
 * address in r0, the table index in r1, and the gate struct in r4, as the
 * original does. */
static u32 call_jump_table_handler(u32 handler, u32 stateIndex) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = stateIndex;
    R4 = A_eStruct203F7D8;
    GUEST_CALL_ADDR(handler);
    return R0;
}

static u32 beast_link_gate_frame(u32 arg3, u32 arg4, u32 arg6, u32 arg8,
                                 u32 arg9, u32 arg11, u32 arg12) {
    /* Run the link dispatcher and record its result byte in the gate state. */
    call_link_dispatchModeHandler_803EAE4_result_e_beastLinkGateFrameHandler link =
        call_link_dispatchModeHandler_803EAE4_e_beastLinkGateFrameHandler(arg3, arg4, arg6, arg8, arg9, arg11, arg12);
    eStruct203F7D8.Unk_01 = link.r0;

    /* Run the handler for the state byte at link.r5 + 2.
     * Caveat: the helper only returns r0, so r5 after the handler is not
     * available here. This uses link.r5 for the menu call; verify r5 is
     * unchanged by the handler. */
    u32 stateIndex = link.r5->JumpOffset02;
    u32 handler = JumpTable812B5F4[stateIndex / sizeof(*JumpTable812B5F4)];
    call_jump_table_handler(handler, stateIndex);

    /* Run the menu state machine. When it reports the gate complete, run the
     * entity and sprite updates. */
    u32 menuState = call_menu_dispatchStateHandler_e_beastLinkGateFrameHandler((u32)(uintptr_t)link.r5).r0;
    if (menuState == MENU_STATE_GATE_COMPLETE) {
        call_entity_runAllUpdateHandlers_80465BC_e_beastLinkGateFrameHandler();
        call_battle_updateEStructSprites_80465F8_e_beastLinkGateFrameHandler();
    }
    /* Caveat: the original's flags on the complete path come from
     * battle_updateEStructSprites. The adapter below sets flags from the
     * compare, which matches the original only on the not-complete path. */
    return menuState;
}

/* Thin adapter. The original's pop {r4,pc} restores r4 to its entry value. */
Next e_beastLinkGateFrameHandler(void) {
    u32 entryR4 = R4;
    u32 menuState = beast_link_gate_frame(R3, R4, R6, R8, R9, R11, R12);
    R4 = entryR4;
    SET_FLAGS_CMP(menuState, MENU_STATE_GATE_COMPLETE);
    RETURN_TO_CALLER();
}

/* ── pet_updateDefaultNaviSceneStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetCurPETNavi_result_pet_updateDefaultNaviSceneStep;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_pet_updateDefaultNaviSceneStep call_GetCurPETNavi_pet_updateDefaultNaviSceneStep(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_pet_updateDefaultNaviSceneStep){ R0 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_pet_updateDefaultNaviSceneStep;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_pet_updateDefaultNaviSceneStep call_TestEventFlagFromImmediate_pet_updateDefaultNaviSceneStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_pet_updateDefaultNaviSceneStep){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_SetCurPETNavi_result;
/* register form: generated wrapper: SetCurPETNavi has no typed C interface yet */
static inline call_SetCurPETNavi_result call_SetCurPETNavi_pet_updateDefaultNaviSceneStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCurPETNavi);
    return (call_SetCurPETNavi_result){ R3 };
}

typedef struct { u32 r1, r2, r3; Rec_battle_startBattle_result_r5 *r5; u32 r10; bool c, v; } call_battle_startBattle_result;
/* register form: generated wrapper: battle_startBattle has no typed C interface yet */
static inline call_battle_startBattle_result call_battle_startBattle(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_startBattle);
    return (call_battle_startBattle_result){ R1, R2, R3, G(Rec_battle_startBattle_result_r5, R5), R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* pet_updateDefaultNaviSceneStep: 0812B608-0812B640 THUMB, bn6f asm33.s:17870.
 *
 * Stores the current PET navi into the object, resets it to 0 when EVENT_163
 * is not set, then starts a battle when the navi and the second byte of the
 * object's 16-bit field are in range. Otherwise it returns with the flags
 * from the failed range check. */

/* The adapter sets flags in this order: SET_FLAGS_CMP(flag_a, flag_b) first
 * (N, Z, C, V), then SET_FLAGS_NZ(flag_nz) (N, Z only, C and V kept). */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flag_a;
    u32 flag_b;
    u32 flag_nz;
} NaviSceneStepResult;

/* battle_startBattle leaves C and V behind, and the original's MOVS #4 changes
 * only N and Z. Pick a compare whose C and V match the given values. */
static void carry_overflow_compare(bool carry, bool overflow, u32 *cmp_a, u32 *cmp_b) {
    if (carry) {
        *cmp_a = overflow ? 0x80000000u : 1u;
        *cmp_b = overflow ? 1u : 0u;
    } else {
        *cmp_a = overflow ? 1u : 0u;
        *cmp_b = overflow ? 0x80000000u : 1u;
    }
}

static NaviSceneStepResult pet_default_navi_scene_step(SubMenu *battle_obj) {
    NaviSceneStepResult res;
    u32 current_navi;
    u32 pet_word;
    u32 low_byte;
    u32 high_byte;
    call_battle_startBattle_result battle;

    /* Store the current PET navi in the object. */
    current_navi = call_GetCurPETNavi_pet_updateDefaultNaviSceneStep().r0;
    battle_obj->Unk_1a = current_navi;

    /* movflag EVENT_163: r0 = 1, r1 = 0x63. Reset the navi when the flag is clear. */
    if (call_TestEventFlagFromImmediate_pet_updateDefaultNaviSceneStep(1, 0x63).z)
        call_SetCurPETNavi_pet_updateDefaultNaviSceneStep(0);

    /* Keep the 16-bit field: low byte is the battle id, high byte the scene. */
    pet_word = battle_obj->ListRow;
    battle_obj->PieceShapePtr = pet_word;
    low_byte = pet_word & 0xFF;
    high_byte = pet_word >> 8;

    if (low_byte < 0xC0 && high_byte < 0x16) {
        /* In range: start the battle, then mark the object as scene 4. */
        battle = call_battle_startBattle(low_byte, high_byte, (u32)(uintptr_t)battle_obj);
        battle.r5->unk_02 = 4;

        /* Flags: C and V as the battle left them, N and Z from the value 4. */
        carry_overflow_compare(battle.c, battle.v, &res.flag_a, &res.flag_b);
        res.flag_nz = 4;
        res.r0 = 4;
        res.r1 = battle.r1;
        return res;
    }

    /* Out of range: the flags come from the compare that failed. */
    res.r0 = low_byte;
    res.r1 = high_byte;
    if (low_byte >= 0xC0) {
        res.flag_a = low_byte;
        res.flag_b = 0xC0;
        res.flag_nz = low_byte - 0xC0;
    } else {
        res.flag_a = high_byte;
        res.flag_b = 0x16;
        res.flag_nz = high_byte - 0x16;
    }
    return res;
}

Next pet_updateDefaultNaviSceneStep(void) {
    NaviSceneStepResult res = pet_default_navi_scene_step(G(SubMenu, R5));
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.flag_a, res.flag_b);
    SET_FLAGS_NZ(res.flag_nz);
    RETURN_TO_CALLER();
}

/* ── ow_postBattleResetState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_ow_postBattleResetState;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_ow_postBattleResetState call_IsScreenFadeActive_ow_postBattleResetState(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_ow_postBattleResetState){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_resetEStructRecords_8046664_result_ow_postBattleResetState;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result_ow_postBattleResetState call_battle_resetEStructRecords_8046664_ow_postBattleResetState(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result_ow_postBattleResetState){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5; } call_chatbox_8040818_result_ow_postBattleResetState;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_ow_postBattleResetState call_chatbox_8040818_ow_postBattleResetState(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_ow_postBattleResetState){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_npc_clearOverworldNpcStateWord_8004702_result;
/* register form: generated wrapper: npc_clearOverworldNpcStateWord_8004702 has no typed C interface yet */
static inline call_npc_clearOverworldNpcStateWord_8004702_result call_npc_clearOverworldNpcStateWord_8004702(void) {
    GUEST_CALL(npc_clearOverworldNpcStateWord_8004702);
    return (call_npc_clearOverworldNpcStateWord_8004702_result){ R2, R3 };
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_ow_postBattleResetState(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_ow_postBattleResetState(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_ow_postBattleResetState(void) {
    init_struct_2001010();
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RandomizeExtraToolkitPointers_result;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result call_RandomizeExtraToolkitPointers(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r3; } call_ClearEventFlagFromImmediate_result_ow_postBattleResetState;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_ow_postBattleResetState call_ClearEventFlagFromImmediate_ow_postBattleResetState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_ow_postBattleResetState){ R3 };
}

u32 get_battle_settings_address(void);
/* generated wrapper: getBattleSettings_200AF60 calls its typed function get_battle_settings_address directly (C values, no guest registers) */
static inline u32 call_getBattleSettings_200AF60(void) {
    return get_battle_settings_address();
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_initBattleStructsAndVram_80071D4_result;
/* register form: generated wrapper: initBattleStructsAndVram_80071D4 has no typed C interface yet */
static inline call_initBattleStructsAndVram_80071D4_result call_initBattleStructsAndVram_80071D4(u32 r0) {
    R0 = r0;
    GUEST_CALL(initBattleStructsAndVram_80071D4);
    return (call_initBattleStructsAndVram_80071D4_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_postBattleResetState: 0812B640-0812B698 THUMB
 * Resets the overworld after a battle. r5 is the overworld state base.
 * If no screen fade is active, nothing is reset. */
static void post_battle_reset_state(SubMenu *overworld) {
    /* Battle state 4 also sets bit 1 of the overworld flags byte. */
    if (eStruct203F7D8.Unk_01 == 4)
        overworld->MenuFlags = overworld->MenuFlags | 0x02;

    /* Z is set when no fade is running; then there is nothing to reset. */
    if (call_IsScreenFadeActive_ow_postBattleResetState().z)
        return;

    overworld->JumpOffset02 = 0x08;

    call_battle_resetEStructRecords_8046664_result_ow_postBattleResetState reset = call_battle_resetEStructRecords_8046664_ow_postBattleResetState();
    /* chatbox_8040818 leaves the r5 that FreeAllObjectsOfSpecifiedTypes receives. */
    u32 chatbox_r5 = call_chatbox_8040818_ow_postBattleResetState().r5;
    call_FreeAllObjectsOfSpecifiedTypes(0x21, reset.r4, chatbox_r5, reset.r6, reset.r7);

    call_npc_clearOverworldNpcStateWord_8004702();
    call_zeroFill_80024A2_ow_postBattleResetState();
    call_scenario_initEffectState_8003962_ow_postBattleResetState();
    call_zeroFill_8003AB2_ow_postBattleResetState();
    call_RandomizeExtraToolkitPointers();

    /* Clear event flags EVENT_172D and EVENT_172F (flag IDs 0x172D and 0x172F). */
    call_ClearEventFlagFromImmediate_ow_postBattleResetState(0x17, 0x2D);
    call_ClearEventFlagFromImmediate_ow_postBattleResetState(0x17, 0x2F);

    u32 battle_settings = call_getBattleSettings_200AF60();
    call_initBattleStructsAndVram_80071D4(battle_settings);
}

/* Adapter. The wrappers leave their results and flags in the guest registers,
 * so the adapter writes no results and sets no flags itself. The final flags
 * come from IsScreenFadeActive (early exit) or initBattleStructsAndVram_80071D4. */
Next ow_postBattleResetState(void) {
    post_battle_reset_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── e_endBeastLinkGateSequence ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_main_8007800_result;
/* register form: generated wrapper: battle_main_8007800 has no typed C interface yet */
static inline call_battle_main_8007800_result call_battle_main_8007800(u32 r2, u32 r4, SubMenu *r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_main_8007800);
    return (call_battle_main_8007800_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: sub_812B7C4 has no typed C interface yet */
static inline void call_sub_812B7C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_812B7C4);
}

/* register form: generated wrapper: sub_812B7E0 has no typed C interface yet */
static inline void call_sub_812B7E0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_812B7E0);
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_resetAllGraphicsState_8005F40_result;
/* register form: generated wrapper: resetAllGraphicsState_8005F40 has no typed C interface yet */
static inline call_resetAllGraphicsState_8005F40_result call_resetAllGraphicsState_8005F40(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
    return (call_resetAllGraphicsState_8005F40_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_zeroFill_80024A2_result;
/* register form: generated wrapper: zeroFill_80024A2 has no typed C interface yet */
static inline call_zeroFill_80024A2_result call_zeroFill_80024A2(void) {
    GUEST_CALL(zeroFill_80024A2);
    return (call_zeroFill_80024A2_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_scenario_initEffectState_8003962_result;
/* register form: generated wrapper: scenario_initEffectState_8003962 has no typed C interface yet */
static inline call_scenario_initEffectState_8003962_result call_scenario_initEffectState_8003962(void) {
    GUEST_CALL(scenario_initEffectState_8003962);
    return (call_scenario_initEffectState_8003962_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_zeroFill_8003AB2_result;
/* register form: generated wrapper: zeroFill_8003AB2 has no typed C interface yet */
static inline call_zeroFill_8003AB2_result call_zeroFill_8003AB2(void) {
    GUEST_CALL(zeroFill_8003AB2);
    return (call_zeroFill_8003AB2_result){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: SetCurPETNavi has no typed C interface yet */
static inline void call_SetCurPETNavi(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCurPETNavi);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_reloadCurNaviStatBoosts_813c3ac_result;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result call_reloadCurNaviStatBoosts_813c3ac(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlayMapMusic_result;
/* register form: generated wrapper: PlayMapMusic has no typed C interface yet */
static inline call_PlayMapMusic_result call_PlayMapMusic(u32 r2) {
    R2 = r2;
    GUEST_CALL(PlayMapMusic);
    return (call_PlayMapMusic_result){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r3; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R1, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_803F798_result_e_endBeastLinkGateSequence;
/* register form: generated wrapper: sub_803F798 has no typed C interface yet */
static inline call_sub_803F798_result_e_endBeastLinkGateSequence call_sub_803F798_e_endBeastLinkGateSequence(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803F798);
    return (call_sub_803F798_result_e_endBeastLinkGateSequence){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* e_endBeastLinkGateSequence: 0812B698-0812B708 (THUMB, bn6f asm33.s:17942).
 * Runs the beast-link gate teardown: checks the object's flag bit, runs the battle
 * step, then resets graphics and effects, restores the Navi, and plays the map music.
 * Returns the value whose N/Z flags the adapter sets (see the early-exit and final returns). */
static u32 end_beast_link_gate_sequence(u32 in_r2, u32 in_r4, SubMenu *battle_obj,
                                        u32 in_r6, u32 in_r7, u32 in_r8,
                                        u32 in_r9, u32 in_r11, u32 in_r12) {
    /* Bit 1 of the object's flags byte marks the gate stage in the shared state. */
    if (battle_obj->MenuFlags & 2)
        eStruct203F7D8.Unk_01 = 4;

    call_battle_main_8007800_result main_res =
        call_battle_main_8007800(in_r2, in_r4, battle_obj, in_r6, in_r7, in_r8,
                                 in_r9, in_r11, in_r12);

    /* Non-zero battle result: leave now. The adapter sets N/Z from this value,
     * which matches the original tst r0, r0. */
    if (main_res.r0 != 0)
        return main_res.r0;

    SubMenu *obj = G(SubMenu, main_res.r5);          /* battle_main may hand back a different object pointer */
    u32 state = main_res.r1;
    obj->CursorAPrev = state;

    /* States 1-3 tear down the sprite and effect layers first. */
    if (state == 1) {
        call_sub_812B7C4((u32)(uintptr_t)obj);
        call_sub_812B7E0((u32)(uintptr_t)obj);
    } else if (state == 2 || state == 3) {
        call_sub_812B7C4((u32)(uintptr_t)obj);
    }

    /* Reset graphics and effect state. Track the object pointer through each call. */
    obj = G(SubMenu, call_resetAllGraphicsState_8005F40().r5);
    obj = G(SubMenu, call_zeroFill_80024A2().r5);
    obj = G(SubMenu, call_scenario_initEffectState_8003962().r5);
    call_zeroFill_8003AB2_result fill = call_zeroFill_8003AB2();
    obj = G(SubMenu, fill.r5);

    obj->JumpOffset02 = 0x0C;
    call_SetCurPETNavi(obj->Unk_1a);

    call_reloadCurNaviStatBoosts_813c3ac_result navi =
        call_reloadCurNaviStatBoosts_813c3ac(fill.r4, (u32)(uintptr_t)obj, fill.r6, fill.r7,
                                             main_res.r9, main_res.r11, main_res.r12);

    call_PlayMapMusic_result music = call_PlayMapMusic(navi.r2);

    /* Flag 0x1722 (beast link gate related): r0 = 0x17, r1 = 0x22. */
    call_ClearEventFlagFromImmediate_result ev = call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, 0x22);

    call_sub_803F798_result_e_endBeastLinkGateSequence gate =
        call_sub_803F798_e_endBeastLinkGateSequence(ev.r1, music.r2, ev.r3, music.r4, music.r5, music.r6, music.r7,
                         navi.r8, navi.r9, navi.r11, navi.r12);

    /* Normal exit: encode sub_803F798's N and Z so the adapter can set them. */
    if (gate.n)
        return 0x80000000u;
    return gate.z ? 0u : 1u;
}

/* Thin adapter. Passes the entry registers through and sets N/Z from the typed result. */
Next e_endBeastLinkGateSequence(void) {
    u32 flag_value = end_beast_link_gate_sequence(R2, R4, G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    SET_FLAGS_NZ(flag_value);
    RETURN_TO_CALLER();
}

/* ── sub_812B708 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_sub_812B708;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812B708 call_eStruct200BC30_getJumpOffset00_sub_812B708(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812B708){ R0 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result_sub_812B708;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result_sub_812B708 call_rfu_REQ_stopMode_sub_812B708(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result_sub_812B708){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline void call_rfu_waitREQComplete_sub_812B708(void) {
    GUEST_CALL(rfu_waitREQComplete);
}

typedef struct { u32 r4, r5, r6, r7; } call_link_initAndReset_8144240_result;
/* register form: generated wrapper: link_initAndReset_8144240 has no typed C interface yet */
static inline call_link_initAndReset_8144240_result call_link_initAndReset_8144240(void) {
    GUEST_CALL(link_initAndReset_8144240);
    return (call_link_initAndReset_8144240_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_initScene_8129248_result_sub_812B708;
/* register form: generated wrapper: battle_initScene_8129248 has no typed C interface yet */
static inline call_battle_initScene_8129248_result_sub_812B708 call_battle_initScene_8129248_sub_812B708(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_initScene_8129248);
    return (call_battle_initScene_8129248_result_sub_812B708){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_loadEntityJumpOffset00Gfx_812B530_result_sub_812B708;
/* register form: generated wrapper: loadEntityJumpOffset00Gfx_812B530 has no typed C interface yet */
static inline call_loadEntityJumpOffset00Gfx_812B530_result_sub_812B708 call_loadEntityJumpOffset00Gfx_812B530_sub_812B708(u32 r5) {
    R5 = r5;
    GUEST_CALL(loadEntityJumpOffset00Gfx_812B530);
    return (call_loadEntityJumpOffset00Gfx_812B530_result_sub_812B708){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8132614_result_sub_812B708;
/* register form: generated wrapper: sub_8132614 has no typed C interface yet */
static inline call_sub_8132614_result_sub_812B708 call_sub_8132614_sub_812B708(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8132614);
    return (call_sub_8132614_result_sub_812B708){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord_sub_812B708(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_screens3_loadBackgroundTiles_result_sub_812B708;
/* register form: generated wrapper: screens3_loadBackgroundTiles has no typed C interface yet */
static inline call_screens3_loadBackgroundTiles_result_sub_812B708 call_screens3_loadBackgroundTiles_sub_812B708(void) {
    GUEST_CALL(screens3_loadBackgroundTiles);
    return (call_screens3_loadBackgroundTiles_result_sub_812B708){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r5, r6, r7; bool z, n, c, v; } call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_812B708;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_812B708 call_battle_spawnEStructRecordsFromTable_80465A0_sub_812B708(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_812B708){ R0, R1, R2, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reset the battle link and rebuild the battle scene.
 * If the jump-offset check is nonzero, stop RFU link mode and wait for it to finish.
 * Then reset the link and scene, load the entity graphics, toggle bit 0 of the
 * entity's flags byte (the byte is overwritten with 0 or 1), clear the entity's
 * two state bytes, zero a 16-word work buffer, load background tiles, and spawn
 * the entity records from the table. */

#define ENTITY_FIELD_03  0x03   /* state byte set to 0x10 on reset */
#define ENTITY_FLAGS     0x1B   /* flags byte; bit 0 is toggled on reset */
#define ENTITY_FIELD_1E  0x1E   /* state byte cleared on reset */
#define BUFFER_WORDS     0x10   /* words zeroed in the scene work buffer */

static void reset_battle_link_and_load_scene(u32 entity, u32 r6, u32 r7, u32 r8,
                                             u32 r9, u32 r11, u32 r12) {
    /* Stop RFU link mode if the jump-offset check reports it is active. */
    if (call_eStruct200BC30_getJumpOffset00_sub_812B708().r0 != 0) {
        entity = call_rfu_REQ_stopMode_sub_812B708(r6, r7, r8, r9, r11, r12).r5;
        call_rfu_waitREQComplete_sub_812B708();
    }

    /* Keep the flags byte as it was loaded; the calls below are then made in order. */
    u32 flags = LD8(entity + ENTITY_FLAGS);

    entity = call_link_initAndReset_8144240().r5;
    entity = call_battle_initScene_8129248_sub_812B708(entity).r5;
    entity = call_loadEntityJumpOffset00Gfx_812B530_sub_812B708(entity).r5;

    /* Flags byte becomes 1 if the old bit 0 was clear, else 0. */
    ST8(entity + ENTITY_FLAGS, 1u & ~flags);

    entity = call_sub_8132614_sub_812B708(entity).r5;

    ST8(entity + ENTITY_FIELD_03, 0x10);
    ST8(entity + ENTITY_FIELD_1E, 0);

    /* Clear the scene work buffer. */
    call_ZeroFillByWord_sub_812B708(A_unk_20251A0, BUFFER_WORDS);

    call_screens3_loadBackgroundTiles_sub_812B708();

    /* Spawn the entity records from the table. */
    call_battle_spawnEStructRecordsFromTable_80465A0_sub_812B708(A_byte_8129150);
}

/* sub_812B708(r5 = entity, r6..r9, r11, r12 = link-mode arguments) -> (nz c v from the last callee) */
Next sub_812B708(void) {
    reset_battle_link_and_load_scene(R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_812B758 ── */
typedef struct {
    u8 low_byte;
    u32 upper_bits;
} PackedValueParts;

/* Split the packed field into its low byte and upper 24 bits. */
static PackedValueParts unpack_object_field(Rec_unpack_object_field_object *object) {
    u32 packed = object->unk_44;
    return (PackedValueParts){ packed, packed >> 8 };
}

Next sub_812B758(void) {
    PackedValueParts parts = unpack_object_field(G(Rec_unpack_object_field_object, R5));
    R0 = parts.low_byte;
    R1 = parts.upper_bits;
    RETURN_TO_CALLER();
}

/* ── battle_startBattle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_settings_from_list1(u32 battleSettingsIdx);
/* generated wrapper: getBattleSettingsFromList1 calls its typed function get_battle_settings_from_list1 directly (C values, no guest registers) */
static inline u32 call_getBattleSettingsFromList1(u32 battleSettingsIdx) {
    return get_battle_settings_from_list1(battleSettingsIdx);
}

u32 copy_battle_settings(u32 src);
/* generated wrapper: copyBattleSettingsTo_200AF60 calls its typed function copy_battle_settings directly (C values, no guest registers) */
static inline void call_copyBattleSettingsTo_200AF60(u32 src) {
    copy_battle_settings(src);
}

u32 battle_settings_set_optional_flags(u32 flags);
/* generated wrapper: battleSettings_setFlags_unkSettings calls its typed function battle_settings_set_optional_flags directly (C values, no guest registers) */
static inline void call_battleSettings_setFlags_unkSettings(u32 flags) {
    battle_settings_set_optional_flags(flags);
}

void set_battle_background(u8 background);
/* generated wrapper: battleSettings_setBackground calls its typed function set_battle_background directly (C values, no guest registers) */
static inline void call_battleSettings_setBackground(u32 background) {
    set_battle_background((u8)background);
}

typedef struct { u32 r0, r2, r5; } call_SetScreenFade_result_battle_startBattle;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_startBattle call_SetScreenFade_battle_startBattle(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_startBattle){ R0, R2, R5 };
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in, Toolkit *toolkit);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in, &eToolkit);
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_battle_startBattle;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_startBattle call_PlaySoundEffect_battle_startBattle(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_startBattle){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_startBattle: 0812B768-0812B7C4 THUMB, bn6f asm33.s:18050.
 * Loads battle settings `battle_settings_idx`, copies them into the block the
 * caller passed in r5, applies the flag mask from the table row selected by that
 * block (if non-zero) together with the background, then fades out and starts
 * the battle music and sound effect. */
static void start_battle(u32 battle_settings_idx, u32 background, SubMenu *settings) {
    u32 loaded = call_getBattleSettingsFromList1(battle_settings_idx);
    call_copyBattleSettingsTo_200AF60(loaded);

    /* Table row: (byte 0x12 * 2 + byte 0x13) * 4 bytes into the flag table. */
    u32 row = ((u32)settings->RowIndex * 2 + (u32)settings->RowIndexPrev) * 4;
    u32 flag_mask = off_812B7AC[row / sizeof(*off_812B7AC)];
    if (flag_mask != 0) {
        call_battleSettings_setFlags_unkSettings(flag_mask);
        call_battleSettings_setBackground(background);
    }

    /* Fade out, then start the battle music and the battle-start sound.
     * r2 from the fade is still live when the music and sound calls run. */
    call_SetScreenFade_result_battle_startBattle fade = call_SetScreenFade_battle_startBattle(0x2C, 0x10);
    call_musicGameState_8000784(fade.r0, fade.r2);
    call_PlaySoundEffect_battle_startBattle(SOUND_BATTLE_START, fade.r2);
}

Next battle_startBattle(void) {
    start_battle(R0, R1, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812B7C4 ── */
/* sub_812B7C4: if the object's state byte (+0x13) is 1, add 1 to the
 * 16-bit counter at toolkit->S2001c04 + 8, but only while the result
 * stays at or below 999. Otherwise the counter is left unchanged. */
#define COUNTER_CAP 0x3E7

static void bump_counter_if_active(SubMenu *obj) {
    if (obj->RowIndexPrev != 1)
        return;
    S2001c04 *counter_block = eToolkit.S2001c04_Ptr;
    u32 next = LD16((uintptr_t)counter_block + 8) + 1;
    if (next > COUNTER_CAP)
        return;
    ST16((uintptr_t)counter_block + 8, next);
}

/* sub_812B7C4(r5 = object) */
Next sub_812B7C4(void) {
    bump_counter_if_active(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812B7E0 ── */
/* Bump the 16-bit counter at (toolkit->S2001c04)+0xA when the object at `entity`
 * is in state 1. The counter saturates at 999 (0x3E7): if the new value would
 * exceed that, nothing is stored. */
#define OBJ_STATE_OFFSET_sub_812B7E0 0x13
#define COUNTER_CAP_sub_812B7E0      0x3E7

static void bump_counter_if_active_sub_812B7E0(SubMenu *entity) {
    if (entity->RowIndexPrev != 1)
        return;

    S2001c04 *state = eToolkit.S2001c04_Ptr;
    u32 count = LD16((uintptr_t)state + 0xA) + 1;
    if (count > COUNTER_CAP_sub_812B7E0)
        return;

    ST16((uintptr_t)state + 0xA, count);
}

/* sub_812B7E0(r5 = entity) */
Next sub_812B7E0(void) {
    bump_counter_if_active_sub_812B7E0(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812B80C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812B80C;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812B80C call_eStruct200BC30_getJumpOffset00_sub_812B80C(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812B80C){ R0, R1 };
}

typedef struct { u32 r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_drawBattleBottomBar_result_sub_812B80C;
/* register form: generated wrapper: battle_drawBattleBottomBar has no typed C interface yet */
static inline call_battle_drawBattleBottomBar_result_sub_812B80C call_battle_drawBattleBottomBar_sub_812B80C(u32 r2, u32 r3, u32 r4, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_drawBattleBottomBar);
    return (call_battle_drawBattleBottomBar_result_sub_812B80C){ R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_runFrameUpdate_result_sub_812B80C;
/* register form: generated wrapper: battle_runFrameUpdate has no typed C interface yet */
static inline call_battle_runFrameUpdate_result_sub_812B80C call_battle_runFrameUpdate_sub_812B80C(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runFrameUpdate);
    return (call_battle_runFrameUpdate_result_sub_812B80C){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battleObject_setupCustomChipCursorState_803C59C_result_sub_812B80C;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result_sub_812B80C call_battleObject_setupCustomChipCursorState_803C59C_sub_812B80C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result_sub_812B80C){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle object sub-state frame (sub_812B80C). */

#define BATTLE_OBJ_STATE       2     /* byte +2: state id, also indexes the handler table */
#define BATTLE_OBJ_SUBSTATE    3     /* byte +3: substate, 4 = parked */
#define STATE_ID_CURSOR        0x14
#define SUBSTATE_PARKED        4
#define JUMP_OFFSET_DRAW_BAR   8
#define FRAME_UPDATE_MODE      0x12
#define CURSOR_CHIP_ID         0xDA
#define CURSOR_STYLE           2

/* Parked cursor: state 0x14 with substate 4. Bottom bar and frame update are skipped here. */
static bool is_parked_cursor(SubMenu *obj) {
    return obj->JumpOffset02 == STATE_ID_CURSOR &&
           obj->JumpOffset03 == SUBSTATE_PARKED;
}

/* Registers the handler leaves behind that the frame update takes. */
typedef struct { u32 r4; SubMenu *r5; u32 r6; } SubstateHandlerResult_sub_812B80C;

/* Calls the state's handler through the table. The handler gets r0 = its own
 * address and r1 = the state byte. It also reads the flags: those of the last
 * compare (compared, against), or, if set_flags is false, the ones the bottom
 * bar call left. Returns the handler's r4-r6. */
/* register form: indirect call through a table entry (mov lr, pc; bx r0) */
static SubstateHandlerResult_sub_812B80C call_substate_handler_sub_812B80C(u32 handler, u32 state,
                                                                          bool set_flags,
                                                                          u32 compared, u32 against) {
    R0 = handler;
    R1 = state;
    if (set_flags)
        SET_FLAGS_CMP(compared, against);
    GUEST_CALL_ADDR(handler);
    return (SubstateHandlerResult_sub_812B80C){ R4, G(SubMenu, R5), R6 };
}

/* Returns the value of r0 on exit. */
static u32 battle_object_frame(u32 r2, u32 r3, u32 r4, SubMenu *obj, u32 r6,
                               Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    /* Draw the bottom bar on jump offset 8, unless the cursor is parked. */
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_sub_812B80C().r0;
    bool set_flags = true;
    u32 compared = jump_offset;
    u32 against = JUMP_OFFSET_DRAW_BAR;
    if (jump_offset == JUMP_OFFSET_DRAW_BAR) {
        if (!is_parked_cursor(obj)) {
            call_battle_drawBattleBottomBar_result_sub_812B80C bar =
                call_battle_drawBattleBottomBar_sub_812B80C(r2, r3, r4, r6, r7, r8, r9, r11, r12);
            obj = bar.r5;
            set_flags = false;
        } else {
            /* The last compare was the matching substate. */
            compared = SUBSTATE_PARKED;
            against = SUBSTATE_PARKED;
        }
    }

    /* Run the handler for the current state. */
    u32 state = obj->JumpOffset02;
    SubstateHandlerResult_sub_812B80C after =
        call_substate_handler_sub_812B80C(off_812B858[state / sizeof(*off_812B858)], state,
                                          set_flags, compared, against);
    obj = after.r5;

    /* Run the frame update unless the cursor is parked. */
    if (!is_parked_cursor(obj))
        call_battle_runFrameUpdate_sub_812B80C(FRAME_UPDATE_MODE, after.r4, (u32)(uintptr_t)obj, after.r6);

    /* If the jump offset is nonzero, set up the custom cursor chip.
     * Otherwise r0 stays 0 (the compared value). */
    if (call_eStruct200BC30_getJumpOffset00_sub_812B80C().r0 == 0)
        return 0;
    return call_battleObject_setupCustomChipCursorState_803C59C_sub_812B80C(CURSOR_CHIP_ID, CURSOR_STYLE).r0;
}

/* Thin adapter. The flags come from comparing the result with 0. This is exact on the
 * return-0 path (Z set, N and V clear, C set). On the cursor-setup path the callee's own
 * flags are not reproduced, so N, C and V can differ there. */
Next sub_812B80C(void) {
    u32 result = battle_object_frame(R2, R3, R4, G(SubMenu, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    R0 = result;
    SET_FLAGS_CMP(result, 0);
    RETURN_TO_CALLER();
}

/* ── battle_runCustomScreenFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_battle_runCustomScreenFrame;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_battle_runCustomScreenFrame call_eStruct200BC30_getJumpOffset00_battle_runCustomScreenFrame(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_battle_runCustomScreenFrame){ R0, R1 };
}

typedef struct { u32 r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_drawBattleBottomBar_result;
/* register form: generated wrapper: battle_drawBattleBottomBar has no typed C interface yet */
static inline call_battle_drawBattleBottomBar_result call_battle_drawBattleBottomBar(u32 r2, u32 r3, u32 r4, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_drawBattleBottomBar);
    return (call_battle_drawBattleBottomBar_result){ R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_runFrameUpdate_result_battle_runCustomScreenFrame;
/* register form: generated wrapper: battle_runFrameUpdate has no typed C interface yet */
static inline call_battle_runFrameUpdate_result_battle_runCustomScreenFrame call_battle_runFrameUpdate_battle_runCustomScreenFrame(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runFrameUpdate);
    return (call_battle_runFrameUpdate_result_battle_runCustomScreenFrame){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battleObject_setupCustomChipCursorState_803C59C_result;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result call_battleObject_setupCustomChipCursorState_803C59C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_runCustomScreenFrame: 0812B874-0812B8BA (bn6f asm33.s:18194)
 *
 * Per-frame update for the custom screen:
 *  1. Draw the battle bottom bar when the jump offset is 8, unless the screen is special.
 *  2. Run the state handler selected by the byte at [r5+2] from the table at off_812B8C0.
 *  3. Run the frame update (r0 = 0x12) unless the screen is still special.
 *  4. While the jump offset is nonzero, set up the custom chip cursor state.
 * The final compare sees the jump offset read in step 4.
 *
 * Open issues (not resolved by this code):
 *  - If the cursor setup runs, the flags the original leaves are the callee's. The adapter's
 *    SET_FLAGS_CMP matches only the path where the cursor setup does not run.
 */

/* Registers the state handler leaves for the rest of the frame. */
typedef struct { u32 r4; SubMenu *r5; u32 r6; } StateHandlerRegs;

/* Special screen: [screen+2] == 0x14 and [screen+3] == 4. */
static bool is_special_screen(SubMenu *screen_state) {
    return screen_state->JumpOffset02 == 0x14 && screen_state->JumpOffset03 == 4;
}

/* Register form: the handler is reached through a code address (mov lr, pc; bx r0).
 * r0 holds the handler address and r1 the byte offset, as in the original.
 * The flags are left as the bottom bar drawing set them. */
static void run_state_handler(u32 handler, u32 offset) {
    R0 = handler;
    R1 = offset;
    GUEST_CALL_ADDR(handler);
}

/* register form: the handler leaves r4, r5 and r6 in registers for the rest of the frame. */
static StateHandlerRegs run_state_handler_keep_regs(u32 handler, u32 offset) {
    run_state_handler(handler, offset);
    return (StateHandlerRegs){ R4, G(SubMenu, R5), R6 };
}

/* Register form: same call when the bottom bar was not drawn. The handler reads the flags
 * of the compare that skipped the drawing. */
static StateHandlerRegs run_state_handler_after_compare(u32 handler, u32 offset, u32 lhs, u32 rhs) {
    R0 = handler;
    R1 = offset;
    SET_FLAGS_CMP(lhs, rhs);
    GUEST_CALL_ADDR(handler);
    return (StateHandlerRegs){ R4, G(SubMenu, R5), R6 };
}

static u32 run_custom_screen_frame(u32 r2, u32 r3, u32 r4, SubMenu *r5, u32 r6,
                                   Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    /* Draw the bottom bar at jump offset 8, unless the screen is special. */
    u32 bar_offset = call_eStruct200BC30_getJumpOffset00_battle_runCustomScreenFrame().r0;
    bool draw_bar = bar_offset == 8 && !is_special_screen(r5);
    if (draw_bar) {
        call_battle_drawBattleBottomBar_result bar =
            call_battle_drawBattleBottomBar(r2, r3, r4, r6, r7, r8, r9, r11, r12);
        r5 = bar.r5;
    }

    /* Run the handler for the current screen state. */
    u32 handler_offset = r5->JumpOffset02;
    u32 handler = off_812B8C0[handler_offset / sizeof(*off_812B8C0)];
    StateHandlerRegs regs;
    if (draw_bar)
        regs = run_state_handler_keep_regs(handler, handler_offset);
    else
        /* On the special screen at offset 8, the equal compare with 4 gives the same flags. */
        regs = run_state_handler_after_compare(handler, handler_offset, bar_offset, 8);

    /* Frame update runs on every screen except the special one (re-read after the handler). */
    if (!is_special_screen(regs.r5))
        call_battle_runFrameUpdate_battle_runCustomScreenFrame(0x12, regs.r4, (u32)(uintptr_t)regs.r5, regs.r6);

    /* Cursor setup while the jump offset is nonzero. */
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_battle_runCustomScreenFrame().r0;
    if (jump_offset != 0)
        call_battleObject_setupCustomChipCursorState_803C59C(0xDA, 2);
    return jump_offset;
}

Next battle_runCustomScreenFrame(void) {
    u32 jump_offset = run_custom_screen_frame(R2, R3, R4, G(SubMenu, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    SET_FLAGS_CMP(jump_offset, 0);
    RETURN_TO_CALLER();
}

/* ── sub_812B8DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_sub_812B8DC;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_sub_812B8DC call_link_dispatchModeHandler_803EAE4_sub_812B8DC(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_sub_812B8DC){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2, r3, r4; SubMenu *r5; u32 r8, r9, r10, r11, r12; bool c, v; } call_camera_dispatchEndStateStep_812C0CC_result_sub_812B8DC;
/* register form: generated wrapper: camera_dispatchEndStateStep_812C0CC has no typed C interface yet */
static inline call_camera_dispatchEndStateStep_812C0CC_result_sub_812B8DC call_camera_dispatchEndStateStep_812C0CC_sub_812B8DC(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(camera_dispatchEndStateStep_812C0CC);
    return (call_camera_dispatchEndStateStep_812C0CC_result_sub_812B8DC){ R0, R2, R3, R4, G(SubMenu, R5), R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline LinkState *call_link_getELinkStateAddress_803E8F8(void) {
    return eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_sub_812B8DC(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_sub_812B8DC;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_sub_812B8DC call_sub_81323B0_sub_812B8DC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_sub_812B8DC){ R0, R2, R3, R6 };
}

void run_chatbox_text_script(u32 script_idx, u32 r4_arg, u32 r5_arg);
/* generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 calls its typed function run_chatbox_text_script directly (C values, no guest registers) */
static inline void call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B8DC(u32 script_idx, u32 r4_arg, u32 r5_arg) {
    run_chatbox_text_script(script_idx, r4_arg, r5_arg);
}

void zero_fill_by_eight_words(u32 dest, u32 size);
typedef struct { bool z; bool n; bool c; bool v; } call_ZeroFillByEightWords_result;
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline call_ZeroFillByEightWords_result call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
    return (call_ZeroFillByEightWords_result){ true, false, false, false };
}

u32 set_link_state_fields(SubMenu *linkState);
typedef struct { bool z; bool n; } call_link_setStateFields_result_sub_812B8DC;
/* generated wrapper: link_setStateFields calls its typed function set_link_state_fields directly (C values, no guest registers) */
static inline call_link_setStateFields_result_sub_812B8DC call_link_setStateFields_sub_812B8DC(u32 linkState) {
    u32 result = set_link_state_fields(G(SubMenu, linkState));
    return (call_link_setStateFields_result_sub_812B8DC){ result == 0, (s32)result < 0 };
}

typedef struct {
    u32 saved4, saved5, saved6, saved7;
    u32 compareLeft, compareRight, testValue;
} LinkEndStepResult;

/* Wait for both link records to match before advancing the dialogue. */
static LinkEndStepResult update_link_end_step(
    u32 dispatchArg, u32 saved4, SubMenu *state, u32 saved6, u32 saved7,
    u32 arg8, u32 arg9, u32 arg11, u32 arg12,
    u32 *out1, u32 *out2, u32 *out3,
    u32 *working4, u32 *working6, u32 *working7)
{
    LinkEndStepResult result = {
        saved4, (u32)(uintptr_t)state, saved6, saved7, 0, 0, 0
    };

    state->TextParam = 6;
    call_link_dispatchModeHandler_803EAE4_result_sub_812B8DC mode =
        call_link_dispatchModeHandler_803EAE4_sub_812B8DC(
            dispatchArg, saved4, saved6, arg8, arg9, arg11, arg12);

    if (mode.r0 == 4) {
        call_link_setStateFields_result_sub_812B8DC fields =
            call_link_setStateFields_sub_812B8DC((u32)(uintptr_t)state);
        result.testValue = fields.z ? 0 : (fields.n ? 0x80000000u : 1);
        return result;
    }

    if (mode.r0 == 1)
        return result;

    u32 status = mode.r0;
    result.compareRight = 1;
    *working4 = status;
    *out1 = 0x10;

    if (!(status & 0x10)) {
        call_camera_dispatchEndStateStep_812C0CC_result_sub_812B8DC camera =
            call_camera_dispatchEndStateStep_812C0CC_sub_812B8DC(
                mode.r2, mode.r3, status, (u32)(uintptr_t)state, saved6, saved7,
                mode.r8, mode.r9, mode.r11, mode.r12);

        status = camera.r4;
        state = camera.r5;

        /* The status test retains the camera step's carry and overflow. */
        result.compareLeft = camera.c ? (camera.v ? 0x80000000u : 1) : 0;
        result.compareRight = camera.v ? (camera.c ? 1 : 0x80000000u) : 1;
    }

    *out1 = 8;
    if (status & 8) {
        result.testValue = 8;
        return result;
    }

    LinkState *linkState = call_link_getELinkStateAddress_803E8F8();
    *working6 = (u32)(uintptr_t)linkState;
    u32 linkValue = call_get_eLinkStateUnk38_sub_812B8DC();
    *working4 = status;
    *working6 = (u32)(uintptr_t)linkState;
    call_sub_81323B0_result_sub_812B8DC records = call_sub_81323B0_sub_812B8DC(linkValue, (u32)(uintptr_t)state);

    u32 record = records.r0;
    *out1 = 0xFFFFFFFFu;
    if (record == 0xFFFFFFFFu) {
        result.compareLeft = record;
        result.compareRight = 0xFFFFFFFFu;
        return result;
    }

    u32 lastRecord = record + 0x10;
    u32 pending = 8;

    do {
        /* Check the two identifiers against the current link session. */
        u32 received = LD32(record + 4);
        u32 expected = linkState->Unk_1c;
        *out1 = received;
        *out2 = expected;
        *out3 = pending;

        if (received != expected) {
            result.compareLeft = received;
            result.compareRight = expected;
            result.testValue = received - expected;
            return result;
        }

        pending >>= 1;
        received = LD16(record + 2);
        expected = linkState->Unk_0a;
        *out1 = received;
        *out2 = expected;
        *out3 = pending;

        if (received != expected) {
            result.compareLeft = received;
            result.compareRight = expected;
            result.testValue = received - expected;
            return result;
        }

        /* Save each ready record's value as soon as it arrives. */
        u32 marker = LD16(record + 0x0A);
        *out1 = marker;
        *out2 = 0x4321;

        if (marker == 0x4321) {
            u32 value = LD16(record + 8);
            *out1 = value;
            state->CodeLimit = value;
            pending >>= 1;
            *out3 = pending;
        }

        record += 0x10;
    } while ((s32)record <= (s32)lastRecord);

    if (pending != 0) {
        result.compareLeft = record;
        result.compareRight = lastRecord;
        result.testValue = pending;
        return result;
    }

    /* Both records are ready. Reset the counters and start the dialogue. */
    state->JumpOffset03 = 8;
    state->JumpOffset02 = 4;
    state->Unk_38_3b = 0;
    state->CodeIndex = 0;
    state->CursorBPrev = 0;

    u32 modeId = state->JumpOffset01;
    u32 script = modeId == 0x20 ? 0x32 : 0x35;
    *out1 = modeId;
    *working7 = lastRecord;
    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_sub_812B8DC(
        script, record, (u32)(uintptr_t)state);

    call_ZeroFillByEightWords_result fill =
        call_ZeroFillByEightWords(A_unk_2033C00, 0x800);

    result.compareLeft = fill.c ? (fill.v ? 0x80000000u : 1) : 0;
    result.compareRight = fill.v ? (fill.c ? 1 : 0x80000000u) : 1;
    result.testValue = fill.z ? 0 : (fill.n ? 0x80000000u : 1);
    return result;
}

Next sub_812B8DC(void) {
    LinkEndStepResult result = update_link_end_step(
        R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R11, R12,
        &R1, &R2, &R3, &R4, &R6, &R7);
    R4 = result.saved4;
    R5 = result.saved5;
    R6 = result.saved6;
    R7 = result.saved7;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.testValue);
    RETURN_TO_CALLER();
}

/* ── e_recvQueueEntries ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_e_recvQueueEntries;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_e_recvQueueEntries call_link_dispatchModeHandler_803EAE4_e_recvQueueEntries(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_e_recvQueueEntries){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2, r3, r4; SubMenu *r5; u32 r8, r9, r10, r11, r12; bool c, v; } call_camera_dispatchEndStateStep_812C0CC_result;
/* register form: generated wrapper: camera_dispatchEndStateStep_812C0CC has no typed C interface yet */
static inline call_camera_dispatchEndStateStep_812C0CC_result call_camera_dispatchEndStateStep_812C0CC(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(camera_dispatchEndStateStep_812C0CC);
    return (call_camera_dispatchEndStateStep_812C0CC_result){ R0, R2, R3, R4, G(SubMenu, R5), R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_sub_81323B0_result;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result call_sub_81323B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result call_sub_803DD60(void) {
    GUEST_CALL(sub_803DD60);
    return (call_sub_803DD60_result){ R0, R7 };
}

typedef struct { u32 r3; } call_CopyWords_result_e_recvQueueEntries;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_e_recvQueueEntries call_CopyWords_e_recvQueueEntries(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_e_recvQueueEntries){ R3 };
}

u32 advance_timer_and_position(SubMenu *obj);
/* generated wrapper: sub_812C160 calls its typed function advance_timer_and_position directly (C values, no guest registers) */
static inline u32 call_sub_812C160(SubMenu *obj) {
    return advance_timer_and_position(obj);
}

u32 set_link_state_fields(SubMenu *linkState);
typedef struct { u32 result; bool z; bool n; } call_link_setStateFields_result;
/* generated wrapper: link_setStateFields calls its typed function set_link_state_fields directly (C values, no guest registers) */
static inline call_link_setStateFields_result call_link_setStateFields(u32 linkState) {
    u32 result = set_link_state_fields(G(SubMenu, linkState));
    return (call_link_setStateFields_result){ result, result == 0, (s32)result < 0 };
}

typedef struct {
    u32 r0, r1, r2, r3;
    u32 saved4, saved5, saved6, saved7;
    u32 compareLeft, compareRight, testResult;
} RecvQueueResult;

static RecvQueueResult recv_queue_entries(u32 arg3, u32 arg4, SubMenu *state,
                                          u32 arg6, u32 arg7, u32 arg8,
                                          u32 arg9, u32 arg11, u32 arg12) {
    enum {
        ENTRY_SIZE_e_recvQueueEntries = 8,
        PLAYER_STRIDE = 0x10,
        ENTRY_TAG = 0x8888,
        RECEIVE_COMPLETE = 8
    };

    call_link_dispatchModeHandler_803EAE4_result_e_recvQueueEntries mode =
        call_link_dispatchModeHandler_803EAE4_e_recvQueueEntries(arg3, arg4, arg6, arg8,
                                               arg9, arg11, arg12);
    RecvQueueResult result = {
        .r0 = mode.r0, .r1 = mode.r1, .r2 = mode.r2, .r3 = mode.r3,
        .saved4 = arg4, .saved5 = (u32)(uintptr_t)state, .saved6 = arg6, .saved7 = arg7,
        .compareLeft = 1, .compareRight = 1, .testResult = 0
    };

    if (mode.r0 == 4) {
        call_link_setStateFields_result fields = call_link_setStateFields((u32)(uintptr_t)state);
        result.r0 = fields.result;
        result.testResult = fields.z ? 0 : (fields.n ? 0x80000000u : 1);
        return result;
    }

    if (mode.r0 == 1)
        return result;

    state->TextParam = 6;
    call_camera_dispatchEndStateStep_812C0CC_result step =
        call_camera_dispatchEndStateStep_812C0CC(
            mode.r2, mode.r3, 6, (u32)(uintptr_t)state, arg6, arg7,
            mode.r8, mode.r9, mode.r11, mode.r12);

    if (step.r4 & 8) {
        result.r0 = step.r0;
        result.r1 = 8;
        result.r2 = step.r2;
        result.r3 = step.r3;

        /* The bit test preserves carry and overflow from the state step. */
        result.compareLeft = step.c ? 0x80000000u : 0;
        result.compareRight = step.v ? (step.c ? 1 : 0x80000000u)
                                     : (step.c ? 0x80000000u : 1);
        result.testResult = 8;
        return result;
    }

    state = step.r5;
    call_sub_81323B0_result queue =
        call_sub_81323B0(call_get_eLinkStateUnk38(), (u32)(uintptr_t)state);

    if (queue.r0 == 0xFFFFFFFFu) {
        result.r0 = queue.r0;
        result.r1 = 0xFFFFFFFFu;
        result.r2 = queue.r2;
        result.r3 = queue.r3;
        return result;
    }

    /* Select the other player's entry and check its sequence tag. */
    u32 entry = queue.r0;
    if (call_sub_803DD60().r0 == 0)
        entry += PLAYER_STRIDE;

    u32 tag = LD16(entry + 2);
    u32 sequence = state->ListTop;
    u32 expectedTag = ENTRY_TAG + sequence;
    result.r3 = sequence;

    if (tag != expectedTag) {
        result.r0 = entry;
        result.r1 = tag;
        result.r2 = expectedTag;
        result.compareLeft = tag;
        result.compareRight = expectedTag;
        result.testResult = tag - expectedTag;
        return result;
    }

    /* Append the payload and retain the original sequence number. */
    u32 offset = state->CodeIndex;
    state->CodeIndex = offset + ENTRY_SIZE_e_recvQueueEntries;
    call_CopyWords_e_recvQueueEntries(entry + 4, A_unk_2033C00 + offset, ENTRY_SIZE_e_recvQueueEntries);
    u32 advance = call_sub_812C160(state);

    u32 total = state->CodeLimit;
    u32 received = state->CodeIndex;
    result.r0 = total;
    result.r1 = received;
    result.r2 = advance;
    result.compareLeft = total;
    result.compareRight = received;
    result.testResult = total - received;

    if (total == received) {
        state->JumpOffset02 = RECEIVE_COMPLETE;
        result.r0 = RECEIVE_COMPLETE;
        result.testResult = RECEIVE_COMPLETE;
    }

    return result;
}

Next e_recvQueueEntries(void) {
    RecvQueueResult result = recv_queue_entries(R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    R0 = result.r0, R1 = result.r1;
    R2 = result.r2, R3 = result.r3;
    R4 = result.saved4, R5 = result.saved5;
    R6 = result.saved6, R7 = result.saved7;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(result.testResult);
    RETURN_TO_CALLER();
}

/* ── link_verifyChecksumAndMatchPartner ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_link_verifyChecksumAndMatchPartner;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_link_verifyChecksumAndMatchPartner call_link_dispatchModeHandler_803EAE4_link_verifyChecksumAndMatchPartner(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_link_verifyChecksumAndMatchPartner){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_link_matchPartner_savedState *r0; u32 r4; bool c, v; } call_camera_copyLinkStateToEnd_result_link_verifyChecksumAndMatchPartner;
/* register form: generated wrapper: camera_copyLinkStateToEnd has no typed C interface yet */
static inline call_camera_copyLinkStateToEnd_result_link_verifyChecksumAndMatchPartner call_camera_copyLinkStateToEnd_link_verifyChecksumAndMatchPartner(void) {
    GUEST_CALL(camera_copyLinkStateToEnd);
    return (call_camera_copyLinkStateToEnd_result_link_verifyChecksumAndMatchPartner){ G(Rec_link_matchPartner_savedState, R0), R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline LinkState *call_link_getELinkStateAddress_803E8F8_link_verifyChecksumAndMatchPartner(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return G(LinkState, R0);
}

/* register form: generated wrapper: get_eLinkStateUnk38 has no typed C interface yet */
static inline u32 call_get_eLinkStateUnk38_link_verifyChecksumAndMatchPartner(void) {
    GUEST_CALL(get_eLinkStateUnk38);
    return R0;
}

typedef struct { u32 r0, r2, r3, r6; } call_sub_81323B0_result_link_verifyChecksumAndMatchPartner;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_link_verifyChecksumAndMatchPartner call_sub_81323B0_link_verifyChecksumAndMatchPartner(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_link_verifyChecksumAndMatchPartner){ R0, R2, R3, R6 };
}

typedef struct { u32 r0, r1, r3, r4, r5, r6; } call_e_compareLinkStates_result_link_verifyChecksumAndMatchPartner;
/* register form: generated wrapper: e_compareLinkStates has no typed C interface yet */
static inline call_e_compareLinkStates_result_link_verifyChecksumAndMatchPartner call_e_compareLinkStates_link_verifyChecksumAndMatchPartner(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_compareLinkStates);
    return (call_e_compareLinkStates_result_link_verifyChecksumAndMatchPartner){ R0, R1, R3, R4, R5, R6 };
}

typedef struct { u32 r0; bool z, n; } call_link_setStateFields_result_link_verifyChecksumAndMatchPartner;
/* register form: generated wrapper: link_setStateFields has no typed C interface yet */
static inline call_link_setStateFields_result_link_verifyChecksumAndMatchPartner call_link_setStateFields_link_verifyChecksumAndMatchPartner(u32 r5) {
    R5 = r5;
    GUEST_CALL(link_setStateFields);
    return (call_link_setStateFields_result_link_verifyChecksumAndMatchPartner){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct {
    u32 value;
    u32 left;
    u32 right;
    u32 flagValue;
} LinkMatchResult;

/* Keep the comparison's carry and overflow when a later move changes N/Z. */
static LinkMatchResult link_matchResult(u32 value, u32 left, u32 right,
                                        u32 flagValue) {
    return (LinkMatchResult){ value, left, right, flagValue };
}

static LinkMatchResult link_matchPartner(SubMenu *state, u32 handlerArg,
                                         u32 arg8, u32 arg9, u32 arg11,
                                         u32 arg12, bool checkMarker,
                                         u32 *field, u32 *expected,
                                         u32 *matches, u32 *records,
                                         u32 *linkState) {
    const u32 packet = A_unk_2033C00;
    u32 length = state->CodeLimit - (checkMarker ? 12u : 8u);
    u32 checksum = 0;
    u32 offset = 0;

    do {
        checksum += LD8(packet + offset);
        offset++;
    } while ((s32)offset < (s32)length);

    /* The alternate packet format also requires a marker after the checksum. */
    u32 storedChecksum = checkMarker ? dword_2033C2C
                                     : LD32(packet + offset);
    bool valid = storedChecksum == checksum;
    if (checkMarker && valid) {
        offset += 4;
        valid = dword_2033C30 == 1;
    }
    state->CursorBPrev = valid ? 4 : 8;

    *expected = checksum;
    u32 mode = call_link_dispatchModeHandler_803EAE4_link_verifyChecksumAndMatchPartner(
        offset, packet, handlerArg, arg8, arg9, arg11, arg12).r0;
    *records = packet;

    if (mode == 4) {
        call_link_setStateFields_result_link_verifyChecksumAndMatchPartner update = call_link_setStateFields_link_verifyChecksumAndMatchPartner((uintptr_t)state);
        return link_matchResult(update.r0, mode, 4,
                                update.z ? 0 : update.n ? 0x80000000u : 1);
    }
    if (mode == 1)
        return link_matchResult(mode, mode, 1, mode - 1);

    /* Publish the checksum status in the saved link state. */
    state->TextParam = 6;
    *records = 6;
    Rec_link_matchPartner_savedState *savedState = call_camera_copyLinkStateToEnd_link_verifyChecksumAndMatchPartner().r0;
    savedState->unk_08 = state->CursorBPrev;

    LinkState *local = call_link_getELinkStateAddress_803E8F8_link_verifyChecksumAndMatchPartner();
    *linkState = (u32)(uintptr_t)local;
    u32 key = call_get_eLinkStateUnk38_link_verifyChecksumAndMatchPartner();
    u32 first = call_sub_81323B0_link_verifyChecksumAndMatchPartner(key, (uintptr_t)state).r0;
    *records = first;
    *linkState = (u32)(uintptr_t)local;
    *field = 0xFFFFFFFFu;

    if (first == 0xFFFFFFFFu)
        return link_matchResult(first, first, 0xFFFFFFFFu, 0);

    /* Each matching field halves the score. Both records must match
     * the primary field before the secondary matches can be used. */
    u32 record = first;
    u32 last = first + 0x10;
    u32 score = 8;
    do {
        u32 partnerId = LD32(record + 4);
        u32 localId = local->Unk_1c;
        *field = partnerId;
        *expected = localId;
        *matches = score;

        if (partnerId != localId)
            return link_matchResult(record, partnerId, localId,
                                    partnerId - localId);

        score >>= 1;
        u32 partnerField = LD16(record + 2);
        u32 localField = local->Unk_0a;
        *field = partnerField;
        *expected = localField;
        if (partnerField == localField)
            score >>= 1;

        record += 0x10;
    } while ((s32)record <= (s32)last);

    *matches = score;
    if (score > 1)
        return link_matchResult(record, score, 1, score - 1);

    if (score == 1) {
        state->TextParam = 2;
        call_link_setStateFields_result_link_verifyChecksumAndMatchPartner update = call_link_setStateFields_link_verifyChecksumAndMatchPartner((uintptr_t)state);
        return link_matchResult(update.r0, score, 1,
                                update.z ? 0 : update.n ? 0x80000000u : 1);
    }

    /* All four fields matched. Resolve the next link state. */
    u32 comparison = call_e_compareLinkStates_link_verifyChecksumAndMatchPartner(first).r0;
    if ((s32)comparison <= 2) {
        state->JumpOffset02 = 0x0C;
        state->TextParam = 0x0F;
        state->CursorBPrev = 0x10;
        *field = 0x10;
        return link_matchResult(comparison, comparison, 2, 0x10);
    }

    if (comparison == 0xFF)
        return link_matchResult(comparison, comparison, 0xFF, 0);

    if (comparison == 4) {
        state->JumpOffset02 = 0x0C;
        state->TextParam = 0x10;
        state->CursorBPrev = 0x20;
        *field = 0x20;
        return link_matchResult(0x0C, comparison, 4, 0x20);
    }

    return link_matchResult(comparison, comparison, 4, comparison - 4);
}

Next link_verifyChecksumAndMatchPartner(void) {
    LinkMatchResult result = link_matchPartner(
        G(SubMenu, R5), R6, R8, R9, R11, R12, false, &R1, &R2, &R3, &R4, &R6);
    R0 = result.value;
    SET_FLAGS_CMP(result.left, result.right);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

Next loc_812BA1C(void) {
    LinkMatchResult result = link_matchPartner(
        G(SubMenu, R5), R6, R8, R9, R11, R12, true, &R1, &R2, &R3, &R4, &R6);
    R0 = result.value;
    SET_FLAGS_CMP(result.left, result.right);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── camera_checkLinkConnectionType ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_dispatchModeHandler_803EAE4_result_camera_checkLinkConnectionType;
/* register form: generated wrapper: link_dispatchModeHandler_803EAE4 has no typed C interface yet */
static inline call_link_dispatchModeHandler_803EAE4_result_camera_checkLinkConnectionType call_link_dispatchModeHandler_803EAE4_camera_checkLinkConnectionType(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_dispatchModeHandler_803EAE4);
    return (call_link_dispatchModeHandler_803EAE4_result_camera_checkLinkConnectionType){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 copy_link_state_to_end(void);
typedef struct { u32 result; bool c; bool v; } call_camera_copyLinkStateToEnd_result;
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline call_camera_copyLinkStateToEnd_result call_camera_copyLinkStateToEnd_camera_checkLinkConnectionType(void) {
    u32 result = copy_link_state_to_end();
    return (call_camera_copyLinkStateToEnd_result){ result, false, false };
}

LinkState *eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_link_getELinkStateAddress_803E8F8_camera_checkLinkConnectionType(void) {
    return (u32)(uintptr_t)eLinkState_address();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38_camera_checkLinkConnectionType(void) {
    return get_link_state_unk38();
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_sub_81323B0_result_camera_checkLinkConnectionType;
/* register form: generated wrapper: sub_81323B0 has no typed C interface yet */
static inline call_sub_81323B0_result_camera_checkLinkConnectionType call_sub_81323B0_camera_checkLinkConnectionType(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_81323B0);
    return (call_sub_81323B0_result_camera_checkLinkConnectionType){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r7; } call_sub_803DD60_result_camera_checkLinkConnectionType;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result_camera_checkLinkConnectionType call_sub_803DD60_camera_checkLinkConnectionType(void) {
    GUEST_CALL(sub_803DD60);
    return (call_sub_803DD60_result_camera_checkLinkConnectionType){ R0, R7 };
}

LinkConnectionTypes read_link_connection_type(Rec_link_players_ready_records *base);
typedef struct { u32 first; u32 second; u32 cursor; } call_camera_readLinkConnectionType_result_camera_checkLinkConnectionType;
/* generated wrapper: camera_readLinkConnectionType calls its typed function read_link_connection_type directly (C values, no guest registers) */
static inline call_camera_readLinkConnectionType_result_camera_checkLinkConnectionType call_camera_readLinkConnectionType_camera_checkLinkConnectionType(u32 base) {
    LinkConnectionTypes result = read_link_connection_type(G(Rec_link_players_ready_records, base));
    return (call_camera_readLinkConnectionType_result_camera_checkLinkConnectionType){ result.first, result.second, result.cursor };
}

u32 set_link_state_fields(SubMenu *linkState);
typedef struct { u32 result; bool z; bool n; } call_link_setStateFields_result_camera_checkLinkConnectionType;
/* generated wrapper: link_setStateFields calls its typed function set_link_state_fields directly (C values, no guest registers) */
static inline call_link_setStateFields_result_camera_checkLinkConnectionType call_link_setStateFields_camera_checkLinkConnectionType(u32 linkState) {
    u32 result = set_link_state_fields(G(SubMenu, linkState));
    return (call_link_setStateFields_result_camera_checkLinkConnectionType){ result, result == 0, (s32)result < 0 };
}

#define LINK_MODE_SKIP          1    /* dispatcher result: nothing to check */
#define LINK_MODE_FINISH        4    /* dispatcher result: just update the state fields */
#define LINK_MODE_KEEP_END      0x10 /* mode bit: don't refresh the end copy of the link state */
#define LINK_MODE_NO_CHECK      8    /* mode bit: skip the record check */
#define NO_LINK_RECORDS         0xFFFFFFFF
#define LINK_RECORD_SIZE        0x10

#define CONNECTION_TYPE_A       0x10
#define CONNECTION_TYPE_B       8
#define CONNECTION_TYPE_C       0x20

/* Registers this function leaves behind, plus the values that reproduce its flags:
 * C and V are those of (cv_lhs - cv_rhs), N and Z those of nz_value_camera_checkLinkConnectionType. */
typedef struct {
    u32 r0, r1, r2, r3, r4, r6, r7;
    u32 cv_lhs, cv_rhs;
    u32 nz_value_camera_checkLinkConnectionType;
} LinkCheckResult;

/* All flags as left by comparing lhs with rhs. */
static void set_compare_flags(LinkCheckResult *out, u32 lhs, u32 rhs) {
    out->cv_lhs = lhs;
    out->cv_rhs = rhs;
    out->nz_value_camera_checkLinkConnectionType = lhs - rhs;
}

/* Pick compare operands that produce the given carry and overflow flags. */
static void set_carry_overflow(LinkCheckResult *out, bool carry, bool overflow) {
    if (carry) {
        out->cv_lhs = overflow ? 0x80000000 : 0;
        out->cv_rhs = overflow ? 1 : 0;
    } else {
        out->cv_lhs = overflow ? 0x7FFFFFFF : 0;
        out->cv_rhs = overflow ? 0xFFFFFFFF : 1;
    }
}

/* Update the link state fields; N and Z come from that call, C and V stay as they were. */
static void finish_with_state_fields(LinkCheckResult *out, u32 state) {
    call_link_setStateFields_result_camera_checkLinkConnectionType fields = call_link_setStateFields_camera_checkLinkConnectionType(state);

    out->r0 = fields.result;
    out->nz_value_camera_checkLinkConnectionType = fields.z ? 0 : (fields.n ? 0x80000000 : 1);
}

/* Compare one reported connection type; the flags are left from this comparison. */
static bool type_is(LinkCheckResult *out, u32 type, u32 expected) {
    set_compare_flags(out, type, expected);
    return type == expected;
}

/* Do both sides report a pair of connection types that fits our own type? */
static bool connection_types_match(LinkCheckResult *out, u32 records, u32 ownType) {
    bool isFirstSide = false;
    call_camera_readLinkConnectionType_result_camera_checkLinkConnectionType types;

    out->r0 = call_sub_803DD60_camera_checkLinkConnectionType().r0;
    isFirstSide = out->r0 != 0;

    types = call_camera_readLinkConnectionType_camera_checkLinkConnectionType(records);
    out->r0 = types.first;
    out->r1 = types.second;
    out->r2 = types.cursor;

    if (ownType == CONNECTION_TYPE_A) {
        if (isFirstSide)
            return type_is(out, types.second, CONNECTION_TYPE_A)
                && (type_is(out, types.first, CONNECTION_TYPE_A) || type_is(out, types.first, CONNECTION_TYPE_B));
        return type_is(out, types.first, CONNECTION_TYPE_A)
            && (type_is(out, types.second, CONNECTION_TYPE_A) || type_is(out, types.second, CONNECTION_TYPE_B));
    }
    if (ownType == CONNECTION_TYPE_B) {
        if (isFirstSide)
            return type_is(out, types.first, CONNECTION_TYPE_A) && type_is(out, types.second, CONNECTION_TYPE_B);
        return type_is(out, types.second, CONNECTION_TYPE_A) && type_is(out, types.first, CONNECTION_TYPE_B);
    }
    return type_is(out, types.second, CONNECTION_TYPE_C) && type_is(out, types.first, CONNECTION_TYPE_C);
}

/* Run the link mode handler, then verify the two link records against our link state
 * and the connection types they report. */
static LinkCheckResult check_link_connection_type(u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    LinkCheckResult out;
    call_link_dispatchModeHandler_803EAE4_result_camera_checkLinkConnectionType handler =
        call_link_dispatchModeHandler_803EAE4_camera_checkLinkConnectionType(r3, r4, r6, r8, r9, r11, r12);
    u32 state = handler.r5;
    u32 mode = handler.r0;
    u32 linkState, record, lastRecord, mismatchBits, ownType;
    call_sub_81323B0_result_camera_checkLinkConnectionType records;

    out.r0 = handler.r0;
    out.r1 = handler.r1;
    out.r2 = handler.r2;
    out.r3 = handler.r3;
    out.r4 = handler.r4;
    out.r6 = handler.r6;
    out.r7 = handler.r7;

    if (mode == LINK_MODE_FINISH) {
        set_compare_flags(&out, mode, LINK_MODE_FINISH);
        finish_with_state_fields(&out, state);
        return out;
    }
    if (mode == LINK_MODE_SKIP) {
        set_compare_flags(&out, mode, LINK_MODE_SKIP);
        return out;
    }

    out.r4 = mode;
    set_carry_overflow(&out, false, false);
    if (!(mode & LINK_MODE_KEEP_END)) {
        call_camera_copyLinkStateToEnd_result copy = call_camera_copyLinkStateToEnd_camera_checkLinkConnectionType();

        out.r0 = copy.result;
        set_carry_overflow(&out, copy.c, copy.v);
        ST16(copy.result + 8, LD16(state + 0x26));
    }

    out.r1 = LINK_MODE_NO_CHECK;
    out.nz_value_camera_checkLinkConnectionType = mode & LINK_MODE_NO_CHECK;
    if (mode & LINK_MODE_NO_CHECK)
        return out;

    linkState = call_link_getELinkStateAddress_803E8F8_camera_checkLinkConnectionType();
    records = call_sub_81323B0_camera_checkLinkConnectionType(call_get_eLinkStateUnk38_camera_checkLinkConnectionType(), state);
    out.r0 = records.r0;
    out.r1 = NO_LINK_RECORDS;
    out.r2 = records.r2;
    out.r3 = records.r3;
    out.r4 = records.r0;
    out.r6 = linkState;
    set_compare_flags(&out, records.r0, NO_LINK_RECORDS);
    if (records.r0 == NO_LINK_RECORDS)
        return out;

    /* Check both records. mismatchBits is halved once per record, and once more
     * if the record's halfword also matches, so it reaches 0 only if both do. */
    record = records.r0;
    lastRecord = record + LINK_RECORD_SIZE;
    mismatchBits = 8;
    out.r7 = lastRecord;
    do {
        out.r0 = record;
        out.r1 = LD32(record + 4);
        out.r2 = LD32(linkState + 0x1C);
        out.r3 = mismatchBits;
        set_compare_flags(&out, out.r1, out.r2);
        if (out.r1 != out.r2)
            return out;

        mismatchBits >>= 1;
        out.r1 = LD16(record + 2);
        out.r2 = LD16(linkState + 0xA);
        if (out.r1 == out.r2)
            mismatchBits >>= 1;

        record += LINK_RECORD_SIZE;
    } while ((s32)record <= (s32)lastRecord);
    out.r0 = record;
    out.r3 = mismatchBits;

    if (mismatchBits != 0) {
        set_compare_flags(&out, mismatchBits, 1);
        if ((s32)mismatchBits > 1)
            return out;
        ST8(state + 0x10, 2);
        finish_with_state_fields(&out, state);
        return out;
    }

    ownType = LD16(state + 0x26);
    out.r1 = ownType;
    if (connection_types_match(&out, records.r0, ownType)) {
        ST8(state + 2, 0x10);
        ST8(state + 0xC, 0);
        ST8(state + 3, 0);
        out.r0 = 0;
        set_compare_flags(&out, 0, 0);
    }
    return out;
}

Next camera_checkLinkConnectionType(void) {
    LinkCheckResult out = check_link_connection_type(R3, R4, R6, R8, R9, R11, R12);
    R0 = out.r0, R1 = out.r1, R2 = out.r2, R3 = out.r3;
    R4 = out.r4, R6 = out.r6, R7 = out.r7;
    SET_FLAGS_CMP(out.cv_lhs, out.cv_rhs);
    SET_FLAGS_NZ(out.nz_value_camera_checkLinkConnectionType);
    RETURN_TO_CALLER();
}

/* ── link_dispatchSubStateHandler_812BC14 ── */
/* Call the guest handler at handler_addr (thumb bit included), as `mov lr, pc; bx r0` does.
 * The original leaves r0 = handler_addr and r1 = the sub-state byte at the call, and the
 * handler sees both. Register form: the handler reads and writes the guest registers directly. */
static void call_substate_handler(u32 handler_addr, u32 sub_state) {
    R0 = handler_addr;
    R1 = sub_state;
    GUEST_CALL_ADDR(handler_addr);
}

/* Run the sub-state handler selected by the byte at +0xC of the link state object.
 * The byte is a raw byte offset into the table at A_off_812BC28 (entries are 4 bytes apart,
 * so the byte value itself is the offset). */
static void dispatch_substate_handler(SubMenu *link_state) {
    u32 sub_state = link_state->SubStateOffset;
    u32 handler_addr = off_812BC28[sub_state / sizeof(*off_812BC28)];
    call_substate_handler(handler_addr, sub_state);
}

/* link_dispatchSubStateHandler_812BC14: 0812BC14-0812BC38 THUMB, bn6f asm33.s:18696
 *   inputs:  nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   clobbers: -
 *   preserved: - */
Next link_dispatchSubStateHandler_812BC14(void) {
    dispatch_substate_handler(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_chipLibraryMergeNewFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SetEventFlagFromImmediate_result_submenu_chipLibraryMergeNewFlags;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_submenu_chipLibraryMergeNewFlags call_SetEventFlagFromImmediate_submenu_chipLibraryMergeNewFlags(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_submenu_chipLibraryMergeNewFlags){ R3 };
}

typedef struct { u32 r3; } call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){ R3 };
}

typedef struct { u32 r0, r2; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ R0, R2 };
}

typedef struct { u32 r3; bool z, n; } call_TestEventFlag_result_submenu_chipLibraryMergeNewFlags;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_submenu_chipLibraryMergeNewFlags call_TestEventFlag_submenu_chipLibraryMergeNewFlags(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_submenu_chipLibraryMergeNewFlags){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r3; } call_ClearEventFlag_result;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result call_ClearEventFlag_submenu_chipLibraryMergeNewFlags(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result){ R1, R3 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_encryption_80070bc_result;
/* register form: generated wrapper: encryption_80070bc has no typed C interface yet */
static inline call_encryption_80070bc_result call_encryption_80070bc(void) {
    GUEST_CALL(encryption_80070bc);
    return (call_encryption_80070bc_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_803F798_result_submenu_chipLibraryMergeNewFlags;
/* register form: generated wrapper: sub_803F798 has no typed C interface yet */
static inline call_sub_803F798_result_submenu_chipLibraryMergeNewFlags call_sub_803F798_submenu_chipLibraryMergeNewFlags(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803F798);
    return (call_sub_803F798_result_submenu_chipLibraryMergeNewFlags){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* submenu_chipLibraryMergeNewFlags: 0812BC38-0812BD34 THUMB, bn6f asm33.s:18719
 *
 * Merges the "newly seen" chip flags into the library's flag block, then
 * marks the menu state. Tail-calls sub_803F798 when a chip was found.
 *
 * KNOWN GAP: when sub_803F798 runs, the flags it leaves are its own. The
 * adapter can only set flags with SET_FLAGS_CMP, so the flags on that path
 * (marked below) do not match the original yet.
 */

/* Result the adapter applies. r4..r7 are restored to their saved values, as the
 * original's pop does. The final flags are those of CMP(cmpLhs, cmpRhs). */
typedef struct {
    u32 r0;
    u32 r4, r5, r6, r7;
    u32 cmpLhs, cmpRhs;
} ChipLibraryMergeResult;

/* Address of the bit for an event flag: EventFlagsPtr + (flag >> 3). */
static u32 event_flag_bits(u32 flag) {
    return eToolkit.EventFlagsPtr + (flag >> 3);
}

/* TestEventFlag leaves Z clear when the flag is set. */
static bool event_flag_is_set(u32 flag) {
    return !call_TestEventFlag_submenu_chipLibraryMergeNewFlags(flag).z;
}

/* True if some chip 0..0x1FF has ChipData[9] bit 6 set, EVENT_2020 set,
 * and both EVENT_1E20 and 0x2220 clear. */
static bool find_new_chip(void) {
    for (u32 chipIdx = 0; chipIdx < 0x200; chipIdx++) {
        u32 chip = call_getChip8021DA8(chipIdx).r0;
        if ((LD8(chip + 9) & 0x40) == 0)
            continue;
        if (!event_flag_is_set(EVENT_2020 + chipIdx))
            continue;
        if (event_flag_is_set(EVENT_1E20 + chipIdx))
            continue;
        if (event_flag_is_set(0x2220 + chipIdx))
            continue;
        return true;
    }
    return false;
}

/* Clears EVENT_2020 for every chip 0..0x1FF that lacks the ChipData[9] bit 6. */
static void clear_unmarked_chip_flags(void) {
    for (u32 chipIdx = 0; chipIdx < 0x200; chipIdx++) {
        u32 chip = call_getChip8021DA8(chipIdx).r0;
        if ((LD8(chip + 9) & 0x40) == 0)
            call_ClearEventFlag_submenu_chipLibraryMergeNewFlags(EVENT_2020 + chipIdx);
    }
}

static ChipLibraryMergeResult merge_new_flags(SubMenu *entry, u32 savedR4, u32 savedR6, u32 savedR7,
                                              u32 r8, u32 r9, u32 r11, u32 r12) {
    ChipLibraryMergeResult out;
    out.r4 = savedR4;
    out.r5 = (u32)(uintptr_t)entry;
    out.r6 = savedR6;
    out.r7 = savedR7;

    /* Already finished: mark the entry and return. The last flag-setting
     * instruction is MOV 0x96 after CMP 0xF,0xF, which gives N=0 Z=0 C=1 V=0. */
    if (entry->TextParam == 0xF) {
        entry->SubStateOffset = 8;
        entry->PieceXOrCount = 0x96;
        out.r0 = 0x96;
        out.cmpLhs = 1;
        out.cmpRhs = 0;
        return out;
    }

    /* OR the EVENT_2020 block (0x40 bytes) into the 0x2220 block. */
    u32 srcBits = event_flag_bits(EVENT_2020);
    u32 dstBits = event_flag_bits(0x2220);
    for (u32 off = 0; off < 0x40; off += 4)
        ST32(dstBits + off, LD32(dstBits + off) | LD32(srcBits + off));

    /* Set EVENT_2020, then copy the merged block to the library buffer. */
    call_SetEventFlagFromImmediate_submenu_chipLibraryMergeNewFlags(0x20, 0x20);
    call_CopyByEightWords(A_unk_2033C00, event_flag_bits(EVENT_2020), 0x40);

    /* State 0x12 if a new chip was found, else 0x11 (the scan ran to the end). */
    u32 state = find_new_chip() ? 0x12 : 0x11;

    entry->SubStateOffset = 8;
    entry->TextParam = state;
    entry->PieceXOrCount = 0x96;

    clear_unmarked_chip_flags();

    /* The callee leaves r5 as it finds it, so later accesses use its r5. */
    call_encryption_80070bc_result enc = call_encryption_80070bc();
    u32 after = LD8(enc.r5 + 0x10);

    /* Nothing to report: the final flags are those of CMP after, 0x11. */
    if (after == 0x11) {
        out.r0 = after;
        out.cmpLhs = after;
        out.cmpRhs = 0x11;
        return out;
    }

    /* Tail call. The callee's r0 is returned, and its flags are the KNOWN GAP. */
    call_sub_803F798_result_submenu_chipLibraryMergeNewFlags sub = call_sub_803F798_submenu_chipLibraryMergeNewFlags(enc.r1, enc.r2, enc.r3, enc.r4, enc.r5,
                                                    enc.r6, enc.r7, r8, r9, r11, r12);
    out.r0 = sub.r0;
    out.cmpLhs = after; /* KNOWN GAP: flags here should be sub_803F798's, not CMP after,0x11 */
    out.cmpRhs = 0x11;
    return out;
}

/* submenu_chipLibraryMergeNewFlags: inputs r5 r8 r9 r10 r11 r12 lr; r10 is always A_eToolkit. */
Next submenu_chipLibraryMergeNewFlags(void) {
    ChipLibraryMergeResult m = merge_new_flags(G(SubMenu, R5), R4, R6, R7, R8, R9, R11, R12);
    R0 = m.r0;
    R4 = m.r4;
    R5 = m.r5;
    R6 = m.r6;
    R7 = m.r7;
    SET_FLAGS_CMP(m.cmpLhs, m.cmpRhs);
    RETURN_TO_CALLER();
}

/* ── object_runStateScriptOnTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_object_runStateScriptOnTimer;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_runStateScriptOnTimer call_PlaySoundEffect_object_runStateScriptOnTimer(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_runStateScriptOnTimer){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4; Rec_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_runStateScriptOnTimer_r5 *r5; u32 r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_runStateScriptOnTimer;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_runStateScriptOnTimer call_chatbox_runScript_803FD9C_on_eTextScript201BA20_object_runStateScriptOnTimer(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_runStateScriptOnTimer){ R1, R2, R3, R4, G(Rec_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_runStateScriptOnTimer_r5, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Script-timer object state: counts down the object's timer. When it runs out,
 * plays a sound (for most kinds), starts a chatbox script, and moves the
 * object to state 0x0C. */

#define SCRIPT_TIMER_OFFSET  0x28  /* halfword countdown in the object */
#define OBJECT_KIND_OFFSET   0x10  /* byte: object kind */
#define OBJECT_STATE_OFFSET  0x0C  /* byte: state written after the script starts */

/* Object kinds that always use a fixed script. */
#define KIND_FIXED_SCRIPT_A  0x11
#define KIND_FIXED_SCRIPT_B  0x0F

#define SCRIPT_ID_A          0x34
#define SCRIPT_ID_B          0x2C
#define SCRIPT_ID_DEFAULT    0x33
#define STATE_AFTER_SCRIPT   0x0C

/* What the adapter needs: the value for r0, and the two operands of the
 * compare that sets the N, Z, C and V flags. */
typedef struct {
    u32 r0;
    u32 flag_a;
    u32 flag_b;
} timer_result;

/* Flags after the script call. The original's last flag-setting instruction
 * is `mov r0, #0xC` (N=0, Z=0), so only C and V come from the chatbox call.
 * Compare operands are chosen to give N=0, Z=0 with those C and V values.
 * Caveat: C=0, V=1 cannot be produced with N=0 by a compare, so that case
 * falls back to C=1, V=1 and does not match the original. */
static timer_result expired_result(bool carry, bool overflow) {
    timer_result t = { STATE_AFTER_SCRIPT, 0, 0 };
    if (!overflow) {
        if (carry) {
            t.flag_a = 1; t.flag_b = 0;             /* C=1, V=0 */
        } else {
            t.flag_a = 1; t.flag_b = 0x80000002u;  /* C=0, V=0 */
        }
    } else {
        t.flag_a = 0x80000000u; t.flag_b = 1;      /* V=1, C=1 (see caveat) */
    }
    return t;
}

static timer_result run_script_on_timer(SubMenu *obj, u32 r2, u32 r4) {
    u32 old_timer = obj->PieceXOrCount;
    u32 new_timer = old_timer - 1;
    obj->PieceXOrCount = new_timer;

    /* Timer still running: r0 is the new value and the flags are those of
     * SUBS old_timer - 1, i.e. CMP old_timer, 1. */
    if (new_timer != 0) {
        timer_result still_running = { new_timer, old_timer, 1 };
        return still_running;
    }

    /* Timer expired: pick the script, playing a sound first for most kinds. */
    u32 kind = obj->TextParam;
    u32 script_id;
    if (kind == KIND_FIXED_SCRIPT_A) {
        script_id = SCRIPT_ID_A;
    } else if (kind == KIND_FIXED_SCRIPT_B) {
        script_id = SCRIPT_ID_B;
    } else {
        call_PlaySoundEffect_result_object_runStateScriptOnTimer snd = call_PlaySoundEffect_object_runStateScriptOnTimer(SOUND_UNK_73, r2);
        r4 = snd.r4;
        obj = G(SubMenu, snd.r5);
        script_id = SCRIPT_ID_DEFAULT;
    }

    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_runStateScriptOnTimer chat =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_object_runStateScriptOnTimer(script_id, r4, (u32)(uintptr_t)obj);
    chat.r5->unk_0C = STATE_AFTER_SCRIPT;

    return expired_result(chat.c, chat.v);
}

Next object_runStateScriptOnTimer(void) {
    timer_result t = run_script_on_timer(G(SubMenu, R5), R2, R4);
    R0 = t.r0;
    SET_FLAGS_CMP(t.flag_a, t.flag_b);
    RETURN_TO_CALLER();
}

/* ── sub_812BD60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_sub_812BD60;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_sub_812BD60 call_IsButtonPressed_sub_812BD60(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_sub_812BD60){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_sub_812BD60;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_812BD60 call_SetScreenFade_sub_812BD60(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_812BD60){ R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_sub_812BD60;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_sub_812BD60 call_eStruct200BC30_getJumpOffset00_sub_812BD60(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_sub_812BD60){ R0, R1 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result_sub_812BD60;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result_sub_812BD60 call_rfu_REQ_stopMode_sub_812BD60(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result_sub_812BD60){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_rfu_waitREQComplete_result_sub_812BD60;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_sub_812BD60 call_rfu_waitREQComplete_sub_812BD60(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_sub_812BD60){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_8132614_result_sub_812BD60;
/* register form: generated wrapper: sub_8132614 has no typed C interface yet */
static inline call_sub_8132614_result_sub_812BD60 call_sub_8132614_sub_812BD60(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8132614);
    return (call_sub_8132614_result_sub_812BD60){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_812BD60 helpers. Phase bytes live at battle object +2 (phase) and +3 (sub-phase). */

/* Store the phase, clear the sub-phase, and fade the screen out. */
static void enter_phase(SubMenu *battle_obj, u8 phase) {
    battle_obj->JumpOffset02 = phase;
    battle_obj->JumpOffset03 = 0;
    call_SetScreenFade_sub_812BD60(0xC, 0x10);
}

/* Stop RFU mode and wait for the request to complete. The r6..r12 values are
 * the RFU command arguments the caller passed in; they are forwarded unchanged. */
static void stop_rfu_link(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_rfu_REQ_stopMode_sub_812BD60(r6, r7, r8, r9, r11, r12);
    call_rfu_waitREQComplete_sub_812BD60();
}

/* register form: only the "no link to stop" exit ends on this function's own cmp r0,#0
 * (r0 = 0); every other exit keeps the last callee's flags, so the branch-free adapter
 * cannot set them. */
static void set_flags_no_link(void) {
    SET_FLAGS_CMP(0, 0);
}

/* Battle object update for the RFU link: if A or B is held, advance the link
 * shutdown according to the object's phase byte. */
static void battle_link_check(SubMenu *battle_obj, u32 r6, u32 r7, u32 r8, u32 r9,
                              u32 r11, u32 r12) {
    if (call_IsButtonPressed_sub_812BD60(JOYPAD_B | JOYPAD_A).z)
        return;                                   /* neither button held */

    u8 phase = battle_obj->TextParam;
    if (phase == 0x11 || phase == 0x0F) {
        if (call_eStruct200BC30_getJumpOffset00_sub_812BD60().r0 == 0) {
            call_sub_8132614_sub_812BD60((u32)(uintptr_t)battle_obj);
            return;
        }
        enter_phase(battle_obj, 0x18);
        stop_rfu_link(r6, r7, r8, r9, r11, r12);
        return;
    }

    enter_phase(battle_obj, 0x14);
    if (call_eStruct200BC30_getJumpOffset00_sub_812BD60().r0 == 0) {
        set_flags_no_link();
        return;
    }
    stop_rfu_link(r6, r7, r8, r9, r11, r12);
}

/* sub_812BD60: battle object update, r5 = battle object.
 * Flags: left as the last callee set them, except on the exit where the jump
 * offset is 0 after entering phase 0x14, which leaves the flags of cmp r0,#0. */
Next sub_812BD60(void) {
    battle_link_check(G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchSubStateHandler_812BDC0 ── */
/* Byte at this offset in the r5 work struct: the current sub-state, stored as a
 * byte offset into the handler table (0, 4, 8, 12). */
#define SUB_STATE_OFFSET 0xC

/* Run a sub-state handler. The handler also receives its own address in r0 and
 * the table offset in r1, and whatever it leaves in the registers and flags is
 * passed on to our caller. */
static void call_sub_state_handler(u32 handler, u32 subStateOffset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = subStateOffset;
    GUEST_CALL_ADDR(handler);
}

/* Dispatch on the sub-state through the table at off_812BDD4:
 *   0: sub_812AC14
 *   4: e_checkCountersSetFlags
 *   8: object_waitTimerThenChatboxScript
 *  12: rfu_menuHandleCancelBtn */
static void dispatch_sub_state(SubMenu *work) {
    u32 subStateOffset = work->SubStateOffset;
    u32 handler = off_812BDD4[subStateOffset / sizeof(*off_812BDD4)];

    call_sub_state_handler(handler, subStateOffset);
}

Next battle_dispatchSubStateHandler_812BDC0(void) {
    dispatch_sub_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── e_checkCountersSetFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline u32 call_SetEventFlag_e_checkCountersSetFlags(u32 flag) {
    return story_flag_set(flag).mask;
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_803F798_result;
/* register form: generated wrapper: sub_803F798 has no typed C interface yet */
static inline call_sub_803F798_result call_sub_803F798(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803F798);
    return (call_sub_803F798_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* e_checkCountersSetFlags (0812BDE4-0812BEEC, bn6f).
 * Walks the 20 halfword counters at A_unk_2033C00 against their saved copies at
 * A_unk_20018C0. Where the live value is lower than the saved one, the saved copy
 * is overwritten and the counter's two event flags are raised (when the first
 * flag id is nonzero). The object at r5 then gets a state byte (0x12 if any flag
 * was raised, else 0x11), a field of 8, and a 0x96 delay. sub_803F798 runs only
 * if the state is not 0x11. The saved r4, r6 and r7 are restored on return.
 */

#define COUNTER_COUNT_BYTES     0x28   /* 20 halfword counters, stepped by 2 */
#define COUNTER_STATE_STABLE    0x11   /* no flag was raised */
#define COUNTER_STATE_UPDATED   0x12   /* at least one flag was raised */
#define OBJ_STATE_OFFSET        0x10
#define OBJ_FIELD_C_OFFSET      0x0C
#define OBJ_FIELD_C_VALUE       8
#define OBJ_DELAY_OFFSET        0x28
#define OBJ_DELAY_FRAMES        0x96

typedef struct {
    u32 status;   /* state byte written to the object; also the NZCV compare operand */
    u32 r0;       /* the state, or sub_803F798's r0 when it ran */
    u32 r1;       /* loop leftover, or sub_803F798's r1 */
    u32 r2;       /* loop leftover, or sub_803F798's r2 */
    u32 r3;       /* loop end value, or sub_803F798's r3 */
    u32 r4;       /* entry value, restored */
    u32 r5;       /* the object, restored */
    u32 r6;       /* entry value, restored */
    u32 r7;       /* entry value, restored */
} CounterCheckResult;

static CounterCheckResult check_counters_set_flags(SubMenu *obj, u32 r2_in,
                                                   u32 entry_r4, u32 entry_r6, u32 entry_r7,
                                                   u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 live_table = A_unk_2033C00;
    u32 saved_table = A_unk_20018C0;
    u32 r1_val = 0;          /* register leftovers the callee sees */
    u32 r2_val = r2_in;
    u32 flag_set = 0;

    for (u32 off = 0; off < COUNTER_COUNT_BYTES; off += 2) {
        u32 live = LD16(live_table + off);
        u32 saved = LD16(saved_table + off);
        r1_val = saved;
        if (saved <= live)
            continue;

        /* The counter dropped: remember the new value and raise its flags. */
        ST16(saved_table + off, live);
        u32 flag_a = LD32(A_off_812BE48 + off * 2);
        u32 flag_b = LD32(A_byte_812BE9C + off * 2);
        r1_val = flag_a;
        r2_val = flag_b;
        if (flag_a != 0) {
            call_SetEventFlag_e_checkCountersSetFlags(flag_a);
            r1_val = call_SetEventFlag_e_checkCountersSetFlags(flag_b);
            flag_set = 1;
        }
    }

    u32 status = flag_set ? COUNTER_STATE_UPDATED : COUNTER_STATE_STABLE;
    obj->TextParam = status;
    obj->SubStateOffset = OBJ_FIELD_C_VALUE;
    obj->PieceXOrCount = OBJ_DELAY_FRAMES;

    CounterCheckResult res = {
        .status = status,
        .r0 = status,
        .r1 = r1_val,
        .r2 = r2_val,
        .r3 = COUNTER_COUNT_BYTES,
        .r4 = entry_r4,
        .r5 = (uintptr_t)obj,
        .r6 = entry_r6,
        .r7 = entry_r7,
    };

    if (status != COUNTER_STATE_STABLE) {
        call_sub_803F798_result callee = call_sub_803F798(
            r1_val, r2_val, COUNTER_COUNT_BYTES, live_table, (uintptr_t)obj,
            saved_table, flag_set, r8, r9, r11, r12);
        res.r0 = callee.r0;
        res.r1 = callee.r1;
        res.r2 = callee.r2;
        res.r3 = callee.r3;
    }
    return res;
}

/* Entry: r5 = object, r2/r8/r9/r11/r12 pass through to sub_803F798,
 * r4/r6/r7 are restored because the wrappers overwrite them.
 * The statements are comma-chained to stay within the adapter's statement budget. */
Next e_checkCountersSetFlags(void) {
    CounterCheckResult res = check_counters_set_flags(G(SubMenu, R5), R2, R4, R6, R7, R8, R9, R11, R12);
    R0 = res.r0, R1 = res.r1, R2 = res.r2, R3 = res.r3;
    R4 = res.r4, R5 = res.r5, R6 = res.r6, R7 = res.r7;
    /* Known gap: the flags are only reproduced on the path with no sub_803F798
     * call (status 0x11, which compares equal). On the call path the original
     * leaves sub_803F798's flags, and SET_FLAGS_CMP cannot produce every NZCV
     * combination. */
    SET_FLAGS_CMP(res.status, COUNTER_STATE_STABLE);
    RETURN_TO_CALLER();
}

/* ── object_waitTimerThenChatboxScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_object_waitTimerThenChatboxScript;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_waitTimerThenChatboxScript call_PlaySoundEffect_object_waitTimerThenChatboxScript(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_waitTimerThenChatboxScript){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_waitTimerThenChatboxScript;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_waitTimerThenChatboxScript call_chatbox_runScript_803FD9C_on_eTextScript201BA20_object_waitTimerThenChatboxScript(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_waitTimerThenChatboxScript){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_waitTimerThenChatboxScript: 0812BEEC-0812BF10 THUMB, bn6f asm33.s:19029 */

/* Operands for SET_FLAGS_CMP: CMP a, b leaves C and V as wanted. */
typedef struct {
    u32 a;
    u32 b;
} CmpOperands_object_waitTimerThenChatboxScript;

/* New r0, plus the CMP operands that set C and V (N and Z follow from r0). */
typedef struct {
    u32 r0;
    CmpOperands_object_waitTimerThenChatboxScript flags;
} WaitTimerResult;

/* Pick operands a, b so that CMP a, b gives C = c and V = v. */
static CmpOperands_object_waitTimerThenChatboxScript cmp_operands_for_cv(bool c, bool v) {
    CmpOperands_object_waitTimerThenChatboxScript ops;
    if (v) {
        if (c) { ops.a = 0x80000000u; ops.b = 1; }          /* C=1 V=1 */
        else   { ops.a = 0x7FFFFFFFu; ops.b = 0x80000000u; } /* C=0 V=1 */
    } else {
        if (c) { ops.a = 1; ops.b = 0; }                    /* C=1 V=0 */
        else   { ops.a = 0; ops.b = 1; }                    /* C=0 V=0 */
    }
    return ops;
}

static WaitTimerResult wait_timer_then_chatbox_script(u32 r2, u32 r4, SubMenu *r5) {
    WaitTimerResult res;
    u32 timer = r5->PieceXOrCount;
    u32 new_timer = timer - 1;
    r5->PieceXOrCount = new_timer;

    if (new_timer != 0) {
        /* Still counting down. Flags are those of CMP timer, 1. */
        res.r0 = new_timer;
        res.flags.a = timer;
        res.flags.b = 1;
        return res;
    }

    /* Timer ran out: start the chatbox script. Type 0x11 skips the sound. */
    u32 script_id = 0x37;
    if (r5->TextParam != 0x11) {
        call_PlaySoundEffect_result_object_waitTimerThenChatboxScript snd = call_PlaySoundEffect_object_waitTimerThenChatboxScript(SOUND_UNK_73, r2);
        r4 = snd.r4;
        r5 = G(SubMenu, snd.r5);
        script_id = 0x36;
    }

    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_object_waitTimerThenChatboxScript chat =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_object_waitTimerThenChatboxScript(script_id, r4, (u32)(uintptr_t)r5);
    r5 = G(SubMenu, chat.r5);

    /* Mark the object as finished. */
    r5->SubStateOffset = 0xC;

    res.r0 = 0xC;
    res.flags = cmp_operands_for_cv(chat.c, chat.v);
    return res;
}

/* Thin adapter: r0 = new value, C/V from the chatbox call (or the timer compare),
 * N/Z from r0. Callees have already left their registers in place. */
Next object_waitTimerThenChatboxScript(void) {
    WaitTimerResult res = wait_timer_then_chatbox_script(R2, R4, G(SubMenu, R5));
    R0 = res.r0;
    SET_FLAGS_CMP(res.flags.a, res.flags.b);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_menuHandleCancelBtn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_rfu_menuHandleCancelBtn;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_rfu_menuHandleCancelBtn call_IsButtonPressed_rfu_menuHandleCancelBtn(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_rfu_menuHandleCancelBtn){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_rfu_menuHandleCancelBtn;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_rfu_menuHandleCancelBtn call_SetScreenFade_rfu_menuHandleCancelBtn(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_rfu_menuHandleCancelBtn){ R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_rfu_menuHandleCancelBtn;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_rfu_menuHandleCancelBtn call_eStruct200BC30_getJumpOffset00_rfu_menuHandleCancelBtn(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_rfu_menuHandleCancelBtn){ R0, R1 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result_rfu_menuHandleCancelBtn;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result_rfu_menuHandleCancelBtn call_rfu_REQ_stopMode_rfu_menuHandleCancelBtn(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result_rfu_menuHandleCancelBtn){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_rfu_waitREQComplete_result_rfu_menuHandleCancelBtn;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_rfu_menuHandleCancelBtn call_rfu_waitREQComplete_rfu_menuHandleCancelBtn(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_rfu_menuHandleCancelBtn){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_8132614_result_rfu_menuHandleCancelBtn;
/* register form: generated wrapper: sub_8132614 has no typed C interface yet */
static inline call_sub_8132614_result_rfu_menuHandleCancelBtn call_sub_8132614_rfu_menuHandleCancelBtn(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8132614);
    return (call_sub_8132614_result_rfu_menuHandleCancelBtn){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_menuHandleCancelBtn: 0812BF10-0812BF6C, bn6f.
 * Handles a B/A press in the RFU menu. Flags are those of the last callee or of
 * the jump-offset compare, and the remaining registers are left as the last
 * callee left them, as in the original (push/pop omitted). */

/* Menu state byte (+0x10) that marks the cancel-confirm prompt. */
#define RFU_CANCEL_STATE_PROMPT 0x11

/* Next-state values written to +2 for the two cancel paths. */
#define RFU_NEXT_STATE_CANCEL_A 0x14
#define RFU_NEXT_STATE_CANCEL_B 0x18

/* SetScreenFade arguments used when leaving the menu on cancel. */
#define CANCEL_FADE_KIND  0x0C
#define CANCEL_FADE_LEVEL 0x10

/* register form: the original's `cmp r0, #0` flags reach the caller on the early
 * return only, so they must be set mid-function rather than in the adapter. */
static void leave_jump_offset_flags(u32 jumpOffset) {
    SET_FLAGS_CMP(jumpOffset, 0);
}

/* Store the next state, clear the sub-state byte (+3), and start the fade. */
static void start_cancel_fade(SubMenu *obj, u32 nextState) {
    obj->JumpOffset02 = nextState;
    obj->JumpOffset03 = 0;
    call_SetScreenFade_rfu_menuHandleCancelBtn(CANCEL_FADE_KIND, CANCEL_FADE_LEVEL);
}

/* Stop the RFU session and wait for the request to finish. */
static void stop_rfu_session(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_rfu_REQ_stopMode_rfu_menuHandleCancelBtn(r6, r7, r8, r9, r11, r12);
    call_rfu_waitREQComplete_rfu_menuHandleCancelBtn();
}

static void handle_cancel_button(SubMenu *obj, u32 r6, u32 r7, u32 r8, u32 r9,
                                 u32 r11, u32 r12) {
    /* Nothing to do unless B or A is pressed (Z set means not pressed). */
    if (call_IsButtonPressed_rfu_menuHandleCancelBtn(JOYPAD_B | JOYPAD_A).z)
        return;

    if (obj->TextParam != RFU_CANCEL_STATE_PROMPT) {
        start_cancel_fade(obj, RFU_NEXT_STATE_CANCEL_A);
        u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_rfu_menuHandleCancelBtn().r0;
        leave_jump_offset_flags(jumpOffset);
        if (jumpOffset == 0)
            return;
        stop_rfu_session(r6, r7, r8, r9, r11, r12);
        return;
    }

    /* Prompt state: if the jump offset is zero, run the alternate handler. */
    u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_rfu_menuHandleCancelBtn().r0;
    leave_jump_offset_flags(jumpOffset);
    if (jumpOffset == 0) {
        call_sub_8132614_rfu_menuHandleCancelBtn((u32)(uintptr_t)obj);
        return;
    }
    start_cancel_fade(obj, RFU_NEXT_STATE_CANCEL_B);
    stop_rfu_session(r6, r7, r8, r9, r11, r12);
}

/* Thin entry point: the typed handler does the work and leaves the flags. */
Next rfu_menuHandleCancelBtn(void) {
    handle_cancel_button(G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_812BF6C ── */
/* sub_812BF6C: dispatches to one of the handlers in the table at A_off_812BF80.
 * The table index is the byte at state+3. Returns nothing; the handler's results stay in the registers. */

/* Calls the guest routine at `handler` with R0 = handler and R1 = table, as the original's
 * `mov lr, pc; bx r0` does with r1 still pointing at the table. */
static void call_event_handler(u32 handler, u32 table) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Looks up the handler for the byte at state+3 and calls it. */
static void run_event_handler(SubMenu *state) {
    u32 table = A_off_812BF80;
    u32 index = state->JumpOffset03;
    u32 handler = LD32(table + index);
    call_event_handler(handler, table);
}

/* sub_812BF6C: inputs r5 (state pointer); the original's push {lr} / pop {pc} is RETURN_TO_CALLER. */
Next sub_812BF6C(void) {
    run_event_handler(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── ow_eventStepChatboxCleanup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_ow_eventStepChatboxCleanup;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_ow_eventStepChatboxCleanup call_IsScreenFadeActive_ow_eventStepChatboxCleanup(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_ow_eventStepChatboxCleanup){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_ow_eventStepChatboxCleanup(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

typedef struct { u32 r2, r5; } call_chatbox_8040818_result_ow_eventStepChatboxCleanup;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_ow_eventStepChatboxCleanup call_chatbox_8040818_ow_eventStepChatboxCleanup(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_ow_eventStepChatboxCleanup){ R2, R5 };
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result_ow_eventStepChatboxCleanup;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_ow_eventStepChatboxCleanup call_SetEventFlagFromImmediate_ow_eventStepChatboxCleanup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_ow_eventStepChatboxCleanup){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_eventStepChatboxCleanup: 0812BF88-0812BFAC THUMB
 * Once the screen fade is no longer active, clears the chatbox buffer, resets
 * the chatbox, sets EVENT_1711 and stores 4 into byte 3 of the object in r5.
 * While a fade is still running it does nothing. */

typedef struct {
    u32 r0;        /* value of r0 after the step */
    u32 nz_value_ow_eventStepChatboxCleanup;  /* value whose N/Z flags match the original's last flag-setting op */
} ChatboxCleanupResult;

static ChatboxCleanupResult chatbox_cleanup_step(void) {
    ChatboxCleanupResult res;
    call_IsScreenFadeActive_result_ow_eventStepChatboxCleanup fade = call_IsScreenFadeActive_ow_eventStepChatboxCleanup();

    /* Still fading (Z set): leave everything as the fade check left it. */
    if (fade.z) {
        res.r0 = fade.r0;
        res.nz_value_ow_eventStepChatboxCleanup = 0;  /* Z set; N assumed clear (fade's N is not reproducible here) */
        return res;
    }

    /* Clear the chatbox buffer (8 words of 0x80 bytes) and reset the chatbox. */
    call_ZeroFillByEightWords_ow_eventStepChatboxCleanup(A_unk_2037780, 0x80);
    call_chatbox_8040818_result_ow_eventStepChatboxCleanup chatbox = call_chatbox_8040818_ow_eventStepChatboxCleanup();

    /* Mark EVENT_1711 as set. */
    call_SetEventFlagFromImmediate_ow_eventStepChatboxCleanup(0x17, 0x11);

    /* Store 4 at [r5 + 3] (r5 as left by chatbox_8040818), then return it as r0. */
    ST8(chatbox.r5 + 3, 4);
    res.r0 = 4;
    res.nz_value_ow_eventStepChatboxCleanup = 4;  /* MOVS #4 sets N and Z from 4 */
    return res;
}

/* ow_eventStepChatboxCleanup(r5, r10, lr) -> r0, flags */
Next ow_eventStepChatboxCleanup(void) {
    ChatboxCleanupResult res = chatbox_cleanup_step();
    R0 = res.r0;
    SET_FLAGS_NZ(res.nz_value_ow_eventStepChatboxCleanup);
    RETURN_TO_CALLER();
}

/* ── ow_eventInitSceneOnMenuDone_812BFAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r7, r8, r9, r10, r11, r12; bool c, v; } call_HandleLibraryMenu8124B3C_result;
/* register form: generated wrapper: HandleLibraryMenu8124B3C has no typed C interface yet */
static inline call_HandleLibraryMenu8124B3C_result call_HandleLibraryMenu8124B3C(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(HandleLibraryMenu8124B3C);
    return (call_HandleLibraryMenu8124B3C_result){ R0, R1, R2, R3, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_initScene_8129248_result;
/* register form: generated wrapper: battle_initScene_8129248 has no typed C interface yet */
static inline call_battle_initScene_8129248_result call_battle_initScene_8129248(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_initScene_8129248);
    return (call_battle_initScene_8129248_result){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_loadEntityJumpOffset00Gfx_812B530_result_ow_eventInitSceneOnMenuDone_812BFAC;
/* register form: generated wrapper: loadEntityJumpOffset00Gfx_812B530 has no typed C interface yet */
static inline call_loadEntityJumpOffset00Gfx_812B530_result_ow_eventInitSceneOnMenuDone_812BFAC call_loadEntityJumpOffset00Gfx_812B530_ow_eventInitSceneOnMenuDone_812BFAC(u32 r5) {
    R5 = r5;
    GUEST_CALL(loadEntityJumpOffset00Gfx_812B530);
    return (call_loadEntityJumpOffset00Gfx_812B530_result_ow_eventInitSceneOnMenuDone_812BFAC){ R2, R4, R5, R6, R7 };
}

SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);
/* generated wrapper: sub_8132614 calls its typed function update_menu_sub_state directly (C values, no guest registers) */
static inline u32 call_sub_8132614_ow_eventInitSceneOnMenuDone_812BFAC(BattleObject *r5) {
    return update_menu_sub_state((u32)(uintptr_t)r5, r5).objectAddr;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_ow_eventInitSceneOnMenuDone_812BFAC(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void screens3_load_background_tiles(void);
/* generated wrapper: screens3_loadBackgroundTiles calls its typed function screens3_load_background_tiles directly (C values, no guest registers) */
static inline void call_screens3_loadBackgroundTiles_ow_eventInitSceneOnMenuDone_812BFAC(void) {
    screens3_load_background_tiles();
}

u32 spawn_emotion_records(u32 record);
typedef struct { bool z; bool n; } call_battle_spawnEStructRecordsFromTable_80465A0_result_ow_eventInitSceneOnMenuDone_812BFAC;
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_ow_eventInitSceneOnMenuDone_812BFAC call_battle_spawnEStructRecordsFromTable_80465A0_ow_eventInitSceneOnMenuDone_812BFAC(u32 record) {
    spawn_emotion_records(record);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_ow_eventInitSceneOnMenuDone_812BFAC){ true, false };
}

/* Size in bytes of the block at unk_20251A0 that is cleared before the scene reloads. */
enum { SCENE_RELOAD_BLOCK_SIZE = 0x10 };

/* Returns a value whose N/Z flags match the given N and Z flags. */
static u32 nz_value(bool n, bool z) {
    if (n)
        return 0x80000000u;
    return z ? 0 : 1;
}

/* Run the library menu; once it reports it is done, rebuild the overworld scene
 * (scene init, entity graphics, background tiles and map effect records).
 * scene is the caller's r5 state block. Returns the value that gives the final N/Z flags.
 * C and V, and the scratch registers, are left as the last callee set them. */
static u32 init_scene_when_menu_done(u32 r2, u32 scene) {
    if (call_HandleLibraryMenu8124B3C(r2, A_unk_2037780).r0 == 0)
        return 0;                               /* menu still open */

    /* Each scene setup routine hands the state pointer on to the next in r5. */
    u32 state = call_battle_initScene_8129248(scene).r5;
    state = call_loadEntityJumpOffset00Gfx_812B530_ow_eventInitSceneOnMenuDone_812BFAC(state).r5;
    state = call_sub_8132614_ow_eventInitSceneOnMenuDone_812BFAC(G(BattleObject, state));

    ST8(state + 3, 0x10);
    ST8(state + 0x1E, 0);
    call_ZeroFillByWord_ow_eventInitSceneOnMenuDone_812BFAC(A_unk_20251A0, SCENE_RELOAD_BLOCK_SIZE);
    call_screens3_loadBackgroundTiles_ow_eventInitSceneOnMenuDone_812BFAC();

    call_battle_spawnEStructRecordsFromTable_80465A0_result_ow_eventInitSceneOnMenuDone_812BFAC spawned =
        call_battle_spawnEStructRecordsFromTable_80465A0_ow_eventInitSceneOnMenuDone_812BFAC(A_byte_8129150);
    return nz_value(spawned.n, spawned.z);
}

/* ow_eventInitSceneOnMenuDone_812BFAC(r2, r5 = scene state); r4-r7 are preserved */
Next ow_eventInitSceneOnMenuDone_812BFAC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    /* The original's first register move (adds r7, r5, #0) clears C and V,
     * which survive if the menu handler does not change them. */
    SET_FLAGS_ADD(R5, 0);
    u32 flags = init_scene_when_menu_done(R2, R5);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_NZ(flags);
    RETURN_TO_CALLER();
}

/* ── sub_812BFF4 ── */
/* sub_812BFF4: dispatches on the byte at [r5+3] into the handler table at
 * A_off_812C008. The handler's result is left in the registers as the callee
 * returns them. The original pushes LR on entry and pops it on exit, so the
 * adapter restores the caller's LR after the handler returns. */

/* Calls the Thumb handler at a table-supplied code address. */
static void call_chat_handler(u32 handler_entry) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler_entry);
}

/* Looks up the handler selected by the byte at state+3 and runs it. The index
 * is a byte offset into the table, as the original's ldr r0, [r1, r0] uses it. */
static void run_selected_chat_handler(Rec_run_selected_chat_handler_state *state) {
    u32 table_offset = state->unk_03;
    u32 handler_entry = off_812C008[table_offset / sizeof(*off_812C008)];
    call_chat_handler(handler_entry);
}

/* r5 = chat state pointer; returns to the caller with LR unchanged. */
Next sub_812BFF4(void) {
    u32 return_lr = LR;
    run_selected_chat_handler(G(Rec_run_selected_chat_handler_state, R5));
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── e_waitFadeThenCloseChat ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_e_waitFadeThenCloseChat;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_e_waitFadeThenCloseChat call_IsScreenFadeActive_e_waitFadeThenCloseChat(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_e_waitFadeThenCloseChat){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_e_waitFadeThenCloseChat(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_e_waitFadeThenCloseChat(void) {
    hide_chatbox_visible(&eToolkit);
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate_e_waitFadeThenCloseChat(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Once the fade finishes, clear the chat buffer and advance to state 4. */
static void wait_fade_then_close_chat(Rec_wait_fade_then_close_chat_state *state) {
    if (call_IsScreenFadeActive_e_waitFadeThenCloseChat().z)
        return;

    call_ZeroFillByEightWords_e_waitFadeThenCloseChat(A_unk_2037780, 0x80);
    call_chatbox_8040818_e_waitFadeThenCloseChat();
    call_SetEventFlagFromImmediate_e_waitFadeThenCloseChat(EVENT_1710 >> 8, EVENT_1710 & 0xFF);
    state->unk_03 = 4;
}

Next e_waitFadeThenCloseChat(void) {
    wait_fade_then_close_chat(G(Rec_wait_fade_then_close_chat_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_customScreen_initScene_812C034 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_runStateHandler_result;
/* register form: generated wrapper: battle_runStateHandler has no typed C interface yet */
static inline call_battle_runStateHandler_result call_battle_runStateHandler(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runStateHandler);
    return (call_battle_runStateHandler_result){ R0, R1, R2, R3, R4, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_initScene_8129248_result_battle_customScreen_initScene_812C034;
/* register form: generated wrapper: battle_initScene_8129248 has no typed C interface yet */
static inline call_battle_initScene_8129248_result_battle_customScreen_initScene_812C034 call_battle_initScene_8129248_battle_customScreen_initScene_812C034(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_initScene_8129248);
    return (call_battle_initScene_8129248_result_battle_customScreen_initScene_812C034){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_loadEntityJumpOffset00Gfx_812B530_result_battle_customScreen_initScene_812C034;
/* register form: generated wrapper: loadEntityJumpOffset00Gfx_812B530 has no typed C interface yet */
static inline call_loadEntityJumpOffset00Gfx_812B530_result_battle_customScreen_initScene_812C034 call_loadEntityJumpOffset00Gfx_812B530_battle_customScreen_initScene_812C034(u32 r5) {
    R5 = r5;
    GUEST_CALL(loadEntityJumpOffset00Gfx_812B530);
    return (call_loadEntityJumpOffset00Gfx_812B530_result_battle_customScreen_initScene_812C034){ R2, R4, R5, R6, R7 };
}

SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object);
/* generated wrapper: sub_8132614 calls its typed function update_menu_sub_state directly (C values, no guest registers) */
static inline u32 call_sub_8132614_battle_customScreen_initScene_812C034(BattleObject *r5) {
    return update_menu_sub_state((u32)(uintptr_t)r5, r5).objectAddr;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_customScreen_initScene_812C034(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void screens3_load_background_tiles(void);
/* generated wrapper: screens3_loadBackgroundTiles calls its typed function screens3_load_background_tiles directly (C values, no guest registers) */
static inline void call_screens3_loadBackgroundTiles_battle_customScreen_initScene_812C034(void) {
    screens3_load_background_tiles();
}

u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_battle_customScreen_initScene_812C034(u32 record) {
    spawn_emotion_records(record);
}

static void init_custom_screen_scene(u32 arg2, u32 arg3, u32 arg4,
                                     SubMenu *scene, u32 arg6, u32 arg8,
                                     u32 arg9, u32 arg11, u32 arg12) {
    /* Wait for the battle state handler to finish. */
    call_battle_runStateHandler_result state =
        call_battle_runStateHandler(arg2, arg3, arg4, A_unk_2037780,
                                    arg6, (u32)(uintptr_t)scene, arg8, arg9, arg11, arg12);
    if (!state.r0)
        return;

    /* Initialize the scene and load its entity graphics. */
    scene = G(SubMenu, call_battle_initScene_8129248_battle_customScreen_initScene_812C034(state.r7).r5);
    scene = G(SubMenu, call_loadEntityJumpOffset00Gfx_812B530_battle_customScreen_initScene_812C034((u32)(uintptr_t)scene).r5);
    scene = G(SubMenu, call_sub_8132614_battle_customScreen_initScene_812C034(G(BattleObject, scene)));

    scene->JumpOffset03 = 0x10;
    scene->NextIndex = 0;
    call_ZeroFillByWord_battle_customScreen_initScene_812C034(A_unk_20251A0, 0x10);

    /* Load the custom screen background and spawn its entities. */
    call_screens3_loadBackgroundTiles_battle_customScreen_initScene_812C034();
    call_battle_spawnEStructRecordsFromTable_80465A0_battle_customScreen_initScene_812C034(A_byte_8129150);
}

Next battle_customScreen_initScene_812C034(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    init_custom_screen_scene(R2, R3, R4, G(SubMenu, R5), R6, R8, R9, R11, R12);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── screens3_dispatchInitSceneState_812C07C ── */
static void call_scene_init_handler(u32 handler, u32 table) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_scene_init_state(Rec_dispatch_scene_init_state_scene *scene) {
    /* The initialization state is a byte offset into the handler table. */
    u8 state = scene->unk_03;
    u32 handler = off_812C090[state / sizeof(*off_812C090)];
    call_scene_init_handler(handler, A_off_812C090);
}

Next screens3_dispatchInitSceneState_812C07C(void) {
    dispatch_scene_init_state(G(Rec_dispatch_scene_init_state_scene, R5));
    RETURN_TO_CALLER();
}

/* ── screens3_initSceneState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_screens3_initSceneState;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_screens3_initSceneState call_IsScreenFadeActive_screens3_initSceneState(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_screens3_initSceneState){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_initScene_8129248_result_screens3_initSceneState;
/* register form: generated wrapper: battle_initScene_8129248 has no typed C interface yet */
static inline call_battle_initScene_8129248_result_screens3_initSceneState call_battle_initScene_8129248_screens3_initSceneState(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_initScene_8129248);
    return (call_battle_initScene_8129248_result_screens3_initSceneState){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_loadEntityJumpOffset00Gfx_812B530_result_screens3_initSceneState;
/* register form: generated wrapper: loadEntityJumpOffset00Gfx_812B530 has no typed C interface yet */
static inline call_loadEntityJumpOffset00Gfx_812B530_result_screens3_initSceneState call_loadEntityJumpOffset00Gfx_812B530_screens3_initSceneState(u32 r5) {
    R5 = r5;
    GUEST_CALL(loadEntityJumpOffset00Gfx_812B530);
    return (call_loadEntityJumpOffset00Gfx_812B530_result_screens3_initSceneState){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8132614_result_screens3_initSceneState;
/* register form: generated wrapper: sub_8132614 has no typed C interface yet */
static inline call_sub_8132614_result_screens3_initSceneState call_sub_8132614_screens3_initSceneState(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8132614);
    return (call_sub_8132614_result_screens3_initSceneState){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_screens3_initSceneState(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void screens3_load_background_tiles(void);
/* generated wrapper: screens3_loadBackgroundTiles calls its typed function screens3_load_background_tiles directly (C values, no guest registers) */
static inline void call_screens3_loadBackgroundTiles_screens3_initSceneState(void) {
    screens3_load_background_tiles();
}

u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_screens3_initSceneState(u32 record) {
    spawn_emotion_records(record);
}

static void init_screens3_scene(SubMenu *scene) {
    /* Wait for the screen fade before initializing the scene. */
    if (call_IsScreenFadeActive_screens3_initSceneState().z)
        return;

    scene = G(SubMenu, call_battle_initScene_8129248_screens3_initSceneState((u32)(uintptr_t)scene).r5);
    scene = G(SubMenu, call_loadEntityJumpOffset00Gfx_812B530_screens3_initSceneState((u32)(uintptr_t)scene).r5);
    scene = G(SubMenu, call_sub_8132614_screens3_initSceneState((u32)(uintptr_t)scene).r5);

    /* Advance the scene state and clear its working data. */
    scene->JumpOffset03 = 0x10;
    scene->NextIndex = 0;
    call_ZeroFillByWord_screens3_initSceneState(A_unk_20251A0, 0x10);

    call_screens3_loadBackgroundTiles_screens3_initSceneState();
    call_battle_spawnEStructRecordsFromTable_80465A0_screens3_initSceneState(A_byte_8129150);
}

Next screens3_initSceneState(void) {
    init_screens3_scene(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── camera_dispatchEndStateStep_812C0CC ── */
/* Calls the guest code at `handler` (a Thumb address from the table). The callee
 * reads and writes the guest registers directly, so this must stay register form.
 * The callee's r0 and flags are left as the callee sets them. */
static void call_end_state_handler(u32 handler) {
    /* register form: mov lr, pc; bx rN on a run-time code address */
    GUEST_CALL_ADDR(handler);
}

/* Dispatches the camera's end-state step. The state byte at +3 is used directly as a
 * byte offset into the handler table (not scaled by 4), as the original does. */
static void camera_dispatchEndStateStep(SubMenu *camera_state) {
    u32 handler_index = camera_state->JumpOffset03;
    u32 handler = off_812C0E0[handler_index / sizeof(*off_812C0E0)];
    call_end_state_handler(handler);
}

/* sub_812C0CC(r5 = camera state) -> returns to caller with the callee's results */
Next camera_dispatchEndStateStep_812C0CC(void) {
    camera_dispatchEndStateStep(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812C0EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline u32 call_camera_copyLinkStateToEnd_sub_812C0EC(void) {
    return copy_link_state_to_end();
}

void init_block_from_template(u32 block);
/* generated wrapper: sub_812C21C calls its typed function init_block_from_template directly (C values, no guest registers) */
static inline void call_sub_812C21C(u32 block) {
    init_block_from_template(block);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_event_mergeFlagRegions_result;
/* register form: generated wrapper: event_mergeFlagRegions has no typed C interface yet */
static inline call_event_mergeFlagRegions_result call_event_mergeFlagRegions(u32 r0) {
    R0 = r0;
    GUEST_CALL(event_mergeFlagRegions);
    return (call_event_mergeFlagRegions_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Link state publish: 0812C0EC. Stores a status word into the camera's link
 * record and marks the link as updated. */
#define LINK_TAG 0x4321

/* link_base is r5. Returns nothing; the adapter sets r0 and r1 itself. */
static void publish_link_state(SubMenu *link_base) {
    u32 camera_record = call_camera_copyLinkStateToEnd_sub_812C0EC();
    u32 mode;

    /* Byte 0x12 of the link block selects which routine refreshes the flag regions. */
    if (link_base->RowIndex != 0) {
        call_sub_812C21C(A_unk_2034400);
        mode = 0x30;
    } else {
        call_event_mergeFlagRegions(A_unk_2034400);
        mode = 0x48;
    }

    ST16(camera_record + 8, mode);
    ST16(camera_record + 0xA, LINK_TAG);
    link_base->JumpOffset03 = 4;      /* mark link state as 4 */
    link_base->TransferPosition = 0;  /* clear the pending field */
}

/* sub_812C0EC(r5 = link block) -> r0 = 0, r1 = LINK_TAG */
Next sub_812C0EC(void) {
    publish_link_state(G(SubMenu, R5));
    R0 = 0;
    R1 = LINK_TAG;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── camera_initEndFromLinkState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_link_state_to_end(void);
/* generated wrapper: camera_copyLinkStateToEnd calls its typed function copy_link_state_to_end directly (C values, no guest registers) */
static inline u32 call_camera_copyLinkStateToEnd_camera_initEndFromLinkState(void) {
    return copy_link_state_to_end();
}

/* Values written to the end-state entry, chosen by the link-state byte. */
#define END_ENTRY_CODE_LINKED   0x30    /* link state byte at +0x12 was nonzero */
#define END_ENTRY_CODE_UNLINKED 0x48    /* link state byte at +0x12 was zero */
#define END_ENTRY_MAGIC         0x4321  /* fixed tag written at +0xA */

/* Fill the end-state entry from the current link state and reset the camera's
 * end-phase counters. cam is the camera object (r5). */
static void init_end_from_link_state(SubMenu *cam) {
    u32 end_entry = call_camera_copyLinkStateToEnd_camera_initEndFromLinkState();
    u8 link_state = cam->RowIndex;
    u16 code;

    if (link_state != 0)
        code = END_ENTRY_CODE_LINKED;
    else
        code = END_ENTRY_CODE_UNLINKED;

    ST16(end_entry + 8, code);
    ST16(end_entry + 0xA, END_ENTRY_MAGIC);

    cam->TransferPosition = 0;
    cam->ListTop = 0;
}

/* camera_initEndFromLinkState (0812C11C): r5 = camera object.
 * Leaves r0 = 0 with N/Z set from it, and r1 = 0x4321. */
Next camera_initEndFromLinkState(void) {
    init_end_from_link_state(G(SubMenu, R5));
    R0 = 0;
    R1 = END_ENTRY_MAGIC;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_812C140 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_link_state_word_34(void);
/* generated wrapper: sub_803EF7C calls its typed function read_link_state_word_34 directly (C values, no guest registers) */
static inline u32 call_sub_803EF7C(void) {
    return read_link_state_word_34();
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c; } call_CopyWords_result_sub_812C140;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_sub_812C140 call_CopyWords_sub_812C140(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_sub_812C140){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

/* Stores a 16-bit value (0x8888 plus a field of the entity) at +2 of the block returned by
 * sub_803EF7C, then copies 8 words from unk_2034400 (offset by another entity field) to the
 * block at +4. The field reads happen after the first call, as in the original.
 * entity: the object pointer the caller passes in r5. */
static void copy_entity_block(SubMenu *entity) {
    u32 block = call_sub_803EF7C();
    ST16(block + 2, 0x8888 + (u32)entity->ListTop);
    call_CopyWords_sub_812C140(A_unk_2034400 + entity->TransferPosition, block + 4, 8);
}

/* sub_812C140: r5 = entity. r0-r3, lr and the flags are left by the calls, as the original
 * leaves them, so the adapter writes nothing else. */
Next sub_812C140(void) {
    copy_entity_block(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812C160 ── */
enum {
    TRANSFER_CHUNK_SIZE = 8,
    TRANSFER_LIMIT_FIRST_ROW = 0x48,
    TRANSFER_LIMIT_OTHER_ROWS = 0x30,
};

/* Count the chunk and advance the transfer offset while below the row's limit. */
u32 advance_timer_and_position(SubMenu *obj) {
    ++obj->ListTop;

    s32 limit = TRANSFER_LIMIT_FIRST_ROW;
    if (obj->RowIndex != 0)
        limit = TRANSFER_LIMIT_OTHER_ROWS;

    u32 nextPosition = obj->TransferPosition + TRANSFER_CHUNK_SIZE;
    if ((s32)nextPosition < limit)
        obj->TransferPosition = nextPosition;

    return limit;
}

/* sub_812C160(r5 = submenu) -> r2 = transfer limit */
Next sub_812C160(void) {
    R2 = advance_timer_and_position(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── event_mergeFlagRegions ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_encryption_entries(void);
/* generated wrapper: encryption_800710a calls its typed function check_encryption_entries directly (C values, no guest registers) */
static inline bool call_encryption_800710a(void) {
    u32 result = check_encryption_entries();
    return result == 0;
}

void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
typedef struct { bool c; bool v; } call_ZeroFillByByte_result;
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline call_ZeroFillByByte_result call_ZeroFillByByte_event_mergeFlagRegions(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
    return (call_ZeroFillByByte_result){ true, false };
}

/* Event flag IDs where each of the three merged regions starts */
#define FLAG_REGION_A        0x1E20
#define FLAG_REGION_B        0x2020
#define FLAG_REGION_C        0x2220

#define MERGED_REGION_SIZE   0x40   /* bytes per region; the checksum word follows */
#define MERGE_BUFFER_SIZE    0x50   /* bytes cleared in the destination */
#define SIZE_ROUNDING_MASK   0xF0   /* left in r2 when the buffer is only cleared */

typedef struct {
    u32 r2, r3;             /* values left in r2/r3 */
    u32 cmp_lhs, cmp_rhs;   /* a compare that yields the final C and V flags */
} MergeFlagsResult;

/* OR three event flag regions together into dest and append the byte sum.
 * If encryption_800710a reports Z clear, dest is only cleared.
 * r3 is the caller's value, which the clear-only path leaves unchanged. */
static MergeFlagsResult merge_event_flag_regions(u8 *dest, u32 r3) {
    MergeFlagsResult result;

    if (!call_encryption_800710a()) {
        call_ZeroFillByByte_result fill = call_ZeroFillByByte_event_mergeFlagRegions(dest, MERGE_BUFFER_SIZE);

        result.r2 = SIZE_ROUNDING_MASK;
        result.r3 = r3;
        /* pass the fill's C and V through, expressed as compare operands */
        if (fill.c) {
            result.cmp_lhs = fill.v ? 0x80000000u : 0;
            result.cmp_rhs = fill.v ? 1 : 0;
        } else {
            result.cmp_lhs = fill.v ? 0x7FFFFFFFu : 0;
            result.cmp_rhs = fill.v ? 0xFFFFFFFFu : 1;
        }
        return result;
    }

    call_ZeroFillByByte_event_mergeFlagRegions(dest, MERGE_BUFFER_SIZE);

    u32 event_flags = eToolkit.EventFlagsPtr;
    u8 *region_a = G(u8, event_flags + (FLAG_REGION_A >> 3));
    u8 *region_b = G(u8, event_flags + (FLAG_REGION_B >> 3));
    u8 *region_c = G(u8, event_flags + (FLAG_REGION_C >> 3));

    u32 checksum = 0;
    u32 i;
    for (i = 0; i < MERGED_REGION_SIZE; i++) {
        u32 merged = region_a[i];
        merged |= region_b[i];
        merged |= region_c[i];
        dest[i] = merged;
        checksum += merged;
    }
    ST32(dest + MERGED_REGION_SIZE, checksum);

    result.r2 = i;
    result.r3 = (u32)(uintptr_t)region_a;
    /* flags of the loop's last bounds check */
    result.cmp_lhs = i;
    result.cmp_rhs = MERGED_REGION_SIZE;
    return result;
}

/* event_mergeFlagRegions(r0 = destination buffer, r3) -> r2, r3, C, V */
Next event_mergeFlagRegions(void) {
    MergeFlagsResult result = merge_event_flag_regions(G(u8, R0), R3);
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_CMP(result.cmp_lhs, result.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── sub_812C21C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_CopyWords_result_sub_812C21C;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_sub_812C21C call_CopyWords_sub_812C21C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_sub_812C21C){ R2, R3 };
}

/* Offsets of the two result words written into the block. */
#define BLOCK_CHECKSUM_OFF 0x2C
#define BLOCK_READY_OFF    0x30
#define TEMPLATE_BYTES     0x28

/* Copy the 0x28-byte template into the block, then store the byte sum of the
 * copied data and set the ready flag. */
void init_block_from_template(u32 block) {
    call_CopyWords_sub_812C21C(A_unk_20018C0, block, TEMPLATE_BYTES);

    u32 sum = 0;
    for (u32 i = 0; i < TEMPLATE_BYTES; i++)
        sum += LD8(block + i);

    ST32(block + BLOCK_CHECKSUM_OFF, sum);
    ST32(block + BLOCK_READY_OFF, 1);
}

/* sub_812C21C(r0 = block) -> flags only (the original's last flag-setting
 * instruction is ADDS r1, #4 with r1 = 0x2C, which leaves C and V clear). */
Next sub_812C21C(void) {
    init_block_from_template(R0);
    SET_FLAGS_ADD(0x2C, 4);
    RETURN_TO_CALLER();
}

/* ── link_setStateFields ── */
/* Enter link state 0x34 and reset its substates. */
u32 set_link_state_fields(SubMenu *linkState) {
    linkState->JumpOffset01 = 0x34;
    linkState->JumpOffset02 = 0;
    linkState->JumpOffset03 = 0;
    return 0;
}

Next link_setStateFields(void) {
    R0 = set_link_state_fields(G(SubMenu, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
