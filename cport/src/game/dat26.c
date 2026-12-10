/*
 * dat26.c: readable functions of bn6f dat26.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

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
