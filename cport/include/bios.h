/* bios.h: the BIOS memory calls as C functions (no guest registers), for typed code.
 *
 * On the GBA they are the BIOS's own (`swi`); on the host (the function test) the same copy in C. CONTROL is the BIOS's:
 * the unit count, bit 24 for a fill (the source stays), and for CpuSet bit 26 for words instead of halfwords (GBATEK,
 * "BIOS Memory Copy"). */
#ifndef BIOS_H
#define BIOS_H

#define BIOS_COUNT_MASK   0x1FFFFFu
#define BIOS_FIXED_SOURCE (1u << 24)
#define BIOS_WORDS        (1u << 26)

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
#endif

#endif
