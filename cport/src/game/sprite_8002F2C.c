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


ClearMosaicResult clear_sprite_mosaic(ObjectHeader *header, u32 object_address) {
    ClearMosaicResult result;
    u32 sprite_address = object_address + object_sprite_offset(header);
    ObjectSprite *sprite = object_sprite(header);
    u8 flags = sprite->OamModeFlags & ~SPRITE_MOSAIC_BIT;

    sprite->OamModeFlags = flags;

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

/* Bit 0x10 of the sprite's SpriteFlags byte. */
enum { SPRITE_FLAG10_MASK = 0x10 };

/* Finds the sprite that belongs to this object (its sprite offset is stored
 * in the high nibble of the header byte), reads its flag 0x10, and returns
 * the high byte of the toolkit's render info mosaic size. */
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object) {
    SpriteFlagMosaic result;

    /* The sprite block is found through the header's sprite offset. */
    ObjectSprite *sprite = object_sprite(object);
    result.sprite_flag10 = sprite->OamModeFlags & SPRITE_FLAG10_MASK;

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

/* ── sprite_setFlip ── */
/* Bits 4-5 of SpriteFlags3 and CurFrame hold the sprite's flip state. */
#define SPRITE_FLIP_BITS 0x30

/* CurFrame is a halfword; its high byte belongs to another field and is kept as it is. */
#define CUR_FRAME_HIGH_BYTE_MASK 0xFF00


/* Set the flip state of an object's sprite.
 * flipMode is shifted into bits 4-5: bit 0 and bit 1 select the two flips. */
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object) {
    SpriteFlipResult result;
    ObjectHeader *header = (ObjectHeader *)object;

    /* The high nibble of SpriteOffset gives where the sprite data sits within the object. */
    u32 offset = object_sprite_offset(header);
    u32 sprite = offset + object;
    ObjectSprite *sprite_block = object_sprite(header);

    u32 flags = sprite_block->OamFlipAffine;
    flags = (flags & ~SPRITE_FLIP_BITS) | (flipMode << 4);
    sprite_block->OamFlipAffine = flags;

    /* Mirror the new flip bits into the current frame byte (low byte of CurFrame). */
    u32 flip = flags & SPRITE_FLIP_BITS;
    u16 frame_word = sprite_block->CurFrame;
    u32 frame = ((frame_word & 0xFF) & ~SPRITE_FLIP_BITS) | flip;
    sprite_block->CurFrame = (frame_word & CUR_FRAME_HIGH_BYTE_MASK) | frame;

    result.frame = frame;
    result.flip = flip;
    result.sprite = sprite;
    result.carry = ((flipMode >> 28) & 1) != 0;
    result.overflow = ((~(offset ^ object) & (offset ^ sprite)) >> 31) != 0;
    return result;
}

