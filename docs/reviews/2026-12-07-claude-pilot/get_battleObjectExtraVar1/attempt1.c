```c
/* The second word of a battle object's extra-variable block. */
static u32 battle_object_extra_var1(u32 object) {
    return LD32(object + oBattleObject_ExtraVars + 4);
}

/* get_battleObjectExtraVar1(r5 = battle object) -> r0 */
Next get_battleObjectExtraVar1(void) {
    R0 = battle_object_extra_var1(R5);
    RETURN_TO_CALLER();
}
```
