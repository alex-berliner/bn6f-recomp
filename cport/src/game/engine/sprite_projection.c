/*
 * engine/sprite_projection.c
 * The per-frame sprite code in internal RAM: palette slots, projection to the screen, piece layout, and the
 * sorted OAM list.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── sprite_acquireObjPaletteSlot ── */
void tint_colors(u32 color, bool subtract, u16 *colors, s32 byte_count);

/* What the tint leaves in r3 and r6, which the callers hand on. */
enum { CARRY_BITS_LEFT_BY_TINT = 0x8420, OFFSET_LEFT_BY_TINT = -2 };

ThresholdCompare compare_with_threshold(s32 value);
typedef struct {
    u32 at_or_above;
    bool v;
} call_sub_3006428_result;
/* generated wrapper: sprite_isAtOrAboveByte20098A8_3006428 calls its typed function compare_with_threshold directly (C values, no guest registers) */
static inline call_sub_3006428_result call_sub_3006428(u32 r1) {
    ThresholdCompare result = compare_with_threshold((s32)r1);
    return (call_sub_3006428_result){
        result.at_or_above,
        ((((u32)r1 ^ (u32)result.threshold) & ((u32)r1 ^ ((u32)r1 - (u32)result.threshold))) >> 31) != 0};
}

/* sprite_acquireObjPaletteSlot: 03006108-030061A8, bn6f asm38.s:880
 *
 * Finds the saved palette slot for an object's sprite palette, or saves the palette
 * in a new slot. An object with a colour shader is matched using a shaded copy of
 * its palette. Returns the slot index, or 0xF if the table is full.
 */

#define PALETTE_SLOT_BYTES    32   /* one 16-colour palette: 8 words */
#define PALETTE_SLOT_MAX      15   /* the saved-palette table holds 15 entries */
#define PALETTE_SLOT_FULL     0xF  /* returned when the table is full */
#define PALETTE_LAST_WORD_OFF 0x1C /* palettes are compared and copied from word 7 down to word 0 */
#define PALETTE_LOOP_EXIT     (-4) /* counter value left behind by a downward word loop */
#define OBJ_PALETTE_IN_USE    0x10 /* bit set in the object's byte at +3 */

typedef struct {
    u32 slot;   /* r0: slot index, 0xF if full, or the source palette address */
    u32 count;  /* r4: saved-palette count on exit */
    u32 object; /* r5 and r8 on exit */
    u32 r3;     /* r3 left by the original */
    u32 r6;     /* r6 left by the original's loops */
    bool v;     /* V flag left by the last flag-setting instruction */
} PaletteSlotResult;

typedef struct {
    s32 index; /* matching slot, or the first free slot */
    bool found;
    s32 r6; /* r6 left by the compare loop */
} PaletteScan;

/* Source palette for this object: ((obj+0x1C)->+4 + 4) + obj+0x18 + 32*(obj+4 + obj+5). */
static u32 object_palette_source(ObjectSprite *object) {
    u32 base = LD32((u32)(uintptr_t)object->AnimationSubFramePtr + 4) + 4;
    u32 row = (object->PaletteIndex + object->PaletteRowIndex) * PALETTE_SLOT_BYTES;
    return base + (u32)(uintptr_t)object->AnimationResourcePtr + row;
}

/* Copies one palette, from word 7 down to word 0 as the original does. */
static void copy_palette_words(u32 dst, u32 src) {
    s32 off;
    for (off = PALETTE_LAST_WORD_OFF; off >= 0; off -= 4) {
        ST32(dst + off, LD32(src + off));
    }
}

/* Compares a saved palette with src, from word 7 down to word 0.
 * Returns the offset of the first differing word, or PALETTE_LOOP_EXIT if all match. */
static s32 palette_mismatch_offset(u32 slot, u32 src) {
    s32 off;
    for (off = PALETTE_LAST_WORD_OFF; off >= 0; off -= 4) {
        if (LD32(slot + off) != LD32(src + off)) {
            return off;
        }
    }
    return PALETTE_LOOP_EXIT;
}

/* Index of the first saved palette equal to src. If none matches, index is the
 * first free slot (0 when the table is empty). */
static PaletteScan scan_saved_palettes(u32 src, s32 count, s32 r6_in) {
    PaletteScan scan;
    s32 i;
    scan.found = false;
    scan.r6 = r6_in;
    for (i = 0; i < count; i++) {
        s32 off = palette_mismatch_offset(A_byte_3001550 + i * PALETTE_SLOT_BYTES, src);
        scan.r6 = off;
        if (off < 0) {
            scan.found = true;
            break;
        }
    }
    scan.index = i;
    return scan;
}

