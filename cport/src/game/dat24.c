/*
 * dat24.c: readable functions of bn6f dat24.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_808E798 ── */
/* Two counters in eStruct200a6a0. The byte at +0xE counts up by one, saturating
 * at 3 (it only stores while the new value is <= 2). The byte at +0xD then grows
 * by the counter's value, but only while the result stays below 0xF0. */
typedef struct {
    u32 sum;      /* +0xD + +0xE before the clamp, used for the flags */
    u32 counter;  /* +0xE after the update, returned in r1 */
} CounterTick;

static CounterTick tick_counters(void) {
    u32 base = A_eStruct200a6a0;

    u32 next_counter = LD8(base + 0xE) + 1;
    if ((s32)next_counter <= 2)
        ST8(base + 0xE, next_counter);

    u32 sum = LD8(base + 0xD) + LD8(base + 0xE);
    if (sum < 0xF0)
        ST8(base + 0xD, sum);

    CounterTick result;
    result.sum = sum;
    result.counter = LD8(base + 0xE);
    return result;
}

Next sub_808E798(void) {
    CounterTick tick = tick_counters();
    R1 = tick.counter;
    R0 = 0;
    /* The last flag-setting instruction that touches C and V is the CMP against 0xF0.
     * The MOVS of 0 afterwards sets only N and Z, so set those last. */
    SET_FLAGS_CMP(tick.sum, 0xF0);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cutscene_storeIndexedTableEntryPtr_808EA78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_getIndexed20ByteTableEntry_80355DE_result_sub_808EA78;
/* register form: generated wrapper: getIndexed20ByteTableEntry_80355DE has no typed C interface yet */
static inline call_getIndexed20ByteTableEntry_80355DE_result_sub_808EA78 call_getIndexed20ByteTableEntry_80355DE_sub_808EA78(u32 r0) {
    R0 = r0;
    GUEST_CALL(getIndexed20ByteTableEntry_80355DE);
    return (call_getIndexed20ByteTableEntry_80355DE_result_sub_808EA78){ R0, R1, R2 };
}

/* Index of the 20-byte table entry this object stores. */
#define TABLE_ENTRY_INDEX 0x15
/* Offset in the object (r5) where the entry pointer is kept. */
#define OBJ_TABLE_ENTRY_PTR 0x34

/* Look up entry 0x15 of the 20-byte table and store the result in the
 * object at offset 0x34. The lookup also leaves r1/r2 behind; callers use them. */
static void store_table_entry_0x15(CutsceneState *object) {
    u32 entry = call_getIndexed20ByteTableEntry_80355DE_sub_808EA78(TABLE_ENTRY_INDEX).r0;
    object->DefaultScriptTable = entry;
}

/* cutscene_storeIndexedTableEntryPtr_808EA78(r5 = object) -> r1, r2 (left by the lookup), flags from "mov r0, #0" */
Next cutscene_storeIndexedTableEntryPtr_808EA78(void) {
    store_table_entry_0x15(G(CutsceneState, R5));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}
