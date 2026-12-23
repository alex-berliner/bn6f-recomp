/*
 * ow_objects.c — overworld objects: layer priority and layer effects, the
 * zone lookup they use, interaction areas, and a BG tile-map helper
 * (bn6f asm00_1.s / asm03_0.s / asm03_1.s / npc.s).
 *
 * Written by outside models with tools/convert/farm.py and accepted only
 * after matching the lifted functions on the original's own captured calls
 * (40 per function, from tools/traces/wander.trace) and random inputs;
 * reviewed and integrated by Claude, then checked with the host difftest,
 * the CPU oracle and lockstep (see symbols/db). Models: Hyper GLM-5.3 Flash
 * (most), Z.ai GLM-5.3 Flash (applyLayerEffectToOWObject_8035694), Z.ai
 * GLM-5.3 (setBGTileIdsBlocks1And2_8030628). Field offsets the shared header does not export are
 * defined below from bn6f include/structs.
 */
#include "game.h"
#include "runtime.h"

