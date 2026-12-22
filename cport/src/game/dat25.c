/*
 * dat25.c: readable functions of bn6f dat25.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_80922D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0, R3 };
}

/* Record which navi is currently in the PET in byte 4 of the caller's work area.
 * Always returns 0 (callers branch on the resulting Z flag). */
static u32 record_cur_pet_navi(CutsceneState *work) {
    work->CutsceneParam32 = call_GetCurPETNavi().r0;
    return 0;
}

/* sub_80922D4(r5 = work area) -> r0 = 0, Z set; r3 is left as GetCurPETNavi leaves it */
Next sub_80922D4(void) {
    R0 = record_cur_pet_navi(G(CutsceneState, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
