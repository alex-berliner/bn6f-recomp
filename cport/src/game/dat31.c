/*
 * dat31.c: readable functions of bn6f dat31.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_810C720 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; bool z, n; } call_battle_ResetObjectActionState_80165B8_result;
/* register form: generated wrapper: battle_ResetObjectActionState_80165B8 has no typed C interface yet */
static inline call_battle_ResetObjectActionState_80165B8_result call_battle_ResetObjectActionState_80165B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ResetObjectActionState_80165B8);
    return (call_battle_ResetObjectActionState_80165B8_result){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Value written to the collision data's stamina damage counter disabler. */
#define STAMINA_COUNTER_DISABLE_VALUE 0xA

/* Disable the object's stamina damage counter, then reset its action state.
 * Returns the value written, which the original leaves in r1 for its caller. */
static u32 disable_stamina_counter_and_reset_action(u32 object) {
    u32 collision = LD32(object + oBattleObject_CollisionDataPtr);
    u32 value = STAMINA_COUNTER_DISABLE_VALUE;

    ST8(collision + oCollisionData_StaminaDamageCounterDisabler, value);
    call_battle_ResetObjectActionState_80165B8(object);
    return value;
}

/* sub_810C720(r5 = battle object) -> r1 */
Next sub_810C720(void) {
    R1 = disable_stamina_counter_and_reset_action(R5);
    RETURN_TO_CALLER();
}

/* ── aiAttack_runCurrentStepHandler_810C9B8 ── */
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
static void run_attack_step(u32 attackVars_addr) {
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    u32 stepOffset = attackVars->HitElement;
    u32 handler = LD32(AI_ATTACK_STEP_TABLE + stepOffset);
    call_attack_step_handler(stepOffset, handler);
}

/* aiAttack_runCurrentStepHandler_810C9B8(r7 = AI attack vars; r4/r5/r6/r10 pass through to the step handler) */
Next aiAttack_runCurrentStepHandler_810C9B8(void) {
    run_attack_step(R7);
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnFrontPanelRegion_810CD38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result call_object_getFrontDirection(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result){ R0 };
}

typedef struct { u32 r1, r2, r3, r5; } call_object_spawnCollisionRegion_result;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result call_object_spawnCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result){ R1, R2, R3, R5 };
}

/* Constants handed to object_spawnCollisionRegion for this attack. */
#define FRONT_REGION_PARAMS 0x4050101
#define FRONT_REGION_R2     1
#define FRONT_REGION_R3     0x100000

/* Spawn a collision region on the panel directly in front of the attacker,
 * carrying the attack's damage. region_arg is forwarded to the region as is. */
static void spawn_front_panel_region(u32 region_arg, u32 object_addr, u32 attack_vars_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    AIAttackVars *attack_vars = G(AIAttackVars, attack_vars_addr);
    u32 damage = LD32(attack_vars_addr + oAIAttackVars_Damage);

    /* one column ahead of the attacker, in the same row */
    u32 panel_x = call_object_getFrontDirection(object_addr).r0;
    panel_x += object->PanelX;
    u32 panel_y = object->PanelY;

    call_object_spawnCollisionRegion(panel_x, panel_y, FRONT_REGION_R2, FRONT_REGION_R3,
                                     FRONT_REGION_PARAMS, object_addr, damage, region_arg);
}

/* aiAttack_spawnFrontPanelRegion_810CD38(r0 = region argument, r5 = attacking object, r7 = AI attack vars) */
Next aiAttack_spawnFrontPanelRegion_810CD38(void) {
    /* r4, r6 and r7 carry arguments to the callee but must come back unchanged */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_front_panel_region(R0, R5, R7);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_getPanelPos_810CF40 ── */
/* Panel coordinates of a battle object. */
typedef struct {
    u32 panelX;
    u32 panelY;
} PanelPos;

/* Read the object's current panel column and row. */
static PanelPos get_object_panel(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    PanelPos pos;
    pos.panelX = object->PanelX;
    pos.panelY = object->PanelY;
    return pos;
}

/* battleObject_getPanelPos_810CF40(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battleObject_getPanelPos_810CF40(void) {
    PanelPos pos = get_object_panel(R5);
    R0 = pos.panelX;
    R1 = pos.panelY;
    RETURN_TO_CALLER();
}

/* ── battleObject_runAiScriptStateHandler_810D130 ── */
/* The AI state block sits this far into the object's AI data. */
#define AI_STATE_OFFSET 0x80

/* register form: the handler is reached through a jump table and expects the AI
 * data in r4 and the AI state block in r6, which this function must preserve. */
static void call_state_handler(u32 handler, u32 script_id, u32 ai_data) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;

    R0 = script_id;
    R1 = handler;
    R4 = ai_data;
    R6 = ai_data + AI_STATE_OFFSET;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R6 = saved_r6;
}