static PaletteSlotResult acquire_obj_palette_slot(ObjectSprite *object, u32 r3_in, u32 r6_in) {
    PaletteSlotResult res;
    u32 src = object_palette_source(object);
    ObjectSprite *obj = object;
    u32 r3 = r3_in;
    u32 r6 = r6_in;
    s32 count = dword_200F340;
    u16 shader = object->ColorShader;
    u32 slot = PALETTE_SLOT_FULL;
    bool v = false;

    /* With a colour shader, match and store a shaded copy of the palette. */
    if (shader != 0) {
        copy_palette_words(A_iPallete3001750, src);
        tint_colors(shader, shader >> 15, G(u16, A_iPallete3001750), 0x20);
        src = A_iPallete3001750;
        r3 = CARRY_BITS_LEFT_BY_TINT;
        r6 = OFFSET_LEFT_BY_TINT;
    }

    if (count >= PALETTE_SLOT_MAX) {
        /* Table full: r3 and r6 keep the values from above. */
        slot = PALETTE_SLOT_FULL;
    } else {
        PaletteScan scan = scan_saved_palettes(src, count, r6);
        r6 = scan.r6;

        if (scan.found) {
            slot = scan.index;
            r3 = LD32(src); /* the compare loop's last load: word 0 of the palette */
        } else {
            call_sub_3006428_result room = call_sub_3006428(scan.index);
            r3 = room.at_or_above;

            if (room.at_or_above != 0) {
                /* Pool has room: mark the object as using a palette slot. */
                obj->SpriteFlags2 = obj->SpriteFlags2 | OBJ_PALETTE_IN_USE;
                obj->SpriteRenderDataPtr = 0;
                slot = src;
                v = room.v;
            } else {
                /* Save the palette in the new slot and bump the count. */
                copy_palette_words(A_byte_3001550 + scan.index * PALETTE_SLOT_BYTES, src);
                count = count + 1;
                dword_200F340 = count;
                slot = scan.index;
                r6 = PALETTE_LOOP_EXIT;
            }
        }
    }

    res.slot = slot;
    res.count = count;
    res.object = (u32)(uintptr_t)obj;
    res.r3 = r3;
    res.r6 = r6;
    res.v = v;
    return res;
}

Next sprite_acquireObjPaletteSlot(void) {
    PaletteSlotResult res = acquire_obj_palette_slot(G(ObjectSprite, R5), R3, R6);
    R0 = res.slot;
    R4 = res.count;
    R5 = R8 = res.object;
    R3 = res.r3, R6 = res.r6;
    R7 = A_dword_200F340;
    /* Only V is an output: it is set only on the room path. Operands (0x80000000, 1)
     * overflow; (0, 0) does not. */
    SET_FLAGS_CMP((u32)res.v << 31, (u32)res.v);
    RETURN_TO_CALLER();
}

/* ── sprite_findTableValueByKey_30061A8 ── */
typedef struct {
    u32 value;
    u32 not_found;
} TableLookup;

/* Search the sprite table by key. An empty table preserves the caller's last key. */
static TableLookup find_table_entry(u32 key, u32 last_key) {
    u32 remaining = dword_20093A8;
    Rec_dword_200A890 *entry = dword_200A890;

    while (remaining != 0) {
        last_key = entry->unk_00;
        if (key == last_key) {
            return (TableLookup){.value = entry->unk_04, .not_found = 0};
        }
        --remaining;
        ++entry;
    }

    return (TableLookup){.value = 1, .not_found = 1};
}

Next sprite_findTableValueByKey_30061A8(void) {
    TableLookup result = find_table_entry(R7, R3);
    R0 = result.value;
    SET_FLAGS_NZ(result.not_found);
    RETURN_TO_CALLER();
}

/* ── sprite_pushGfxRequest ── */
/* Append one 8-byte GFX request to the sprite request queue. The queue entry count lives at
 * dword_20093A8 and the entries are the dword_200A890 records, each two words. */
static void push_gfx_request(u32 first_word, u32 second_word) {
    u32 entry_count = dword_20093A8 + 1;
    dword_20093A8 = entry_count;

    u32 entry_index = entry_count - 1;
    dword_200A890[entry_index].unk_00 = first_word;
    dword_200A890[entry_index].unk_04 = second_word;
}

Next sprite_pushGfxRequest(void) {
    push_gfx_request(R7, R6);
    RETURN_TO_CALLER();
}

/* ── sprite_projectWorldToScreen_300631C ── */
s32 check_z_coord_modifiers(SourceCoords *object);

enum {
    SPRITE_FLAG_RAW_Z = 0x04,   /* sprite flag bit: use the stored Z for both heights */
    CAMERA_Z_BIAS = 0x00800000, /* added to camera Z before taking whole pixels */
    SCREEN_ORIGIN_X = 0x78,     /* screen X of a point level with the camera */
    SCREEN_ORIGIN_Y = 0x52      /* base of the two screen Y bytes */
};

typedef struct {
    u32 screen_x; /* also stored in the sprite */
    u32 offset_a; /* screen Y byte from the object's Z */
    u32 offset_b; /* screen Y byte from the Z term */
    u32 rel_x;    /* object X minus camera X */
    u32 z_term;   /* Z used for the second screen Y byte */
} SpriteProjection;

/* Whole-pixel part of a signed 16.16 coordinate. */
static u32 to_whole_pixels(u32 value) {
    return (s32)value >> 16;
}

/* Place a sprite on screen from an object's world position (X, Y, Z) relative
 * to the camera's next position. */
