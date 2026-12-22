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
/* Copies a 9-byte header and a 33-word block from the source record (r5) into the
 * beast start-screen cutscene state. Returns the loop cursors and base pointer so the
 * adapter can set r1..r4 as the original leaves them. */
typedef struct {
    u32 srcOffset;   /* r1: source offset after the word copy */
    u32 dstOffset;   /* r2: destination offset after the word copy */
    u32 base;        /* r3: cutscene state base pointer */
    u32 wordCount;   /* r4: words copied */
} CutsceneCopyResult;

#define CUTSCENE_HEADER_BYTES   9      /* ldrb offsets 5..0xD: nine bytes */
#define CUTSCENE_HEADER_SRC     5      /* source bytes start at record+5 */
#define CUTSCENE_HEADER_DST     1      /* destination bytes start at base+1 */
#define CUTSCENE_BLOCK_WORDS    0x21
#define CUTSCENE_BLOCK_SRC      0x10   /* source words start at record+0x10 */
#define CUTSCENE_BLOCK_DST      0x5C   /* destination words start at base+0x5C */

static CutsceneCopyResult copy_cutscene_state(u32 record) {
    CutsceneCopyResult result;
    /* The state base is loaded through the area state pointer's +4 slot. */
    u32 base = LD32(A_areaStatePointer_8086D18 + 4);
    u32 srcOffset = CUTSCENE_BLOCK_SRC;
    u32 dstOffset = CUTSCENE_BLOCK_DST;
    u32 i;

    /* Header: nine bytes, record+5..+0xD to base+1..+9 */
    for (i = 0; i < CUTSCENE_HEADER_BYTES; i++)
        ST8(base + CUTSCENE_HEADER_DST + i, LD8(record + CUTSCENE_HEADER_SRC + i));

    /* Block: 33 words, record+0x10 onward to base+0x5C onward */
    for (i = 0; i < CUTSCENE_BLOCK_WORDS; i++) {
        ST32(base + dstOffset, LD32(record + srcOffset));
        srcOffset += 4;
        dstOffset += 4;
    }

    result.srcOffset = srcOffset;
    result.dstOffset = dstOffset;
    result.base = base;
    result.wordCount = CUTSCENE_BLOCK_WORDS;
    return result;
}

/* sub_80871F4(r5 = record) -> r1 r2 r3 r4 */
Next sub_80871F4(void) {
    CutsceneCopyResult copy = copy_cutscene_state(R5);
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

/* Save-state trail layout: a 9-byte header is copied from the save state into the
 * trail buffer, then 33 words of trail data follow from offset 0x5C. */
#define TRAIL_HEADER_BYTES    9
#define TRAIL_HEADER_SRC_OFS  1     /* first header byte in the save state */
#define TRAIL_HEADER_DST_OFS  5     /* first header byte in the trail buffer */
#define TRAIL_WORDS           0x21
#define TRAIL_WORD_SRC_OFS    0x5C  /* first trail word in the save state */
#define TRAIL_WORD_DST_OFS    0x10  /* first trail word in the trail buffer */

/* Copies the player trail from the save state into the trail buffer at `trail`,
 * then sets the trail-copied flag. Returns the save-state offset just past the
 * last copied word (0xE0), which the original leaves in r2. */
static u32 copy_player_trail_from_save(u32 trail) {
    u32 save = LD32(A_beastStartScreenCutscene_8086D1C);
    u32 i;

    for (i = 0; i < TRAIL_HEADER_BYTES; i++)
        ST8(trail + TRAIL_HEADER_DST_OFS + i, LD8(save + TRAIL_HEADER_SRC_OFS + i));

    for (i = 0; i < TRAIL_WORDS; i++)
        ST32(trail + TRAIL_WORD_DST_OFS + 4 * i,
             LD32(save + TRAIL_WORD_SRC_OFS + 4 * i));

    call_reqBBS_setFlag_e17b0f7_8140A00();
    return TRAIL_WORD_SRC_OFS + 4 * TRAIL_WORDS;
}

/* init_copyPlayerTrailFromSave(r5 = trail buffer) -> r2.
 * r4 and r7 are restored by the original's pop, so they keep their entry values. */
Next init_copyPlayerTrailFromSave(void) {
    R2 = copy_player_trail_from_save(R5);
    RETURN_TO_CALLER();
}
