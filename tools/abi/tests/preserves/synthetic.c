/* preserves.py --test: synthetic readable functions (no such game functions) for what the analysis
 * follows. Each `contract` line stands in for the lifted header of an original; each `expect` line
 * lists what must be reported for that function (`-` for nothing). */
#include "game.h"

/* A lifted callee that writes r4 and the flags (and r0-r3), restores nothing. */
/* contract abiPres_clobbersR4: outputs: r0; clobbers: nz c v r1 r2 r3 r4 lr; preserved: - */
/* A lifted callee that pushes and pops r4-r7. */
/* contract abiPres_keepsR4R7: outputs: r0; clobbers: nz c v r1 r2 r3 lr; preserved: r4 r5 r6 r7 */

/* Saved in a local at entry and written back on every path: restored. */
/* contract abiPres_savedInLocal: outputs: r0; clobbers: nz c v r1 r2 r3 lr; preserved: r4 */
/* expect abiPres_savedInLocal: - */
Next abiPres_savedInLocal(void) {
    u32 keep = R4;
    R0 = 1;
    GUEST_CALL(abiPres_clobbersR4);
    if (R0 == 0) {
        R4 = keep;
        RETURN_TO_CALLER();
    }
    R4 = keep;
    RETURN_TO_CALLER();
}

/* One path forgets to write it back. */
/* contract abiPres_missedOnePath: outputs: r0; clobbers: nz c v r1 r2 r3 lr; preserved: r4 */
/* expect abiPres_missedOnePath: r4 */
Next abiPres_missedOnePath(void) {
    u32 keep = R4;
    GUEST_CALL(abiPres_clobbersR4);
    if (R0 == 0)
        RETURN_TO_CALLER();
    R4 = keep;
    RETURN_TO_CALLER();
}

/* push {r4,lr} ... pop {r4,pc} on the guest stack, with a loop and a goto in between. */
/* contract abiPres_guestStack: outputs: r0; clobbers: nz c v r1 r2 r3 lr; preserved: r4 */
/* expect abiPres_guestStack: - */
Next abiPres_guestStack(void) {
    SP -= 8;
    ST32(SP, R4);
    ST32(SP + 4, LR);
    for (u32 i = 0; i < 3; i++) {
        GUEST_CALL(abiPres_clobbersR4);
        if (R0 == 7)
            goto done;
    }
done:
    R4 = LD32(SP);
    SP += 8;
    RETURN_TO_CALLER();
}

/* sp not given back on one path. */
/* contract abiPres_spLeak: outputs: r0; clobbers: nz c v r1 r2 r3 lr; preserved: - */
/* expect abiPres_spLeak: sp */
Next abiPres_spLeak(void) {
    SP -= 4;
    if (R0 == 0)
        RETURN_TO_CALLER();
    SP += 4;
    RETURN_TO_CALLER();
}

/* A register-form helper writes r5 and gives it back through an out pointer and a struct. */
typedef struct { u32 r4, r5; } AbiPresPair;
static void abiPres_helperOut(u32 x, u32 *out_r5) {
    R5 = x;
    GUEST_CALL(abiPres_keepsR4R7);
    *out_r5 = R5;
}
static AbiPresPair abiPres_helperPair(u32 r4, u32 r5) {
    AbiPresPair p = { r4, r5 };
    R4 = 9;
    return p;
}
/* contract abiPres_helpers: outputs: r0; clobbers: nz c v r1 r2 r3 lr; preserved: r4 r5 */
/* expect abiPres_helpers: - */
Next abiPres_helpers(void) {
    u32 r5 = R5;
    u32 got;
    abiPres_helperOut(R0, &got);
    AbiPresPair p = abiPres_helperPair(R4, r5);
    R0 = got;
    R4 = p.r4;
    R5 = p.r5;
    RETURN_TO_CALLER();
}

/* The struct comes back with the callee's r5, not the entry r5: changed. */
static AbiPresPair abiPres_wrapper(u32 r4) {
    R4 = r4;
    GUEST_CALL(abiPres_clobbersR4);
    return (AbiPresPair){ R4, R5 };
}
/* contract abiPres_returnsCalleeR4: outputs: r0; clobbers: nz c v r1 r2 r3 lr; preserved: r4 */
/* expect abiPres_returnsCalleeR4: r4 */
Next abiPres_returnsCalleeR4(void) {
    AbiPresPair p = abiPres_wrapper(R1);
    R4 = p.r4;
    RETURN_TO_CALLER();
}

/* Flags the original never writes, and a register it never writes (r8). */
/* contract abiPres_flagsAndHigh: outputs: r0; clobbers: nz c r1 lr; preserved: - */
/* expect abiPres_flagsAndHigh: v r8 */
Next abiPres_flagsAndHigh(void) {
    SET_FLAGS_CMP(R0, 1);
    R8 = R0;
    RETURN_TO_CALLER();
}

/* A callee that keeps r4-r7 changes nothing it may not; the callee's own writes it may make. */
/* contract abiPres_viaKeeper: outputs: r0; clobbers: nz c v r1 r2 r3 lr; preserved: r4 */
/* expect abiPres_viaKeeper: - */
Next abiPres_viaKeeper(void) {
    switch (R0) {
    case 0:
        GUEST_CALL(abiPres_keepsR4R7);
        break;
    default:
        R1 = 2;
        break;
    }
    RETURN_TO_CALLER();
}

/* A readable entry called with GUEST_CALL counts with what its C leaves changed within its
 * original's set: abiPres_flagsAndHigh's own r8 is reported at it, not again here. */
/* contract abiPres_callsReadable: outputs: r0; clobbers: nz c v r1 lr; preserved: - */
/* expect abiPres_callsReadable: - */
Next abiPres_callsReadable(void) {
    GUEST_CALL(abiPres_flagsAndHigh);
    RETURN_TO_CALLER();
}
