/*
 * m4a_init.c — m4aSoundInit (m4aSoundInit in bn6f libs.s).
 *
 * Initialises the m4a sound engine: SoundInit, the CGB channel driver,
 * SoundMode, then opens the 0x20 music players described by gMPlayTable
 * (gMPlayTable).
 *
 * C-port difference: the original first CpuSets SoundMainRAM into IWRAM at
 * 0x3005700 so it can run from fast memory. Here that address dispatches to
 * the readable mixer (m4a_mixer.c), so the copy is skipped and the 1 KB is
 * used for the port's own IWRAM code.
 */
#include "game.h"

