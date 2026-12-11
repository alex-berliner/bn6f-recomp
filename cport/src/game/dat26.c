/*
 * dat26.c: readable functions of bn6f dat26.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_8092E78 ── */
/* register form: the handler is reached through a code address, takes r7 as an implicit
 * argument, and may change r4-r7 and lr, which this function must hand back unchanged
 * (the original's push/pop). */
static u32 call_player_state_handler(u32 handler, u32 table, u32 workspace) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    u32 savedLR = LR;

    R0 = handler;
    R1 = table;
    R7 = workspace;
    GUEST_CALL_ADDR(handler);

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    LR = savedLR;
    return R0;
}

/* Run the overworld player's current state handler and return its result.
 * The first byte of the player state data is the state, already scaled to a
 * byte offset into the handler table. Handlers get the area at +0x70 in r7. */
static u32 run_player_state(u32 playerState) {
    u32 stateOffset = LD8(playerState);
    u32 handler = LD32(A_off_8092E90 + stateOffset);

    return call_player_state_handler(handler, A_off_8092E90, playerState + 0x70);
}

/* sub_8092E78(r5 = player state data) -> N/Z of the state handler's result */
Next sub_8092E78(void) {
    u32 result = run_player_state(R5);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── battle_clearGroundmanMinigameEntries3and4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; } call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result;
u32 clear_entry_and_make_unscalable(u32 index, u32 saved_r5);
/* register form: generated wrapper: battle_clearEntryFlagAndMakeUnscalable_80468EC runs its typed function clear_entry_and_make_unscalable directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result call_battle_clearEntryFlagAndMakeUnscalable_80468EC(u32 r0) {
    R0 = r0;
    R5 = clear_entry_and_make_unscalable(R0, R5);
    return (call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result){ R1, R2, R3, R5 };
}

/* Groundman minigame: clear battle entries 3 and 4 and make them unscalable again. */
static void clear_groundman_minigame_entries_3_and_4(void) {
    call_battle_clearEntryFlagAndMakeUnscalable_80468EC(3);
    call_battle_clearEntryFlagAndMakeUnscalable_80468EC(4);
}

/* r1-r3 are left as the second call sets them. r5 is saved and restored around the calls,
 * as the original's push/pop does, because the callee can change it. */
Next battle_clearGroundmanMinigameEntries3and4(void) {
    u32 saved_r5 = R5;
    clear_groundman_minigame_entries_3_and_4();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}
