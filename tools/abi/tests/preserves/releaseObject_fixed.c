/* preserves.py --test: battle_releaseObject_80D9532 as commit db481a6e fixed it (r5 left alone): nothing to report. */
/* expect battle_releaseObject_80D9532: - */
#include "game.h"

/* ── battle_releaseObject_80D9532 ── */
/* Release a sub-object that was handed to us in r0:
 *   - clear the pointer the object keeps at offset 0x60 (its owner's slot for it),
 *   - set CurAction (offset 9) to 0xC, the action that destroys it on its next update.
 * If r0 is NULL there is nothing to do. The caller's r5 is left alone: the
 * original works on the object in r5 but saves and restores the caller's
 * (push {r5,lr} ... pop {r5,pc}), and both callers (ai_attackCleanSubObjects,
 * ai_attackFreeAuxObjects) go on using their own r5. The flags left behind are those of
 * `cmp r0, #0`: carry set, overflow clear. */
static void release_object(u32 object) {
    if (object == 0)
        return;

    ST32(LD32(object + 0x60), 0);   /* *object->field60 = NULL */
    ST8(object + 9, 0xC);           /* object->CurAction = 12 */
}

/* battle_releaseObject_80D9532(r0 = object) -> void; r5 preserved, flags C/V from the
 * initial comparison */
Next battle_releaseObject_80D9532(void) {
    release_object(R0);
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}
