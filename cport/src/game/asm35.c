/*
 * asm35.c: readable functions of bn6f asm35.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── CopyBackgroundTiles812EAAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Copy the 30x20-tile background block from the tile-ID buffer unk_201EE20 into
 * tile-block 1 at background position (0, 0). The callee's r0-r3 and flags are
 * its own result, so the caller does not need them. r4 and r5 are restored by
 * the adapter below. */
static void copy_background_tiles_from_buffer(void) {
    call_CopyBackgroundTiles(0, 0, 1, A_unk_201EE20, 0x1E, 0x14);
}

/* CopyBackgroundTiles812EAAC: no arguments. The callee clobbers r4 and r5 (they
 * are its arguments), so save them on entry and restore them before returning,
 * as the original's push/pop does. */
Next CopyBackgroundTiles812EAAC(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    copy_background_tiles_from_buffer();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_spawnEStructRecordsFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result_submenu_spawnEStructRecordsFromTable;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_submenu_spawnEStructRecordsFromTable call_battle_spawnEStructRecordsFromTable_80465A0_submenu_spawnEStructRecordsFromTable(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_submenu_spawnEStructRecordsFromTable){ R1, R2, R4, R5, R6, R7 };
}

/* submenu_spawnEStructRecordsFromTable (0812EB78): spawns the submenu's
 * E-struct records from the static submenu record table. The callee leaves
 * r5 (and the other registers it reports) as they are, so nothing is copied
 * back here. */
static void spawn_submenu_estruct_records(void) {
    (void)call_battle_spawnEStructRecordsFromTable_80465A0_submenu_spawnEStructRecordsFromTable(
        A_submenuEStructRecordTable_812DA94);
}

Next submenu_spawnEStructRecordsFromTable(void) {
    spawn_submenu_estruct_records();
    RETURN_TO_CALLER();
}
