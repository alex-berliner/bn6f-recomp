/*
 * palette_effects.c — palette transition effects.
 *
 * Readable replacement for the routines at 0x3005EF0-0x3006028 (bn6f
 * asm38.s), which the original copied into IWRAM. getPalleteAndTransition
 * calls them through its effect table byte_8002450 with:
 *   r0 = effect colour       r2 = effect id * 4 (0..3)
 *   r6 = buffer size in bytes r7 = BGR555 palette buffer
 * Each entry is replaced by f(entry) from the last one down to the first.
 * getPalleteAndTransition only relies on r5 afterwards. The sprite code
 * tints palettes too, by calling tint_colors directly.
 */
#include "game.h"

enum {
    CHANNEL_MASK = 0x1F,
    CHANNEL_MAX = 0x1F,
    CHANNEL_CARRY_BITS = 0x8420, /* the bit above each 5-bit channel */
    CHANNEL_HIGH_BITS = 0x7BDE,  /* each channel without its lowest bit */
    CHANNEL_LOW_BITS = 0x3DEF    /* each channel without its highest bit */
};

/* Per-channel saturating add of two BGR555 colours: min(a + b, 31). The
 * carry out of each 5-bit channel is detected in parallel (bits 0x8420) and
 * widened to a 0x1F channel mask. */
static inline u32 bgr555_add_mask(u32 a, u32 b) {
    u32 carry = (((a & b) << 1) + ((a ^ b) & CHANNEL_HIGH_BITS)) & CHANNEL_CARRY_BITS;
    return (((carry << 16) >> 21) + CHANNEL_LOW_BITS) ^ CHANNEL_LOW_BITS;
}
static inline u32 bgr555_add_saturate(u32 a, u32 b, u32 mask) {
    return ((a + b) - mask) | mask;
}

/* Per-channel saturating subtract: max(b - a, 0), same parallel borrow trick. */
static inline u32 bgr555_sub_mask(u32 a, u32 b) {
    u32 borrow = (((a & ~b) << 1) + ((~b ^ a) & CHANNEL_HIGH_BITS)) & CHANNEL_CARRY_BITS;
    return (((borrow << 16) >> 21) + CHANNEL_LOW_BITS) ^ CHANNEL_LOW_BITS;
}
static inline u32 bgr555_sub_saturate(u32 a, u32 b, u32 mask) {
    return (b | mask) - (a | mask);
}

/* Move each channel of `c` toward 31 (white) by factor/16 of the distance. */
static inline u32 bgr555_lighten(u32 c, u32 fr, u32 fg, u32 fb) {
    u32 r = c & CHANNEL_MASK, g = (c >> 5) & CHANNEL_MASK, b = (c >> 10) & CHANNEL_MASK;
    u32 dr = (((CHANNEL_MAX - r) << 12) * fr) >> 16;
    u32 dg = (((CHANNEL_MAX - g) << 12) * fg) >> 16;
    u32 db = (((CHANNEL_MAX - b) << 12) * fb) >> 16;
    return c + (dr | (dg << 5) | (db << 10));
}

/* Move each channel of `c` toward 0 (black) by factor/16 of its value. */
static inline u32 bgr555_darken(u32 c, u32 fr, u32 fg, u32 fb) {
    u32 r = c & CHANNEL_MASK, g = (c >> 5) & CHANNEL_MASK, b = (c >> 10) & CHANNEL_MASK;
    u32 dr = ((r << 12) * fr) >> 16;
    u32 dg = ((g << 12) * fg) >> 16;
    u32 db = ((b << 12) * fb) >> 16;
    return c - (dr | (dg << 5) | (db << 10));
}

/* ── palette_addOrSubtractColor ── */
/* Effects 0/1: add a constant colour to each of the colours, or subtract it, each channel
 * stopping at its limit. */
IWRAM_THUMB void tint_colors(u32 color, bool subtract, u16 *colors, s32 byte_count) {
    for (s32 i = (byte_count >> 1) - 1; i >= 0; i--) {
        u32 entry = colors[i];
        u32 mask = subtract ? bgr555_sub_mask(color, entry) : bgr555_add_mask(color, entry);
        colors[i] = subtract ? bgr555_sub_saturate(color, entry, mask) : bgr555_add_saturate(color, entry, mask);
    }
}

/* palette_addOrSubtractColor(r0 = colour, r2 = effect id * 4, r6 = bytes, r7 = colours) -> r3 = its mask of carry
 * bits, r6 = its offset after the last colour: the sprite palette code hands both on */
Next palette_addOrSubtractColor(void) {
    tint_colors(R0, R2 != 0, G(u16, R7), R6);
    R3 = CHANNEL_CARRY_BITS;
    R6 = -sizeof(u16);
    RETURN_TO_CALLER();
}

/* ── palette_fadeTowardWhiteOrBlack ── */
enum {
    EFFECT_FADE_TO_BLACK = 3 * 4 /* effect id * 4; 2 * 4 fades toward white */
};

/* Effects 2/3: fade toward white / black with per-channel factors packed in
 * `factors` (red | green << 5 | blue << 10). */
IWRAM_THUMB void fade_colors(u32 factors, bool darken, u16 *colors, s32 byte_count) {
    u32 fr = factors & CHANNEL_MASK, fg = (factors >> 5) & CHANNEL_MASK, fb = (factors >> 10) & CHANNEL_MASK;

    for (s32 i = (byte_count >> 1) - 1; i >= 0; i--) {
        u32 entry = colors[i];
        colors[i] = darken ? bgr555_darken(entry, fr, fg, fb) : bgr555_lighten(entry, fr, fg, fb);
    }
}

/* palette_fadeTowardWhiteOrBlack(r0 = factors, r2 = effect id * 4, r6 = bytes, r7 = colours) */
Next palette_fadeTowardWhiteOrBlack(void) {
    fade_colors(R0, R2 == EFFECT_FADE_TO_BLACK, G(u16, R7), R6);
    RETURN_TO_CALLER();
}
