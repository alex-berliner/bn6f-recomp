/*
 * dat31.c: readable functions of bn6f dat31.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── object_initType41State ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_object_spawnLinkedType41Helper_result;
/* register form: generated wrapper: object_spawnLinkedType41Helper has no typed C interface yet */
static inline call_object_spawnLinkedType41Helper_result call_object_spawnLinkedType41Helper(u32 r3, u32 r4, u32 r5) {
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(object_spawnLinkedType41Helper);
    return (call_object_spawnLinkedType41Helper_result){ R0, R1, R2, R3, R5, R6, R7 };
}

/* Set up an object of type 41: spawn its linked helper object (variant chosen by
 * bit 0 of the AI data's version byte), store the helper in the object's
 * extra vars, then switch the AI to script 4 at sub-state 0. */
static void init_type41_state(u32 helperArg, u32 aiData, u32 object, u32 aiState) {
    u32 variant = LD8(aiData + oAIData_Version_16) & 1;
    u32 linkedHelper = call_object_spawnLinkedType41Helper(helperArg, variant, object).r0;

    ST32(object + oBattleObject_ExtraVars, linkedHelper);
    ST8(aiState + oAIState_ScriptId, 4);
    ST16(aiState + oAIState_SubState, 0);
}

/* object_initType41State(r3 = helper arg, r4 = AI data, r5 = battle object, r6 = AI state)
 * r1/r3/r5 are left behind by the helper call. The helper call passes the variant in
 * r4, so r4 is restored afterwards (the original pushes/pops it). */
Next object_initType41State(void) {
    u32 aiData = R4;
    init_type41_state(R3, aiData, R5, R6);
    R4 = aiData;
    RETURN_TO_CALLER();
}

/* ── battleInitObjectExtraVarsFromVersion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_sub_810DCCE_result;
/* register form: generated wrapper: sub_810DCCE has no typed C interface yet */
static inline call_sub_810DCCE_result call_sub_810DCCE(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_810DCCE);
    return (call_sub_810DCCE_result){ R3, R4, R5, R6, R7 };
}

/* Entries per half of the version table: the second value sits this far past the first. */
#define VERSION_TABLE_STRIDE 6

typedef struct {
    u32 secondValue;   /* last value written, to ExtraVars+4 */
    u32 table;         /* address of the version table */
    u32 version;       /* AI version used to index the table */
} VersionExtraVars;

/* Set a battle object's first two extra vars according to its AI version. */
static VersionExtraVars init_extra_vars_from_version(u32 object) {
    VersionExtraVars result;
    u32 battleObject = call_sub_810DCCE(object).r5;
    u32 aiData = LD32(battleObject + oBattleObject_AIDataPtr);

    result.version = LD8(aiData + oAIData_Version_16);
    result.table = A_byte_810D964;

    ST32(battleObject + oBattleObject_ExtraVars, LD8(result.table + result.version));

    result.secondValue = LD8(result.table + result.version + VERSION_TABLE_STRIDE);
    ST32(battleObject + (oBattleObject_ExtraVars + 4), result.secondValue);

    return result;
}

/* battleInitObjectExtraVarsFromVersion(r5 = battle object) */
Next battleInitObjectExtraVarsFromVersion(void) {
    VersionExtraVars result = init_extra_vars_from_version(R5);
    R0 = result.secondValue;
    R1 = result.table;
    R2 = result.version + VERSION_TABLE_STRIDE;
    SET_FLAGS_ADD(result.version, VERSION_TABLE_STRIDE);
    RETURN_TO_CALLER();
}
