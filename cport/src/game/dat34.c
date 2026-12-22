/*
 * dat34.c: readable functions of bn6f dat34.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_812DD08 ── */
/* Handler jump table: the byte at object+3 is an unscaled byte offset into the table. */

/* What the original leaves behind: r0 from the handler, r4-r7 and lr restored from the
 * entry values by its pop {r4-r7,pc}, r5 still the object pointer. */
typedef struct {
    u32 r0;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 lr;
} HandlerReturn;

/* register form: a call through a code address (the original's mov lr, pc; bx r0).
 * Sets r0 to the handler address and r1 to the index byte, then returns the handler's r0. */
static u32 call_handler(u32 target, u32 index) {
    R0 = target;
    R1 = index;
    GUEST_CALL_ADDR(target);
    return R0;
}

/* Calls the handler selected by object+3, then yields the registers the original restores. */
static HandlerReturn dispatch_handler(u32 saved_r4, SubMenu *object, u32 saved_r6,
                                      u32 saved_r7, u32 saved_lr) {
    u32 index = object->JumpOffset03;
    u32 target = off_812DD1C[index / sizeof(*off_812DD1C)];
    HandlerReturn out;

    out.r0 = call_handler(target, index);
    out.r4 = saved_r4;   /* entry values, as the pop restores them */
    out.r5 = (u32)(uintptr_t)object;
    out.r6 = saved_r6;
    out.r7 = saved_r7;
    out.lr = saved_lr;   /* the return address the pop jumps to */
    return out;
}

/* sub_812DD08(r4-r7, lr, r5 = object) -> r0; other registers are left as the handler leaves them. */
Next sub_812DD08(void) {
    HandlerReturn ret = dispatch_handler(R4, G(SubMenu, R5), R6, R7, LR);
    R0 = ret.r0;
    R4 = ret.r4;
    R5 = ret.r5;
    R6 = ret.r6;
    R7 = ret.r7;
    LR = ret.lr;
    RETURN_TO_CALLER();
}

/* ── sub_812E264 ── */
/* Calls the table handler selected by the byte at record+3. The byte is used as a
 * raw byte offset into the table, not as an entry index, so entries sit at offsets 0 and 4. */

/* register form: calls a guest code address (mov lr, pc; bx rN) with R0 = entry and R1 = index,
 * matching the original's register state at the bx. */
static void call_code_address(u32 entry, u32 index) {
    GUEST_CALL_ADDR(entry);
}

static void call_selected_handler(u32 record) {
    u32 index = LD8(record + 3);
    u32 entry = LD32(A_off_812E278 + index);
    call_code_address(entry, index);
}

/* sub_812E264(r5 = record) -> handler's registers, flags and lr as the handler leaves them */
Next sub_812E264(void) {
    call_selected_handler(R5);
    RETURN_TO_CALLER();
}

/* ── sub_812E584 ── */
/* Object state byte at +0xC selects one of four handlers. The table is indexed
 * by the raw byte value, so each entry is read at offset `state`, not `state * 4`. */
#define OBJECT_STATE_OFFSET 0xC

/* Calls the handler with r0 = handler address and r1 = state index.
 * Returns r0 as the handler left it. */
static u32 call_state_handler(u32 handler, u32 state_index) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state_index;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Runs the state handler for the object at `object`. Returns r0 as the handler left it. */
static u32 dispatch_object_state(u32 object) {
    u32 state_index = LD8(object + OBJECT_STATE_OFFSET);
    u32 handler = off_812E598[state_index / sizeof(*off_812E598)];
    return call_state_handler(handler, state_index);
}

/* sub_812E584(r5 = object) -> r0..r12, lr as the handler left them */
Next sub_812E584(void) {
    R0 = dispatch_object_state(R5);
    RETURN_TO_CALLER();
}
