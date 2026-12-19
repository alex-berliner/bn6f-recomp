/*
 * dat31.c: readable functions of bn6f dat31.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_dispatchHitElementHandler_810C448 ── */
/* aiAttack_dispatchHitElementHandler_810C448: dispatch to the handler for this attack's hit element.
 * Looks up a code address in attackHitElementTablePtr_810C458's table by the
 * attack's HitElement byte (the original uses it as a byte offset, unscaled),
 * calls that handler with r0 = hit element and r7 = attack vars, then returns
 * to the caller. Returns the caller's return address, which the handler
 * clobbers through lr. */

/* Calls the handler at `handler` with r0 = hitElement and r7 = attackVars,
 * as the original's `mov lr, pc; bx r1` does. */
static void call_hit_element_handler(u32 handler, u32 hitElement, u32 attackVars) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = hitElement;
    R1 = handler;
    R7 = attackVars;
    GUEST_CALL_ADDR(handler);
}

/* Picks the handler for the attack's hit element, calls it, and returns the
 * caller's return address so the adapter can restore lr. */
static u32 dispatch_hit_element(u32 attackVars_addr, u32 returnAddress) {
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    u32 hitElement = attackVars->HitElement;
    u32 handler = off_810C45C[hitElement / sizeof(*off_810C45C)];
    call_hit_element_handler(handler, hitElement, attackVars_addr);
    return returnAddress;
}

/* aiAttack_dispatchHitElementHandler_810C448(r5, r6, r7 = attack vars, r10 = toolkit, lr = return address) */
Next aiAttack_dispatchHitElementHandler_810C448(void) {
    LR = dispatch_hit_element(R7, LR);
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnEffectAndHitObject_810C4B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){ R0, R1 };
}

typedef struct { u32 r5, r7; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ R5, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r7; } call_battle_spawnObject3COnPanel_result;
/* register form: generated wrapper: battle_spawnObject3COnPanel has no typed C interface yet */
static inline call_battle_spawnObject3COnPanel_result call_battle_spawnObject3COnPanel(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnObject3COnPanel);
    return (call_battle_spawnObject3COnPanel_result){ R1, R2, R3, R5, R7 };
}

/* aiAttack_spawnEffectAndHitObject_810C4B4: 0810C4B4-0810C4EE THUMB, bn6f dat31.s:109.
 * Sets the actor's animation to 2, spawns an effect object on its panel
 * (effect ID depends on alliance XOR direction flip), then spawns the hit
 * object on the same panel with the effect's attack vars' damage and sets
 * the hit element to 8. The wrappers leave r1/r3/r5 (and r7) as the
 * original returns them. */