static SpriteProjection project_sprite_to_screen(Rec_project_sprite_to_screen_obj_pos *obj_pos,
                                                 Rec_project_sprite_to_screen_sprite *sprite) {
    SpriteProjection out;
    u32 z_term;

    /* The flag means use the stored Z directly; otherwise run the Z modifier. */
    if (sprite->unk_03 & SPRITE_FLAG_RAW_Z) {
        z_term = obj_pos->unk_08;
    } else {
        z_term = check_z_coord_modifiers((SourceCoords *)obj_pos) << 16;
    }

    Camera *cam = eToolkit.CameraPtr;
    u32 cam_x = cam->nextX_3c;
    u32 cam_y = cam->nextY_40;
    u32 cam_z = cam->nextZ_44;

    u32 rel_x = obj_pos->unk_00 - cam_x;
    u32 rel_y = obj_pos->unk_04 - cam_y;

    /* Screen X = (rel_x + rel_y) in whole pixels, from the screen origin. */
    out.screen_x = to_whole_pixels(rel_x + rel_y) + SCREEN_ORIGIN_X;
    sprite->unk_0C = out.screen_x;

    /* Half the difference of the relative Y and X terms. */
    u32 half_diff = (s32)(rel_y - rel_x) >> 1;

    /* Halfword from camera Z (biased) plus the half difference. */
    sprite->unk_0A = to_whole_pixels(cam_z + CAMERA_Z_BIAS + half_diff);

    /* Z is read here, after the sprite stores. */
    u32 z_now = obj_pos->unk_08;
    out.offset_a = to_whole_pixels(half_diff - z_now + cam_z) + SCREEN_ORIGIN_Y;
    sprite->unk_0E = out.offset_a;

    out.offset_b = to_whole_pixels(half_diff - z_term + cam_z) + SCREEN_ORIGIN_Y;
    sprite->unk_0F = out.offset_b;

    out.rel_x = rel_x;
    out.z_term = z_term;
    return out;
}

/* sprite_projectWorldToScreen_300631C(r0 = object position ptr, r5 = sprite ptr) -> r1 r6 r7 r8 r9 */
Next sprite_projectWorldToScreen_300631C(void) {
    u32 object = R0, sprite = R5, return_address = LR;
    SpriteProjection p = project_sprite_to_screen(G(Rec_project_sprite_to_screen_obj_pos, object),
                                                  G(Rec_project_sprite_to_screen_sprite, sprite));
    R0 = object, R5 = sprite, LR = return_address;
    R1 = p.screen_x;
    R6 = p.offset_a, R7 = p.offset_b;
    R8 = p.rel_x, R9 = p.z_term;
    RETURN_TO_CALLER();
}

/* ── sprite_projectFromCamera ── */
/* Screen-space origin added to projected X and Y, and sprite flag bits used by the projection. */
#define SPRITE_SCREEN_X_ORIGIN       0x78
#define SPRITE_SCREEN_Y_ORIGIN       0x50
#define LEFTOVER_COUNT_VALUE         4
#define FACING_BITS_MASK             0x30u
#define FACING_MIRROR_FLIP           0x10u
#define FLAG16_KEEP_FACING_ON_MIRROR 0x2
#define FLAG3_FINAL_Y_FOR_BYTE_F     0x20
#define FLAG3_PROJECTED_Y_FROM_FINAL 0x4

/* Projects a sprite's world position into screen space using the camera.
 * Writes the screen X, Y, and depth-adjusted values into the sprite record.
 * Returns the values the original leaves behind. */
typedef struct {
    u32 x;              /* screen X, mirrored if requested, plus the screen X origin */
    u32 leftover_count; /* always LEFTOVER_COUNT_VALUE, left behind by the original's last mov */
    u32 y;              /* final Y after subtracting depth */
    u32 projected_y;    /* screen Y, or final Y when the sprite's projection-from-final flag is set */
} ProjectedSprite;

static ProjectedSprite project_sprite_from_camera(Rec_project_sprite_from_camera_pos *pos,
                                                  Rec_project_sprite_from_camera_sprite *sprite, bool mirrored) {
    Camera *cam = eToolkit.CameraPtr;

    /* Screen X: world X minus camera X (16.16 fixed point, shake included). */
    u32 scroll_x = (s32)(cam->nextX_3c + cam->MirrorShakeCorrectionX) >> 16;
    u32 x = pos->unk_02 - scroll_x;
    if (mirrored) {
        x = 0 - x;
    }

    /* Facing bits of sprite[+0x13] come from sprite[+0x16].
     * A mirrored sprite flips the mirror bit unless the keep-facing flag is set. */
    u32 flags16 = sprite->unk_16;
    u32 facing_bits;
    if (mirrored && (flags16 & FLAG16_KEEP_FACING_ON_MIRROR) == 0) {
        facing_bits = (flags16 ^ FACING_MIRROR_FLIP) & FACING_BITS_MASK;
    } else {
        facing_bits = flags16 & FACING_BITS_MASK;
    }
    sprite->unk_13 = (sprite->unk_13 & ~FACING_BITS_MASK) | facing_bits;

    x += SPRITE_SCREEN_X_ORIGIN;
    sprite->unk_0C = x;

    /* Screen Y: world Y minus camera Y, offset by the screen Y origin. */
    u32 scroll_y = (s32)cam->nextY_40 >> 16;
    u32 screen_y = pos->unk_06 - scroll_y + SPRITE_SCREEN_Y_ORIGIN;
    sprite->unk_0A = screen_y;

    /* Depth: subtracting it from screen Y gives the final Y. */
    u32 scroll_z = (s32)cam->nextZ_44 >> 16;
    u32 depth = pos->unk_0A - scroll_z;
    u32 final_y = screen_y - depth;
    sprite->unk_0E = final_y;
    sprite->unk_0F = screen_y;

    /* sprite[+3] bit 5 selects final Y for the byte at [+0xF]. */
    u32 flags3 = sprite->unk_03;
    if (flags3 & FLAG3_FINAL_Y_FOR_BYTE_F) {
        sprite->unk_0F = final_y;
    }

    /* sprite[+3] bit 2 selects final Y as the projected Y result. */
    u32 projected_y = screen_y;
    if (flags3 & FLAG3_PROJECTED_Y_FROM_FINAL) {
        projected_y = final_y;
    }

    return (ProjectedSprite){.x = x, .leftover_count = LEFTOVER_COUNT_VALUE, .y = final_y, .projected_y = projected_y};
}

