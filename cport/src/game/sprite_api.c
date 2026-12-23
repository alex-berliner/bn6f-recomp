/*
 * sprite_api.c — the object sprite API (bn6f sprite.s): update, flip,
 * palette, layer bits, palette upload, and the per-group marker.
 *
 * Drafted by Hyper GLM-5.3 Flash with tools/convert/farm.py (accepted on 40
 * calls captured from the original on the recorded routes, and random
 * inputs), reviewed and integrated by Claude; checked with the host
 * difftest, the CPU oracle and lockstep. Evidence per function: symbols/db.
 */
#include "game.h"
#include "runtime.h"
/* ── sprite_setPalette ── */
enum { OBJ_TYPE_AND_SPRITE_OFFSET = 0x02 };   /* bn6f include/structs/ObjectHeader.inc: high nibble = sprite struct offset / 16 */

/* sprite_update(r5 = object header, r4 = caller's saved register):
 * Dispatch to the per-type sprite updater. The high nibble of the header's
 * type/sprite-offset byte selects one of the 16-byte sprite records stored
 * inside the object; r5 is advanced to that record and _sprite_update is
 * called on it, with the record offset also passed in r3. r4 and r5 are
 * restored afterwards (the original pushes/pops them around the call), while
 * r0-r3, LR and the condition flags are handed back exactly as the callee
 * left them. */
SpriteUpdateResult update_sprite_animation(ObjectSprite *sprite, u32 r3);
u32 sprite_update_carry_overflow(const ObjectSprite *sprite, SpriteUpdateResult regs);

SpriteUpdateResult sprite_update_frame(ObjectHeader *header) {
    return update_sprite_animation(object_sprite(header), object_sprite_offset(header));
}

/* sprite_setFlip(r0 = flip mode, r5 = object header):
 * Applies the requested flip mode to an object's sprite. The sprite block
 * lives at header + (sprite-offset byte at header+0x02, rounded down to a
 * 16-byte boundary). The two flip bits (mask 0x30) are written into sprite
 * byte 0x13 and mirrored into sprite byte 0x16.
 * Leaves r0 = 0x30 (the flip mask), r1 = new byte 0x16 value,
 * r2 = extracted flip bits, r3 = pointer to the sprite block.
 * Flags: N/Z from the new byte 0x16 value, C from the carry-out of
 * "lsl flipMode, #4" (bit 28 of the flip mode), V from the sprite-address
 * addition "add r3, r3, r5" (the last instruction on this path that
 * affects V; the later ALU ops only overwrite N/Z/C). */
#define FLIP_BITS 0x30u

SpriteFlip set_sprite_flip(u32 flipMode, ObjectHeader *header) {
    ObjectSprite *sprite = object_sprite(header);
    u32 flags = (sprite->SpriteFlags3 & ~FLIP_BITS) | (flipMode << 4);
    sprite->SpriteFlags3 = flags;
    u8 *mirror = (u8 *)&sprite->CurFrame;        /* its low byte only */
    u32 frame = (*mirror & ~FLIP_BITS) | (flags & FLIP_BITS);
    *mirror = frame;
    return (SpriteFlip){ frame, flags & FLIP_BITS, (u32)(uintptr_t)sprite, (u32)(uintptr_t)sprite - (u32)(uintptr_t)header };
}

/* sprite_setPalette(r0 = palette index, r5 = object header):
 * The header's type/sprite-offset byte holds the sprite offset in its high
 * nibble; use it to find the sprite struct, then store the new palette index
 * there. Leaves r3 = sprite pointer and the flags from the pointer addition. */
/* Stores the palette index in the object's sprite; returns the sprite's offset from the object. */
u32 set_sprite_palette(u32 palette, ObjectHeader *header) {
    ObjectSprite *sprite = object_sprite(header);
    sprite->PaletteIndex = palette;
    return (u32)(uintptr_t)sprite - (u32)(uintptr_t)header;
}

Next sprite_setPalette(void) {
    u32 spriteOffset = set_sprite_palette(R0, G(ObjectHeader, R5));
    R3 = spriteOffset + R5;
    SET_FLAGS_ADD(spriteOffset, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_recordPaletteCountToGroupSlot_80028C0 ── */
/* sprite_recordPaletteCountToGroupSlot_80028C0(r0 = index):
 * Write the low byte of the value at dword_200F340 into byte_200F389[index].
 * Leaves r1 = value read, r2 = base address of byte_200F389. */
u32 record_palette_count(u32 slot) {
    u32 count = LD32(A_dword_200F340);
    ST8(0x0200F389u + slot, count);       /* byte_200F389 */
    return count;
}

Next sprite_recordPaletteCountToGroupSlot_80028C0(void) {
    R1 = record_palette_count(R0);
    R2 = 0x0200F389u;
    RETURN_TO_CALLER();
}
