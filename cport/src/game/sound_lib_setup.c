/*
 * sound_lib_setup.c — m4a, the GBA MusicPlayer2000 sound library, and its
 * setup code (bn6f libs.s, 0x0814DA9C-0x0814F00C).
 *
 * The library keeps its state in a shared info block reached through the
 * pointer word at 0x3007FF0. That block is m4a's SoundInfo: its ident, the
 * PCM DMA counter, the playback rate index (m4a: freq) and the constants
 * m4a derives from it (pcmDmaPeriod, pcmSamplesPerVBlank, pcmFreq,
 * divFreq), followed by the PCM double buffer.
 *
 * SampleFreqSet_814EDC0 picks a sound id's rate group, loads that group's
 * samples-per-vblank from m4a's rate table, derives the driver constants
 * from it and ends in m4aSoundVSyncOn_814EF94. m4aSoundVSyncOff_814EF14
 * takes the PCM DMA back off: it releases the block's ident, stops Timer 0,
 * stops the repeating PCM DMAs, switches both PCM DMA controls to 32-bit
 * transfers and zeroes the PCM buffer. m4aSoundVSyncOn_814EF94 turns it all
 * back on: it re-enables the PCM DMAs, clears their counter, takes the ident
 * back and reloads Timer 0 so that it starts at the beginning of line 159.
 *
 * divsi3_814DA9C is libgcc's __divsi3 — the ROM divides through this one
 * helper on every side of the setup code, so it is kept here as its own
 * function; a zero divisor calls the __div0 nullsub and returns 0.
 */
#include "game.h"
#include "runtime.h"
#include <stdbool.h>

/* m4a's SoundInfo layout (bn6f libs.s), not one of the game's structs. */
enum {
    SOUND_INFO_IDENT                  = 0x00,
    SOUND_INFO_PCM_DMA_COUNTER        = 0x04, /* u8 */
    SOUND_INFO_FREQ                   = 0x08, /* the rate index, 1-12 */
    SOUND_INFO_PCM_DMA_PERIOD         = 0x0B, /* u8 */
    SOUND_INFO_PCM_SAMPLES_PER_VBLANK = 0x10,
    SOUND_INFO_PCM_FREQ               = 0x14,
    SOUND_INFO_DIV_FREQ               = 0x18,
    SOUND_INFO_PCM_BUFFER             = 0x350,
};

/* m4a's own numbers, as the setup code uses them. */
#define SOUND_INFO_PTR         A_byte_3007FF0   /* the word holding the SoundInfo pointer */
#define ID_NUMBER              ((u32)0x68736D53)  /* m4a's ident: 'Smsh' */
#define ID_STEP                ((u32)10)          /* how far the ident moves off and back on */
#define ID_TEST_ADDEND         ((u32)0x978C92AD)  /* -ID_NUMBER: the tag test sums this in */

#define PCM_RATE_TABLE         A_pcmSamplesPerVBlankTable  /* m4a's pcmSamplesPerVBlank table */
#define PCM_DMA_BUF_SIZE       ((u32)1584)     /* the bytes one PCM buffer holds */
#define PCM_FREQ_NUMERATOR     ((u32)597275)   /* 0x91D1B; with the two below this is */
#define PCM_FREQ_ROUNDING      ((u32)5000)     /* 0x1388  pcmFreq = (597275 * samples */
#define PCM_FREQ_DIVISOR       ((u32)10000)    /* 0x2710      + 5000) / 10000 */
#define TIMER_CLOCK            ((u32)16777216) /* 0x1000000: the timers' 16.78 MHz clock */
#define TIMER_RELOAD_NUMERATOR ((u32)280896)   /* 0x44940: m4a's reload numerator */
#define VCOUNT_START_LINE      ((u8)159)       /* where Timer 0 is restarted */

