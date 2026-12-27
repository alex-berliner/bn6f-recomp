/* bios.h: the BIOS calls as C functions (no guest registers), for typed code.
 *
 * On the GBA they are the BIOS's own (`swi`); on the host (the function test) the same copy in C. CONTROL is the BIOS's:
 * the unit count, bit 24 for a fill (the source stays), and for CpuSet bit 26 for words instead of halfwords (GBATEK,
 * "BIOS Memory Copy"). bios_divide and bios_arctan2 are the BIOS's Div and ArcTan2; their host versions give the results
 * of runtime/swi.c. */
#ifndef BIOS_H
#define BIOS_H

#define BIOS_COUNT_MASK   0x1FFFFFu
#define BIOS_FIXED_SOURCE (1u << 24)
#define BIOS_WORDS        (1u << 26)

/* What Div leaves: the quotient rounded towards zero, the remainder with the numerator's sign, the quotient's size. */
typedef struct {
    s32 quotient;
    s32 remainder;
    u32 magnitude;
} BiosDivision;

#ifdef TARGET_FLAT
static inline void bios_cpu_set(const void *src, u32 dest, u32 control) {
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
/* The angle of (x, y): 0x10000 is a full turn. */
static inline u32 bios_arctan2(s32 x, s32 y) {
    register u32 r0 __asm__("r0") = (u32)x;
    register u32 r1 __asm__("r1") = (u32)y;
    __asm__ volatile(BIOS_CALL(0x0A) : "+r"(r0), "+r"(r1) : : "r2", "r3", "r12", "memory", "cc");
    return r0;
}
#endif

#endif
