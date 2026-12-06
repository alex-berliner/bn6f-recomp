/* preserves.py --test: callees whose lifted headers are wider than their code, worked out from
 * their instructions (tools/abi/asm_sim.py). The roots are synthetic (their contracts below); the
 * callees are real bn6f functions. */
#include "game.h"

/* 1. A shared epilogue: battleObject_resolveEmotionPaletteAltEntry pushes {r4,r6,lr} and ends with
 * `b loc_801E6B2`, inside battleObject_resolveEmotionPalette_801E6A8, whose `pop {r4,r6,pc}`
 * restores them. Its header calls r4 and r6 clobbered. */
/* contract abiPres_sharedEpilogue: outputs: r0 r1; clobbers: nz c v r2 r3 lr; preserved: r4 r6 */
/* expect abiPres_sharedEpilogue: - */
Next abiPres_sharedEpilogue(void) {
    GUEST_CALL(battleObject_resolveEmotionPaletteAltEntry);
    RETURN_TO_CALLER();
}

/* ... while a callee that really leaves r4 changed (enemy_getArmPosition_800F26C returns a value
 * in r4) is still reported. */
/* contract abiPres_realR4: outputs: r0 r1 r2 r3; clobbers: nz c v lr; preserved: r4 */
/* expect abiPres_realR4: r4 */
Next abiPres_realR4(void) {
    GUEST_CALL(enemy_getArmPosition_800F26C);
    RETURN_TO_CALLER();
}

/* 2. A dispatcher whose argument picks the handler: dispatch_801DA48 runs the table entry of every
 * set bit of r0; 0x4000 runs only sub_801E5EC (entry 14), which leaves r4-r12 alone. */
/* contract abiPres_dispatchOne: outputs: r0 r1 r2 r3; clobbers: nz c v lr; preserved: r4 r5 r6 r7 r8 */
/* expect abiPres_dispatchOne: - */
Next abiPres_dispatchOne(void) {
    R0 = 0x4000;
    GUEST_CALL(dispatch_801DA48);
    RETURN_TO_CALLER();
}

/* ... and an argument that is not known runs any handler of the table: ow_patchBackgroundStrip
 * leaves r4 changed, and sub_801E1E4 reaches iCopyBackgroundTiles (ARM code in IWRAM, not
 * followed), which its header charges with r8-r12. */
/* contract abiPres_dispatchAny: outputs: r0 r1 r2 r3; clobbers: nz c v lr; preserved: r4 r5 r6 r7 r8 */
/* expect abiPres_dispatchAny: r4 r8 r9 r10 r11 r12 */
Next abiPres_dispatchAny(void) {
    R0 = R1;
    GUEST_CALL(dispatch_801DA48);
    RETURN_TO_CALLER();
}

/* 3. Over-wide headers: checkZCoordModifiers_8031612's indirect call goes through a jump table
 * whose handlers leave r10 alone; mplay_trackHandler_814ECB4 tail-calls through the stub
 * rfufunc_tailCallStub_814DA64 to the handler the routes observed there (SoundMainBTM,
 * RealClearChain), which write r0-r4 and r12 and give r4 back. */
/* contract abiPres_overWide: outputs: r0 r1 r2 r3; clobbers: nz c v r12 lr; preserved: r4 r5 r6 r7 r10 */
/* expect abiPres_overWide: - */
Next abiPres_overWide(void) {
    GUEST_CALL(checkZCoordModifiers_8031612);
    GUEST_CALL(mplay_trackHandler_814ECB4);
    RETURN_TO_CALLER();
}
