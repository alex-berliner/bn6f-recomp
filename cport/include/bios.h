/* bios.h: the BIOS calls as C functions (no guest registers), for typed code. Every BIOS service the game uses has one:
 *
 *   Div                 bios_divide          quotient, remainder and size of the quotient
 *   Sqrt                bios_square_root
 *   ArcTan2             bios_arctan2
 *   CpuSet, CpuFastSet  bios_cpu_set, bios_cpu_fast_set
 *   LZ77UnCompWram      bios_lz77_unpack         writes bytes; returns where the unpacked data ends
 *   LZ77UnCompVram      bios_lz77_unpack_vram    writes halfwords
 *
 * On the GBA they are the BIOS's own (`swi`); in the function test, in a portable build and with -DSWI_IN_C the same in C,
 * with the results of runtime/swi.c. CONTROL is the BIOS's: the unit count, bit 24 for a fill (the source stays), and for
 * CpuSet bit 26 for words instead of halfwords (GBATEK, "BIOS Memory Copy"). */
#ifndef BIOS_H
#define BIOS_H

#define BIOS_COUNT_MASK   0x1FFFFFu
#define BIOS_FIXED_SOURCE (1u << 24)
#define BIOS_WORDS        (1u << 26)

/* What CpuSet leaves in r3 (for the register adapters): its return point in the BIOS. */
#define BIOS_CPU_SET_RETURN 0x170u

/* What Div leaves: the quotient rounded towards zero, the remainder with the numerator's sign, the quotient's size. */
typedef struct {
    s32 quotient;
    s32 remainder;
    u32 magnitude;
} BiosDivision;

