```c
#define AI_TARGET_FIELD_64   0x64
#define AI_TARGET_FIELD_10   0x10

/* Clear two fields of the object the AI is targeting; returns that target object. */
static u32 clear_ai_target_fields(u32 battleObject) {
    u32 aiData = LD32(battleObject + oBattleObject_AIDataPtr);
    u32 target = LD32(aiData + oAIData_TargetObjectPtr);
    ST32(target + AI_TARGET_FIELD_64, 0);
    ST8(target + AI_TARGET_FIELD_10, 0);
    return target;
}

/* battleObject_clearAIDataUnknown_80E1662(r5 = battle object) -> r0 = 0, r1 = target, Z set */
Next battleObject_clearAIDataUnknown_80E1662(void) {
    R1 = clear_ai_target_fields(R5);
    R0 = 0;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}
```