/* the DMA words m4a writes while taking its two PCM DMAs down and back up */
#define DMA_ACTIVE_BIT         ((u32)0x02000000)
#define DMA_PAUSE_WORD         ((u32)0x84400004)
#define DMA_32BIT_CONTROL      ((u16)0x0400)
#define DMA_RESTART_CONTROL    ((u16)0xB600)

#define SWI_CPU_SET  0x0B               /* CpuSet, used here as CpuFill32 */
#define CPU_FILL_32BIT        ((u32)0x5000318)  /* mode: 32-bit, source fixed, 0x318 words */

/* ── divsi3 ──────────────────────────────────────────────────────────── */

/* The ROM's __divsi3 leaves its division loop's state behind next to the
 * quotient: r1 (the shifted divisor), r2 (the quotient before the sign),
 * r3 (the loop's scale) and r12 (numerator ^ denominator, the sign). */
typedef struct {
    s32 quotient;
    u32 r1, r2, r3, r12;
} Division;



/* ── taking the PCM DMA off ──────────────────────────────────────────── */

/* What m4aSoundVSyncOff leaves in r2/r3: the SoundInfo pointer and the tag
 * test constant when the block was already offline, else whatever the CpuSet
 * BIOS call left. */
typedef struct { u32 r2, r3; } VsyncOffRegisters;

static VsyncOffRegisters sound_vsync_off(void) {
    u32 *info = G(u32, LD32(SOUND_INFO_PTR));
    u32 ident = LD32((u32)(uintptr_t)info + SOUND_INFO_IDENT);

    if ((u32)(ident + ID_TEST_ADDEND) > 1u)  /* neither ID_NUMBER nor ID_NUMBER + 1 */
        return (VsyncOffRegisters){ .r2 = (u32)(uintptr_t)info, .r3 = ID_TEST_ADDEND };

    ST32((u32)(uintptr_t)info + SOUND_INFO_IDENT, ident + ID_STEP);

    ST16(A_Timer0Control, 0);                    /* stop Timer 0 */

    if (LD32(A_DMA1WordCount) & DMA_ACTIVE_BIT)  /* still repeating: reload the word */
        ST32(A_DMA1WordCount, DMA_PAUSE_WORD);
    if (LD32(A_DMA2WordCount) & DMA_ACTIVE_BIT)
        ST32(A_DMA2WordCount, DMA_PAUSE_WORD);

    ST16(A_DMA1Control, DMA_32BIT_CONTROL);      /* both controls: 32-bit transfers */
    ST16(A_DMA1Control + 0xC, DMA_32BIT_CONTROL);

    u32 *zero = G(u32, SP -= 4);                          /* the word the fill reads over and over */
    ST32((u32)(uintptr_t)zero, 0);

    R0 = (u32)(uintptr_t)zero;
    R1 = (u32)(uintptr_t)info + SOUND_INFO_PCM_BUFFER;
    R2 = CPU_FILL_32BIT;
    R3 = 0x400;                                  /* as the original: its shifted control word */
    swi_call(SWI_CPU_SET);                       /* CpuFill32 zero over pcmBuffer */

    VsyncOffRegisters left = { .r2 = R2, .r3 = R3 };
    SP += 4;
    return left;
}

Next m4aSoundVSyncOff_814EF14(void) {
    VsyncOffRegisters left = sound_vsync_off();
    R2 = left.r2;
    R3 = left.r3;
    RETURN_TO_CALLER();
}

/* ── turning the PCM DMA back on ─────────────────────────────────────── */

/* What m4aSoundVSyncOn leaves in r1/r2/r3/r12 and the flags behind its two
 * possible endings, for its own callers and for SampleFreqSet_814EDC0, which ends in
 * it. */
typedef struct {
    u32 r1, r2, r3, r12;
    bool started;      /* Timer 0 was restarted, so the flags are that start's */
    u32 negated;       /* the reload before `neg r0, r0`, for C and V */
} VsyncOnRegisters;



/* ── a sound id's rate group and the constants derived from it ────────── */


