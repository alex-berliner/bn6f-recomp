/*
 * dat27.c: readable functions of bn6f dat27.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── ow_setPlayerPosAndFacing ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result;
/* register form: generated wrapper: owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 has no typed C interface yet */
static inline call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188);
    return (call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result){ R7 };
}

typedef struct { u32 r3; } call_SetOWPlayerFacingDirection_result;
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline call_SetOWPlayerFacingDirection_result call_SetOWPlayerFacingDirection(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return (call_SetOWPlayerFacingDirection_result){ R3 };
}

/* Field of the toolkit pointing at the overworld state used here. */
#define TOOLKIT_OW_STATE_PTR 0x14

/* Fields of that state. */
#define OW_STATE_PENDING_FLAG  0x10  /* u8, cleared once the player is placed */
#define OW_STATE_SPAWN_NUMBER  0x11  /* u8, 1-based index into the spawn list */
#define OW_STATE_SPAWN_LIST    0x14  /* pointer to the spawn entries */

/* Layout of one spawn entry. */
#define SPAWN_ENTRY_SIZE   0x10
#define SPAWN_ENTRY_FACING 0x03
#define SPAWN_ENTRY_X      0x04
#define SPAWN_ENTRY_Y      0x08
#define SPAWN_ENTRY_Z      0x0C

/* Place the overworld player at the selected spawn entry and turn them to
 * face the direction that entry specifies. */
static void place_player_at_spawn(u32 toolkit) {
    u32 state = LD32(toolkit + TOOLKIT_OW_STATE_PTR);

    ST8(state + OW_STATE_PENDING_FLAG, 0);

    u32 spawn_number = LD8(state + OW_STATE_SPAWN_NUMBER);
    u32 spawn_list = LD32(state + OW_STATE_SPAWN_LIST);
    u32 spawn = spawn_list + (spawn_number - 1) * SPAWN_ENTRY_SIZE;

    u32 x = LD32(spawn + SPAWN_ENTRY_X);
    u32 y = LD32(spawn + SPAWN_ENTRY_Y);
    u32 z = LD32(spawn + SPAWN_ENTRY_Z);
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(x, y, z);

    call_SetOWPlayerFacingDirection(LD8(spawn + SPAWN_ENTRY_FACING));
}

/* ow_setPlayerPosAndFacing(r10 = toolkit); returns with Z set */
Next ow_setPlayerPosAndFacing(void) {
    place_player_at_spawn(R10);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}
