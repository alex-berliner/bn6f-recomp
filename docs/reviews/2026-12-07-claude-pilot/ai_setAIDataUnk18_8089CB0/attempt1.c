```c
#define AI_DATA_UNK18 0x18

/* Store a halfword into the AI data field at offset 0x18. */
static void set_ai_data_unk18(u32 aiData, u16 value) {
    ST16(aiData + AI_DATA_UNK18, value);
}

/* ai_setAIDataUnk18_8089CB0(r0 = value, r5 = AI data) */
Next ai_setAIDataUnk18_8089CB0(void) {
    set_ai_data_unk18(R5, (u16)R0);
    RETURN_TO_CALLER();
}
```