#if !defined(TARGET_GBA) || defined(SWI_IN_C)
/* The BIOS copies nothing out of its own memory. */
static inline bool bios_refuses_source(const void *src) {
    return (u32)(uintptr_t)src < 0x02000000u;
}
static inline void bios_cpu_set(const void *src, u32 dest, u32 control) {
    if (bios_refuses_source(src))
        return;
    u32 count = control & BIOS_COUNT_MASK, step = control & BIOS_FIXED_SOURCE ? 0 : 1;
    if (control & BIOS_WORDS) {
        const u32 *from = src;
        for (u32 *to = (u32 *)(uintptr_t)(dest & ~3u); count--; from += step)
            *to++ = *from;
    } else {
        const u16 *from = src;
        for (u16 *to = (u16 *)(uintptr_t)(dest & ~1u); count--; from += step)
            *to++ = *from;
    }
}
static inline void bios_cpu_fast_set(const void *src, u32 dest, u32 control) {
    u32 count = ((control & BIOS_COUNT_MASK) + 7) & ~7u;           /* whole blocks of 8 words */
    bios_cpu_set(src, dest, (control & BIOS_FIXED_SOURCE) | BIOS_WORDS | count);
}
static inline BiosDivision bios_divide(s32 numerator, s32 denominator) {
    if (denominator == 0)                                          /* the real one all but hangs; as runtime/swi.c */
        return (BiosDivision){ numerator < 0 ? -1 : 1, numerator, 1 };
    if (denominator == -1)                                         /* C leaves the smallest number / -1 undefined */
        return (BiosDivision){ (s32)-(u32)numerator, 0, numerator < 0 ? -(u32)numerator : (u32)numerator };
    s32 quotient = numerator / denominator;
    return (BiosDivision){ quotient, numerator % denominator, quotient < 0 ? -(u32)quotient : (u32)quotient };
}
/* The BIOS's own iteration ends at the root rounded down, for every value (0 for 0). */
static inline u32 bios_square_root(u32 value) {
    u32 root = 0;
    for (u32 bit = 1u << 15; bit != 0; bit >>= 1)
        if ((root | bit) * (root | bit) <= value)
            root |= bit;
    return root;
}
static inline s32 bios_arctan_series(s32 tangent) {                /* tangent and series in 1/0x4000 */
    s32 square = -((tangent * tangent) >> 14);
    s32 sum = ((0xA9 * square) >> 14) + 0x390;
    sum = ((sum * square) >> 14) + 0x91C;
    sum = ((sum * square) >> 14) + 0xFB6;
    sum = ((sum * square) >> 14) + 0x16AA;
    sum = ((sum * square) >> 14) + 0x2081;
    sum = ((sum * square) >> 14) + 0x3651;
    sum = ((sum * square) >> 14) + 0xA2F9;
    return (tangent * sum) >> 16;
}
/* The angle of (x, y): 0x10000 is a full turn. */
static inline u32 bios_arctan2(s32 x, s32 y) {
    s32 angle;
    if (y == 0)
        angle = x >= 0 ? 0 : 0x8000;
    else if (x == 0)
        angle = y >= 0 ? 0x4000 : 0xC000;
    else if (y >= 0 ? (x >= 0 ? x >= y : -x >= y) : (x <= 0 ? -x > -y : x >= -y))   /* nearer the x axis */
        angle = bios_arctan_series((y << 14) / x) + (x < 0 ? 0x8000 : y < 0 ? 0x10000 : 0);
    else
        angle = (y >= 0 ? 0x4000 : 0xC000) - bios_arctan_series((x << 14) / y);
    return (u32)angle & 0xFFFF;
}
/* A back-reference is copied whole, even past the size in the header. */
static inline u32 bios_lz77_unpack(const void *src, u32 dest) {
    const u8 *from = (const u8 *)src + 4;
    u8 *to = (u8 *)(uintptr_t)dest;
    s32 left = (s32)(*(const u32 *)((uintptr_t)src & ~(uintptr_t)3) >> 8);
    if (bios_refuses_source(from))
        return dest;
    while (left > 0) {
        u32 flags = *from++;
        for (u32 block = 0; block < 8 && left > 0; block++, flags <<= 1) {
            if (flags & 0x80) {
                s32 length = (from[0] >> 4) + 3;
                u32 distance = (((from[0] & 0xFu) << 8) | from[1]) + 1;
                from += 2;
                left -= length;
                for (; length > 0; length--, to++)
                    *to = to[-(s32)distance];
            } else {
                *to++ = *from++;
                left--;
            }
        }
    }
    return (u32)(uintptr_t)to;
}
/* Video memory takes no byte writes: each pair of bytes is written as one halfword, when its second byte is known. */
static inline void bios_lz77_unpack_vram(const void *src, u32 dest) {
    const u8 *from = (const u8 *)src + 4;
    u32 left = *(const u32 *)src >> 8, to = dest, low_byte = 0;
    while (left != 0) {
        u32 flags = *from++;
        for (u32 block = 0; block < 8 && left != 0; block++, flags <<= 1) {
            u32 length = 1, distance = 0;
            if (flags & 0x80) {
                length = (from[0] >> 4) + 3;
                distance = (((from[0] & 0xFu) << 8) | from[1]) + 1;
                from += 2;
            }
            for (; length != 0 && left != 0; length--, left--, to++) {
                u32 value = distance == 0 ? *from++ : distance == 1 && (to & 1) ? low_byte : *(const u8 *)(uintptr_t)(to - distance);
                if (to & 1)
                    *(u16 *)(uintptr_t)(to - 1) = (u16)(low_byte | (value << 8));
                else
                    low_byte = value;
            }
        }
    }
    if (to & 1)
        *(u16 *)(uintptr_t)(to - 1) = (u16)low_byte;
}
#else
#ifdef __thumb__
#define BIOS_CALL(n) "swi " #n "\n"
#else
#define BIOS_CALL(n) "swi " #n " << 16\n"
#endif
static inline void bios_cpu_set(const void *src, u32 dest, u32 control) {
    register u32 r0 __asm__("r0") = (u32)(uintptr_t)src;
    register u32 r1 __asm__("r1") = dest;
    register u32 r2 __asm__("r2") = control;
    __asm__ volatile(BIOS_CALL(0x0B) : "+r"(r0), "+r"(r1), "+r"(r2) : : "r3", "r12", "memory", "cc");
}
static inline void bios_cpu_fast_set(const void *src, u32 dest, u32 control) {
    register u32 r0 __asm__("r0") = (u32)(uintptr_t)src;
    register u32 r1 __asm__("r1") = dest;
    register u32 r2 __asm__("r2") = control;
    __asm__ volatile(BIOS_CALL(0x0C) : "+r"(r0), "+r"(r1), "+r"(r2) : : "r3", "r12", "memory", "cc");
}
static inline BiosDivision bios_divide(s32 numerator, s32 denominator) {
    register u32 r0 __asm__("r0") = (u32)numerator;
    register u32 r1 __asm__("r1") = (u32)denominator;
    register u32 r3 __asm__("r3");
    __asm__ volatile(BIOS_CALL(0x06) : "+r"(r0), "+r"(r1), "=r"(r3) : : "r2", "r12", "memory", "cc");
    return (BiosDivision){ (s32)r0, (s32)r1, r3 };
}
/* Rounded down. */
static inline u32 bios_square_root(u32 value) {
    register u32 r0 __asm__("r0") = value;
    __asm__ volatile(BIOS_CALL(0x08) : "+r"(r0) : : "r1", "r2", "r3", "r12", "memory", "cc");
    return r0;
}
/* The angle of (x, y): 0x10000 is a full turn. */
static inline u32 bios_arctan2(s32 x, s32 y) {
    register u32 r0 __asm__("r0") = (u32)x;
    register u32 r1 __asm__("r1") = (u32)y;
    __asm__ volatile(BIOS_CALL(0x0A) : "+r"(r0), "+r"(r1) : : "r2", "r3", "r12", "memory", "cc");
    return r0;
}
static inline u32 bios_lz77_unpack(const void *src, u32 dest) {
    register u32 r0 __asm__("r0") = (u32)(uintptr_t)src;
    register u32 r1 __asm__("r1") = dest;
    __asm__ volatile(BIOS_CALL(0x11) : "+r"(r0), "+r"(r1) : : "r2", "r3", "r12", "memory", "cc");
    return r1;
}
static inline void bios_lz77_unpack_vram(const void *src, u32 dest) {
    register u32 r0 __asm__("r0") = (u32)(uintptr_t)src;
    register u32 r1 __asm__("r1") = dest;
    __asm__ volatile(BIOS_CALL(0x12) : "+r"(r0), "+r"(r1) : : "r2", "r3", "r12", "memory", "cc");
}
#endif

#endif
