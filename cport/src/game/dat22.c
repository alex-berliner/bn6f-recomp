/*
 * dat22.c: readable functions of bn6f dat22.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_80871F4 ── */
/* Copies a 9-byte header and a 33-word block from the source record into the
 * beast start-screen cutscene state. Returns the loop cursors, the state's address
 * and the word count, which the original leaves for its caller. */

enum {
    CUTSCENE_HEADER_BYTES = 9,
    CUTSCENE_BLOCK_WORDS = 0x21,
    CUTSCENE_BLOCK_SRC = 0x10, /* offset of the block in the source record */
    CUTSCENE_BLOCK_DST = 0x5C  /* offset of the block in the cutscene state */
};

/* layout as this function uses it */
typedef struct {
    u8 pad_00[0x5];
    u8 header[CUTSCENE_HEADER_BYTES]; /* 0x05 */
    u8 pad_0E[0x2];
    u32 block[CUTSCENE_BLOCK_WORDS]; /* 0x10 */
} BeastCutsceneSource;

/* layout as this function uses it */
typedef struct {
    u8 unk_00;
    u8 header[CUTSCENE_HEADER_BYTES]; /* 0x01 */
    u8 pad_0A[0x52];
    u32 block[CUTSCENE_BLOCK_WORDS]; /* 0x5C */
} BeastCutsceneState;

CutsceneCopyResult copy_cutscene_state(CutsceneSourceRecord *record) {
    CutsceneCopyResult result;
    const BeastCutsceneSource *source = (const BeastCutsceneSource *)record;
    /* The word after the area state pointer points to the cutscene state. */
    BeastCutsceneState *state = (BeastCutsceneState *)(&areaStatePointer_8086D18)[1];
    u32 i;

    for (i = 0; i < CUTSCENE_HEADER_BYTES; i++) {
        state->header[i] = source->header[i];
    }

    for (i = 0; i < CUTSCENE_BLOCK_WORDS; i++) {
        state->block[i] = source->block[i];
    }

    /* byte offsets just past the copied block on each side */
    result.srcOffset = CUTSCENE_BLOCK_SRC + sizeof(source->block);
    result.dstOffset = CUTSCENE_BLOCK_DST + sizeof(state->block);
    result.base = (uintptr_t)state;
    result.wordCount = CUTSCENE_BLOCK_WORDS;
    return result;
}

/* sub_80871F4(r5 = record) -> r1 r2 r3 r4 */
Next sub_80871F4(void) {
    CutsceneCopyResult copy = copy_cutscene_state(G(CutsceneSourceRecord, R5));
    R1 = copy.srcOffset;
    R2 = copy.dstOffset;
    R3 = copy.base;
    R4 = copy.wordCount;
    RETURN_TO_CALLER();
}

/* ── init_copyPlayerTrailFromSave ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    set_event_flag_e17_b0_f7();
}

enum { TRAIL_HEADER_BYTES = 9, TRAIL_WORDS = 33 };

/* Active player trail buffer, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x5];
    u8 header[TRAIL_HEADER_BYTES];
    u8 pad_0E[0x2];
    u32 words[TRAIL_WORDS];
} PlayerTrail;

/* Copies the player trail from the save state into the active trail buffer, then
 * sets the trail-copied event flag. Returns the size of the saved record, which
 * is the save-state offset just past the last copied word. */
u32 copy_player_trail_from_save(PlayerTrail *trail) {

    SavedPlayerTrail *save = beastStartScreenCutscene_8086D1C;
    u32 i;

    for (i = 0; i < TRAIL_HEADER_BYTES; i++) {
        trail->header[i] = save->header[i];
    }

    for (i = 0; i < TRAIL_WORDS; i++) {
        trail->words[i] = save->words[i];
    }

    call_reqBBS_setFlag_e17b0f7_8140A00();
    return sizeof(SavedPlayerTrail);
}

/* init_copyPlayerTrailFromSave(r5 = trail buffer) -> r2.
 * r4 and r7 are restored by the original's pop, so they keep their entry values. */
Next init_copyPlayerTrailFromSave(void) {
    R2 = copy_player_trail_from_save(G(PlayerTrail, R5));
    RETURN_TO_CALLER();
}
