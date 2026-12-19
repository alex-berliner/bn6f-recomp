/*
 * sprite_8002F2C.c: readable functions of bn6f sprite.s, from 0x08002F2C, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sprite_clearMosaic ── */
/* Clears the mosaic bit of a sprite sub-object. The sprite sub-object sits at
 * the object address plus the offset in the header's TypeAndSpriteOffset byte. */
#define SPRITE_MOSAIC_BIT 0x10

typedef struct {
    u32 mosaic_bit;         /* always the mosaic bit value */
    u32 flags;              /* sprite flags after the mosaic bit is cleared */
    u32 sprite_address;     /* address of the sprite sub-object */
} ClearMosaicResult;

static ClearMosaicResult clear_sprite_mosaic(ObjectHeader *header, u32 object_address) {
    ClearMosaicResult result;
    u32 sprite_address = object_address + object_sprite_offset(header);
    ObjectSprite *sprite = object_sprite(header);
    u8 flags = sprite->SpriteFlags & ~SPRITE_MOSAIC_BIT;

    sprite->SpriteFlags = flags;

    result.mosaic_bit = SPRITE_MOSAIC_BIT;
    result.flags = flags;
    result.sprite_address = sprite_address;
    return result;
}

/* sprite_clearMosaic(object) -> mosaic bit, sprite flags, sprite address */
Next sprite_clearMosaic(void) {
    ClearMosaicResult result = clear_sprite_mosaic(G(ObjectHeader, R5), R5);
    R0 = result.mosaic_bit;
    R1 = result.flags;
    R3 = result.sprite_address;
    RETURN_TO_CALLER();
}

/* ── obj_getSpriteFlag10AndRenderInfoHigh_8002F3E ── */
/* Results of obj_getSpriteFlag10AndRenderInfoHigh_8002F3E. */
typedef struct {
    u32 mosaic_high;    /* high byte of the render info's mosaic size */
    u32 sprite_flag10;  /* sprite flag 0x10 of the object's sprite (0 or 0x10) */
} SpriteFlagMosaic;

/* Bit 0x10 of the sprite's SpriteFlags byte. */
enum { SPRITE_FLAG10_MASK = 0x10 };

/* Finds the sprite that belongs to this object (its sprite offset is stored
 * in the high nibble of the header byte), reads its flag 0x10, and returns
 * the high byte of the toolkit's render info mosaic size. */
static SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object) {
    SpriteFlagMosaic result;

    /* The sprite block is found through the header's sprite offset. */
    ObjectSprite *sprite = object_sprite(object);
    result.sprite_flag10 = sprite->SpriteFlags & SPRITE_FLAG10_MASK;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u16 mosaic_size = render_info->MosaicSize;
    result.mosaic_high = (mosaic_size >> 8) & 0xFF;

    return result;
}

/* obj_getSpriteFlag10AndRenderInfoHigh_8002F3E(r0 = object, r10 = toolkit) -> r0, r2 */
Next obj_getSpriteFlag10AndRenderInfoHigh_8002F3E(void) {
    SpriteFlagMosaic result = read_sprite_flag10_and_mosaic_high(G(ObjectHeader, R0));
    R0 = result.mosaic_high;
    R2 = result.sprite_flag10;
    RETURN_TO_CALLER();
}

/* ── sprite_getFlip ── */
/* Flip bits of an object's current sprite frame (bits 4-5 of CurFrame).
 * The sprite struct lives at the object address plus the SpriteOffset
 * byte with its low nibble cleared. */
u32 get_sprite_flip_bits(u32 object_addr) {
    ObjectHeader *object = G(ObjectHeader, object_addr);
    u32 sprite_offset = object->SpriteOffset & 0xF0;
    ObjectSprite *sprite = G(ObjectSprite, object_addr + sprite_offset);
    u32 cur_frame = LD8((u32)(uintptr_t)sprite + oObjectSprite_CurFrame);
    return (cur_frame & 0x30) >> 4;
}

