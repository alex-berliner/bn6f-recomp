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
void reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88(void);

/* Cutscene callback: reset all scene state for a new scene; returns 0. */
Next scene_resetAllStateAndReturnZero_80924D0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R0 = 0;
    RETURN_TO_CALLER();
}
