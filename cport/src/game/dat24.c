/*
 * dat24.c: readable functions of bn6f dat24.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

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
