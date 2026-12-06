/* preserves.py --test: battle_releaseObject_80D9532 as it was before commit db481a6e (from
 * `git show 499f25ac:cport/src/game/asm31_80C6CE4.c`). The original pushes and pops r5; this C returned the
 * released object in r5, and a caller then freed the wrong object. The contract is the lifted header's.
 */
/* expect battle_releaseObject_80D9532: r5 */
#include "game.h"

/* ── battle_releaseObject_80D9532 ── */
/* Reset a battle object that was handed to us in r0:
 *   - clear the pointer the object keeps at offset 0x60 (its attached record),
 *   - store state 0xC at offset 9 (marks the object as finished/released).
 * If r0 is NULL there is nothing to do. Either way r5 comes back as the
 * object pointer (the original copies r0 into r5 before using it), and the
 * flags left behind are those of `cmp r0, #0`: carry set, overflow clear. */
static u32 release_object(u32 saved_r5, u32 object) {
    if (object == 0)
        return saved_r5;

    ST32(LD32(object + 0x60), 0);   /* *object->field60 = NULL */
    ST8(object + 9, 0xC);           /* object->state = 12 */
    return object;
}

/* battle_releaseObject_80D9532(r0 = object) -> r5 = object (or incoming r5 when r0 is NULL),
 * flags C/V from the initial comparison */
Next battle_releaseObject_80D9532(void) {
    R5 = release_object(R5, R0);
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