/* Run the handler for the object's current AI script:
 * object_initType41State or sub_810D168. The script ID is a byte offset into the table. */
static void run_ai_script_state(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 ai_data = object->AIDataPtr;
    u32 script_id = LD8(ai_data + AI_STATE_OFFSET + oAIState_ScriptId);
    u32 handler = LD32(A_aiScriptStateHandlerTable_810D148 + script_id);

    call_state_handler(handler, script_id, ai_data);
}

/* battleObject_runAiScriptStateHandler_810D130(r5 = battle object); r3, r5 and r10 pass through to the handler */
Next battleObject_runAiScriptStateHandler_810D130(void) {
    run_ai_script_state(R5);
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
static void init_type41_state(u32 helperArg, u32 aiData_addr, u32 object_addr, u32 aiState_addr) {
    AIData *aiData = G(AIData, aiData_addr);
    BattleObject *object = G(BattleObject, object_addr);
    AIState *aiState = G(AIState, aiState_addr);
    u32 variant = aiData->Version_16 & 1;
    u32 linkedHelper = call_object_spawnLinkedType41Helper(helperArg, variant, object_addr).r0;

    ST32(object_addr + oBattleObject_ExtraVars, linkedHelper);
    aiState->ScriptId = AI_SCRIPT_WAIT;
    ST16(aiState_addr + oAIState_SubState, 0);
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

/* ── sub_810D168 ── */
/* Empty hook: does nothing in the original game (just returns to its caller). */
static void sub_810D168_stub(void) {
}

/* sub_810D168() */
Next sub_810D168(void) {
    sub_810D168_stub();
    RETURN_TO_CALLER();
}

/* ── aiAttack_runCurrentStep_810D7E4 ── */
/* The attack-step state of an AI attack vars block is stored as a byte offset
 * into a table of 4-byte handler pointers (0, 4, 8, 12):
 *   0: ai_attackVars_stepChargeAndShoot_810D808
 *   4: battleAiAttackTick
 *   8: sub_810D8EA
 *  12: genericAI_exitAttackStateAfterDelay_81097BA */

/* Call one step handler of the jump table at its code address.
 * The handlers work on the caller's live registers (r2 r4 r5 r6 r7 r10 ...)
 * and leave their results in r1 r3 r5 r8-r12, which pass straight through. */
static void call_attack_step_handler_sub_810D7E4(u32 stepOffset, u32 handler) {
    /* register form: the original saves r6 around the jump-table call
       (push {r6,lr} / pop {r6,pc}), so it must survive whatever the handler does */
    u32 savedR6 = R6;
    R0 = stepOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R6 = savedR6;
}

/* Run the current step of this AI attack: look up its handler and call it. */
static void run_attack_step_sub_810D7E4(AIAttackVars *attackVars) {
    u32 stepOffset = attackVars->HitElement;
    u32 handler = LD32(A_off_810D7F8 + stepOffset);
    call_attack_step_handler_sub_810D7E4(stepOffset, handler);
}

/* aiAttack_runCurrentStep_810D7E4(r7 = AI attack vars; r2 r4 r5 r6 r10 passed through to the step handler)
 * -> r1 r3 r5 r8-r12 as the handler leaves them */
Next aiAttack_runCurrentStep_810D7E4(void) {
    run_attack_step_sub_810D7E4(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleInitObjectExtraVarsFromVersion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_sub_810DCCE_result;
/* register form: generated wrapper: battleObject_spawnOwnedObjectOnce_810DCCE has no typed C interface yet */
static inline call_sub_810DCCE_result call_sub_810DCCE(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_spawnOwnedObjectOnce_810DCCE);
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
    AIData *aiData = G(AIData, G(BattleObject, battleObject)->AIDataPtr);

    result.version = aiData->Version_16;
    result.table = A_battleAiVersionExtraVarTable_810D964;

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
