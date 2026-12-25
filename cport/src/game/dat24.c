/*
 * dat24.c: readable functions of bn6f dat24.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── cutscene_stepAcceleratingCounter_808E798 ── */
/* Two bytes in eStruct200a6a0 form an accelerating counter. The step at +0xE
 * counts up by one to a maximum of 2 (it is only stored while the new value is
 * within that limit). The position at +0xD then grows by the step, but only
 * while the result stays below 0xF0. */
enum {
    COUNTER_STEP_MAX = 2,
    COUNTER_POSITION_LIMIT = 0xF0
};

/* Layout of eStruct200a6a0 as this function uses it. */
typedef struct {
    u8 pad_00[0xD];
    u8 Position;
    u8 Step;
} AcceleratingCounter;

typedef struct {
    u32 sum;      /* position + step before the limit check, used for the flags */
    u32 counter;  /* step after the update, returned to the caller */
} CounterTick;

static CounterTick tick_counters(void) {
    AcceleratingCounter *accel = (AcceleratingCounter *)&eStruct200a6a0;

    u32 next_step = accel->Step + 1;
    if (next_step <= COUNTER_STEP_MAX)
        accel->Step = next_step;

    u32 sum = accel->Position + accel->Step;
    if (sum < COUNTER_POSITION_LIMIT)
        accel->Position = sum;

    CounterTick result;
    result.sum = sum;
    result.counter = accel->Step;
    return result;
}

Next cutscene_stepAcceleratingCounter_808E798(void) {
    CounterTick tick = tick_counters();
    R1 = tick.counter;
    R0 = 0;
    /* The last flag-setting instruction that touches C and V is the CMP against the limit.
     * The MOVS of 0 afterwards sets only N and Z, so set those last. */
    SET_FLAGS_CMP(tick.sum, COUNTER_POSITION_LIMIT);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cutscene_storeIndexedTableEntryPtr_808EA78 ── */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

/* Index of the 20-byte table entry used as the cutscene's default script table. */
#define TABLE_ENTRY_INDEX 0x15

/* Look up the fixed entry of the 20-byte table and keep its address as the cutscene's
 * default script table. The whole lookup result is returned because callers use
 * the table base and byte offset it produces. */
static Indexed20ByteEntry store_default_script_table(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(TABLE_ENTRY_INDEX);
    cutscene->DefaultScriptTable = entry.entry_address;
    return entry;
}

/* cutscene_storeIndexedTableEntryPtr_808EA78(r5 = cutscene state) -> r1 = table base, r2 = byte offset,
 * flags from "mov r0, #0" */
Next cutscene_storeIndexedTableEntryPtr_808EA78(void) {
    Indexed20ByteEntry entry = store_default_script_table(G(CutsceneState, R5));
    R1 = entry.table_base;
    R2 = entry.byte_offset;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}
