/*
 * dat33.c: readable functions of bn6f dat33.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_812C4E8 ── */
/* register form: the handler is reached through a jump table, and the original
 * saves r4-r7 around it, so whatever a handler does to them must be undone. */
static void call_state_handler(u32 handler, u32 state_offset) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = handler;
    R1 = state_offset;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run the handler for the object's current state.
 * The state byte at +3 is a byte offset into the handler table (0, 4, 8, 12). */
static void dispatch_state_handler(u32 object) {
    u32 state_offset = LD8(object + 3);
    u32 handler = off_812C4FC[state_offset / sizeof(*off_812C4FC)];

    call_state_handler(handler, state_offset);
}

/* sub_812C4E8(r5 = object); registers and flags are returned as the handler leaves them */
Next sub_812C4E8(void) {
    dispatch_state_handler(R5);
    RETURN_TO_CALLER();
}

/* ── sub_812CD88 ── */
/* The byte at +0xC of the struct in r5 picks one of four handlers from the table at A_off_812CD9C.
 * Calls that handler and returns its r0. The handler's r1 and r5 come from the guest registers. */
#define ACTIVE_HANDLER_INDEX_OFFSET 0xC

/* register form: the handler reads r1 (table index) and r5 (struct pointer) from the guest
 * registers, so they are set here before the call through its code address. */
static u32 call_handler_at(u32 handler_addr, u32 index, u32 struct_ptr) {
    R1 = index;
    R5 = struct_ptr;
    GUEST_CALL_ADDR(handler_addr);
    return R0;
}

/* Look up the handler for this struct and run it. */
static u32 dispatch_active_handler(SubMenu *struct_ptr) {
    u32 index = struct_ptr->SubStateOffset;
    u32 handler_addr = off_812CD9C[index / sizeof(*off_812CD9C)];
    return call_handler_at(handler_addr, index, (u32)(uintptr_t)struct_ptr);
}

/* sub_812CD88(r5 = struct pointer) -> r0 (handler's result); the handler's other registers pass through. */
Next sub_812CD88(void) {
    R0 = dispatch_active_handler(G(SubMenu, R5));
    RETURN_TO_CALLER();
}
