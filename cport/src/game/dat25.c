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
CurPETNaviInfo read_cur_pet_navi(void);

typedef struct {
    u32 status;
    u32 game_state;
} RecordPetNaviResult;

/* Record which navi is currently in the PET in the cutscene state's parameter byte.
 * The status is always 0 (callers branch on the resulting Z flag); the game state
 * pointer from the navi lookup is passed on. */
static RecordPetNaviResult record_cur_pet_navi(CutsceneState *cutscene) {
    CurPETNaviInfo info = read_cur_pet_navi();
    cutscene->CutsceneParam32 = info.navi;
    return (RecordPetNaviResult){ 0, info.game_state };
}

/* sub_80922D4(r5 = cutscene state) -> r0 = 0, Z set; r3 = game state pointer */
Next sub_80922D4(void) {
    RecordPetNaviResult result = record_cur_pet_navi(G(CutsceneState, R5));
    R0 = result.status;
    R3 = result.game_state;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
