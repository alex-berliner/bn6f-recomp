/*
 * npc_commands.c — NPC script plumbing (bn6f npc.s): reading script words, the
 * jump and pause commands, enabling/disabling the script, running the
 * secondary script, waiting for a cutscene variable.
 *
 * Drafted by Hyper GLM-5.3 Flash with tools/convert/farm.py (accepted on 40
 * calls captured from the original on the recorded routes, and random
 * inputs), reviewed and integrated by Claude; checked with the host
 * difftest, the CPU oracle and lockstep. Evidence per function: symbols/db.
 */
#include "game.h"
#include "runtime.h"
/* ── npc_disableScript0x19_809f51e ── */
enum { NPC_CUR_ACTION = 0x09, NPC_ACTION_STOP = 0 };   /* bn6f include/structs/OverworldNPCObject.inc */

/* npc_disableScript0x19_809f51e(r5 = NPC object):
 * Marks the NPC's script as terminated (sets the "disable script 0x19" flag to 1)
 * so the overworld script handler stops running it.
 * Returns r0 = 1 (nz flags reflect that value, as set by the original's MOV). */
void npc_terminate_script_19(OverworldNPCObject *npc) {
    npc->TerminateScript_19 = 1;
}

Next npc_disableScript0x19_809f51e(void) {
    npc_terminate_script_19(G(OverworldNPCObject, R5));
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
