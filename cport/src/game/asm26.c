/*
 * asm26.c: readable functions of bn6f asm26.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── scene_resetAllStateAndReturnZero_80924D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88(u32 entry_r4, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11, u32 entry_r12);
/* generated wrapper: scene_resetAllStateForNewScene_8005D88 calls its typed function reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88 directly (C values, no guest registers) */
static inline void call_scene_resetAllStateForNewScene_8005D88_sub_80924D0(u32 entry_r4, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88(entry_r4, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
}

/* Reset all scene state for a new scene, then return 0 in r0.
 * The original saves lr around the call and returns through the saved value. */
static u32 reset_scene_for_new_scene(u32 r4, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    call_scene_resetAllStateForNewScene_8005D88_sub_80924D0(r4, r6, r7, r9, r11, r12);
    return 0;
}

/* scene_resetAllStateAndReturnZero_80924D0: resets scene state; r0 = 0 on return. */
Next scene_resetAllStateAndReturnZero_80924D0(void) {
    R0 = reset_scene_for_new_scene(R4, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}
