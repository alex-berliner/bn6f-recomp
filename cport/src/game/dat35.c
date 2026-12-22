/*
 * dat35.c: readable functions of bn6f dat35.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_812F2AC ── */
/* sub_812F2AC: dispatch to a handler picked from the second handler table.
 * The routine index is the byte at object+3, used as a raw byte offset into the
 * table at A_off_812F2C0 (as the original does), so it is not scaled by 4.
 * The handler's own results and flags are left in place, as the original does.
 * Proposed name: dispatchHandlerTablePtrTwo_812F2BC. */

/* register form: the handler is a code address read from a table, so the call
 * goes through GUEST_CALL_ADDR. The original pops r4-r7 after the call, so
 * they are restored here. */
static void call_table_handler(u32 handler) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

static void dispatch_second_table(SubMenu *object) {
    u32 routine_index = object->JumpOffset03;
    u32 handler = off_812F2C0[routine_index / sizeof(*off_812F2C0)];
    call_table_handler(handler);
}

/* sub_812F2AC(r5 = object) -> handler's results (r0-r3, flags, lr left by the callee) */
Next sub_812F2AC(void) {
    dispatch_second_table(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812FC2C ── */
/* Byte at this object offset selects the handler. It is already a byte offset
 * into the table of code pointers (0, 4, 8 or 12). */
#define OBJECT_SUBTYPE_OFFSET 0x0C

/* register form: the handler is called through a code address. It is entered with
 * r0 = its own address and r1 = the sub-type offset, as the original leaves them.
 * Its registers and flags pass straight back to our caller. */
static void call_subtype_handler(u32 handler, u32 subtype) {
    R0 = handler;
    R1 = subtype;
    GUEST_CALL_ADDR(handler);
}

/* Run the update handler for this object's sub-type. */
static void dispatch_by_subtype(SubMenu *object) {
    u32 subtype = object->SubStateOffset;
    u32 handler = off_812FC40[subtype / sizeof(*off_812FC40)];

    call_subtype_handler(handler, subtype);
}

/* sub_812FC2C(r5 = object); all results are whatever the handler leaves. */
Next sub_812FC2C(void) {
    dispatch_by_subtype(G(SubMenu, R5));
    RETURN_TO_CALLER();
}