/* sprite_projectFromCamera: r0 = position record, r4 = mirror flag, r5 = sprite record
 * -> r1 = screen X, r2 = leftover count, r6 = final Y, r7 = projected Y */
Next sprite_projectFromCamera(void) {
    ProjectedSprite p = project_sprite_from_camera(G(Rec_project_sprite_from_camera_pos, R0),
                                                   G(Rec_project_sprite_from_camera_sprite, R5), R4 != 0);
    R1 = p.x;
    R2 = p.leftover_count;
    R6 = p.y;
    R7 = p.projected_y;
    RETURN_TO_CALLER();
}

/* ── sprite_checkTileIndexInRange ── */
/* Sprite tile-index range check. The table base 0x30 is subtracted from the
 * sprite's 16-bit tile index, then the caller's tile offset is added. The result
 * is compared, as a signed value, against the limit kept in the sprite settings
 * block. */
#define SPRITE_TILE_INDEX_BASE 0x30

typedef struct {
    u32 cmpLhs; /* first operand of the CMP that sets C and V */
    u32 cmpRhs; /* second operand of that CMP */
    u32 result; /* 1 if index >= limit (signed), else 0 */
} TileRangeResult;

static TileRangeResult check_tile_index_in_range(const u16 *spriteTileIndex, u32 tileOffset) {
    TileRangeResult res;
    u32 tileIndex = *spriteTileIndex - SPRITE_TILE_INDEX_BASE + tileOffset;
    u32 limit = byte_20098A8.unk_02;

    res.cmpLhs = tileIndex;
    res.cmpRhs = limit;
    res.result = ((s32)tileIndex >= (s32)limit) ? 1 : 0;
    return res;
}

/* sprite_checkTileIndexInRange(r0 = sprite pointer, r4 = offset) -> r3 */
Next sprite_checkTileIndexInRange(void) {
    TileRangeResult res = check_tile_index_in_range(G(u16, R0), R4);
    SET_FLAGS_CMP(res.cmpLhs, res.cmpRhs); /* C and V come from the CMP */
    SET_FLAGS_NZ(res.result);              /* the final MOV sets only N and Z */
    R3 = res.result;
    RETURN_TO_CALLER();
}

/* ── sprite_isAtOrAboveByte20098A8_3006428 ── */
/* Threshold for sprite_isAtOrAboveByte20098A8_3006428: the byte at 0x020098A8 and the result of comparing
 * a signed value against it. The adapter needs the threshold to set the flags. */

ThresholdCompare compare_with_threshold(s32 value) {
    ThresholdCompare result;
    result.threshold = byte_20098A8.unk_00;
    if (value >= (s32)result.threshold) {
        result.at_or_above = 1;
    } else {
        result.at_or_above = 0;
    }
    return result;
}

/* sprite_isAtOrAboveByte20098A8_3006428(r1 = value) -> r3 = 1 if value >= threshold, else 0 */
Next sprite_isAtOrAboveByte20098A8_3006428(void) {
    ThresholdCompare cmp = compare_with_threshold((s32)R1);
    R3 = cmp.at_or_above;
    RETURN_TO_CALLER();
}

/* ── sprite_transformPieceOffsets ── */
/* sprite_transformPieceOffsets (bn6f): offsets of one sprite piece, optionally
 * transformed by the piece's rotation/scale entry.
 *
 * The byte tables are read through IWRAM_ROM() as the original's code path does.
 * The original's push/pop of its two result temporaries (scratch stack words
 * below SP, never read back by the caller) is not reproduced. */

#define TRANSFORM_FLIP_MASK (3u << 8)     /* any of these bits: transformed path */
#define TRANSFORM_SIDE_BIT  (0x20u << 24) /* added when the object is on side 1 */

enum {
    PIECE_TABLE_COLUMNS = 4,        /* bytes per row of the piece correction tables */
    PIECE_TABLE_ROW_MASK = 0xF,     /* table row bits of piece byte 4 */
    PIECE_TABLE_COLUMN_MASK = 0xF,  /* table column bits of piece byte 3 */
    OBJECT_PIECE_FLIP_X = 0x10,     /* header byte 0x13: mirror horizontally */
    OBJECT_PIECE_FLIP_Y = 0x20,     /* header byte 0x13: mirror vertically */
    OBJECT_ENTRY_INDEX_MASK = 0x3E, /* header byte 0x13: rotation/scale entry number, times two */
    SIDE_1_ENTRY_OFFSET = 0x10,     /* side 1 uses the entries this far further on */
    ANGLE_QUARTER_TURN = 0x40       /* in 256ths of a turn */
};

/* Results: y goes in r0, x in r1; transform and side are r6 and r7 as the caller left them. */
typedef struct {
    s32 y;
    s32 x;
    u32 transform;
    u32 side;
} PieceOffsets;

static s32 wrap_mul(s32 a, s32 b) {
    return a * (u32)b;
}
static s32 wrap_add(s32 a, s32 b) {
    return a + (u32)b;
}

/* Signed byte from a 4-column table: row from piece byte 4 (low nibble),
 * column from piece byte 3 (low nibble). */
