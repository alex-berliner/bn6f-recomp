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
