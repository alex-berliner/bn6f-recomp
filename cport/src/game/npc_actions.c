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
enum {                               /* bn6f include/structs/OverworldNPCObject.inc, not in the shared header */
       NPC_MOVEMENT_SPEED = 0x04,    /* walking: pixels/frame * 16; vertical/diagonal moves: frames left */
       NPC_MOVEMENT_DISTANCE = 0x05, /* walking: steps left; vertical/diagonal moves: 0 up, else down */
       NPC_MOVE_PARAM_06 = 0x06,     /* vertical: Z step per frame; diagonal: axis/direction index */
       NPC_MOVE_PARAM_07 = 0x07,     /* diagonal: horizontal speed */
       NPC_X16 = 0x26,
       NPC_Y16 = 0x2A,
};
#define NPC_FLAGS_60_KEEP_Z 0x200       /* OW_NPC_UNK_FLAGS_60_0x20 << 4: do not follow the ground height */
#define NPC_STEP_TABLE      0x0809E6F0u /* jt_809E6F0: walk init, walk update, vertical, diagonal */
#define DIAGONAL_AXES       0x0809E8C4u /* byte_809E8C4: {field offset, 0 add / 1 subtract} x 4 */

/* Vertical move: for MovementSpeed frames, raise (MovementDistance = 0) or
 * lower Z16 by NPC_MOVE_PARAM_06 per frame; then let the script continue. */
Next npc_doVerticalMovement_809e84e(void) {
    u32 npc = R5;
    u32 frames = LD8(npc + NPC_MOVEMENT_SPEED);
    R0 = frames;
    R1 = LD8(npc + NPC_MOVEMENT_DISTANCE);
    R2 = LD8(npc + NPC_MOVE_PARAM_06);
    if (frames == 0) {
        SET_FLAGS_NZ(0);
        GUEST_CALL(npc_enableScript0x19_809f516);
        RETURN_TO_CALLER();
    }
    R0 = frames - 1;
    ST8(npc + NPC_MOVEMENT_SPEED, R0);
    u32 z = LD16(npc + oOverworldNPCObject_Z16);
    if (R1 == 0) {
        R1 = z + R2;
        SET_FLAGS_ADD(z, R2);
    } else {
        R1 = z - R2;
        SET_FLAGS_CMP(z, R2);
    }
    ST16(npc + oOverworldNPCObject_Z16, R1);
    RETURN_TO_CALLER();
}

/* Diagonal move (byte_809E8C4 picks the axis and its direction from
 * NPC_MOVE_PARAM_06): for MovementSpeed frames, move X16 or Y16 by
 * NPC_MOVE_PARAM_07 and Z16 by 1 (up if MovementDistance = 0); then let the
 * script continue. */
Next npc_doDiagonalMovement_809E878(void) {
    u32 npc = R5;
    u32 frames = LD8(npc + NPC_MOVEMENT_SPEED);
    if (frames == 0) {
        R0 = frames;
        SET_FLAGS_NZ(0);
        GUEST_CALL(npc_enableScript0x19_809f516);
        RETURN_TO_CALLER();
    }
    ST8(npc + NPC_MOVEMENT_SPEED, frames - 1);
    u32 axis = DIAGONAL_AXES + LD8(npc + NPC_MOVE_PARAM_06) * 2;
    u32 field = LD8(axis), subtract = LD8(axis + 1), speed = LD8(npc + NPC_MOVE_PARAM_07);
    u32 pos = LD16(npc + field);
    ST16(npc + field, subtract ? pos - speed : pos + speed);

    u32 z = LD16(npc + oOverworldNPCObject_Z16);
    if (LD8(npc + NPC_MOVEMENT_DISTANCE) == 0) {
        R1 = z + 1;
        SET_FLAGS_ADD(z, 1);
    } else {
        R1 = z - 1;
        SET_FLAGS_CMP(z, 1);
    }
    ST16(npc + oOverworldNPCObject_Z16, R1);
    R0 = speed;
    R2 = field; /* as the original */
    RETURN_TO_CALLER();
}