static s32 piece_table_s8(const s8 *table, Rec_piece_offsets_plain_piece *piece) {
    u32 row = piece->unk_04 & PIECE_TABLE_ROW_MASK;
    u32 column = piece->unk_03 & PIECE_TABLE_COLUMN_MASK;
    return table[row * PIECE_TABLE_COLUMNS + column];
}

/* Untransformed piece: raw offsets, with the object's two flip flags
 * each mirroring one axis and adding a per-piece correction. */
static PieceOffsets piece_offsets_plain(Rec_piece_offsets_plain_piece *piece, Rec_piece_offsets_plain_object *object,
                                        u32 transform, u32 side) {
    PieceOffsets out;
    u32 object_flags = object->unk_13;
    s32 x = piece->unk_01;
    s32 y = piece->unk_02;

    if (object_flags & OBJECT_PIECE_FLIP_X) {
        x = -x + piece_table_s8(byte_300670C_rom, piece);
    }
    if (object_flags & OBJECT_PIECE_FLIP_Y) {
        y = -y + piece_table_s8(byte_3006718_rom, piece);
    }

    out.x = x;
    out.y = y;
    out.transform = transform;
    out.side = side;
    return out;
}

/* Transformed piece: rotate the piece's offset by the entry's angle and scale them. */
static PieceOffsets piece_offsets_transformed(Rec_piece_offsets_plain_piece *piece,
                                              Rec_piece_offsets_plain_object *object, u32 transform, u32 side) {
    PieceOffsets out;
    u32 entry_index = (object->unk_13 & OBJECT_ENTRY_INDEX_MASK) >> 1;
    S200A6F0 *entry;
    u32 angle;
    s32 scale_x, scale_y, sin_v, cos_v;
    s32 dx, dy, sum_x, sum_y;

    if (side == 1) {
        transform = transform + TRANSFORM_SIDE_BIT; /* original uses ADD, not OR */
        entry_index += SIDE_1_ENTRY_OFFSET;
    } else {
        transform &= ~TRANSFORM_SIDE_BIT;
    }

    entry = &(&word_200A6F0)[entry_index];
    angle = ((entry->RotationAngle + ANGLE_QUARTER_TURN) & 0xFF) << 1; /* byte offset into 16-bit trig tables */
    scale_x = entry->ScreenScaleX;
    scale_y = entry->ScreenScaleY;
    sin_v = (s16)math_sinTable[angle / sizeof(*math_sinTable)];
    cos_v = math_cosTable[angle / sizeof(*math_cosTable)];

    dx = piece->unk_01 - piece_table_s8(byte_30066F4_rom, piece);
    dy = piece->unk_02 - piece_table_s8(byte_3006700_rom, piece);

    sum_x = wrap_add(wrap_mul(wrap_mul(dx, scale_x), sin_v), wrap_mul(wrap_mul(dy, scale_y), cos_v));
    sum_y = wrap_add(wrap_mul(wrap_mul(dx, scale_x), -cos_v), wrap_mul(wrap_mul(dy, scale_y), sin_v));

    out.x = (sum_x >> 12) + piece_table_s8(byte_300670C_rom, piece);
    out.y = (sum_y >> 12) + piece_table_s8(byte_3006718_rom, piece);
    out.transform = transform;
    out.side = side;
    return out;
}

static PieceOffsets transform_piece_offsets(Rec_piece_offsets_plain_piece *piece,
                                            Rec_piece_offsets_plain_object *object, u32 transform, u32 side) {
    if (transform & TRANSFORM_FLIP_MASK) {
        return piece_offsets_transformed(piece, object, transform, side);
    }
    return piece_offsets_plain(piece, object, transform, side);
}

Next sprite_transformPieceOffsets(void) {
    PieceOffsets out =
        transform_piece_offsets(G(Rec_piece_offsets_plain_piece, R2), G(Rec_piece_offsets_plain_object, R5), R6, R7);
    R0 = (u32)out.y;
    R1 = (u32)out.x;
    R6 = out.transform;
    R7 = out.side;
    RETURN_TO_CALLER();
}

/* ── _sprite_loadAnimationData ── */
/* Animation sub-frame data for one sprite, plus the values the adapter needs to reproduce the
 * original's final flags. */

enum { SPRITE_FLAGS2_ALTERNATE_LAYOUT = 0x80 };

#define SIGN_BIT 0x80000000u

/* A table of byte offsets, each relative to a base inside the animation resource
 * (layout as this function uses it). */
typedef struct {
    u32 Offset[1];
} AnimOffsetTable;

/* Palette data of one frame (layout as this function uses it). */
typedef struct {
    u8 pad_00[4];
    u8 RowInHighNibble;
} PaletteEntry;

/* Loads the sub-frame and frame pointers for a sprite, stores the frame duration
 * and attribute flags, and sets the palette row index. Sprites with the
 * alternate-layout bit set in SpriteFlags2 use the other sub-frame layout. */
