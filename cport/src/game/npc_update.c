/*
 * npc_update.c — the overworld NPC pool, once per frame: run each NPC's
 * update handler, then draw their sprites (bn6f asm00_1.s).
 *
 * The pool is 16 OverworldNPCObjects (0xD8 bytes) from eOverworldNPCObjects;
 * each starts with an ObjectHeader (Flags, Index) and has its sprite struct
 * at +0xA0 (oOverworldNPCObject_SizeBeforeObjectSprite).
 *
 * The NPC handlers and sprite routines are still called through the guest
 * calling convention, so these functions hand them the registers and flags
 * the originals do (marked "as the original") and restore r4-r9/r12 on exit.
 */
#include "game.h"
#include "runtime.h"

