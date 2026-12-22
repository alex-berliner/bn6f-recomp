/* RETURN_POP_FRAME (game.h): a shared tail whose final `pop {r4,pc}` takes off the frame its caller pushed.
 * The right mask gives the caller r4 and sp back; a wrong one must be reported (batch 417, 2026-12-22). */
#include "game.h"

/* contract popFrame_tail: outputs: -; clobbers: r0; preserved: r5 */
/* expect popFrame_tail: r4 sp */
Next popFrame_tail(void) {
    R0 = 1;
    RETURN_POP_FRAME(1u << 4);
}

/* contract popFrame_caller: outputs: -; clobbers: r0; preserved: r4 */
/* expect popFrame_caller: - */
Next popFrame_caller(void) {
    SP -= 8;
    ST32(SP, R4);
    ST32(SP + 4, LR);
    R4 = 0;
    GUEST_CALL(popFrame_tail);
    RETURN_TO_CALLER();
}

/* contract popFrame_wrongTail: outputs: -; clobbers: r0; preserved: r5 */
/* expect popFrame_wrongTail: r5 r4 sp */
Next popFrame_wrongTail(void) {
    RETURN_POP_FRAME(1u << 4 | 1u << 5);
}

/* contract popFrame_wrongCaller: outputs: -; clobbers: r0; preserved: r4 */
/* expect popFrame_wrongCaller: r5 sp */
Next popFrame_wrongCaller(void) {
    SP -= 8;
    ST32(SP, R4);
    ST32(SP + 4, LR);
    R4 = 0;
    GUEST_CALL(popFrame_wrongTail);
    RETURN_TO_CALLER();
}

/* The same call by address (chatbox_runScript_803FD9C calls loc_803FDA8 so): run_tests() gives the first contract of
 * a file the address 0x09000000. */
/* contract popFrame_addrCaller: outputs: -; clobbers: r0; preserved: r4 */
/* expect popFrame_addrCaller: - */
Next popFrame_addrCaller(void) {
    SP -= 8;
    ST32(SP, R4);
    ST32(SP + 4, LR);
    R4 = 0;
    GUEST_CALL_ADDR(0x09000000);
    RETURN_TO_CALLER();
}
