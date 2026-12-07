```c
#define OBJECT_FLAGS_MASK  0xA000
#define FLAGGED_OFFSET     0x3C

/* Look up a value in the table at off_80FDF80 through sub_800FE28, and move it
 * on by 0x3C when the object has one of the OBJECT_FLAGS_MASK flags set. */
static u32 flagged_lookup(u32 object) {
    u32 value = call_sub_800FE28(A_off_80FDF80, object).r0;
    u32 flags = call_object_getFlag(object);
    if (flags & OBJECT_FLAGS_MASK)
        value += FLAGGED_OFFSET;
    return value;
}

/* sub_80FDF60(r5 = object) -> r0 */
Next sub_80FDF60(void) {
    R0 = flagged_lookup(R5);
    RETURN_TO_CALLER();
}
```
