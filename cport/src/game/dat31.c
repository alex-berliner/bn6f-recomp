/*
 * dat31.c: readable functions of bn6f dat31.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_810C9B8 ── */
/* Step handlers of this AI attack, indexed by the byte offset stored in
 * the attack vars (sub_810C9F4, ai_stepTargetPanelChoose, ..., object_releasePanelAndEffect,
 * genericAI_exitAttackStateAfterDelay_81097BA). */
#define AI_ATTACK_STEP_TABLE A_off_810C9CC

/* Call one step handler through its code address, as `mov lr, pc; bx r1` does.
 * The handler gets r0 = step offset and r1 = its own address. It also gets the
 * object registers r4/r5/r7/r10, which this code never touches. Its results in
 * r1/r3/r5/r8..r12 are left for our caller.
 * register form: indirect call through a jump table; the original also
 * pushes/pops r6 around the call, so r6 is restored afterwards. */
static void call_attack_step_handler(u32 stepOffset, u32 handler) {
    u32 savedR6 = R6;
    R0 = stepOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R6 = savedR6;
}

/* Run the current step of this AI attack state machine. */
static void run_attack_step(u32 attackVars) {
    u32 stepOffset = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(AI_ATTACK_STEP_TABLE + stepOffset);
    call_attack_step_handler(stepOffset, handler);
}

/* sub_810C9B8(r7 = AI attack vars; r4/r5/r6/r10 pass through to the step handler) */
Next sub_810C9B8(void) {
    run_attack_step(R7);
    RETURN_TO_CALLER();
}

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