/* sprite_getFlip(r0 = object) -> r0 */
Next sprite_getFlip(void) {
    R0 = get_sprite_flip_bits(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_noShadow ── */
/* sprite_noShadow: set the sprite's shadow-off bit and clear bit 0 of SpriteFlags2.
 * The sprite block is found from the high nibble of the object's SpriteOffset
 * (times 16), added to the object pointer. */

#define SPRITE_FLAG2_NO_SHADOW   4      /* SpriteFlags2 bit 2: shadow off */

typedef struct {
    u32 flags;                 /* new SpriteFlags2 value, returned in R0 */
    ObjectSprite *sprite;      /* sprite block, returned in R3 */
    u32 spriteBlockOffset;     /* SpriteOffset high nibble * 16: the ADDS addend and its flags */
    u32 resultFlag;            /* value returned in R1 (always 1) */
} SpriteNoShadowResult;

static SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object) {
    SpriteNoShadowResult result;

    result.spriteBlockOffset = object_sprite_offset(object);
    result.sprite = object_sprite(object);

    result.flags = (result.sprite->SpriteFlags2 | SPRITE_FLAG2_NO_SHADOW) & ~1u;
    result.sprite->SpriteFlags2 = result.flags;

    result.resultFlag = 1;
    return result;
}

/* sprite_noShadow(r5 = object) -> r0 (new flags), r1 (1), r3 (sprite pointer), nz c v.
 * C and V come from the ADDS that forms the sprite pointer; N and Z come from the final BIC. */
Next sprite_noShadow(void) {
    SpriteNoShadowResult res = set_sprite_no_shadow(G(ObjectHeader, R5));
    R3 = (u32)res.sprite;   /* guest address of the sprite block */
    SET_FLAGS_ADD(res.spriteBlockOffset, R5);
    R0 = res.flags;
    R1 = res.resultFlag;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_setUnk0x2c ── */
/* Where a sprite slot was found: the object's sprite block address, and the
 * aligned sprite-block offset it was built from (the add's first operand). */
typedef struct {
    u32 sprite_addr;
    u32 sprite_offset;
} SpriteSlot;

/* Find the object's sprite block, store the script parameter in it, and
 * return the block's address together with the offset it was built from. */
static SpriteSlot store_script_param(ObjectHeader *header, u32 script_param) {
    u32 sprite_offset = object_sprite_offset(header);
    u32 sprite_addr = (u32)header + sprite_offset;
    object_sprite(header)->ScriptParam = script_param;
    return (SpriteSlot){ sprite_addr, sprite_offset };
}

/* sprite_setUnk0x2c(r0 = script param, r5 = object) -> r3, flags from the add */
Next sprite_setUnk0x2c(void) {
    SpriteSlot slot = store_script_param(G(ObjectHeader, R5), R0);
    R3 = slot.sprite_addr;
    SET_FLAGS_ADD(slot.sprite_offset, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_getUnk0x2c ── */
/* sprite_getUnk0x2c: 08002FB2-08002FBE THUMB, bn6f sprite.s:1683.
 * Reads the script parameter of the sprite that belongs to an object. The sprite
 * sits at the object address plus the high nibble of the header's type/sprite byte,
 * scaled by 16. The adapter sets C from that final add, as the original's ADDS does.
 * Returns the script parameter; C = carry out of (sprite offset + object). */
typedef struct {
    u32 scriptParam;   /* script parameter of the object's sprite */
    u32 spriteOffset;  /* sprite offset: operand of the address add, for the carry flag */
} SpriteScriptParam;

static SpriteScriptParam get_sprite_script_param(ObjectHeader *header) {
    u32 spriteOffset = object_sprite_offset(header);
    ObjectSprite *sprite = object_sprite(header);

    SpriteScriptParam result;
    result.scriptParam = sprite->ScriptParam;
    result.spriteOffset = spriteOffset;
    return result;
}

/* sprite_getUnk0x2c: inputs the object; outputs the script parameter, C flag */
Next sprite_getUnk0x2c(void) {
    SpriteScriptParam res = get_sprite_script_param(G(ObjectHeader, R5));
    R0 = res.scriptParam;
    SET_FLAGS_ADD(res.spriteOffset, R5);
    RETURN_TO_CALLER();
}

/* ── object_writeSubstructField30_8002FEC ── */
/* The high nibble of the object header's sprite offset byte is the byte offset
 * from the object to its sprite data, which is on a 16-byte boundary. */
#define SPRITE_OFFSET_MASK_object_writeSubstructField30_8002FEC 0xF0

/* Set the SpriteFlags4Ptr field of the object's sprite data. */
static void object_write_substruct_field30(u32 sprite_flags4, ObjectHeader *object) {
    u32 sprite_offset = object->SpriteOffset & SPRITE_OFFSET_MASK_object_writeSubstructField30_8002FEC;
    ObjectSprite *sprite = (ObjectSprite *)((u8 *)object + sprite_offset);
    sprite->SpriteFlags4Ptr = sprite_flags4;
}

/* object_writeSubstructField30_8002FEC(r0 = value, r5 = object base); no results.
 * Flags and r3 are clobbered, but callers don't rely on them. */
Next object_writeSubstructField30_8002FEC(void) {
    object_write_substruct_field30(R0, G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setSubEntryPaletteBank_800304A ── */
/* Result of sprite_setSubEntryPaletteBank_800304A: the offset mask, the sub-entry
 * address, and the two operands whose ADDS result reproduces the C and V flags. */
typedef struct {
    u32 offset_mask;
    u32 flag_a;
    u32 flag_b;
    u32 sub_entry_addr;
} PaletteBankResult;

#define SIGN_BIT_MASK         0x80000000u
#define SIGNED_MAX            0x7FFFFFFFu
#define ALL_BITS_SET          0xFFFFFFFFu
#define PALETTE_BANK_MASK     0x0F
#define PALETTE_BANK_SHIFT    4
#define BANK_CARRY_SHIFT      28

/* Pick operands a, b such that ADDS a, b leaves the wanted carry and overflow. */
static void flag_operands_for(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry) {
        if (overflow) {
            *a = SIGN_BIT_MASK;  *b = SIGN_BIT_MASK;  /* C=1, V=1 */
        } else {
            *a = ALL_BITS_SET;   *b = 1;              /* C=1, V=0 */
        }
    } else {
        if (overflow) {
            *a = SIGNED_MAX;     *b = 1;              /* C=0, V=1 */
        } else {
            *a = 0;              *b = 0;              /* C=0, V=0 */
        }
    }
}

/* Set the palette bank nibble (high nibble of OamAttributes) of the object's sprite
 * block (object_sprite()). The flags come from the ADDS that formed the sprite block's
 * address and from the LSL of the bank. object_addr is the numeric address of object. */
static PaletteBankResult set_sub_entry_palette_bank(u32 bank, ObjectHeader *object, u32 object_addr) {
    PaletteBankResult res;
    u32 offset = object_sprite_offset(object);
    u32 sub_entry_addr = offset + object_addr;
    ObjectSprite *sprite = object_sprite(object);

    /* Overflow of the ADDS that formed the sub-entry address (signed add). */
    bool overflow = ((((offset ^ sub_entry_addr) & (object_addr ^ sub_entry_addr)) >> 31) & 1) != 0;

    /* Carry comes from the bank value shifted left by 4. */
    bool carry = ((bank >> BANK_CARRY_SHIFT) & 1) != 0;

    /* Replace the high nibble of the palette byte with the bank nibble. */
    u32 old_byte = sprite->OamAttributes;
    u32 new_byte = (old_byte & PALETTE_BANK_MASK) | ((bank & PALETTE_BANK_MASK) << PALETTE_BANK_SHIFT);
    sprite->OamAttributes = new_byte;

    res.offset_mask = OBJECT_SPRITE_OFFSET_MASK;
    res.sub_entry_addr = sub_entry_addr;
    flag_operands_for(carry, overflow, &res.flag_a, &res.flag_b);
    return res;
}

/* sprite_setSubEntryPaletteBank_800304A(r0 = bank, r5 = object) -> r2, r3, flags C/V */
Next sprite_setSubEntryPaletteBank_800304A(void) {
    PaletteBankResult res = set_sub_entry_palette_bank(R0, G(ObjectHeader, R5), R5);
    R2 = res.offset_mask;
    R3 = res.sub_entry_addr;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── sprite_setSubRecordFieldA_8003060 ── */
/* The high nibble of the header's sprite offset byte locates the object's
 * sprite block, in 16-byte steps from the start of the object. */
enum { SPRITE_OFFSET_MASK = 0xF0 };

/* Stores value in the first of the extra bytes of the object's sprite block.
 * Returns the block's offset from the start of the object. */
static u32 set_sub_record_field_a(ObjectHeader *obj, u8 value) {
    u32 spriteOffset = obj->SpriteOffset & SPRITE_OFFSET_MASK;
    ObjectSprite *sprite = (ObjectSprite *)((u8 *)obj + spriteOffset);
    *(u8 *)&sprite->SpriteExtraBytes = value;   /* only the first byte is written */
    return spriteOffset;
}

/* sprite_setSubRecordFieldA_8003060(r0 = value, r5 = object) -> r3 = sprite block address, C/V from the add */
Next sprite_setSubRecordFieldA_8003060(void) {
    u32 spriteOffset = set_sub_record_field_a(G(ObjectHeader, R5), (u8)R0);
    R3 = spriteOffset + R5;
    SET_FLAGS_ADD(spriteOffset, R5);
    RETURN_TO_CALLER();
}

/* ── slotList_storeHalfwordAndClearField_800306C ── */
/* Header byte at slot+2 holds the slot's pool index in its high nibble.
 * Returns the entry base: slot plus that nibble with the low 4 bits cleared. */
static u32 slot_entry_base(u32 slot) {
    u8 header = LD8(slot + 2);
    return slot + (header & 0xF0);
}

/* Store a halfword at entry+8 and zero the 32-bit field at entry+0x24. */
static void slot_store_halfword_and_clear_field(u16 value, u32 slot) {
    u32 entry = slot_entry_base(slot);
    ST16(entry + 8, value);
    ST32(entry + 0x24, 0);
}

/* slotList_storeHalfwordAndClearField_800306C (0800306C): r0 = halfword value, r5 = slot.
 * Clobbers r0 and r3; no outputs and no flags. */
Next slotList_storeHalfwordAndClearField_800306C(void) {
    slot_store_halfword_and_clear_field((u16)R0, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordinates ── */
/* sprite_setCoordinates: 0800307C-0800308A THUMB, bn6f sprite.s:1849 */

/* Byte offset within the sprite structure whose high nibble selects a
 * 16-byte-aligned sub-block. */
#define SPRITE_SELECTOR_OFFSET  2
/* Offsets of the X and Y coordinate halfwords within that sub-block. */
#define SPRITE_X_OFFSET         0xC
#define SPRITE_Y_OFFSET         0xE

typedef struct {
    u32 block;   /* sprite base + aligned sub-block offset (the new r3) */
    u32 offset;  /* aligned sub-block offset before the base is added */
} SpriteBlock;

/* Store the X and Y coordinates into the sprite's selected sub-block. */
static SpriteBlock set_sprite_coordinates(u32 x, u32 y, u32 sprite_addr) {
    BattleObject *sprite = G(BattleObject, sprite_addr);
    u32 selector = sprite->SpriteOffset;
    u32 offset = (selector >> 4) << 4;   /* clear the low nibble */
    u32 block = offset + sprite_addr;

    ST16(block + SPRITE_X_OFFSET, (u16)x);
    ST16(block + SPRITE_Y_OFFSET, (u16)y);

    SpriteBlock result = { block, offset };
    return result;
}

/* sprite_setCoordinates(r0 = x, r1 = y, r5 = sprite) -> r3 */
Next sprite_setCoordinates(void) {
    SpriteBlock block = set_sprite_coordinates(R0, R1, R5);
    R3 = block.block;
    SET_FLAGS_ADD(block.offset, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_addCoordinates ── */
/* sprite_addCoordinates: 0800308A-080030A8 THUMB, bn6f sprite.s:1860 */
#define SPRITE_BLOCK_SELECT_OFS 2    /* byte whose high nibble picks the sprite block */
#define SPRITE_X_OFS            0xC  /* signed 16-bit X position */
#define SPRITE_Y_OFS            0xE  /* signed 16-bit Y position */

/* Adds (dx, dy) to the X/Y position of the sprite block that obj selects.
 * The block is found by taking the high nibble of the byte at obj+2 and
 * adding it (as a multiple of 16) to obj. Returns the new X position. */
u32 sprite_add_coordinates(u32 dx, u32 dy, u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 block = obj_addr + (obj->SpriteOffset & 0xF0);

    u32 new_x = dx + LDS16(block + SPRITE_X_OFS);
    ST16(block + SPRITE_X_OFS, new_x);

    u32 new_y = dy + LDS16(block + SPRITE_Y_OFS);
    ST16(block + SPRITE_Y_OFS, new_y);

    return new_x;
}

/* sprite_addCoordinates(r0 = dx, r1 = dy, r5 = sprite object) -> r0 = new X */
Next sprite_addCoordinates(void) {
    R0 = sprite_add_coordinates(R0, R1, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_getCoordinates ── */
/* sprite_getCoordinates: returns the sprite's X/Y (signed 16-bit) and the
 * base pointer it read them from. The base is the sprite struct address with
 * the low nibble of the byte at +2 cleared (r3 = r5 + (byte & 0xF0)). */
typedef struct {
    u32 base; /* r3 */
    s32 x;    /* r0 */
    s32 y;    /* r1 */
} SpriteCoords;

static SpriteCoords sprite_get_coordinates(u32 sprite_addr) {
    BattleObject *sprite = G(BattleObject, sprite_addr);
    SpriteCoords c;
    u32 flags_byte = sprite->SpriteOffset;

    c.base = sprite_addr + (flags_byte & 0xF0);  /* lsr #4 / lsl #4 clears the low nibble */
    c.x = LDS16(c.base + 0xC);         /* signed halfword at +0xC */
    c.y = LDS16(c.base + 0xE);         /* signed halfword at +0xE */
    return c;
}

/* sprite_getCoordinates(r5 = sprite) -> r0 = X, r1 = Y, r3 = base */
Next sprite_getCoordinates(void) {
    SpriteCoords c = sprite_get_coordinates(R5);
    R0 = (u32)c.x;
    R1 = (u32)c.y;
    R3 = c.base;
    RETURN_TO_CALLER();
}

/* ── sprite_getShadowOffsetForFrame_80030BA ── */
/* Shadow offset entry is a 5-byte record: flag byte + signed X/Y at +1, +2.
 * A flag of 0xFF terminates the list. */

struct ShadowOffset { s32 x; s32 y; };

/* Walk the per-frame shadow offset table for the given sprite object
 * and return the (X,Y) shadow at target_frame, or (0,0) at the sentinel. */
static struct ShadowOffset get_shadow_offset(u32 sprite_object_addr, u32 target_frame) {
    ObjectHeader *sprite_object = G(ObjectHeader, sprite_object_addr);
    ObjectSprite *sprite_data = object_sprite(sprite_object);

    /* Index into the animation-resource table by current anim frame. */
    u32 frame_data = sprite_data->AnimFrameDataPtr;
    u32 frame_idx  = LD8(frame_data) << 2;  /* byte → word-array offset */

    /* Base address = resource_ptr + subframe offset + frame entry (relative ptr). */
    u32 subframe  = sprite_data->AnimationSubFramePtr;
    u32 sub_off   = LD32(subframe + 0xC);
    u32 resource  = sprite_data->AnimationResourcePtr + sub_off;
    u32 entry     = resource + LD32(resource + frame_idx);

    /* Each shadow record is 5 bytes; scan until sentinel or target frame. */
    for (u32 i = 0; ; i++, entry += 5) {
        u8 flag = LD8(entry);
        if (flag == 0xFF)
            return (struct ShadowOffset){ 0, 0 };
        if (i == target_frame)
            return (struct ShadowOffset){ LDS8(entry + 1), LDS8(entry + 2) };
    }
}

/* sprite_getShadowOffsetForFrame_80030BA(r0 = sprite object, r1 = frame index) -> r0, r1 */
Next sprite_getShadowOffsetForFrame_80030BA(void) {
    struct ShadowOffset res = get_shadow_offset(R0, R1);
    R0 = (u32)res.x;
    R1 = (u32)res.y;
    RETURN_TO_CALLER();
}
