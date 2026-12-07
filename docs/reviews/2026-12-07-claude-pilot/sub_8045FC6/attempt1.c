```c
/* register form: the original saves LR and r0-r3 on the stack and jumps into code shared with
 * its neighbours (loc_8045FEE) that pops them again; C cannot express that shared stack frame. */
static void run_animation_tail(void) {
    SP -= 4;
    ST32(SP, LR);
    SP -= 16;
    ST32(SP + 0, R0);
    ST32(SP + 4, R1);
    ST32(SP + 8, R2);
    ST32(SP + 12, R3);
    R0 = 1;
    R3 = 0;
    GUEST_CALL(loc_8045FEE);
}

Next sub_8045FC6(void) {
    run_animation_tail();
    RETURN_TO_CALLER();
}
```