/* sprite_setFlip(r0 = flip mode, r5 = object) -> r0, r1, r2, r3, nz, c, v */
Next sprite_setFlip(void) {
    SpriteFlipResult r = set_sprite_flip_sprite_setFlip(R0, R5);
    R0 = SPRITE_FLIP_BITS;
    R2 = r.flip;
    R3 = r.sprite;
    SET_FLAGS_NZ(R1 = r.frame);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── sprite_getFlip ── */
enum {
    SPRITE_FRAME_FLIP_MASK = 0x30,
    SPRITE_FRAME_FLIP_SHIFT = 4
};

/* Return the horizontal and vertical flip bits of the current sprite frame. */
u32 get_sprite_flip_bits(BattleObject *object_addr) {
    ObjectHeader *object = (ObjectHeader *)(uintptr_t)object_addr;
    ObjectSprite *sprite = object_sprite(object);
    u8 frame = *&sprite->CurFrame;
    return (frame & SPRITE_FRAME_FLIP_MASK) >> SPRITE_FRAME_FLIP_SHIFT;
}

/* sprite_getFlip(r0 = object) -> r0 */
Next sprite_getFlip(void) {
    R0 = get_sprite_flip_bits(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── sprite_noShadow ── */
/* sprite_noShadow: set the sprite's shadow-off bit and clear bit 0 of SpriteFlags2.
 * The sprite block is found from the high nibble of the object's SpriteOffset
 * (times 16), added to the object pointer. */

#define SPRITE_FLAG2_NO_SHADOW   4      /* SpriteFlags2 bit 2: shadow off */


SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object) {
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

/* Find the object's sprite block, store the script parameter in it, and
 * return the block's address together with the offset it was built from. */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param) {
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
/* sprite_getUnk0x2c: 08002FB2-08002FBE THUMB, bn6f sprite.s:1683. Reads the script parameter of the
 * sprite that belongs to an object. The sprite sits at the object address plus the high nibble of the
 * header's type/sprite byte, scaled by 16. Returns the script parameter; C = carry out of (sprite
 * offset + object). */

SpriteScriptParam get_sprite_script_param(ObjectHeader *header) {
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
    RETURN_TO_CALLER();
}

/* ── sprite_setBitFromTopAt2C_8002FBE ── */
/* The object's sprite block starts at the offset given by the high nibble of
 * its SpriteOffset byte. */
#define SPRITE_BLOCK_OFFSET_MASK 0xF0
#define WORD_TOP_BIT 0x80000000u
#define WORD_BITS 32

/* Sets one bit in the 32-bit word at +0x2C of the object's sprite block.
 * Bit `shift` counts from the top: shift 0 sets bit 31, shift 31 sets bit 0,
 * and shifts of 32 or more leave the word unchanged. Only the low byte of
 * `shift` is used. */
static void set_bit_in_sub_object(ObjectHeader *obj, u32 shift) {
    Rec_set_bit_in_sub_object_sub *sprite =
        (Rec_set_bit_in_sub_object_sub *)((u8 *)obj + (obj->SpriteOffset & SPRITE_BLOCK_OFFSET_MASK));
    u32 shift_amount = shift & 0xFF;
    u32 bit = (shift_amount >= WORD_BITS) ? 0 : (WORD_TOP_BIT >> shift_amount);
    sprite->unk_2C |= bit;
}

/* sprite_setBitFromTopAt2C_8002FBE(r0 = bit index, r5 = object) */
Next sprite_setBitFromTopAt2C_8002FBE(void) {
    set_bit_in_sub_object(G(ObjectHeader, R5), R0);
    RETURN_TO_CALLER();
}

/* ── sprite_clearBitInWord2C_8002FD4 ── */
/* SPRITE_OFFSET_MASK_sub_8002FD4: the high nibble of the object's SpriteOffset byte is the
 * byte offset from the object to its sprite block.
 * SPRITE_FLAG_COUNT: number of bits in the sprite block's flag word.
 * FIRST_SPRITE_FLAG: flag number 0 is the top bit of that word. */
#define SPRITE_OFFSET_MASK_sub_8002FD4 0xF0
#define SPRITE_FLAG_COUNT 32
#define FIRST_SPRITE_FLAG 0x80000000u

/* Clear one flag in the sprite block of the object. The flag is selected by the
 * low byte of flag_index, counted from the top of the word. An index of 32 or
 * more gives an empty mask, so the word is written back unchanged. */
static void clear_sub_block_flag(ObjectHeader *obj, u32 flag_index) {
    Rec_clear_sub_block_flag_sub_block *sprite =
        (Rec_clear_sub_block_flag_sub_block *)((u8 *)obj + (obj->SpriteOffset & SPRITE_OFFSET_MASK_sub_8002FD4));
    u32 shift = flag_index & 0xFF;
    u32 mask = 0;

    if (shift < SPRITE_FLAG_COUNT)
        mask = FIRST_SPRITE_FLAG >> shift;

    sprite->unk_2C &= ~mask;
}

/* sprite_clearBitInWord2C_8002FD4(r0 = bit index, r5 = object) -> no results */
Next sprite_clearBitInWord2C_8002FD4(void) {
    clear_sub_block_flag(G(ObjectHeader, R5), R0);
    RETURN_TO_CALLER();
}

/* ── object_writeSubstructField30_8002FEC ── */
/* The high nibble of the object header's sprite offset byte is the byte offset
 * from the object to its sprite data, which is on a 16-byte boundary. */
#define SPRITE_OFFSET_MASK_object_writeSubstructField30_8002FEC 0xF0

/* Set the SpriteFlags4Ptr field of the object's sprite data. */
void object_write_substruct_field30(u32 sprite_flags4, ObjectHeader *object) {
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

/* ── sprite_clearWordAt34ByByte2HighNibble_8002FF8 ── */
enum {
    SPRITE_BLOCK_OFFSET_MASK_sub_8002FF8 = 0xF0, /* high nibble of SpriteOffset: byte offset of the sprite block in the object */
};

/* Clears the 32-bit word at +0x34 of an object's sprite block. The block
 * starts at the 16-byte-aligned offset from the object base that is given
 * by the high nibble of the header's SpriteOffset byte. */
static void clear_sprite_subslot_field(ObjectHeader *object) {
    Rec_clear_sprite_subslot_field_subslot *sprite_block =
        (Rec_clear_sprite_subslot_field_subslot *)((u8 *)object + (object->SpriteOffset & SPRITE_BLOCK_OFFSET_MASK_sub_8002FF8));
    sprite_block->unk_34 = 0;
}

/* sprite_clearWordAt34ByByte2HighNibble_8002FF8(r5 = object) -> nothing; clears the sprite block word, leaves r5 unchanged */
Next sprite_clearWordAt34ByByte2HighNibble_8002FF8(void) {
    clear_sprite_subslot_field(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setField0x3Bit5 ── */
/* sprite_setField0x3Bit5 (08003006): set bit 5 of SpriteFlags2 on the
 * sprite block that belongs to this object. */

#define SPRITE_FLAGS2_BIT5 (1 << 5)

SpriteFlagsResult_sprite_setField0x3Bit5 set_sprite_flags2_bit5(ObjectHeader *object) {
    SpriteFlagsResult_sprite_setField0x3Bit5 result;

    result.sprite = object_sprite(object);
    result.mask = SPRITE_FLAGS2_BIT5;
    result.flags = result.sprite->SpriteFlags2 | result.mask;
    result.sprite->SpriteFlags2 = result.flags;
    return result;
}

Next sprite_setField0x3Bit5(void) {
    SpriteFlagsResult_sprite_setField0x3Bit5 result = set_sprite_flags2_bit5(G(ObjectHeader, R5));
    R1 = result.mask;
    R3 = (u32)(uintptr_t)result.sprite;
    RETURN_TO_CALLER();
}

/* ── sprite_clearSlotFlag20_8003018 ── */
enum {
    SPRITE_FLAG_CLEARED_HERE = 0x20 /* bit of the sprite's flags byte that this function turns off */
};

/* Clears one bit of the flags byte (+3) in the object's sprite. The object is
 * viewed as an array of 16-byte records; the high nibble of its byte +2 is the
 * index of the record that holds the sprite. */
static void clear_subrecord_flag_20(Rec_clear_subrecord_flag_20_object *object) {
    u32 sprite_slot = object->unk_02 >> 4;

    object[sprite_slot].unk_03 &= ~SPRITE_FLAG_CLEARED_HERE;
}

/* sprite_clearSlotFlag20_8003018(r5 = object) -> no results */
Next sprite_clearSlotFlag20_8003018(void) {
    clear_subrecord_flag_20(G(Rec_clear_subrecord_flag_20_object, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setCurFrameBits0CAndFlags2Bit40_800302A ── */
enum {
    CUR_FRAME_FIELD_SHIFT = 2,
    CUR_FRAME_FIELD_MASK = 0x0C,          /* bits 2-3 of CurFrame's low byte */
    SPRITE_FLAGS2_FRAME_FIELD_SET = 0x40  /* set whenever that field is written */
};

/* Sets the 2-bit field (bits 2-3) of the object's sprite CurFrame from the low
 * bits of field, then flags this in SpriteFlags2. Only CurFrame's low byte is
 * read and written. */
static void set_object_sprite_state(u32 field, ObjectHeader *object) {
    ObjectSprite *sprite = object_sprite(object);
    u8 *cur_frame_low = (u8 *)&sprite->CurFrame;

    *cur_frame_low = (*cur_frame_low & ~CUR_FRAME_FIELD_MASK) | (field << CUR_FRAME_FIELD_SHIFT);
    sprite->SpriteFlags2 |= SPRITE_FLAGS2_FRAME_FIELD_SET;
}

/* sprite_setCurFrameBits0CAndFlags2Bit40_800302A(r0 = field, r5 = object) -> nothing (r0-r3 clobbered) */
Next sprite_setCurFrameBits0CAndFlags2Bit40_800302A(void) {
    set_object_sprite_state(R0, G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setSubEntryPaletteBank_800304A ── */

#define SIGN_BIT_MASK         0x80000000u
#define SIGNED_MAX            0x7FFFFFFFu
#define ALL_BITS_SET          0xFFFFFFFFu
#define PALETTE_BANK_MASK     0x0F
#define PALETTE_BANK_SHIFT    4
#define BANK_CARRY_SHIFT      28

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

/* Set the palette bank nibble (high nibble of OamAttributes) of the object's sprite block
 * (object_sprite()). object_addr is the numeric address of object. */
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object, u32 object_addr) {
    PaletteBankResult res;
    u32 offset = object_sprite_offset(object);
    u32 sub_entry_addr = offset + object_addr;
    ObjectSprite *sprite = object_sprite(object);

    bool overflow = ((((offset ^ sub_entry_addr) & (object_addr ^ sub_entry_addr)) >> 31) & 1) != 0;

    /* Carry comes from the bank value shifted left by 4. */
    bool carry = ((bank >> BANK_CARRY_SHIFT) & 1) != 0;

    /* Replace the high nibble of the palette byte with the bank nibble. */
    u32 old_byte = sprite->OamPalettePriority;
    u32 new_byte = (old_byte & PALETTE_BANK_MASK) | ((bank & PALETTE_BANK_MASK) << PALETTE_BANK_SHIFT);
    sprite->OamPalettePriority = new_byte;

    res.offset_mask = OBJECT_SPRITE_OFFSET_MASK;
    res.sub_entry_addr = sub_entry_addr;
    flag_operands_for(carry, overflow, &res.flag_a, &res.flag_b);
    return res;
}

Next sprite_setSubEntryPaletteBank_800304A(void) {
    PaletteBankResult res = set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(R0, G(ObjectHeader, R5), R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setSubRecordFieldA_8003060 ── */
/* The high nibble of the header's sprite offset byte locates the object's
 * sprite block, in 16-byte steps from the start of the object. */
enum { SPRITE_OFFSET_MASK = 0xF0 };

/* Stores value in the first of the extra bytes of the object's sprite block.
 * Returns the block's offset from the start of the object. */
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value) {
    u32 spriteOffset = obj->SpriteOffset & SPRITE_OFFSET_MASK;
    ObjectSprite *sprite = (ObjectSprite *)((u8 *)obj + spriteOffset);
    *(u8 *)&sprite->SpriteExtraBytes = value;   /* only the first byte is written */
    return spriteOffset;
}

/* sprite_setSubRecordFieldA_8003060(r0 = value, r5 = object) -> r3 = sprite block address, C/V from the add */
Next sprite_setSubRecordFieldA_8003060(void) {
    u32 spriteOffset = set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(G(ObjectHeader, R5), (u8)R0);
    R3 = spriteOffset + R5;
    RETURN_TO_CALLER();
}

/* ── slotList_storeHalfwordAndClearField_800306C ── */
enum {
    SLOT_SELECTOR_MASK = 0xF0
};

/* The selector's high nibble gives the byte offset of the selected slot. */
static Rec_slot_store_halfword_and_clear_field_entry *slot_entry_base(Rec_slot_entry_base_slot *slot) {
    u8 offset = slot->unk_02 & SLOT_SELECTOR_MASK;
    return (Rec_slot_store_halfword_and_clear_field_entry *)((u8 *)slot + offset);
}

/* Store the selected slot's halfword and clear the wider field beyond it. */
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot) {
    Rec_slot_entry_base_slot *header = (Rec_slot_entry_base_slot *)(uintptr_t)slot;
    Rec_slot_store_halfword_and_clear_field_entry *entry = slot_entry_base(header);

    entry->unk_08 = value;
    entry->unk_24 = 0;
}

Next slotList_storeHalfwordAndClearField_800306C(void) {
    slot_store_halfword_and_clear_field(R0, G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordinates ── */
/* sprite_setCoordinates: 0800307C-0800308A THUMB, bn6f sprite.s:1849 */

/* One 16-byte sub-entry of a sprite structure, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u16 X;
    u16 Y;
} SpriteSubBlock;

/* Store the X and Y coordinates into the sprite's selected sub-block. The high
 * nibble of the sprite offset byte is the number of that sub-block. */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite) {
    u32 index = sprite->SpriteOffset >> 4;
    SpriteSubBlock *block = &((SpriteSubBlock *)sprite)[index];

    block->X = x;
    block->Y = y;

    SpriteBlock result = { (uintptr_t)block, index * sizeof(SpriteSubBlock) };
    return result;
}

/* Set a sprite's coordinates; also hands back the sub-block's address. */
Next sprite_setCoordinates(void) {
    SpriteBlock block = set_sprite_coordinates(R0, R1, G(BattleObject, R5));
    R3 = block.block;
    SET_FLAGS_ADD(block.offset, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_addCoordinates ── */
/* sprite_addCoordinates: 0800308A-080030A8 THUMB, bn6f sprite.s:1860 */

/* Adds (dx, dy) to the X/Y position of the sprite block that obj selects.
 * The high nibble of the object's sprite offset byte picks one of the
 * 16-byte blocks counted from the start of the object.
 * Returns the new X position. */
u32 sprite_add_coordinates(u32 dx, u32 dy, BattleObject *obj) {
    Rec_sprite_add_coordinates_block *blocks = (Rec_sprite_add_coordinates_block *)obj;
    Rec_sprite_add_coordinates_block *block = &blocks[obj->SpriteOffset >> 4];

    /* positions are signed 16-bit */
    u32 new_x = dx + (s16)block->unk_0C;
    block->unk_0C = new_x;

    u32 new_y = dy + (s16)block->unk_0E;
    block->unk_0E = new_y;

    return new_x;
}

/* sprite_addCoordinates(r0 = dx, r1 = dy, r5 = sprite object) -> r0 = new X */
Next sprite_addCoordinates(void) {
    R0 = sprite_add_coordinates(R0, R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_getCoordinates ── */
/* sprite_getCoordinates: returns the sprite's X/Y (signed 16-bit) and the
 * position block it read them from. The blocks are counted from the start of
 * the sprite struct; the high nibble of its SpriteOffset byte selects one. */

SpriteCoords sprite_get_coordinates(BattleObject *sprite) {
    SpriteCoords coords;
    Rec_SpriteCoords_base *blocks = (Rec_SpriteCoords_base *)sprite;

    coords.base = &blocks[sprite->SpriteOffset >> 4];
    coords.x = coords.base->unk_0C;
    coords.y = coords.base->unk_0E;
    return coords;
}

/* sprite_getCoordinates(r5 = sprite) -> r0 = X, r1 = Y, r3 = base */
Next sprite_getCoordinates(void) {
    SpriteCoords c = sprite_get_coordinates(G(BattleObject, R5));
    R0 = (u32)c.x;
    R1 = (u32)c.y;
    R3 = (u32)(uintptr_t)c.base;
    RETURN_TO_CALLER();
}

/* ── sprite_getShadowOffsetForFrame_80030BA ── */
/* Shadow offset record, layout as this function uses it: a list of these ends
 * with a record whose flag is SHADOW_LIST_END. */
typedef struct ShadowRecord {
    u8 flag;
    s8 x;
    s8 y;
    u8 pad_03[2];
} ShadowRecord;

enum {
    SHADOW_LIST_END = 0xFF
};

/* Walk the shadow offset list of the sprite's current animation frame and return
 * the (X,Y) shadow offset of record target_frame, or (0,0) if the list ends first. */
struct ShadowOffset get_shadow_offset(ObjectHeader *sprite_object, u32 target_frame) {
    ObjectSprite *sprite_data = object_sprite(sprite_object);

    u8 *frame_data = sprite_data->AnimFrameDataPtr;
    u8 frame_index = *frame_data;

    /* The shadow data sits inside the animation resource and starts with a table of
     * per-frame list positions, relative to the table itself. */
    Rec_get_shadow_offset_subframe *subframe = sprite_data->AnimationSubFramePtr;
    u32 table_offset = subframe->unk_0C;
    const u8 *shadow_data = sprite_data->AnimationResourcePtr + table_offset;
    const u32 *list_offsets = (const u32 *)shadow_data;
    const ShadowRecord *record = (const ShadowRecord *)(shadow_data + list_offsets[frame_index]);

    for (u32 i = 0; ; i++, record++) {
        if (record->flag == SHADOW_LIST_END)
            return (struct ShadowOffset){ 0, 0 };
        if (i == target_frame)
            return (struct ShadowOffset){ record->x, record->y };
    }
}

/* sprite_getShadowOffsetForFrame_80030BA(r0 = sprite object, r1 = frame index) -> r0, r1 */
Next sprite_getShadowOffsetForFrame_80030BA(void) {
    struct ShadowOffset res = get_shadow_offset(G(ObjectHeader, R0), R1);
    R0 = (u32)res.x;
    R1 = (u32)res.y;
    RETURN_TO_CALLER();
}
