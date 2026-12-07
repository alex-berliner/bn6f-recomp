```c
#define OBJ_CUR_STATE   0x08
#define OBJ_CUR_TIMER   0x13
#define CUR_STATE_DONE  0x3F

/* Mark the battle object's cursor as done: play the cursor sound, clear its timer and set its
 * state to CUR_STATE_DONE, unless it already is. Returns the state byte left in r0. */
static u32 mark_cur_done(u32 obj, u32 r2) {
    if (LD8(obj + OBJ_CUR_STATE) == CUR_STATE_DONE)
        return CUR_STATE_DONE;
    call_PlaySoundEffect(SOUND_CUR_MOVE_80, r2);
    ST8(obj + OBJ_CUR_TIMER, 0);
    ST8(obj + OBJ_CUR_STATE, CUR_STATE_DONE);
    return CUR_STATE_DONE;
}

/* markBattleObjCurDone_803ABDC(r2, r5 = battle object) -> r0 */
Next markBattleObjCurDone_803ABDC(void) {
    R0 = mark_cur_done(R5, R2);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
```