AnimLoadResult load_animation_frame(ObjectSprite *sprite) {
    AnimLoadResult res;
    AnimOffsetTable *resource = (AnimOffsetTable *)sprite->AnimationResourcePtr;
    Rec_load_animation_frame_subframe *subframe;
    AnimOffsetTable *frame_table;
    Rec_load_animation_frame_frame *frame;

    if ((sprite->SpriteFlags2 & SPRITE_FLAGS2_ALTERNATE_LAYOUT) == 0) {
        /* Normal sprites: the sub-frame is the first entry of the resource. */
        subframe = (Rec_load_animation_frame_subframe *)((u8 *)resource + resource->Offset[0]);
        sprite->AnimationSubFramePtr = (Rec_get_shadow_offset_subframe *)subframe;

        frame_table = (AnimOffsetTable *)((u8 *)resource + subframe->unk_08);
        frame = (Rec_load_animation_frame_frame *)((u8 *)frame_table + frame_table->Offset[sprite->AnimationIndex]);
        sprite->AnimFrameDataPtr = (u8 *)frame;
        sprite->AnimFrameTimer = frame->unk_01;
        sprite->FrameFlags = frame->unk_02;
    } else {
        /* Flagged sprites: the sub-frame is selected by the animation index,
         * and duration and attributes come from the sub-frame header. */
        subframe = (Rec_load_animation_frame_subframe *)((u8 *)resource + resource->Offset[sprite->AnimationIndex]);
        sprite->AnimationSubFramePtr = (Rec_get_shadow_offset_subframe *)subframe;

        frame_table = (AnimOffsetTable *)((u8 *)resource + subframe->unk_08);
        frame = (Rec_load_animation_frame_frame *)((u8 *)frame_table + frame_table->Offset[0]);
        sprite->AnimFrameDataPtr = (u8 *)frame;
        sprite->AnimFrameTimer = subframe->unk_10;
        sprite->FrameFlags = subframe->unk_12;
    }

    /* Common tail: the palette row comes from the palette table entry for this frame. */
    {
        u32 palette_offset = subframe->unk_0C;
        AnimOffsetTable *palette_table = (AnimOffsetTable *)((u8 *)resource + palette_offset);
        u32 table_address = (uintptr_t)palette_table;
        u32 loaded = palette_table->Offset[frame->unk_00];
        PaletteEntry *palette = (PaletteEntry *)((u8 *)palette_table + loaded);
        u32 sum = (uintptr_t)palette;
        u32 palette_byte = palette->RowInHighNibble;
        u32 row = palette_byte >> 4;
        bool carry = ((palette_byte >> 3) & 1) != 0;
        bool overflow = (((loaded ^ sum) & (table_address ^ sum)) >> 31) != 0;
        u32 flag_a;
        u32 flag_b;

        sprite->PaletteRowIndex = row;

        /* Pick add operands whose sum is the row, with the carry and overflow
         * the original leaves behind. Overflow without carry cannot be produced
         * by any add whose result is the row, so that one case keeps carry = 0
         * and V = 0. */
        if (!carry) {
            flag_a = 0;
            flag_b = row;
        } else if (!overflow) {
            flag_a = -1;
            flag_b = row + 1;
        } else {
            flag_a = SIGN_BIT;
            flag_b = SIGN_BIT + row;
        }

        res.palette_offset = palette_offset;
        res.palette_row = row;
        res.sum = sum;
        res.subframe = (uintptr_t)subframe;
        res.flag_a = flag_a;
        res.flag_b = flag_b;
    }
    return res;
}

/* _sprite_loadAnimationData: r5 = sprite -> r0..r3. */
Next _sprite_loadAnimationData(void) {
    AnimLoadResult res = load_animation_frame(G(ObjectSprite, R5));
    R0 = res.palette_offset;
    R1 = res.palette_row;
    R2 = res.sum;
    R3 = res.subframe;
    RETURN_TO_CALLER();
}

/* ── _sprite_update ── */
#define SPRITE_FLAG2_SUB_FRAME 0x80 /* SpriteFlags2 bit 7: play the sub-frame list */
#define FRAME_FLAG_END         0x80 /* frame flag bit 7: end marker, do not advance */
#define FRAME_FLAG_RELOAD      0x40 /* frame flag bit 6: reload the animation data */

enum {
    FRAME_INDEX = 0,        /* AnimFrameDataPtr entry: frame record index */
    FRAME_DURATION = 1,     /* AnimFrameDataPtr entry: ticks to show it */
    FRAME_FLAGS = 2,        /* AnimFrameDataPtr entry: frame flags */
    FRAME_SIZE = 3,         /* bytes per AnimFrameDataPtr entry */
    RECORD_PALETTE_BYTE = 4 /* frame record: palette row in the high nibble */
};

/* AnimationSubFramePtr record, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u32 FrameListOffset; /* 0x08: offset of the frame list table in the animation resource */
    u8 pad_0C[4];
    u8 Duration; /* 0x10 */
    u8 pad_11[1];
    u8 Flags; /* 0x12 */
    u8 pad_13[1];
} AnimSubFrame;

AnimLoadResult load_animation_frame(ObjectSprite *sprite);

/* The address the given number of bytes into the animation resource or one of its tables. */
static u8 *resource_at(void *base, u32 offset) {
    u8 *bytes = base;
    return bytes + offset;
}

/* The C and V the update leaves: x such that x + x produces them. C is the last bit shifted out of the palette byte, V the
 * signed overflow of the addition that gave the record's address. */
static u32 sprite_update_carry_overflow(const u8 *record, const u32 *table) {
    u32 table_address = (uintptr_t)table;
    u32 record_offset = (uintptr_t)record - table_address;
    u32 overflow = (~(record_offset ^ table_address) & (table_address ^ (uintptr_t)record)) >> 31;
    u32 carry = (record[RECORD_PALETTE_BYTE] >> 3) & 1;
    return carry << 31 | (carry ^ overflow) << 30;
}

/* Tick the sprite's animation, stepping frames as they run out, then pick up the
 * palette row of the frame now showing. Returns the frame table offset, the palette
 * row, the frame record and the last sub-frame record or reload result (else the
 * value passed in). */
