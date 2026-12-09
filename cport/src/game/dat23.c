/*
 * dat23.c: readable functions of bn6f dat23.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── dispatch_8089E90 ── */
/* Offsets used to find the overworld player object from the toolkit. */
#define TOOLKIT_GAME_STATE_PTR     0x3C
#define GAME_STATE_PLAYER_OBJ_PTR  0x18

/* register form: the state handler is reached through a jump table and takes its
 * context in r5 (controller), r6 (player object) and r7 (controller's word at +4).
 * r1 still holds the table address on entry, as in the original. The handler may
 * change r4-r7, which this function's callers expect to be preserved. */
static u32 call_state_handler(u32 handler, u32 table, u32 controller,
                              u32 player_object, u32 context) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = handler;
    R1 = table;
    R5 = controller;
    R6 = player_object;
    R7 = context;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return R0;
}

/* Run the handler for the controller's current state (its first byte) and
 * return the handler's result. */
static u32 run_controller_state(u32 controller, u32 toolkit) {
    u32 context = LD32(controller + 4);
    u32 game_state = LD32(toolkit + TOOLKIT_GAME_STATE_PTR);
    u32 player_object = LD32(game_state + GAME_STATE_PLAYER_OBJ_PTR);
    u32 state = LD8(controller);
    u32 handler = LD32(A_off_8089EB0 + state * 4);

    return call_state_handler(handler, A_off_8089EB0, controller,
                              player_object, context);
}

/* dispatch_8089E90(r5 = controller, r10 = toolkit) -> Z/N from the handler's result */
Next dispatch_8089E90(void) {
    u32 result = run_controller_state(R5, R10);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}
