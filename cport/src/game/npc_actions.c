/*
 * npc_actions.c — overworld NPC script actions (bn6f npc.s): what an NPC
 * does each frame between script steps, chosen by CurAction from
 * NPCCurActionJumptable (npc_standard_809E5E2 in npc_script.c).
 *
 * Positions are 16.16 fixed point (X/Y/Z at +0x24/+0x28/+0x2C; the integer
 * halves X16/Y16/Z16 at +0x26/+0x2A/+0x2E). Walking moves one 8-pixel step
 * per "iteration": NextX/NextY advance by DeltaX/DeltaY each frame, and the
 * step ends exactly on Unk_70/Unk_74 (the step's target).
 *
 * These are reached only through jump tables, so their lifted contracts
 * list every register and flag as an output; each function leaves what the
 * original leaves (lines marked "as the original").
 */
#include "game.h"
#include "runtime.h"

/* ── npc_doVerticalMovement_809e84e ── */
u32 enable_npc_script_0x19(OverworldNPCObject *npc);

/* Vertical move: for MovementSpeed frames, raise (MovementDistance = 0) or lower the NPC by
 * LeapDirection pixels per frame; then let the script continue. */
static void do_vertical_movement(OverworldNPCObject *npc) {
    if (npc->MovementSpeed == 0) {
        enable_npc_script_0x19(npc);
        return;
    }

    npc->MovementSpeed--;
    if (npc->MovementDistance == 0) {
        npc->Z16 += npc->LeapDirection;
    } else {
        npc->Z16 -= npc->LeapDirection;
    }
}

/* npc_doVerticalMovement_809e84e(r5 = npc) */
Next npc_doVerticalMovement_809e84e(void) {
    do_vertical_movement(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_doDiagonalMovement_809E878 ── */
u32 enable_npc_script_0x19(OverworldNPCObject *npc);

/* Where a horizontal direction moves an NPC, by LeapDirection. */
typedef struct {
    u8 PositionOffset; /* the coordinate that changes: offset of X16 or Y16 in the NPC */
    u8 Subtract;       /* 0 adds the speed to it, 1 subtracts it */
} DiagonalAxis;

#define DIAGONAL_AXES ((const DiagonalAxis *)(uintptr_t)A_byte_809E8C4)

/* Diagonal move: for MovementSpeed frames, move X or Y by MovementCoordOffset pixels and Z by one
 * (up if MovementDistance = 0); then let the script continue. */
static void do_diagonal_movement(OverworldNPCObject *npc) {
    if (npc->MovementSpeed == 0) {
        enable_npc_script_0x19(npc);
        return;
    }

    npc->MovementSpeed--;

    const DiagonalAxis *axis = &DIAGONAL_AXES[npc->LeapDirection];
    u16 *position = (u16 *)((u8 *)npc + axis->PositionOffset);
    if (axis->Subtract) {
        *position -= npc->MovementCoordOffset;
    } else {
        *position += npc->MovementCoordOffset;
    }

    if (npc->MovementDistance == 0) {
        npc->Z16++;
    } else {
        npc->Z16--;
    }
}

/* npc_doDiagonalMovement_809E878(r5 = npc) */
Next npc_doDiagonalMovement_809E878(void) {
    do_diagonal_movement(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}