SpriteUpdateResult update_sprite_animation(ObjectSprite *sprite, u32 sub_frame_in) {
    u32 last_sub_frame = sub_frame_in;

    /* Count the current frame down; keep advancing while it has run out. */
    for (;;) {
        s32 time_left = sprite->AnimFrameTimer - 1;
        sprite->AnimFrameTimer = time_left;
        if (time_left >= 0) {
            break;
        }

        u32 frame_flags;
        if ((sprite->SpriteFlags2 & SPRITE_FLAG2_SUB_FRAME) == 0) {
            /* Plain frame list: step to the next entry. */
            u8 *frame = sprite->AnimFrameDataPtr;
            frame_flags = frame[FRAME_FLAGS];
            if ((frame_flags & FRAME_FLAG_END) == 0) {
                frame += FRAME_SIZE;
                sprite->AnimFrameDataPtr = frame;
                sprite->AnimFrameTimer = frame[FRAME_DURATION];
                sprite->FrameFlags = frame[FRAME_FLAGS];
                continue;
            }
        } else {
            /* Sub-frame list: step to the next record and point at its frame data. */
            AnimSubFrame *sub_frame = (AnimSubFrame *)sprite->AnimationSubFramePtr;
            last_sub_frame = (uintptr_t)sub_frame;
            frame_flags = sub_frame->Flags;
            if ((frame_flags & FRAME_FLAG_END) == 0) {
                sub_frame++;
                last_sub_frame = (uintptr_t)sub_frame;
                sprite->AnimationSubFramePtr = (Rec_get_shadow_offset_subframe *)sub_frame;
                u32 *frame_lists = (u32 *)resource_at(sprite->AnimationResourcePtr, sub_frame->FrameListOffset);
                sprite->AnimFrameDataPtr = resource_at(frame_lists, frame_lists[0]);
                sprite->AnimFrameTimer = sub_frame->Duration;
                sprite->FrameFlags = sub_frame->Flags;
                continue;
            }
        }

        /* End marker: reload the animation if asked, else hold for one more tick. */
        if (frame_flags & FRAME_FLAG_RELOAD) {
            last_sub_frame = load_animation_frame(sprite).subframe;
        } else {
            sprite->AnimFrameTimer = 1;
        }
    }

    /* Look up the current frame's record and take its palette row (high nibble). */
    u32 index = sprite->AnimFrameDataPtr[FRAME_INDEX];
    u32 table_offset = sprite->AnimationSubFramePtr->unk_0C;
    u32 *table = (u32 *)resource_at(sprite->AnimationResourcePtr, table_offset);
    u8 *record = resource_at(table, table[index]);
    u32 palette_row = record[RECORD_PALETTE_BYTE] >> 4;
    sprite->PaletteRowIndex = palette_row;

    SpriteUpdateResult result = {table_offset, palette_row, (uintptr_t)record, last_sub_frame,
                                 sprite_update_carry_overflow(record, table)};
    return result;
}

/* _sprite_update(r5 = sprite) -> r0, r1, r2, r3, flags */
Next _sprite_update(void) {
    SpriteUpdateResult regs = update_sprite_animation(G(ObjectSprite, R5), R3);
    R0 = regs.sub_frame_offset;
    R1 = regs.palette_row;
    R2 = regs.palette_record;
    R3 = regs.last_sub_frame;
    SET_FLAGS_ADD(regs.carry_overflow, regs.carry_overflow); /* C and V */
    SET_FLAGS_NZ(regs.palette_row);
    RETURN_TO_CALLER();
}

/* ── shellSortByKey ── */
enum {
    ENTRY_WORDS = 8,       /* one sortable entry is 8 words */
    FIRST_PUSH_WORDS = 5,  /* words the routine stacks first, at the top of its frame */
    SECOND_PUSH_WORDS = 4, /* words it stacks next, just below those */
    GAP_GROWTH = 3         /* gap sequence h' = 3h + 1 */
};

/* One record of the array being sorted (layout as this function uses it). */
typedef struct {
    s32 word[ENTRY_WORDS];
} SortEntry;

/* The sort's stack frame (layout as this function uses it). The key word index is not range-checked,
 * so an index past the entry reads the words that follow it here. */
typedef struct {
    SortEntry held; /* the entry being inserted */
    s32 heldKey;    /* its key */
    u32 secondPush[SECOND_PUSH_WORDS];
    u32 firstPush[FIRST_PUSH_WORDS];
} SortFrame;

/* The values the routine preserves on the stack while it sorts. */
typedef struct {
    u32 firstPush[FIRST_PUSH_WORDS];
    u32 secondPush[SECOND_PUSH_WORDS];
} SortSavedWords;

/* Copy one 32-byte entry, word by word. */
static void copy_entry(SortEntry *dst, const SortEntry *src) {
    for (u32 w = 0; w < ENTRY_WORDS; w++) {
        dst->word[w] = src->word[w];
    }
}

/* Fill the saved-word area of the stack frame. */
static void fill_saved_words(SortFrame *frame, const SortSavedWords *saved) {
    for (u32 w = 0; w < FIRST_PUSH_WORDS; w++) {
        frame->firstPush[w] = saved->firstPush[w];
    }
    for (u32 w = 0; w < SECOND_PUSH_WORDS; w++) {
        frame->secondPush[w] = saved->secondPush[w];
    }
}