static void spawn_attack_effect_and_hit(BattleObject *actor) {
    actor->CurAnim = CUR_ANIM_SETTLE;

    /* Effect object, spawned at the actor's panel. */
    call_object_getCoordinatesForPanels_result coords = call_object_getCoordinatesForPanels(
        (u32)actor->PanelX,
        (u32)actor->PanelY);

    u32 side = (u32)actor->Alliance ^ (u32)actor->DirectionFlip;
    u32 effectId = (side << 8) + 0x61;
    call_spawn_t1_0x0_EffectObject_result effect = call_spawn_t1_0x0_EffectObject(
        coords.r0, coords.r1, 0, effectId);

    /* The effect call returns the actor (r5) and attack vars (r7) used below. */
    u32 hitActor = effect.r5;
    u32 hitAttackVars = effect.r7;

    /* Hit object, spawned on the same panel with the attack's damage. */
    u32 panelX = (u32)G(BattleObject, hitActor)->PanelX;
    u32 panelY = (u32)G(BattleObject, hitActor)->PanelY;
    u32 damage = LD32(hitAttackVars + oAIAttackVars_Damage);
    call_battle_spawnObject3COnPanel_result hit = call_battle_spawnObject3COnPanel(
        panelX, panelY, 0, 0x10u << 16, 0x10000, hitActor, damage);

    /* Store the hit element through the attack vars the hit call returned (r7). */
    ST16(hit.r7 + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
}

Next aiAttack_spawnEffectAndHitObject_810C4B4(void) {
    /* The wrappers overwrite r4 and r6, but the original pushes and pops them,
     * so put back the entry values. */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    spawn_attack_effect_and_hit(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── sub_810C524 ── */
/* Run the hit element handler for the current attack.
 * The handler table is at A_off_810C538 (the literal pool at A_off_810C534 holds its address).
 * The index is a raw byte offset, not scaled by 4, so it is kept as is.
 * The handler gets the element and its own address; the attack variables pointer is left unchanged. */

/* register form: the handler is reached through a code address (mov lr, pc; bx rN),
 * so it has no typed signature. Whatever it leaves in the guest registers is the result. */
static void run_hit_handler(u32 element, u32 handler) {
    R0 = element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_hit_element_sub_810C524(AIAttackVars *attack_vars) {
    u32 element = attack_vars->HitElement;
    u32 handler = off_810C538[element / sizeof(*off_810C538)]; /* Hit element handler table, byte-indexed */
    run_hit_handler(element, handler);
}

Next sub_810C524(void) {
    dispatch_hit_element_sub_810C524(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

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

/* ── aiAttack_dispatchScriptInitHandler_810C72E ── */
/* Start the attack script for an object. Its AI state's script id picks an
 * init handler from the table at A_off_810C748. The handler is called with
 * the object, AI data and AI state in r5, r4 and r6. */
static void call_attack_init_handler(u32 handler, u32 script_id, u32 object,
                                     u32 ai_data, u32 ai_state) {
    /* register form: the original calls the handler through a code address
     * (mov lr, pc; bx r1) and restores r4, r6 and lr from the stack after it.
     * The caller's values are kept in locals and written back after the call. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_lr = LR;
    R0 = script_id;
    R1 = handler;
    R4 = ai_data;
    R5 = object;
    R6 = ai_state;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
    R6 = saved_r6;
    LR = saved_lr;
}

static void run_attack_script_init(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    AIData *ai_data = G(AIData, object->AIDataPtr);
    AIState *ai_state = G(AIState, (u32)(uintptr_t)ai_data + 0x80);
    u32 script_id = ai_state->ScriptId;
    /* The literal pool word at aiAttackScriptInitTablePtr_810C744 is the
     * address of the table itself. */
    u32 table = A_off_810C748;
    u32 handler = LD32(table + script_id);
    call_attack_init_handler(handler, script_id, object_addr, (u32)(uintptr_t)ai_data, (u32)(uintptr_t)ai_state);
}

/* aiAttack_dispatchScriptInitHandler_810C72E: dispatch to the attack script init handler for object r5.
 * Nothing is returned; r1, r3, r5, r8-r12 are left by the handler. */
Next aiAttack_dispatchScriptInitHandler_810C72E(void) {
    run_attack_script_init(R5);
    RETURN_TO_CALLER();
}

/* ── object_initSniperAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool c, v; } call_object_setAttack0_result_object_initSniperAttack;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_object_initSniperAttack call_object_setAttack0_object_initSniperAttack(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_object_initSniperAttack){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attack number handed to object_setAttack0 and the AI script step used by a Sniper attack. */
#define SNIPER_ATTACK_NUMBER 9
#define SNIPER_ATTACK_SCRIPT_ID 4

/* Start a Sniper style attack: load the first step timer for this enemy version,
 * set up the object's attack and switch the AI to the sniper attack script. */
static void init_sniper_attack(u32 ai_data_addr, u32 object, u32 ai_state_addr, u32 attack_vars_addr) {
    AIData *ai_data = G(AIData, ai_data_addr);
    AIState *ai_state = G(AIState, ai_state_addr);
    AIAttackVars *attack_vars = G(AIAttackVars, attack_vars_addr);
    u8 version = ai_data->Version_16;

    /* One step timer per version: 120, 100, 80, 60, 60, 60 */
    attack_vars->StepTimer = LD8(A_byte_810C770 + version);

    call_object_setAttack0_object_initSniperAttack(SNIPER_ATTACK_NUMBER, object);

    ai_state->ScriptId = SNIPER_ATTACK_SCRIPT_ID;
}

/* object_initSniperAttack(r4 = AI data, r5 = object, r6 = AI state, r7 = attack vars)
 * -> r1 as left by object_setAttack0 */
Next object_initSniperAttack(void) {
    init_sniper_attack(R4, R5, R6, R7);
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
static PanelPos get_object_panel(BattleObject *object) {
    PanelPos pos;
    pos.panelX = object->PanelX;
    pos.panelY = object->PanelY;
    return pos;
}

/* battleObject_getPanelPos_810CF40(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battleObject_getPanelPos_810CF40(void) {
    PanelPos pos = get_object_panel(G(BattleObject, R5));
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
 * object_initType41State or aiScript_emptyStateHandler_810D168. The script ID is a byte offset into the table. */
static void run_ai_script_state(BattleObject *object) {
    u32 ai_data = object->AIDataPtr;
    u32 script_id = LD8(ai_data + AI_STATE_OFFSET + oAIState_ScriptId);
    u32 handler = LD32(A_aiScriptStateHandlerTable_810D148 + script_id);

    call_state_handler(handler, script_id, ai_data);
}

/* battleObject_runAiScriptStateHandler_810D130(r5 = battle object); r3, r5 and r10 pass through to the handler */
Next battleObject_runAiScriptStateHandler_810D130(void) {
    run_ai_script_state(G(BattleObject, R5));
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

/* ── aiScript_emptyStateHandler_810D168 ── */
/* Empty hook: does nothing in the original game (just returns to its caller). */
static void sub_810D168_stub(void) {
}

/* aiScript_emptyStateHandler_810D168() */
Next aiScript_emptyStateHandler_810D168(void) {
    sub_810D168_stub();
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementHandler_810D258 ── */
/* Calls the attack handler at code address `handler` with r0 = hit element and
 * r1 = handler address, as the original sets them. The handler may clobber r6 and
 * lr, so both are restored afterwards: r6 for the caller, lr for the return. */
/* register form: calls through a code address (mov lr, pc; bx r1) */
static void call_attack_handler_sub_810D258(u32 handler, u32 hit_element) {
    u32 saved_r6 = R6;
    u32 saved_lr = LR;
    R0 = hit_element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R6 = saved_r6;
    LR = saved_lr;
}

/* Picks the attack handler by the attack's hit element and runs it.
 * The table is indexed by the raw byte value, as the original does. */
static void run_attack_hit_handler(AIAttackVars *attack_vars) {
    u32 hit_element = attack_vars->HitElement;
    u32 handler = off_810D26C[hit_element / sizeof(*off_810D26C)];
    call_attack_handler_sub_810D258(handler, hit_element);
}

/* aiAttack_dispatchHitElementHandler_810D258(r7 = attack vars): runs the handler for the attack's hit element.
 * The handler's results stay in the registers; r6 and lr are kept for the return. */
Next aiAttack_dispatchHitElementHandler_810D258(void) {
    run_attack_hit_handler(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_getAttackTargetCountByNameRange ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 count, alliance, arrayCursor, attackerAddr, loopState, slotState; } call_object_getEnemyByNameRange_result;
/* register form: generated wrapper: object_getEnemyByNameRange has no typed C interface yet */
static inline call_object_getEnemyByNameRange_result call_object_getEnemyByNameRange(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_getEnemyByNameRange);
    return (call_object_getEnemyByNameRange_result){ R0, R3, R4, R5, R6, R7 };
}

/* Name ID ranges of the two categories of enemy objects that are counted. */
enum {
    FIRST_NAME_RANGE_LOW = 1,
    FIRST_NAME_RANGE_HIGH = 0x36,
    SECOND_NAME_RANGE_LOW = 0x3D,
    SECOND_NAME_RANGE_HIGH = 0x184
};

/* Result of battle_getAttackTargetCountByNameRange: the summed target count, plus
 * the incoming values of two registers that the original restores on return. */
struct AttackTargetCount {
    u32 count;
    u32 savedArrayCursor;
    u32 savedLoopState;
};

/* Counts the enemy objects matching two name ranges for the attacker's alliance.
 * The pointers of the first category are written to the output array first; the
 * second category continues after them (the array advances by 4 bytes per entry).
 * The attacker object is the same one for both searches. */
static struct AttackTargetCount count_attack_targets(u32 outputArray, u32 incomingCursor, BattleObject *attacker, u32 attackerAddr, u32 incomingLoopState, u32 incomingSlotState) {
    struct AttackTargetCount out;

    /* First category. */
    call_object_getEnemyByNameRange_result first =
        call_object_getEnemyByNameRange(outputArray, FIRST_NAME_RANGE_LOW, FIRST_NAME_RANGE_HIGH, attacker->Alliance,
                                        outputArray, attackerAddr, incomingLoopState, incomingSlotState);
    u32 firstCount = first.count;

    /* Second category, appended after the first one's entries. */
    u32 secondAlliance = attacker->Alliance;
    call_object_getEnemyByNameRange_result second =
        call_object_getEnemyByNameRange((firstCount << 2) + first.arrayCursor, SECOND_NAME_RANGE_LOW, SECOND_NAME_RANGE_HIGH, secondAlliance,
                                        first.arrayCursor, first.attackerAddr, firstCount, first.slotState);

    out.count = second.count + firstCount;
    out.savedArrayCursor = incomingCursor;
    out.savedLoopState = incomingLoopState;
    return out;
}

/* battle_getAttackTargetCountByNameRange(output array, saved cursor, attacker, loop state, slot state) -> count */
Next battle_getAttackTargetCountByNameRange(void) {
    struct AttackTargetCount res = count_attack_targets(R0, R4, G(BattleObject, R5), R5, R6, R7);
    R0 = res.count;
    R4 = res.savedArrayCursor;
    R6 = res.savedLoopState;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runCurrentStep_810D7E4 ── */
/* The attack-step state of an AI attack vars block is stored as a byte offset
 * into a table of 4-byte handler pointers (0, 4, 8, 12):
 *   0: ai_attackVars_stepChargeAndShoot_810D808
 *   4: battleAiAttackTick
 *   8: sub_810D8EA
 *  12: genericAI_exitAttackStateAfterDelay_81097BA */

/* Look up the step handler in the jump table and call it at its code address.
 * The handlers work on the caller's live registers and leave their results
 * in the output registers, which pass straight through. */
static void call_attack_step_handler_sub_810D7E4(u32 stepOffset) {
    /* register form: the original saves r6 around the jump-table call
       (push {r6,lr} / pop {r6,pc}), so it must survive whatever the handler does;
       the table is ROM data with no struct, so the lookup stays here */
    u32 savedR6 = R6;
    u32 handler = LD32(A_off_810D7F8 + stepOffset);
    R0 = stepOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R6 = savedR6;
}

/* Run the current step of this AI attack: look up its handler and call it. */
static void run_attack_step_sub_810D7E4(AIAttackVars *attackVars) {
    u32 stepOffset = attackVars->HitElement;
    call_attack_step_handler_sub_810D7E4(stepOffset);
}

/* aiAttack_runCurrentStep_810D7E4(AI attack vars in R7; other live registers passed through to the step handler)
 * -> outputs as the handler leaves them */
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