/* Shell sort of `count` entries, ascending by the signed word at index `keyWord`.
 * Gap sequence 3h+1 (1, 4, 13, ...), largest gap that fits in count first. */
static void shell_sort_by_key(SortEntry *entries, s32 count, u32 keyWord, SortFrame *frame,
                              const SortSavedWords *saved) {
    fill_saved_words(frame, saved);

    s32 gap = 1;
    while (gap <= count) {
        gap = gap * GAP_GROWTH + 1;
    }
    gap /= GAP_GROWTH;

    for (; gap > 0; gap /= GAP_GROWTH) {
        for (s32 i = gap; i < count; i++) {
            /* Take entry i out, then shift larger earlier entries up by one gap. */
            copy_entry(&frame->held, &entries[i]);

            s32 j = i - gap;
            if (j >= 0) {
                frame->heldKey = frame->held.word[keyWord];
                while (j >= 0 && entries[j].word[keyWord] > frame->heldKey) {
                    copy_entry(&entries[j + gap], &entries[j]);
                    j -= gap;
                }
            }

            /* Drop the held entry into its slot. */
            copy_entry(&entries[j + gap], &frame->held);
        }
    }
}

/* The sort for C callers: nothing of the caller's is on its stack frame. */
void sort_entries_ascending(ChipSearchEntry *entries, s32 count, u32 key_index) {
    SortFrame frame;
    SortSavedWords saved = {0};
    shell_sort_by_key((SortEntry *)entries, count, key_index, &frame, &saved);
}

/* Entry: r0 = entry array, r1 = entry count, r2 = key word index.
 * SP is lowered over the sort as in the original: the held entry is on the guest stack, and an interrupt handler
 * pushes below SP. */
Next shellSortByKey(void) {
    SortSavedWords saved = {{R4, R5, R6, R7, LR}, {R8, R9, A_eToolkit, R12}};
    u32 entry_sp = SP;
    SP -= sizeof(SortFrame);
    shell_sort_by_key(G(SortEntry, R0), (s32)R1, R2, G(SortFrame, SP), &saved);
    SP = entry_sp;
    RETURN_TO_CALLER();
}

/* ── sprite_shellSortRecordsByField_3006A5E ── */
enum {
    SORT_RECORD_WORDS = 8, /* 32-byte records */
    SORT_GAP_GROWTH = 3,   /* gaps follow h = 3h + 1 */

    /* Layout of the original's stack frame, in words from its base. */
    SORT_SAVED_FIRST_WORD = 9, /* first of the registers saved on entry */
    SORT_SAVED_WORDS = 9,
    SORT_FRAME_WORDS = 18 /* from the frame base up to the caller's stack */
};

/* layout as this function uses it: a record of signed words, one of which is the sort key */
typedef struct {
    s32 words[SORT_RECORD_WORDS];
} SortRecord;

/* The caller's saved values, in the order they lie in the original's stack frame. */
typedef struct {
    u32 words[SORT_SAVED_WORDS];
} SortSavedRegs;

/* The key of the record being inserted. A key index past the end of the record
 * reads whatever follows it in the original's stack frame, or the caller's stack. */
static s32 held_key(const SortRecord *held, u32 keyIndex, const s32 *callerStack, const SortSavedRegs *saved) {
    if (keyIndex < SORT_RECORD_WORDS) {
        return held->words[keyIndex];
    }
    if (keyIndex >= SORT_SAVED_FIRST_WORD && keyIndex < SORT_FRAME_WORDS) {
        return saved->words[keyIndex - SORT_SAVED_FIRST_WORD];
    }
    /* the frame lies below the caller's stack, so the index may be negative */
    return callerStack[keyIndex - SORT_FRAME_WORDS];
}

/* Shell sort `count` 32-byte records at `records` into descending order of the signed
 * word at index `keyIndex`. Gaps follow 1, 4, 13, 40, ... */
static void shell_sort_records_by_field(SortRecord *records, s32 count, u32 keyIndex, const s32 *callerStack,
                                        SortSavedRegs saved) {
    s32 gap = 1;
    while (gap <= count) {
        gap = gap * SORT_GAP_GROWTH + 1;
    }

    for (gap /= SORT_GAP_GROWTH; gap > 0; gap /= SORT_GAP_GROWTH) {
        for (s32 i = gap; i < count; i++) {
            SortRecord held = records[i]; /* the record being inserted */

            /* shift records with smaller keys up by one gap */
            s32 j = i - gap;
            if (j >= 0) {
                s32 key = held_key(&held, keyIndex, callerStack, &saved);
                do {
                    if (records[j].words[keyIndex] >= key) {
                        break;
                    }
                    records[j + gap] = records[j];
                    j -= gap;
                } while (j >= 0);
            }

            records[j + gap] = held;
        }
    }
}

/* The sort for C callers, whose key index is always inside the record. */
void sort_entries_descending(ChipSearchEntry *entries, s32 count, u32 key_index) {
    shell_sort_records_by_field((SortRecord *)entries, count, key_index, NULL, (SortSavedRegs){0});
}

/* sprite_shellSortRecordsByField_3006A5E(r0 = records, r1 = count, r2 = key word index) */
Next sprite_shellSortRecordsByField_3006A5E(void) {
    shell_sort_records_by_field(G(SortRecord, R0), (s32)R1, R2, G(s32, SP),
                                (SortSavedRegs){{R8, R9, A_eToolkit, R12, R4, R5, R6, R7, LR}});
    RETURN_TO_CALLER();
}
