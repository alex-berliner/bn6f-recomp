/*
 * asm32.c: readable functions of bn6f asm32.s, up to 0x08119438, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── battleObject_runPhaseUpdateWithTimerReset_810D970 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_ResetObjectTimerTo8_80C4072 has no typed C interface yet */
static inline void call_battle_ResetObjectTimerTo8_80C4072_sub_810D970(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ResetObjectTimerTo8_80C4072);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_objectUpdateDispatchPhase_80165C2_result_sub_810D970;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result_sub_810D970 call_battle_objectUpdateDispatchPhase_80165C2_sub_810D970(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result_sub_810D970){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object update for battleObject_runPhaseUpdateWithTimerReset_810D970. On the first phase (CurPhase == 0), clear
 * ExtraVars+0xC and, if ExtraVars+8 holds a timer, reset it to 8. Then run
 * the phase dispatcher. The dispatcher receives the same registers as the
 * caller passed in, with the object pointer in r5. */
static void update_battle_object_phase(u32 r2, u32 r3, u32 r4, u32 object_addr,
                                       u32 r6, u32 r7, u32 r8, u32 r9,
                                       u32 r11, u32 r12) {
    BattleObject *object = G(BattleObject, object_addr);
    if (object->CurPhase == 0) {
        ST32(object_addr + oBattleObject_ExtraVars + 0xC, 0);
        u32 timer = LD32(object_addr + oBattleObject_ExtraVars + 8);
        if (timer != 0)
            call_battle_ResetObjectTimerTo8_80C4072_sub_810D970(timer);
    }
    call_battle_objectUpdateDispatchPhase_80165C2_sub_810D970(r2, r3, r4, object_addr, r6, r7,
                                                  r8, r9, r11, r12);
}

/* battleObject_runPhaseUpdateWithTimerReset_810D970: object update entry point. The dispatcher's results are already
 * left in the guest registers by its wrapper, so there is nothing to write back. */
Next battleObject_runPhaseUpdateWithTimerReset_810D970(void) {
    update_battle_object_phase(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── aiStepDispatch_810D998 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_810DAF0_result;
/* register form: generated wrapper: battle_enemyAI_preCheckChipUsage_810DAF0 has no typed C interface yet */
static inline call_sub_810DAF0_result call_sub_810DAF0(u32 r4, u32 r5, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_enemyAI_preCheckChipUsage_810DAF0);
    return (call_sub_810DAF0_result){ R0, R1, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* aiStepDispatch_810D998: advance one step of the enemy AI state machine.
 * Calls a pre-check (battle_enemyAI_preCheckChipUsage_810DAF0); if it returns nonzero the AI is paused
 * and no handler runs. Otherwise the state byte stored in the AI block
 * (at the modified r6 from battle_enemyAI_preCheckChipUsage_810DAF0) indexes a four-entry jump table
 * whose handler runs in-place and sets the output registers.
 * r4 and r6 are preserved by push/pop: they always equal the entry values. */

struct ai_step_result {
    u32 r1, r5, r8, r9, r10, r11, r12;
};

/* register form: jump-table dispatch via bx; after the handler returns,
 * pop {r4,r6,pc} restores the entry values of the preserved registers. */
static struct ai_step_result call_ai_handler(u32 handler_addr, u32 state,
                                              u32 r4, u32 r5, u32 r6, u32 r7,
                                              u32 r8, u32 r9, u32 r10, u32 r11, u32 r12,
                                              u32 entry_r4, u32 entry_r6) {
    R0 = state;
    R1 = handler_addr;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R10 = r10;
    R11 = r11;
    R12 = r12;
    GUEST_CALL_ADDR(handler_addr);
    /* restore preserved registers: pop {r4,r6,pc} */
    R4 = entry_r4;
    R6 = entry_r6;
    struct ai_step_result out = { R1, R5, R8, R9, R10, R11, R12 };
    return out;
}

static struct ai_step_result ai_step(u32 r4, u32 r5, u32 r6, u32 r7,
                                      u32 r8, u32 r9, u32 r10, u32 r11, u32 r12) {
    call_sub_810DAF0_result pre = call_sub_810DAF0(r4, r5, r7, r8, r9, r11, r12);

    if (pre.r0 != 0) {
        /* register form: pop {r4,r6,pc} restores entry values after the pre-check
         * modified them; wrapper left R4/R6 changed but original pops them. */
        R4 = r4;
        R6 = r6;
        return (struct ai_step_result){ pre.r1, pre.r5, pre.r8, pre.r9,
                                        pre.r10, pre.r11, pre.r12 };
    }

    u32 state = LD8(pre.r6 + oAIState_ScriptId);
    u32 handler = LD32(A_off_810D9B4 + state);

    return call_ai_handler(handler, state,
                           pre.r4, pre.r5, pre.r6, pre.r7,
                           pre.r8, pre.r9, pre.r10, pre.r11, pre.r12,
                           r4, r6);
}

/* aiStepDispatch_810D998(r4..r12, lr) -> r1 r5 r8 r9 r10 r11 r12; preserves r4 r6 */
Next aiStepDispatch_810D998(void) {
    struct ai_step_result out = ai_step(R4, R5, R6, R7, R8, R9, R10, R11, R12);
    R1 = out.r1, R5 = out.r5, R8 = out.r8, R9 = out.r9,
    R10 = out.r10, R11 = out.r11, R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── sub_810DA00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_810DA00;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_810DA00 call_object_getFrontDirection_sub_810DA00(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_810DA00){ R0 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_sub_8109708_result_sub_810DA00;
/* register form: generated wrapper: pickRandomPanelByAlliance_8109708 has no typed C interface yet */
static inline call_sub_8109708_result_sub_810DA00 call_sub_8109708_sub_810DA00(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(pickRandomPanelByAlliance_8109708);
    return (call_sub_8109708_result_sub_810DA00){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

/* Front-panel check for sub_810DA00: read the panel ahead of the object, ask
 * pickRandomPanelByAlliance_8109708 whether it is blocked, then set the AI state's next script.
 * Blocked (non-zero): script 0x0C. Free: clear SubState and use script 0x08.
 * The callee's r1, r3 and r5 are left in place by the wrapper call. */
static void choose_script_for_front_panel(u32 object_addr, u32 aiState_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    AIState *aiState = G(AIState, aiState_addr);
    u32 frontDirection = call_object_getFrontDirection_sub_810DA00(object_addr).r0;
    u32 panelX = object->PanelX;
    u32 targetX = frontDirection + panelX;
    u32 panelY = object->PanelY;
    u32 extraVar = LD32(object_addr + (oBattleObject_ExtraVars + 4));
    u32 blocked = call_sub_8109708_sub_810DA00(targetX, panelY, extraVar, object_addr).r0;

    if (blocked != 0) {
        aiState->ScriptId = AI_SCRIPT_MOVE;
    } else {
        aiState->SubState = 0;
        aiState->ScriptId = AI_SCRIPT_ATTACK;
    }
}

/* sub_810DA00(r5 = object, r6 = AI state); r1, r3, r5 come from the callee. */
Next sub_810DA00(void) {
    choose_script_for_front_panel(R5, R6);
    RETURN_TO_CALLER();
}

/* ── aiStateDispatch_810DA24 ── */
/* Calls a handler through its code address: r0 = sub_state, r1 = handler.
 * The handler's return values stay in the registers, as the wrapper leaves them. */
static void call_sub_state_handler(u32 sub_state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = sub_state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Pushes the caller's LR, runs the AI sub-state handler for ai_state, pops LR.
 * Returns the popped LR, which the adapter must return to. The table is indexed
 * by the raw byte (ldr r1, [r1, r0]), so entry 0 is at +0 and entry 1 is at +4. */
static u32 run_ai_substate_handler(u32 ai_state, u32 saved_lr) {
    u32 sub_state = LD8(ai_state + oAIState_SubState);
    u32 handler = LD32(A_off_810DA44 + sub_state);
    u32 popped_lr;

    /* register form: the handler's r3 result depends on the guest stack pointer,
     * so the pushed LR must sit on the guest stack while the handler runs (push {lr}). */
    SP -= 4;
    ST32(SP, saved_lr);

    call_sub_state_handler(sub_state, handler);

    popped_lr = LD32(SP);   /* pop {pc}: the saved LR is the return address */
    SP += 4;
    return popped_lr;
}

/* aiStateDispatch_810DA24(r6 = AI state, lr = return address). The handler's results remain in
 * the registers. Returning goes through LR, so LR is set to the popped return address. */
Next aiStateDispatch_810DA24(void) {
    /* register form: the original returns by popping the saved LR into PC, so LR must
     * hold that address before RETURN_TO_CALLER(). LR is a clobbered register. */
    LR = run_ai_substate_handler(R6, LR);
    RETURN_TO_CALLER();
}

/* ── ai_selectMovementTarget_810DA4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result call_object_getFrontDirection(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result){ R0 };
}

typedef struct { u32 r0, r1; } call_sub_8109708_result;
/* register form: generated wrapper: pickRandomPanelByAlliance_8109708 has no typed C interface yet */
static inline call_sub_8109708_result call_sub_8109708(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(pickRandomPanelByAlliance_8109708);
    return (call_sub_8109708_result){ R0, R1 };
}

typedef struct { u32 r0, r2, r3, r5, r6, r7; } call_sub_80103F8_result;
/* register form: generated wrapper: battleObject_findClosestEnemyBattleObject_80103F8 has no typed C interface yet */
static inline call_sub_80103F8_result call_sub_80103F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_findClosestEnemyBattleObject_80103F8);
    return (call_sub_80103F8_result){ R0, R2, R3, R5, R6, R7 };
}

/* AI step: find a movement target tile for the battle object.
 * Reads the front direction, checks the panel ahead via pickRandomPanelByAlliance_8109708,
 * then (if walkable) locates the opposing alliance's object and picks
 * an X-coordinate relative to its panel range.  Writes four fields of
 * the AI state (r6) and leaves r1 = the range lower bound. */
static u32 ai_select_movement_target(u32 battle, u32 ai_state) {
    /* Probe the tile one step ahead of us. */
    call_object_getFrontDirection_result dir1 = call_object_getFrontDirection(battle);
    u32 front_x = dir1.r0 + LD8(battle + oBattleObject_PanelX);
    u32 front_y = LD8(battle + oBattleObject_PanelY);
    u32 extra_4 = LD32(battle + oBattleObject_ExtraVars + 4);

    call_sub_8109708_result walkable = call_sub_8109708(front_x, front_y, extra_4, battle);
    if (walkable.r0 != 0) {
        /* Panel is blocked – give up, set state byte to 0xC. */
        ST8(ai_state + oAIState_ScriptId, AI_SCRIPT_MOVE);
        return walkable.r1;
    }

    /* Find the opposing alliance's battle object. */
    u32 opposing = LD8(battle + oBattleObject_Alliance) ^ 1;
    call_sub_80103F8_result enemy_res = call_sub_80103F8(opposing, battle);
    u32 enemy = enemy_res.r0;

    ST8(ai_state + oAIState_AttackCounter, LD8(enemy + 0x13));

    /* Build the signed panel-X range [lo, hi] around our column. */
    call_object_getFrontDirection_result dir2 = call_object_getFrontDirection(battle);
    u32 d = dir2.r0;
    s32 px = LD8(battle + oBattleObject_PanelX);
    s32 lo = px + (s32)d;
    u32 extra_0 = LD32(battle + oBattleObject_ExtraVars);
    u32 offset = d * extra_0;
    s32 hi = px + (s32)offset;

    if (lo >= hi) {
        s32 tmp = lo;
        lo = hi;
        hi = tmp;
    }

    /* Decide target X: chase the enemy directly if in range, else step. */
    s32 enemy_x = LD8(enemy + 0x12);
    s32 target_x;
    if (enemy_x >= lo && enemy_x <= hi) {
        target_x = px;
    } else {
        target_x = enemy_x - offset;
    }

    ST8(ai_state + oAIState_TurnCounter, target_x);
    ST8(ai_state + oAIState_SubState, 4);

    return lo;
}

/* ai_selectMovementTarget_810DA4C(r5 = battle object, r6 = AI state, r10, lr) -> r1, r5 */
Next ai_selectMovementTarget_810DA4C(void) {
    R1 = ai_select_movement_target(R5, R6);
    RETURN_TO_CALLER();
}

/* ── battle_enemyAI_preCheckChipUsage_810DAF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 selected_chip, unused_1, unused_2, has_chip, attacker, unused_6, chip_param; } call_battle_getSelectedChipForUse_800ED90_result_battle_enemyAI_preCheckChipUsage_810DAF0;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battle_enemyAI_preCheckChipUsage_810DAF0 call_battle_getSelectedChipForUse_800ED90_battle_enemyAI_preCheckChipUsage_810DAF0(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battle_enemyAI_preCheckChipUsage_810DAF0){ R0, R1, R2, R3, R5, R6, R7 };
}

u32 battle_get_chip_use_frame_counter(u32 toolkit);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battle_enemyAI_preCheckChipUsage_810DAF0(void) {
    return battle_get_chip_use_frame_counter(A_eToolkit);
}

typedef struct { u32 action_state, unused_3, unused_4, attacker, unused_6, unused_7, unused_8, unused_9, unused_10, unused_11, unused_12; } call_somethingWriteChipParams_80126E4_result_battle_enemyAI_preCheckChipUsage_810DAF0;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result_battle_enemyAI_preCheckChipUsage_810DAF0 call_somethingWriteChipParams_80126E4_battle_enemyAI_preCheckChipUsage_810DAF0(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result_battle_enemyAI_preCheckChipUsage_810DAF0){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 unused_1, unused_2; } call_object_setAttack0_result_battle_enemyAI_preCheckChipUsage_810DAF0;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battle_enemyAI_preCheckChipUsage_810DAF0 call_object_setAttack0_battle_enemyAI_preCheckChipUsage_810DAF0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battle_enemyAI_preCheckChipUsage_810DAF0){ R1, R2 };
}

/* Typed interface of battleObject_decrementChipHeldAndClearChip_800F322: takes the battle object. */
void decrement_chip_held_and_clear_chip(u32 object);

/* Chip id is the low 9 bits of the selected-chip value (lsl #23 then lsr #23). */
#define CHIP_ID_MASK_battle_enemyAI_preCheckChipUsage_810DAF0 0x1FFu

/* Enemy AI may use a chip only when battle_getStateUnk40 reports at least this value. */
#define CHIP_USE_MIN_STATE_battle_enemyAI_preCheckChipUsage_810DAF0 0x12C

/* Pre-check result: used_chip is 1 if the enemy used a chip, else 0.
 * attacker is the battle object the check ran for. */
typedef struct { u32 used_chip; u32 attacker; } enemy_ai_precheck_result;

static enemy_ai_precheck_result enemy_ai_precheck_chip_usage(u32 hand_selector, u32 object) {
    /* Look up the chip the object has selected, from its side's hand when it has one. */
    call_battle_getSelectedChipForUse_800ED90_result_battle_enemyAI_preCheckChipUsage_810DAF0 selection =
        call_battle_getSelectedChipForUse_800ED90_battle_enemyAI_preCheckChipUsage_810DAF0(object, hand_selector, 0);

    /* The state getter does not change the object, so it is still the attacker here. */
    enemy_ai_precheck_result no_use = { 0, selection.attacker };

    /* No chip selected. */
    if (selection.has_chip == 0)
        return no_use;

    u32 chip_id = selection.selected_chip & CHIP_ID_MASK_battle_enemyAI_preCheckChipUsage_810DAF0;

    /* Only proceed once the enemy state has reached the threshold (signed compare). */
    if ((s32)call_battle_getStateUnk40_800A704_battle_enemyAI_preCheckChipUsage_810DAF0() < CHIP_USE_MIN_STATE_battle_enemyAI_preCheckChipUsage_810DAF0)
        return no_use;

    call_somethingWriteChipParams_80126E4_result_battle_enemyAI_preCheckChipUsage_810DAF0 write =
        call_somethingWriteChipParams_80126E4_battle_enemyAI_preCheckChipUsage_810DAF0(chip_id, selection.attacker, selection.chip_param);

    call_object_setAttack0_battle_enemyAI_preCheckChipUsage_810DAF0(write.action_state, write.attacker);
    decrement_chip_held_and_clear_chip(write.attacker);
    return (enemy_ai_precheck_result){ 1, write.attacker };
}

/* battle_enemyAI_preCheckChipUsage_810DAF0 (0x0810DAF0): r4 r5 r7 r10 in, r0 out (0 or 1). */
Next battle_enemyAI_preCheckChipUsage_810DAF0(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    enemy_ai_precheck_result result = enemy_ai_precheck_chip_usage(saved_r4, R5);
    R0 = result.used_chip;
    R5 = result.attacker;
    /* The original pops r4 and r6 back to their entry values, so restore them. */
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiStepPanelTowardTarget_810DB20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 paramWord, argsPtr; } call_GetAllianceDependentPanelParamArgs_result;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result call_GetAllianceDependentPanelParamArgs(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result){ R2, R3 };
}

typedef struct { u32 valid, spare_a, spare_b, spare_c, spare_d; } call_object_checkPanelParameters_result;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result call_object_checkPanelParameters(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result){ R0, R2, R3, R4, R5 };
}

/* aiStepPanelTowardTarget_810DB20: AI panel-step helper.
 *
 * Attempts to move a battle object one panel closer to its AI target.
 * Tries the Y axis first; if that yields a valid panel (checkPanelParameters
 * reports non-zero), returns the candidate (x, y).  Otherwise falls through
 * to try the X axis.  If neither axis produces a valid step, returns (0, y).
 *
 * Inputs:  the battle object pointer and the AI state pointer.
 * Outputs: candidate X (or 0 if no valid move) and candidate Y.
 */

typedef struct { u32 x; u32 y; } PanelStepResult;

static PanelStepResult ai_step_panel_toward_target(BattleObject *battle_obj, AIState *ai_state) {
    /* --- Y axis attempt --- */
    u32 target_y = ai_state->AttackCounter;
    u32 panel_y  = battle_obj->PanelY;

    if (panel_y != target_y) {
        /* Nudge Y one step toward the target. */
        u32 cand_y = (panel_y < target_y) ? (panel_y + 1) : (panel_y - 1);
        u32 cand_x = battle_obj->PanelX;

        call_GetAllianceDependentPanelParamArgs_result gp =
            call_GetAllianceDependentPanelParamArgs(A_byte_810DBF0, (uintptr_t)battle_obj);

        call_object_checkPanelParameters_result chk =
            call_object_checkPanelParameters(cand_x, cand_y, gp.paramWord, gp.argsPtr);

        if (chk.valid != 0) {
            PanelStepResult out = { cand_x, cand_y };
            return out;
        }
        /* Y step not valid; fall through to try X axis. */
    }

    /* --- X axis attempt --- */
    u32 panel_x  = battle_obj->PanelX;
    u32 target_x = ai_state->TurnCounter;

    if (panel_x == target_x) {
        /* Already aligned on X: no move possible. */
        PanelStepResult out = { 0, target_x };
        return out;
    }

    /* Nudge X one step toward the target. */
    u32 cand_x = (panel_x < target_x) ? (panel_x + 1) : (panel_x - 1);
    u32 cand_y = battle_obj->PanelY;

    call_GetAllianceDependentPanelParamArgs_result gp =
        call_GetAllianceDependentPanelParamArgs(A_byte_810DBF0, (uintptr_t)battle_obj);

    call_object_checkPanelParameters_result chk =
        call_object_checkPanelParameters(cand_x, cand_y, gp.paramWord, gp.argsPtr);

    if (chk.valid != 0) {
        PanelStepResult out = { cand_x, cand_y };
        return out;
    }

    /* No valid step found on either axis. */
    PanelStepResult out = { 0, cand_y };
    return out;
}

Next aiStepPanelTowardTarget_810DB20(void) {
    PanelStepResult res = ai_step_panel_toward_target(G(BattleObject, R5), G(AIState, R6));
    R0 = res.x;
    R1 = res.y;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomRegionPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomRegionPanel;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomRegionPanel call_GetAllianceDependentPanelParamArgs_battle_pickRandomRegionPanel(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomRegionPanel){ R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_object_getPanelRegion_result;
/* register form: generated wrapper: object_getPanelRegion has no typed C interface yet */
static inline call_object_getPanelRegion_result call_object_getPanelRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_getPanelRegion);
    return (call_object_getPanelRegion_result){ R0, R1, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_battle_pickRandomRegionPanel;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_battle_pickRandomRegionPanel call_GetPositiveSignedRNG_battle_pickRandomRegionPanel(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_battle_pickRandomRegionPanel){ R0, R2, R3, R7 };
}

/* Results of battle_pickRandomRegionPanel. r4, r6 and r7 are the values the original pops
 * back from its saved frame, which are the values it was entered with. */
typedef struct {
    u32 r0, r1, r4, r6, r7;
} PanelPickResult;

/* register form: SWI 6 (Div) reads r0 (numerator) and r1 (denominator) and leaves
 * r3 = |quotient| behind. The original's r3 output depends on that, so the BIOS call
 * has to run through swi_call. The quotient is returned but not needed. */
static u32 bios_div_battle_pickRandomRegionPanel(u32 numerator, u32 denominator) {
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Removes the first entry equal to `value` by shifting the later entries down one slot.
 * Returns the new count. The copy loop reads the byte just past the last entry, as the
 * original does. */
static u32 remove_first_entry(u32 list, u32 count, u32 value) {
    u32 index, k;

    for (index = 0; index < count; index++) {
        if (LD8(list + index) == value)
            break;
    }
    if (index == count)
        return count;

    for (k = index; k < count; k++)
        ST8(list + k, LD8(list + k + 1));
    return count - 1;
}

/* Picks one panel of the battle object's region at random. `list` is the scratch list
 * on the guest stack. */
static PanelPickResult pick_random_region_panel(u32 battle_object_addr, u32 list,
                                                u32 saved_r4, u32 saved_r6, u32 saved_r7) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    PanelPickResult res;
    call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomRegionPanel params;
    call_object_getPanelRegion_result region;
    call_GetPositiveSignedRNG_result_battle_pickRandomRegionPanel rng;
    u32 panel_x, panel_y, alliance, count, special, index, entry;

    res.r4 = saved_r4;
    res.r6 = saved_r6;
    res.r7 = saved_r7;

    panel_x = battle_object->PanelX;
    panel_y = battle_object->PanelY;
    alliance = battle_object->Alliance;

    params = call_GetAllianceDependentPanelParamArgs_battle_pickRandomRegionPanel(A_byte_810DBF0, battle_object_addr);
    region = call_object_getPanelRegion(panel_x, panel_y, params.r2, params.r3,
                                        10, alliance, list);
    count = region.r0;

    /* No panels in the region: nothing to pick. r1 is the value the region call left. */
    if (count == 0) {
        res.r0 = 0;
        res.r1 = region.r1;
        return res;
    }

    /* With two or more panels, drop the first one matching the object's special value.
     * The original reads that value through r5 as the region call left it. */
    if (count > 1) {
        special = LD32(region.r5 + oBattleObject_ExtraVars + 0x10);
        count = remove_first_entry(list, count, special);
    }

    /* The original keeps the count in r7 across the RNG call and divides by it, so the
     * divisor is the count after removal. The count is at least 1 here. */
    rng = call_GetPositiveSignedRNG_battle_pickRandomRegionPanel();
    bios_div_battle_pickRandomRegionPanel(rng.r0, count);
    index = (s32)rng.r0 % (s32)count;

    entry = LD8(list + index);
    res.r0 = entry & 7;
    res.r1 = entry >> 4;
    return res;
}

/* register form: the scratch list lives on the guest stack below the 16-byte push and the
 * 0x18-byte frame, so it starts at SP - 0x28. SP stays lowered across the calls, as in the
 * original, so callee stack use cannot overwrite the list. */
Next battle_pickRandomRegionPanel(void) {
    PanelPickResult res = pick_random_region_panel(R5, (SP -= 0x28), R4, R6, R7);
    SP += 0x28;
    R0 = res.r0;
    R1 = res.r1;
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnOwnedObjectOnce_810DCCE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; bool z, n, c, v; } call_battle_spawnOwnedObject54_result_sub_810DCCE;
/* register form: generated wrapper: battle_spawnOwnedObject54 has no typed C interface yet */
static inline call_battle_spawnOwnedObject54_result_sub_810DCCE call_battle_spawnOwnedObject54_sub_810DCCE(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnOwnedObject54);
    return (call_battle_spawnOwnedObject54_result_sub_810DCCE){ R0, R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SPAWNED_OBJECT_SLOT (oBattleObject_ExtraVars + 8)
#define SPAWN_OBJECT54_KIND 0x10B04

/* Spawn this object's owned helper object (type 0x54 pool) once, and remember it
 * in ExtraVars so later calls do nothing.
 * Returns the value r0 ends with: the existing object, or the spawn result. */
/* register form: callers read NZCV, which come from the "already spawned?" compare
 * on one path and from the spawn routine on the other, so the compare's flags must
 * be set here, before the call. */
static u32 spawn_owned_object_once(u32 object) {
    u32 spawned = LD32(object + SPAWNED_OBJECT_SLOT);

    SET_FLAGS_CMP(spawned, 0);
    if (spawned != 0)
        return spawned;

    spawned = call_battle_spawnOwnedObject54_sub_810DCCE(0, 0, 4, 0, SPAWN_OBJECT54_KIND, object).r0;
    ST32(object + SPAWNED_OBJECT_SLOT, spawned);
    return spawned;
}

/* battleObject_spawnOwnedObjectOnce_810DCCE(r5 = battle object) -> r0, flags; r4 is preserved */
Next battleObject_spawnOwnedObjectOnce_810DCCE(void) {
    u32 saved_r4 = R4;   /* the spawn call takes its object kind in r4 */
    R0 = spawn_owned_object_once(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_freeBattleObjectExtraSlots ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; bool c, v; } call_ai_freeExtraSlot_result;
/* register form: generated wrapper: ai_freeExtraSlot has no typed C interface yet */
static inline call_ai_freeExtraSlot_result call_ai_freeExtraSlot(u32 r0) {
    R0 = r0;
    GUEST_CALL(ai_freeExtraSlot);
    return (call_ai_freeExtraSlot_result){ R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_freeBattleObjectExtraSlots: 0810E0D4-0810E17A (THUMB, bn6f asm32.s:961)
 *
 * Releases the four extra slots of a battle object (ExtraVars +0x08, +0x0C, +0x10, +0x14).
 * Each non-zero slot is freed with ai_freeExtraSlot and then cleared to 0.
 * ai_freeExtraSlot returns r5 (the object pointer used by the rest of the loop), so the
 * updated pointer is used for the remaining slots and stores.
 *
 * C and V come from the last ai_freeExtraSlot call. The register contract gives no input
 * for C/V, so when no slot is set the original leaves the caller's flags in place. This
 * port cannot read those, so it reports C=0, V=0 on that path. Verify against tests.
 */

/* Result of freeing the slots: the (possibly moved) object pointer, and the operands
 * for SET_FLAGS_CMP that reproduce the C and V flags of the last call. */
typedef struct {
    u32 obj;
    u32 cmp_a;
    u32 cmp_b;
} free_extra_slots_result;

/* Operands for SET_FLAGS_CMP(a, b) that yield the requested C and V:
 *   C=0 V=0: 0 - 1      C=1 V=0: 1 - 0
 *   C=0 V=1: 0x7FFFFFFF - 0x80000000     C=1 V=1: 0x80000000 - 1 */
static void cmp_operands_for_cv(bool c, bool v, u32 *a, u32 *b) {
    if (c && v) {
        *a = 0x80000000u; *b = 1u;
    } else if (c) {
        *a = 1u; *b = 0u;
    } else if (v) {
        *a = 0x7FFFFFFFu; *b = 0x80000000u;
    } else {
        *a = 0u; *b = 1u;
    }
}

static free_extra_slots_result free_battle_object_extra_slots(u32 obj) {
    /* ExtraVars slot offsets, in the order the original checks them */
    const u32 slot_offsets[4] = {
        oBattleObject_ExtraVars + 0x08,
        oBattleObject_ExtraVars + 0x0C,
        oBattleObject_ExtraVars + 0x10,
        oBattleObject_ExtraVars + 0x14,
    };
    u32 cur = obj;
    bool c = false, v = false;
    free_extra_slots_result res;

    for (u32 i = 0; i < 4; i++) {
        u32 slot = LD32(cur + slot_offsets[i]);
        if (slot == 0)
            continue;

        /* Free the slot; the callee may hand back a different object pointer */
        call_ai_freeExtraSlot_result freed = call_ai_freeExtraSlot(slot);
        cur = freed.r5;
        c = freed.c;
        v = freed.v;

        ST32(cur + slot_offsets[i], 0);
    }

    res.obj = cur;
    cmp_operands_for_cv(c, v, &res.cmp_a, &res.cmp_b);
    return res;
}

/* Entry point: r5 = battle object. Returns r5 = object, flags C/V as the original leaves them. */
Next ai_freeBattleObjectExtraSlots(void) {
    free_extra_slots_result res = free_battle_object_extra_slots(R5);
    R5 = res.obj;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── battle_clearObjByte67 ── */
/* Byte 0x67 of the battle object (no field name known here). */
#define BATTLE_OBJECT_BYTE_67 0x67

/* Reset byte 0x67 of a battle object to zero. */
void clear_battle_object_byte67(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    obj->SpriteData.SpriteFlags2 = 0;
}

/* battle_clearObjByte67(r5 = battle object) */
Next battle_clearObjByte67(void) {
    clear_battle_object_byte67(R5);
    RETURN_TO_CALLER();
}

/* ── battle_cleanupAndUpdateObject ── */
/* Note: the two wrappers below keep their bodies. Only their result fields are renamed. The register-free
 * rule asks for these definitions to be removed, but neither callee has a typed C interface yet, so the
 * calls cannot be made without them. The field names are placeholders until the callees' roles are known. */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 update_arg0, update_arg1, update_arg2, update_arg3; bool c, v; } call_ai_freeBattleObjectExtraSlots_result;
/* register form: generated wrapper: ai_freeBattleObjectExtraSlots has no typed C interface yet */
static inline call_ai_freeBattleObjectExtraSlots_result call_ai_freeBattleObjectExtraSlots(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_freeBattleObjectExtraSlots);
    return (call_ai_freeBattleObjectExtraSlots_result){ R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 out0, out1, out2, phase_result, out8, out9, toolkit, out11, out12; bool z, n, c, v; } call_battle_objectUpdateDispatchPhase_80165C2_result_battle_cleanupAndUpdateObject;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result_battle_cleanupAndUpdateObject call_battle_objectUpdateDispatchPhase_80165C2_battle_cleanupAndUpdateObject(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result_battle_cleanupAndUpdateObject){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clean up a battle object's extra slots, then run its update for this frame's dispatch phase.
 * The update takes the four values the slot cleanup leaves behind; returns the phase result. */
static u32 cleanup_and_update_object(u32 dispatch_in2, u32 dispatch_in3, u32 object,
                                     u32 dispatch_in8, u32 dispatch_in9, u32 dispatch_in11, u32 dispatch_in12) {
    call_ai_freeBattleObjectExtraSlots_result freed = call_ai_freeBattleObjectExtraSlots(object);

    call_battle_objectUpdateDispatchPhase_80165C2_result_battle_cleanupAndUpdateObject updated =
        call_battle_objectUpdateDispatchPhase_80165C2_battle_cleanupAndUpdateObject(dispatch_in2, dispatch_in3,
            freed.update_arg0, freed.update_arg1, freed.update_arg2, freed.update_arg3,
            dispatch_in8, dispatch_in9, dispatch_in11, dispatch_in12);
    return updated.phase_result;
}

/* battle_cleanupAndUpdateObject(r5 = battle object); r4-r7 are preserved for the caller */
Next battle_cleanupAndUpdateObject(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R3 = cleanup_and_update_object(R2, R3, R5, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_clearExtraVarsAndLoadTimer_810E386 ── */
/* Object field that receives the per-version value. */
#define OBJECT_VERSION_VALUE_OFFSET 0x7C

/* Reset the object's extra variables 0x08..0x17, then set its field at 0x7C
 * from a table indexed by the AI's version. Returns the value stored. */
static u32 init_version_value(u32 object) {
    ST32(object + (oBattleObject_ExtraVars + 0x8), 0);
    ST32(object + (oBattleObject_ExtraVars + 0xC), 0);
    ST32(object + (oBattleObject_ExtraVars + 0x10), 0);
    ST32(object + (oBattleObject_ExtraVars + 0x14), 0);

    u32 ai_data = LD32(object + oBattleObject_AIDataPtr);
    u8 version = LD8(ai_data + oAIData_Version_16);
    u8 value = LD8(A_byte_810E174 + version);

    ST16(object + OBJECT_VERSION_VALUE_OFFSET, value);
    return value;
}

/* ai_clearExtraVarsAndLoadTimer_810E386(r5 = battle object) -> r0 = stored value, r1 = field offset */
Next ai_clearExtraVarsAndLoadTimer_810E386(void) {
    R0 = init_version_value(R5);
    R1 = OBJECT_VERSION_VALUE_OFFSET;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── ai_resetAttackElementAndTimer ── */
/* Value written to the hit element when an attack's element is reset. */
#define RESET_HIT_ELEMENT 0x14

/* Restart the step timer from the attack's duration and reset the attack's
 * element fields. */
static void reset_attack_element_and_timer(AIAttackVars *attack_vars) {
    u16 duration = attack_vars->AttackDuration;

    attack_vars->StepTimer = duration;
    attack_vars->HitElement = RESET_HIT_ELEMENT;
    attack_vars->AttackElement = 0;
}

/* ai_resetAttackElementAndTimer(r7 = AI attack vars) */
Next ai_resetAttackElementAndTimer(void) {
    reset_attack_element_and_timer(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickStepTimerAndArmHit_810E6E2 ── */
/* Hit element value written when the step timer runs out. */
#define HIT_ELEMENT_ARMED 0x18

/* Count down the attack's step timer; on the frame it reaches zero,
 * arm the hit element and clear the attack element. */
static void tick_step_timer_then_set_elements(AIAttackVars *attackVars) {
    if (--attackVars->StepTimer != 0)
        return;

    attackVars->HitElement = HIT_ELEMENT_ARMED;
    attackVars->AttackElement = 0;
}

/* aiAttack_tickStepTimerAndArmHit_810E6E2(r7 = AI attack vars) */
Next aiAttack_tickStepTimerAndArmHit_810E6E2(void) {
    tick_step_timer_then_set_elements(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_tickTimerThenAdvancePhase ── */
/* Count the object's timer down. When it runs out, switch to animation 5, set byte 0x10
 * of the linked struct (ExtraVars+4) to 9, restart the timer and move to phase 0xC.
 * Returns 9 on expiry, else r1 unchanged (the original leaves r1 alone). */
static u32 tick_timer_then_advance_phase(u32 obj_addr, u32 r1) {
    BattleObject *obj = G(BattleObject, obj_addr);
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer >= 0)
        return r1;

    obj->CurAnim = CUR_ANIM_ATTACK_START;
    u32 linked = LD32(obj_addr + (oBattleObject_ExtraVars + 4));
    ST8(linked + 0x10, 9);
    obj->Timer = BATTLE_OBJECT_TIMER_SPAWN_DELAY;
    /* halfword write: sets the phase and clears the phase-initialized byte */
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;
    return 9;
}

/* battle_tickTimerThenAdvancePhase(r5 = battle object) -> r1 */
Next battle_tickTimerThenAdvancePhase(void) {
    R1 = tick_timer_then_advance_phase(R5, R1);
    RETURN_TO_CALLER();
}

/* ── battle_clearRecordAndResetPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_battle_statusListReleaseSlot_801DD34_result;
/* register form: generated wrapper: battle_statusListReleaseSlot_801DD34 has no typed C interface yet */
static inline call_battle_statusListReleaseSlot_801DD34_result call_battle_statusListReleaseSlot_801DD34(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_statusListReleaseSlot_801DD34);
    return (call_battle_statusListReleaseSlot_801DD34_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set the object's third extra-var word, run battle_statusListReleaseSlot_801DD34 on it, then restart its
 * phase state machine (current phase and "initialized" byte both back to 0).
 * The r1/r3 results callers see are the ones battle_statusListReleaseSlot_801DD34 leaves behind. */
static void clear_record_and_reset_phase(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    ST32(battle_object_addr + (oBattleObject_ExtraVars + 8), 1);
    call_battle_statusListReleaseSlot_801DD34(battle_object_addr);
    battle_object->CurPhaseAndPhaseInitialized = 0;
}

/* battle_clearRecordAndResetPhase(r5 = battle object) -> r1, r3 (from battle_statusListReleaseSlot_801DD34) */
Next battle_clearRecordAndResetPhase(void) {
    clear_record_and_reset_phase(R5);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchSweepState ── */
/* register form: the handler is reached through a code address, and r4/r6 must
 * survive it (the original saves them around the call, and callers rely on that). */
static void call_sweep_handler(u32 handler, u32 script_id) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;

    R0 = script_id;
    R1 = handler;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R6 = saved_r6;
}

/* Run the current step of the AI's attack sweep.
 * ScriptId is a byte offset into the table of step handlers:
 * branch on actors, ai_initAttackSweep, try to start a panel-reserve attack, etc. */
static void dispatch_sweep_state(AIState *ai_state) {
    u32 script_id = ai_state->ScriptId;
    u32 handler = LD32(A_off_810EA60 + script_id);

    call_sweep_handler(handler, script_id);
}

/* ai_dispatchSweepState(r6 = AI state); the handler's results are left in the registers */
Next ai_dispatchSweepState(void) {
    dispatch_sweep_state(G(AIState, R6));
    RETURN_TO_CALLER();
}

/* ── battle_regenSpawnEffectObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_battle_spawnOwnedObject54_result_battle_regenSpawnEffectObject;
/* register form: generated wrapper: battle_spawnOwnedObject54 has no typed C interface yet */
static inline call_battle_spawnOwnedObject54_result_battle_regenSpawnEffectObject call_battle_spawnOwnedObject54_battle_regenSpawnEffectObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnOwnedObject54);
    return (call_battle_spawnOwnedObject54_result_battle_regenSpawnEffectObject){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define REGEN_EFFECT_PARAMS 0x10D04

/* Spawn the "regen" effect object for a battle object, once: its handle is kept
 * in ExtraVars+4, and nothing happens while that slot is occupied. */
static void spawn_regen_effect(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    if (LD32(object_addr + (oBattleObject_ExtraVars + 4)) != 0)
        return;

    call_battle_spawnOwnedObject54_result_battle_regenSpawnEffectObject effect =
        call_battle_spawnOwnedObject54_battle_regenSpawnEffectObject(0, 0, 7, 0, REGEN_EFFECT_PARAMS, object_addr);

    /* The original stores through r5 as the spawn routine leaves it. */
    ST32(effect.r5 + (oBattleObject_ExtraVars + 4), effect.r0);
}

/* battle_regenSpawnEffectObject(r5 = battle object); r1/r3 are left as the spawn leaves them */
Next battle_regenSpawnEffectObject(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    spawn_regen_effect(object);
    R4 = saved_r4;      /* the original's pop restores r4 and r5 */
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sub_810EB5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, arg1_out, arg2_out, arg3_out; bool z, n, c, v; } call_highlightPanelIfSomeCondition_8109660_result_sub_810EB5C;
/* register form: generated wrapper: highlightPanelIfSomeCondition_8109660 has no typed C interface yet */
static inline call_highlightPanelIfSomeCondition_8109660_result_sub_810EB5C call_highlightPanelIfSomeCondition_8109660_sub_810EB5C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(highlightPanelIfSomeCondition_8109660);
    return (call_highlightPanelIfSomeCondition_8109660_result_sub_810EB5C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bit 2 of the timer selects the blink phase: 4 frames highlighted, 4 frames not. */
#define BLINK_OFF_BIT (1 << 2)
/* Third argument to the highlight helper; selects its panel-offset list (meaning not fully confirmed). */
#define HIGHLIGHT_OFFSET_LIST (1 << 4)

/* Tick the object's Timer2 and blink a highlight on the panel it occupies. */
static void blink_object_panel(BattleObject *obj) {
    obj->Timer2++;

    if (!(obj->Timer2 & BLINK_OFF_BIT)) {
        call_highlightPanelIfSomeCondition_8109660_sub_810EB5C(obj->PanelX, obj->PanelY, HIGHLIGHT_OFFSET_LIST, 0);
    }
}

/* sub_810EB5C(battle object) */
Next sub_810EB5C(void) {
    blink_object_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_getObjPanelXy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 panelX, panelY, scratchA, scratchB, object; } call_sub_810EB86_result;
/* register form: generated wrapper: battle_pickRandomPanelForObject_810EB86 has no typed C interface yet */
static inline call_sub_810EB86_result call_sub_810EB86(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_pickRandomPanelForObject_810EB86);
    return (call_sub_810EB86_result){ R0, R1, R2, R3, R5 };
}

typedef struct {
    u32 x;
    u32 y;
} PanelXy;

/* Get the panel (column, row) for a battle object. The random panel picker gets the
 * first say: if it returns a nonzero column, its column and row are the answer.
 * Otherwise the answer is the panel the object is on. The picker keeps the current
 * object in place, so that panel is read through obj after the call. */
static PanelXy get_obj_panel_xy(const BattleObject *obj) {
    call_sub_810EB86_result picked = call_sub_810EB86((u32)(uintptr_t)obj);
    PanelXy panel = { picked.panelX, picked.panelY };

    if (picked.panelX == 0) {
        panel.x = obj->PanelX;
        panel.y = obj->PanelY;
    }
    return panel;
}

/* battle_getObjPanelXy(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_getObjPanelXy(void) {
    u32 obj = R5;
    PanelXy panel = get_obj_panel_xy(G(BattleObject, obj));
    R0 = panel.x;
    R1 = panel.y;
    R5 = obj; /* the caller's object is preserved */
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelForObject_810EB86 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 param_word, args; } call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelForObject_810EB86;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelForObject_810EB86 call_GetAllianceDependentPanelParamArgs_battle_pickRandomPanelForObject_810EB86(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelForObject_810EB86){ R2, R3 };
}

/* picker results: the chosen panel, then the picker's other three outputs */
typedef struct { u32 panel, picked_index, picked_arg, picked_extra; bool c, v; } call_sub_8015C94_result_battle_pickRandomPanelForObject_810EB86;
/* register form: generated wrapper: sub_8015C94 has no typed C interface yet */
static inline call_sub_8015C94_result_battle_pickRandomPanelForObject_810EB86 call_sub_8015C94_battle_pickRandomPanelForObject_810EB86(u32 r2, u32 r3, u32 r5) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_8015C94);
    return (call_sub_8015C94_result_battle_pickRandomPanelForObject_810EB86){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle panel pick: look up the object's alliance-dependent panel parameters
 * in the table at byte_810EBA0, then run the random panel picker with those
 * parameters and the object. Returns the picker's four results. */
typedef struct {
    u32 panel, picked_index, picked_arg, picked_extra;
} PanelPickResult_battle_pickRandomPanelForObject_810EB86;

static PanelPickResult_battle_pickRandomPanelForObject_810EB86 pick_random_panel_for_object(u32 object) {
    call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelForObject_810EB86 params =
        call_GetAllianceDependentPanelParamArgs_battle_pickRandomPanelForObject_810EB86(A_byte_810EBA0, object);
    call_sub_8015C94_result_battle_pickRandomPanelForObject_810EB86 picked =
        call_sub_8015C94_battle_pickRandomPanelForObject_810EB86(params.param_word, params.args, object);

    PanelPickResult_battle_pickRandomPanelForObject_810EB86 result = { picked.panel, picked.picked_index, picked.picked_arg, picked.picked_extra };
    return result;
}

/* battle_pickRandomPanelForObject_810EB86: object -> panel results (object is unchanged). */
Next battle_pickRandomPanelForObject_810EB86(void) {
    PanelPickResult_battle_pickRandomPanelForObject_810EB86 picked = pick_random_panel_for_object(R5);
    R0 = picked.panel;
    R1 = picked.picked_index;
    R2 = picked.picked_arg;
    R3 = picked.picked_extra;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelNearEnemyPanelThunk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_ai_pickRandomPanelNearEnemyPanel_result;
/* register form: generated wrapper: ai_pickRandomPanelNearEnemyPanel has no typed C interface yet */
static inline call_ai_pickRandomPanelNearEnemyPanel_result call_ai_pickRandomPanelNearEnemyPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_pickRandomPanelNearEnemyPanel);
    return (call_ai_pickRandomPanelNearEnemyPanel_result){ R0, R1, R3 };
}

/* Pick a random panel near an enemy panel for the given battle object.
 * The results (r0, r1, r3) are left as the picker returns them. */
static void pick_panel_near_enemy(u32 battleObject) {
    call_ai_pickRandomPanelNearEnemyPanel(battleObject);
}

/* ai_pickRandomPanelNearEnemyPanelThunk(r5 = battle object) -> r0, r1, r3
 * Same as ai_pickRandomPanelNearEnemyPanel, but keeps r4-r7 intact for the caller. */
Next ai_pickRandomPanelNearEnemyPanelThunk(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    pick_panel_near_enemy(r5);
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelNearEnemyPanel ── */
/* Battle grid row the enemy-panel search starts from, and the panel filter it applies. */
enum {
    PANEL_SEARCH_ROW = 2,
    PANEL_SEARCH_FILTER = 0x20,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 row, column, panel_flags, scan_cursor, table_index;
} call_object_getClosestPanelMatchingRowFiltered_result;
/* register form: generated wrapper: object_getClosestPanelMatchingRowFiltered has no typed C interface yet */
static inline call_object_getClosestPanelMatchingRowFiltered_result call_object_getClosestPanelMatchingRowFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_getClosestPanelMatchingRowFiltered);
    return (call_object_getClosestPanelMatchingRowFiltered_result){ R0, R1, R3, R4, R5 };
}

typedef struct {
    u32 param_word, args_ptr;
} call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelNearEnemyPanel;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelNearEnemyPanel call_GetAllianceDependentPanelParamArgs_ai_pickRandomPanelNearEnemyPanel(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelNearEnemyPanel){ R2, R3 };
}

typedef struct {
    u32 picked_row, picked_column, picked_panel_flags;
} call_panelFlagCheck_8015D80_result_ai_pickRandomPanelNearEnemyPanel;
/* register form: generated wrapper: panelFlagCheck_8015D80 has no typed C interface yet */
static inline call_panelFlagCheck_8015D80_result_ai_pickRandomPanelNearEnemyPanel call_panelFlagCheck_8015D80_ai_pickRandomPanelNearEnemyPanel(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(panelFlagCheck_8015D80);
    return (call_panelFlagCheck_8015D80_result_ai_pickRandomPanelNearEnemyPanel){ R0, R1, R3 };
}

/* The panel found by the search, as the original leaves it in the output registers. */
typedef struct {
    u32 row, column, panel_flags;
} PanelPick_ai_pickRandomPanelNearEnemyPanel;

/* Find the closest panel on the side opposite the object's alliance in the search row.
 * If one is found, load the alliance-specific panel effect args and run the
 * AI panel picker on them. Otherwise return the first search's results. */
static PanelPick_ai_pickRandomPanelNearEnemyPanel pick_random_panel_near_enemy_panel(BattleObject *object) {
    u32 alliance = object->Alliance;
    u32 opposite_side = alliance ^ 1;

    call_object_getClosestPanelMatchingRowFiltered_result found =
        call_object_getClosestPanelMatchingRowFiltered(opposite_side, PANEL_SEARCH_ROW, 0, PANEL_SEARCH_FILTER);

    PanelPick_ai_pickRandomPanelNearEnemyPanel pick = { found.row, found.column, found.panel_flags };
    if (found.row == 0)  /* row 0: no panel qualified */
        return pick;

    /* table_index is the value the row search left behind; the parameter lookup takes it unchanged. */
    call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelNearEnemyPanel args =
        call_GetAllianceDependentPanelParamArgs_ai_pickRandomPanelNearEnemyPanel(A_byte_810EC30, found.table_index);

    call_panelFlagCheck_8015D80_result_ai_pickRandomPanelNearEnemyPanel checked =
        call_panelFlagCheck_8015D80_ai_pickRandomPanelNearEnemyPanel(found.row, found.column, args.param_word,
                                    args.args_ptr, A_byte_810EBE4, found.table_index);

    pick.row = checked.picked_row;
    pick.column = checked.picked_column;
    pick.panel_flags = checked.picked_panel_flags;
    return pick;
}

/* Thin adapter: R5 is the object pointer. Writes the result registers and restores r4,
 * which the original pushes and pops (the wrappers overwrite it). */
Next ai_pickRandomPanelNearEnemyPanel(void) {
    u32 saved_r4 = R4;
    PanelPick_ai_pickRandomPanelNearEnemyPanel pick = pick_random_panel_near_enemy_panel(G(BattleObject, R5));
    R0 = pick.row;
    R1 = pick.column;
    R3 = pick.panel_flags;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackDispatch_810ED70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_battle_aiAttackDispatch_810ED70;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battle_aiAttackDispatch_810ED70 call_battle_isBattleOver_battle_aiAttackDispatch_810ED70(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battle_aiAttackDispatch_810ED70){ R0, R3 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; bool c, v; } call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_aiAttackDispatch_810ED70;
/* register form: generated wrapper: battleObject_findClosestEnemyBattleObject_80103F8 has no typed C interface yet */
static inline call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_aiAttackDispatch_810ED70 call_battleObject_findClosestEnemyBattleObject_80103F8_battle_aiAttackDispatch_810ED70(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_findClosestEnemyBattleObject_80103F8);
    return (call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_aiAttackDispatch_810ED70){ R0, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_801171C_result_battle_aiAttackDispatch_810ED70;
/* register form: generated wrapper: object_exitAttackState_801171C has no typed C interface yet */
static inline call_object_exitAttackState_801171C_result_battle_aiAttackDispatch_810ED70 call_object_exitAttackState_801171C_battle_aiAttackDispatch_810ED70(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState_801171C);
    return (call_object_exitAttackState_801171C_result_battle_aiAttackDispatch_810ED70){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the handler for the current attack step. The handler also receives the
 * step's table offset in r0 and its own address in r1. */
static void call_attack_step(u32 step_offset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = step_offset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame dispatch of an AI attack. The attack is abandoned if the word that
 * the PanelChooseCallback pointer refers to is set, battle_isBattleOver returns
 * nonzero, and the enemy search comes up empty. Otherwise the current attack
 * step runs. */
static void dispatch_ai_attack(u32 object_addr, u32 attack_vars) {
    BattleObject *object = G(BattleObject, object_addr);
    if (LD32(G(AIAttackVars, attack_vars)->PanelChooseCallback) != 0) {
        call_battle_isBattleOver_result_battle_aiAttackDispatch_810ED70 battle_over = call_battle_isBattleOver_battle_aiAttackDispatch_810ED70();

        if (battle_over.r0 != 0) {
            u32 enemy_alliance = object->Alliance ^ 1;
            call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_aiAttackDispatch_810ED70 search =
                call_battleObject_findClosestEnemyBattleObject_80103F8_battle_aiAttackDispatch_810ED70(enemy_alliance, object_addr);

            /* The original reads +0x24 only when the result is 0, so this
             * halfword comes from address 0x24 itself. */
            if (search.r0 == 0 && LD16(search.r0 + 0x24) == 0) {
                call_object_exitAttackState_801171C_battle_aiAttackDispatch_810ED70(search.r5, search.r6, search.r7);
                return;
            }
            attack_vars = search.r7;
        }
    }

    /* the step byte is a byte offset into the handler table */
    u32 step_offset = G(AIAttackVars, attack_vars)->HitElement;
    call_attack_step(step_offset, LD32(A_off_810EDAC + step_offset));
}

/* battle_aiAttackDispatch_810ED70(r5 = battle object, r7 = AI attack vars) */
Next battle_aiAttackDispatch_810ED70(void) {
    dispatch_ai_attack(R5, R7);
    RETURN_TO_CALLER();
}

/* ── aiAttack_fireNextShot_810EE04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5, r7; } call_sub_810EEDE_result;
/* register form: generated wrapper: aiAttack_pickTargetPanel_810EEDE has no typed C interface yet */
static inline call_sub_810EEDE_result call_sub_810EEDE(u32 r5) {
    R5 = r5;
    GUEST_CALL(aiAttack_pickTargetPanel_810EEDE);
    return (call_sub_810EEDE_result){ R0, R1, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r7; } call_sub_810EF40_result;
/* register form: generated wrapper: aiAttack_pickRandomStepOffset_810EF40 has no typed C interface yet */
static inline call_sub_810EF40_result call_sub_810EF40(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(aiAttack_pickRandomStepOffset_810EF40);
    return (call_sub_810EF40_result){ R1, R2, R3, R4, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r7; } call_sub_80C59F6_result;
/* register form: generated wrapper: battleObject_spawnType6Copy_80C59F6 has no typed C interface yet */
static inline call_sub_80C59F6_result call_sub_80C59F6(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_spawnType6Copy_80C59F6);
    return (call_sub_80C59F6_result){ R1, R2, R3, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_810EE04;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_810EE04 call_PlaySoundEffect_sub_810EE04(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_810EE04){ R1, R2, R3, R5, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SFX_810EE04 0x186

/* register form: aiAttack_pickRandomStepOffset_810EF40's wrapper takes no r4 argument, but the shot parameters must
 * be in r4 when it is called (its r4 result is then passed on to battleObject_spawnType6Copy_80C59F6). */
static call_sub_810EF40_result setup_shot_with_params(u32 self, u32 vars, u32 params) {
    R4 = params;
    return call_sub_810EF40(self, vars);
}

/* AI attack step: spawn one shot using the next byte of the attack's parameter list,
 * play its sound and start the step timer. */
/* register form: the calls below load r4 and r6 with shot arguments, and the original
 * preserves both for its caller, so they are saved and restored here. */
static void fire_next_shot(u32 self, u32 vars) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;

    call_sub_810EEDE_result origin = call_sub_810EEDE(self);

    /* consume one byte from the parameter list */
    u32 cursor = LD32(vars + oAIAttackVars_AiAttackParam);
    ST32(vars + oAIAttackVars_AiAttackParam, cursor + 1);
    u32 list_byte = LD8(cursor);

    /* packed as: origin.r1 : origin.r0 : list byte : timer/cycles */
    u32 params = ((origin.r0 | (origin.r1 << 8)) << 16)
               | (list_byte << 8)
               | LD8(vars + oAIAttackVars_TimerOrCycles);
    u32 damage = LD32(vars + oAIAttackVars_Damage);

    call_sub_810EF40_result setup = setup_shot_with_params(self, vars, params);
    call_sub_80C59F6_result shot =
        call_sub_80C59F6(setup.r1, setup.r2, setup.r3, setup.r4, self, damage);

    call_PlaySoundEffect_sub_810EE04(SFX_810EE04, shot.r2);

    ST16(vars + oAIAttackVars_StepTimer, 14);
    ST16(vars + oAIAttackVars_HitElement, 8);

    R4 = saved_r4;
    R6 = saved_r6;
}

/* aiAttack_fireNextShot_810EE04(r5 = battle object, r7 = AI attack vars); r1 and r3 are left by PlaySoundEffect */
Next aiAttack_fireNextShot_810EE04(void) {
    fire_next_shot(R5, R7);
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickStepTimer_810EE3E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_801171C_result_sub_810EE3E;
/* register form: generated wrapper: object_exitAttackState_801171C has no typed C interface yet */
static inline call_object_exitAttackState_801171C_result_sub_810EE3E call_object_exitAttackState_801171C_sub_810EE3E(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState_801171C);
    return (call_object_exitAttackState_801171C_result_sub_810EE3E){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI attack step timer (bn6f aiAttack_tickStepTimer_810EE3E).
 * Counts the step timer down. While it is still running, the function returns.
 * When it reaches zero, AttackBoost2 counts down. If that is not used up yet,
 * the hit element is forced to 4. If it is, the object's current animation is
 * set from the sub-step index and its attack state is exited.
 * r6Value is passed through unchanged to the exit helper. */
static void tick_attack_step(u32 battleObject_addr, u32 r6Value, u32 attackVars_addr) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    u32 timerBefore = attackVars->StepTimer;
    attackVars->StepTimer = timerBefore - 1;
    if (timerBefore != 0)
        return;                                  /* step still running */

    u32 boostBefore = attackVars->AttackBoost2;
    attackVars->AttackBoost2 = boostBefore - 1;
    if (boostBefore != 1) {                      /* boost not used up yet */
        /* Written at oAIAttackVars_HitElement, as the assembly does
         * (the machine translation used offset 0). */
        ST16(attackVars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_START);
        return;
    }

    u32 subStepIndex = attackVars->SubStepIndex;
    battleObject->CurAnim = subStepIndex * 4;
    call_object_exitAttackState_801171C_sub_810EE3E(battleObject_addr, r6Value, attackVars_addr);
}

/* aiAttack_tickStepTimer_810EE3E: r5 = battle object, r6 preserved, r7 = attack vars.
 * r1 and r3 are left as the original leaves them: unchanged on the two
 * early-return paths, and set by the exit helper on the last path. */
Next aiAttack_tickStepTimer_810EE3E(void) {
    tick_attack_step(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepAttackAnimation_810EE64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_sub_810EE64;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_810EE64 call_sprite_getFrameParameters_sub_810EE64(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_810EE64){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_801171C_result_sub_810EE64;
/* register form: generated wrapper: object_exitAttackState_801171C has no typed C interface yet */
static inline call_object_exitAttackState_801171C_result_sub_810EE64 call_object_exitAttackState_801171C_sub_810EE64(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState_801171C);
    return (call_object_exitAttackState_801171C_result_sub_810EE64){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attack-animation step. Returns the value the adapter puts in r1.
 * Frame 0 of an attack: mark the element as set and pick anim 3 or 7.
 * Later frames: if the sprite frame has bit 0x80 set, switch to the boost anim and exit the attack state. */
static u32 step_attack_animation(BattleObject *object, u32 auxArg, AIAttackVars *attackVars) {
    u8 hitElement = attackVars->HitElement;

    if (hitElement == 0) {
        attackVars->HitElement = 1;
        u8 boost = attackVars->AttackBoost2;
        object->CurAnim = boost == 1 ? 3 : 7;
        return boost;
    }

    call_sprite_getFrameParameters_result_sub_810EE64 frame = call_sprite_getFrameParameters_sub_810EE64((uintptr_t)object);
    if ((frame.r0 & 0x80) == 0)
        return 0x80;

    u8 boost = attackVars->AttackBoost2;
    object->CurAnim = boost * 4;

    /* r1 is whatever the exit-state routine leaves in it. */
    call_object_exitAttackState_801171C_result_sub_810EE64 exitResult =
        call_object_exitAttackState_801171C_sub_810EE64((uintptr_t)object, auxArg, (uintptr_t)attackVars);
    return exitResult.r1;
}

/* aiAttack_stepAttackAnimation_810EE64(r5 = object, r6 = auxArg, r7 = attack vars) -> r1 */
Next aiAttack_stepAttackAnimation_810EE64(void) {
    R1 = step_attack_animation(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickTargetPanel_810EEDE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_810EEDE(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r0, r2, r3, r5, r7; } call_battleObject_findClosestEnemyBattleObject_80103F8_result_sub_810EEDE;
/* register form: generated wrapper: battleObject_findClosestEnemyBattleObject_80103F8 has no typed C interface yet */
static inline call_battleObject_findClosestEnemyBattleObject_80103F8_result_sub_810EEDE call_battleObject_findClosestEnemyBattleObject_80103F8_sub_810EEDE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_findClosestEnemyBattleObject_80103F8);
    return (call_battleObject_findClosestEnemyBattleObject_80103F8_result_sub_810EEDE){ R0, R2, R3, R5, R7 };
}

typedef struct { u32 r0, r7; } call_GetPositiveSignedRNG_result_sub_810EEDE;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_810EEDE call_GetPositiveSignedRNG_sub_810EEDE(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_810EEDE){ R0, R7 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_sub_810EEDE;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_810EEDE call_GetAllianceDependentPanelParamArgs_sub_810EEDE(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_sub_810EEDE){ R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r7; } call_sub_8015C94_result_sub_810EEDE;
/* register form: generated wrapper: sub_8015C94 has no typed C interface yet */
static inline call_sub_8015C94_result_sub_810EEDE call_sub_8015C94_sub_810EEDE(u32 r2, u32 r3, u32 r5) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_8015C94);
    return (call_sub_8015C94_result_sub_810EEDE){ R0, R1, R2, R3, R7 };
}

/* aiAttack_pickTargetPanel_810EEDE: 0810EEDE-0810EF40 THUMB, bn6f asm32.s:2729
 * Picks a target panel for a battle object and returns its panel bytes in r0/r1.
 *   Mask clear: take the closest enemy object (opposite alliance) and return
 *               the bytes at +0x12 and +0x13 of that object.
 *   Mask set:   draw an RNG value (its result is unused), fetch the panel
 *               parameter args, then call sub_8015C94 for the placement.
 */

/* Mask tested against object_getFlag's result.
 * CHECK: the disassembly comment annotates byte_810F008 as =0x0, but the
 * machine-translated source uses 0xA000. Verify the literal in the ROM. With 0,
 * the mask-set path below is never taken. */
#define OBJ_FLAG_RANDOM_PANEL_MASK 0xA000u

typedef struct {
    u32 r0;
    u32 r1;
} PanelPick;

static PanelPick pick_panel_target(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    PanelPick pick;
    u32 flags = call_object_getFlag_sub_810EEDE(object_addr);

    if ((flags & OBJ_FLAG_RANDOM_PANEL_MASK) == 0) {
        /* Closest enemy object of the opposite alliance; read its panel bytes. */
        u32 enemyAlliance = object->Alliance ^ 1;
        call_battleObject_findClosestEnemyBattleObject_80103F8_result_sub_810EEDE closest =
            call_battleObject_findClosestEnemyBattleObject_80103F8_sub_810EEDE(enemyAlliance, object_addr);
        pick.r0 = LD8(closest.r0 + 0x12);
        pick.r1 = LD8(closest.r0 + 0x13);
        return pick;
    }

    /* The original draws a masked RNG value and compares it with 0xA, but both
     * outcomes load the same table pointer (byte_810EF28) into r3. The draw
     * cannot change the result, yet it advances the RNG, so it stays. */
    call_GetPositiveSignedRNG_sub_810EEDE();

    call_GetAllianceDependentPanelParamArgs_result_sub_810EEDE paramArgs =
        call_GetAllianceDependentPanelParamArgs_sub_810EEDE(A_byte_810EF28, object_addr);

    /* sub_8015C94 takes its inputs from r2, r3 and r5 (not r0/r1), so the
     * original's two panel-field byte loads have no effect and are omitted. */
    call_sub_8015C94_result_sub_810EEDE placed =
        call_sub_8015C94_sub_810EEDE(paramArgs.r2, paramArgs.r3, object_addr);
    pick.r0 = placed.r0;
    pick.r1 = placed.r1;
    return pick;
}

/* aiAttack_pickTargetPanel_810EEDE: input r5 (battle object), outputs r0 and r1 (see pick_panel_target). */
Next aiAttack_pickTargetPanel_810EEDE(void) {
    PanelPick pick = pick_panel_target(R5);
    R0 = pick.r0;
    R1 = pick.r1;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickRandomStepOffset_810EF40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_810EF40;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_810EF40 call_object_getFrontDirection_sub_810EF40(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_810EF40){ R0 };
}

typedef struct { u32 r0, r7; } call_GetPositiveSignedRNG_result_sub_810EF40;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_810EF40 call_GetPositiveSignedRNG_sub_810EF40(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_810EF40){ R0, R7 };
}

/* Result of aiAttack_pickRandomStepOffset_810EF40: the object's X and Y plus a random attack step. */
typedef struct {
    u32 x;         /* object X + (signed step x * facing) << 16 */
    u32 y;         /* object Y, passed through unchanged */
    u32 dyShifted; /* signed step y << 16 */
} AttackStepOffset;

/* Picks a random attack step from the table, keyed by the low bits of the RNG
 * and the attack's SubStepIndex. The step's x component is scaled by the
 * object's facing direction. */
static AttackStepOffset random_attack_step_offset(BattleObject *obj) {
    u32 facing = call_object_getFrontDirection_sub_810EF40((u32)(uintptr_t)obj).r0;
    call_GetPositiveSignedRNG_result_sub_810EF40 rng = call_GetPositiveSignedRNG_sub_810EF40();

    u32 stepRow = A_byte_810EF74 + (rng.r0 & 0xE)
                + (LD8(rng.r7 + oAIAttackVars_SubStepIndex) << 4);
    s32 stepX = LDS8(stepRow);
    s32 stepY = LDS8(stepRow + 1);

    AttackStepOffset out;
    out.x = LD32((u32)(uintptr_t)obj + oBattleObject_X) + ((stepX * facing) << 16);
    out.y = LD32((u32)(uintptr_t)obj + oBattleObject_Y);
    out.dyShifted = stepY << 16;
    return out;
}

/* aiAttack_pickRandomStepOffset_810EF40(r5 = object) -> r1 = x, r2 = y, r3 = dy << 16 */
Next aiAttack_pickRandomStepOffset_810EF40(void) {
    AttackStepOffset step = random_attack_step_offset(G(BattleObject, R5));
    R1 = step.x;
    R2 = step.y;
    R3 = step.dyShifted;
    RETURN_TO_CALLER();
}

/* ── battle_calcPredecessorSlotBonus_810F040 ── */
/* battle_calcPredecessorSlotBonus_810F040: snapshots the battle object's HP, counts allied slot objects
 * of a certain kind range whose list index is below ours, and writes a bonus
 * (0x14 per match) into the object. */

/* No named battle-object field exists at these offsets, so they keep their numeric values. */
#define BATTLE_OBJECT_HP_SNAPSHOT_OFFSET (oBattleObject_ExtraVars + 8)  /* extra variable slot 2 */
#define BATTLE_OBJECT_PREDECESSOR_BONUS  0x6C                           /* predecessor bonus field */

typedef struct { u32 bonus; u32 count; u32 list_index; } TargetCount;

static TargetCount count_battle_targets(u32 object_ptr_addr) {
    BattleObject *object_ptr = G(BattleObject, object_ptr_addr);
    /* Save HP into the object's extra variable slot 2. */
    ST32(object_ptr_addr + BATTLE_OBJECT_HP_SNAPSHOT_OFFSET,
         object_ptr->HP);

    /* Resolve the per-alliance pointer array within the battle state. */
    u32 alliance     = object_ptr->Alliance;
    u32 slot_offset  = LD32(A_off_810F088 + (alliance << 2));
    BattleState *battle_state = G(BattleState, eToolkit.BattleStatePtr);
    u32 array_base   = slot_offset + (uintptr_t)battle_state;

    u32 list_index = object_ptr->ListIndex;
    u32 count      = 0;

    /* Walk 4 slot entries: count those with kind in [0x4F,0x54]
     * and list index strictly less than our list_index. */
    for (u32 i = 0; i < 4; i++) {
        BattleObject *entry = G(BattleObject, LD32(array_base));
        if (entry) {
            u32 kind = entry->NameID;
            if (kind >= BATTLE_OBJECT_NAME_ID_TARGET_RANGE_FIRST && kind <= BATTLE_OBJECT_NAME_ID_TARGET_RANGE_LAST) {
                u32 entry_index = entry->ListIndex;
                if (list_index > entry_index)
                    count++;
            }
        }
        array_base += 4;
    }

    /* Store the bonus in the object's predecessor bonus field. */
    u32 bonus = 0x14 * count;
    ST16(object_ptr_addr + BATTLE_OBJECT_PREDECESSOR_BONUS, bonus);

    TargetCount result = { bonus, count, list_index };
    return result;
}

/* battle_calcPredecessorSlotBonus_810F040(r5 = battle object, r10 = toolkit) -> r0..r3, nzcv */
Next battle_calcPredecessorSlotBonus_810F040(void) {
    TargetCount res = count_battle_targets(R5);
    R0 = res.bonus;
    R1 = BATTLE_OBJECT_PREDECESSOR_BONUS;
    R2 = res.list_index;
    R3 = res.count;
    SET_FLAGS_CMP(BATTLE_OBJECT_PREDECESSOR_BONUS, 0);
    RETURN_TO_CALLER();
}

/* ── battleObject_markCrackedOrElementHit_810F090 ── */
/* battleObject_markCrackedOrElementHit_810F090: 0810F090-0810F0C0 THUMB, bn6f asm32.s:2908
 *
 * Sums the five 16-bit hit counters stored in the object's collision data
 * (the panel damage counters 1 to 5). If the sum is non-zero and the
 * object's ExtraVars is not 2, it sets the flag at ExtraVars+4 to 1.
 * Returns the sum. */
static u32 battleObject_markCrackedOrElementHit(u32 battleObject_addr) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    CollisionData *collision = G(CollisionData, battleObject->CollisionDataPtr);

    u32 hitSum = collision->PanelDamage1;
    hitSum += collision->PanelDamage2;
    hitSum += collision->PanelDamage3;
    hitSum += collision->PanelDamage4;
    hitSum += collision->PanelDamage5;

    if (hitSum != 0) {
        u32 extraVars = LD32(battleObject_addr + oBattleObject_ExtraVars);
        if (extraVars != BATTLE_OBJ_EXTRA_ATTACK_STEP) {
            /* The "cracked/hit" flag word sits 4 bytes into ExtraVars.
             * No bn6f field is named at this offset, so the 4 stays a plain number. */
            u32 hitFlagAddress = battleObject_addr + oBattleObject_ExtraVars + 4;
            ST32(hitFlagAddress, 1);
        }
    }

    return hitSum;
}

/* Thin adapter: the battle object arrives in R5, the hit sum goes out in R1. */
Next battleObject_markCrackedOrElementHit_810F090(void) {
    R1 = battleObject_markCrackedOrElementHit(R5);
    RETURN_TO_CALLER();
}

/* ── battle_aiTryChipAttack_0810F1B6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py).
 * The callees have no typed C interface yet, so their wrappers stay as register-form calls. */

typedef struct {
    u32 chip_word;          /* selected chip value; the chip id is its low 9 bits */
    u32 aux_a;
    u32 aux_b;
    u32 chip_selected;      /* nonzero when a chip was selected */
    u32 attacker;           /* the battle object */
    u32 no_attack_result;   /* returned unchanged when no attack starts */
    u32 chip_param;
} call_battle_getSelectedChipForUse_800ED90_result_battle_aiTryChipAttack_0810F1B6;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battle_aiTryChipAttack_0810F1B6 call_battle_getSelectedChipForUse_800ED90_battle_aiTryChipAttack_0810F1B6(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battle_aiTryChipAttack_0810F1B6){ R0, R1, R2, R3, R5, R6, R7 };
}

u32 battle_get_chip_use_frame_counter(u32 toolkit);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battle_aiTryChipAttack_0810F1B6(void) {
    return battle_get_chip_use_frame_counter(A_eToolkit);
}

typedef struct {
    u32 attack_action;      /* action state the attack is started with */
    u32 spare_a;
    u32 spare_b;
    u32 attacker;           /* the battle object */
    u32 spare_c;
    u32 spare_d;
    u32 spare_e;
    u32 spare_f;
    u32 spare_g;
    u32 spare_h;
    u32 spare_i;
} call_somethingWriteChipParams_80126E4_result_battle_aiTryChipAttack_0810F1B6;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result_battle_aiTryChipAttack_0810F1B6 call_somethingWriteChipParams_80126E4_battle_aiTryChipAttack_0810F1B6(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result_battle_aiTryChipAttack_0810F1B6){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct {
    u32 aux_a;
    u32 aux_b;
} call_object_setAttack0_result_battle_aiTryChipAttack_0810F1B6;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battle_aiTryChipAttack_0810F1B6 call_object_setAttack0_battle_aiTryChipAttack_0810F1B6(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battle_aiTryChipAttack_0810F1B6){ R1, R2 };
}

void decrement_chip_held_and_clear_chip(u32 object_addr);
/* generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 calls its typed function decrement_chip_held_and_clear_chip directly (C values, no guest registers) */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322_battle_aiTryChipAttack_0810F1B6(u32 object_addr) {
    decrement_chip_held_and_clear_chip(object_addr);
}

/* battle_aiTryChipAttack_0810F1B6: if the object's selected chip is ready and the
 * battle state gauge is high enough, use the chip's attack. Returns 1 if an attack
 * was started. Otherwise returns the selection's no-attack result unchanged, as the
 * original does. The object is left in the caller's attacker slot. */

#define CHIP_ID_MASK          0x1FFu  /* chip id is the low 9 bits of the selection result */
#define CHIP_ATTACK_MIN_STATE 0x12C   /* battle_getStateUnk40 must reach this value */

typedef struct {
    u32 result;       /* returned to the caller */
    u32 preserved_a;  /* caller's value, restored on return */
    u32 preserved_b;  /* caller's value, restored on return */
    u32 attacker;     /* the object's value left for the caller */
} AiChipAttackOut;

static AiChipAttackOut ai_try_chip_attack(u32 object, u32 preserved_a, u32 preserved_b) {
    call_battle_getSelectedChipForUse_800ED90_result_battle_aiTryChipAttack_0810F1B6 sel =
        call_battle_getSelectedChipForUse_800ED90_battle_aiTryChipAttack_0810F1B6(object, preserved_a, 0);
    u32 result = sel.no_attack_result;
    u32 attacker = sel.attacker;

    /* Attack only when a chip was selected and the state gauge is high enough.
     * The gauge is read only when a chip was selected (short-circuit &&). */
    if (sel.chip_selected != 0 && (s32)call_battle_getStateUnk40_800A704_battle_aiTryChipAttack_0810F1B6() >= CHIP_ATTACK_MIN_STATE) {
        u32 chip_id = sel.chip_word & CHIP_ID_MASK;
        call_somethingWriteChipParams_80126E4_result_battle_aiTryChipAttack_0810F1B6 wrote =
            call_somethingWriteChipParams_80126E4_battle_aiTryChipAttack_0810F1B6(chip_id, sel.attacker, sel.chip_param);
        call_object_setAttack0_battle_aiTryChipAttack_0810F1B6(wrote.attack_action, wrote.attacker);
        attacker = wrote.attacker;
        call_battleObject_decrementChipHeldAndClearChip_800F322_battle_aiTryChipAttack_0810F1B6(attacker);
        result = 1;
    }

    AiChipAttackOut out;
    out.result = result;
    out.preserved_a = preserved_a;
    out.preserved_b = preserved_b;
    out.attacker = attacker;
    return out;
}

/* sub_810F1B6 entry: the object, and the caller's values to restore, come in; r0 is the result */
Next battle_aiTryChipAttack_0810F1B6(void) {
    AiChipAttackOut out = ai_try_chip_attack(R5, R4, R6);
    R0 = out.result;
    R4 = out.preserved_a;
    R6 = out.preserved_b;
    R5 = out.attacker;
    RETURN_TO_CALLER();
}

/* ── ai_getVersionSlotIndex_810F1E6 ── */
/* Index into the AI version list: 6 entries per "extra var" of the battle
 * object, offset by the AI data's version byte.  (r4 = AI data, r5 = object) */
static u32 ai_version_slot(AIData *aiData, BattleObject *object) {
    u32 extraVars = LD32((u32)(uintptr_t)object + oBattleObject_ExtraVars);
    u32 version = aiData->Version_16;
    return version + extraVars * 6;
}

Next ai_getVersionSlotIndex_810F1E6(void) {
    R0 = ai_version_slot(G(AIData, R4), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── get_battleObjectExtraVar1 ── */
/* Read one 32-bit extra variable slot of a battle object.
 * battle_object: guest address of the battle object.
 * slot: index of the 32-bit slot in the ExtraVars array.
 * Returns the 32-bit value stored in that slot. */
static u32 battle_object_extra_var(u32 battle_object_addr, u32 slot) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    return LD32(battle_object_addr + oBattleObject_ExtraVars + slot * 4);
}

/* get_battleObjectExtraVar1(r5 = battle object) -> r0
 * Returns the second extra variable slot (index 1) of the battle object. */
Next get_battleObjectExtraVar1(void) {
    R0 = battle_object_extra_var(R5, 1);
    RETURN_TO_CALLER();
}

/* ── ai_attackStateDispatch_810F2EC ── */
/* AI attack-state dispatch (ai_attackStateDispatch_810F2EC).
 *
 * This routine is a trampoline: it reads the current attack-state byte from the
 * AI attack-vars block at r7, uses it as a raw byte offset into the handler
 * table at off_810F300 (valid states are 0/4/8/0xC, one word each), and calls
 * the selected handler with r0 = state byte and r1 = table entry. Everything
 * the handler leaves in r1/r5/r8-r12 is what this function returns to its
 * caller; r0/r2/r3/r4/r6/r7 are dead on the way back. */

/* Runs the attack-state handler selected by the jump table.
 * Register form: the target address comes from a jump table at runtime, so no
 * typed wrapper exists, and the callee's r1/r5/r8-r12 results must pass
 * straight through to ai_attackStateDispatch_810F2EC's caller. */
static u32 call_attack_handler_sub_810F2EC(u32 handler, u32 state, u32 r5, u32 r6, u32 r7, u32 r10) {
    R0 = state;   /* the state byte the dispatch indexed with */
    R1 = handler; /* the original still holds the table entry here */
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R10 = r10;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Read the attack state, pick its handler from the table and run it.
 * Note the table is indexed by the raw state byte (not state*4), exactly as
 * the original's `ldr r1, [r1,r0]` does. The handler's register results are
 * left in place for the caller of ai_attackStateDispatch_810F2EC. */
static void dispatch_attack_state(u32 r5, u32 r6, AIAttackVars *r7, u32 r10) {
    u32 state = r7->HitElement;
    u32 handler = LD32(A_off_810F300 + state);
    call_attack_handler_sub_810F2EC(handler, state, r5, r6, (uintptr_t)r7, r10);
}

Next ai_attackStateDispatch_810F2EC(void) {
    dispatch_attack_state(R5, R6, G(AIAttackVars, R7), R10);
    RETURN_TO_CALLER();
}

/* ── aiAttack_startAttackStep_810F310 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_object_setCounterTime_result_sub_810F310;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_sub_810F310 call_object_setCounterTime_sub_810F310(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_sub_810F310){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_sub_810F310;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_810F310 call_sprite_getFrameParameters_sub_810F310(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_810F310){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attack-start step of the AI (aiAttack_startAttackStep_810F310).
 * First call (attack element not set yet): mark the element as set, start the
 * counter with time 0x10, and play anim 1.
 * Later calls: once the sprite frame has flag 0x80, play anim 2 and set the
 * hit element to 4 (the strh goes to oAIAttackVars_HitElement, as in the asm).
 * Returns r1 as the original leaves it: on the first path that is the counter
 * call's r1 (passed through because the adapter cannot branch), otherwise 0x80.
 * r3 is left by the callee's wrapper call and is not returned. */
static u32 ai_attack_step_sub_810F310(AIAttackVars *attackVars, BattleObject *battleObject) {
    if (attackVars->AttackElement == 0) {
        attackVars->AttackElement = 1;
        call_object_setCounterTime_result_sub_810F310 counter =
            call_object_setCounterTime_sub_810F310(0x10, (uintptr_t)battleObject);
        battleObject->CurAnim = 1;
        return counter.r1;
    }

    call_sprite_getFrameParameters_result_sub_810F310 frame =
        call_sprite_getFrameParameters_sub_810F310((uintptr_t)battleObject);
    if ((frame.r0 & 0x80) != 0) {
        battleObject->CurAnim = CUR_ANIM_SETTLE;
        ST16(attackVars + oAIAttackVars_HitElement, AI_ATTACK_STEP_START);
    }
    return 0x80;
}

/* aiAttack_startAttackStep_810F310(r5 = battle object, r7 = AI attack vars) -> r1 (r3 left by callee) */
Next aiAttack_startAttackStep_810F310(void) {
    R1 = ai_attack_step_sub_810F310(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnAttackObject_810F33C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_810F33C;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_810F33C call_object_getFrontDirection_sub_810F33C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_810F33C){ R0 };
}

typedef struct { u32 r1, r3, r5; } call_spawn_battleObjectAttached_result;
/* register form: generated wrapper: spawn_battleObjectAttached has no typed C interface yet */
static inline call_spawn_battleObjectAttached_result call_spawn_battleObjectAttached(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(spawn_battleObjectAttached);
    return (call_spawn_battleObjectAttached_result){ R1, R3, R5 };
}

/* aiAttack_spawnAttackObject_810F33C: reset the attack's step counters, find the first free slot in
 * the attack's parameter list, and spawn the attached battle object for the
 * current panel. r4, r6 and r7 are restored to their entry values, as the
 * original's push/pop does. */
typedef struct {
    u32 r1, r3, r4, r5, r6, r7;
} spawn_attack_result;

static spawn_attack_result spawn_attack_object(u32 battleObject_addr, u32 attackVars_addr,
                                               u32 entryR4, u32 entryR6) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    /* Reset the step counters. */
    attackVars->StepTimer = attackVars->SubStepIndex;
    ST16(attackVars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);

    /* Spawn position: panel column plus front direction, row shifted into bits 4-7. */
    u32 frontDirection = call_object_getFrontDirection_sub_810F33C(battleObject_addr).r0;
    u32 panelX = battleObject->PanelX;
    u32 panelY = battleObject->PanelY;
    u32 spawnPosition = (frontDirection + panelX) | (panelY << 4);

    /* Walk the zero-terminated list of parameter pointers. */
    u32 paramSlot = LD32(attackVars_addr + oAIAttackVars_AiAttackParam);
    while (LD32(paramSlot) != 0)
        paramSlot += 4;

    /* Gather the remaining spawn arguments in the original load order. */
    u32 scratchPointerOrPanel = attackVars->ScratchPointerOrPanel;
    u32 scratchVar = LD32(attackVars_addr + oAIAttackVars_ScratchVar);
    u32 timerOrCycles = attackVars->TimerOrCycles;
    u32 panelParamFlags2 = attackVars->PanelParamFlags2;
    u32 spawnFlags = timerOrCycles | (panelParamFlags2 << 8);
    u32 damage = LD32(attackVars_addr + oAIAttackVars_Damage);
    u32 chooseCallback = attackVars->PanelChooseCallback;

    call_spawn_battleObjectAttached_result spawned =
        call_spawn_battleObjectAttached(spawnPosition, scratchPointerOrPanel, scratchVar,
                                        paramSlot, spawnFlags, battleObject_addr, damage,
                                        chooseCallback);

    /* r4, r6 and r7 come back as they went in; the spawn call may have changed them. */
    spawn_attack_result result;
    result.r1 = spawned.r1;
    result.r3 = spawned.r3;
    result.r4 = entryR4;
    result.r5 = spawned.r5;
    result.r6 = entryR6;
    result.r7 = attackVars_addr;
    return result;
}

/* aiAttack_spawnAttackObject_810F33C: inputs r5 (battle object), r7 (attack vars); outputs r1, r3, r5 */
Next aiAttack_spawnAttackObject_810F33C(void) {
    spawn_attack_result result = spawn_attack_object(R5, R7, R4, R6);
    R1 = result.r1;
    R3 = result.r3;
    R5 = result.r5;
    R4 = result.r4;
    R6 = result.r6;
    R7 = result.r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj71Extra ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnType4Obj71_result;
/* register form: generated wrapper: battle_spawnType4Obj71 has no typed C interface yet */
static inline call_battle_spawnType4Obj71_result call_battle_spawnType4Obj71(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battle_spawnType4Obj71);
    return (call_battle_spawnType4Obj71_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawns a type-4 obj71 and stores it in the battle object at ExtraVars+8.
 * The spawn call may overwrite LR, so the caller's return address is passed in and handed back. */
static u32 spawn_obj71_extra(u32 r1, u32 r2, u32 r3, u32 r4, u32 return_addr) {
    call_battle_spawnType4Obj71_result spawn = call_battle_spawnType4Obj71(r1, r2, r3, r4);
    /* Store into the battle object, as r5 stands after the spawn call */
    ST32(spawn.r5 + (oBattleObject_ExtraVars + 8), spawn.r0);
    return return_addr;
}

/* Thin adapter. The original's pop {pc} restores the entry LR, so LR is set to it before returning. */
Next battle_spawnObj71Extra(void) {
    LR = spawn_obj71_extra(R1, R2, R3, R4, LR);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateFreeOwnedPtrs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_battle_clearObjectTimer24_80CBAF2_result;
/* register form: generated wrapper: battle_clearObjectTimer24_80CBAF2 has no typed C interface yet */
static inline call_battle_clearObjectTimer24_80CBAF2_result call_battle_clearObjectTimer24_80CBAF2(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearObjectTimer24_80CBAF2);
    return (call_battle_clearObjectTimer24_80CBAF2_result){ R5 };
}

typedef struct { u32 r2, r3, r5; bool c, v; } call_sub_80E5B6E_result;
/* register form: generated wrapper: battleObject_freeSlotIfZeroFlag_80E5B6E has no typed C interface yet */
static inline call_sub_80E5B6E_result call_sub_80E5B6E(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_freeSlotIfZeroFlag_80E5B6E);
    return (call_sub_80E5B6E_result){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectUpdateFreeOwnedPtrs;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectUpdateFreeOwnedPtrs call_battle_objectUpdateDispatchPhase_80165C2_battle_objectUpdateFreeOwnedPtrs(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectUpdateFreeOwnedPtrs){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frees one owned pointer of the object if it is set, by clearing its timer.
 * Returns the object base (r5) as the timer clear leaves it. */
static u32 clear_owned_timer_if_set(u32 obj, u32 field_offset) {
    u32 owned = LD32(obj + field_offset);
    if (owned == 0)
        return obj;
    return call_battle_clearObjectTimer24_80CBAF2(owned).r5;
}

/* Frees the owned pointers of an object in phase 0, then runs the phase dispatcher.
 * The dispatcher gets the registers as they stand after the frees; r10 is left as on entry. */
static void battle_objectUpdateFreeOwnedPtrs_body(u32 r2, u32 r3, u32 r4, u32 obj,
                                                 u32 r6, u32 r7, u32 r8, u32 r9,
                                                 u32 r11, u32 r12) {
    if (G(BattleObject, obj)->CurPhase == 0) {
        obj = clear_owned_timer_if_set(obj, oBattleObject_ExtraVars + 0xC);
        obj = clear_owned_timer_if_set(obj, oBattleObject_ExtraVars + 0x10);
        obj = clear_owned_timer_if_set(obj, oBattleObject_ExtraVars + 0x14);

        {
            call_sub_80E5B6E_result freed =
                call_sub_80E5B6E(LD32(obj + oBattleObject_ExtraVars + 8));
            r2 = freed.r2;
            r3 = freed.r3;
            obj = freed.r5;
        }
    }
    call_battle_objectUpdateDispatchPhase_80165C2_battle_objectUpdateFreeOwnedPtrs(r2, r3, r4, obj, r6, r7, r8, r9, r11, r12);
}

/* 0810F402: push {lr} ... pop {pc}; outputs come from the dispatcher call. */
Next battle_objectUpdateFreeOwnedPtrs(void) {
    battle_objectUpdateFreeOwnedPtrs_body(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_setupAIAttack0_810F44C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_810F44C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_object_setAttack0_result_sub_810F44C;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_sub_810F44C call_object_setAttack0_sub_810F44C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_sub_810F44C){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_setupAIAttack0_810F44C: Set up the attack-0 AI context for a battle object.
 * Only proceeds when ExtraVars[0] is 0 and below the per-version cap
 * from the table at 0x0810F3EC. Copies animation/damage/flag fields from
 * per-version tables, rotates the panel-choice counter, adjusts delay
 * based on object flags, then calls object_setAttack0.
 * Returns r1: on early exit the loaded ExtraVars[0]; otherwise the r1
 * value from object_setAttack0. */
static u32 setup_attack0_ai(u32 aidata, u32 obj, u32 aivars) {
    u32 version = LD8(aidata + oAIData_Version_16);
    u32 cap     = LD8(A_byte_810F3EC + version);
    u32 extra0  = LD32(obj + oBattleObject_ExtraVars);

    /* Fire only when the rotation counter is 0 and within the cap. */
    if (extra0 >= cap)
        return extra0;
    if (extra0 != 0)
        return extra0;

    ST8(aivars + oAIAttackVars_AttackBoost2, cap - extra0);

    if (call_object_getFlag_sub_810F44C(obj) & 0x8000)
        ST8(aivars + oAIAttackVars_AttackBoost2, 1);

    /* Load per-version fields into the AI attack vars. */
    ST8 (aivars + oAIAttackVars_TimerOrCycles, LD8 (A_byte_810F3E6 + version));
    ST16(aivars + oAIAttackVars_SubStepIndex,  LD8 (A_byte_810F3F2 + version));
    ST16(aivars + oAIAttackVars_Damage,        LD8 (A_byte_810F3E0 + version));
    ST16(aivars + oAIAttackVars_ExtraDamage,   AI_EXTRA_DAMAGE_SMALL_BONUS);
    ST32(aivars + oAIAttackVars_ScratchVar,    LD32(A_byte_810F3C8 + (version << 2)));

    /* Pointer to the object's AI parameter block at offset 0x6C. */
    ST32(aivars + oAIAttackVars_AiAttackParam, obj + 0x6C);

    /* Copy and rotate the panel-choice counter (mod 4). */
    u32 cycle = LD32(obj + oBattleObject_ExtraVars + 4);
    ST32(aivars + oAIAttackVars_PanelParamFlags2, cycle);
    ST32(obj + oBattleObject_ExtraVars + 4, (cycle + 1) & 3);

    ST32(aivars + oAIAttackVars_ScratchPointerOrPanel,
         LD32(obj + oBattleObject_ExtraVars + 8));

    /* Attack duration, extended by 0x3C when object flag 0x2000 is set. */
    u32 delay = 0x78;
    if (call_object_getFlag_sub_810F44C(obj) & 0x2000)
        delay += 0x3C;
    ST16(aivars + oAIAttackVars_AttackDuration, delay);

    /* Pointer to panel-choose callback at offset 0x60. */
    ST32(aivars + oAIAttackVars_PanelChooseCallback, obj + 0x60);

    call_object_setAttack0_result_sub_810F44C result = call_object_setAttack0_sub_810F44C(0x0A, obj);
    return result.r1;
}

Next battle_setupAIAttack0_810F44C(void) {
    R1 = setup_attack0_ai(R4, R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_810FA4C ── */
enum { SWI_DIV = 6, GAUGE_STEPS = 5 };

/* BIOS Div: signed num / den, returning the quotient. */
static s32 bios_div_sub_810FA4C(s32 num, s32 den) { /* register form: a BIOS call (svc SWI_DIV) (noted by the tool) */
    R0 = (u32)num;
    R1 = (u32)den;
    swi_call(SWI_DIV);
    return (s32)R0;
}

/* Which fifth (0-4) of `max` the `value` falls in. A quotient of exactly 5
 * (e.g. value == max) counts as the top fifth. */
static u32 get_fifth_of_max(s32 value, s32 max) {
    s32 step_size = bios_div_sub_810FA4C(max, GAUGE_STEPS);
    s32 step = bios_div_sub_810FA4C(value, step_size);

    if (step == GAUGE_STEPS)
        step = GAUGE_STEPS - 1;
    return (u32)step;
}

/* sub_810FA4C(r0 = value, r1 = max) -> r0 = fifth index */
Next sub_810FA4C(void) {
    R0 = get_fifth_of_max((s32)R0, (s32)R1);
    RETURN_TO_CALLER();
}

/* ── ai_rushInitCollisionData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 collision_value, kept_word, extra_word, scratch_word; bool overflow; } call_object_updateCollisionData_result;
/* register form: generated wrapper: object_updateCollisionData has no typed C interface yet */
static inline call_object_updateCollisionData_result call_object_updateCollisionData(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_updateCollisionData);
    return (call_object_updateCollisionData_result){ R2, R4, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 status_value; } call_object_setCollisionStatusEffect1_result;
/* register form: generated wrapper: object_setCollisionStatusEffect1 has no typed C interface yet */
static inline call_object_setCollisionStatusEffect1_result call_object_setCollisionStatusEffect1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionStatusEffect1);
    return (call_object_setCollisionStatusEffect1_result){ R3 };
}

/* Set up Rush's collision data and collision status effect.
 * All parameters come from word tables indexed by the AI's version.
 * Returns the value left by the collision data update. */
static u32 rush_init_collision_data(AIData *ai, u32 object) {
    u32 version = ai->Version_16;

    /* Per-version arguments of the collision data update. */
    u32 hit_modifier_base = G(u32, A_byte_810FB88)[version];
    u32 self_table_arg = G(u32, A_byte_810FB6C)[version];
    u32 target_table_arg = G(u32, A_byte_810FBA4)[version];
    u32 collision_value =
        call_object_updateCollisionData(hit_modifier_base, self_table_arg, target_table_arg, object).collision_value;

    /* The version is read again, since the call above may have written memory. */
    version = ai->Version_16;
    call_object_setCollisionStatusEffect1(G(u32, A_byte_810FBC0)[version], object);

    return collision_value;
}

/* ai_rushInitCollisionData(r4 = AIData, r5 = battle object) -> r2; r3 is left by the callees */
Next ai_rushInitCollisionData(void) {
    R2 = rush_init_collision_data(G(AIData, R4), R5);
    RETURN_TO_CALLER();
}

/* ── ai_spawnAttackEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Effect object parameter word: low byte is the effect id, the next byte is the facing flip. */
#define ATTACK_EFFECT_ID 2

/* Spawn the attack effect at the attacker's X/Y position, on the ground (Z = 0),
 * mirrored according to the attacker's side and direction. Does nothing if `enabled` is 0. */
static void spawn_attack_effect(u32 enabled, u32 attacker_addr) {
    BattleObject *attacker = G(BattleObject, attacker_addr);
    if (enabled == 0)
        return;

    u32 flip = attacker->Alliance ^ attacker->DirectionFlip;
    u32 x = LD32(attacker_addr + oBattleObject_X);
    u32 y = LD32(attacker_addr + oBattleObject_Y);

    call_spawn_t1_0x0_EffectObject(x, y, 0, ATTACK_EFFECT_ID | (flip << 8));
}

/* ai_spawnAttackEffect(r0 = enable flag, r5 = attacking battle object) */
Next ai_spawnAttackEffect(void) {
    u32 saved_r4 = R4;   /* the spawn call takes an argument in r4; callers expect it kept */
    spawn_attack_effect(R0, R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sub_810FD70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline void call_object_clearCollisionRegion_sub_810FD70(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battleObject_initAndRunAI_8016B02_result_sub_810FD70;
/* register form: generated wrapper: battleObject_initAndRunAI_8016B02 has no typed C interface yet */
static inline call_battleObject_initAndRunAI_8016B02_result_sub_810FD70 call_battleObject_initAndRunAI_8016B02_sub_810FD70(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battleObject_initAndRunAI_8016B02);
    return (call_battleObject_initAndRunAI_8016B02_result_sub_810FD70){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Collision flags that make the object drop its collision region. */
#define COLLISION_FLAGS_CLEAR_REGION 0xC000000

/* Per-frame update of a battle object: if it was hit by something carrying one of
 * the flags above, remove its collision region, then run its AI as usual.
 * All output registers and flags are those left by the AI call. */
static void clear_region_on_hit_and_run_ai(u32 r4, u32 object, u32 r7, u32 r8) {
    u32 collision = LD32(object + oBattleObject_CollisionDataPtr);
    u32 hitFlags = LD32(collision + oCollisionData_FlagsFromCollision);

    if (hitFlags & COLLISION_FLAGS_CLEAR_REGION)
        call_object_clearCollisionRegion_sub_810FD70(object);

    call_battleObject_initAndRunAI_8016B02_sub_810FD70(r4, object, r7, r8);
}

/* sub_810FD70(r5 = battle object; r4, r7, r8 passed on to the AI runner) */
Next sub_810FD70(void) {
    clear_region_on_hit_and_run_ai(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── sub_810FD90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline void call_object_clearCollisionRegion_sub_810FD90(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_objectStatePendingCommit_result;
/* register form: generated wrapper: battle_objectStatePendingCommit has no typed C interface yet */
static inline call_battle_objectStatePendingCommit_result call_battle_objectStatePendingCommit(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_objectStatePendingCommit);
    return (call_battle_objectStatePendingCommit_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Collision result bits that make the object drop its collision region. */
#define COLLISION_FLAGS_CLEAR_REGION_sub_810FD90 0xC000000

/* If this frame's collision flags include either of the region-clearing bits,
 * remove the object's collision region. Then run the pending battle-object
 * state commit, whose registers and flags are this function's results. */
static void clear_region_on_hit_and_commit(u32 r4, u32 object, u32 r7, u32 r8) {
    u32 collisionData = LD32(object + oBattleObject_CollisionDataPtr);
    u32 hitFlags = LD32(collisionData + oCollisionData_FlagsFromCollision);

    if (hitFlags & COLLISION_FLAGS_CLEAR_REGION_sub_810FD90)
        call_object_clearCollisionRegion_sub_810FD90(object);

    call_battle_objectStatePendingCommit(r4, object, r7, r8);
}

/* sub_810FD90(r4, r5 = battle object, r7, r8) -> as battle_objectStatePendingCommit */
Next sub_810FD90(void) {
    clear_region_on_hit_and_commit(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── object_clearRegionIfCollided ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline void call_object_clearCollisionRegion_object_clearRegionIfCollided(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_hoverBobObjectUpdate_result;
/* register form: generated wrapper: battle_hoverBobObjectUpdate has no typed C interface yet */
static inline call_battle_hoverBobObjectUpdate_result call_battle_hoverBobObjectUpdate(u32 r5, u32 r7, u32 r8) {
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_hoverBobObjectUpdate);
    return (call_battle_hoverBobObjectUpdate_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Collision flags that make the object give up its claimed collision region. */
#define REGION_CLEARING_COLLISION_FLAGS 0x0C000000

/* If the object collided with something that matches the mask above, clear its
 * collision region. Then run the usual hover-bob update in every case. */
static void clear_region_if_collided(u32 object_addr, u32 r7, u32 r8) {
    BattleObject *object = G(BattleObject, object_addr);
    CollisionData *collisionData = G(CollisionData, object->CollisionDataPtr);
    u32 hitFlags = collisionData->FlagsFromCollision;

    if (hitFlags & REGION_CLEARING_COLLISION_FLAGS)
        call_object_clearCollisionRegion_object_clearRegionIfCollided(object_addr);

    /* Its registers and flags are also what this function hands back. */
    call_battle_hoverBobObjectUpdate(object_addr, r7, r8);
}

/* object_clearRegionIfCollided(r5 = battle object, r7, r8 passed to the hover-bob update) */
Next object_clearRegionIfCollided(void) {
    clear_region_if_collided(R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── ai_actorStateDispatch ── */
/* register form: the state handler is called through a code address from a jump table.
 * It takes the script id in r0 and its own address in r1, as the original leaves them.
 * r4 and r6 are saved around the call because the original push/pops them, so a handler
 * that changes them must not affect our caller. */
static void run_actor_state_handler(u32 scriptId, u32 handler) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    R0 = scriptId;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R4 = savedR4;
    R6 = savedR6;
}

/* Run the handler for the actor AI's current script state.
 * The script id is already a byte offset into the handler table (0, 4 or 8):
 * nearby-actor/timeout check, dash attack init, or aiAttack_beginTargetApproach_810FF1C. */
static void dispatch_actor_state(AIState *aiState) {
    u32 scriptId = aiState->ScriptId;
    u32 handler = LD32(A_off_810FDE4 + scriptId);

    run_actor_state_handler(scriptId, handler);
}

/* ai_actorStateDispatch(r6 = AI state) */
Next ai_actorStateDispatch(void) {
    dispatch_actor_state(G(AIState, R6));
    RETURN_TO_CALLER();
}

/* ── battle_pickPanelByAllianceEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 param_word, args_ptr; } call_GetAllianceDependentPanelParamArgs_result_battle_pickPanelByAllianceEffect;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_pickPanelByAllianceEffect call_GetAllianceDependentPanelParamArgs_battle_pickPanelByAllianceEffect(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_pickPanelByAllianceEffect){ R2, R3 };
}

typedef struct { u32 panel_index, panel_extra; } call_sub_8015C94_result_battle_pickPanelByAllianceEffect;
/* register form: generated wrapper: sub_8015C94 has no typed C interface yet */
static inline call_sub_8015C94_result_battle_pickPanelByAllianceEffect call_sub_8015C94_battle_pickPanelByAllianceEffect(u32 r2, u32 r3, u32 r5) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_8015C94);
    return (call_sub_8015C94_result_battle_pickPanelByAllianceEffect){ R0, R1 };
}

/* Pick a battle panel for the object's side: choose the panel filter parameters
 * from the table according to its alliance, then run the panel search with them.
 * The search's result is left for the caller. */
static void pick_panel_by_alliance(u32 object) {
    call_GetAllianceDependentPanelParamArgs_result_battle_pickPanelByAllianceEffect params =
        call_GetAllianceDependentPanelParamArgs_battle_pickPanelByAllianceEffect(A_byte_81100A0, object);

    call_sub_8015C94_battle_pickPanelByAllianceEffect(params.param_word, params.args_ptr, object);
}

/* battle_pickPanelByAllianceEffect(R5 = battle object) -> R0, R1 (from sub_8015C94) */
Next battle_pickPanelByAllianceEffect(void) {
    pick_panel_by_alliance(R5);
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelFromOffsetListByIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_battle_pickRandomPanelFromOffsetList_result;
/* register form: generated wrapper: battle_pickRandomPanelFromOffsetList has no typed C interface yet */
static inline call_battle_pickRandomPanelFromOffsetList_result call_battle_pickRandomPanelFromOffsetList(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_pickRandomPanelFromOffsetList);
    return (call_battle_pickRandomPanelFromOffsetList_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Pick a random battle panel using offset list number `listIndex` from
 * PanelOffsetListsPointerTable. The other arguments go straight through to
 * battle_pickRandomPanelFromOffsetList, whose results and flags are this
 * function's results. */
static void pick_random_panel_from_offset_list_by_index(u32 r0, u32 r1, u32 r2, u32 r3,
                                                        u32 listIndex, u32 r5, u32 r6) {
    u32 offsetList = LD32(A_PanelOffsetListsPointerTable + listIndex * 4);

    /* The callee also receives the table's address in r7. */
    call_battle_pickRandomPanelFromOffsetList(r0, r1, r2, r3, offsetList, r5, r6,
                                              A_PanelOffsetListsPointerTable);
}

/* battle_pickRandomPanelFromOffsetListByIndex(r0-r3, r5, r6 = callee arguments,
 * r4 = list index) -> r0-r3 and flags from the callee; r4 and r7 are preserved */
Next battle_pickRandomPanelFromOffsetListByIndex(void) {
    u32 listIndex = R4;
    u32 savedR7 = R7;
    pick_random_panel_from_offset_list_by_index(R0, R1, R2, R3, listIndex, R5, R6);
    R4 = listIndex;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_resetLinkedChildTimersAndUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_battle_ResetObjectTimerTo8_80C4072_result_battle_resetLinkedChildTimersAndUpdate;
/* register form: generated wrapper: battle_ResetObjectTimerTo8_80C4072 has no typed C interface yet */
static inline call_battle_ResetObjectTimerTo8_80C4072_result_battle_resetLinkedChildTimersAndUpdate call_battle_ResetObjectTimerTo8_80C4072_battle_resetLinkedChildTimersAndUpdate(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ResetObjectTimerTo8_80C4072);
    return (call_battle_ResetObjectTimerTo8_80C4072_result_battle_resetLinkedChildTimersAndUpdate){ R1 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_objectUpdateDispatchPhase_80165C2_result_battle_resetLinkedChildTimersAndUpdate;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result_battle_resetLinkedChildTimersAndUpdate call_battle_objectUpdateDispatchPhase_80165C2_battle_resetLinkedChildTimersAndUpdate(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result_battle_resetLinkedChildTimersAndUpdate){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_resetLinkedChildTimersAndUpdate (0x08110518)
 * In phase 0, clear both linked child timers, resetting each non-zero child
 * to 8 first. Then run the object's dispatch update in every phase.
 * The dispatch call leaves all result registers in place, so the adapter
 * writes no outputs of its own. */
static void reset_linked_child_timers_and_update(u32 obj_addr, u32 r2, u32 r3, u32 r4,
                                                 u32 r6, u32 r7, u32 r8, u32 r9,
                                                 u32 r11, u32 r12) {
    BattleObject *obj = G(BattleObject, obj_addr);
    if (obj->CurPhase == 0) {
        ST32(obj_addr + (oBattleObject_ExtraVars + 8), 0);

        u32 childA = LD32(obj_addr + (oBattleObject_ExtraVars + 0xC));
        if (childA != 0) {
            call_battle_ResetObjectTimerTo8_80C4072_battle_resetLinkedChildTimersAndUpdate(childA);
            ST32(obj_addr + (oBattleObject_ExtraVars + 0xC), 0);
        }

        u32 childB = LD32(obj_addr + (oBattleObject_ExtraVars + 4));
        if (childB != 0) {
            call_battle_ResetObjectTimerTo8_80C4072_battle_resetLinkedChildTimersAndUpdate(childB);
            ST32(obj_addr + (oBattleObject_ExtraVars + 4), 0);
        }
    }

    call_battle_objectUpdateDispatchPhase_80165C2_battle_resetLinkedChildTimersAndUpdate(r2, r3, r4, obj_addr, r6, r7, r8, r9, r11, r12);
}

Next battle_resetLinkedChildTimersAndUpdate(void) {
    reset_linked_child_timers_and_update(R5, R2, R3, R4, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_clearExtraVarsTimers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_battle_ResetObjectTimerTo8_80C4072_result;
/* register form: generated wrapper: battle_ResetObjectTimerTo8_80C4072 has no typed C interface yet */
static inline call_battle_ResetObjectTimerTo8_80C4072_result call_battle_ResetObjectTimerTo8_80C4072_battle_clearExtraVarsTimers(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ResetObjectTimerTo8_80C4072);
    return (call_battle_ResetObjectTimerTo8_80C4072_result){ R1 };
}

/* battle_clearExtraVarsTimers: clears ExtraVars+8. If ExtraVars+0xC holds a timer
 * pointer, resets that timer to 8 and clears the pointer.
 * Returns r1: the entry value if no timer was reset, else the callee's r1. */
static u32 clear_extra_vars_timers(u32 battle_object_addr, u32 r1_in) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    ST32(battle_object_addr + (oBattleObject_ExtraVars + 8), 0);

    u32 timer = LD32(battle_object_addr + (oBattleObject_ExtraVars + 0xC));
    if (timer == NULL)
        return r1_in;

    u32 r1 = call_battle_ResetObjectTimerTo8_80C4072_battle_clearExtraVarsTimers(timer).r1;
    ST32(battle_object_addr + (oBattleObject_ExtraVars + 0xC), 0);
    return r1;
}

/* battle_clearExtraVarsTimers(r5 = battle object, r1 = in/out) -> r0 = 0, r1
 * Flags: Z=1, N=0 on both paths. C=1, V=0 matches the early-exit CMP r0,#0.
 * The reset path's MOV leaves C/V as the callee left them, but the typed wrapper
 * does not return those flags, so C/V here are only exact on the early-exit path. */
Next battle_clearExtraVarsTimers(void) {
    R1 = clear_extra_vars_timers(R5, R1);
    R0 = 0;
    SET_FLAGS_CMP(0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_aiSnakeArmAttack_tick_8110574 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_highlightPanelIfSomeCondition_8109660_result_battle_aiSnakeArmAttack_tick_8110574;
/* register form: generated wrapper: highlightPanelIfSomeCondition_8109660 has no typed C interface yet */
static inline call_highlightPanelIfSomeCondition_8109660_result_battle_aiSnakeArmAttack_tick_8110574 call_highlightPanelIfSomeCondition_8109660_battle_aiSnakeArmAttack_tick_8110574(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(highlightPanelIfSomeCondition_8109660);
    return (call_highlightPanelIfSomeCondition_8109660_result_battle_aiSnakeArmAttack_tick_8110574){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_battle_applyHPRecovery_result;
/* register form: generated wrapper: battle_applyHPRecovery has no typed C interface yet */
static inline call_battle_applyHPRecovery_result call_battle_applyHPRecovery(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_applyHPRecovery);
    return (call_battle_applyHPRecovery_result){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setAttack0_result_battle_aiSnakeArmAttack_tick_8110574;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battle_aiSnakeArmAttack_tick_8110574 call_object_setAttack0_battle_aiSnakeArmAttack_tick_8110574(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battle_aiSnakeArmAttack_tick_8110574){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Snake arm attack AI tick (08110574).
 * First frame of the sub-state: arms the wind-up timer from the AI data.
 * While the timer runs, flashes the target panel. When it runs out, restores
 * HP unless flagged, then hands the attack parameters to object_setAttack0 and
 * resets the sub-state.
 * r1 is an output the original leaves with its last written value, so the
 * function returns it and the adapter stores it. */

#define SNAKE_FLAG_EXTEND_TIMER      0x2000  /* object flag: add 0x78 to the wind-up timer */
#define SNAKE_FLAG_SKIP_HP_RECOVERY  0x8000  /* object flag: skip HP restore at timer end */
#define SNAKE_TIMER_HIGHLIGHT_MAX    0x3C    /* highlight only while timer <= this */
#define SNAKE_TIMER_HIGHLIGHT_BIT    0x4     /* ...and only on frames where this bit is set */
#define SNAKE_EXTRA_DAMAGE           10
#define SNAKE_WINDUP_FRAME_ADD       0x78

static u32 snake_arm_attack_tick(u32 r1_in, u32 ai_data, u32 obj, u32 ai_state, u32 attack) {
    u32 r1 = r1_in;

    /* First frame: arm the wind-up timer. */
    if (G(AIState, ai_state)->SubState == 0) {
        G(AIState, ai_state)->SubState = 1;
        u32 version = G(AIData, ai_data)->Version_16;
        G(AIState, ai_state)->Timer = LD8(A_byte_8110506 + version);
        if (call_object_getFlag(obj) & SNAKE_FLAG_EXTEND_TIMER)
            G(AIState, ai_state)->Timer = (u32)G(AIState, ai_state)->Timer + SNAKE_WINDUP_FRAME_ADD;
        r1 = SNAKE_FLAG_EXTEND_TIMER;
    }

    /* Wind-up and timer-end handling only apply when no extra variables are set. */
    if (LD32(obj + oBattleObject_ExtraVars) == 0) {
        /* Flash the target panel near the end of the wind-up. */
        u32 timer = G(AIState, ai_state)->Timer;
        if (timer <= SNAKE_TIMER_HIGHLIGHT_MAX) {
            r1 = 4;
            if (timer & SNAKE_TIMER_HIGHLIGHT_BIT) {
                call_highlightPanelIfSomeCondition_8109660_result_battle_aiSnakeArmAttack_tick_8110574 hl =
                    call_highlightPanelIfSomeCondition_8109660_battle_aiSnakeArmAttack_tick_8110574(
                        G(BattleObject, obj)->PanelX,
                        G(BattleObject, obj)->PanelY,
                        1,
                        G(BattleObject, obj)->Alliance ^ G(BattleObject, obj)->DirectionFlip);
                r1 = hl.r1;
                ai_data = hl.r4;
                obj = hl.r5;
                ai_state = hl.r6;
                attack = hl.r7;
            }
        }

        /* Count down. While the timer is still positive, keep winding up. */
        s32 new_timer = (s32)G(AIState, ai_state)->Timer - 1;
        G(AIState, ai_state)->Timer = new_timer;
        if (new_timer > 0)
            return r1;

        /* Timer ran out: restore HP unless the object is flagged not to. */
        if (!(call_object_getFlag(obj) & SNAKE_FLAG_SKIP_HP_RECOVERY)) {
            call_battle_applyHPRecovery_result hp =
                call_battle_applyHPRecovery(G(BattleObject, obj)->MaxHP, 0, ai_data, obj);
            ai_data = hp.r4;
            obj = hp.r5;
            ai_state = hp.r6;
            attack = hp.r7;
        }
    }

    /* Fill in the attack parameters for this AI version and start the attack. */
    u32 version = G(AIData, ai_data)->Version_16;
    G(AIAttackVars, attack)->Damage = LD8(A_byte_8110500 + version);
    G(AIAttackVars, attack)->ExtraDamage = SNAKE_EXTRA_DAMAGE;
    G(AIAttackVars, attack)->StepTimer = LD8(A_byte_811050C + version);
    G(AIAttackVars, attack)->ChargeCycles = LD8(A_byte_8110512 + version);
    ST32(attack + oAIAttackVars_ScratchVar, obj + 0x60);
    ST32(attack + oAIAttackVars_AiAttackParam, obj + 0x68);
    G(AIAttackVars, attack)->PanelChooseCallback = obj + 0x64;

    call_object_setAttack0_result_battle_aiSnakeArmAttack_tick_8110574 sa = call_object_setAttack0_battle_aiSnakeArmAttack_tick_8110574(SNAKE_EXTRA_DAMAGE, obj);
    r1 = sa.r1;
    G(AIState, ai_state)->SubState = 0;
    return r1;
}

/* r1 is read here because the original can pass its entry value through to the caller. */
Next battle_aiSnakeArmAttack_tick_8110574(void) {
    R1 = snake_arm_attack_tick(R1, R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackHandlerByElement ── */
/* Element-specific attack dispatch for the battle AI (08110714).
 * Reads the element of the hit being handled out of the AI's variable block
 * (r7 -> oAIAttackVars), looks that element up in the handler table at
 * off_8110728, and calls the handler with the element in r0 and the table
 * entry still in r1, exactly as the original's `mov lr, pc; bx r1` does.
 * The caller's r5/r6/r7/r10 pass through to the handler untouched, and the
 * registers the handler leaves behind (r1, r5, r8-r12) are this routine's
 * outputs. */

/* The registers an element attack handler leaves behind for its caller. */
struct AIHandlerOut {
    u32 r1;
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
};

/* register form: the target is a code address taken from the element handler
 * table (not a named function with a wrapper), and the handler's results are
 * the live registers r1/r5/r8-r12 it leaves behind, so only a register-form
 * helper can make the call and collect them. r5/r6/r7/r10 still hold the
 * caller's values at this point and must reach the handler untouched, so they
 * are neither saved nor restored here. */
static struct AIHandlerOut call_element_attack_handler(u32 handler, u32 element) {
    R0 = element;   /* the handler takes the hit element in r0 */
    R1 = handler;   /* the original still holds the table entry in r1 at the call */
    GUEST_CALL_ADDR(handler);

    struct AIHandlerOut out;
    out.r1  = R1;
    out.r5  = R5;
    out.r8  = R8;
    out.r9  = R9;
    out.r10 = R10;
    out.r11 = R11;
    out.r12 = R12;
    return out;
}

/* Look up and run the attack handler for the element the AI is reacting to. */
static struct AIHandlerOut ai_dispatch_attack_handler(u32 aiVars_addr) {
    AIAttackVars *aiVars = G(AIAttackVars, aiVars_addr);
    u32 element = aiVars->HitElement;

    /* The table is indexed by the raw element byte (ldr [r1,r0], no shift). */
    u32 handler = LD32(A_off_8110728 + element);

    return call_element_attack_handler(handler, element);
}

/* inputs:  r5 r6 r7 r10 lr
 * outputs: r1 r5 r8 r9 r10 r11 r12
 * clobbers: nz c v r0 r2 r3 r4 r6 r7 lr */
Next ai_dispatchAttackHandlerByElement(void) {
    struct AIHandlerOut out = ai_dispatch_attack_handler(R7);
    R1 = out.r1, R5 = out.r5, R8 = out.r8, R9 = out.r9,
    R10 = out.r10, R11 = out.r11, R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── ai_aimRowTargetStartAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_battleObject_findClosestEnemyBattleObject_80103F8_result;
/* register form: generated wrapper: battleObject_findClosestEnemyBattleObject_80103F8 has no typed C interface yet */
static inline call_battleObject_findClosestEnemyBattleObject_80103F8_result call_battleObject_findClosestEnemyBattleObject_80103F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_findClosestEnemyBattleObject_80103F8);
    return (call_battleObject_findClosestEnemyBattleObject_80103F8_result){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_aimRowTargetStartAttack;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_aimRowTargetStartAttack call_object_getFrontDirection_ai_aimRowTargetStartAttack(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_aimRowTargetStartAttack){ R0 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_ai_aimRowTargetStartAttack;
/* register form: generated wrapper: FindBattleActorsWithNonzeroParam_ReturnCountAndSum has no typed C interface yet */
static inline call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_ai_aimRowTargetStartAttack call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_ai_aimRowTargetStartAttack(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(FindBattleActorsWithNonzeroParam_ReturnCountAndSum);
    return (call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_ai_aimRowTargetStartAttack){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r5, r6, r7; } call_sub_8110D18_result;
/* register form: generated wrapper: battle_setObjectToArmAnchorPos_8110D18 has no typed C interface yet */
static inline call_sub_8110D18_result call_sub_8110D18(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_setObjectToArmAnchorPos_8110D18);
    return (call_sub_8110D18_result){ R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_801171C_result;
/* register form: generated wrapper: object_exitAttackState_801171C has no typed C interface yet */
static inline call_object_exitAttackState_801171C_result call_object_exitAttackState_801171C(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState_801171C);
    return (call_object_exitAttackState_801171C_result){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_object_setAttack0_result_ai_aimRowTargetStartAttack;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_ai_aimRowTargetStartAttack call_object_setAttack0_ai_aimRowTargetStartAttack(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_ai_aimRowTargetStartAttack){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_aimRowTargetStartAttack (0x0811072C)
 * AI routine: try to lock on to the closest enemy standing on the same row and
 * directly in front of us, then start the attack script.  If any check fails,
 * rewind the step timer and fall back to attack 0 instead.
 *
 * r5 = battle object, r6 = AI state, r7 = AI attack vars.
 * Returns r1 as left behind by the final state-change call; r5 passes through
 * unchanged (every callee here preserves it). */

/* Give up on aiming this turn: reset the step timer to the attack duration and
 * switch to attack 0 with value 9.  Returns the r1 value object_setAttack0 leaves. */
static u32 aim_row_target_give_up(u32 battleObject, AIAttackVars *aiAttackVars) {
    u32 duration = aiAttackVars->AttackDuration;
    aiAttackVars->StepTimer = duration;
    return call_object_setAttack0_ai_aimRowTargetStartAttack(9, battleObject).r1;
}

static u32 aim_row_target_start_attack(BattleObject *battleObject, AIState *aiState, AIAttackVars *aiAttackVars) {
    /* Find the closest object on the opposite alliance. */
    u32 enemyAlliance = battleObject->Alliance ^ 1;
    u32 enemy = call_battleObject_findClosestEnemyBattleObject_80103F8(enemyAlliance, (uintptr_t)battleObject).r0;
    if (enemy == 0)
        return aim_row_target_give_up((uintptr_t)battleObject, aiAttackVars);

    /* The target must still be alive (field at +0x24 nonzero)... */
    if (LD16(enemy + 0x24) == 0)
        return aim_row_target_give_up((uintptr_t)battleObject, aiAttackVars);

    /* ...and stand on the same row as us (+0x13 is the target's PanelY). */
    if (LD8(enemy + 0x13) != battleObject->PanelY)
        return aim_row_target_give_up((uintptr_t)battleObject, aiAttackVars);

    /* The target must lie in front of us: facing * (targetX - ourX) > 0,
     * compared as a signed 32-bit product (+0x12 is the target's PanelX). */
    u32 facing = call_object_getFrontDirection_ai_aimRowTargetStartAttack((uintptr_t)battleObject).r0;
    u32 xDiff = LD8(enemy + 0x12) - battleObject->PanelX;
    if ((s32)(facing * xDiff) <= 0)
        return aim_row_target_give_up((uintptr_t)battleObject, aiAttackVars);

    /* Valid target: lock it in as this AI's target object. */
    aiAttackVars->TargetObjectPtr = enemy;

    /* ...but abort if any other actor matches the 0x6C / 0x67 criteria. */
    if (call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_ai_aimRowTargetStartAttack(0x6C, 0x67, 0x6C, (uintptr_t)battleObject).r0 != 0)
        return aim_row_target_give_up((uintptr_t)battleObject, aiAttackVars);

    /* Mark the battle object as locked on and advance the AI state machine. */
    ST32((uintptr_t)battleObject + (oBattleObject_ExtraVars + 0xC), 1);
    call_sub_8110D18((uintptr_t)battleObject);

    /* Remember where the target stands: its panel X/Y go to +0x80/+0x81. */
    u32 target = aiAttackVars->TargetObjectPtr;
    ST8((uintptr_t)battleObject + 0x80, LD8(target + 0x12));
    ST8((uintptr_t)battleObject + 0x81, LD8(target + 0x13));

    /* Switch the AI to script 8, sub-state 0, and commit the attack state. */
    aiState->ScriptId = AI_SCRIPT_ATTACK;
    ST16((uintptr_t)aiState + oAIState_SubState, 0);
    return call_object_exitAttackState_801171C((uintptr_t)battleObject, (uintptr_t)aiState, (uintptr_t)aiAttackVars).r1;
}

/* ai_aimRowTargetStartAttack(r5 = battle object, r6 = AI state, r7 = AI attack vars)
 * -> r1 (from the last call), r5 unchanged. */
Next ai_aimRowTargetStartAttack(void) {
    R1 = aim_row_target_start_attack(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackStep_81107A0 ── */
/* AI attack-step dispatch (ai_dispatchAttackStep_81107A0).
 *
 * Reads the HitElement byte from the AI attack-vars block in r7, looks up the
 * matching step handler in a small jump table, and calls it with
 *   r0 = HitElement, r5/r6/r7 = the caller's AI state pointers.
 * The handler's results come back in r1 and r5-r12 (r7 itself is scratch);
 * the caller of this thunk reads them from those registers. */

/* register form: the call target comes from the HitElement jump table, so no
 * wrapper exists for it, and the callee's outputs (r1, r5-r12) span more
 * registers than a typed return value can carry. The helper therefore sets up
 * the callee's registers itself and leaves the outputs in place. */
static void dispatch_attack_step_sub_81107A0(u32 attackVars, u32 passR5, u32 passR6) {
    u32 element = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_81107B4 + element);

    R0 = element;
    R1 = handler;   /* the original enters the handler with r1 still holding its own address */
    R5 = passR5;
    R6 = passR6;
    R7 = attackVars;
    GUEST_CALL_ADDR(handler);
}

/* ai_dispatchAttackStep_81107A0: call the attack step handler selected by HitElement.
 * dispatch_attack_step_sub_81107A0 already leaves the outputs (r1, r5, r6, r8-r12) in the
 * guest registers, so the adapter has nothing to copy. */
Next ai_dispatchAttackStep_81107A0(void) {
    dispatch_attack_step_sub_81107A0(R7, R5, R6);
    RETURN_TO_CALLER();
}

/* ── ai_attackAimAtTargetPanel_8110840 ── */
/* GBA BIOS Div (SWI 6): signed division of r0 by r1, quotient in r0.
 * register form: a BIOS call through `svc N` has no generated wrapper;
 * the helper sets R0/R1, performs the call and returns R0. */
static u32 bios_div(u32 numerator, u32 denominator) {
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Aim an AI-controlled object at its target panel and start its attack:
 * set the velocity toward the target, then derive the step timer and
 * charge cycles from the step distance via the BIOS divide.
 *
 * battle_obj - guest address of the BattleObject
 * ai_vars    - guest address of the AIAttackVars state block          */
static void ai_attack_set_velocity(BattleObject *battle_obj, AIAttackVars *ai_vars) {
    u32 scratch = LD32((uintptr_t)ai_vars + oAIAttackVars_ScratchVar);

    /* Vertical distance to the target, scaled by the scratch value.
     * A nonzero result means the attack travels along Y. */
    u32 y_dist = ai_vars->TargetPanelY
               - battle_obj->PanelY;
    u32 y_vel = scratch * y_dist;

    u32 step_base;

    if (y_vel != 0) {
        /* Move along Y: full speed vertically, none horizontally. */
        battle_obj->YVelocity = y_vel;
        battle_obj->XVelocity = 0;
        step_base = 0x18 << 16;                 /* 0x00180000 */
    } else {
        /* No vertical movement: try the X axis instead. */
        u32 x_dist = ai_vars->TargetPanelX
                   - battle_obj->PanelX;
        u32 x_vel = scratch * x_dist;

        if (x_vel == 0) {
            /* Already on the target panel: halt and restart the attack. */
            battle_obj->XVelocity = 0;
            battle_obj->YVelocity = 0;
            ai_vars->StepTimer = 1;
            ai_vars->ChargeCycles = 1;
            return;
        }

        /* Move along X: full speed horizontally, none vertically. */
        battle_obj->XVelocity = x_vel;
        battle_obj->YVelocity = 0;
        step_base = 0x28 << 16;                 /* 0x00280000 */
    }

    /* Step timer = step_base / scratch, charge cycles = half of it. */
    u32 step_timer = bios_div(step_base, scratch);
    ai_vars->StepTimer = step_timer;
    ai_vars->ChargeCycles = step_timer >> 1;
}

/* ai_attackAimAtTargetPanel_8110840(r5 = BattleObject ptr, r7 = AIAttackVars ptr) */
Next ai_attackAimAtTargetPanel_8110840(void) {
    ai_attack_set_velocity(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_runElementAttackUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_object_clearCollisionRegion_result;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result call_object_clearCollisionRegion(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r3; } call_battle_refreshCollisionRegionOnPanelChange_result;
/* register form: generated wrapper: battle_refreshCollisionRegionOnPanelChange has no typed C interface yet */
static inline call_battle_refreshCollisionRegionOnPanelChange_result call_battle_refreshCollisionRegionOnPanelChange(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_refreshCollisionRegionOnPanelChange);
    return (call_battle_refreshCollisionRegionOnPanelChange_result){ R1, R3 };
}

typedef struct {
    u32 r1;
    u32 r3;
} ElementAttackResult;

/* Call one element handler from the jump table. The handler may read r0 (the
 * table offset) and r1 (its own address), so both are set as the original left them.
 * The original saves r4-r7 around the whole function, so the registers that must
 * come back unchanged are restored after the handler runs. */
/* register form: indirect call through a code address read from a jump table */
static void call_element_handler(u32 handler, u32 tableOffset) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    R0 = tableOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
}

/* Per-frame update for an elemental attack: drop the collision region if the
 * object was hit by a flagged collision, run the handler for the current hit
 * element, then refresh the collision region for the panel it now stands on. */
static ElementAttackResult run_element_attack_update(u32 object_addr, u32 attackVars_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    ElementAttackResult result;
    CollisionData *collisionData = G(CollisionData, object->CollisionDataPtr);
    u32 collisionFlags = collisionData->FlagsFromCollision;

    if (collisionFlags != 0 && (collisionFlags & 0xC000000) != 0) {
        call_object_clearCollisionRegion(object_addr);
    }

    u32 element = attackVars->HitElement;
    u32 handler = LD32(A_off_81108B4 + element);
    call_element_handler(handler, element);

    call_battle_refreshCollisionRegionOnPanelChange_result refreshed =
        call_battle_refreshCollisionRegionOnPanelChange(object_addr);
    result.r1 = refreshed.r1;
    result.r3 = refreshed.r3;
    return result;
}

/* ai_runElementAttackUpdate(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next ai_runElementAttackUpdate(void) {
    ElementAttackResult result = run_element_attack_update(R5, R7);
    R1 = result.r1;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── ai_panelChargeStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_panelChargeStep;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_panelChargeStep call_object_getFrontDirection_ai_panelChargeStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_panelChargeStep){ R0 };
}

typedef struct { u32 r0; } call_object_isValidPanel_result;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result call_object_isValidPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result){ R0 };
}

typedef struct { u32 r5, r7; } call_ai_lungeAttackInit_result;
/* register form: generated wrapper: ai_lungeAttackInit has no typed C interface yet */
static inline call_ai_lungeAttackInit_result call_ai_lungeAttackInit(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(ai_lungeAttackInit);
    return (call_ai_lungeAttackInit_result){ R5, R7 };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_panelChargeStep;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_panelChargeStep call_object_setFlag1_ai_panelChargeStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_panelChargeStep){ R1, R2 };
}

/* ai_panelChargeStep: charge-then-lunge AI step.
 * While the charge timer counts down, returns immediately.
 * Once it reaches zero, picks a destination panel (target's panel if reachable,
 * otherwise the AI's home panel offset by facing direction), initialises the
 * lunge, applies the guard flag, and clears the charge state.
 * r5 (AI battle object) is restored by the original's pop, so it is returned unchanged. */
static u32 ai_panelChargeStep_body(u32 user_obj, BattleObject *ai_obj, AIAttackVars *vars) {
    /* First invocation: latch home panel position and start the charge timer */
    if (vars->AttackElement == 0) {
        vars->StepTimer = vars->AiAttackParam;
        ST8((u32)(uintptr_t)ai_obj + 0x82, ai_obj->PanelX);
        ST8((u32)(uintptr_t)ai_obj + 0x83, ai_obj->PanelY);
        vars->AttackElement = 1;
    }

    /* Decrement timer; while charge is still in progress, return */
    u32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer != 0)
        return (u32)(uintptr_t)ai_obj;

    /* Timer expired – choose destination panel */
    u32 dir = call_object_getFrontDirection_ai_panelChargeStep((u32)(uintptr_t)ai_obj).r0;
    u32 target = vars->TargetObjectPtr;
    u32 tgt_x = LD8(target + 0x12) - dir;
    u32 tgt_y = LD8(target + 0x13);

    u32 dest_x, dest_y;
    if (call_object_isValidPanel(tgt_x, tgt_y).r0 != 0) {
        /* Target's panel is reachable: lunge onto it */
        dir = call_object_getFrontDirection_ai_panelChargeStep((u32)(uintptr_t)ai_obj).r0;
        dest_x = LD8(target + 0x12) - dir;
        dest_y = LD8(target + 0x13);
    } else {
        /* Unreachable: lunge toward home panel instead */
        dir = call_object_getFrontDirection_ai_panelChargeStep((u32)(uintptr_t)ai_obj).r0;
        dest_x = LD8((u32)(uintptr_t)ai_obj + 0x80) - dir;
        dest_y = LD8((u32)(uintptr_t)ai_obj + 0x81);
    }
    ST8((u32)(uintptr_t)ai_obj + 0x7A, dest_x);
    ST8((u32)(uintptr_t)ai_obj + 0x7B, dest_y);

    /* Initialise the lunge attack (modifies object and vars pointers) */
    call_ai_lungeAttackInit_result lunge = call_ai_lungeAttackInit(user_obj, (u32)(uintptr_t)ai_obj);
    u32 obj = lunge.r5;
    u32 v   = lunge.r7;

    G(BattleObject, obj)->CurAnim = 0;
    call_object_setFlag1_ai_panelChargeStep(OBJECT_FLAGS_GUARD, obj);
    ST16(v + oAIAttackVars_HitElement, AI_ATTACK_STEP_START);
    G(AIAttackVars, v)->AttackElement = 0;

    return (u32)(uintptr_t)ai_obj;  /* original's pop restores r5 to entry value */
}

/* ai_panelChargeStep(r4 = user_obj, r5 = ai_obj, r7 = vars, lr) -> r5 */
Next ai_panelChargeStep(void) {
    R5 = ai_panelChargeStep_body(R4, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_sweepAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r7; } call_object_hasNextXPanelProperty_result;
/* register form: generated wrapper: object_hasNextXPanelProperty has no typed C interface yet */
static inline call_object_hasNextXPanelProperty_result call_object_hasNextXPanelProperty(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_hasNextXPanelProperty);
    return (call_object_hasNextXPanelProperty_result){ R0, R5, R7 };
}

void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_sweepAttackStep(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 r0, r1, r2, r3, r4, r6; bool z, n, c, v; } call_object_updateCollisionPanels_result_ai_sweepAttackStep;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_sweepAttackStep call_object_updateCollisionPanels_ai_sweepAttackStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_sweepAttackStep){ R0, R1, R2, R3, R4, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_ai_sweepAttackStep;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_ai_sweepAttackStep call_object_setPanelsFromCoordinates_ai_sweepAttackStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_ai_sweepAttackStep){ R5, R6 };
}

typedef struct { u32 r5, r7; } call_spawn_effectAtPanel_result_ai_sweepAttackStep;
/* register form: generated wrapper: spawn_effectAtPanel has no typed C interface yet */
static inline call_spawn_effectAtPanel_result_ai_sweepAttackStep call_spawn_effectAtPanel_ai_sweepAttackStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(spawn_effectAtPanel);
    return (call_spawn_effectAtPanel_result_ai_sweepAttackStep){ R5, R7 };
}

typedef struct { u32 r5, r7; } call_ai_spawnPanelEffect_result_ai_sweepAttackStep;
/* register form: generated wrapper: ai_spawnPanelEffect has no typed C interface yet */
static inline call_ai_spawnPanelEffect_result_ai_sweepAttackStep call_ai_spawnPanelEffect_ai_sweepAttackStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(ai_spawnPanelEffect);
    return (call_ai_spawnPanelEffect_result_ai_sweepAttackStep){ R5, R7 };
}

typedef struct { u32 r2, r3; bool c, v; } call_object_removePanelReserve_result_ai_sweepAttackStep;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_sweepAttackStep call_object_removePanelReserve_ai_sweepAttackStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_sweepAttackStep){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_setCollisionRegion_result_ai_sweepAttackStep;
/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline call_object_setCollisionRegion_result_ai_sweepAttackStep call_object_setCollisionRegion_ai_sweepAttackStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
    return (call_object_setCollisionRegion_result_ai_sweepAttackStep){ R1 };
}

/* Sweep attack per-frame step: decrements a countdown timer, and when it expires
 * repositions the object to the stored target panel. If the timer is still running,
 * it either advances to the next column (sweep) or drifts linearly by velocity. */
#define SWEEP_TIMER_OFFSET   0x7C
#define SWEEP_PANEL_X_OFFSET 0x7A
#define SWEEP_NEXT_X_OFFSET  0x78
#define SWEEP_NEXT_Y_OFFSET  0x79
#define SWEEP_FLAG_ADVANCE   2

static u32 ai_sweepAttackStep_logic(u32 object, u32 aiVars) {
    /* Decrement the per-frame countdown timer at r5+0x7C. */
    u32 timer = LD16(object + SWEEP_TIMER_OFFSET);
    timer = timer - 1;
    ST16(object + SWEEP_TIMER_OFFSET, timer);

    if ((s32)timer < 0) {
        /* Timer expired: snap to the stored destination panel (r5+0x7A / PanelY). */
        u32 destX = LD8(object + SWEEP_PANEL_X_OFFSET);
        u32 destY = G(BattleObject, object)->PanelY;
        G(AIAttackVars, aiVars)->TargetPanelX = destX;
        G(BattleObject, object)->PanelX = destX;
        G(AIAttackVars, aiVars)->TargetPanelY = destY;
        G(BattleObject, object)->PanelY = destY;
        call_object_setCoordinatesFromPanels_ai_sweepAttackStep(object);
        call_object_updateCollisionPanels_ai_sweepAttackStep(object);
        ST16(aiVars + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
        G(AIAttackVars, aiVars)->AttackElement = 0;

        /* Common tail: resync panels from coordinates. */
        object = call_object_setPanelsFromCoordinates_ai_sweepAttackStep(object).r5;
        call_object_updateCollisionPanels_ai_sweepAttackStep(object);
        return object;
    }

    /* Timer still running – ask whether there is a next X-column panel to sweep into. */
    call_object_hasNextXPanelProperty_result hasNext = call_object_hasNextXPanelProperty(object);
    object = hasNext.r5;
    aiVars = hasNext.r7;

    if (hasNext.r0 != 0) {
        /* Advance to next column in the sweep pattern. */

        /* Clear the "advancing" flag bit. */
        u32 flags = G(ObjectHeader, object)->Flags;
        flags &= ~SWEEP_FLAG_ADVANCE;
        G(ObjectHeader, object)->Flags = flags;

        /* Spawn a visual effect at the old position. */
        u32 oldX = G(BattleObject, object)->PanelX;
        u32 oldY = G(BattleObject, object)->PanelY;
        call_spawn_effectAtPanel_result_ai_sweepAttackStep spawn = call_spawn_effectAtPanel_ai_sweepAttackStep(oldX, oldY, object);
        object = spawn.r5;
        aiVars = spawn.r7;

        /* Reset the step timer from the configured duration. */
        G(AIAttackVars, aiVars)->StepTimer = G(AIAttackVars, aiVars)->Unk_32;

        /* Move to the next panel coordinates stored at r5+0x78 / r5+0x79. */
        u32 nextX = LD8(object + SWEEP_NEXT_X_OFFSET);
        u32 nextY = LD8(object + SWEEP_NEXT_Y_OFFSET);
        G(AIAttackVars, aiVars)->TargetPanelX = nextX;
        G(BattleObject, object)->PanelX = nextX;
        G(AIAttackVars, aiVars)->TargetPanelY = nextY;
        G(BattleObject, object)->PanelY = nextY;
        call_object_setCoordinatesFromPanels_ai_sweepAttackStep(object);
        call_object_updateCollisionPanels_ai_sweepAttackStep(object);

        /* Spawn the panel-arrival effect at the new position. */
        u32 panelX = G(BattleObject, object)->PanelX;
        u32 panelY = G(BattleObject, object)->PanelY;
        call_ai_spawnPanelEffect_result_ai_sweepAttackStep effect = call_ai_spawnPanelEffect_ai_sweepAttackStep(panelX, panelY, object);
        object = effect.r5;
        aiVars = effect.r7;

        /* Release the panel reserve held at the old column. */
        panelX = G(BattleObject, object)->PanelX;
        panelY = G(BattleObject, object)->PanelY;
        call_object_removePanelReserve_ai_sweepAttackStep(panelX, panelY, object);

        /* Clear a scratch extra-var slot and switch to the "1" collision region. */
        ST32(object + oBattleObject_ExtraVars + 0xC, 0);
        call_object_setCollisionRegion_ai_sweepAttackStep(1, object);

        ST16(aiVars + oAIAttackVars_HitElement, AI_ATTACK_STEP_MOTION);
        G(AIAttackVars, aiVars)->AttackElement = 0;
        return object;
    }

    /* No next panel: just drift linearly by X velocity. */
    u32 x = LD32(object + oBattleObject_X);
    u32 vx = G(BattleObject, object)->XVelocity;
    ST32(object + oBattleObject_X, x + vx);

    /* Common tail: resync panels from coordinates. */
    object = call_object_setPanelsFromCoordinates_ai_sweepAttackStep(object).r5;
    call_object_updateCollisionPanels_ai_sweepAttackStep(object);
    return object;
}

/* ai_sweepAttackStep(r5 = object, r7 = AI attack vars) -> r5 */
Next ai_sweepAttackStep(void) {
    R5 = ai_sweepAttackStep_logic(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_updateDiveAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r7; } call_ai_checkNextPanelFlags_result;
/* register form: generated wrapper: ai_checkNextPanelFlags has no typed C interface yet */
static inline call_ai_checkNextPanelFlags_result call_ai_checkNextPanelFlags(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_checkNextPanelFlags);
    return (call_ai_checkNextPanelFlags_result){ R0, R5, R7 };
}

void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_updateDiveAttack(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 r0, r1, r2, r3, r4, r6; bool z, n, c, v; } call_object_updateCollisionPanels_result_ai_updateDiveAttack;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_updateDiveAttack call_object_updateCollisionPanels_ai_updateDiveAttack(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_updateDiveAttack){ R0, R1, R2, R3, R4, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_ai_updateDiveAttack;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_ai_updateDiveAttack call_object_setPanelsFromCoordinates_ai_updateDiveAttack(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_ai_updateDiveAttack){ R5, R6 };
}

typedef struct { u32 r5, r7; } call_spawn_effectAtPanel_result_ai_updateDiveAttack;
/* register form: generated wrapper: spawn_effectAtPanel has no typed C interface yet */
static inline call_spawn_effectAtPanel_result_ai_updateDiveAttack call_spawn_effectAtPanel_ai_updateDiveAttack(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(spawn_effectAtPanel);
    return (call_spawn_effectAtPanel_result_ai_updateDiveAttack){ R5, R7 };
}

typedef struct { u32 r5, r7; } call_ai_spawnPanelEffect_result_ai_updateDiveAttack;
/* register form: generated wrapper: ai_spawnPanelEffect has no typed C interface yet */
static inline call_ai_spawnPanelEffect_result_ai_updateDiveAttack call_ai_spawnPanelEffect_ai_updateDiveAttack(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(ai_spawnPanelEffect);
    return (call_ai_spawnPanelEffect_result_ai_updateDiveAttack){ R5, R7 };
}

typedef struct { u32 r2, r3; bool c, v; } call_object_removePanelReserve_result_ai_updateDiveAttack;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_updateDiveAttack call_object_removePanelReserve_ai_updateDiveAttack(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_updateDiveAttack){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_setCollisionRegion_result_ai_updateDiveAttack;
/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline call_object_setCollisionRegion_result_ai_updateDiveAttack call_object_setCollisionRegion_ai_updateDiveAttack(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
    return (call_object_setCollisionRegion_result_ai_updateDiveAttack){ R1 };
}

/* Offsets into the battle object for reserve/target panel coordinates. */
#define DIVE_TIMER              0x7E
#define RESERVE_PANEL_X         0x78
#define RESERVE_PANEL_Y         0x79
#define CURRENT_PANEL_Y_ALT     0x7B

/*
 * Dive-attack AI state update for a battle object.
 *
 * Each frame this decrements a dive timer. While the timer runs the object
 * simply accelerates along Y.  When the timer expires the object snaps to its
 * reserve/target panel, recomputes collision, and sets a hit-element ID of 0xC.
 * If ai_checkNextPanelFlags signals a transition (non-zero return) the object
 * is "finished diving": the collision flag is cleared, an impact effect is
 * spawned at the old panel, the object teleports to the reserve panel, a new
 * panel effect is spawned, the old panel reserve is released, and the hit
 * element becomes 0x28.
 */
static u32 ai_updateDiveAttack_impl(u32 obj_addr, u32 aiVars_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIAttackVars *aiVars = G(AIAttackVars, aiVars_addr);
    /* Decrement the dive timer (stored as a 16-bit unsigned value). */
    u32 timer = LD16(obj_addr + DIVE_TIMER);
    u32 decremented = timer - 1;
    ST16(obj_addr + DIVE_TIMER, decremented);

    if ((s32)decremented < 0) {
        /* Timer expired – snap to the alternate panel coords stored at +0x7B. */
        u8 px = obj->PanelX;
        u8 py = LD8(obj_addr + CURRENT_PANEL_Y_ALT);
        aiVars->TargetPanelX = px;
        obj->PanelX = px;
        aiVars->TargetPanelY = py;
        obj->PanelY = py;

        call_object_setCoordinatesFromPanels_ai_updateDiveAttack(obj_addr);
        call_object_updateCollisionPanels_ai_updateDiveAttack(obj_addr);

        ST16(aiVars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_INTRO);
        aiVars->AttackElement = 0;

    } else {
        /* Timer still running – check whether the next panel triggers a transition. */
        u32 result = call_ai_checkNextPanelFlags(obj_addr).r0;

        if (result == 0) {
            /* Normal dive: integrate Y velocity. */
            u32 y = LD32(obj_addr + oBattleObject_Y);
            u32 yVel = obj->YVelocity;
            ST32(obj_addr + oBattleObject_Y, y + yVel);

        } else {
            /* Dive finished – clear collision-active flag (bit 1). */
            u8 flags = obj->Flags;
            flags &= ~2;
            obj->Flags = flags;

            /* Spawn the splash/impact effect at the current panel position. */
            call_spawn_effectAtPanel_ai_updateDiveAttack(
                obj->PanelX,
                obj->PanelY,
                obj_addr);

            /* Copy the sub-attack step timer. */
            aiVars->StepTimer = aiVars->Unk_32;

            /* Teleport to the reserve panel coordinates. */
            u8 nx = obj->SpriteData.InitFlag;
            u8 ny = obj->SpriteData.OamAttributes;
            aiVars->TargetPanelX = nx;
            obj->PanelX = nx;
            aiVars->TargetPanelY = ny;
            obj->PanelY = ny;

            call_object_setCoordinatesFromPanels_ai_updateDiveAttack(obj_addr);
            call_object_updateCollisionPanels_ai_updateDiveAttack(obj_addr);

            /* Spawn the landing panel effect at the new position. */
            call_ai_spawnPanelEffect_ai_updateDiveAttack(
                obj->PanelX,
                obj->PanelY,
                obj_addr);

            /* Release the panel reserve held during the dive. */
            call_object_removePanelReserve_ai_updateDiveAttack(
                obj->PanelX,
                obj->PanelY,
                obj_addr);

            /* Clear the dive extra-variable slot and set the landing collision region. */
            ST32(obj_addr + oBattleObject_ExtraVars + 0xC, 0);
            call_object_setCollisionRegion_ai_updateDiveAttack(1, obj_addr);

            ST16(aiVars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_MOTION);
            aiVars->AttackElement = 0;
            return obj_addr;   /* asm: this path ends at locret_8110A8C, skipping the shared setPanelsFromCoordinates tail */
        }
    }

    /* Shared tail: rebuild panels from coordinates and refresh collision. */
    call_object_setPanelsFromCoordinates_ai_updateDiveAttack(obj_addr);
    call_object_updateCollisionPanels_ai_updateDiveAttack(obj_addr);

    return obj_addr;
}

/* ai_updateDiveAttack(r5 = battle object, r7 = AI attack vars, lr) -> r5 */
Next ai_updateDiveAttack(void) {
    R5 = ai_updateDiveAttack_impl(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackTelegraphFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool c, v; } call_object_setCounterTime_result;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result call_object_setCounterTime_ai_attackTelegraphFrontPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_clearFlag_result_ai_attackTelegraphFrontPanel;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_ai_attackTelegraphFrontPanel call_object_clearFlag_ai_attackTelegraphFrontPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_ai_attackTelegraphFrontPanel){ R1, R2 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_attackTelegraphFrontPanel;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_attackTelegraphFrontPanel call_object_getFrontDirection_ai_attackTelegraphFrontPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_attackTelegraphFrontPanel){ R0 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_highlightPanelIfSomeCondition_8109660_result_ai_attackTelegraphFrontPanel;
/* register form: generated wrapper: highlightPanelIfSomeCondition_8109660 has no typed C interface yet */
static inline call_highlightPanelIfSomeCondition_8109660_result_ai_attackTelegraphFrontPanel call_highlightPanelIfSomeCondition_8109660_ai_attackTelegraphFrontPanel(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(highlightPanelIfSomeCondition_8109660);
    return (call_highlightPanelIfSomeCondition_8109660_result_ai_attackTelegraphFrontPanel){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Telegraph phase of the front-panel attack: decrement the step timer each frame.
 * When the timer reaches 0 the attack advances to its next animation step;
 * otherwise the target panel is highlighted on ticks where bit-2 is clear. */
static void ai_attackTelegraphFrontPanel_body(BattleObject *battleObj, AIAttackVars *attackVars) {
    /* First frame of this step: load the initial timer and mark the element active */
    if (attackVars->AttackElement == 0) {
        attackVars->StepTimer = attackVars->Unk_36;
        attackVars->AttackElement = 1;
    }

    /* Decrement and store (halfword); SUBS in Thumb always sets Z/N on the 32-bit value */
    u32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    if (timer == 0) {
        /* Step expired: commit the animation and advance to the next sub-step */
        call_object_setCounterTime_ai_attackTelegraphFrontPanel(0x10, (u32)(uintptr_t)battleObj);
        battleObj->CurAnim = CUR_ANIM_DESPAWN;
        call_object_clearFlag_ai_attackTelegraphFrontPanel(1, (u32)(uintptr_t)battleObj);

        attackVars->StepTimer = LD16((u32)(uintptr_t)attackVars + oAIAttackVars_SubStepIndex);
        ST16((u32)(uintptr_t)attackVars + oAIAttackVars_HitElement, AI_ATTACK_STEP_MOVE);
        attackVars->AttackElement = 0;
    } else {
        /* Timer still counting: highlight the front panel every other tick (bit-2 off) */
        if (timer & 4)
            return;

        u32 panel = call_object_getFrontDirection_ai_attackTelegraphFrontPanel((u32)(uintptr_t)battleObj).r0
                    + battleObj->PanelX;
        u32 row   = battleObj->PanelY;
        u32 flags = battleObj->Alliance
                    ^ battleObj->DirectionFlip;

        call_highlightPanelIfSomeCondition_8109660_ai_attackTelegraphFrontPanel(panel, row, 0x15, flags);
    }
}

/* ai_attackTelegraphFrontPanel(r5 = battleObj, r7 = attackVars) -> r5 unchanged */
Next ai_attackTelegraphFrontPanel(void) {
    ai_attackTelegraphFrontPanel_body(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_ai_attackFrontPanel;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_ai_attackFrontPanel call_sprite_getFrameParameters_ai_attackFrontPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_ai_attackFrontPanel){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_attackFrontPanel;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_attackFrontPanel call_object_getFrontDirection_ai_attackFrontPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_attackFrontPanel){ R0 };
}

typedef struct { u32 r0, r1, r2, r3; } call_battle_spawnLinkedType3Object_result;
/* register form: generated wrapper: battle_spawnLinkedType3Object has no typed C interface yet */
static inline call_battle_spawnLinkedType3Object_result call_battle_spawnLinkedType3Object(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnLinkedType3Object);
    return (call_battle_spawnLinkedType3Object_result){ R0, R1, R2, R3 };
}

/* Attack routine for AI enemies that strike the panel square directly in
 * front of them. Runs each frame while the enemy's attack animation plays:
 * once the current animation frame reaches the "hit" frame (bit 0x80 of the
 * frame parameters), it switches the enemy to the attack pose, writes the
 * hit/attack element into its AI state, and spawns the panel-attack object
 * on the neighbouring panel in front of the enemy. */

/* r5 = enemy battle object, r7 = AI attack state block.
 * Returns the object pointer unchanged (the original preserves r5). */
static u32 ai_attack_front_panel(BattleObject *self, AIAttackVars *vars) {
    /* Wait until the animation reaches the frame where the hit lands. */
    u32 frameParams = call_sprite_getFrameParameters_ai_attackFrontPanel((uintptr_t)self).r0;
    if ((frameParams & 0x80) == 0)
        return (uintptr_t)self;

    /* Switch into the attack animation and record the attack's element. */
    self->CurAnim = CUR_ANIM_ATTACK_START;
    ST16(vars + oAIAttackVars_HitElement, AI_ATTACK_STEP_COUNTDOWN);
    vars->AttackElement = 0;

    /* Target the panel in front of the enemy. */
    u32 targetX = call_object_getFrontDirection_ai_attackFrontPanel((uintptr_t)self).r0
                + self->PanelX;
    u32 targetY = self->PanelY;

    u32 attackBoost = LD32((uintptr_t)vars + oAIAttackVars_AttackBoost2);
    u32 damage      = LD32((uintptr_t)vars + oAIAttackVars_Damage);
    /* Read the callback last: the original clobbers r7 with it. */
    u32 panelChooseCallback = vars->PanelChooseCallback;

    call_battle_spawnLinkedType3Object(targetX, targetY, 3, 0,
                                       attackBoost, (uintptr_t)self,
                                       damage, panelChooseCallback);
    return (uintptr_t)self;
}

/* ai_attackFrontPanel(r5 = enemy object, r7 = AI attack vars) -> r5; r4, r6 and r7
 * come back as they were (the original pushes and pops r4-r7: they only carry
 * battle_spawnLinkedType3Object's arguments) */
Next ai_attackFrontPanel(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = ai_attack_front_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackVarsTickElementTimer_8110B16 ── */
/* Advance the AI attack-element timer by one step.
 *
 * The attack element is forced to a nonzero value (1) if it was cleared, then
 * the step timer counts down. When it reaches zero it is reloaded from the
 * scratch variable, the hit element is set to AI_ATTACK_STEP_HIT, and the
 * attack element is cleared again.
 *
 * Returns passthrough_value unchanged (the original only pushes/pops it).
 */
u32 ai_attack_timer_tick(AIAttackVars *attackVars, u32 passthrough_value) {
    /* Make sure an attack is actually active before ticking the timer. */
    if (attackVars->AttackElement == 0)
        attackVars->AttackElement = 1;

    if (--attackVars->StepTimer == 0) {
        /* Timer expired: restart it and wind the attack down. The original's
         * 16-bit hit store also zeroed AttackElement, which is cleared below. */
        attackVars->StepTimer = attackVars->ScratchVar;
        attackVars->HitElement = AI_ATTACK_STEP_HIT;
        attackVars->AttackElement = 0;
    }

    return passthrough_value;
}

Next ai_attackVarsTickElementTimer_8110B16(void) {
    R5 = ai_attack_timer_tick(G(AIAttackVars, R7), R5);
    RETURN_TO_CALLER();
}

/* ── ai_stepTimerCountdown ── */
/* Count down the attack's step timer. When it runs out, switch the object to
 * animation 6 and set up the hit element for the next step. */
static void step_timer_countdown(BattleObject *obj, AIAttackVars *attack_vars) {
    /* Kept 32-bit: a timer that was already 0 wraps and does not count as expired. */
    u32 remaining = attack_vars->StepTimer - 1;

    attack_vars->StepTimer = remaining;
    if (remaining != 0)
        return;

    obj->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;
    /* The original stores the step as one 16-bit write over HitElement and
     * AttackElement (little-endian, so the low byte goes to HitElement). The
     * struct has no 16-bit member here, so the two bytes are written separately. */
    attack_vars->HitElement = AI_ATTACK_STEP_PANEL_MOVE & 0xFF;
    attack_vars->AttackElement = AI_ATTACK_STEP_PANEL_MOVE >> 8;
    attack_vars->AttackElement = 0;
}

/* ai_stepTimerCountdown(battle object, AI attack vars); the object pointer is left unchanged */
Next ai_stepTimerCountdown(void) {
    step_timer_countdown(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_checkGuardFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_ai_checkGuardFrame;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_ai_checkGuardFrame call_sprite_getFrameParameters_ai_checkGuardFrame(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_ai_checkGuardFrame){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_ai_checkGuardFrame;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_checkGuardFrame call_object_setFlag1_ai_checkGuardFrame(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_checkGuardFrame){ R1, R2 };
}

enum {
    FRAME_FLAG_GUARD_START = 0x80,  /* bit in the sprite frame parameters */
    GUARD_HIT_ELEMENT      = 0x20,
};

/* When the attacker's animation reaches its guard frame, switch to animation 0,
 * raise the object's guard flag and set up the attack's element fields. */
static void check_guard_frame(BattleObject *object, AIAttackVars *attack_vars) {
    u32 frame_params = call_sprite_getFrameParameters_ai_checkGuardFrame((uintptr_t)object).r0;

    if (!(frame_params & FRAME_FLAG_GUARD_START))
        return;

    object->CurAnim = 0;
    call_object_setFlag1_ai_checkGuardFrame(OBJECT_FLAGS_GUARD, (uintptr_t)object);
    ST16(attack_vars + oAIAttackVars_HitElement, GUARD_HIT_ELEMENT);
    attack_vars->AttackElement = 0;
}

/* ai_checkGuardFrame(r5 = battle object, r7 = AI attack vars); r5 is left unchanged */
Next ai_checkGuardFrame(void) {
    check_guard_frame(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_lungeAttackInit ── */
/* Lunge-attack layout fields with no oBattleObject_ macro. */
#define LUNGE_TARGET_X    0x7a   /* destination panel X */
#define LUNGE_TARGET_Y    0x7b   /* destination panel Y */
#define LUNGE_STEP_X      0x7c   /* per-frame sub-pixel X increment (s16) */
#define LUNGE_STEP_Y      0x7e   /* per-frame sub-pixel Y increment (s16) */

/* Fixed-point scale factors for the DIV-based step calculation. */
#define LUNGE_X_SCALE  0x280000
#define LUNGE_Y_SCALE  0x180000

/* register form: BIOS SVC 6 (signed DIV) consumes/produces R0 and R1 as guest registers. */
static u32 bios_div_ai_lungeAttackInit(s32 dividend, s32 divisor) {
    R0 = (u32)dividend;
    R1 = (u32)divisor;
    swi_call(6);
    return R0;
}

/* Initialise a lunge attack: set velocity from the AI-version speed table,
 * orient it toward the target panel, and compute per-frame sub-pixel steps
 * via BIOS signed division. */
static void ai_lunge_attack_init(AIData *ai_data, BattleObject *battle_obj) {
    /* Clear the two step accumulators. */
    ST16((u32)(uintptr_t)battle_obj + LUNGE_STEP_X, 0);
    ST16((u32)(uintptr_t)battle_obj + LUNGE_STEP_Y, 0);

    /* Lunge speed indexed by the AI version nibble (×4 for u32 array). */
    u32 speed = LD32(A_byte_8110E0C
                     + (ai_data->Version_16 << 2));
    battle_obj->XVelocity = speed;
    battle_obj->YVelocity = speed;

    /* --- X axis --- */
    u8 cur_x = battle_obj->PanelX;
    u8 tgt_x = LD8((u32)(uintptr_t)battle_obj + LUNGE_TARGET_X);
    s32 dx   = tgt_x - cur_x;

    s32 xv = battle_obj->XVelocity;
    if (dx < 0)
        xv = -xv;
    battle_obj->XVelocity = xv;

    u32 step_x = bios_div_ai_lungeAttackInit(dx * LUNGE_X_SCALE, xv);
    ST16((u32)(uintptr_t)battle_obj + LUNGE_STEP_X, step_x);

    /* --- Y axis --- */
    u8 cur_y = battle_obj->PanelY;
    u8 tgt_y = LD8((u32)(uintptr_t)battle_obj + LUNGE_TARGET_Y);
    s32 dy   = tgt_y - cur_y;

    s32 yv = battle_obj->YVelocity;
    if (dy < 0)
        yv = -yv;
    battle_obj->YVelocity = yv;

    u32 step_y = bios_div_ai_lungeAttackInit(dy * LUNGE_Y_SCALE, yv);
    ST16((u32)(uintptr_t)battle_obj + LUNGE_STEP_Y, step_y);
}

/* ai_lungeAttackInit(r4 = ai_data, r5 = battle_obj) → preserved r4-r7, clobbers r0-r3, nzcv. */
Next ai_lungeAttackInit(void) {
    ai_lunge_attack_init(G(AIData, R4), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setObjectToArmAnchorPos_8110D18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 arm_x, arm_y, updater_link, arm_extra; } call_getBattleArmPositionMaybe_8018810_result;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result call_getBattleArmPositionMaybe_8018810(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result){ R0, R1, R5, R6 };
}

typedef struct { u32 spawned_object; } call_sub_80E8124_result;
/* register form: generated wrapper: battle_spawnObject6B_linkRelated_80E8124 has no typed C interface yet */
static inline call_sub_80E8124_result call_sub_80E8124(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnObject6B_linkRelated_80E8124);
    return (call_sub_80E8124_result){ R3 };
}

/* Move a battle object's buster-shot anchor to its current tile.
 *
 * Reads the object's identity (name ID, alliance, facing) and asks the shared
 * "arm position" routine where the anchor sits. The fixed-point anchor
 * (x << 16, y << 16) is then handed to the position updater, which also
 * returns the new object's spawn result.
 *
 * The caller's values (slots A, B and C) are not changed by this routine;
 * they are passed in and returned unchanged for the adapter to write back,
 * because the guest calls below overwrite them.
 */

/* Anchor part of a battle object that this caller asks about. */
enum { ANCHOR_PART_SLOT = 5 };

typedef struct {
    u32 spawn_result;
    u32 caller_slot_c;
    u32 caller_slot_a;
    u32 caller_slot_b;
} ArmAnchorResult;

static ArmAnchorResult update_object_arm_position(BattleObject *object,
                                                  u32 caller_slot_c,
                                                  u32 caller_slot_a,
                                                  u32 caller_slot_b)
{
    u32 name_id  = object->NameID;
    u32 alliance = object->Alliance;
    u32 facing   = object->DirectionFlip;

    call_getBattleArmPositionMaybe_8018810_result anchor =
        call_getBattleArmPositionMaybe_8018810(name_id, ANCHOR_PART_SLOT, alliance, facing);

    call_sub_80E8124_result spawn =
        call_sub_80E8124(anchor.arm_x << 16, 0, anchor.arm_y << 16, 0, anchor.updater_link);

    ArmAnchorResult out;
    out.spawn_result  = spawn.spawned_object;
    out.caller_slot_c = caller_slot_c;
    out.caller_slot_a = caller_slot_a;
    out.caller_slot_b = caller_slot_b;
    return out;
}

/* battle_setObjectToArmAnchorPos_8110D18(battle object) -> spawn result, object unchanged, callee-saved values preserved */
Next battle_setObjectToArmAnchorPos_8110D18(void) {
    u32 object_addr = R5;
    ArmAnchorResult out = update_object_arm_position(G(BattleObject, object_addr), R4, R6, R7);
    R3 = out.spawn_result;
    R4 = out.caller_slot_c;
    R5 = object_addr;
    R6 = out.caller_slot_a;
    R7 = out.caller_slot_b;
    RETURN_TO_CALLER();
}

/* ── object_hasNextXPanelProperty ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5, r6; } call_convertXYToPanelXY_800E258_result_object_hasNextXPanelProperty;
/* register form: generated wrapper: convertXYToPanelXY_800E258 has no typed C interface yet */
static inline call_convertXYToPanelXY_800E258_result_object_hasNextXPanelProperty call_convertXYToPanelXY_800E258_object_hasNextXPanelProperty(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(convertXYToPanelXY_800E258);
    return (call_convertXYToPanelXY_800E258_result_object_hasNextXPanelProperty){ R0, R1, R5, R6 };
}

typedef struct { u32 r0, r3; } call_object_getPanelParameters_result_object_hasNextXPanelProperty;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_object_hasNextXPanelProperty call_object_getPanelParameters_object_hasNextXPanelProperty(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_object_hasNextXPanelProperty){ R0, R3 };
}

/* Check whether the panel one X-velocity-step ahead of the battle object
 * has any property flagged by the ROM-resident mask 0x3800000.
 * Returns 1 if any masked bits are set, 0 otherwise. */
static u32 object_hasNextXPanelProperty_impl(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    /* World-space X = position + velocity (the "next" panel along X) */
    u32 target_x = LD32(object_addr + oBattleObject_X)
                 + object->XVelocity;
    u32 target_y = LD32(object_addr + oBattleObject_Y);

    /* Convert world coordinates to a panel (col, row) */
    call_convertXYToPanelXY_800E258_result_object_hasNextXPanelProperty panel =
        call_convertXYToPanelXY_800E258_object_hasNextXPanelProperty(target_x, target_y);

    /* Fetch that panel's parameter word */
    call_object_getPanelParameters_result_object_hasNextXPanelProperty params =
        call_object_getPanelParameters_object_hasNextXPanelProperty(panel.r0, panel.r1);

    /* AND with the literal-pool mask and test for any set bits */
    return (params.r0 & 0x3800000u) ? 1u : 0u;
}

/* object_hasNextXPanelProperty(r5 = battle object ptr) -> r0 = 0 or 1 */
Next object_hasNextXPanelProperty(void) {
    R0 = object_hasNextXPanelProperty_impl(R5);
    RETURN_TO_CALLER();
}

/* ── ai_checkNextPanelFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5, r6; } call_convertXYToPanelXY_800E258_result;
/* register form: generated wrapper: convertXYToPanelXY_800E258 has no typed C interface yet */
static inline call_convertXYToPanelXY_800E258_result call_convertXYToPanelXY_800E258(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(convertXYToPanelXY_800E258);
    return (call_convertXYToPanelXY_800E258_result){ R0, R1, R5, R6 };
}

typedef struct { u32 r0, r3; } call_object_getPanelParameters_result_ai_checkNextPanelFlags;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_ai_checkNextPanelFlags call_object_getPanelParameters_ai_checkNextPanelFlags(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_ai_checkNextPanelFlags){ R0, R3 };
}

/* Bits of the panel-parameter word that mark a panel as occupied
 * (literal pool word read at 0x8110DB0). */
#define PANEL_FLAG_MASK 0x03800000u

/* Result of the check plus the registers the original leaves behind:
 * r5 and r7 are pushed/popped around the calls, so they come out unchanged. */
typedef struct {
    u32 result; /* 1 if the panel ahead is blocked, 0 otherwise */
    u32 obj;    /* battle object pointer (r5) */
    u32 r7;     /* preserved r7 */
} CheckNextPanelResult;

/* Look at the panel an object is about to move onto (current X, Y plus Y
 * velocity) and report whether its parameters have any of PANEL_FLAG_MASK set.
 * The original also loads the object's Z into r2 for convertXYToPanelXY, but
 * that helper's contract only takes x and y, so it is not forwarded here. */
static CheckNextPanelResult check_next_panel(BattleObject *obj, u32 r7) {
    u32 x = LD32((uintptr_t)obj + oBattleObject_X);
    u32 y = LD32((uintptr_t)obj + oBattleObject_Y) + obj->YVelocity;

    call_convertXYToPanelXY_800E258_result panel =
        call_convertXYToPanelXY_800E258(x, y);
    call_object_getPanelParameters_result_ai_checkNextPanelFlags params =
        call_object_getPanelParameters_ai_checkNextPanelFlags(panel.r0, panel.r1);

    CheckNextPanelResult out;
    out.result = (params.r0 & PANEL_FLAG_MASK) != 0 ? 1u : 0u;
    out.obj = (uintptr_t)obj;
    out.r7 = r7;
    return out;
}

/* ai_checkNextPanelFlags(r5 = battle object) -> r0 = 1 if the next panel is
 * blocked, else 0. r5 and r7 end as they entered. */
Next ai_checkNextPanelFlags(void) {
    CheckNextPanelResult res = check_next_panel(G(BattleObject, R5), R7);
    R0 = res.result;
    R5 = res.obj;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_refreshCollisionRegionOnPanelChange ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_object_setCollisionRegion_result_battle_refreshCollisionRegionOnPanelChange;
/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline call_object_setCollisionRegion_result_battle_refreshCollisionRegionOnPanelChange call_object_setCollisionRegion_battle_refreshCollisionRegionOnPanelChange(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
    return (call_object_setCollisionRegion_result_battle_refreshCollisionRegionOnPanelChange){ R1 };
}

/* Battle object fields holding the panel the collision region was last built on. */
#define OBJ_PREV_PANEL_X 0x82
#define OBJ_PREV_PANEL_Y 0x83

/* If the object's current panel differs from the one its collision region was built
 * for, remember the new panel and rebuild the region (region type 1).
 * Returns the value the caller should see in r1: object_setCollisionRegion's result
 * after a rebuild, otherwise the panel Y that was just loaded. */
static u32 refresh_collision_region(u32 object) {
    u32 panelX = LD8(object + oBattleObject_PanelX);
    u32 panelY = LD8(object + oBattleObject_PanelY);
    u32 prevX = LD8(object + OBJ_PREV_PANEL_X);
    u32 prevY = LD8(object + OBJ_PREV_PANEL_Y);

    if (panelX == prevX && panelY == prevY)
        return panelY;                          /* region already matches the panel */

    ST8(object + OBJ_PREV_PANEL_X, panelX);
    ST8(object + OBJ_PREV_PANEL_Y, panelY);
    return call_object_setCollisionRegion_battle_refreshCollisionRegionOnPanelChange(1, object).r1;
}

/* battle_refreshCollisionRegionOnPanelChange(r5 = battle object) -> r1 */
Next battle_refreshCollisionRegionOnPanelChange(void) {
    R1 = refresh_collision_region(R5);
    RETURN_TO_CALLER();
}

/* ── battle_applyGuardStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_battle_applyGuardStatus(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r0, r2, r3, r7; bool c, v; } call_GetPositiveSignedRNG_result_battle_applyGuardStatus;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_battle_applyGuardStatus call_GetPositiveSignedRNG_battle_applyGuardStatus(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_battle_applyGuardStatus){ R0, R2, R3, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Guard reaction on a battle object (r5 = object pointer):
 * - set the "guarding" and "cannot slide" status flags on it,
 * - roll a random number, keep the low two bits, and store that in the
 *   object's extra-var slot 2 (its guard-related state).
 * Returns the stored roll. Flags: n/z come from the masked roll (the final
 * `ands`); c/v stay as GetPositiveSignedRNG left them, since `ands`
 * preserves them. */
static u32 apply_guard_status(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    call_object_setFlag1_battle_applyGuardStatus(OBJECT_FLAGS_GUARD, object_addr);
    call_object_setFlag1_battle_applyGuardStatus(OBJECT_FLAGS_CANNOT_SLIDE, object_addr);

    u32 roll = call_GetPositiveSignedRNG_battle_applyGuardStatus().r0 & 3;
    ST32(object_addr + oBattleObject_ExtraVars + 8, roll);
    return roll;
}

/* battle_applyGuardStatus(r5 = object) -> r0 = roll (0..3), r1 = 3, nz c v */
Next battle_applyGuardStatus(void) {
    u32 roll = apply_guard_status(R5);

    R0 = roll;
    R1 = 3;                       /* the and-mask the original leaves in r1 */
    SET_FLAGS_NZ(roll);           /* c/v unchanged, as after the RNG call */
    RETURN_TO_CALLER();
}

/* ── ai_scriptDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_ai_scriptDispatch(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

#define AI_GATE_MASK  0xA000u

/* register form: jump-table dispatch via bx r1; callee leaves R1, R5, R8-R12 */
static u32 dispatch_ai_script(u32 target, u32 script_id) {
    R0 = script_id;
    GUEST_CALL_ADDR(target);
    return R1;
}

/* Run the AI script indicated by the object's ScriptId byte, unless the
 * 0xA000 gate flag is already set on the object (in which case R1 = 0xA000). */
static u32 run_ai_script(u32 r5, u32 r6_addr) {
    AIState *r6 = G(AIState, r6_addr);
    u32 flag = call_object_getFlag_ai_scriptDispatch(r5);
    if (flag & AI_GATE_MASK)
        return AI_GATE_MASK;

    u32 script_id = r6->ScriptId;
    u32 target    = LD32(A_off_8110EAC + script_id);
    return dispatch_ai_script(target, script_id);
}

/* ai_scriptDispatch(r5 = object, r6 = AI state) -> r1; r4 and r6 come back as
 * they were (the original pushes and pops them around the script it calls) */
Next ai_scriptDispatch(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R1 = run_ai_script(R5, R6);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackGuardStrike ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_ai_attackGuardStrike(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7; } call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_ai_attackGuardStrike;
/* register form: generated wrapper: FindBattleActorsWithNonzeroParam_ReturnCountAndSum has no typed C interface yet */
static inline call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_ai_attackGuardStrike call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_ai_attackGuardStrike(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(FindBattleActorsWithNonzeroParam_ReturnCountAndSum);
    return (call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_ai_attackGuardStrike){ R0, R1, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setAttack0_result_ai_attackGuardStrike;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_ai_attackGuardStrike call_object_setAttack0_ai_attackGuardStrike(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_ai_attackGuardStrike){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI action: the opponent has guarded, so prepare a guard-strike counter.
 *
 * r4 = AIData block (its game-version byte selects the timing tables)
 * r5 = battle object taking the action
 * r6 = AI state block (script id / sub-state get reset at the end)
 * r7 = AI attack vars (step timer / attack duration / target object ptr)
 *
 * Returns the r1 and r5 the original leaves behind. Both come from the
 * last callee on each path: FindBattleActors... when a target was already
 * found, object_setAttack0's r1 on the setup path (r5 survives both calls).
 */
typedef struct { u32 r1; u32 r5; } AiGuardStrikeResult;

static AiGuardStrikeResult ai_attack_guard_strike(AIData *ai_data, BattleObject *battle_obj,
                                                  AIState *ai_state, AIAttackVars *attack_vars)
{
    /* Clear the extra var slot and mark the object as guarding. */
    ST32((uintptr_t)battle_obj + oBattleObject_ExtraVars + 0xC, 0);
    call_object_setFlag1_ai_attackGuardStrike(OBJECT_FLAGS_GUARD, (uintptr_t)battle_obj);

    /* Look for actors carrying the strike mark: field 0x6C == 0x67.
     * r0 comes back as the match count. */
    call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_ai_attackGuardStrike scan =
        call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_ai_attackGuardStrike(0x6C, 0x67, 0x6C, (uintptr_t)battle_obj);

    u32 out_r1;
    if (scan.r0 != 0) {
        /* A target is already lined up; just fall through to the state reset. */
        out_r1 = scan.r1;
    } else {
        /* No target yet: arm the strike with this version's timings and
         * remember the object (its target link field lives at +0x74). */
        u32 version = ai_data->Version_16;

        attack_vars->StepTimer = LD8(A_byte_8110E40 + version);
        attack_vars->AttackDuration = LD8(A_byte_8110E48 + version);
        attack_vars->TargetObjectPtr = scan.r5 + 0x74;

        call_object_setAttack0_result_ai_attackGuardStrike attack = call_object_setAttack0_ai_attackGuardStrike(0xA, scan.r5);
        out_r1 = attack.r1;
    }

    /* Reset the AI state: script 0, sub-state 0. */
    ai_state->ScriptId = 0;
    ST16((uintptr_t)ai_state + oAIState_SubState, 0);

    AiGuardStrikeResult out = { out_r1, scan.r5 };
    return out;
}

/* ai_attackGuardStrike(r4 = AIData, r5 = battle object, r6 = AI state,
 *                      r7 = AI attack vars, r10 passthrough)
 *   -> r1, r5 (as left by the last callee); flags are clobbered. */
Next ai_attackGuardStrike(void) {
    AiGuardStrikeResult out = ai_attack_guard_strike(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R1 = out.r1;
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── ai_tryActionElsePickAdjacentPanel_8110F8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 handled, detail, object; } call_sub_8110FA2_result;
/* register form: generated wrapper: battle_checkPanelFlagsByState_8110FA2 has no typed C interface yet */
static inline call_sub_8110FA2_result call_sub_8110FA2(u32 object) {
    R5 = object;
    GUEST_CALL(battle_checkPanelFlagsByState_8110FA2);
    return (call_sub_8110FA2_result){ R0, R1, R5 };
}

typedef struct { u32 result, detail; } call_sub_8110FF4_result;
/* register form: generated wrapper: ai_pickAdjacentNeighborPanel has no typed C interface yet */
static inline call_sub_8110FF4_result call_sub_8110FF4(u32 object) {
    R5 = object;
    GUEST_CALL(ai_pickAdjacentNeighborPanel);
    return (call_sub_8110FF4_result){ R0, R1 };
}

/* ai_tryActionElsePickAdjacentPanel_8110F8C — update step that tries two subroutines in turn.
 *
 * battle_checkPanelFlagsByState_8110FA2 runs first; if it reports success (nonzero handled flag)
 * we stop there. Otherwise ai_pickAdjacentNeighborPanel runs as a fallback, using the object
 * pointer that battle_checkPanelFlagsByState_8110FA2 left behind (the callee updates it).
 * Either way the caller's kept registers are restored, and the result/detail pair carries
 * the result of whichever subroutine ran last. */

typedef struct {
    u32 result;   /* result of the last subroutine that ran */
    u32 detail;   /* detail of the last subroutine that ran */
    u32 object;   /* the object pointer the caller passed in, unchanged */
    u32 kept_a, kept_b, kept_c;   /* caller's kept values, unchanged */
} PanelActionResult;

static PanelActionResult ai_tryActionElsePickAdjacentPanel_body(u32 object,
                                                                u32 kept_a,
                                                                u32 kept_b,
                                                                u32 kept_c) {
    PanelActionResult out;

    call_sub_8110FA2_result flags = call_sub_8110FA2(object);
    if (flags.handled != 0) {
        /* The flag check handled the object; report its result. */
        out.result = flags.handled;
        out.detail = flags.detail;
    } else {
        /* The flag check did nothing; run the neighbor fallback on the object it left behind. */
        call_sub_8110FF4_result neighbor = call_sub_8110FF4(flags.object);
        out.result = neighbor.result;
        out.detail = neighbor.detail;
    }

    out.object = object;
    out.kept_a = kept_a;
    out.kept_b = kept_b;
    out.kept_c = kept_c;
    return out;
}

/* ai_tryActionElsePickAdjacentPanel_8110F8C(object) -> result, detail (last subroutine's), kept values preserved */
Next ai_tryActionElsePickAdjacentPanel_8110F8C(void) {
    PanelActionResult res = ai_tryActionElsePickAdjacentPanel_body(R5, R4, R6, R7);
    R0 = res.result;
    R1 = res.detail;
    R4 = res.kept_a;
    R5 = res.object;
    R6 = res.kept_b;
    R7 = res.kept_c;
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelFlagsByState_8110FA2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_sub_8110FA2;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_8110FA2 call_GetAllianceDependentPanelParamArgs_sub_8110FA2(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_sub_8110FA2){ R2, R3 };
}

typedef struct { u32 r0, r1, r3; } call_panelFlagCheck_8015D80_result_sub_8110FA2;
/* register form: generated wrapper: panelFlagCheck_8015D80 has no typed C interface yet */
static inline call_panelFlagCheck_8015D80_result_sub_8110FA2 call_panelFlagCheck_8015D80_sub_8110FA2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(panelFlagCheck_8015D80);
    return (call_panelFlagCheck_8015D80_result_sub_8110FA2){ R0, R1, R3 };
}

/* battle_checkPanelFlagsByState_8110FA2 — panel-flag lookup for one battle object.
 *
 * r5 is the battle object. The word at ExtraVars+8 selects one of four
 * per-state parameter tables; that table (passed in r4), the object's panel
 * coordinates and the alliance-dependent panel parameters are handed to
 * panelFlagCheck_8015D80, whose r0/r1 results are this function's result.
 * r4-r7 are callee-saved for our caller: the original pushes them (plus its
 * return address) and pops them at the end, reusing its own r4 to carry the
 * table pointer into the callee. */

typedef struct { u32 r0, r1, r5; } PanelFlagResult;

static PanelFlagResult panel_flags_for_object(u32 obj, u32 returnAddr)
{
    PanelFlagResult result;

    /* register form: the original spills r4-r7 and its return address to the
       guest stack (push {r4-r7,lr}) and pops them on return, because its own
       r4 doubles as panelFlagCheck_8015D80's argument register; guest-register
       save/restore around the wrapper calls cannot be expressed in plain C. */
    SP -= 20;
    ST32(SP + 0, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, returnAddr);

    /* ExtraVars+8 picks the parameter table for the object's current state. */
    u32 tableIndex = LD32(obj + (oBattleObject_ExtraVars + 8));
    /* register form: the table pointer lives in guest r4 across both calls. */
    R4 = LD32(A_off_8110FC4 + tableIndex * 4);

    u32 panelX = LD8(obj + oBattleObject_PanelX);
    u32 panelY = LD8(obj + oBattleObject_PanelY);

    /* Alliance-dependent panel parameters (table base in r3, object in r5). */
    call_GetAllianceDependentPanelParamArgs_result_sub_8110FA2 alliance =
        call_GetAllianceDependentPanelParamArgs_sub_8110FA2(A_byte_8111020, obj);

    call_panelFlagCheck_8015D80_result_sub_8110FA2 check =
        call_panelFlagCheck_8015D80_sub_8110FA2(panelX, panelY,
                                    alliance.r2, alliance.r3,
                                    R4, obj);

    result.r0 = check.r0;
    result.r1 = check.r1;

    /* register form: pop {r4-r7,pc} — hand the caller's registers back. */
    R7 = LD32(SP + 12);
    R6 = LD32(SP + 8);
    R5 = LD32(SP + 4);
    R4 = LD32(SP + 0);
    SP += 20;

    result.r5 = R5;    /* preserved by the original's push/pop */
    return result;
}

/* battle_checkPanelFlagsByState_8110FA2(r5 = battle object, lr = return address) -> r0 r1 r5 */
Next battle_checkPanelFlagsByState_8110FA2(void) {
    PanelFlagResult result = panel_flags_for_object(R5, LR);
    R0 = result.r0;
    R1 = result.r1;
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── ai_pickAdjacentNeighborPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 paramWord;   /* param word of the alliance's panel-effect entry */
    u32 argsAddr;    /* args pointer of the alliance's panel-effect entry */
} call_GetAllianceDependentPanelParamArgs_result_ai_pickAdjacentNeighborPanel;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_pickAdjacentNeighborPanel call_GetAllianceDependentPanelParamArgs_ai_pickAdjacentNeighborPanel(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_pickAdjacentNeighborPanel){ R2, R3 };
}

typedef struct {
    u32 pickedPanelX;   /* panel column chosen by the random neighbour pick */
    u32 pickedPanelY;   /* panel row chosen by the random neighbour pick */
    u32 pickExtra;      /* second result word of the picker (not named by its summary) */
} call_panelFlagCheck_8015D80_result_ai_pickAdjacentNeighborPanel;
/* register form: generated wrapper: panelFlagCheck_8015D80 has no typed C interface yet */
static inline call_panelFlagCheck_8015D80_result_ai_pickAdjacentNeighborPanel call_panelFlagCheck_8015D80_ai_pickAdjacentNeighborPanel(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(panelFlagCheck_8015D80);
    return (call_panelFlagCheck_8015D80_result_ai_pickAdjacentNeighborPanel){ R0, R1, R3 };
}

/* ai_pickAdjacentNeighborPanel: looks up the panel under the AI object,
 * fetches the alliance-dependent parameter entry, then runs the filtered
 * neighbour-panel pick. The adapter restores the saved register it preserves. */

typedef struct {
    u32 pickedPanelX;
    u32 pickedPanelY;
    u32 pickExtra;
} PanelPick_ai_pickAdjacentNeighborPanel;

static PanelPick_ai_pickAdjacentNeighborPanel pick_adjacent_neighbor_panel(BattleObject *obj, u32 objAddr) {
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;

    /* Parameter entry for this object's alliance. */
    call_GetAllianceDependentPanelParamArgs_result_ai_pickAdjacentNeighborPanel entry =
        call_GetAllianceDependentPanelParamArgs_ai_pickAdjacentNeighborPanel(A_byte_8111020, objAddr);

    /* Run the neighbour pick with the entry's param word and args pointer and the flag table. */
    call_panelFlagCheck_8015D80_result_ai_pickAdjacentNeighborPanel check =
        call_panelFlagCheck_8015D80_ai_pickAdjacentNeighborPanel(panelX, panelY, entry.paramWord,
                                    entry.argsAddr, A_byte_8111014, objAddr);

    PanelPick_ai_pickAdjacentNeighborPanel pick = { check.pickedPanelX, check.pickedPanelY, check.pickExtra };
    return pick;
}

Next ai_pickAdjacentNeighborPanel(void) {
    u32 savedR4 = R4;
    PanelPick_ai_pickAdjacentNeighborPanel pick = pick_adjacent_neighbor_panel(G(BattleObject, R5), R5);
    R4 = savedR4;
    R0 = pick.pickedPanelX;
    R1 = pick.pickedPanelY;
    R3 = pick.pickExtra;
    RETURN_TO_CALLER();
}

/* ── ai_sweepAttackDispatch ── */
/* register form: the handler is reached through a jump table, and the original keeps
 * r4-r7 (the AI's object pointers) intact across it, whatever the handler does to them.
 * r0/r1 enter the handler holding the table offset and the handler address. */
static void call_sweep_attack_handler(u32 stepOffset, u32 handler) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    R0 = stepOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
}

/* Run the current step of the sweep attack: highlight the panels, then the
 * follow-up step, then leave the attack state after a delay. */
static void dispatch_sweep_attack(u32 attackVars_addr) {
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    /* byte offset into the handler table (0, 4 or 8) */
    u32 stepOffset = attackVars->HitElement;
    u32 handler = LD32(A_off_8111230 + stepOffset);

    call_sweep_attack_handler(stepOffset, handler);
}

/* ai_sweepAttackDispatch(r7 = AI attack vars) */
Next ai_sweepAttackDispatch(void) {
    dispatch_sweep_attack(R7);
    RETURN_TO_CALLER();
}

/* ── battleAiChooseScript ── */
/* Byte in the battle object that this routine checks and resets
 * (presumably advanced elsewhere, once per AI action). */
#define AI_SCRIPT_COUNTER_OFFSET 0x67

enum {
    AI_COUNTER_LIMIT   = 4,
    };

/* Choose the AI's next script: normally the default one, but once the object's
 * counter reaches the limit, reset it and switch to the other script.
 * Returns the counter value after the choice. */
static u32 choose_ai_script(u32 object, u32 aiState_addr) {
    AIState *aiState = G(AIState, aiState_addr);
    u32 counter = LD8(object + AI_SCRIPT_COUNTER_OFFSET);

    if (counter >= AI_COUNTER_LIMIT) {
        counter = 0;
        ST8(object + AI_SCRIPT_COUNTER_OFFSET, counter);
        aiState->ScriptId = AI_SCRIPT_WAIT;
    } else {
        aiState->ScriptId = AI_SCRIPT_ATTACK;
    }
    return counter;
}

/* battleAiChooseScript(r5 = battle object, r6 = AI state) -> r1 = counter */
Next battleAiChooseScript(void) {
    R1 = choose_ai_script(R5, R6);
    RETURN_TO_CALLER();
}

/* ── ai_setRandomPanelTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r6, r7; bool c, v; } call_sub_8015C48_result;
/* register form: generated wrapper: battle_pickRandomAllianceFilteredPanel_8015C48 has no typed C interface yet */
static inline call_sub_8015C48_result call_sub_8015C48(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_pickRandomAllianceFilteredPanel_8015C48);
    return (call_sub_8015C48_result){ R0, R1, R2, R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_GetRNG_result;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result call_GetRNG(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets from r5 of the target data written here */
#define TARGET_VARIANT_OFFSET 0x64   /* random value 0..3 */
#define TARGET_PANEL_X_OFFSET 0x65
#define TARGET_PANEL_Y_OFFSET 0x66

typedef struct {
    u32 x;   /* 0 if no panel was found */
    u32 y;
} TargetPanel;

/* Pick a target panel through battle_pickRandomAllianceFilteredPanel_8015C48. If one is found, record it along with
 * a random variant number (0..3). Returns the panel as battle_pickRandomAllianceFilteredPanel_8015C48 gave it. */
static TargetPanel set_random_panel_target(u32 ai) {
    call_sub_8015C48_result found = call_sub_8015C48(ai);
    TargetPanel panel = { found.r0, found.r1 };

    if (panel.x != 0) {
        ST8(ai + TARGET_PANEL_X_OFFSET, panel.x);
        ST8(ai + TARGET_PANEL_Y_OFFSET, panel.y);
        ST8(ai + TARGET_VARIANT_OFFSET, call_GetRNG().r0 & 3);
    }
    return panel;
}

/* ai_setRandomPanelTarget(r5 = AI data) -> r0 = panel X (0 if none), r1 = panel Y;
 * r2/r3 are left as the last callee set them. */
Next ai_setRandomPanelTarget(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;   /* battle_pickRandomAllianceFilteredPanel_8015C48 overwrites these */
    TargetPanel panel = set_random_panel_target(R5);
    R0 = panel.x;
    R1 = panel.y;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_resetAttackTimerAheadPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 facing_multiplier; } call_object_getFrontDirection_result_ai_resetAttackTimerAheadPanel;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_resetAttackTimerAheadPanel call_object_getFrontDirection_ai_resetAttackTimerAheadPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_resetAttackTimerAheadPanel){ R0 };
}

/* Number of panels ahead of the object that are targeted */
#define PANELS_AHEAD 3

typedef struct {
    u32 x;
    u32 y;
} PanelPos;

/* Find the panel three spaces in front of the object (same row), and clear the
 * attack timer if that panel's X coordinate is not zero.
 * object_addr is the object's guest address, which the getFrontDirection call needs. */
static PanelPos reset_attack_timer_ahead_panel(u32 object_addr, BattleObject *object, AIAttackVars *attackVars) {
    u32 facing_multiplier = call_object_getFrontDirection_ai_resetAttackTimerAheadPanel(object_addr).facing_multiplier;
    PanelPos target;

    target.x = object->PanelX + PANELS_AHEAD * facing_multiplier;
    target.y = object->PanelY;

    if (target.x != 0)
        attackVars->TimerOrCycles = 0;

    return target;
}

/* ai_resetAttackTimerAheadPanel(r5 = battle object, r7 = attack vars)
 * -> r0 = target panel X, r1 = target panel Y */
Next ai_resetAttackTimerAheadPanel(void) {
    PanelPos target = reset_attack_timer_ahead_panel(R5, G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = target.x;
    R1 = target.y;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomOffRowPanelForIndex_8111750 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_ai_pickRandomOffRowPanelFromOffsets_result;
/* register form: generated wrapper: ai_pickRandomOffRowPanelFromOffsets has no typed C interface yet */
static inline call_ai_pickRandomOffRowPanelFromOffsets_result call_ai_pickRandomOffRowPanelFromOffsets(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(ai_pickRandomOffRowPanelFromOffsets);
    return (call_ai_pickRandomOffRowPanelFromOffsets_result){ R0, R1 };
}

/* Pick a random off-row panel using the offset list selected by listIndex
 * from PanelOffsetListsPointerTable. The other arguments go straight through
 * to the picker, and its r0/r1 results are returned. */
static call_ai_pickRandomOffRowPanelFromOffsets_result pick_off_row_panel_from_list(
        u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 listIndex, u32 object, u32 arg6) {
    u32 offsetList = LD32(A_PanelOffsetListsPointerTable + listIndex * 4);

    return call_ai_pickRandomOffRowPanelFromOffsets(arg0, arg1, arg2, arg3,
                                                    offsetList, object, arg6);
}

/* ai_pickRandomOffRowPanelForIndex_8111750(r0-r3, r4 = offset list index, r5, r6) -> r0, r1 */
Next ai_pickRandomOffRowPanelForIndex_8111750(void) {
    u32 listIndex = R4;
    call_ai_pickRandomOffRowPanelFromOffsets_result panel =
        pick_off_row_panel_from_list(R0, R1, R2, R3, listIndex, R5, R6);
    R0 = panel.r0;
    R1 = panel.r1;
    R4 = listIndex; /* r4 is preserved: it held the list pointer only for the call */
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackStep ── */
/* Jump table at off_8111A14: one handler per AI attack step (HitElement).
 * The handlers are called with r0 = HitElement (and r1 = their own address,
 * exactly as the original's "ldr r1, [table,r0]" leaves it); they run with
 * the caller's r5/r6/r7/r10 still live and produce this function's outputs
 * (r1, r5, r8-r12) themselves, so nothing is passed back through C. */

/* register form: indirect dispatch through the attack-step jump table; no
 * wrapper covers the four possible targets, and the call must see the
 * caller's live registers (r5/r6/r7/r10) untouched. */
static void ai_attack_step_call_target(u32 target, u32 hitElement) {
    R0 = hitElement;
    R1 = target;
    GUEST_CALL_ADDR(target);
}

/* Read the AI attack vars' current step and jump to its handler. */
static void ai_dispatchAttackStep_dispatch(AIAttackVars *attackVars) {
    u32 hitElement = attackVars->HitElement;
    u32 target = LD32(A_off_8111A14 + hitElement);
    ai_attack_step_call_target(target, hitElement);
}

/* ai_dispatchAttackStep(r7 = AI attack vars; r5/r6/r10 pass through to the
 * handler) -> r1 r5 r8 r9 r10 r11 r12 all left by the chosen handler. */
Next ai_dispatchAttackStep(void) {
    ai_dispatchAttackStep_dispatch(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_commitMoveAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; bool z, n; } call_object_canMove_result_ai_commitMoveAttack;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_ai_commitMoveAttack call_object_canMove_ai_commitMoveAttack(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_ai_commitMoveAttack){ R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result_ai_commitMoveAttack;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_ai_commitMoveAttack call_object_checkPanelParameters_ai_commitMoveAttack(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_ai_commitMoveAttack){ R0, R2, R3, R4, R5 };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_ai_commitMoveAttack;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_ai_commitMoveAttack call_object_reservePanel_ai_commitMoveAttack(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_ai_commitMoveAttack){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_ai_commitMoveAttack(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

void set_attack_velocity(u32 battle_obj, u32 attack_vars);
/* generated wrapper: battle_setAIAttackVelocity_8111B06 calls its typed function set_attack_velocity directly (C values, no guest registers) */
static inline void call_sub_8111B06(u32 battle_obj, u32 attack_vars) {
    set_attack_velocity(battle_obj, attack_vars);
}

typedef struct { u32 r1, r5; } call_sub_8111A72_result;
/* register form: generated wrapper: battle_attackUpdateOnHitFrame_8111A72 has no typed C interface yet */
static inline call_sub_8111A72_result call_sub_8111A72(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_attackUpdateOnHitFrame_8111A72);
    return (call_sub_8111A72_result){ R1, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_exitAttackState_result_ai_commitMoveAttack;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_commitMoveAttack call_object_exitAttackState_ai_commitMoveAttack(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_commitMoveAttack){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result values the original leaves in r1 and r5. On the success path r5 can be
 * replaced by battle_attackUpdateOnHitFrame_8111A72; on the failure paths r5 is the object, unchanged. */
typedef struct {
    u32 r1;
    u32 r5;
} AiCommitResult;

/* Give up on the planned move: clear the AI vars' HasMoved flag and leave the
 * attack state. The original passes r0 = 0 as well, but object_exitAttackState
 * only reads r5/r6/r7. r5 itself is preserved by that callee. */
static AiCommitResult abandon_move_attack(u32 obj, u32 aux, u32 atk_addr) {
    AIAttackVars *atk = G(AIAttackVars, atk_addr);
    AiCommitResult out;
    atk->HasMoved = 0;
    out.r1 = call_object_exitAttackState_ai_commitMoveAttack(obj, aux, atk_addr).r1;
    out.r5 = obj;
    return out;
}

/* Commit the AI object's planned move and start its attack. */
static AiCommitResult commit_move_attack(u32 obj_addr, u32 aux, u32 atk_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIAttackVars *atk = G(AIAttackVars, atk_addr);
    /* The object must be able to move at all. */
    if (call_object_canMove_ai_commitMoveAttack(obj_addr).z)
        return abandon_move_attack(obj_addr, aux, atk_addr);

    u32 targetX    = atk->TargetPanelX;
    u32 targetY    = atk->TargetPanelY;
    u32 attackParm = LD32(atk_addr + oAIAttackVars_AiAttackParam);
    u32 panelFlags = atk->PanelParamFlags2;

    /* The target panel must still accept the move. */
    if (call_object_checkPanelParameters_ai_commitMoveAttack(targetX, targetY, attackParm, panelFlags).r0 == 0)
        return abandon_move_attack(obj_addr, aux, atk_addr);

    /* Commit the move: stage the object onto the target panel and reserve it,
     * locking it in place (cannot slide) for the attack. */
    obj->FuturePanelX = targetX;
    obj->FuturePanelY = targetY;
    call_object_reservePanel_ai_commitMoveAttack(targetX, targetY, obj_addr);
    call_object_setFlag1_ai_commitMoveAttack(OBJECT_FLAGS_CANNOT_SLIDE, obj_addr);

    /* Play the attack animation and record the element of the incoming hit. */
    obj->CurAnim = 1;
    atk->AttackBoost2 = 0x10;
    ST16(atk_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_START);

    /* Fire the attack; battle_attackUpdateOnHitFrame_8111A72 may hand back a different object pointer. */
    call_sub_8111B06(obj_addr, atk_addr);
    call_sub_8111A72_result after = call_sub_8111A72(obj_addr, atk_addr);

    AiCommitResult out;
    out.r1 = after.r1;
    out.r5 = after.r5;
    return out;
}

/* ai_commitMoveAttack(r5 = object, r6 = aux state, r7 = AI attack vars)
 * -> r1, r5; r6 and r7 come back as they were (the original pushes and pops
 * r4, r6, r7; object_exitAttackState on the give-up path changes them) */
Next ai_commitMoveAttack(void) {
    u32 saved_r6 = R6, saved_r7 = R7;
    AiCommitResult out = commit_move_attack(R5, R6, R7);
    R1 = out.r1;
    R5 = out.r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_attackUpdateOnHitFrame_8111A72 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 frameParams, frameAux2, frameAux3; bool c, v; } call_sprite_getFrameParameters_result_sub_8111A72;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_8111A72 call_sprite_getFrameParameters_sub_8111A72(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_8111A72){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 stepValue, objectAddr; } call_battleObject_performMovementStep_8111A8C_result;
/* register form: generated wrapper: battleObject_performMovementStep_8111A8C has no typed C interface yet */
static inline call_battleObject_performMovementStep_8111A8C_result call_battleObject_performMovementStep_8111A8C(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battleObject_performMovementStep_8111A8C);
    return (call_battleObject_performMovementStep_8111A8C_result){ R1, R5 };
}

/* Bit of the sprite frame parameters that marks the frame where the object attacks. */
enum { FRAME_PARAM_ATTACK_FRAME = 0x80 };

typedef struct {
    u32 stepValue;      /* movement step result (the attack-frame mask when no attack ran) */
    u32 objectAddr;     /* the battle object, as returned by the movement step */
    u32 attackVarsAddr; /* the AI attack vars, left unchanged */
} AttackStepResult;

/* AI attack update for a battle object.
 *
 * On the sprite frame flagged as the attack frame, the object switches to the
 * attack animation, the hit element is recorded in the AI attack vars and the
 * regular movement step runs. Otherwise nothing happens and the object and
 * the attack vars pass through unchanged.
 * The addresses are the guest addresses of the same two structures, needed
 * for the calls of the game functions. */
static AttackStepResult battle_object_attack_update(BattleObject *object, AIAttackVars *attackVars,
                                                    u32 objectAddr, u32 attackVarsAddr) {
    u32 frameParams = call_sprite_getFrameParameters_sub_8111A72(objectAddr).frameParams;

    if (!(frameParams & FRAME_PARAM_ATTACK_FRAME))
        return (AttackStepResult){ .stepValue = FRAME_PARAM_ATTACK_FRAME, .objectAddr = objectAddr,
                                   .attackVarsAddr = attackVarsAddr };

    /* Attacking frame: switch to the attack animation and record the element
     * (the original writes one halfword: hit element, then attack element cleared). */
    object->CurAnim = CUR_ANIM_SETTLE;
    attackVars->HitElement = AI_ATTACK_STEP_NEXT_STEP;
    attackVars->AttackElement = 0;

    call_battleObject_performMovementStep_8111A8C_result step =
        call_battleObject_performMovementStep_8111A8C(objectAddr, attackVarsAddr);
    return (AttackStepResult){ .stepValue = step.stepValue, .objectAddr = step.objectAddr,
                               .attackVarsAddr = attackVarsAddr };
}

/* battle_attackUpdateOnHitFrame_8111A72(r5 = battle object, r7 = AI attack vars) -> r1 r5 r7 */
Next battle_attackUpdateOnHitFrame_8111A72(void) {
    AttackStepResult result = battle_object_attack_update(G(BattleObject, R5), G(AIAttackVars, R7), R5, R7);
    R1 = result.stepValue;
    R5 = result.objectAddr;
    R7 = result.attackVarsAddr;
    RETURN_TO_CALLER();
}

/* ── battleObject_performMovementStep_8111A8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 object, panelScratch; } call_object_setPanelsFromCoordinates_result_battleObject_performMovementStep_8111A8C;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battleObject_performMovementStep_8111A8C call_object_setPanelsFromCoordinates_battleObject_performMovementStep_8111A8C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battleObject_performMovementStep_8111A8C){ R5, R6 };
}

typedef struct { u32 collisionResult, facingScratch, collisionData, collisionPanelsScratch, panelScratch; } call_object_updateCollisionPanels_result_battleObject_performMovementStep_8111A8C;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battleObject_performMovementStep_8111A8C call_object_updateCollisionPanels_battleObject_performMovementStep_8111A8C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battleObject_performMovementStep_8111A8C){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 reserveScratch; } call_object_removePanelReserve_result_battleObject_performMovementStep_8111A8C;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battleObject_performMovementStep_8111A8C call_object_removePanelReserve_battleObject_performMovementStep_8111A8C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battleObject_performMovementStep_8111A8C){ R3 };
}

void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_performMovementStep_8111A8C(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 set_collision_panels_to_current(u32 object);
/* generated wrapper: object_setCollisionPanelsToCurrent calls its typed function set_collision_panels_to_current directly (C values, no guest registers) */
static inline void call_object_setCollisionPanelsToCurrent_battleObject_performMovementStep_8111A8C(u32 object) {
    set_collision_panels_to_current(object);
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battleObject_performMovementStep_8111A8C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 flagsResult, collisionData; } call_object_setFlag1_result_battleObject_performMovementStep_8111A8C;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battleObject_performMovementStep_8111A8C call_object_setFlag1_battleObject_performMovementStep_8111A8C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battleObject_performMovementStep_8111A8C){ R1, R2 };
}

enum {
    WALK_ANIM_STEP_TIMER = 4,   /* step timer value at which the walk animation starts */
    OBJECT_FLAG_MOVE_PENDING = 0x40  /* flag cleared once the move is committed */
};

typedef struct {
    u32 result;   /* collision / flag-update result left for the caller */
    u32 object;   /* the object address as the callees leave it */
} MovementStepResult;

/* Advance a battle object by one movement step:
 *   - apply velocity to X/Y,
 *   - sync panel data at the charge-cycle milestone,
 *   - set the walk animation at step 4,
 *   - decrement the step timer; if it expires, commit the move,
 *     clear the pending-move flag, set the "currently moving" flag, and mark
 *     the attack as having moved. */
static MovementStepResult battleObject_performMovementStep(BattleObject *object, AIAttackVars *aiVars) {
    u32 objectAddr = (u32)(uintptr_t)object;
    MovementStepResult out;
    out.object = objectAddr;

    /* Move by velocity (full 32-bit coordinates, the member is only the low half) */
    u32 *xCoord = (u32 *)&object->X;
    *xCoord += object->XVelocity;
    u32 *yCoord = (u32 *)&object->Y;
    *yCoord += object->YVelocity;

    /* At the charge-cycle boundary, recalculate which panels the object occupies */
    u16 stepTimer = aiVars->StepTimer;
    u16 chargeCycles = aiVars->ChargeCycles;
    if (stepTimer == chargeCycles) {
        out.object = call_object_setPanelsFromCoordinates_battleObject_performMovementStep_8111A8C(objectAddr).object;
        out.result = call_object_updateCollisionPanels_battleObject_performMovementStep_8111A8C(objectAddr).collisionResult;
    } else {
        out.result = chargeCycles;
    }

    /* Switch to the walking animation at the right step */
    stepTimer = aiVars->StepTimer;
    if (stepTimer == WALK_ANIM_STEP_TIMER) {
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
    }

    /* Decrement the step timer; non-negative means the move is still in progress */
    s32 decremented = stepTimer - 1;
    aiVars->StepTimer = decremented;
    if (decremented >= 0) {
        return out;
    }

    /* Timer expired: commit the future panel as the current one */
    u32 panelX = object->FuturePanelX;
    object->PanelX = panelX;
    u32 panelY = object->FuturePanelY;
    object->PanelY = panelY;

    out.object = objectAddr;
    call_object_removePanelReserve_battleObject_performMovementStep_8111A8C(panelX, panelY, objectAddr);
    call_object_setCoordinatesFromPanels_battleObject_performMovementStep_8111A8C(objectAddr);
    call_object_setCollisionPanelsToCurrent_battleObject_performMovementStep_8111A8C(objectAddr);
    call_object_clearFlag_battleObject_performMovementStep_8111A8C(OBJECT_FLAG_MOVE_PENDING, objectAddr);
    out.result = call_object_setFlag1_battleObject_performMovementStep_8111A8C(1 << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, objectAddr).flagsResult;

    aiVars->HasMoved = 1;
    /* original stores a halfword over HitElement/AttackElement */
    aiVars->HitElement = AI_ATTACK_STEP_INTRO;
    aiVars->AttackElement = 0;

    return out;
}

/* battleObject_performMovementStep_8111A8C(r5 = object, r7 = aiVars) -> r1, r5 */
Next battleObject_performMovementStep_8111A8C(void) {
    MovementStepResult res = battleObject_performMovementStep(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = res.result;
    R5 = res.object;
    RETURN_TO_CALLER();
}

/* ── ai_animEndResetAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 FrameParams, TileIndex, AttrByte; bool c, v; } call_sprite_getFrameParameters_result_ai_animEndResetAttack;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_ai_animEndResetAttack call_sprite_getFrameParameters_ai_animEndResetAttack(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_ai_animEndResetAttack){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bit in the frame parameters that is set on the animation's end frame. */
enum { FRAME_END_FLAG = 0x80 };

/* When the object's current animation reaches its end frame, reset the AI attack
 * state: back to the idle animation, restart the step timer from the attack
 * duration, and set the hit element to normal. */
static void anim_end_reset_attack(BattleObject *obj, AIAttackVars *vars) {
    u32 frameParams = call_sprite_getFrameParameters_ai_animEndResetAttack((uintptr_t)obj).FrameParams;

    if ((frameParams & FRAME_END_FLAG) == 0)
        return;

    obj->CurAnim = 0;
    vars->StepTimer = vars->AttackDuration;
    /* the 16-bit element store covers HitElement (low byte) and AttackElement (high byte) */
    vars->HitElement = AI_ATTACK_STEP_MOVE;
    vars->AttackElement = AI_ATTACK_STEP_MOVE >> 8;
}

/* ai_animEndResetAttack(battle object, AI attack vars) -> output register */
Next ai_animEndResetAttack(void) {
    anim_end_reset_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = FRAME_END_FLAG;  /* the original always leaves the end-frame flag here */
    RETURN_TO_CALLER();
}

/* ── battle_setAIAttackVelocity_8111B06 ── */
/* Set the AI attack movement: zero velocities, write step timer and charge cycles,
 * then compute per-axis velocity as (fixed_speed / 16) * panel_delta when the
 * target panel differs from the current one on that axis. */
void set_attack_velocity(u32 battle_obj_addr, u32 attack_vars_addr) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    AIAttackVars *attack_vars = G(AIAttackVars, attack_vars_addr);
    /* Clear both velocity fields */
    battle_obj->XVelocity = 0;
    battle_obj->YVelocity = 0;

    /* Step timer = 0x10, charge cycles = 0x10 >> 1 = 8 */
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_VELOCITY_STEP;
    attack_vars->ChargeCycles = 8;

    /* Y axis: velocity = (0x180000 / 0x10) * (target_y - current_y) */
    u32 delta_y = attack_vars->TargetPanelY
                - battle_obj->PanelY;
    if (delta_y != 0) {
        u32 speed_y = 0x180000u / 0x10u;  /* = 0x18000 fixed-point */
        battle_obj->YVelocity = speed_y * delta_y;
    }

    /* X axis: velocity = (0x280000 / 0x10) * (target_x - current_x) */
    u32 delta_x = attack_vars->TargetPanelX
                - battle_obj->PanelX;
    if (delta_x != 0) {
        u32 speed_x = 0x280000u / 0x10u;  /* = 0x28000 fixed-point */
        battle_obj->XVelocity = speed_x * delta_x;
    }
}

/* battle_setAIAttackVelocity_8111B06(r5 = battle object, r7 = AI attack vars) -> void */
Next battle_setAIAttackVelocity_8111B06(void) {
    set_attack_velocity(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchHitElementAttack_8111B4A ── */
/*
 * AI attack dispatcher (ai_dispatchHitElementAttack_8111B4A).
 *
 * An AI attack in progress carries a "hit element" byte in the attacker's AI
 * vars at r7.  This routine reads that byte, uses it as a byte offset into the
 * handler table at off_8111B5C, and calls the matching handler with the rest
 * of the AI register state (r2/r5/r7/r10) passed straight through.  Whatever
 * the handler leaves in r1/r5/r8-r12 is exactly what the callers of this
 * routine observe as its result, so those registers are simply left in place.
 */

/* Register form: the handler is reached through a jump table (the original's
 * "ldr r1, [r1,r0]; mov lr, pc; bx r1"), so there is no typed wrapper for it.
 * It is entered with the attacker's AI state in r2/r5/r7/r10, the hit element
 * byte in r0 and — as the original happens to leave it — the handler's own
 * table entry in r1.  Its r0 is a clobber here, so the return value is unused. */
static u32 call_hit_element_handler(u32 handler, u32 element, u32 r2, u32 r5, u32 r7, u32 r10) {
    R0 = element;
    R1 = handler;
    R2 = r2;
    R5 = r5;
    R7 = r7;
    R10 = r10;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Read the attacker's hit element and call its handler.  The handler's results
 * in r1/r5/r8-r12 stay in the guest registers for the caller. */
static void dispatch_hit_element_handler_sub_8111B4A(u32 r2, u32 r5, AIAttackVars *r7, u32 r10) {
    u32 element = r7->HitElement;
    u32 handler = LD32(A_off_8111B5C + element);   /* table indexed by byte offset */
    call_hit_element_handler(handler, element, r2, r5, (u32)(uintptr_t)r7, r10);
}

/* inputs: r2 r5 r7 r10 lr -> outputs: r1 r5 r8 r9 r10 r11 r12 */
Next ai_dispatchHitElementAttack_8111B4A(void) {
    dispatch_hit_element_handler_sub_8111B4A(R2, R5, G(AIAttackVars, R7), R10);
    RETURN_TO_CALLER();
}

/* ── ai_beginChargeAttack_8111B70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 FlagsWord; u32 Aux; } call_object_setFlag1_result_sub_8111B70;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_8111B70 call_object_setFlag1_sub_8111B70(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_8111B70){ R1, R2 };
}

/* Charge timer length in AI cycles. */
enum { CHARGE_ATTACK_CYCLES = 30 };

/* Boss AI: begin charging an attack.
 * Switches the battle object to animation 4, sets the charge timer to 30
 * cycles, marks the object's charge flag, and records hit element 4 in the
 * AI attack variables. Returns the flags word object_setFlag1 left behind. */
static u32 ai_begin_charge(BattleObject *object, AIAttackVars *attack_vars)
{
    object->CurAnim = CUR_ANIM_DESPAWN;
    attack_vars->ChargeCycles = CHARGE_ATTACK_CYCLES;

    call_object_setFlag1_result_sub_8111B70 set =
        call_object_setFlag1_sub_8111B70(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, (uintptr_t)object);

    /* The original's 16-bit store at offset 0 covers HitElement (low byte)
     * and AttackElement (high byte); written as two byte stores, low first. */
    attack_vars->HitElement = AI_ATTACK_STEP_START;
    attack_vars->AttackElement = AI_ATTACK_STEP_START >> 8;
    return set.FlagsWord;
}

/* ai_beginChargeAttack_8111B70(r5 = battle object, r7 = AI attack vars, lr) -> r1
 * r1 is whatever object_setFlag1 leaves behind; flags are clobbered freely. */
Next ai_beginChargeAttack_8111B70(void) {
    R1 = ai_begin_charge(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_resetAnimOnFrameFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Frame parameter bit that marks an animation's reset frame. */
enum { FRAME_PARAM_RESET_FLAG = 0x80 };

typedef struct { u32 frameParams, tileIndex, attributeByte; bool c, v; } call_sprite_getFrameParameters_result_ai_resetAnimOnFrameFlag;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_ai_resetAnimOnFrameFlag call_sprite_getFrameParameters_ai_resetAnimOnFrameFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_ai_resetAnimOnFrameFlag){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reset the object's current animation and clear the hit element when the
 * animation just finished on its "reset" frame (bit 7 of the frame parameters).
 * object_addr is the object's guest address, used only to query its frame. */
static void ai_resetAnimOnFrameFlag_impl(u32 object_addr, BattleObject *object, AIAttackVars *aiVars) {
    call_sprite_getFrameParameters_result_ai_resetAnimOnFrameFlag frame =
        call_sprite_getFrameParameters_ai_resetAnimOnFrameFlag(object_addr);

    if (frame.frameParams & FRAME_PARAM_RESET_FLAG) {
        object->CurAnim = 0;
        /* One 16-bit store of AI_ATTACK_STEP_MOVE at HitElement: the low byte goes
         * to HitElement and the high byte to AttackElement, in that order. */
        aiVars->HitElement = AI_ATTACK_STEP_MOVE & 0xFF;
        aiVars->AttackElement = AI_ATTACK_STEP_MOVE >> 8;
    }
}

/* ai_resetAnimOnFrameFlag(r5 = battle object, r7 = AI attack vars) -> r1 = 0x80 */
Next ai_resetAnimOnFrameFlag(void) {
    ai_resetAnimOnFrameFlag_impl(R5, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = 0x80;
    RETURN_TO_CALLER();
}

/* ── ai_spawnFirstAttackVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_ai_attackSpawnVariant_result;
/* register form: generated wrapper: ai_attackSpawnVariant has no typed C interface yet */
static inline call_ai_attackSpawnVariant_result call_ai_attackSpawnVariant(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_attackSpawnVariant);
    return (call_ai_attackSpawnVariant_result){ R0, R1, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Attempt to spawn up to `count` attack variants by iterating through
 * variant slots 0..4, calling ai_attackSpawnVariant for each.
 * Clears the secondary attack-boost flag before starting.
 * All output registers (r1, r2, r5, r7, r8, r9, r10, r11, r12) are
 * left set by the final wrapper call to ai_attackSpawnVariant. */
static void ai_spawnFirstAttackVariant_body(u32 count, u32 r5, u32 r7_addr) {
    AIAttackVars *r7 = G(AIAttackVars, r7_addr);
    /* Reset the secondary attack-boost flag. */
    r7->AttackBoost2 = 0;

    /* Try each of 5 attack-variant slots. */
    for (u32 variant_idx = 0; variant_idx < 5; variant_idx++) {
        call_ai_attackSpawnVariant_result res =
            call_ai_attackSpawnVariant(variant_idx, r5, r7_addr);

        /* Non-zero return means a variant was actually spawned. */
        if (res.r0 != 0) {
            count--;
            if (count == 0)
                break;  /* All requested variants have been spawned. */
        }
    }
}

/* ai_spawnFirstAttackVariant(r0 = count, r5, r7 = AI vars, r10) ->
 *   r1 r2 r5 r7 r8 r9 r10 r11 r12 (all leftovers from the wrapper call) */
Next ai_spawnFirstAttackVariant(void) {
    ai_spawnFirstAttackVariant_body(R0, R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(u32 object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_attackSpawnVariant(u32 object) {
    return object_read_flags(object);
}

typedef struct { u32 r0, r1, r2, r5, r7; } call_ai_attackGetAlliancePanelRegion_result;
/* register form: generated wrapper: ai_attackGetAlliancePanelRegion has no typed C interface yet */
static inline call_ai_attackGetAlliancePanelRegion_result call_ai_attackGetAlliancePanelRegion(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(ai_attackGetAlliancePanelRegion);
    return (call_ai_attackGetAlliancePanelRegion_result){ R0, R1, R2, R5, R7 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_ai_attackSpawnVariant;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_ai_attackSpawnVariant call_GetPositiveSignedRNG_ai_attackSpawnVariant(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_ai_attackSpawnVariant){ R0, R2, R3, R7 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_attackSpawnVariant;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_attackSpawnVariant call_object_getFrontDirection_ai_attackSpawnVariant(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_attackSpawnVariant){ R0 };
}

typedef struct { u32 r1, r2, r5; } call_sub_80C579E_result;
/* register form: generated wrapper: battle_spawnType5ObjectFromSource_80C579E has no typed C interface yet */
static inline call_sub_80C579E_result call_sub_80C579E(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnType5ObjectFromSource_80C579E);
    return (call_sub_80C579E_result){ R1, R2, R5 };
}

#define AI_FLAG_ALLIANCE_PANEL  0xA000
#define SPAWN_DIR_SCALE         0x30000
#define SPAWN_Z_OFFSET          0xC0000
#define SPAWN_BUF_SIZE          0x18

typedef struct { u32 r0, r1, r2, r5; } SpawnVariantResult;

/* register form: BIOS SWI 6 (Div) computes R0/R1, leaves remainder in R1.
   Used to pick a random panel index from the region buffer. */
static u32 bios_div_remainder(u32 dividend, u32 divisor) {
    R0 = dividend;
    R1 = divisor;
    swi_call(6);
    return R1;
}

/* register form: call a panel-region variant through a jump-table address;
   callee reads R4 (buffer) and R5 (object), returns results in R0/R1/R2/R5. */
static SpawnVariantResult call_region_variant(u32 fn_addr, u32 buf, u32 obj) {
    R4 = buf;
    R5 = obj;
    GUEST_CALL_ADDR(fn_addr);
    SpawnVariantResult res = { R0, R1, R2, R5 };
    return res;
}

static SpawnVariantResult ai_attackSpawnVariant_compute(u32 index, u32 obj, u32 ai_vars) {
    /* register form: save R4, R6, R7, SP which are modified by helpers below */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7, saved_sp = SP;

    /* Allocate the panel-region buffer on the guest stack. */
    SP -= SPAWN_BUF_SIZE;
    u32 buf = SP;

    /* Resolve variant function pointer from the jump table. */
    u32 fn_addr = LD32(A_off_8111C74 + (index << 2));

    /* Check whether the object carries the alliance-panel flag. */
    u32 flag = call_object_getFlag_ai_attackSpawnVariant(obj);

    /* Obtain the enemy panel region through the alliance call or the variant table. */
    SpawnVariantResult region;
    if (flag & AI_FLAG_ALLIANCE_PANEL) {
        call_ai_attackGetAlliancePanelRegion_result r =
            call_ai_attackGetAlliancePanelRegion(buf, obj);
        region = (SpawnVariantResult){ r.r0, r.r1, r.r2, r.r5 };
    } else {
        region = call_region_variant(fn_addr, buf, obj);
    }

    /* No valid region means failure: return r0=0 with the callee's r1, r2, r5. */
    if (region.r0 == 0) {
        /* register form: restore preserved state before early return */
        R4 = saved_r4; R6 = saved_r6; R7 = saved_r7; SP = saved_sp;
        return region;
    }

    /* Pick a random panel from the region buffer using the positive RNG and BIOS Div. */
    u32 region_count = region.r0;
    call_GetPositiveSignedRNG_ai_attackSpawnVariant();
    /* register form: read RNG dividend left in R0 by GetPositiveSignedRNG wrapper */
    u32 remainder = bios_div_remainder(R0, region_count);
    u32 panel_byte = LD8(buf + remainder);

    /* Pack (upper nibble << 11) | (low 3 bits << 8) | step_timer into an attack ID. */
    u32 upper = panel_byte >> 4;
    u32 lower = (panel_byte << 29) >> 29;
    u32 attack_id = (((upper << 8) | lower) << 8) + 0x28;
    attack_id = (attack_id << 8) | LD8(ai_vars + oAIAttackVars_StepTimer);

    /* Compute spawn position ahead of the battle object. */
    u32 dir = call_object_getFrontDirection_ai_attackSpawnVariant(region.r5).r0;
    u32 x = LD32(region.r5 + oBattleObject_X) + SPAWN_DIR_SCALE * dir;
    u32 y = LD32(region.r5 + oBattleObject_Y);
    u32 z = LD32(region.r5 + oBattleObject_Z) + SPAWN_Z_OFFSET;

    /* Read damage and panel-choose callback from the AI attack variables. */
    u32 damage   = LD32(ai_vars + oAIAttackVars_Damage);
    u32 panel_cb = LD32(ai_vars + oAIAttackVars_PanelChooseCallback);

    /* Spawn the attack variant at the chosen panel. */
    call_sub_80C579E_result spawn =
        call_sub_80C579E(x, y, z, attack_id, region.r5, damage, panel_cb);

    /* register form: restore preserved state */
    R4 = saved_r4; R6 = saved_r6; R7 = saved_r7; SP = saved_sp;

    SpawnVariantResult result = { 1, spawn.r1, spawn.r2, spawn.r5 };
    return result;
}

/* ai_attackSpawnVariant(r0 = variant index, r5 = battle object, r7 = AI attack vars)
 * -> r0 (0 = failure, 1 = success), r1, r2, r5 = spawn/region data.
 * r4, r6, r7 preserved. */
Next ai_attackSpawnVariant(void) {
    SpawnVariantResult res = ai_attackSpawnVariant_compute(R0, R5, R7);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── ai_setClosestEnemyPanelTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r7; } call_battleObject_findClosestEnemyBattleObject_80103F8_result_ai_setClosestEnemyPanelTarget;
/* register form: generated wrapper: battleObject_findClosestEnemyBattleObject_80103F8 has no typed C interface yet */
static inline call_battleObject_findClosestEnemyBattleObject_80103F8_result_ai_setClosestEnemyPanelTarget call_battleObject_findClosestEnemyBattleObject_80103F8_ai_setClosestEnemyPanelTarget(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_findClosestEnemyBattleObject_80103F8);
    return (call_battleObject_findClosestEnemyBattleObject_80103F8_result_ai_setClosestEnemyPanelTarget){ R0, R4, R5, R7 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_ai_setClosestEnemyPanelTarget;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_setClosestEnemyPanelTarget call_GetAllianceDependentPanelParamArgs_ai_setClosestEnemyPanelTarget(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_setClosestEnemyPanelTarget){ R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_object_checkPanelParameters_result_ai_setClosestEnemyPanelTarget;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_ai_setClosestEnemyPanelTarget call_object_checkPanelParameters_ai_setClosestEnemyPanelTarget(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_ai_setClosestEnemyPanelTarget){ R0, R1, R2, R3, R4, R5 };
}

/* Sets the AI's closest-enemy panel target. Returns success/failure in r0 and
 * the packed y-coord shift in r1; r2/r5/r7 are left by the callee wrappers. */
typedef struct { u32 r0, r1; } ai_target_result;

static ai_target_result ai_setClosestEnemyPanelTarget_body(u32 r4, u32 r5_addr, u32 r7) {
    BattleObject *r5 = G(BattleObject, r5_addr);
    /* Flip alliance to find the opposing team */
    u32 enemy_alliance = r5->Alliance ^ 1;

    /* Locate the nearest enemy battle object */
    call_battleObject_findClosestEnemyBattleObject_80103F8_result_ai_setClosestEnemyPanelTarget found =
        call_battleObject_findClosestEnemyBattleObject_80103F8_ai_setClosestEnemyPanelTarget(enemy_alliance, r5_addr);
    u32 enemy = found.r0;

    /* Read the enemy's current panel coordinates (byte at +0x12 = x, +0x13 = y) */
    u32 panel_x = LD8(enemy + 0x12);
    u32 panel_y = LD8(enemy + 0x13);

    /* Get alliance-dependent tolerance/param for the panel validity check */
    call_GetAllianceDependentPanelParamArgs_result_ai_setClosestEnemyPanelTarget params =
        call_GetAllianceDependentPanelParamArgs_ai_setClosestEnemyPanelTarget(A_off_8111D70, found.r5);

    /* Verify the enemy's panel is a legal target position */
    call_object_checkPanelParameters_result_ai_setClosestEnemyPanelTarget check =
        call_object_checkPanelParameters_ai_setClosestEnemyPanelTarget(panel_x, panel_y, params.r2, params.r3);

    if (check.r0 == 0) {
        ai_target_result fail = { 0, check.r1 };
        return fail;
    }

    /* Valid target: pack x | (y << 4) into the attack-target byte */
    ST8(r4, panel_x | (panel_y << 4));

    /* Store enemy panel x as the attack-boost parameter */
    ST8(found.r7 + oAIAttackVars_AttackBoost2, panel_x);

    ai_target_result ok = { 1, panel_y << 4 };
    return ok;
}

/* ai_setClosestEnemyPanelTarget: r4 r5 r7 r10 -> r0 r1 r2 r5 r7 */
Next ai_setClosestEnemyPanelTarget(void) {
    ai_target_result result = ai_setClosestEnemyPanelTarget_body(R4, R5, R7);
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── ai_beginNewTurn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result; bool z, n; } call_battle_ResetObjectActionState_80165B8_result;
/* register form: generated wrapper: battle_ResetObjectActionState_80165B8 has no typed C interface yet */
static inline call_battle_ResetObjectActionState_80165B8_result call_battle_ResetObjectActionState_80165B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ResetObjectActionState_80165B8);
    return (call_battle_ResetObjectActionState_80165B8_result){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Start of turn for an AI-controlled object: reset the turn counter to 1 and
 * clear the object's current action state. (battle_object = battle object, ai_state = AI state) */
static void ai_begin_new_turn(AIState *ai_state, u32 battle_object) {
    /* 16-bit store covering TurnCounter (0x04) and AttackCounter (0x05): the header
     * has no u16 member at 0x04, so the width is kept through a u16 view of TurnCounter. */
    *(u16 *)&ai_state->TurnCounter = 1;
    call_battle_ResetObjectActionState_80165B8(battle_object);
}

Next ai_beginNewTurn(void) {
    ai_begin_new_turn(G(AIState, R6), R5);
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelAtObjectOffset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_battle_checkPanelAtObjectOffset;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_checkPanelAtObjectOffset call_GetAllianceDependentPanelParamArgs_battle_checkPanelAtObjectOffset(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_checkPanelAtObjectOffset){ R2, R3 };
}

typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_battle_checkPanelAtObjectOffset;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_checkPanelAtObjectOffset call_object_checkPanelParameters_battle_checkPanelAtObjectOffset(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_checkPanelAtObjectOffset){ R0, R4, R5 };
}

/* Result of battle_checkPanelAtObjectOffset: the coordinates that were checked
 * (x forced to 0 when the check fails) plus the side results that
 * object_checkPanelParameters leaves behind in r4/r5. */
typedef struct {
    u32 x;   /* -> r0 */
    u32 y;   /* -> r1 */
    u32 r4;  /* -> r4 */
    u32 r5;  /* -> r5 */
} check_panel_at_object_offset_result;

/* Check the panel at (object's panel x + x_offset, object's panel y) against the
 * alliance-dependent panel rules. Reports the checked x on success, 0 on failure. */
static check_panel_at_object_offset_result check_panel_at_object_offset(u32 x_offset, u32 object_addr)
{
    BattleObject *object = G(BattleObject, object_addr);
    u32 x = x_offset + object->PanelX;
    u32 y = object->PanelY;

    /* Panel rules that depend on which side owns the object. */
    call_GetAllianceDependentPanelParamArgs_result_battle_checkPanelAtObjectOffset rules =
        call_GetAllianceDependentPanelParamArgs_battle_checkPanelAtObjectOffset(A_byte_8111F60, object_addr);

    call_object_checkPanelParameters_result_battle_checkPanelAtObjectOffset check =
        call_object_checkPanelParameters_battle_checkPanelAtObjectOffset(x, y, rules.r2, rules.r3);

    check_panel_at_object_offset_result out;
    if (check.r0 != 0)
        out.x = x;
    else
        out.x = 0;
    out.y = y;
    out.r4 = check.r4;
    out.r5 = check.r5;
    return out;
}

Next battle_checkPanelAtObjectOffset(void) {
    check_panel_at_object_offset_result res = check_panel_at_object_offset(R0, R5);
    R0 = res.x;
    R1 = res.y;
    R4 = res.r4;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── ai_checkFrontPanelSide ── */
/* Bit set in a panel's parameters for the back (blue) half of the field.
 * An alliance value of 1 is scaled by this same bit. */
#define PANEL_SIDE_BIT 0x20

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 direction; } call_object_getFrontDirection_result_ai_checkFrontPanelSide;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_checkFrontPanelSide call_object_getFrontDirection_ai_checkFrontPanelSide(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_checkFrontPanelSide){ R0 };
}

/* Returns the status flags word of the panel at the given coordinates. */
u32 get_panel_parameters(u32 object, u32 extra);

/* Check whether the panel in front of an object lies on the object's own side
 * of the field. The panel's side is encoded in PANEL_SIDE_BIT of its panel
 * parameters (set = back/blue half, clear = front/red half); the object's
 * alliance value holds the same encoding scaled by PANEL_SIDE_BIT. The result
 * is 0 when the two match (the panel is on the object's own side), else 1.
 * The flags are those a compare of side_bit with own_bit leaves behind.
 * side_mask is the PANEL_SIDE_BIT constant the original keeps in its scratch
 * operand register on every path. */
typedef struct {
    u32 result;     /* 0 = own side, 1 = other side */
    u32 panel_attr; /* panel parameters & PANEL_SIDE_BIT */
    u32 side_bit;   /* compared with own_bit, for the adapter's flag setting */
    u32 own_bit;
    u32 side_mask;  /* PANEL_SIDE_BIT, left in the mask operand */
} FrontPanelCheck;

/* object_addr is the guest address the direction call takes; obj is the same
 * object as a typed pointer for the field reads. */
static FrontPanelCheck check_front_panel_side(u32 object_addr, BattleObject *obj) {
    FrontPanelCheck out;

    /* Direction the object faces, then the panel that lies in front of it. */
    u32 facing = call_object_getFrontDirection_ai_checkFrontPanelSide(object_addr).direction;
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 attr = get_panel_parameters(facing + panel_x, panel_y);

    u32 side_bit = attr & PANEL_SIDE_BIT;
    u32 own_bit = obj->Alliance * PANEL_SIDE_BIT;

    if (side_bit == own_bit)
        out.result = 0;
    else
        out.result = 1;

    out.panel_attr = side_bit;
    out.side_bit = side_bit;
    out.own_bit = own_bit;
    out.side_mask = PANEL_SIDE_BIT;
    return out;
}

/* ai_checkFrontPanelSide(object) -> result, panel attr & PANEL_SIDE_BIT,
 * mask = PANEL_SIDE_BIT, flags = CMP of the two side bits. */
Next ai_checkFrontPanelSide(void) {
    FrontPanelCheck res = check_front_panel_side(R5, G(BattleObject, R5));
    R0 = res.result;
    R1 = res.panel_attr;
    R3 = res.side_mask;
    SET_FLAGS_CMP(res.side_bit, res.own_bit);
    RETURN_TO_CALLER();
}

/* ── battle_hasTwoOrMoreActorsWithParam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Filter arguments of the actor count call. */
enum {
    ACTOR_FILTER_KIND = 0x60,   /* first filter argument of the count call */
    ACTOR_PARAM_OFFSET = 0x73,  /* offset of the field tested for nonzero */
    ACTOR_FILTER_EXTRA = 0x78,  /* third filter argument of the count call */
    MIN_ACTORS_FOR_EFFECT = 2,  /* at least two matching actors trigger the effect */
};

/* Names of the result registers follow their use; r3, r4, r6 and r7 are not
 * fully known, so they are named by the role they play in this part. */
typedef struct {
    u32 matchCount, paramSum, scanCursor, actorSlot, object, lastMatch, lastValue;
} call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result;
/* register form: generated wrapper: FindBattleActorsWithNonzeroParam_ReturnCountAndSum has no typed C interface yet */
static inline call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(FindBattleActorsWithNonzeroParam_ReturnCountAndSum);
    return (call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result){ R0, R1, R3, R4, R5, R6, R7 };
}

typedef struct { u32 onEnemySide, frontPanelIndex, frontPanelInfo; } call_ai_checkFrontPanelSide_result;
/* register form: generated wrapper: ai_checkFrontPanelSide has no typed C interface yet */
static inline call_ai_checkFrontPanelSide_result call_ai_checkFrontPanelSide(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_checkFrontPanelSide);
    return (call_ai_checkFrontPanelSide_result){ R0, R1, R3 };
}

/* Result values of battle_hasTwoOrMoreActorsWithParam. */
typedef struct {
    u32 result, paramSum, scanCursor, object, lastMatch, lastValue;
} BattleTwoActorsResult;

/* Count the battle actors matching the filter. If there are at least two, return
 * the front-panel side check; otherwise return 0 as the result. The sum, cursor,
 * object, and last-match values carry over from the count call on the 0 path. */
static BattleTwoActorsResult battle_has_two_or_more_actors(u32 object) {
    BattleTwoActorsResult out;
    call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result scan =
        call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum(ACTOR_FILTER_KIND, ACTOR_PARAM_OFFSET, ACTOR_FILTER_EXTRA, object);

    out.paramSum = scan.paramSum;
    out.scanCursor = scan.scanCursor;
    out.object = scan.object;
    out.lastMatch = scan.lastMatch;
    out.lastValue = scan.lastValue;

    if ((s32)scan.matchCount < MIN_ACTORS_FOR_EFFECT) {
        out.result = 0;
        return out;
    }

    /* The original passes the object as it is after the count call, not the original input. */
    call_ai_checkFrontPanelSide_result front = call_ai_checkFrontPanelSide(scan.object);
    out.result = front.onEnemySide;
    out.paramSum = front.frontPanelIndex;
    out.scanCursor = front.frontPanelInfo;
    return out;
}

Next battle_hasTwoOrMoreActorsWithParam(void) {
    BattleTwoActorsResult res = battle_has_two_or_more_actors(R5);
    R0 = res.result;
    R1 = res.paramSum;
    R3 = res.scanCursor;
    R5 = res.object;
    R6 = res.lastMatch;
    R7 = res.lastValue;
    RETURN_TO_CALLER();
}

/* ── battleObject_tryUseSelectedChip_8111FAE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 selectedChip, spareA, spareB, chipSelected, object, resultIfUnused, chipParamsArg; } call_battle_getSelectedChipForUse_800ED90_result_battleObject_tryUseSelectedChip_8111FAE;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battleObject_tryUseSelectedChip_8111FAE call_battle_getSelectedChipForUse_800ED90_battleObject_tryUseSelectedChip_8111FAE(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battleObject_tryUseSelectedChip_8111FAE){ R0, R1, R2, R3, R5, R6, R7 };
}

u32 battle_get_chip_use_frame_counter(u32 toolkit);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battleObject_tryUseSelectedChip_8111FAE(void) {
    return battle_get_chip_use_frame_counter(A_eToolkit);
}

typedef struct { u32 chipActionState, spareC, spareD, object, spareE, spareF, spareG, spareH, spareI, spareJ, spareK; } call_somethingWriteChipParams_80126E4_result_battleObject_tryUseSelectedChip_8111FAE;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result_battleObject_tryUseSelectedChip_8111FAE call_somethingWriteChipParams_80126E4_battleObject_tryUseSelectedChip_8111FAE(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result_battleObject_tryUseSelectedChip_8111FAE){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 spareA, spareB; } call_object_setAttack0_result;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result call_object_setAttack0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result){ R1, R2 };
}

void decrement_chip_held_and_clear_chip(u32 object_addr);
/* generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 calls its typed function decrement_chip_held_and_clear_chip directly (C values, no guest registers) */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322_battleObject_tryUseSelectedChip_8111FAE(u32 object_addr) {
    decrement_chip_held_and_clear_chip(object_addr);
}

/* battleObject_tryUseSelectedChip_8111FAE: uses the selected chip when the battle state
 * allows it. The two saved arguments are restored on exit (push/pop in the original), and
 * the result is the "chip used" flag. */

#define CHIP_INDEX_MASK     0x1FFu  /* the selected chip index is the low 9 bits */
#define CHIP_USE_MIN_STATE  0x12C   /* battle state must be at least this (signed) */

typedef struct {
    u32 chipUsed;     /* returned as the result: 1 if a chip was used, else the callee's value */
    u32 keptArgA;     /* passed through: restored on every path */
    u32 keptArgB;     /* passed through: restored on every path */
    u32 object;       /* the battle object as the callees left it */
} TryUseResult;

static TryUseResult try_use_selected_chip(u32 savedArgA, u32 savedArgB, u32 currentObject) {
    call_battle_getSelectedChipForUse_800ED90_result_battleObject_tryUseSelectedChip_8111FAE sel =
        call_battle_getSelectedChipForUse_800ED90_battleObject_tryUseSelectedChip_8111FAE(currentObject, savedArgA, 0);

    /* Early exits return the callee's result and object, and restore the saved arguments. */
    TryUseResult out = { sel.resultIfUnused, savedArgA, savedArgB, sel.object };

    if (sel.chipSelected == 0)
        return out;

    u32 chip = sel.selectedChip & CHIP_INDEX_MASK;

    u32 stateUnk40 = call_battle_getStateUnk40_800A704_battleObject_tryUseSelectedChip_8111FAE();
    if ((s32)stateUnk40 < CHIP_USE_MIN_STATE)
        return out;

    /* Write the chip's parameters, set attack 0, then spend the chip from the held count. */
    call_somethingWriteChipParams_80126E4_result_battleObject_tryUseSelectedChip_8111FAE wrote =
        call_somethingWriteChipParams_80126E4_battleObject_tryUseSelectedChip_8111FAE(chip, sel.object, sel.chipParamsArg);
    call_object_setAttack0(wrote.chipActionState, wrote.object);
    call_battleObject_decrementChipHeldAndClearChip_800F322_battleObject_tryUseSelectedChip_8111FAE(wrote.object);

    out.chipUsed = 1;
    out.object = wrote.object;
    return out;
}

Next battleObject_tryUseSelectedChip_8111FAE(void) {
    TryUseResult res = try_use_selected_chip(R4, R6, R5);
    R0 = res.chipUsed;
    R4 = res.keptArgA;
    R6 = res.keptArgB;
    R5 = res.object;
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchHitElementStep_81120E4 ── */
/* AI attack post-hit step (ai_attackDispatchHitElementStep_81120E4).
 *
 * The attack's variable block records which element the attack connected
 * with, and that byte selects one of three follow-up handlers from a small
 * jump table (no element / charged line attack / exit the attack state after
 * a delay).  This function just loads the entry and runs it; the handler
 * works on the AI state that arrived in r5/r7/r10.
 *
 * r1, r5, r8-r12 after the call are whatever the handler left there, so they
 * are this function's outputs and must pass straight through. */

/* Register form: the call target comes from a jump table, and the handler's
 * r1/r5/r8-r12 results are this function's outputs -- they exist only in the
 * guest register file after the callee runs, so they cannot be routed through
 * C values.  Registers the original leaves alone on the way into the handler
 * are written back explicitly so the handler sees exactly the entry state. */
static void run_hit_element_handler_sub_81120E4(u32 varsAddr, u32 r5, u32 r10) {
    u32 element = LD8(varsAddr + oAIAttackVars_HitElement);
    /* Table is indexed with the raw byte (register offset, no scale). */
    u32 handler = LD32(A_off_81120F8 + element);

    R0 = element;   /* handler argument: the element that was hit */
    R1 = handler;   /* the original still holds the table entry in r1 */
    R5 = r5;        /* AI state the handlers operate on */
    R7 = varsAddr;
    R10 = r10;

    GUEST_CALL_ADDR(handler);
}

/* Typed view of ai_attackDispatchHitElementStep_81120E4: r5/r10 are the AI state pointers, r7 points at
 * the attack variable block.  The handler's r1/r5/r8-r12 are the outputs. */
static void attack_hit_element_step(u32 varsAddr, u32 r5, u32 r10) {
    run_hit_element_handler_sub_81120E4(varsAddr, r5, r10);
}

Next ai_attackDispatchHitElementStep_81120E4(void) {
    attack_hit_element_step(R7, R5, R10);
    RETURN_TO_CALLER();
}

/* ── ai_falzarAttackSpawnStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_falzarAttackSpawnStep;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_falzarAttackSpawnStep call_object_getFrontDirection_ai_falzarAttackSpawnStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_falzarAttackSpawnStep){ R0 };
}

typedef struct { u32 r1, r2, r3, r5; } call_battle_spawnObject66Linked_result;
/* register form: generated wrapper: battle_spawnObject66Linked has no typed C interface yet */
static inline call_battle_spawnObject66Linked_result call_battle_spawnObject66Linked(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnObject66Linked);
    return (call_battle_spawnObject66Linked_result){ R1, R2, R3, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_ai_falzarAttackSpawnStep;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_falzarAttackSpawnStep call_PlaySoundEffect_ai_falzarAttackSpawnStep(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_falzarAttackSpawnStep){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_ai_falzarAttackSpawnStep;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_ai_falzarAttackSpawnStep call_sprite_getFrameParameters_ai_falzarAttackSpawnStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_ai_falzarAttackSpawnStep){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* One tick of Falzar's attack spawn animation.
 * Advances the step timer; at tick 0x19 (25) it spawns a linked battle object
 * in the front-facing direction and plays two attack sounds. Then checks the
 * sprite frame's "hit-active" bit; if set, restarts the timer to the attack
 * duration and stamps hit element 8 (electric).
 * Returns the value left in r1 (always 0x80). */

static u32 falzar_attack_spawn_step(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    /* Advance the 16-bit step timer. */
    u16 timer = (u32)attack_vars->StepTimer + 1;
    attack_vars->StepTimer = timer;

    if (timer == 0x19) {
        /* Spawn tick: compute the front-panel position. */
        u32 direction = call_object_getFrontDirection_ai_falzarAttackSpawnStep((u32)(uintptr_t)battle_obj).r0;
        u32 panel_x   = battle_obj->PanelX;
        u32 spawn_x   = direction + panel_x;

        /* Gather spawn parameters from the attack-variables struct. */
        u32 step_idx  = attack_vars->AttackStepIndex;
        u32 boost     = (LD32((u32)(uintptr_t)attack_vars + oAIAttackVars_AttackBoost2) << 8) >> 8;
        u32 damage    = LD32((u32)(uintptr_t)attack_vars + oAIAttackVars_Damage);
        u32 callback  = attack_vars->PanelChooseCallback;

        call_battle_spawnObject66Linked_result spawn =
            call_battle_spawnObject66Linked(spawn_x, step_idx, 4, 0x80000,
                                           boost, (u32)(uintptr_t)battle_obj, damage, callback);

        /* Play Falzar's two attack sound effects (IDs 0x1A6 and 0x1A7). */
        call_PlaySoundEffect_result_ai_falzarAttackSpawnStep snd1 =
            call_PlaySoundEffect_ai_falzarAttackSpawnStep(0x1A6, spawn.r2);

        call_PlaySoundEffect_ai_falzarAttackSpawnStep(0x1A7, snd1.r2);
    }

    /* Check whether the sprite frame's hit-active bit is set. */
    call_sprite_getFrameParameters_result_ai_falzarAttackSpawnStep frame =
        call_sprite_getFrameParameters_ai_falzarAttackSpawnStep((u32)(uintptr_t)battle_obj);

    if (frame.r0 & 0x80) {
        u16 duration = attack_vars->AttackDuration;
        attack_vars->StepTimer = duration;
        ST16((u32)(uintptr_t)attack_vars + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
    }

    return 0x80;
}

/* ai_falzarAttackSpawnStep(r5=battle_obj, r7=attack_vars, r10) -> r1; r4, r6
 * and r7 come back as they were (the original pushes and pops r4 and r6 for the
 * whole function and r7 around battle_spawnObject66Linked, the call they carry
 * arguments to) */
Next ai_falzarAttackSpawnStep(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R1 = falzar_attack_spawn_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_runStateDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_tryStartChipAttack_8112600_result;
/* register form: generated wrapper: battleObject_tryStartChipAttack_8112600 has no typed C interface yet */
static inline call_battleObject_tryStartChipAttack_8112600_result call_battleObject_tryStartChipAttack_8112600(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battleObject_tryStartChipAttack_8112600);
    return (call_battleObject_tryStartChipAttack_8112600_result){ R0, R1, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* ai_runStateDispatch — AI tick for a battle object.
 *
 * First the object gets a chance to start a queued chip attack
 * (battleObject_tryStartChipAttack_8112600); if that reports success (r0 != 0)
 * the tick is over and its outputs (r1, r5, r8-r12) are this function's
 * outputs. Otherwise the object's AI state script takes over: the script id
 * byte at oAIState_ScriptId indexes the jump table at off_8112294
 * (battleObject_aiSetupCombatInit_81122A0 / ai_prepareTargetedAttack /
 * sub_811239A), and the chosen handler is tail-dispatched with the script id
 * in r0 and its own address in r1, everything else as the chip-attack call
 * left the registers. The dispatch's r4/r6 are saved and restored around both
 * calls, so they are preserved to the caller. */

/* register form: the handler address is read from the AI script jump table at
 * run time, so the call must go through GUEST_CALL_ADDR; r4-r12 reach the
 * handler exactly as the callee above left them (the original only saves
 * r4/r6 around the dispatch). */
static u32 run_ai_script_handler(u32 script_id, u32 handler)
{
    R0 = script_id;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

static void ai_runStateDispatch_body(u32 r4, u32 r5, u32 r6_addr, u32 r7)
{
    AIState *r6 = G(AIState, r6_addr);
    call_battleObject_tryStartChipAttack_8112600_result attack =
        call_battleObject_tryStartChipAttack_8112600(r4, r5, r7);
    if (attack.r0 != 0)
        return;                    /* chip attack started; outputs already in place */

    u32 script_id = r6->ScriptId;
    u32 handler = LD32(A_off_8112294 + script_id);
    run_ai_script_handler(script_id, handler);
}

Next ai_runStateDispatch(void)
{
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    ai_runStateDispatch_body(R4, R5, R6, R7);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_aiSetupCombatInit_81122A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battleObject_aiSetupCombatInit_81122A0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battle_randFilteredPanelXY_result;
/* register form: generated wrapper: battle_randFilteredPanelXY has no typed C interface yet */
static inline call_battle_randFilteredPanelXY_result call_battle_randFilteredPanelXY(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_randFilteredPanelXY);
    return (call_battle_randFilteredPanelXY_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_ensureAuxObject54_result;
/* register form: generated wrapper: battle_ensureAuxObject54 has no typed C interface yet */
static inline call_battle_ensureAuxObject54_result call_battle_ensureAuxObject54(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ensureAuxObject54);
    return (call_battle_ensureAuxObject54_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r2; bool c, v; } call_object_setAttack0_result_battleObject_aiSetupCombatInit_81122A0;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battleObject_aiSetupCombatInit_81122A0 call_object_setAttack0_battleObject_aiSetupCombatInit_81122A0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battleObject_aiSetupCombatInit_81122A0){ R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_clearAnimationAndFreeTimer_8112630 has no typed C interface yet */
static inline void call_battle_clearAnimationAndFreeTimer_8112630(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearAnimationAndFreeTimer_8112630);
}

typedef struct { u32 r0, r1; } call_sub_81124D4_result;
/* register form: generated wrapper: battle_getFrontPanelFlagsByAlliance_81124D4 has no typed C interface yet */
static inline call_sub_81124D4_result call_sub_81124D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getFrontPanelFlagsByAlliance_81124D4);
    return (call_sub_81124D4_result){ R0, R1 };
}

typedef struct { u32 r1; } call_ai_beginAttackB_result;
/* register form: generated wrapper: ai_beginAttackB has no typed C interface yet */
static inline call_ai_beginAttackB_result call_ai_beginAttackB(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_beginAttackB);
    return (call_ai_beginAttackB_result){ R1 };
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7; } call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_battleObject_aiSetupCombatInit_81122A0;
/* register form: generated wrapper: FindBattleActorsWithNonzeroParam_ReturnCountAndSum has no typed C interface yet */
static inline call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_battleObject_aiSetupCombatInit_81122A0 call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_battleObject_aiSetupCombatInit_81122A0(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(FindBattleActorsWithNonzeroParam_ReturnCountAndSum);
    return (call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_battleObject_aiSetupCombatInit_81122A0){ R0, R1, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_battleObject_findClosestEnemyBattleObject_80103F8_result_battleObject_aiSetupCombatInit_81122A0;
/* register form: generated wrapper: battleObject_findClosestEnemyBattleObject_80103F8 has no typed C interface yet */
static inline call_battleObject_findClosestEnemyBattleObject_80103F8_result_battleObject_aiSetupCombatInit_81122A0 call_battleObject_findClosestEnemyBattleObject_80103F8_battleObject_aiSetupCombatInit_81122A0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_findClosestEnemyBattleObject_80103F8);
    return (call_battleObject_findClosestEnemyBattleObject_80103F8_result_battleObject_aiSetupCombatInit_81122A0){ R0, R3, R4, R5, R6, R7 };
}

/* Shared tail of combat init when attack is actually configured (flag-set or no-panel paths):
 * step timer, attack ID 9, script 4, copy panel coords into extra vars.
 * r5/r6/r7 here are the CURRENT values (may differ from the originals after callees). */
static void apply_step_and_panel_setup(u32 step_timer, u32 battle_obj_addr, u32 ai_state_addr, u32 attack_vars_addr) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    AIState *ai_state = G(AIState, ai_state_addr);
    AIAttackVars *attack_vars = G(AIAttackVars, attack_vars_addr);
    attack_vars->StepTimer = step_timer;
    call_object_setAttack0_battleObject_aiSetupCombatInit_81122A0(9, battle_obj_addr);
    ai_state->ScriptId = AI_SCRIPT_WAIT;
    ST32(battle_obj_addr + oBattleObject_ExtraVars,
         battle_obj->PanelX);
    ST32(battle_obj_addr + oBattleObject_ExtraVars + 4,
         battle_obj->PanelY);
}

/* AI combat init: decide handler, configure attack, return final r1 (panel Y or callee r1). */
static u32 ai_setup_combat_init(u32 ai_data, u32 battle_obj_addr, u32 ai_state_addr, u32 attack_vars) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    AIState *ai_state = G(AIState, ai_state_addr);
    u32 flags = call_object_getFlag_battleObject_aiSetupCombatInit_81122A0(battle_obj_addr);

    if (flags & 0xA000) {
        /* Pre-set attack: fixed handler, turn counter 1, step timer 0x3C */
        ST32(ai_state_addr + oAIState_Unk_0c, A_byte_811223C);
        ai_state->TurnCounter = 1;
        apply_step_and_panel_setup(0x3C, battle_obj_addr, ai_state_addr, attack_vars);
        ai_state->Timer = 0;
        return battle_obj->PanelY;
    }

    /* Try to place on a random filtered panel */
    call_battle_randFilteredPanelXY_result panel =
        call_battle_randFilteredPanelXY(ai_data, battle_obj_addr, ai_state_addr);

    if (panel.r0 == 0) {
        /* No panel: fallback handler, version-indexed step timer */
        ST32(panel.r6 + oAIState_Unk_0c, A_byte_8112224);
        ST8(panel.r6 + oAIState_TurnCounter, 4);
        call_battle_ensureAuxObject54_result aux =
            call_battle_ensureAuxObject54(panel.r5);
        u32 step_timer = LD8(A_byte_8112260 +
                             LD8(aux.r4 + oAIData_Version_16));
        apply_step_and_panel_setup(step_timer, aux.r5, aux.r6, attack_vars);
        ST16(aux.r6 + oAIState_Timer, 0);
        return LD8(aux.r5 + oBattleObject_PanelY);
    }

    /* Panel found: proceed to attack selection */
    call_battle_clearAnimationAndFreeTimer_8112630(panel.r5);
    call_sub_81124D4_result sub = call_sub_81124D4(panel.r5);

    if (sub.r0 == 0) {
        /* Immediate attack with random-panel callback */
        ST16(panel.r7 + oAIAttackVars_AttackDuration, 0x12);
        ST32(panel.r7 + oAIAttackVars_PanelChooseCallback,
             A_battle_randFilteredPanelXY + 1);
        call_ai_beginAttackB_result atk =
            call_ai_beginAttackB(panel.r5, panel.r7);
        ST16(panel.r6 + oAIState_Timer, 0);
        return atk.r1;
    }

    /* Timed attack: count down each call until threshold */
    u32 timer = LD16(panel.r6 + oAIState_Timer) + 1;
    ST16(panel.r6 + oAIState_Timer, timer);
    if (timer < 0x3C)
        return sub.r1;

    call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_battleObject_aiSetupCombatInit_81122A0 actors =
        call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_battleObject_aiSetupCombatInit_81122A0(
            0x6C, 0x79, 0x7E, panel.r5);
    if (actors.r0 != 0)
        return actors.r1;

    /* No other actors: target closest enemy and begin attack */
    ST32(panel.r5 + oBattleObject_ExtraVars + 0xC, 1);
    ST16(panel.r7 + oAIAttackVars_AttackDuration, 5);
    u32 enemy_alliance = LD8(panel.r5 + oBattleObject_Alliance) ^ 1;
    call_battleObject_findClosestEnemyBattleObject_80103F8_result_battleObject_aiSetupCombatInit_81122A0 tgt =
        call_battleObject_findClosestEnemyBattleObject_80103F8_battleObject_aiSetupCombatInit_81122A0(enemy_alliance,
                                                                panel.r5);
    ST32(panel.r7 + oAIAttackVars_TargetObjectPtr, tgt.r0);
    ST32(panel.r7 + oAIAttackVars_PanelChooseCallback,
         A_ai_pickFilteredPanelOrRandom + 1);
    call_ai_beginAttackB_result atk2 =
        call_ai_beginAttackB(panel.r5, panel.r7);
    ST8(panel.r6 + oAIState_ScriptId, AI_SCRIPT_ATTACK);
    ST16(panel.r6 + oAIState_Timer, 0);
    return atk2.r1;
}

/* battleObject_aiSetupCombatInit_81122A0(r4=ai_data, r5=battle_obj, r6=ai_state, r7=attack_vars) -> r1 r5 */
Next battleObject_aiSetupCombatInit_81122A0(void) {
    R1 = ai_setup_combat_init(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ai_prepareTargetedAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r4, r5, r6, r7; } call_ai_pickTargetObjectFromRow_result;
/* register form: generated wrapper: ai_pickTargetObjectFromRow has no typed C interface yet */
static inline call_ai_pickTargetObjectFromRow_result call_ai_pickTargetObjectFromRow(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_pickTargetObjectFromRow);
    return (call_ai_pickTargetObjectFromRow_result){ R0, R1, R4, R5, R6, R7 };
}

typedef struct { u32 r0; } call_sub_800E994_result;
/* register form: generated wrapper: object_classifyPanelDeltaDirection_800E994 has no typed C interface yet */
static inline call_sub_800E994_result call_sub_800E994(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_classifyPanelDeltaDirection_800E994);
    return (call_sub_800E994_result){ R0 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_ai_prepareTargetedAttack;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_prepareTargetedAttack call_GetAllianceDependentPanelParamArgs_ai_prepareTargetedAttack(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_prepareTargetedAttack){ R2, R3 };
}

typedef struct { u32 r2; bool z, n, c, v; } call_object_setAttack0_result_ai_prepareTargetedAttack;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_ai_prepareTargetedAttack call_object_setAttack0_ai_prepareTargetedAttack(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_ai_prepareTargetedAttack){ R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r5, r6, r8, r9, r10, r11, r12; } call_sub_8109804_result;
/* register form: generated wrapper: aiAttack_dispatchAttackHandler_8109804 has no typed C interface yet */
static inline call_sub_8109804_result call_sub_8109804(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(aiAttack_dispatchAttackHandler_8109804);
    return (call_sub_8109804_result){ R1, R5, R6, R8, R9, R10, R11, R12 };
}

/* Prepare a targeted attack for the battle object's AI turn.
 * Decrements the turn counter, picks a target panel, computes attack geometry,
 * sets panel params and attack object, then runs the final attack setup.
 * On failure (counter underflow or no target), clears the script ID and returns
 * the unmodified pass-through registers. */

struct ai_attack_prep_result {
    u32 r1, r5, r8, r9, r10, r11, r12;
};

static struct ai_attack_prep_result ai_prepare_targeted_attack(
    u32 ai_data, u32 battle_obj, u32 ai_state_addr, u32 attack_vars,
    u32 pass_r1, u32 pass_r8, u32 pass_r9, u32 pass_r10,
    u32 pass_r11, u32 pass_r12)
{
    AIState *ai_state = G(AIState, ai_state_addr);
    /* Decrement the AI turn counter; abort if it was already zero (underflow). */
    u32 turn = ai_state->TurnCounter;
    turn = turn - 1;
    ai_state->TurnCounter = turn;
    if ((s32)turn < 0) {
        ai_state->ScriptId = 0;
        return (struct ai_attack_prep_result){
            pass_r1, battle_obj, pass_r8, pass_r9, pass_r10, pass_r11, pass_r12
        };
    }

    /* Choose a target object from the current row. */
    call_ai_pickTargetObjectFromRow_result pick =
        call_ai_pickTargetObjectFromRow(battle_obj);

    if (pick.r0 == 0) {
        /* No target found; clear script ID on the (possibly modified) state. */
        ST8(pick.r6 + oAIState_ScriptId, 0);
        return (struct ai_attack_prep_result){
            pick.r1, pick.r5, pass_r8, pass_r9, pass_r10, pass_r11, pass_r12
        };
    }

    /* Record the chosen target panel coordinates. */
    ST8(pick.r7 + oAIAttackVars_TargetPanelX, pick.r0);
    ST8(pick.r7 + oAIAttackVars_TargetPanelY, pick.r1);

    /* Compute the directional alliance (alliance XOR flip). */
    u32 alliance = LD8(pick.r5 + oBattleObject_Alliance);
    u32 dir_flip = LD8(pick.r5 + oBattleObject_DirectionFlip);
    u32 alliance_dir = alliance ^ dir_flip;

    /* Save the source panel coordinates into extra vars. */
    u32 panel_x = LD8(pick.r5 + oBattleObject_PanelX);
    u32 panel_y = LD8(pick.r5 + oBattleObject_PanelY);
    ST32(pick.r5 + oBattleObject_ExtraVars, panel_x);
    ST32(pick.r5 + (oBattleObject_ExtraVars + 4), panel_y);

    /* Compute target-relative geometry (offset/direction encoding). */
    call_sub_800E994_result geom =
        call_sub_800E994(pick.r0, pick.r1, panel_x, panel_y, alliance_dir);
    ST32(pick.r5 + (oBattleObject_ExtraVars + 8), geom.r0);

    /* Flag this as a tier-1 AI attack. */
    ST8(pick.r7 + oAIAttackVars_AiDifficultyTier, 1);

    /* Index into the per-version attack table via the AI data pointer. */
    u32 state_table = LD32(pick.r6 + oAIState_Unk_0c);
    u32 version = LD8(pick.r4 + oAIData_Version_16);
    u32 scratch = LD32(state_table + (version << 2));
    ST32(pick.r7 + oAIAttackVars_ScratchVar, scratch);

    /* Fetch alliance-dependent panel parameter args. */
    call_GetAllianceDependentPanelParamArgs_result_ai_prepareTargetedAttack params =
        call_GetAllianceDependentPanelParamArgs_ai_prepareTargetedAttack(A_byte_81125E0, pick.r5);
    ST32(pick.r7 + oAIAttackVars_AiAttackParam, params.r2);
    ST32(pick.r7 + oAIAttackVars_PanelParamFlags2, params.r3);

    /* Attach the attack object (code 0x0C) to the battle object. */
    call_object_setAttack0_ai_prepareTargetedAttack(0xC, pick.r5);

    /* Run the final attack setup which produces the outgoing register state. */
    call_sub_8109804_result final =
        call_sub_8109804(pick.r5, pick.r6, pick.r7);

    return (struct ai_attack_prep_result){
        final.r1, final.r5, final.r8, final.r9, final.r10, final.r11, final.r12
    };
}

/* ai_prepareTargetedAttack(r4=AI data, r5=battle obj, r6=AI state, r7=attack vars)
 * → outputs r1, r5, r8-r12 */
Next ai_prepareTargetedAttack(void) {
    struct ai_attack_prep_result res = ai_prepare_targeted_attack(
        R4, R5, R6, R7, R1, R8, R9, R10, R11, R12);
    R1 = res.r1, R5 = res.r5, R8 = res.r8, R9 = res.r9,
        R10 = res.r10, R11 = res.r11, R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── battle_randFilteredPanelXY ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r6, r7; } call_object_getPanelsExceptCurrentFiltered_result;
/* register form: generated wrapper: object_getPanelsExceptCurrentFiltered has no typed C interface yet */
static inline call_object_getPanelsExceptCurrentFiltered_result call_object_getPanelsExceptCurrentFiltered(u32 r2, u32 r3, u32 r5, u32 r7) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_getPanelsExceptCurrentFiltered);
    return (call_object_getPanelsExceptCurrentFiltered_result){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_object_filterRebasedPanelRefs_8112426_result;
/* register form: generated wrapper: object_filterRebasedPanelRefs_8112426 has no typed C interface yet */
static inline call_object_filterRebasedPanelRefs_8112426_result call_object_filterRebasedPanelRefs_8112426(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_filterRebasedPanelRefs_8112426);
    return (call_object_filterRebasedPanelRefs_8112426_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5; } call_battle_getHighestHpPanelCoordsOnParamPanel_result;
/* register form: generated wrapper: battle_getHighestHpPanelCoordsOnParamPanel has no typed C interface yet */
static inline call_battle_getHighestHpPanelCoordsOnParamPanel_result call_battle_getHighestHpPanelCoordsOnParamPanel(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_getHighestHpPanelCoordsOnParamPanel);
    return (call_battle_getHighestHpPanelCoordsOnParamPanel_result){ R0, R1, R2, R3, R5 };
}

typedef struct { u32 r0, r2, r3; } call_GetPositiveSignedRNG_result_battle_randFilteredPanelXY;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_battle_randFilteredPanelXY call_GetPositiveSignedRNG_battle_randFilteredPanelXY(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_battle_randFilteredPanelXY){ R0, R2, R3 };
}

/* battle_randFilteredPanelXY (0x081123EC).
 * Picks a random candidate panel. Returns r0 = slot & 7 and r1 = slot >> 4 from a
 * byte in the 0x24-byte stack list, or r0 = 0 with r1 from the highest-HP search when
 * there are no candidates. r4, r6 and r7 are restored to their entry values, as the
 * original's pop does. */

typedef struct {
    u32 r0, r1, r4, r5, r6, r7;
} RandFilteredPanelResult;

/* BIOS Div (SWI 6): R0 = num / den, R1 = num % den, R3 = |quotient|.
 * Returns the remainder. It is computed as num - quotient * den, which is exact in 32-bit
 * arithmetic, because the helper returns only R0. */
static u32 bios_div_remainder_battle_randFilteredPanelXY(u32 num, u32 den) {
    /* register form: BIOS Div takes its operands in R0/R1 */
    R0 = num;
    R1 = den;
    swi_call(6);
    return num - R0 * den;
}

static RandFilteredPanelResult battle_pickRandomFilteredPanel(u32 saved_r4, u32 r5, u32 saved_r6, u32 saved_r7) {
    RandFilteredPanelResult res;

    /* register form: the candidate list is written to a 0x24-byte stack buffer whose guest
     * address is passed to callees. The frame is 0x34 bytes (the original's register save
     * area plus the buffer), so the buffer sits at the same address. The saved registers
     * are passed in and returned instead of being stored and reloaded. */
    SP -= 0x34;
    u32 buf = SP;

    /* Collect the candidate panels into buf. count is the number of candidates. */
    call_object_getPanelsExceptCurrentFiltered_result panels =
        call_object_getPanelsExceptCurrentFiltered(0x800000, 0, r5, buf);
    u32 count = panels.r0;
    u32 r4w = panels.r4, r5w = r5, r6w = panels.r6, r7w = panels.r7;

    /* Drop candidates that are filtered out. */
    if (count != 0) {
        call_object_filterRebasedPanelRefs_8112426_result filtered =
            call_object_filterRebasedPanelRefs_8112426(count, r5w, r7w);
        count = filtered.r0;
        r4w = filtered.r4;
        r5w = filtered.r5;
        r6w = filtered.r6;
        r7w = filtered.r7;
    }

    res.r1 = 0;
    if (count == 0) {
        /* No candidates: fall back to the highest-HP panel on the param panel. */
        call_battle_getHighestHpPanelCoordsOnParamPanel_result hi =
            call_battle_getHighestHpPanelCoordsOnParamPanel(r4w, r5w, r6w, r7w);
        count = hi.r0;
        r5w = hi.r5;
        res.r1 = hi.r1;
    }

    res.r4 = saved_r4;
    res.r5 = r5w;
    res.r6 = saved_r6;
    res.r7 = saved_r7;

    if (count == 0) {
        res.r0 = 0;
    } else {
        /* Pick a slot: RNG modulo the candidate count indexes the 0x10-byte list. */
        call_GetPositiveSignedRNG_result_battle_randFilteredPanelXY rng = call_GetPositiveSignedRNG_battle_randFilteredPanelXY();
        u32 slotIndex = bios_div_remainder_battle_randFilteredPanelXY(rng.r0, count);
        u32 slot = LD8(buf + 0x10 + slotIndex);
        res.r0 = slot & 0x7;
        res.r1 = slot >> 4;
    }

    SP += 0x34;
    return res;
}

/* Thin adapter. r7 is not an input of the contract. It is passed in only because the
 * original's pop restores its entry value, so the typed function returns it unchanged. */
Next battle_randFilteredPanelXY(void) {
    RandFilteredPanelResult res = battle_pickRandomFilteredPanel(R4, R5, R6, R7);
    R0 = res.r0; R1 = res.r1; R4 = res.r4;
    R5 = res.r5; R6 = res.r6; R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── object_filterRebasedPanelRefs_8112426 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getFrontDirection_result_sub_8112426;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_8112426 call_object_getFrontDirection_sub_8112426(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_8112426){ R0, R1 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_sub_8112426;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_8112426 call_GetAllianceDependentPanelParamArgs_sub_8112426(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_sub_8112426){ R2, R3 };
}

typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_sub_8112426;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_8112426 call_object_checkPanelParameters_sub_8112426(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_8112426){ R0, R4, R5 };
}

/* object_filterRebasedPanelRefs_8112426 — filter and rebase a list of panel-reference bytes.
 *
 * r0 = entry count, r5 = object, r7 = source byte list.
 *
 * Each byte packs a panel reference: bits 4-7 are a type/flags nibble,
 * bits 0-2 a direction index. The direction index is rebased against the
 * object's front direction (object_getFrontDirection), the reference is
 * validated with the alliance-dependent panel parameters
 * (GetAllianceDependentPanelParamArgs), and valid bytes are copied to the
 * list that starts 0x10 bytes after the source list; invalid ones are
 * dropped.
 *
 * Returns the number of bytes written. The original keeps its working
 * state in r4-r7 but pops them back from the stack in its epilogue, so
 * those registers end unchanged and are not touched here. */
static u32 sub_8112426_body(u32 count, u32 object, u32 src)
{
    /* Facing of the object the panel references are relative to. */
    u32 frontDir = call_object_getFrontDirection_sub_8112426(object).r0;

    /* Panel parameters (own/enemy side etc.), the same for every entry. */
    call_GetAllianceDependentPanelParamArgs_result_sub_8112426 side =
        call_GetAllianceDependentPanelParamArgs_sub_8112426(A_byte_81125E0, object);

    u32 dstStart = src + 0x10;  /* adjusted list sits right after the source */
    u32 dst = dstStart;

    /* The original decrements the counter and loops while it is non-zero,
     * so a count of 0 wraps around; keep the same do/while shape. */
    u32 remaining = count;
    do {
        u32 byte = LD8(src);
        u32 flags = byte >> 4;                  /* type/flags nibble */
        u32 direction = (byte & 7) - frontDir;  /* direction, rebased to facing */

        src++;

        /* Keep the entry only if the adjusted panel reference is valid. */
        if (call_object_checkPanelParameters_sub_8112426(direction, flags, side.r2, side.r3).r0 != 0) {
            ST8(dst, (flags << 4) | (direction & 0xFF));
            dst++;
        }

        remaining--;
    } while (remaining != 0);

    return dst - dstStart;
}

/* object_filterRebasedPanelRefs_8112426(r0 = entry count, r5 = object, r7 = source list) -> r0 = bytes written */
Next object_filterRebasedPanelRefs_8112426(void) {
    R0 = sub_8112426_body(R0, R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_getFrontPanelFlagsByAlliance_81124D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_81124D4;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_81124D4 call_object_getFrontDirection_sub_81124D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_81124D4){ R0 };
}

typedef struct { u32 r0, r3; } call_object_getPanelParameters_result;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result call_object_getPanelParameters(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result){ R0, R3 };
}

/* Literal-pool masks (byte_81126C0 / byte_81126C4) selected by the object's
 * alliance: alliance 0 (player side) uses one mask, anything else the other. */
#define PANEL_MASK_ALLIANCE_ZERO 0x08800000u
#define PANEL_MASK_ALLIANCE_OTHER 0x04800000u

/* Result of battle_getFrontPanelFlagsByAlliance_81124D4: the masked panel parameter and the mask itself,
 * since the original leaves both behind in r0 and r1. */
typedef struct {
    u32 value;
    u32 mask;
} PanelSideMask;

/* Read the panel the object is facing and mask its parameter by the side the
 * object fights for. r5 is the battle object. */
static PanelSideMask front_panel_side_mask(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 facing = call_object_getFrontDirection_sub_81124D4(object_addr).r0;

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 params = call_object_getPanelParameters(facing + panel_x, panel_y).r0;

    PanelSideMask result;
    result.mask = (object->Alliance == 0)
                    ? PANEL_MASK_ALLIANCE_ZERO
                    : PANEL_MASK_ALLIANCE_OTHER;
    result.value = params & result.mask;
    return result;
}

/* battle_getFrontPanelFlagsByAlliance_81124D4(r5 = object) -> r0 = masked panel parameter, r1 = side mask */
Next battle_getFrontPanelFlagsByAlliance_81124D4(void) {
    PanelSideMask result = front_panel_side_mask(R5);
    R0 = result.value;
    R1 = result.mask;
    RETURN_TO_CALLER();
}

/* ── ai_pickFilteredPanelOrRandom ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_ai_pickFilteredPanelOrRandom;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_pickFilteredPanelOrRandom call_GetAllianceDependentPanelParamArgs_ai_pickFilteredPanelOrRandom(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_pickFilteredPanelOrRandom){ R2, R3 };
}

typedef struct { u32 r0, r5; } call_object_checkPanelParameters_result_ai_pickFilteredPanelOrRandom;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_ai_pickFilteredPanelOrRandom call_object_checkPanelParameters_ai_pickFilteredPanelOrRandom(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_ai_pickFilteredPanelOrRandom){ R0, R5 };
}

/* ai_pickFilteredPanelOrRandom: 081124F2-0811252C THUMB */
/*   inputs:  r0 r5 lr
 *   outputs: r0 r1 r2 r3 r4 r5 r6 r7
 *   clobbers (unused by callers): nz c v lr
 *   preserved: r4 r5 r6 r7 */

struct pick_result { u32 r0, r1, r2, r3; };

/*
 * Pick the closest panel matching the object's row; if none, check params and
 * fall back to a random relative panel.
 *
 * Path 1: object_getClosestPanelMatchingRowFiltered finds one -> return its result.
 * Path 2: checkPanelParameters returns non-zero -> return the saved r0-r3.
 * Path 3: otherwise GetRandomRelativePanelFiltered (mode 5) -> return its r0-r3.
 */
static struct pick_result ai_pickFilteredPanelOrRandom_impl(u32 obj, u32 battle) {
    struct pick_result result;

    /* filter = battle.panelX ^ battle.panelY; row = object.row */
    u32 filter = LD8(battle + 0x16) ^ LD8(battle + 0x17);
    u32 row = LD8(obj + 0x13);

    /* Look up alliance params from the row-matching table */
    call_GetAllianceDependentPanelParamArgs_result_ai_pickFilteredPanelOrRandom params1 =
        call_GetAllianceDependentPanelParamArgs_ai_pickFilteredPanelOrRandom(A_byte_81125F0, battle);

    /* Search for closest panel in that row (no generated wrapper for this callee) */
    /* register form: object_getClosestPanelMatchingRowFiltered reads R0-R5 and
     * returns R0 with Z; GUEST_CALL can only take a name, C cannot express the
     * multi-register argument setup or flag read. */
    u32 save_r4 = R4, save_r5 = R5, save_r6 = R6, save_r7 = R7;
    R0 = filter;
    R1 = row;
    R2 = params1.r2;
    R3 = params1.r3;
    R4 = obj;
    R5 = battle;
    GUEST_CALL(object_getClosestPanelMatchingRowFiltered);
    bool found = !ZERO_FLAG();
    result.r0 = R0; result.r1 = R1; result.r2 = R2; result.r3 = R3;
    R4 = save_r4; R5 = save_r5; R6 = save_r6; R7 = save_r7;

    if (!found)
        return result;

    /* Not found: look up params from the second table */
    row = LD8(obj + 0x13);
    call_GetAllianceDependentPanelParamArgs_result_ai_pickFilteredPanelOrRandom params2 =
        call_GetAllianceDependentPanelParamArgs_ai_pickFilteredPanelOrRandom(A_byte_81125E0, battle);

    /* push {r0-r3}: keep r0 (from getClosest), r1-r3 for later */
    u32 saved_r0 = result.r0;
    u32 saved_r1 = row;
    u32 saved_r2 = params2.r2;
    u32 saved_r3 = params2.r3;

    /* Validate panel parameters */
    call_object_checkPanelParameters_result_ai_pickFilteredPanelOrRandom chk =
        call_object_checkPanelParameters_ai_pickFilteredPanelOrRandom(saved_r0, saved_r1, saved_r2, saved_r3);

    if (chk.r0 != 0) {
        /* pop {r0-r3}: bne -> return the saved four */
        result.r0 = saved_r0; result.r1 = saved_r1;
        result.r2 = saved_r2; result.r3 = saved_r3;
        return result;
    }

    /* Random fallback: recompute filter, set r4=5 (relative mode) */
    u32 r6_val = LD8(battle + 0x16) ^ LD8(battle + 0x17);

    /* register form: GetRandomRelativePanelFiltered has no wrapper; it reads
     * R0-R6 and writes R0-R3.  GUEST_CALL(name) requires pre-loaded registers. */
    save_r4 = R4; save_r5 = R5; save_r6 = R6; save_r7 = R7;
    R0 = saved_r0;
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    R4 = 5;
    R5 = battle;
    R6 = r6_val;
    GUEST_CALL(GetRandomRelativePanelFiltered);
    result.r0 = R0; result.r1 = R1; result.r2 = R2; result.r3 = R3;
    R4 = save_r4; R5 = save_r5; R6 = save_r6; R7 = save_r7;

    return result;
}

/* ai_pickFilteredPanelOrRandom(r0 = object, r5 = battle state) -> r0-r3; r4-r7 preserved */
Next ai_pickFilteredPanelOrRandom(void) {
    struct pick_result res = ai_pickFilteredPanelOrRandom_impl(R0, R5);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── ai_pickTargetObjectFromRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_battle_pickRandomRowObjectFields_810971A_result;
/* register form: generated wrapper: battle_pickRandomRowObjectFields_810971A has no typed C interface yet */
static inline call_battle_pickRandomRowObjectFields_810971A_result call_battle_pickRandomRowObjectFields_810971A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_pickRandomRowObjectFields_810971A);
    return (call_battle_pickRandomRowObjectFields_810971A_result){ R0, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r5; } call_battle_pickRandomPanelByAlliance_result;
/* register form: generated wrapper: battle_pickRandomPanelByAlliance has no typed C interface yet */
static inline call_battle_pickRandomPanelByAlliance_result call_battle_pickRandomPanelByAlliance(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_pickRandomPanelByAlliance);
    return (call_battle_pickRandomPanelByAlliance_result){ R0, R1, R5 };
}

/* Target selection for AI actions: try to pick a panel for the given battle
 * object (r5), preferring the object's own row, then its configured panel
 * lists, then the shared default list.
 *
 * Register contract (0811252C):
 *   in:  r5 = battle object
 *   out: r0 r1 r5 = whatever the last battle_pickRandomPanelByAlliance left,
 *        r4 r6 r7 preserved (the original push/pop of r4,r6,r7 restores them)
 *   all flag registers are clobbered, not outputs.
 */
typedef struct {
    u32 r0, r1, r4, r5, r6, r7;
} PickTargetResult;

static PickTargetResult pick_target_object_from_row(u32 object, u32 r4, u32 r6, u32 r7) {
    PickTargetResult result;

    /* Let the battle helper pick a random object from the target's row.
     * It also hands back r5, which flows on to the later calls. */
    u32 row = G(BattleObject, object)->PanelY;
    call_battle_pickRandomRowObjectFields_810971A_result rowPick =
        call_battle_pickRandomRowObjectFields_810971A(row, object);
    object = rowPick.r5;

    call_battle_pickRandomPanelByAlliance_result pick;

    if (rowPick.r0 != 0) {
        /* A row object was found: try the object's preferred panel list,
         * selected by its ExtraVars slot. */
        u32 slot = LD32(object + (oBattleObject_ExtraVars + 8)) * 4;
        u32 list = LD32(A_off_8112584 + slot);
        pick = call_battle_pickRandomPanelByAlliance(list, object);
        if (pick.r0 != 0) {
            result.r0 = pick.r0;
            result.r1 = pick.r1;
            result.r4 = r4;
            result.r5 = pick.r5;
            result.r6 = r6;
            result.r7 = r7;
            return result;
        }
        object = pick.r5;
    }

    /* No row pick (or the preferred list failed): try the shared panel list
     * for this object's ExtraVars slot. */
    u32 slot = LD32(object + (oBattleObject_ExtraVars + 8)) * 4;
    u32 list = LD32(A_off_811259C + slot);
    pick = call_battle_pickRandomPanelByAlliance(list, object);
    object = pick.r5;

    if (pick.r0 == 0) {
        /* Last resort: the shared list's default (first) entry. */
        pick = call_battle_pickRandomPanelByAlliance(LD32(A_off_811259C), object);
    }

    result.r0 = pick.r0;
    result.r1 = pick.r1;
    result.r4 = r4;
    result.r5 = pick.r5;
    result.r6 = r6;
    result.r7 = r7;
    return result;
}

Next ai_pickTargetObjectFromRow(void) {
    PickTargetResult result = pick_target_object_from_row(R5, R4, R6, R7);
    R0 = result.r0;
    R1 = result.r1;
    R4 = result.r4;
    R5 = result.r5;
    R6 = result.r6;
    R7 = result.r7;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelByAlliance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelByAlliance;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelByAlliance call_GetAllianceDependentPanelParamArgs_battle_pickRandomPanelByAlliance(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelByAlliance){ R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; } call_panelFlagCheck_8015D80_result;
/* register form: generated wrapper: panelFlagCheck_8015D80 has no typed C interface yet */
static inline call_panelFlagCheck_8015D80_result call_panelFlagCheck_8015D80(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(panelFlagCheck_8015D80);
    return (call_panelFlagCheck_8015D80_result){ R0, R1, R2, R3, R5, R7 };
}

/* Pick a random panel for a battle object, honouring its current alliance.
 *
 * Entry: r4 = context word the panel-flag check expects (passed straight
 *        through), r5 = pointer to the battle object.
 * Exit:  r0/r1 = whatever panelFlagCheck_8015D80 leaves in them, r5 unchanged;
 *        r2/r3 and the flags are scratch, r7 is whatever the flag check left.
 *
 * The parameter table at byte_81125E0 describes how the random-panel search
 * window depends on the object's alliance.  GetAllianceDependentPanelParamArgs
 * consumes that table plus the object and produces the two arguments (r2, r3)
 * that panelFlagCheck_8015D80 needs alongside the object's panel coordinates;
 * the flag check then does the actual pick and updates the battle state. */
static void pick_random_panel_by_alliance(u32 flagCheckR4, u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* Snapshot the object's panel square up front: the original keeps these
     * bytes live in r0/r1 across the helper call, so the flag check must see
     * exactly this snapshot even if the helper rewrites the fields. */
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;

    call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelByAlliance window =
        call_GetAllianceDependentPanelParamArgs_battle_pickRandomPanelByAlliance(A_byte_81125E0, obj_addr);

    /* panelFlagCheck_8015D80's r0/r1/r5 (and r7) are the results callers of
     * this function see, so leave them exactly as the wrapper call leaves
     * them rather than copying them through return values. */
    call_panelFlagCheck_8015D80(panelX, panelY, window.r2, window.r3,
                                flagCheckR4, obj_addr);
}

/* battle_pickRandomPanelByAlliance(r4 = flag-check context, r5 = battle object)
 * -> r0 r1 r5: everything visible to callers is left behind by the
 * panelFlagCheck_8015D80 call, so the adapter has nothing to write back. */
Next battle_pickRandomPanelByAlliance(void) {
    pick_random_panel_by_alliance(R4, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_tryStartChipAttack_8112600 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 selectedChip;   /* the chip value (low 9 bits are the chip code) */
    u32 selectionInfo;  /* selection detail, returned when there is no chip */
    u32 selectionSlot;  /* slot the selection came from */
    u32 hasChip;        /* 0 = no chip selected for use */
    u32 ownerObject;    /* the battle object the selection belongs to */
    u32 selectionAuxA;
    u32 selectionAuxB;
} call_battle_getSelectedChipForUse_800ED90_result;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result call_battle_getSelectedChipForUse_800ED90(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result){ R0, R1, R2, R3, R5, R6, R7 };
}

u32 battle_get_chip_use_frame_counter(u32 toolkit);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704(void) {
    return battle_get_chip_use_frame_counter(A_eToolkit);
}

typedef struct {
    u32 chipActionByte;  /* byte from the chip data, used as the attack state */
    u32 chipDataWord;
    u32 chipParamA;
    u32 ownerObject;     /* the battle object the chip was written to */
    u32 chipParamB;
    u32 chipParamC;
    u32 chipParamD;
    u32 chipParamE;
    u32 chipParamF;
    u32 chipParamG;
    u32 chipParamH;
} call_somethingWriteChipParams_80126E4_result;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result call_somethingWriteChipParams_80126E4(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct {
    u32 attackResult;  /* value returned by the attack setup */
    u32 attackAux;
} call_object_setAttack0_result_battleObject_tryStartChipAttack_8112600;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battleObject_tryStartChipAttack_8112600 call_object_setAttack0_battleObject_tryStartChipAttack_8112600(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battleObject_tryStartChipAttack_8112600){ R1, R2 };
}

void decrement_chip_held_and_clear_chip(u32 object_addr);
/* generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 calls its typed function decrement_chip_held_and_clear_chip directly (C values, no guest registers) */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322(u32 object_addr) {
    decrement_chip_held_and_clear_chip(object_addr);
}

/* Chip code mask extracted by the lsl/lsr #23 pair (keeps lowest 9 bits). */
#define CHIP_CODE_MASK 0x1FF

/* Minimum battle-state value required before a chip attack may start. */
#define CHIP_STATE_GATE 0x12C

typedef struct {
    u32 started;      /* 1 = attack started, 0 = not started */
    u32 resultValue;  /* value the original leaves in the second result register */
    u32 ownerObject;  /* value the original leaves in the object register */
} ChipAttackResult;

/* Attempt to start a chip attack for the battle object.
 * Returns whether the attack started, the second result value and the object value. */
static ChipAttackResult try_chip_attack(u32 battleObj, u32 chipBank, u32 entryPoint) {
    /* Look up the selected chip that may be used this turn. */
    call_battle_getSelectedChipForUse_800ED90_result sel =
        call_battle_getSelectedChipForUse_800ED90(battleObj, chipBank, 0);

    if (sel.hasChip == 0)
        return (ChipAttackResult){ .started = 0,
                                   .resultValue = sel.selectionInfo,
                                   .ownerObject = sel.ownerObject };

    /* Extract the chip code from the low 9 bits of the selected-chip value. */
    u32 chipCode = sel.selectedChip & CHIP_CODE_MASK;

    /* The battle state must have reached the gate value before chips can fire. */
    u32 state = call_battle_getStateUnk40_800A704();
    if ((s32)state < CHIP_STATE_GATE)
        return (ChipAttackResult){ .started = 0,
                                   .resultValue = CHIP_STATE_GATE,
                                   .ownerObject = sel.ownerObject };

    /* Write the chip parameters into the attack template. */
    call_somethingWriteChipParams_80126E4_result wp =
        call_somethingWriteChipParams_80126E4(chipCode, sel.ownerObject, entryPoint);

    /* Assign the attack to the battle object (sets attack slot 0). */
    call_object_setAttack0_result_battleObject_tryStartChipAttack_8112600 atk =
        call_object_setAttack0_battleObject_tryStartChipAttack_8112600(wp.chipActionByte, wp.ownerObject);

    /* Consume one held chip and clear the selection. */
    call_battleObject_decrementChipHeldAndClearChip_800F322(wp.ownerObject);

    return (ChipAttackResult){ .started = 1,
                               .resultValue = atk.attackResult,
                               .ownerObject = wp.ownerObject };
}

/* battleObject_tryStartChipAttack_8112600(r4, r5, r7, r10) -> r0, r1, r4-r12 */
Next battleObject_tryStartChipAttack_8112600(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    ChipAttackResult res = try_chip_attack(R5, savedR4, savedR7);
    R0 = res.started, R1 = res.resultValue, R5 = res.ownerObject;
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_clearAnimationAndFreeTimer_8112630 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_ResetObjectTimerTo8_80C4072 has no typed C interface yet */
static inline void call_battle_ResetObjectTimerTo8_80C4072(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ResetObjectTimerTo8_80C4072);
}

/* Clear a battle object's current animation and release its extra timer slot.
 * r5 = object; r4 is preserved, everything else is caller-saved. */
static void battle_clearAnimationAndFreeTimer(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    object->CurAnim = 0;

    u32 timer = LD32(object_addr + oBattleObject_ExtraVars + 0x10);
    if (timer != 0) {
        call_battle_ResetObjectTimerTo8_80C4072(timer);
        ST32(object_addr + oBattleObject_ExtraVars + 0x10, 0);
    }
}

/* battle_clearAnimationAndFreeTimer_8112630(r5 = object) */
Next battle_clearAnimationAndFreeTimer_8112630(void) {
    battle_clearAnimationAndFreeTimer(R5);
    RETURN_TO_CALLER();
}

/* ── battle_ensureAuxObject54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r5, r6, r7; } call_battle_spawnOwnedObject54_result;
/* register form: generated wrapper: battle_spawnOwnedObject54 has no typed C interface yet */
static inline call_battle_spawnOwnedObject54_result call_battle_spawnOwnedObject54(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnOwnedObject54);
    return (call_battle_spawnOwnedObject54_result){ R0, R3, R5, R6, R7 };
}

/* Offset of the aux-helper handle cached in the battle object. */
#define AUX_HANDLE_VAR (oBattleObject_ExtraVars + 0x10)
/* battle_spawnOwnedObject54 arguments used for this helper: type 5, id 0x11504. */
#define AUX_SPAWN_KIND 5
#define AUX_SPAWN_ID   0x11504

/* Point the object at its idle animation and make sure its aux helper
 * (object 0x11504) exists: the handle is cached at ExtraVars+0x10, so the
 * helper is spawned only once, owned by this object. r4 is passed through
 * untouched, mirroring the original's push/pop. */
static u32 battle_ensure_aux_object(u32 object_addr, u32 savedR4) {
    BattleObject *object = G(BattleObject, object_addr);
    object->CurAnim = 1;

    u32 handle = LD32(object_addr + AUX_HANDLE_VAR);
    if (handle == 0) {
        handle = call_battle_spawnOwnedObject54(0, 0, AUX_SPAWN_KIND, 0,
                                                AUX_SPAWN_ID, object_addr).r0;
        ST32(object_addr + AUX_HANDLE_VAR, handle);
    }
    return savedR4;
}

/* battle_ensureAuxObject54(r5 = battle object) -> r4 r5 r6 r7
 * r4 comes back as it entered; r5/r6/r7 are whatever the spawn call left
 * behind (it preserves r5), which the wrapper already left in place. */
Next battle_ensureAuxObject54(void) {
    u32 savedR4 = R4;
    R4 = battle_ensure_aux_object(R5, savedR4);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchHitElement_81127C8 ── */
/* AI attack dispatch: reads the hit element from the attacker's AI attack
 * vars and calls the per-element handler through the table at off_81127DC.
 * The table is indexed by the raw element byte (ldr r1, [r1, r0]), and the
 * handler is entered with r0 = element byte and r1 = its own table entry.
 * Everything the handler leaves in r1/r5/r8-r12 is what this routine's
 * caller sees as its results. */

/* register form: the dispatch target comes from a data table, so the call
 * must go through the guest register file; the handler's results in
 * r1/r5/r8-r12 then pass straight through to our caller. */
static void call_element_handler_sub_81127C8(u32 element, u32 handler) {
    R0 = element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Look up the handler for this hit element and tail-call it. */
static void dispatch_hit_element(u32 attackVars_addr) {
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    u32 element = attackVars->HitElement;
    u32 handler = LD32(A_off_81127DC + element);
    call_element_handler_sub_81127C8(element, handler);
}

/* ai_dispatchHitElement_81127C8(r4, r5, r6, r7 = &AI attack vars, lr)
 *   -> r1 r5 r8 r9 r10 r11 r12 (all left behind by the dispatched handler;
 *      flags too are whatever it leaves). */
Next ai_dispatchHitElement_81127C8(void) {
    dispatch_hit_element(R7);
    RETURN_TO_CALLER();
}

/* ── aiAttack_selectPanelAndStartMove_81127E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4; bool z, n, c, v; } call_object_canMove_result;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result call_object_canMove(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_81127E8;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_81127E8 call_object_reservePanel_sub_81127E8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_81127E8){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_81127E8;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_81127E8 call_object_setFlag1_sub_81127E8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_81127E8){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result call_object_exitAttackState(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the panel-choose callback: the chosen panel in r0 (x) and r1 (y),
 * plus the registers the callback left behind (r5, r6, r7). */
typedef struct {
    u32 r0, r1, r5, r6, r7;
} panel_choice_t;

/* register form: a call through a code address (mov lr, pc; bx r0). The callback
 * reads r5/r6/r7 from the guest registers, and its results come back in registers. */
static panel_choice_t call_panel_choose_callback(u32 callback, u32 object, u32 r6, u32 attack_vars) {
    panel_choice_t choice;
    R0 = callback;
    R5 = object;
    R6 = r6;
    R7 = attack_vars;
    GUEST_CALL_ADDR(callback);
    choice.r0 = R0;
    choice.r1 = R1;
    choice.r5 = R5;
    choice.r6 = R6;
    choice.r7 = R7;
    return choice;
}

/* Give up the attack: clear HasMoved and let the object leave the attack state. */
static u32 exit_attack_state_sub_81127E8(u32 object, u32 r6, AIAttackVars *attack_vars) {
    attack_vars->HasMoved = 0;
    call_object_exitAttackState(object, r6, (uintptr_t)attack_vars);
    return object;
}

/* Returns the object pointer as the callbacks left it, since the callback may change it. */
static u32 start_panel_move(u32 object, u32 r6, u32 attack_vars) {
    panel_choice_t choice;

    /* object_canMove sets Z when the object cannot move. */
    if (call_object_canMove(object).z)
        return exit_attack_state_sub_81127E8(object, r6, G(AIAttackVars, attack_vars));

    choice = call_panel_choose_callback(
        G(AIAttackVars, attack_vars)->PanelChooseCallback,
        object, r6, attack_vars);
    object = choice.r5;
    r6 = choice.r6;
    attack_vars = choice.r7;

    /* A zero panel means the callback chose none. */
    if (choice.r0 == 0)
        return exit_attack_state_sub_81127E8(object, r6, G(AIAttackVars, attack_vars));

    /* Reserve the chosen panel and start the move. */
    G(BattleObject, object)->FuturePanelX = choice.r0;
    G(BattleObject, object)->FuturePanelY = choice.r1;
    call_object_reservePanel_sub_81127E8(choice.r0, choice.r1, object);
    call_object_setFlag1_sub_81127E8(OBJECT_FLAGS_CANNOT_SLIDE, object);
    G(BattleObject, object)->CurAnim = 1;
    G(AIAttackVars, attack_vars)->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
    /* Assembly: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(attack_vars + oAIAttackVars_HitElement, AI_ATTACK_STEP_START);
    return object;
}

/* aiAttack_selectPanelAndStartMove_81127E8: inputs r5 r6 r7; outputs r5 (and r1/r3 as left by the callees). */
Next aiAttack_selectPanelAndStartMove_81127E8(void) {
    R5 = start_panel_move(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ai_teleportToPanelStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_object_highlightPanel_result_ai_teleportToPanelStep;
/* register form: generated wrapper: object_highlightPanel has no typed C interface yet */
static inline call_object_highlightPanel_result_ai_teleportToPanelStep call_object_highlightPanel_ai_teleportToPanelStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_highlightPanel);
    return (call_object_highlightPanel_result_ai_teleportToPanelStep){ R1, R2, R3 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_ai_teleportToPanelStep;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_ai_teleportToPanelStep call_object_getCoordinatesForPanels_ai_teleportToPanelStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_ai_teleportToPanelStep){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_ai_teleportToPanelStep;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_ai_teleportToPanelStep call_spawn_t1_0x0_EffectObject_ai_teleportToPanelStep(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_ai_teleportToPanelStep){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_ai_teleportToPanelStep;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_teleportToPanelStep call_object_removePanelReserve_ai_teleportToPanelStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_teleportToPanelStep){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_ai_teleportToPanelStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_ai_teleportToPanelStep;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_teleportToPanelStep call_object_updateCollisionPanels_ai_teleportToPanelStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_teleportToPanelStep){ R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; bool c, v; } call_ai_stepRefreshSprite_result;
/* register form: generated wrapper: ai_stepRefreshSprite has no typed C interface yet */
static inline call_ai_stepRefreshSprite_result call_ai_stepRefreshSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_stepRefreshSprite);
    return (call_ai_stepRefreshSprite_result){ R1, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_teleportToPanelStep: 08112820-0811288C
 *
 * Runs one frame of the 3-step teleport animation for a battle object (r5).
 *   timer > 3: if bit 2 clear → highlight the reserved panel;
 *              if bit 2 set   → just set r1=4 (the mask value lingers).
 *   timer == 3: spawn the teleport-out sparkle at the target panel.
 *   timer < 3: no visual for this step; just decrement.
 * After decrementing the timer:
 *   if still non-zero → return (r1 as set above, or unchanged for timer<3).
 *   if reached zero  → spawn teleport-in sparkle at current position,
 *                       commit the reserved panel, release reservation,
 *                       update coordinates/collision, refresh sprite,
 *                       restart the cycle (timer=3, hit element=8).
 */

/* Position triple stored at this offset in the battle object (3× u32 words). */
#define oBattleObject_PositionWords  0x34
/* Z-axis offset applied to the third coordinate word for sparkle placement. */
#define TELEPORT_Z_OFFSET  0x00100000u

static u32 ai_teleport_step(u32 battleObj_addr, u32 aiVars_addr, u32 r1_in)
{
    BattleObject *battleObj = G(BattleObject, battleObj_addr);
    AIAttackVars *aiVars = G(AIAttackVars, aiVars_addr);
    u32 timer = aiVars->StepTimer;
    u32 outR1 = r1_in;

    if (timer > AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        /* The assembly does mov r1,#4 then tst r0,r1.
         * r1 stays at 4 regardless of the branch direction. */
        outR1 = 4;
        if (!(timer & 4)) {
            /* Highlight the reserved future panel. */
            u32 fx = battleObj->FuturePanelX;
            u32 fy = battleObj->FuturePanelY;
            outR1 = call_object_highlightPanel_ai_teleportToPanelStep(fx, fy).r1;
        }
    } else if (timer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        /* Spawn the teleport-out sparkle at the target panel. */
        u32 fx = battleObj->FuturePanelX;
        u32 fy = battleObj->FuturePanelY;
        call_object_getCoordinatesForPanels_result_ai_teleportToPanelStep coord =
            call_object_getCoordinatesForPanels_ai_teleportToPanelStep(fx, fy);
        /* r1=coord.r0, r2=coord.r1, r3=Z_OFFSET, r4=0x15 */
        outR1 = call_spawn_t1_0x0_EffectObject_ai_teleportToPanelStep(
            coord.r0, coord.r1, TELEPORT_Z_OFFSET, 0x15).r1;
    }
    /* timer < 3: no visual; outR1 keeps the entry value. */

    /* Advance the step timer by one frame. */
    u32 newTimer = timer - 1;
    aiVars->StepTimer = newTimer;

    if (newTimer != 0)
        return outR1;

    /* Timer expired → teleport-in sequence. */

    /* Spawn the teleport-in sparkle at the object's stored position + Z. */
    u32 pos = battleObj_addr + oBattleObject_PositionWords;
    u32 px = LD32(pos);
    u32 py = LD32(pos + 4);
    u32 pz = LD32(pos + 8) + TELEPORT_Z_OFFSET;
    call_spawn_t1_0x0_EffectObject_ai_teleportToPanelStep(px, py, pz, 0x14);

    /* Commit the reserved panel as the object's actual position. */
    u32 futureX = battleObj->FuturePanelX;
    u32 futureY = battleObj->FuturePanelY;
    battleObj->PanelX = futureX;
    battleObj->PanelY = futureY;

    /* Release the panel reservation, recompute coordinates, update collision. */
    call_object_removePanelReserve_ai_teleportToPanelStep(futureX, futureY, battleObj_addr);
    call_object_setCoordinatesFromPanels_ai_teleportToPanelStep(battleObj_addr);
    call_object_updateCollisionPanels_ai_teleportToPanelStep(battleObj_addr);

    /* Refresh the sprite; its returned r1 is this function's output. */
    outR1 = call_ai_stepRefreshSprite(battleObj_addr).r1;

    /* Restart the teleport cycle: timer back to 3, hit element = 8. */
    aiVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    ST16(aiVars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);

    return outR1;
}

/* ai_teleportToPanelStep(r5 = battleObj, r7 = aiAttackVars, lr) -> r1; r4 comes
 * back as it was (the original pushes and pops it; spawn_t1_0x0_EffectObject
 * gets its argument in r4) */
Next ai_teleportToPanelStep(void) {
    u32 saved_r4 = R4;
    R1 = ai_teleport_step(R5, R7, R1);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStepDispatch_81128B2 ── */
/* AI attack-step dispatcher. The byte at oAIAttackVars_HitElement (in the
 * struct pointed to by r7) is used directly as a byte offset into the jump
 * table at off_81128C4; the selected handler is called with r0 = that byte
 * and r1 = its own table entry, while r5/r7 still hold the caller's values.
 * Everything this function "returns" in r1/r5/r8-r12 is simply whatever the
 * chosen handler leaves in those registers, so those outputs are never
 * copied around - the guest callee writes them straight into the register
 * file and they stay there. */

/* register form: indirect call through the AI step jump table (the original
 * does mov lr,pc; bx r1 with the address loaded from off_81128C4, Thumb bit
 * included). The handler's results land in R0/R1/R5/R8-R12 of the guest
 * register file, which only a register-form helper can leave in place. */
static u32 call_attack_step_handler_sub_81128B2(u32 handler, u32 element, u32 work, u32 aiVars) {
    R0 = element;       /* element byte that was hit */
    R1 = handler;       /* as in the original: r1 holds its own table entry */
    R5 = work;
    R7 = aiVars;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Read the hit element, look up the handler in the jump table and run it. */
static u32 run_attack_step_sub_81128B2(u32 work, u32 aiVars_addr) {
    AIAttackVars *aiVars = G(AIAttackVars, aiVars_addr);
    u32 element = aiVars->HitElement;
    u32 handler = LD32(A_off_81128C4 + element);
    return call_attack_step_handler_sub_81128B2(handler, element, work, aiVars_addr);
}

/* battle_aiAttackStepDispatch_81128B2(r5 = AI work ptr, r7 = AI attack vars, lr = return) ->
 * r0 plus whatever the selected handler leaves in r1/r5/r8-r12. */
Next battle_aiAttackStepDispatch_81128B2(void) {
    R0 = run_attack_step_sub_81128B2(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTick ── */
/* Tick one step of the AI's attack animation.
 * r0: attack-started flag (0 = this is the first step, so set the wind-up pose)
 * r5: battle object whose current animation is driven
 * r7: AI attack state whose step/hit timers live here */
static void ai_attack_step_tick(u32 attackStarted, u32 obj_addr, u32 vars_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIAttackVars *vars = G(AIAttackVars, vars_addr);
    /* First step: enter the attack wind-up with a neutral element */
    if (attackStarted == 0) {
        vars->AttackElement = 1;
        obj->CurAnim = 1;
    }

    /* Count this step down; the attack lands when the timer runs out */
    if (--vars->StepTimer == 0) {
        /* Impact: play the hit animation and record the hit element */
        obj->CurAnim = CUR_ANIM_SETTLE;
        ST16(vars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_START);
    }
}

/* ai_attackStepTick(r0 = attack-started flag, r5 = battle object, r7 = AI attack vars) -> none */
Next ai_attackStepTick(void) {
    ai_attack_step_tick(R0, R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_checkAnyHitFlag ── */
/* Check whether any hit flag in the object's collision data is set and, if so,
 * raise the object's "was hit" marker in ExtraVars.
 *
 * Returns the summed hit flags. If the object's current action is 0x0B the check
 * is skipped entirely and passThroughValue is returned unchanged. */
static u32 battle_checkAnyHitFlag_impl(u32 self_addr, u32 passThroughValue) {
    BattleObject *self = G(BattleObject, self_addr);
    /* Custom actions (0x0B) never run the hit-flag check. */
    if (self->CurAction == CUR_ACTION_FOLLOW_OWNER)
        return passThroughValue;

    CollisionData *collision = G(CollisionData, self->CollisionDataPtr);

    /* Sum the five hit-flag halfwords: any nonzero bit means a hit. */
    u32 hitFlags = collision->PanelDamage1
                 + (u32)collision->PanelDamage2
                 + collision->PanelDamage3
                 + collision->PanelDamage4
                 + collision->PanelDamage5;

    if (hitFlags != 0)
        ST32(self_addr + oBattleObject_ExtraVars, 1);

    return hitFlags;
}

/* battle_checkAnyHitFlag(object, pass-through value) -> hit flag sum */
Next battle_checkAnyHitFlag(void) {
    R1 = battle_checkAnyHitFlag_impl(R5, R1);
    RETURN_TO_CALLER();
}

/* ── battle_objectCleanupExtraAllocsAndDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_hp_gauge_state(u32 obj);
/* generated wrapper: sub_80D1EE8 calls its typed function reset_hp_gauge_state directly (C values, no guest registers) */
static inline void call_sub_80D1EE8(u32 obj) {
    reset_hp_gauge_state(obj);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectCleanupExtraAllocsAndDispatch;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectCleanupExtraAllocsAndDispatch call_battle_objectUpdateDispatchPhase_80165C2_battle_objectCleanupExtraAllocsAndDispatch(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result_battle_objectCleanupExtraAllocsAndDispatch){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle object cleanup: when the object is in phase 0, free its three optional
 * extra allocations (ExtraVars +8, +0xC, +0x10) that are non-null, then always
 * run the phase dispatcher. */

/* Frees one extra allocation through sub_80D1EE8, skipping null pointers. */
static void free_extra_alloc_if_set(u32 alloc) {
    if (alloc != 0)
        call_sub_80D1EE8(alloc);
}

/* Cleanup runs only in phase 0; the dispatcher call is made by the caller. */
static void battle_objectCleanupExtraAllocs(u32 object) {
    if (LD8(object + oBattleObject_CurPhase) != 0)
        return;
    free_extra_alloc_if_set(LD32(object + (oBattleObject_ExtraVars + 0x8)));
    free_extra_alloc_if_set(LD32(object + (oBattleObject_ExtraVars + 0xC)));
    free_extra_alloc_if_set(LD32(object + (oBattleObject_ExtraVars + 0x10)));
}

/* Passes the entry values of r2-r12 (except r10, which stays as on entry) to the
 * dispatcher. Assumes the cleanup calls leave r2-r4, r6-r9, r11 and r12 unchanged;
 * if sub_80D1EE8 is found to clobber any of them, this needs revisiting. */
static void battle_objectCleanupAndDispatch(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6,
                                            u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    battle_objectCleanupExtraAllocs(r5);
    call_battle_objectUpdateDispatchPhase_80165C2_battle_objectCleanupExtraAllocsAndDispatch(r2, r3, r4, r5, r6, r7, r8, r9, r11, r12);
}

/* battle_objectCleanupExtraAllocsAndDispatch at 0x08112A1E.
 * Outputs are whatever the dispatcher call leaves in the guest registers. */
Next battle_objectCleanupExtraAllocsAndDispatch(void) {
    battle_objectCleanupAndDispatch(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── snakearm_dispatchScriptStep ── */
/* SnakeArm boss AI: dispatch one step of the boss script through a jump table.
 *
 * The AI state (r6) stores a script id byte; this thunk uses it as a raw
 * offset into a two-entry word table to find the matching step handler,
 * then calls that handler with the caller's full register file intact.
 * The handler produces this function's outputs (r1, r5, r8-r12) directly. */

/* register form: the step handler is selected at run time from a jump table,
 * so no generated call wrapper covers it.  The handler must receive the
 * caller's register state unmodified except for r0 (script id) and r1 (its
 * own address), and it writes back r1, r5, r8-r12 as this thunk's outputs. */
static void snakearm_dispatch_script_step(u32 aiState) {
    u32 scriptId = LD8(aiState + oAIState_ScriptId);
    u32 handler  = LD32(A_off_8112A5C + scriptId);  /* raw byte offset, no scale */
    R0 = scriptId;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* snakearm_dispatchScriptStep(r4, r5, r6 = AI state, r7, r10, lr)
 *   -> r1, r5, r8, r9, r10, r11, r12; preserves r4, r6 */
Next snakearm_dispatchScriptStep(void) {
    snakearm_dispatch_script_step(R6);
    RETURN_TO_CALLER();
}

/* ── battle_aiSnakeArmStepInitStage4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r5; } call_battle_aiSnakeArmTickStep_8112A78_result;
/* register form: generated wrapper: battle_aiSnakeArmTickStep_8112A78 has no typed C interface yet */
static inline call_battle_aiSnakeArmTickStep_8112A78_result call_battle_aiSnakeArmTickStep_8112A78(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_aiSnakeArmTickStep_8112A78);
    return (call_battle_aiSnakeArmTickStep_8112A78_result){ R1, R5 };
}

/* Stage-4 step initializer for the snake-arm AI: read this AI's version byte,
 * look up the step timer in the per-version table, store it along with script
 * id 4 into the AI state, then call the shared tick step, whose r1/r5 results
 * are this function's results. */
static call_battle_aiSnakeArmTickStep_8112A78_result snake_arm_init_stage4(u32 data, u32 r5, u32 state, u32 r7) {
    u32 version_table = A_byte_81129D6;
    u32 version = LD8(data + oAIData_Version_16);

    ST16(state + oAIState_Timer, LD8(version_table + version));
    ST8(state + oAIState_ScriptId, 4);

    /* register form: battle_aiSnakeArmTickStep_8112A78 receives the version
     * table pointer in r1 and passes it straight through to its r1 result,
     * but the generated wrapper only covers r4-r7, so r1 must be set here. */
    R1 = version_table;

    return call_battle_aiSnakeArmTickStep_8112A78(data, r5, state, r7);
}

/* battle_aiSnakeArmStepInitStage4: 08112A64-08112A78 THUMB, bn6f asm32.s:9909 */
/*   inputs:  r4 r5 r6 r7 r10 lr
 *   outputs: r1 r5
 *   clobbers (unused by callers): nz c v r0 r2 r3 lr
 *   preserved: r4 r5 r6 r7 */
Next battle_aiSnakeArmStepInitStage4(void) {
    call_battle_aiSnakeArmTickStep_8112A78_result res =
        snake_arm_init_stage4(R4, R5, R6, R7);
    R1 = res.r1;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiSnakeArmTickStep_8112A78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_object_setAttack0_result_battle_aiSnakeArmTickStep_8112A78;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battle_aiSnakeArmTickStep_8112A78 call_object_setAttack0_battle_aiSnakeArmTickStep_8112A78(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battle_aiSnakeArmTickStep_8112A78){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7; } call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_battle_aiSnakeArmTickStep_8112A78;
/* register form: generated wrapper: FindBattleActorsWithNonzeroParam_ReturnCountAndSum has no typed C interface yet */
static inline call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_battle_aiSnakeArmTickStep_8112A78 call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_battle_aiSnakeArmTickStep_8112A78(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(FindBattleActorsWithNonzeroParam_ReturnCountAndSum);
    return (call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_battle_aiSnakeArmTickStep_8112A78){ R0, R1, R3, R4, R5, R6, R7 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battle_aiSnakeArmTickStep_8112A78(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* battle_aiSnakeArmTickStep_8112A78: Snake Arm AI per-frame tick.
 * Decrements the attack countdown, triggers the dash when ready,
 * and configures per-difficulty attack parameters.
 * Returns r1 (last attack-init or scan result); r5 is preserved. */
static u32 snake_arm_tick(u32 ai_data_addr, u32 obj_addr, u32 ai_state_addr,
                          u32 attack_vars_addr, u32 r1_in) {
    AIData *ai_data = G(AIData, ai_data_addr);
    BattleObject *obj = G(BattleObject, obj_addr);
    AIState *ai_state = G(AIState, ai_state_addr);
    AIAttackVars *attack_vars = G(AIAttackVars, attack_vars_addr);
    /* Always clear the "trigger fired" flag at the start of each tick */
    ST32(obj_addr + oBattleObject_ExtraVars + 0x14, 0);

    /* Advance the countdown timer */
    u32 timer = ai_state->Timer;
    if (timer != 0xFF) {
        timer -= 1;
        ai_state->Timer = timer;
        if (timer == 0) {
            /* Timer expired → prepare the attack (pick a panel, set attack 0xA) */
            attack_vars->PanelChooseCallback = A_ai_pickRandomPanelExcludingSelf + 1;
            call_object_setAttack0_result_battle_aiSnakeArmTickStep_8112A78 prep = call_object_setAttack0_battle_aiSnakeArmTickStep_8112A78(0xA, obj_addr);
            ai_state->ScriptId = 0;
            return prep.r1;
        }
    }

    /* Timer is 0xFF or still counting: check whether the attack should fire */
    if (LD32(obj_addr + oBattleObject_ExtraVars) == 0)
        return r1_in;

    /* Disarm the trigger so it won't fire again next frame */
    ST32(obj_addr + oBattleObject_ExtraVars, 0);

    /* Reject if enemies occupy the snake's own target row (0x74) */
    call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_battle_aiSnakeArmTickStep_8112A78 scan_own =
        call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_battle_aiSnakeArmTickStep_8112A78(0x74, 0x7F, 0x84, obj_addr);
    if (scan_own.r0 != 0)
        return scan_own.r1;

    /* Reject if enemies occupy the player's row (0x64) */
    call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_battle_aiSnakeArmTickStep_8112A78 scan_player =
        call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_battle_aiSnakeArmTickStep_8112A78(0x64, 0x7F, 0x84, obj_addr);
    if (scan_player.r0 != 0)
        return scan_player.r1;

    /* Reject if the disable flag (bit 15) is set */
    u32 flags = call_object_getFlag_battle_aiSnakeArmTickStep_8112A78(obj_addr);
    if (flags & 0x8000)
        return 0x8000;

    /* All checks passed: mark triggered and load difficulty-scaled parameters */
    ST32(obj_addr + oBattleObject_ExtraVars + 0x14, 1);

    u32 tier = ai_data->Version_16;
    attack_vars->AiDifficultyTier = tier;

    attack_vars->StepTimer = LD8(tier + A_byte_81129DC);
    attack_vars->ChargeCycles = LD8(tier + A_byte_81129E2);
    attack_vars->AttackDuration = LD8(tier + A_byte_81129E8);
    attack_vars->Damage = LD8(tier + A_byte_81129D0);

    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;
    attack_vars->AttackBoost2 = 0x64;
    attack_vars->TimerOrCycles = 0x68;

    /* Reset sub-state fields for the dash */
    ST32(obj_addr + oBattleObject_ExtraVars + 0x8,  0);
    ST32(obj_addr + oBattleObject_ExtraVars + 0xC,  0);
    ST32(obj_addr + oBattleObject_ExtraVars + 0x10, 0);

    /* Initialise attack 0xB (Snake Arm dash) */
    call_object_setAttack0_result_battle_aiSnakeArmTickStep_8112A78 final = call_object_setAttack0_battle_aiSnakeArmTickStep_8112A78(0xB, obj_addr);
    return final.r1;
}

/* battle_aiSnakeArmTickStep_8112A78(r4=ai_data, r5=obj, r6=ai_state, r7=attack_vars,
 *   r10, lr) -> r1 */
Next battle_aiSnakeArmTickStep_8112A78(void) {
    R1 = snake_arm_tick(R4, R5, R6, R7, R1);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchAIAttackByElement ── */
/* Calls the AI attack routine at the given table entry. The routine is entered
 * with r0 = hit element and r1 = routine address, as the original sets them. */
static void jump_to_ai_attack_routine(u32 hitElement, u32 routine) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = hitElement;
    R1 = routine;
    GUEST_CALL_ADDR(R1);
}

/* Looks up the routine for the attacker's hit element and runs it. The routine
 * returns its own results, which stay in the registers. */
static void dispatch_ai_attack_by_element(u32 attackVars_addr) {
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    u32 hitElement = attackVars->HitElement;
    u32 routine = LD32(A_off_8112DB0 + hitElement);
    jump_to_ai_attack_routine(hitElement, routine);
}

/* battle_dispatchAIAttackByElement(r7 = attack vars) -> routine's registers.
 * Returns to the caller like the original's pop {pc}. */
Next battle_dispatchAIAttackByElement(void) {
    /* register form: the routine call overwrites LR; restore the caller's return address that the original pops */
    u32 returnAddr = LR;
    dispatch_ai_attack_by_element(R7);
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepChooseFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_attackStepChooseFrontPanel;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_attackStepChooseFrontPanel call_object_getFrontDirection_ai_attackStepChooseFrontPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_attackStepChooseFrontPanel){ R0 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_ai_attackStepChooseFrontPanel;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_attackStepChooseFrontPanel call_GetAllianceDependentPanelParamArgs_ai_attackStepChooseFrontPanel(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_attackStepChooseFrontPanel){ R2, R3 };
}

typedef struct { u32 r0, r1, r5; } call_object_getFirstPanelInDirectionFiltered_result;
/* register form: generated wrapper: object_getFirstPanelInDirectionFiltered has no typed C interface yet */
static inline call_object_getFirstPanelInDirectionFiltered_result call_object_getFirstPanelInDirectionFiltered(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_getFirstPanelInDirectionFiltered);
    return (call_object_getFirstPanelInDirectionFiltered_result){ R0, R1, R5 };
}

typedef struct { u32 r0, r1, r5; } call_sub_80E3CF2_result;
/* register form: generated wrapper: battleObject_spawnPanelObjectAt_80E3CF2 has no typed C interface yet */
static inline call_sub_80E3CF2_result call_sub_80E3CF2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_spawnPanelObjectAt_80E3CF2);
    return (call_sub_80E3CF2_result){ R0, R1, R5 };
}

/* Result registers the original leaves in R1 (chosen panel X) and R5 (result panel data). */
typedef struct { u32 r1; u32 r5; } ai_panel_result;

/* Per-frame tick of the AI front-panel attack step.
 * First tick initializes element, timer, and wind-up animation.
 * When the step timer expires, queries the panel directly ahead of the attacker
 * and resolves the hit through battleObject_spawnPanelObjectAt_80E3CF2. */
static ai_panel_result ai_attack_tick(u32 object, u32 ai_vars,
                                      u32 in_r1, u32 in_r5) {
    /* First entry: activate element, clear callback, seed timer, start wind-up anim. */
    if (LD8(ai_vars + oAIAttackVars_AttackElement) == 0) {
        ST8(ai_vars + oAIAttackVars_AttackElement, 1);
        ST32(ai_vars + oAIAttackVars_PanelChooseCallback, 0);
        ST16(ai_vars + oAIAttackVars_StepTimer,
             (u16)LD8(ai_vars + oAIAttackVars_AttackBoost2));
        ST8(object + oBattleObject_CurAnim, 1);
    }

    /* Decrement step timer; exit early while the wind-up is still counting down. */
    u32 timer = (u32)LD16(ai_vars + oAIAttackVars_StepTimer) - 1;
    ST16(ai_vars + oAIAttackVars_StepTimer, (u16)timer);
    if ((s32)timer > 0)
        return (ai_panel_result){ in_r1, in_r5 };

    /* register form: wrapper calls pass values through R4/R6/R7 as argument
     * registers; the original pushes and pops them to keep them preserved. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;

    /* Determine which direction the attacker is facing. */
    u32 front_dir = call_object_getFrontDirection_ai_attackStepChooseFrontPanel(object).r0;

    /* Gather panel coordinates and alliance-dependent direction parameters. */
    u32 panel_x = LD8(object + oBattleObject_PanelX);
    u32 panel_y = LD8(object + oBattleObject_PanelY);
    call_GetAllianceDependentPanelParamArgs_result_ai_attackStepChooseFrontPanel args =
        call_GetAllianceDependentPanelParamArgs_ai_attackStepChooseFrontPanel(A_byte_8112E24, object);

    /* Find the first valid panel in the facing direction. */
    call_object_getFirstPanelInDirectionFiltered_result filtered =
        call_object_getFirstPanelInDirectionFiltered(
            panel_x, panel_y, args.r2, args.r3, front_dir);

    /* Resolve the attack: pass filtered panel, scratch data, boost, and
     * buffer pointers to the generic handler. */
    u32 scratch = LD32(ai_vars + oAIAttackVars_ScratchVar);
    u32 boost   = LD8(ai_vars + oAIAttackVars_AttackBoost2);

    call_sub_80E3CF2_result outcome =
        call_sub_80E3CF2(filtered.r0, filtered.r1, scratch, 0x0C0000,
                         boost, filtered.r5, ai_vars + 0x16, 0x4C + filtered.r5);

    /* register form: restore preserved registers after wrapper calls clobbered them. */
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;

    /* Store chosen-panel callback and advance AI sub-state to 4 (active hit). */
    ST32(ai_vars + oAIAttackVars_PanelChooseCallback, outcome.r0);
    ST16(ai_vars + oAIAttackVars_HitElement, 4);

    return (ai_panel_result){ outcome.r1, outcome.r5 };
}

/* ai_attackStepChooseFrontPanel(r5 = BattleObject, r7 = AIAttackVars) -> r1, r5 */
Next ai_attackStepChooseFrontPanel(void) {
    ai_panel_result res = ai_attack_tick(R5, R7, R1, R5);
    R1 = res.r1;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_initBeastOutAttack_8112E34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r5, r6, r7; } call_battle_spawnOwnedObject54_result_battle_initBeastOutAttack_8112E34;
/* register form: generated wrapper: battle_spawnOwnedObject54 has no typed C interface yet */
static inline call_battle_spawnOwnedObject54_result_battle_initBeastOutAttack_8112E34 call_battle_spawnOwnedObject54_battle_initBeastOutAttack_8112E34(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnOwnedObject54);
    return (call_battle_spawnOwnedObject54_result_battle_initBeastOutAttack_8112E34){ R0, R3, R5, R6, R7 };
}

void set_object_extra_flag14(u32 object);
/* generated wrapper: battle_SetObjectExtraFlag14_80C4086 calls its typed function set_object_extra_flag14 directly (C values, no guest registers) */
static inline void call_battle_SetObjectExtraFlag14_80C4086(u32 object) {
    set_object_extra_flag14(object);
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_initBeastOutAttack_8112E34;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_initBeastOutAttack_8112E34 call_object_getFrontDirection_battle_initBeastOutAttack_8112E34(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_initBeastOutAttack_8112E34){ R0 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_object_setCounterTime_result_battle_initBeastOutAttack_8112E34;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_battle_initBeastOutAttack_8112E34 call_object_setCounterTime_battle_initBeastOutAttack_8112E34(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_battle_initBeastOutAttack_8112E34){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn parameter loaded from the literal pool at dword_8113074 (bn6f). */
#define BEAST_OUT_SPAWN_PARAM 0x12810
#define BEAST_OUT_COUNTER_FRAMES 0x1E

/* Registers the function leaves behind: r1 and r3 from the counter call, r5 is the actor. */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} BeastOutAttackRegs;

/* Starts the beast-out attack when the actor has a related object 1.
 * If the related pointer is zero, the hit element is set to 0x0C instead.
 * Any other value leaves the attack state unchanged. */
static BeastOutAttackRegs init_beast_out_attack(u32 actor_addr, u32 ai_vars_addr, u32 r1_in, u32 r3_in) {
    BattleObject *actor = G(BattleObject, actor_addr);
    AIAttackVars *ai_vars = G(AIAttackVars, ai_vars_addr);
    BeastOutAttackRegs out = { r1_in, r3_in, actor_addr };
    BattleObject *related = G(BattleObject, actor->RelatedObject1Ptr);

    if ((u32)(uintptr_t)related == 1) {
        /* Switch the actor to the beast-out animation and clear the panel callback. */
        actor->CurAnim = CUR_ANIM_SETTLE;
        ai_vars->PanelChooseCallback = 0;

        /* Spawn the beast object and remember it for later steps. */
        u32 beast = call_battle_spawnOwnedObject54_battle_initBeastOutAttack_8112E34(0, 0, 0, 0, BEAST_OUT_SPAWN_PARAM, actor_addr).r0;
        ST32(ai_vars_addr + oAIAttackVars_ScratchVar, beast);
        call_battle_SetObjectExtraFlag14_80C4086(beast);

        /* Timer = sub-step index * 10. */
        u8 sub_step = ai_vars->SubStepIndex;
        G(BattleObject, beast)->Timer = sub_step * 10;

        /* Record the facing direction and start the counter. */
        u32 front = call_object_getFrontDirection_battle_initBeastOutAttack_8112E34(actor_addr).r0;
        ST32(ai_vars_addr + oAIAttackVars_AiAttackParam, front);

        call_object_setCounterTime_battle_initBeastOutAttack_8112E34(BEAST_OUT_COUNTER_FRAMES, actor_addr);
        ST16(ai_vars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
    } else if (related == 0) {
        ST16(ai_vars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_INTRO);
    }

    return out;
}

/* battle_initBeastOutAttack_8112E34: r5 = actor, r7 = AI attack vars.
 * Outputs r1, r3 (passed through on the non-spawn paths) and r5. */
Next battle_initBeastOutAttack_8112E34(void) {
    BeastOutAttackRegs out = init_beast_out_attack(R5, R7, R1, R3);
    R1 = out.r1;
    R3 = out.r3;
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_advanceSequenceStep_8112E7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover, scratch2, scratch3, scratch4, battleObject, scratch6, attackVars; } call_ai_DealQueuedAttackDamage_8112F34_result;
/* register form: generated wrapper: ai_DealQueuedAttackDamage_8112F34 has no typed C interface yet */
static inline call_ai_DealQueuedAttackDamage_8112F34_result call_ai_DealQueuedAttackDamage_8112F34(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_DealQueuedAttackDamage_8112F34);
    return (call_ai_DealQueuedAttackDamage_8112F34_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 targetValid, leftover, scratch3, battleObject; } call_ai_checkAttackTargetPanelState_result;
/* register form: generated wrapper: ai_checkAttackTargetPanelState has no typed C interface yet */
static inline call_ai_checkAttackTargetPanelState_result call_ai_checkAttackTargetPanelState(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_checkAttackTargetPanelState);
    return (call_ai_checkAttackTargetPanelState_result){ R0, R1, R3, R5 };
}

typedef struct { u32 leftover; } call_battle_ResetObjectTimerTo8_80C4072_result_sub_8112E7C;
/* register form: generated wrapper: battle_ResetObjectTimerTo8_80C4072 has no typed C interface yet */
static inline call_battle_ResetObjectTimerTo8_80C4072_result_sub_8112E7C call_battle_ResetObjectTimerTo8_80C4072_sub_8112E7C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ResetObjectTimerTo8_80C4072);
    return (call_battle_ResetObjectTimerTo8_80C4072_result_sub_8112E7C){ R1 };
}

/* Runs one tick of the multi-step AI attack. attackVars is the AI attack vars block and
 * battleObject is the attacker handed to the callees. calleeValue holds the leftover value
 * of the last routine called; it is not touched if none is called. */
static void ai_attack_step_sub_8112E7C(u32 battleObject, u32 attackVars, u32 *calleeValue) {
    /* First tick of the step: deal the queued damage and start the step timer. */
    if (G(AIAttackVars, attackVars)->AttackElement == 0) {
        G(AIAttackVars, attackVars)->AttackElement = 1;
        call_ai_DealQueuedAttackDamage_8112F34_result queued =
            call_ai_DealQueuedAttackDamage_8112F34(battleObject, attackVars);
        *calleeValue = queued.leftover;
        battleObject = queued.battleObject;
        attackVars = queued.attackVars;
        G(AIAttackVars, attackVars)->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
    }

    AIAttackVars *attack = G(AIAttackVars, attackVars);

    /* Count down the step timer; keep waiting while it is still positive. */
    s32 stepTimer = attack->StepTimer - 1;
    attack->StepTimer = stepTimer;
    if (stepTimer > 0)
        return;

    /* Step finished: count down the remaining sub-steps. */
    u32 subStep = attack->SubStepIndex - 1;
    attack->SubStepIndex = subStep;

    /* Last sub-step: reset the object timer and set the hit element. */
    if (subStep == 0) {
        /* The object pointer is a full word starting at the scratch field. */
        call_battle_ResetObjectTimerTo8_80C4072_result_sub_8112E7C reset =
            call_battle_ResetObjectTimerTo8_80C4072_sub_8112E7C(*(u32 *)&attack->ScratchVar);
        *calleeValue = reset.leftover;
        /* Halfword store: also clears the attack element byte. */
        *(u16 *)&attack->HitElement = AI_ATTACK_STEP_INTRO;
        return;
    }

    /* Otherwise check the target panel. If it is not valid, mirror the attack
     * parameter and check again. */
    attack->AttackElement = 0;
    call_ai_checkAttackTargetPanelState_result check =
        call_ai_checkAttackTargetPanelState(battleObject, attackVars);
    *calleeValue = check.leftover;
    battleObject = check.battleObject;
    if (check.targetValid != 0)
        return;

    /* The parameter is negated as a full word. */
    u32 attackParam = *(u32 *)&attack->AiAttackParam;
    *(u32 *)&attack->AiAttackParam = 0u - attackParam;
    check = call_ai_checkAttackTargetPanelState(battleObject, attackVars);
    *calleeValue = check.leftover;
}

/* aiAttack_advanceSequenceStep_8112E7C: r5 and r7 in, sequence advanced in memory; r1 is the
 * last callee's leftover (unchanged if none ran); r3 and r5 are left by the callees. */
Next aiAttack_advanceSequenceStep_8112E7C(void) {
    u32 calleeValue = R1;
    ai_attack_step_sub_8112E7C(R5, R7, &calleeValue);
    R1 = calleeValue;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickAnimAndExitState_8112EC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_sprite_getFrameParameters_result_sub_8112EC4;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_8112EC4 call_sprite_getFrameParameters_sub_8112EC4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_8112EC4){ R0, R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_8112EC4;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_8112EC4 call_object_exitAttackState_sub_8112EC4(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_8112EC4){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of one attack-AI tick: the registers the original leaves behind. */
typedef struct {
    u32 r1;
    u32 r3;
} AttackTickResult;

/* Advance the attack state for one object.
 * obj:          the battle object (r5)
 * extra_arg:    passed through to object_exitAttackState (r6)
 * attack_vars:  the object's AI attack variables (r7)
 * prev_r1/r3:   returned unchanged on paths that do not write them */
static AttackTickResult ai_attack_tick_sub_8112EC4(BattleObject *obj, u32 extra_arg, AIAttackVars *attack_vars,
                                       u32 prev_r1, u32 prev_r3) {
    AttackTickResult out = { prev_r1, prev_r3 };

    /* First tick of the attack: mark it started, switch the animation,
     * and load the step timer from the attack's duration. */
    if (attack_vars->AttackElement == 0) {
        attack_vars->AttackElement = 1;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        attack_vars->StepTimer = attack_vars->AttackDuration;
    }

    /* While an animation is playing, stop it once its frame parameters
     * have the 0x80 flag set. */
    if (obj->CurAnim != 0) {
        call_sprite_getFrameParameters_result_sub_8112EC4 frame = call_sprite_getFrameParameters_sub_8112EC4((u32)(uintptr_t)obj);
        out.r1 = 0x80;
        out.r3 = frame.r3;
        if (frame.r0 & 0x80)
            obj->CurAnim = 0;
    }

    /* Count the step timer down. Leave the attack state when it reaches zero
     * or below (signed comparison, as the original's bgt). */
    {
        u16 timer = attack_vars->StepTimer;
        s32 next = timer - 1;
        attack_vars->StepTimer = next;
        if (next <= 0) {
            call_object_exitAttackState_result_sub_8112EC4 exited =
                call_object_exitAttackState_sub_8112EC4((u32)(uintptr_t)obj, extra_arg, (u32)(uintptr_t)attack_vars);
            out.r1 = exited.r1;
            out.r3 = exited.r3;
        }
    }
    return out;
}

/* aiAttack_tickAnimAndExitState_8112EC4(r5 = object, r6 = extra, r7 = attack vars, lr) -> r1, r3 */
Next aiAttack_tickAnimAndExitState_8112EC4(void) {
    AttackTickResult out = ai_attack_tick_sub_8112EC4(G(BattleObject, R5), R6, G(AIAttackVars, R7), R1, R3);
    R1 = out.r1;
    R3 = out.r3;
    RETURN_TO_CALLER();
}

/* ── ai_checkAttackTargetPanelState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_ai_checkAttackTargetPanelState;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_checkAttackTargetPanelState call_GetAllianceDependentPanelParamArgs_ai_checkAttackTargetPanelState(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_checkAttackTargetPanelState){ R2, R3 };
}

typedef struct { u32 r0, r3, r4, r5; } call_object_checkPanelParameters_result_ai_checkAttackTargetPanelState;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_ai_checkAttackTargetPanelState call_object_checkPanelParameters_ai_checkAttackTargetPanelState(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_ai_checkAttackTargetPanelState){ R0, R3, R4, R5 };
}

/* ai_checkAttackTargetPanelState: 08112EFA-08112F34 THUMB, bn6f asm32.s:10743
 *
 * Sums the AI attack offset into the target panel X, looks up the panel
 * parameters for the current alliance, and if the target panel passes the
 * check, stores the new target panel X and Y in the attack vars.
 * Returns the new target X, which the original leaves in r1. */
static u32 check_attack_target_panel(AIAttackVars *attackVars, u32 allianceReg) {
    u32 targetX = attackVars->TargetPanelX
                + LD32((uintptr_t)attackVars + oAIAttackVars_AiAttackParam);
    u32 targetY = attackVars->TargetPanelY;

    call_GetAllianceDependentPanelParamArgs_result_ai_checkAttackTargetPanelState alliance =
        call_GetAllianceDependentPanelParamArgs_ai_checkAttackTargetPanelState(A_byte_8112F24, allianceReg);

    call_object_checkPanelParameters_result_ai_checkAttackTargetPanelState check =
        call_object_checkPanelParameters_ai_checkAttackTargetPanelState(targetX, targetY, alliance.r2, alliance.r3);

    /* Only commit the new target panel if the check passed. */
    if (check.r0 != 0) {
        attackVars->TargetPanelX = targetX;
        attackVars->TargetPanelY = targetY;
    }
    return targetX;
}

/* Entry point: r5 = alliance register, r7 = attack vars pointer -> r1 */
Next ai_checkAttackTargetPanelState(void) {
    R1 = check_attack_target_panel(G(AIAttackVars, R7), R5);
    RETURN_TO_CALLER();
}

/* ── ai_DealQueuedAttackDamage_8112F34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 object, status, extra, flags; } call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result;
/* register form: generated wrapper: battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84 has no typed C interface yet */
static inline call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84);
    return (call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result){ R1, R2, R3, R5 };
}

/* Base key of the damage object's spawn; the attack step is added to it. */
enum { DAMAGE_SPAWN_KEY_BASE = 0xA00 };

/* Results written back to the guest registers. keep_a and keep_b are the
 * values the caller passed in; they come back unchanged (the original pops them). */
typedef struct {
    u32 object, status, extra, keep_a, flags, keep_b;
} AiDealDamageRegs;

/* Spawn the queued attack's damage object on the attacker's target panel.
 * The spawn key is the base plus the attack step index; the damage value is
 * the 32-bit word formed by the Damage and ExtraDamage halfwords. */
static AiDealDamageRegs ai_deal_queued_attack_damage(u32 keep_a, u32 object_ref, u32 keep_b, AIAttackVars *vars) {
    u32 panel_x = vars->TargetPanelX;
    u32 panel_y = vars->TargetPanelY;
    u32 step = vars->AttackStepIndex;
    u32 damage = (u32)vars->Damage | ((u32)vars->ExtraDamage << 16);
    u32 spawn_key = DAMAGE_SPAWN_KEY_BASE + step;

    call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result res =
        call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84(
            panel_x, panel_y, 0, 0, spawn_key, object_ref, damage);

    AiDealDamageRegs out = { res.object, res.status, res.extra, keep_a, res.flags, keep_b };
    return out;
}

/* ai_DealQueuedAttackDamage_8112F34: thin adapter. */
Next ai_DealQueuedAttackDamage_8112F34(void) {
    AiDealDamageRegs out = ai_deal_queued_attack_damage(R4, R5, R6, G(AIAttackVars, R7));
    R1 = out.object, R2 = out.status, R3 = out.extra, R4 = out.keep_a, R5 = out.flags, R6 = out.keep_b;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementHandler_8112F4E ── */
/* Routine table indexed by hit element. The index is a byte offset, not a
 * scaled entry number, as in the original `ldr r1, [r1, r0]`. Entries carry
 * the Thumb bit (+1), which the code-address call handles. */

/* Calls a handler through its code address (mov lr, pc; bx r1). Passes the
 * same registers the original sets before the bx: r0 = hit element,
 * r1 = handler address, r7 = attack vars. */
static void call_hit_element_handler_sub_8112F4E(u32 handler, u32 attack_vars, u32 hit_element) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = hit_element;
    R1 = handler;
    R7 = attack_vars;
    GUEST_CALL_ADDR(handler);
}

/* Looks up the handler for this attack's hit element and runs it. */
static void dispatch_attack_by_hit_element(AIAttackVars *attack_vars) {
    u32 hit_element = attack_vars->HitElement;
    u32 handler = LD32(A_off_8112F60 + hit_element);
    call_hit_element_handler_sub_8112F4E(handler, (uintptr_t)attack_vars, hit_element);
}

/* aiAttack_dispatchHitElementHandler_8112F4E: inputs r7 = attack vars, lr = return address.
 * The handler's own outputs (r1 r3 r5 r8-r12) are left in place by the call.
 * lr is restored so the return goes back to the original caller. */
Next aiAttack_dispatchHitElementHandler_8112F4E(void) {
    u32 return_addr = LR;
    dispatch_attack_by_hit_element(G(AIAttackVars, R7));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_stepPanelAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_ai_stepPanelAttack;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_ai_stepPanelAttack call_sprite_getFrameParameters_ai_stepPanelAttack(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_ai_stepPanelAttack){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3, r5; } call_sub_80E3CF2_result_ai_stepPanelAttack;
/* register form: generated wrapper: battleObject_spawnPanelObjectAt_80E3CF2 has no typed C interface yet */
static inline call_sub_80E3CF2_result_ai_stepPanelAttack call_sub_80E3CF2_ai_stepPanelAttack(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_spawnPanelObjectAt_80E3CF2);
    return (call_sub_80E3CF2_result_ai_stepPanelAttack){ R0, R1, R3, R5 };
}

typedef struct {
    u32 r1, r3, r5;
    u32 r4, r6, r7;
} PanelAttackResult;

/* AI step for a panel attack: first call picks the attack element and plays
 * animation 1; later calls wait for the animation flag 0x80 and then spawn
 * the panel attack and store it as the panel-choose callback.
 * r4/r6/r7 are the caller's values; the original restores them, so they are
 * returned unchanged for the adapter to write back after the wrapper call
 * has overwritten those registers. */
static PanelAttackResult ai_step_panel_attack(u32 r1, u32 r3, u32 obj_addr, u32 attackVars_addr,
                                              u32 r4, u32 r6) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    PanelAttackResult out;
    out.r1 = r1;
    out.r3 = r3;
    out.r5 = obj_addr;
    out.r4 = r4;
    out.r6 = r6;
    out.r7 = attackVars_addr;

    if (attackVars->AttackElement == 0) {
        /* First step: set element, clear callback, start animation 1 */
        attackVars->AttackElement = 1;
        attackVars->PanelChooseCallback = 0;
        obj->CurAnim = 1;
        return out;
    }

    call_sprite_getFrameParameters_result_ai_stepPanelAttack frame = call_sprite_getFrameParameters_ai_stepPanelAttack(obj_addr);
    out.r1 = 0x80;
    out.r3 = frame.r3;
    if ((frame.r0 & 0x80) == 0)
        return out;

    /* Animation reached its trigger frame: spawn the attack on the object's panel */
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 scratch = LD32(attackVars_addr + oAIAttackVars_ScratchVar);
    u32 boost = attackVars->AttackBoost2 | 0x100;

    call_sub_80E3CF2_result_ai_stepPanelAttack res = call_sub_80E3CF2_ai_stepPanelAttack(
        panelX, panelY, scratch, 0xC << 16, boost, obj_addr,
        attackVars_addr + 0x16, obj_addr + 0x4C);

    attackVars->PanelChooseCallback = res.r0;
    ST16(attackVars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_START);

    out.r1 = res.r1;
    out.r3 = res.r3;
    out.r5 = res.r5;
    return out;
}

/* ai_stepPanelAttack(r5 = battle object, r7 = AI attack vars) -> r1, r3, r5 */
Next ai_stepPanelAttack(void) {
    PanelAttackResult res = ai_step_panel_attack(R1, R3, R5, R7, R4, R6);
    R1 = res.r1;
    R3 = res.r3;
    R5 = res.r5;
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackState_SetupSpecial_8112FBA ── */
/* register form: calls battle_spawnOwnedObject54 outside this file, which has no typed C interface yet */
static u32 call_sub_80C4038(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    R0 = a0; R1 = a1; R2 = a2; R3 = a3; R4 = a4;
    GUEST_CALL(battle_spawnOwnedObject54);
    return R0;
}

/* register form: calls battle_SetObjectExtraFlag14_80C4086 outside this file, which has no typed C interface yet */
static u32 battle_SetObjectExtraFlag14_helper(void) {
    GUEST_CALL(battle_SetObjectExtraFlag14_80C4086);
    return R0;
}

/* register form: calls object_getFrontDirection outside this file, which has no typed C interface yet */
static s32 object_getFrontDirection_helper(void) {
    GUEST_CALL(object_getFrontDirection);
    return (s32)R0;
}

/* register form: calls object_setCounterTime outside this file, which has no typed C interface yet */
static u32 object_setCounterTime_helper(u32 frames) {
    R0 = frames;
    GUEST_CALL(object_setCounterTime);
    return R0;
}

/* "Special" attack setup on an AI attacker.
 * Phase depends on attacker.oBattleObject_RelatedObject1Ptr:
 *   1 -> set attacker anim=2, clear AI Unk_28, look up the victim object
 *        (battle_spawnOwnedObject54 with payload 0x12810) and store as AI Unk_30, turn the
 *        victim's extra flag 14 on, set its timer to AI Unk_0e * 10, save the
 *        front direction as AI Unk_34, set the counter time to 30 frames,
 *        and write AI Unk_00 = 8.
 *   0 -> write AI Unk_00 = 0xC (a different phase).
 *   anything else -> leave AI Unk_00 untouched.
 * Returns the value the original leaves in r0. */
static u32 do_ai_special_attack(BattleObject *attacker, AIAttackVars *ai_vars) {
    BattleObject *related = G(BattleObject, attacker->RelatedObject1Ptr);
    u32 final_r0 = (u32)(uintptr_t)related;

    if ((u32)(uintptr_t)related == 1) {
        attacker->CurAnim = CUR_ANIM_SETTLE;
        ai_vars->PanelChooseCallback = 0;

        u32 victim = call_sub_80C4038(0, 0, 0, 0, 0x12810);
        ST32((u32)(uintptr_t)ai_vars + oAIAttackVars_ScratchVar, victim);

        BattleObject *flag_target = G(BattleObject, battle_SetObjectExtraFlag14_helper());
        u32 scaled = (u32)ai_vars->SubStepIndex * 0xA;
        flag_target->Timer = scaled;

        ST32((u32)(uintptr_t)ai_vars + oAIAttackVars_AiAttackParam, object_getFrontDirection_helper());

        object_setCounterTime_helper(0x1E);
        ST16((u32)(uintptr_t)ai_vars + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
        final_r0 = 8;
    } else if (related == 0) {
        ST16((u32)(uintptr_t)ai_vars + oAIAttackVars_HitElement, AI_ATTACK_STEP_INTRO);
        final_r0 = 0xC;
    }

    return final_r0;
}

Next ai_attackState_SetupSpecial_8112FBA(void) {
    u32 result = do_ai_special_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result;
    SET_FLAGS_CMP(result, 0);
    RETURN_TO_CALLER();
}

/* ── ai_8113038 ── */
#define ANIM_END_MARKER 0x80 /* frame-parameter bit marking the end of an animation */

/* register form: calls sprite_getFrameParameters outside this file, which has no typed C interface yet */
static u32 sprite_frame_params(u32 anim) {
    R0 = anim;
    GUEST_CALL(sprite_getFrameParameters);
    return R0;
}

/* register form: calls object_exitAttackState outside this file, which has no typed C interface yet */
u32 exit_attack_state(u32 frames_left, u32 r1_in) {
    R0 = frames_left; /* the expired countdown, as the original passes it */
    R1 = r1_in;       /* the original's end-marker mask is still in r1 here */
    GUEST_CALL(object_exitAttackState);
    return R1;        /* this call decides the r1 ai_8113038's caller sees */
}

/* Advance a battle object's attack state by one frame (its AIAttackVars at `attack`).
 * The first frame marks the attack started, switches the object to animation 3
 * and loads the duration from Unk_18 into the countdown at Unk_10.  Each frame,
 * a running animation is stopped once its frame parameters report the end
 * marker, and when the countdown expires the object leaves the attack state.
 * Returns the value the caller reads back: the end-marker mask once the
 * animation check has run, otherwise the carried-in value or whatever the
 * exit call left behind. */
static u32 step_attack_state(BattleObject *object, AIAttackVars *attack, u32 carried) {
    u32 result = carried; /* what the caller reads back unless a step below sets it */

    if (attack->AttackElement == 0) {
        /* first frame of the attack */
        attack->AttackElement = 1;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
        attack->StepTimer = attack->AttackDuration;
    }

    u32 anim = object->CurAnim;
    if (anim != 0) {
        result = ANIM_END_MARKER; /* the test mask the caller reads back */
        if (sprite_frame_params(anim) & ANIM_END_MARKER)
            object->CurAnim = 0; /* animation finished: stop it */
    }

    u32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if ((s32)frames_left <= 0)
        result = exit_attack_state(frames_left, result); /* countdown expired: leave the attack state */
    return result;
}

/* ai_8113038(r5 = battle object, r7 = its AI attack vars) -> r1 */
Next ai_8113038(void) {
    R1 = step_attack_state(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedAndRunAI_81130E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_clearRelatedObject1Ptr_8113114 has no typed C interface yet */
static inline void call_sub_8113114(u32 object_addr, u32 ai_object) {
    R4 = object_addr;
    R5 = ai_object;
    GUEST_CALL(battleObject_clearRelatedObject1Ptr_8113114);
}

typedef struct { u32 result, out1, out2, out3, out4, ai_object, out6, out7, out8, out9, out10, out11, out12; bool zero, negative, carry, overflow; } call_battleObject_initAndRunAI_8016B02_result;
/* register form: generated wrapper: battleObject_initAndRunAI_8016B02 has no typed C interface yet */
static inline call_battleObject_initAndRunAI_8016B02_result call_battleObject_initAndRunAI_8016B02(u32 object_addr, u32 ai_object, u32 ai_arg_a, u32 ai_arg_b) {
    R4 = object_addr;
    R5 = ai_object;
    R7 = ai_arg_a;
    R8 = ai_arg_b;
    GUEST_CALL(battleObject_initAndRunAI_8016B02);
    return (call_battleObject_initAndRunAI_8016B02_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the setup step, then initialise and run the battle object's AI.
 * Returns the AI object pointer that the AI step leaves, which the adapter writes to the output register.
 * The original passes the registers left by the setup step to the AI step. Assumes the setup step leaves
 * object_addr, ai_object, ai_arg_a and ai_arg_b as they were on entry, so the same values can be passed on. */
static u32 run_battle_object_setup_and_ai(u32 object_addr, u32 ai_object, u32 ai_arg_a, u32 ai_arg_b) {
    call_sub_8113114(object_addr, ai_object);
    call_battleObject_initAndRunAI_8016B02_result ai = call_battleObject_initAndRunAI_8016B02(object_addr, ai_object, ai_arg_a, ai_arg_b);
    return ai.ai_object;
}

/* battleObject_clearRelatedAndRunAI_81130E4: the adapter writes back the object pointer the AI step leaves in
 * the output register; the other outputs are left as the callees leave them. */
Next battleObject_clearRelatedAndRunAI_81130E4(void) {
    R5 = run_battle_object_setup_and_ai(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedAndDispatchState_81130F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_related_object1(u32 battle_object_addr);
/* generated wrapper: battleObject_clearRelatedObject1Ptr_8113114 calls its typed function clear_related_object1 directly (C values, no guest registers) */
static inline void call_sub_8113114_sub_81130F0(u32 unused_r4, u32 battle_object_addr) {
    clear_related_object1(battle_object_addr);
}

typedef struct { u32 handler_value1, handler_value3, ai_vars, battle_object, handler_value6, ai_data, dispatch_arg, handler_value9, toolkit, handler_value11, handler_value12; } call_battleObjectStateDispatcher_8016CE8_result;
/* register form: generated wrapper: battleObjectStateDispatcher_8016CE8 has no typed C interface yet */
static inline call_battleObjectStateDispatcher_8016CE8_result call_battleObjectStateDispatcher_8016CE8(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battleObjectStateDispatcher_8016CE8);
    return (call_battleObjectStateDispatcher_8016CE8_result){ R1, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Per-frame tick of a battle object: clear its first related-object pointer, then run
 * the handler for its current state. Returns the object pointer as the state handler
 * leaves it. */
static u32 clear_related_and_run_state(u32 ai_vars, u32 battle_object, u32 ai_data, u32 dispatch_arg) {
    call_sub_8113114_sub_81130F0(ai_vars, battle_object);
    call_battleObjectStateDispatcher_8016CE8_result after_state =
        call_battleObjectStateDispatcher_8016CE8(ai_vars, battle_object, ai_data, dispatch_arg);
    return after_state.battle_object;
}

/* The same tick, for callers that do not need the object pointer back. */
void dispatch_battle_object_state(u32 ai_vars, u32 battle_object, u32 ai_data, u32 dispatch_arg) {
    clear_related_and_run_state(ai_vars, battle_object, ai_data, dispatch_arg);
}

/* battleObject_clearRelatedAndDispatchState_81130F0: thin adapter. Inputs r4 r5 r7 r8 (r10 passes through to the callees). */
Next battleObject_clearRelatedAndDispatchState_81130F0(void) {
    R5 = clear_related_and_run_state(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedAndCommitState_81130FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_clearRelatedObject1Ptr_8113114 has no typed C interface yet */
static inline void call_battleObject_clearRelatedObject1Ptr_8113114(u32 battle_object, u32 ai_data) {
    R4 = battle_object;
    R5 = ai_data;
    GUEST_CALL(battleObject_clearRelatedObject1Ptr_8113114);
}

typedef struct { u32 result, out1, out2, out3, out4, out5, out6, out7, out8, out9, out10, out11, out12; bool zero, negative, carry, overflow; } call_battle_objectStatePendingCommit_result_sub_81130FC;
/* register form: generated wrapper: battle_objectStatePendingCommit has no typed C interface yet */
static inline call_battle_objectStatePendingCommit_result_sub_81130FC call_battle_objectStatePendingCommit_sub_81130FC(u32 battle_object, u32 ai_data, u32 commit_state, u32 commit_action) {
    R4 = battle_object;
    R5 = ai_data;
    R7 = commit_state;
    R8 = commit_action;
    GUEST_CALL(battle_objectStatePendingCommit);
    return (call_battle_objectStatePendingCommit_result_sub_81130FC){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the object's related-object pointer, then commit its pending object state.
 * Output registers and flags are whatever the commit leaves behind. */
static void update_and_commit_object_state(u32 battle_object, u32 ai_data, u32 commit_state, u32 commit_action) {
    call_battleObject_clearRelatedObject1Ptr_8113114(battle_object, ai_data);
    call_battle_objectStatePendingCommit_sub_81130FC(battle_object, ai_data, commit_state, commit_action);
}

/* battleObject_clearRelatedAndCommitState_81130FC(r4, r5, r7, r8) -> registers and flags of battle_objectStatePendingCommit */
Next battleObject_clearRelatedAndCommitState_81130FC(void) {
    update_and_commit_object_state(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedAndTickHover_8113108 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_clearRelatedObject1Ptr_8113114 has no typed C interface yet */
static inline void call_battleObject_clearRelatedObject1Ptr_8113114_sub_8113108(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battleObject_clearRelatedObject1Ptr_8113114);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_hoverBobObjectUpdate_result_sub_8113108;
/* register form: generated wrapper: battle_hoverBobObjectUpdate has no typed C interface yet */
static inline call_battle_hoverBobObjectUpdate_result_sub_8113108 call_battle_hoverBobObjectUpdate_sub_8113108(u32 r5, u32 r7, u32 r8) {
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_hoverBobObjectUpdate);
    return (call_battle_hoverBobObjectUpdate_result_sub_8113108){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-frame update of a hovering battle object: run its own step (battleObject_clearRelatedObject1Ptr_8113114),
 * then apply the shared hover-bob motion. The registers and flags the caller sees
 * are the ones the hover-bob update leaves behind. */
static void update_hovering_object(u32 stepArg, u32 obj, u32 bobArg7, u32 bobArg8) {
    call_battleObject_clearRelatedObject1Ptr_8113114_sub_8113108(stepArg, obj);
    call_battle_hoverBobObjectUpdate_sub_8113108(obj, bobArg7, bobArg8);
}

/* battleObject_clearRelatedAndTickHover_8113108(r4, r5 = battle object, r7, r8) */
Next battleObject_clearRelatedAndTickHover_8113108(void) {
    update_hovering_object(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedObject1Ptr_8113114 ── */
/* Clears the related-object-1 pointer of a battle object. The original reads the
 * AI data version bit and branches, but both branches go to the same store, so
 * the bit does not change the result. */
void clear_related_object1(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    battle_object->RelatedObject1Ptr = 0;
}

/* battleObject_clearRelatedObject1Ptr_8113114(r4 = AI data, r5 = battle object) -> no outputs */
Next battleObject_clearRelatedObject1Ptr_8113114(void) {
    clear_related_object1(R5);
    RETURN_TO_CALLER();
}

/* ── battle_object_dispatchAIState_8113124 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_object_tryUseChipWhenLowHP_81131D8_result;
/* register form: generated wrapper: battle_object_tryUseChipWhenLowHP_81131D8 has no typed C interface yet */
static inline call_battle_object_tryUseChipWhenLowHP_81131D8_result call_battle_object_tryUseChipWhenLowHP_81131D8(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_object_tryUseChipWhenLowHP_81131D8);
    return (call_battle_object_tryUseChipWhenLowHP_81131D8_result){ R0, R1, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battle_object_dispatchAIState_8113124(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* battle_object_dispatchAIState_8113124: AI-state dispatch for a battle object.
 * Tries the low-HP chip first. If nothing was used and the object flags allow it,
 * runs the AI script handler for the object's current script id.
 * Outputs: r1 only. Returns the value r1 must hold on return. */

/* Object flags that suppress AI script dispatch (dword_8113208). */
#define AI_DISPATCH_BLOCK_FLAGS 0xA000u

/* register form: the handler is reached through a code address (mov lr, pc; bx r1),
 * so C cannot name the call. The handler's r1 is an output that only the handler
 * leaves behind, so it is read back and returned through r1_after. */
static u32 call_ai_script_handler(u32 handler, u32 script_id, u32 *r1_after) {
    R0 = script_id;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    *r1_after = R1;
    return R0;
}

/* Returns the value r1 holds when the original returns.
 * Path 1: a chip was used. r1 is the chip routine's leftover.
 * Path 2: the flags block dispatch. r1 was loaded with the mask.
 * Path 3: the handler ran. r1 is the handler's leftover. */
static u32 dispatch_ai_state(u32 arg_r4, u32 arg_r5, u32 ai_state_addr, u32 arg_r7) {
    AIState *ai_state = G(AIState, ai_state_addr);
    call_battle_object_tryUseChipWhenLowHP_81131D8_result chip =
        call_battle_object_tryUseChipWhenLowHP_81131D8(arg_r4, arg_r5, arg_r7);
    if (chip.r0 != 0)
        return chip.r1;

    u32 flags = call_object_getFlag_battle_object_dispatchAIState_8113124(chip.r5);
    if (flags & AI_DISPATCH_BLOCK_FLAGS)
        return AI_DISPATCH_BLOCK_FLAGS;

    /* Script handler table is indexed by the byte script id (no scaling). */
    u32 script_id = ai_state->ScriptId;
    u32 handler = LD32(A_off_8113148 + script_id);
    u32 r1_after;
    call_ai_script_handler(handler, script_id, &r1_after);
    return r1_after;
}

Next battle_object_dispatchAIState_8113124(void) {
    R1 = dispatch_ai_state(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_packObjStateBitToAttrCode_8113154 ── */
/* Packs the object's state bit into an attribute code and stores it at out_addr.
 * Attribute code = (state bit << 2) + 4. The byte at obj+0x16 holds the state. */
static void pack_obj_state_bit_to_attr_code(u32 obj, u32 out_addr) {
    u32 state_bit = LD8(obj + 0x16) & 1;
    ST8(out_addr, (state_bit << 2) + 4);
}

/* battle_packObjStateBitToAttrCode_8113154(r4 = object, r6 = output address) -> r1 = 1 */
Next battle_packObjStateBitToAttrCode_8113154(void) {
    pack_obj_state_bit_to_attr_code(R4, R6);
    R1 = 1;
    RETURN_TO_CALLER();
}

/* ── battle_initAttackFromPreset_8113162 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battle_pickRandomRowObjectFields_810971A_result_battle_initAttackFromPreset_8113162;
/* register form: generated wrapper: battle_pickRandomRowObjectFields_810971A has no typed C interface yet */
static inline call_battle_pickRandomRowObjectFields_810971A_result_battle_initAttackFromPreset_8113162 call_battle_pickRandomRowObjectFields_810971A_battle_initAttackFromPreset_8113162(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_pickRandomRowObjectFields_810971A);
    return (call_battle_pickRandomRowObjectFields_810971A_result_battle_initAttackFromPreset_8113162){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_object_setAttack0_result_battle_initAttackFromPreset_8113162;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battle_initAttackFromPreset_8113162 call_object_setAttack0_battle_initAttackFromPreset_8113162(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battle_initAttackFromPreset_8113162){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_initAttackFromPreset_8113162: 08113162-081131A2 THUMB (bn6f).
 * Picks a random row object for the object at r5. If one is found, fills the
 * attack struct (r7) from the preset index at holder+0x16 (r4) using the preset
 * tables, then sets the attack with object_setAttack0. */
static void init_attack_from_preset(u32 rowObj) {
    call_battle_pickRandomRowObjectFields_810971A_result_battle_initAttackFromPreset_8113162 pick =
        call_battle_pickRandomRowObjectFields_810971A_battle_initAttackFromPreset_8113162(LD8(rowObj + 0x13), rowObj);

    if (pick.r0 == 0)
        return;

    /* Use the registers as the callee left them. */
    u32 holder = pick.r4;
    u32 attack = pick.r7;
    u32 preset = LD8(holder + 0x16);

    /* Per-preset byte fields of the attack struct. */
    ST8(attack + 0xF,  LD8(A_byte_81130DE + preset));
    ST8(attack + 0xE,  LD8(A_byte_81130D8 + preset));
    ST8(attack + 0xC,  LD8(A_byte_81130C6 + preset));
    ST8(attack + 0x18, LD8(A_byte_81130D2 + preset));

    /* Halfword fields: one byte from the table, then a fixed value of 10. */
    ST16(attack + 0x8, LD8(A_byte_81130C0 + preset));
    ST16(attack + 0xA, 0xA);

    /* Word field: 4-byte entry of the table, indexed by preset * 4. */
    ST32(attack + 0x30, LD32(A_byte_81130A8 + preset * 4));

    call_object_setAttack0_battle_initAttackFromPreset_8113162(0xA, pick.r5);
}

/* r5 -> (r1, r3, r5 left by the callees) */
Next battle_initAttackFromPreset_8113162(void) {
    init_attack_from_preset(R5);
    RETURN_TO_CALLER();
}

/* ── battle_object_tryUseChipWhenLowHP_81131D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 chip_id_raw, aux1, aux2, has_chip, object_addr; BattleObject *object; u32 aux6, chip_data; } call_battle_getSelectedChipForUse_800ED90_result_battle_object_tryUseChipWhenLowHP_81131D8;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battle_object_tryUseChipWhenLowHP_81131D8 call_battle_getSelectedChipForUse_800ED90_battle_object_tryUseChipWhenLowHP_81131D8(u32 r0, u32 r4, u32 r6) {
    R0 = r0;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battle_object_tryUseChipWhenLowHP_81131D8){ R0, R1, R2, R3, R5, G(BattleObject, R5), R6, R7 };
}

typedef struct { u32 chip_id, aux3, aux4, object, aux6, aux7, aux8, aux9, aux10, aux11, aux12; } call_somethingWriteChipParams_80126E4_result_battle_object_tryUseChipWhenLowHP_81131D8;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result_battle_object_tryUseChipWhenLowHP_81131D8 call_somethingWriteChipParams_80126E4_battle_object_tryUseChipWhenLowHP_81131D8(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result_battle_object_tryUseChipWhenLowHP_81131D8){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 aux1, aux2; } call_object_setAttack0_result_battle_object_tryUseChipWhenLowHP_81131D8;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battle_object_tryUseChipWhenLowHP_81131D8 call_object_setAttack0_battle_object_tryUseChipWhenLowHP_81131D8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battle_object_tryUseChipWhenLowHP_81131D8){ R1, R2 };
}

void decrement_chip_held_and_clear_chip(u32 object_addr);
/* generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 calls its typed function decrement_chip_held_and_clear_chip directly (C values, no guest registers) */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322_battle_object_tryUseChipWhenLowHP_81131D8(u32 object_addr) {
    decrement_chip_held_and_clear_chip(object_addr);
}

#define CHIP_ID_MASK_battle_object_tryUseChipWhenLowHP_81131D8 0x1FF

typedef struct {
    u32 used;     /* 1 if the chip was used, else 0 */
    u32 aux1;     /* value the original leaves in its second result register on the path taken */
    u32 object;   /* battle object address the original leaves behind */
} LowHpChipResult;

/* If the object has a chip selected and is at or below half HP, use that chip:
 * load its parameters, start the attack and consume it from the held chips. */
static LowHpChipResult try_use_chip_when_low_hp(u32 object_addr, u32 saved_entry_value) {
    call_battle_getSelectedChipForUse_800ED90_result_battle_object_tryUseChipWhenLowHP_81131D8 selected =
        call_battle_getSelectedChipForUse_800ED90_battle_object_tryUseChipWhenLowHP_81131D8(object_addr, saved_entry_value, 0);
    LowHpChipResult result = { 0, selected.aux1, selected.object_addr };

    if (selected.has_chip == 0)
        return result;

    BattleObject *selected_object = selected.object;
    u32 chip_id = selected.chip_id_raw & CHIP_ID_MASK_battle_object_tryUseChipWhenLowHP_81131D8;
    u32 hp = selected_object->HP;
    u32 half_max_hp = selected_object->MaxHP >> 1;

    if (hp > half_max_hp) {
        result.aux1 = half_max_hp;
        return result;
    }

    call_somethingWriteChipParams_80126E4_result_battle_object_tryUseChipWhenLowHP_81131D8 params =
        call_somethingWriteChipParams_80126E4_battle_object_tryUseChipWhenLowHP_81131D8(chip_id, selected.object_addr, selected.chip_data);
    call_object_setAttack0_result_battle_object_tryUseChipWhenLowHP_81131D8 attack = call_object_setAttack0_battle_object_tryUseChipWhenLowHP_81131D8(params.chip_id, params.object);
    call_battleObject_decrementChipHeldAndClearChip_800F322_battle_object_tryUseChipWhenLowHP_81131D8(params.object);

    result.used = 1;
    result.aux1 = attack.aux1;
    result.object = params.object;
    return result;
}

/* battle_object_tryUseChipWhenLowHP_81131D8(r5 = battle object) -> r0 = chip used */
Next battle_object_tryUseChipWhenLowHP_81131D8(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    LowHpChipResult result = try_use_chip_when_low_hp(R5, saved_r4);
    R0 = result.used;
    R1 = result.aux1;
    R4 = saved_r4;
    R5 = result.object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementHandler_8113330 ── */
/* Post-hit element dispatcher for the AI attack state.
 * The game keeps a small jump table at off_8113344 indexed by the raw
 * HitElement byte stored in the AI attack vars (the stored values 0/4/8
 * select the three word entries). The chosen handler is entered with
 * r0 = HitElement and r1 = its own table entry; whatever it leaves in
 * r1/r5/r8-r12 becomes this routine's result registers, and the flags it
 * leaves become this routine's flags. */

/* register form: dispatch through a code address taken from the game's
 * jump table (the original does "mov lr, pc; bx r1"); no generated wrapper
 * covers these targets, so the arguments go straight into the guest
 * registers around the single indirect call. */
static void call_table_handler(u32 element, u32 handler) {
    R0 = element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Load the HitElement byte, look up its handler in the jump table and run it. */
static void run_hit_element_handler_sub_8113330(AIAttackVars *attackVars) {
    u32 element = attackVars->HitElement;
    u32 handler = LD32(A_off_8113344 + element);

    call_table_handler(element, handler);
}

/* aiAttack_dispatchHitElementHandler_8113330(r5, r6, r7 = AI attack vars, lr)
 *   -> r1 r5 r8 r9 r10 r11 r12 and nz/c/v from the selected handler. */
Next aiAttack_dispatchHitElementHandler_8113330(void) {
    run_hit_element_handler_sub_8113330(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_beginSlideMove_8113350 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; bool z, n, c, v; } call_object_canMove_result_sub_8113350;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_8113350 call_object_canMove_sub_8113350(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_8113350){ R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_object_setFlag1_result_sub_8113350;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_8113350 call_object_setFlag1_sub_8113350(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_8113350){ R2 };
}

typedef struct { u32 r1, r2, r3; } call_object_reservePanel_result_sub_8113350;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_8113350 call_object_reservePanel_sub_8113350(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_8113350){ R1, R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_8113350;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8113350 call_PlaySoundEffect_sub_8113350(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8113350){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0; bool c, v; } call_object_getFrontDirection_result_sub_8113350;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_8113350 call_object_getFrontDirection_sub_8113350(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_8113350){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3, r5; } call_battleObject_advanceMoveStep_811339A_result;
/* register form: generated wrapper: battleObject_advanceMoveStep_811339A has no typed C interface yet */
static inline call_battleObject_advanceMoveStep_811339A_result call_battleObject_advanceMoveStep_811339A(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_advanceMoveStep_811339A);
    return (call_battleObject_advanceMoveStep_811339A_result){ R1, R3, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_exitAttackState_801171C_result_sub_8113350;
/* register form: generated wrapper: object_exitAttackState_801171C has no typed C interface yet */
static inline call_object_exitAttackState_801171C_result_sub_8113350 call_object_exitAttackState_801171C_sub_8113350(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState_801171C);
    return (call_object_exitAttackState_801171C_result_sub_8113350){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sound effect played when a slide reserves its destination panel (0xAA + 0xFF in the original). */
#define SFX_SLIDE_PANEL_RESERVED 0x1A9

/* Numerator of the slide step-timer division (BIOS Div). */
#define SLIDE_TIME_NUMERATOR 0x280000

/* BIOS Div (SWI 6): returns numerator / denominator. Division is done by the BIOS. */
/* register form: the BIOS call takes its operands in r0 and r1 and returns the quotient in r0 */
static u32 bios_div_sub_8113350(u32 numerator, u32 denominator) {
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Reserve the panel the object is sliding onto and play the reservation sound. */
static void reserve_destination_panel(BattleObject *object) {
    u32 panelX = object->PanelX;
    object->FuturePanelX = panelX;
    u32 panelY = object->PanelY;
    object->FuturePanelY = panelY;

    call_object_reservePanel_result_sub_8113350 reserved = call_object_reservePanel_sub_8113350(panelX, panelY, (uintptr_t)object);
    call_PlaySoundEffect_sub_8113350(SFX_SLIDE_PANEL_RESERVED, reserved.r2);
}

/* Set the object's slide velocity from its facing and set up the step timers. */
static void set_slide_velocity(BattleObject *object, AIAttackVars *attackVars) {
    u32 facing = call_object_getFrontDirection_sub_8113350((uintptr_t)object).r0;
    u32 scratch = LD32((uintptr_t)attackVars + oAIAttackVars_ScratchVar);
    object->XVelocity = facing * scratch;

    u32 stepTime = bios_div_sub_8113350(SLIDE_TIME_NUMERATOR, scratch);
    attackVars->StepTimer = stepTime;
    attackVars->ChargeCycles = stepTime;
    ST16(attackVars + oAIAttackVars_HitElement, AI_ATTACK_STEP_START);
}

/* Start a slide for the object. If it cannot move, leave the attack state instead.
 * Returns return_addr unchanged: the wrapper calls clobber LR, so the adapter restores it. */
static u32 start_slide(u32 object, u32 aiState_addr, u32 attackVars, u32 return_addr) {
    AIState *aiState = G(AIState, aiState_addr);
    if (call_object_canMove_sub_8113350(object).z) {
        call_object_exitAttackState_801171C_sub_8113350(object, aiState_addr, attackVars);
        return return_addr;
    }

    call_object_setFlag1_sub_8113350(OBJECT_FLAGS_CANNOT_SLIDE, object);
    if (aiState->TurnCounter == 1)
        reserve_destination_panel(G(BattleObject, object));

    set_slide_velocity(G(BattleObject, object), G(AIAttackVars, attackVars));
    call_battleObject_advanceMoveStep_811339A(object, aiState_addr, attackVars);
    return return_addr;
}

/* aiAttack_beginSlideMove_8113350(r5 = object, r6 = AI state, r7 = attack vars, lr = return address) */
Next aiAttack_beginSlideMove_8113350(void) {
    LR = start_slide(R5, R6, R7, LR);
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceMoveStep_811339A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline void call_object_clearCollisionRegion_battleObject_advanceMoveStep_811339A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
}

typedef struct { u32 r1; } call_object_setCollisionRegion_result_battleObject_advanceMoveStep_811339A;
/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline call_object_setCollisionRegion_result_battleObject_advanceMoveStep_811339A call_object_setCollisionRegion_battleObject_advanceMoveStep_811339A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
    return (call_object_setCollisionRegion_result_battleObject_advanceMoveStep_811339A){ R1 };
}

typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_battleObject_advanceMoveStep_811339A;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battleObject_advanceMoveStep_811339A call_object_setPanelsFromCoordinates_battleObject_advanceMoveStep_811339A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battleObject_advanceMoveStep_811339A){ R5, R6 };
}

typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_battleObject_advanceMoveStep_811339A;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battleObject_advanceMoveStep_811339A call_object_checkPanelParameters_battleObject_advanceMoveStep_811339A(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battleObject_advanceMoveStep_811339A){ R0, R4, R5 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_battleObject_advanceMoveStep_811339A;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battleObject_advanceMoveStep_811339A call_spawn_t1_0x0_EffectObject_battleObject_advanceMoveStep_811339A(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battleObject_advanceMoveStep_811339A){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r6; } call_object_updateCollisionPanels_result_battleObject_advanceMoveStep_811339A;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battleObject_advanceMoveStep_811339A call_object_updateCollisionPanels_battleObject_advanceMoveStep_811339A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battleObject_advanceMoveStep_811339A){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 r0; } call_object_isCurrentPanelValid_result;
/* register form: generated wrapper: object_isCurrentPanelValid has no typed C interface yet */
static inline call_object_isCurrentPanelValid_result call_object_isCurrentPanelValid(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_isCurrentPanelValid);
    return (call_object_isCurrentPanelValid_result){ R0 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_advanceMoveStep_811339A;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_advanceMoveStep_811339A call_object_getFrontDirection_battleObject_advanceMoveStep_811339A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_advanceMoveStep_811339A){ R0 };
}

typedef struct { u32 r1, r2; bool z, n, c, v; } call_object_setCoordinatesFromPanels_result_battleObject_advanceMoveStep_811339A;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_battleObject_advanceMoveStep_811339A call_object_setCoordinatesFromPanels_battleObject_advanceMoveStep_811339A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_battleObject_advanceMoveStep_811339A){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_battleObject_advanceMoveStep_811339A;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battleObject_advanceMoveStep_811339A call_object_removePanelReserve_battleObject_advanceMoveStep_811339A(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battleObject_advanceMoveStep_811339A){ R3 };
}

typedef struct { u32 r4; } call_object_setCollisionPanelsToCurrent_result_battleObject_advanceMoveStep_811339A;
/* register form: generated wrapper: object_setCollisionPanelsToCurrent has no typed C interface yet */
static inline call_object_setCollisionPanelsToCurrent_result_battleObject_advanceMoveStep_811339A call_object_setCollisionPanelsToCurrent_battleObject_advanceMoveStep_811339A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCollisionPanelsToCurrent);
    return (call_object_setCollisionPanelsToCurrent_result_battleObject_advanceMoveStep_811339A){ R4 };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battleObject_advanceMoveStep_811339A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r2; } call_object_setFlag1_result_battleObject_advanceMoveStep_811339A;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battleObject_advanceMoveStep_811339A call_object_setFlag1_battleObject_advanceMoveStep_811339A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battleObject_advanceMoveStep_811339A){ R2 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_801171C_result_battleObject_advanceMoveStep_811339A;
/* register form: generated wrapper: object_exitAttackState_801171C has no typed C interface yet */
static inline call_object_exitAttackState_801171C_result_battleObject_advanceMoveStep_811339A call_object_exitAttackState_801171C_battleObject_advanceMoveStep_811339A(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState_801171C);
    return (call_object_exitAttackState_801171C_result_battleObject_advanceMoveStep_811339A){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance one movement step for an AI-controlled battle object during an attack sequence.
 * Manages collision region updates, arena-boundary effects, panel validation,
 * and the final commit of movement once the step timer expires.
 * Returns the r1 value left by the last relevant collision/exit call. */
static u32 advance_move_step(u32 battle_obj_addr, u32 ai_state_addr, u32 attack_vars_addr) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    AIState *ai_state = G(AIState, ai_state_addr);
    AIAttackVars *attack_vars = G(AIAttackVars, attack_vars_addr);
    /* If the move's collision flags demand a region reset, save the panel
     * coordinate and clear the collision region */
    CollisionData *col_data = G(CollisionData, battle_obj->CollisionDataPtr);
    u32 col_flags = col_data->FlagsFromCollision;
    if (col_flags & 0xC000000) {
        attack_vars->ScratchPointerOrPanel = battle_obj->PanelXY;
        call_object_clearCollisionRegion_battleObject_advanceMoveStep_811339A(battle_obj_addr);
    }

    /* Restore collision region when the object shifted to a new panel */
    if (battle_obj->PanelXY
        != attack_vars->ScratchPointerOrPanel)
        call_object_setCollisionRegion_battleObject_advanceMoveStep_811339A(1, battle_obj_addr);

    /* Advance X position by horizontal velocity */
    ST32(battle_obj_addr + oBattleObject_X,
         LD32(battle_obj_addr + oBattleObject_X) + battle_obj->XVelocity);
    (void)call_object_setPanelsFromCoordinates_battleObject_advanceMoveStep_811339A(battle_obj_addr);

    /* Check arena boundary: if panelX is at an edge (0 or 7) or panel
     * parameters report a blocked move, the normal update path applies;
     * otherwise spawn a boundary-hit effect */
    u8 panel_x = battle_obj->PanelX;
    bool boundary_hit = false;

    if (panel_x != 0 && panel_x != 7) {
        u32 check = call_object_checkPanelParameters_battleObject_advanceMoveStep_811339A(
            panel_x,
            battle_obj->PanelY,
            LD32(attack_vars_addr + oAIAttackVars_AiAttackParam),
            attack_vars->PanelParamFlags2).r0;

        if (check == 0) {
            /* Object walked into an obstacle: spawn impact effect */
            u32 p = battle_obj_addr + 0x34;
            call_spawn_t1_0x0_EffectObject_battleObject_advanceMoveStep_811339A(
                LD32(p),
                LD32(p + 4),
                LD32(p + 8) + 0x100000,
                0x14);
            attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
            ai_state->TurnCounter = 0;
            ST16(attack_vars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
            boundary_hit = true;
        }
    }

    u32 result_r1;

    if (!boundary_hit) {
        /* Refresh collision panels for the new position */
        call_object_updateCollisionPanels_result_battleObject_advanceMoveStep_811339A upd =
            call_object_updateCollisionPanels_battleObject_advanceMoveStep_811339A(battle_obj_addr);
        result_r1 = upd.r1;

        /* Tick step timer; if still counting, this step is not done yet */
        s32 remaining = (s32)attack_vars->StepTimer - 1;
        attack_vars->StepTimer = remaining;
        if (remaining > 0)
            return result_r1;

        /* Timer expired: validate the landing panel */
        if (call_object_isCurrentPanelValid(battle_obj_addr).r0 == 0) {
            /* Invalid panel: adjust panelX by facing-direction offset */
            u32 dir = call_object_getFrontDirection_battleObject_advanceMoveStep_811339A(battle_obj_addr).r0;
            battle_obj->PanelX = (u32)battle_obj->PanelX - dir * 6;

            /* Pick panel Y: use target's row mid-turn if AI-data supports it,
             * otherwise fall back to the reserved future row */
            if (ai_state->TurnCounter == 1) {
                u32 target = attack_vars->TargetObjectPtr;
                AIData *ai_data = G(AIData, battle_obj->AIDataPtr);
                if (target != 0 && ai_data->Version_16 != 0) {
                    battle_obj->PanelY = LD8(target + 0x13);
                } else {
                    battle_obj->PanelY = battle_obj->FuturePanelY;
                }
            } else {
                battle_obj->PanelY = battle_obj->FuturePanelY;
            }
        }

        /* If future X still differs, snap to coordinates and reload charge timer */
        if (battle_obj->FuturePanelX
            != battle_obj->PanelX) {
            result_r1 = call_object_setCoordinatesFromPanels_battleObject_advanceMoveStep_811339A(battle_obj_addr).r1;
            attack_vars->StepTimer = attack_vars->ChargeCycles;
            return result_r1;
        }
    }

    /* Commit future panels to current unless mid-turn (turnCounter == 1 waits) */
    if (ai_state->TurnCounter != 1) {
        u8 fx = battle_obj->FuturePanelX;
        u8 fy = battle_obj->FuturePanelY;
        battle_obj->PanelX = fx;
        battle_obj->PanelY = fy;
        (void)call_object_removePanelReserve_battleObject_advanceMoveStep_811339A(fx, fy, battle_obj_addr);
    }

    /* Finalize position, collision, and movement flags */
    (void)call_object_setCoordinatesFromPanels_battleObject_advanceMoveStep_811339A(battle_obj_addr);
    (void)call_object_setCollisionPanelsToCurrent_battleObject_advanceMoveStep_811339A(battle_obj_addr);
    call_object_clearFlag_battleObject_advanceMoveStep_811339A(0x40, battle_obj_addr);
    (void)call_object_setFlag1_battleObject_advanceMoveStep_811339A(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battle_obj_addr);
    result_r1 = call_object_setCollisionRegion_battleObject_advanceMoveStep_811339A(1, battle_obj_addr).r1;

    /* Exit attack state unless hit element is already finalised (== 8) */
    if (attack_vars->HitElement != AI_ATTACK_STEP_NEXT_STEP)
        result_r1 = call_object_exitAttackState_801171C_battleObject_advanceMoveStep_811339A(
            battle_obj_addr, ai_state_addr, attack_vars_addr).r1;

    return result_r1;
}

/* battleObject_advanceMoveStep_811339A(r5=obj, r6=ai_state, r7=attack_vars) -> r1 */
Next battleObject_advanceMoveStep_811339A(void) {
    u32 saved_r4 = R4;   /* asm: push {r4,lr} ... pop {r4,pc}; the spawn path sets r4 = 0x14 for spawn_t1_0x0_EffectObject */
    R1 = advance_move_step(R5, R6, R7);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackStateHandler_811348E ── */
/* Jump table for the AI attack-state step, indexed by the HitElement byte:
 *   0: battle_beastAiChargeShotStep_81134B0
 *   1: ai_stepTargetPanelRepeatAttack
 *   2: ai_restartAttackAnimOnLoop
 *   3: genericAI_exitAttackStateAffterDelay_81097B4
 * (A_off_81134A0 points at the first entry.) */

/* register form: the handler address is chosen at runtime from the HitElement byte, and the
 * handler leaves its results in r1/r8-r12 for ai_dispatchAttackStateHandler_811348E's caller, so the call must go
 * through the guest registers instead of typed wrappers */
static u32 call_attack_state_handler(u32 handler, u32 element) {
    R0 = element;
    R1 = handler;            /* the dispatch idiom passes the handler its own address in r1 */
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Run one step of the current AI attack state: read the HitElement byte from the AI attack
 * vars block, pick the matching handler from the jump table and call it. r5/r6/r10 are not
 * touched here; the handler receives and preserves them as its own context. */
static void run_attack_state_step(AIAttackVars *ai_vars) {
    u32 element = ai_vars->HitElement;
    u32 handler = LD32(A_off_81134A0 + element);
    call_attack_state_handler(handler, element);
}

/* ai_dispatchAttackStateHandler_811348E: dispatch the AI attack-state handler selected by HitElement (r7).
 * r1/r5/r8-r12 arrive at the caller straight from the handler itself. */
Next ai_dispatchAttackStateHandler_811348E(void) {
    run_attack_state_step(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_beastAiChargeShotStep_81134B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_81134B0;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_81134B0 call_object_getFrontDirection_sub_81134B0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_81134B0){ R0 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0_result;
/* register form: generated wrapper: battle_countAdjacentPanelsOfOtherAlliance_800D5F0 has no typed C interface yet */
static inline call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0_result call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_countAdjacentPanelsOfOtherAlliance_800D5F0);
    return (call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0_result){ R0, R3, R4, R5, R6, R7 };
}

/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline void call_object_setCounterTime(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; bool c, v; } call_battle_spawnOwnedObject54_result_sub_81134B0;
/* register form: generated wrapper: battle_spawnOwnedObject54 has no typed C interface yet */
static inline call_battle_spawnOwnedObject54_result_sub_81134B0 call_battle_spawnOwnedObject54_sub_81134B0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnOwnedObject54);
    return (call_battle_spawnOwnedObject54_result_sub_81134B0){ R0, R1, R2, R3, R5, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI charge-attack step for the beast-type enemy (battle_beastAiChargeShotStep_81134B0).
 *
 * Runs every frame while the enemy winds up its charged shot:
 *  - On the first frame it picks a default attack element, switches to the
 *    wind-up animation and starts a 30-frame step timer.
 *  - While that timer still has time it just counts it down and returns.
 *  - When it expires the enemy plays the charge animation, picks its target
 *    panel by walking forward along its facing direction until the candidate
 *    panel borders all three rows of the opposing alliance, re-arms the
 *    counter timer, spawns the charge shot and records the hit element.
 *
 * Returns what the original leaves in r1: the caller's r1 while still
 * charging, the spawn helper's r1 once the shot has been created. */
static u32 ai_charge_step(u32 battle_obj_addr, u32 ai_vars_addr, u32 r1_in) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    AIAttackVars *ai_vars = G(AIAttackVars, ai_vars_addr);
    /* First frame: default element, wind-up animation, 30-frame timer. */
    if (ai_vars->AttackElement == 0) {
        ai_vars->AttackElement = 1;
        battle_obj->CurAnim = 1;
        ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
    }

    /* Count the wind-up down one frame; keep charging while time is left. */
    s32 timer = (s32)ai_vars->StepTimer - 1;
    ai_vars->StepTimer = timer;
    if (timer > 0)
        return r1_in;

    /* Wind-up over: charge animation, new charge cycle, target row 1. */
    battle_obj->CurAnim = CUR_ANIM_SETTLE;
    ai_vars->ChargeCycles = 9;
    ai_vars->TargetPanelY = 1;

    /* Scan forward from our panel along the facing direction until the
     * candidate panel borders all three rows of the opposing alliance. */
    s32 dir = call_object_getFrontDirection_sub_81134B0(battle_obj_addr).r0;
    u32 target_x = (u32)battle_obj->PanelX + dir;

    while (call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(
               target_x, battle_obj->Alliance).r0 != 3)
        target_x += dir;

    ai_vars->TargetPanelX = target_x;

    /* Arm the shot's counter timer (r10 reaches the callee unchanged). */
    call_object_setCounterTime(0x1E, battle_obj_addr);

    /* Spawn the charge shot (kind 0x12810) owned by this object. */
    call_battle_spawnOwnedObject54_result_sub_81134B0 shot =
        call_battle_spawnOwnedObject54_sub_81134B0(0, 0, 1, 0, 0x12810, battle_obj_addr);
    ST32(battle_obj_addr + oBattleObject_ExtraVars + 8, shot.r0);
    ST16(ai_vars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_START);

    return shot.r1;
}

/* battle_beastAiChargeShotStep_81134B0(r5 = battle object, r7 = AI attack vars, r1 = pass-through) -> r1.
 * The original brackets the whole body with push {r4,r6} / pop {r4,r6}; the
 * callees on the firing path leave their own values in r4 and r6, so the
 * adapter restores both exactly as the original's pop does. */
Next battle_beastAiChargeShotStep_81134B0(void) {
    u32 keep_r4 = R4, keep_r6 = R6;
    R1 = ai_charge_step(R5, R7, R1);
    R4 = keep_r4;
    R6 = keep_r6;
    RETURN_TO_CALLER();
}

/* ── ai_restartAttackAnimOnLoop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_ai_restartAttackAnimOnLoop;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_ai_restartAttackAnimOnLoop call_sprite_getFrameParameters_ai_restartAttackAnimOnLoop(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_ai_restartAttackAnimOnLoop){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Restart an AI enemy's attack animation once its current animation frame
 * reports the "loop end" bit (0x80) in its frame parameters:
 * - reset the object's current animation to 0 (restart from the first frame),
 * - reload the step timer with the attack's full duration,
 * - set the hit element back to 0xC.
 * Always leaves r1 = 0x80 (the test mask the original keeps in r1). */
static void restart_attack_anim_on_loop(u32 obj_addr, u32 aiVars_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIAttackVars *aiVars = G(AIAttackVars, aiVars_addr);
    u32 frameParams = call_sprite_getFrameParameters_ai_restartAttackAnimOnLoop(obj_addr).r0;

    if (frameParams & 0x80) {
        obj->CurAnim = 0;
        aiVars->StepTimer = aiVars->AttackDuration;
        ST16(aiVars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_INTRO);
    }
}

/* ai_restartAttackAnimOnLoop(r5 = battle object, r7 = AI attack vars) -> r1 */
Next ai_restartAttackAnimOnLoop(void) {
    restart_attack_anim_on_loop(R5, R7);
    R1 = 0x80;
    RETURN_TO_CALLER();
}

/* ── battle_spawnAndStoreLinkedObj3_8113626 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool v; } call_battle_spawnLinkedType1Obj3_result;
/* register form: generated wrapper: battle_spawnLinkedType1Obj3 has no typed C interface yet */
static inline call_battle_spawnLinkedType1Obj3_result call_battle_spawnLinkedType1Obj3(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnLinkedType1Obj3);
    return (call_battle_spawnLinkedType1Obj3_result){ R0, R1, R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

/* Spawn a linked Type 1 Obj3 and record the result into the battle object
 * pointed to by r5.  Writes ExtraVars, Z=0x80000, ExtraVars+8=0.
 * Returns the V flag left by the callee (unchanged by the subsequent LSL/MOV). */
struct spawn_store_result {
    bool v;
};

static struct spawn_store_result spawn_and_store(u32 r1, u32 r2, u32 r4, u32 r5_addr) {
    BattleObject *r5 = G(BattleObject, r5_addr);
    call_battle_spawnLinkedType1Obj3_result spawn = call_battle_spawnLinkedType1Obj3(r1, r2, 0, r4, r5_addr);
    ST32(r5_addr + oBattleObject_ExtraVars, spawn.r0);
    ST32(r5_addr + oBattleObject_Z, 0x80000);          /* 8 << 16 */
    ST32(r5_addr + (oBattleObject_ExtraVars + 8), 0);
    struct spawn_store_result out;
    out.v = spawn.v;
    return out;
}

/* battle_spawnAndStoreLinkedObj3_8113626(r1 r2 r4 r5 lr) -> r0 r1 r2 r3 r4 r5 r6 r7 lr nz c v */
Next battle_spawnAndStoreLinkedObj3_8113626(void) {
    struct spawn_store_result res = spawn_and_store(R1, R2, R4, R5);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    /* register form: THUMB MOV #0 updates N,Z only; C=0 (from prior LSL #16)
     * and V (from callee) cannot be set by any single port macro */
    cpu.c = 0;
    cpu.v = res.v;
    RETURN_TO_CALLER();
}

/* ── battle_objectTickExtraVarsThenDispatch_811363C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_battle_object_phase_sub_80B8A0A(u32 object);
/* generated wrapper: battle_setObjectPhase8_80B8A0A calls its typed function reset_battle_object_phase_sub_80B8A0A directly (C values, no guest registers) */
static inline void call_sub_80B8A0A(u32 object) {
    reset_battle_object_phase_sub_80B8A0A(object);
}

/* register form: generated wrapper: battle_ResetObjectTimerTo8_80C4072 has no typed C interface yet */
static inline void call_battle_ResetObjectTimerTo8_80C4072_sub_811363C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ResetObjectTimerTo8_80C4072);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_objectUpdateDispatchPhase_80165C2_result;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result call_battle_objectUpdateDispatchPhase_80165C2(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-frame tick for one battle object (r5 = object pointer).
 *
 * While the object is still in its "phase 0" setup state and carries an
 * ExtraVars payload, run that payload's one-shot action (battle_setObjectPhase8_80B8A0A) and
 * reset the timer stored at ExtraVars+8 so it ticks fresh from 8. Then the
 * object is handed to the shared phase dispatcher, which performs the actual
 * per-phase update and whose register results (r1, r5, r8-r12, with r10 left
 * as it came in) are what this function's callers see. */
typedef struct {
    u32 r1, r5, r8, r9, r10, r11, r12;
} object_tick_result;

static object_tick_result object_phase_tick(u32 object_addr, u32 r2, u32 r3, u32 r4,
                                            u32 r6, u32 r7, u32 r8, u32 r9,
                                            u32 r11, u32 r12) {
    BattleObject *object = G(BattleObject, object_addr);
    /* Phase 0 only: fire the ExtraVars action once and rewind its timer. */
    if (object->CurPhase == 0) {
        u32 extra = LD32(object_addr + oBattleObject_ExtraVars);
        if (extra != 0) {
            call_sub_80B8A0A(extra);
            call_battle_ResetObjectTimerTo8_80C4072_sub_811363C(
                LD32(object_addr + oBattleObject_ExtraVars + 8));
        }
    }

    /* Always dispatch: r5 is the object argument, the rest pass through. */
    call_battle_objectUpdateDispatchPhase_80165C2_result dispatch =
        call_battle_objectUpdateDispatchPhase_80165C2(r2, r3, r4, object_addr,
                                                      r6, r7, r8, r9, r11, r12);

    object_tick_result out;
    out.r1 = dispatch.r1;
    out.r5 = dispatch.r5;
    out.r8 = dispatch.r8;
    out.r9 = dispatch.r9;
    out.r10 = dispatch.r10;   /* dispatcher leaves r10 as it entered */
    out.r11 = dispatch.r11;
    out.r12 = dispatch.r12;
    return out;
}

Next battle_objectTickExtraVarsThenDispatch_811363C(void) {
    object_tick_result res =
        object_phase_tick(R5, R2, R3, R4, R6, R7, R8, R9, R11, R12);
    R1 = res.r1, R5 = res.r5, R8 = res.r8, R9 = res.r9,
    R10 = res.r10, R11 = res.r11, R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── ai_setHitElementFromBoostTable ── */
/* Set the attack's hit element from a ROM table indexed by AttackBoost2, and
 * clear its attack element. Returns the table's address, which the original
 * leaves in r1 for the caller. */
static u32 set_hit_element_from_boost_table(u32 attack_vars_addr) {
    AIAttackVars *attack_vars = G(AIAttackVars, attack_vars_addr);
    u32 boost = attack_vars->AttackBoost2;
    /* the table holds one pointer per boost level, each to an element byte */
    u32 element_ptr = LD32(A_off_8113894 + boost * 4);

    attack_vars->HitElement = LD8(element_ptr);
    attack_vars->AttackElement = 0;
    return A_off_8113894;
}

/* ai_setHitElementFromBoostTable(r7 = AIAttackVars) -> r1 = element table */
Next ai_setHitElementFromBoostTable(void) {
    R1 = set_hit_element_from_boost_table(R7);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchScriptHandler ── */
/* register form: the handler is reached through a code address from a jump table.
 * It is entered with r0 = script id and r1 = its own address, as in the original;
 * r4-r7 and r10 pass through to it untouched. */
static void call_script_handler(u32 scriptId, u32 handler) {
    R0 = scriptId;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the AI attack script step selected by the AI state:
 *   ai_pickTargetViaOppositeAlliance, ai_initTargetedAttack,
 *   ai_setupMeleeAttack or ai_initAttackVars.
 * ScriptId is already a byte offset into the table (0, 4, 8, 12). */
static void dispatch_ai_script_ai_dispatchScriptHandler(AIState *aiState) {
    u32 scriptId = aiState->ScriptId;
    u32 handler = LD32(A_off_8113DEC + scriptId);

    call_script_handler(scriptId, handler);
}

/* ai_dispatchScriptHandler(r6 = AI state); the outputs are whatever the handler leaves.
 * r4 and r6 are kept across the handler, as the original's push/pop does. */
Next ai_dispatchScriptHandler(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    dispatch_ai_script_ai_dispatchScriptHandler(G(AIState, R6));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelEffectCheck ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r7; } call_GetPositiveSignedRNG_result_ai_pickRandomPanelEffectCheck;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_ai_pickRandomPanelEffectCheck call_GetPositiveSignedRNG_ai_pickRandomPanelEffectCheck(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_ai_pickRandomPanelEffectCheck){ R0, R7 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelEffectCheck;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelEffectCheck call_GetAllianceDependentPanelParamArgs_ai_pickRandomPanelEffectCheck(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelEffectCheck){ R2, R3 };
}

typedef struct { u32 r0, r1; } call_panelFlagCheck_8015D80_result_ai_pickRandomPanelEffectCheck;
/* register form: generated wrapper: panelFlagCheck_8015D80 has no typed C interface yet */
static inline call_panelFlagCheck_8015D80_result_ai_pickRandomPanelEffectCheck call_panelFlagCheck_8015D80_ai_pickRandomPanelEffectCheck(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(panelFlagCheck_8015D80);
    return (call_panelFlagCheck_8015D80_result_ai_pickRandomPanelEffectCheck){ R0, R1 };
}

/* Pick one of 16 random entries from off_8114100 and run the panel flag check
 * with it for the object's current panel, using the panel parameters that match
 * its alliance. Returns the check's r0 and r1. */
static call_panelFlagCheck_8015D80_result_ai_pickRandomPanelEffectCheck pick_random_panel_effect_check(BattleObject *obj) {
    u32 index = call_GetPositiveSignedRNG_ai_pickRandomPanelEffectCheck().r0 & 0xF;
    u32 effect = LD32(A_off_8114100 + index * 4);
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelEffectCheck params =
        call_GetAllianceDependentPanelParamArgs_ai_pickRandomPanelEffectCheck(A_byte_8114160, (u32)(uintptr_t)obj);

    return call_panelFlagCheck_8015D80_ai_pickRandomPanelEffectCheck(panel_x, panel_y, params.r2, params.r3, effect, (u32)(uintptr_t)obj);
}

/* ai_pickRandomPanelEffectCheck(r5 = battle object) -> r0, r1 */
Next ai_pickRandomPanelEffectCheck(void) {
    /* r4 (callee argument) and r7 (set by the RNG) must come back unchanged */
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    call_panelFlagCheck_8015D80_result_ai_pickRandomPanelEffectCheck result = pick_random_panel_effect_check(G(BattleObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pickAllianceParamPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 param_word, args_ptr; } call_GetAllianceDependentPanelParamArgs_result_battle_pickAllianceParamPanel;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_pickAllianceParamPanel call_GetAllianceDependentPanelParamArgs_battle_pickAllianceParamPanel(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_pickAllianceParamPanel){ R2, R3 };
}

typedef struct { u32 chosen_panel, search_status; } call_panelFlagCheck_8015D80_result_battle_pickAllianceParamPanel;
/* register form: generated wrapper: panelFlagCheck_8015D80 has no typed C interface yet */
static inline call_panelFlagCheck_8015D80_result_battle_pickAllianceParamPanel call_panelFlagCheck_8015D80_battle_pickAllianceParamPanel(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(panelFlagCheck_8015D80);
    return (call_panelFlagCheck_8015D80_result_battle_pickAllianceParamPanel){ R0, R1 };
}

/* Pick a panel for the battle object, searching with the panel-flag parameters
 * that match its alliance. Returns the search's two results.
 * The wrappers take the object's guest address as a number, so it is taken back
 * from the pointer here; check that this round trip matches G() on the test build. */
static call_panelFlagCheck_8015D80_result_battle_pickAllianceParamPanel pick_alliance_param_panel(BattleObject *object) {
    u32 object_address = (u32)(uintptr_t)object;
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;

    /* choose the parameter arguments according to the object's alliance */
    call_GetAllianceDependentPanelParamArgs_result_battle_pickAllianceParamPanel params =
        call_GetAllianceDependentPanelParamArgs_battle_pickAllianceParamPanel(A_byte_8114160, object_address);

    return call_panelFlagCheck_8015D80_battle_pickAllianceParamPanel(panel_x, panel_y, params.param_word, params.args_ptr,
                                       A_byte_8114150, object_address);
}

/* battle_pickAllianceParamPanel: picks a panel for the battle object in the adapter's input */
Next battle_pickAllianceParamPanel(void) {
    u32 preserved_table = R4;   /* the caller's table pointer is kept */
    call_panelFlagCheck_8015D80_result_battle_pickAllianceParamPanel result =
        pick_alliance_param_panel(G(BattleObject, R5));
    R0 = result.chosen_panel;
    R1 = result.search_status;
    R4 = preserved_table;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObj27AtOwnPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_battle_spawnObj27LinkedToR5_result;
/* register form: generated wrapper: battle_spawnObj27LinkedToR5 has no typed C interface yet */
static inline call_battle_spawnObj27LinkedToR5_result call_battle_spawnObj27LinkedToR5(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnObj27LinkedToR5);
    return (call_battle_spawnObj27LinkedToR5_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Extra vars of the spawning object */
#define SPAWNER_PANEL_X      0x64  /* panel column recorded at spawn time */
#define SPAWNER_PANEL_Y      0x65  /* panel row recorded at spawn time */
#define SPAWNER_STATE_66     0x66  /* cleared before spawning */
#define SPAWNER_LINKED_OBJ   (oBattleObject_ExtraVars + 8)

/* Record the object's current panel in its extra vars, then spawn an object #27
 * linked to it and remember that object's address. r3 and r4 are passed through
 * to the spawn routine. The flags and r0-r3 are left as the spawn routine set them. */
static void spawn_linked_obj27_at_own_panel(u32 self_addr, u32 r3, u32 r4) {
    BattleObject *self = G(BattleObject, self_addr);
    ST32(self_addr + oBattleObject_ExtraVars, 0);

    u8 panel_x = self->PanelX;
    u8 panel_y = self->PanelY;
    self->SpriteData.AnimationIndex = panel_x;
    self->SpriteData.AnimFrameDuration = panel_y;
    self->SpriteData.AttributeFlags = 0;

    call_battle_spawnObj27LinkedToR5_result spawned =
        call_battle_spawnObj27LinkedToR5(0, 0, r3, r4, self_addr);

    /* stored through r5 as the spawn routine returns it */
    ST32(spawned.r5 + SPAWNER_LINKED_OBJ, spawned.r0);
}

/* battle_spawnLinkedObj27AtOwnPanel(r5 = object, r3, r4 = spawn arguments) */
Next battle_spawnLinkedObj27AtOwnPanel(void) {
    u32 self = R5;
    spawn_linked_obj27_at_own_panel(self, R3, R4);
    R5 = self;  /* the caller's object pointer is preserved */
    RETURN_TO_CALLER();
}

/* ── snakearmAI_attack0xa_0xc_81146BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 ret0, ret1, ret2, ret3; bool z, n, c, v; } call_genericAI_exitAttackStateAfterDelay_81097BA_result;
/* register form: generated wrapper: genericAI_exitAttackStateAfterDelay_81097BA has no typed C interface yet */
static inline call_genericAI_exitAttackStateAfterDelay_81097BA_result call_genericAI_exitAttackStateAfterDelay_81097BA(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(genericAI_exitAttackStateAfterDelay_81097BA);
    return (call_genericAI_exitAttackStateAfterDelay_81097BA_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object header flag bit that makes the object get drawn. */
#define SNAKEARM_FLAG_VISIBLE 0x02

/* Snake Arm attack states 0xa and 0xc: hide the object, then wait out the
 * attack's delay and leave the attack state. The delay routine takes the
 * object's guest address, so it is passed alongside the typed object pointer. */
static void snakearm_hide_and_wait(ObjectHeader *obj, u32 object_addr, u32 aiData, u32 attackVars) {
    obj->Flags &= ~SNAKEARM_FLAG_VISIBLE;
    call_genericAI_exitAttackStateAfterDelay_81097BA(object_addr, aiData, attackVars);
}

/* snakearmAI_attack0xa_0xc_81146BC(object, attack data, attack vars) */
Next snakearmAI_attack0xa_0xc_81146BC(void) {
    /* The original leaves the flag mask in r1 going into the delay routine,
     * so it is still the r1 result if that routine does not change r1. */
    R1 = SNAKEARM_FLAG_VISIBLE;
    snakearm_hide_and_wait(G(ObjectHeader, R5), R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── snakearm_getPanelParamAndNext ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 param_word; u32 args_ptr; } call_GetAllianceDependentPanelParamArgs_result_snakearm_getPanelParamAndNext;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_snakearm_getPanelParamAndNext call_GetAllianceDependentPanelParamArgs_snakearm_getPanelParamAndNext(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_snakearm_getPanelParamAndNext){ R2, R3 };
}

typedef struct { u32 column; u32 row; } call_sub_8114C90_result;
/* register form: generated wrapper: snakearm_pickRandomMatchingPanel_8114C90 has no typed C interface yet */
static inline call_sub_8114C90_result call_sub_8114C90(u32 r2, u32 r3, u32 r5) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(snakearm_pickRandomMatchingPanel_8114C90);
    return (call_sub_8114C90_result){ R0, R1 };
}

/* Snake Arm: look up the panel parameters for the attacker's alliance and run the
 * panel lookup with them. Returns that lookup's column and row. */
static call_sub_8114C90_result snake_arm_get_panel(u32 object) {
    call_GetAllianceDependentPanelParamArgs_result_snakearm_getPanelParamAndNext params =
        call_GetAllianceDependentPanelParamArgs_snakearm_getPanelParamAndNext(A_byte_8114C30, object);

    return call_sub_8114C90(params.param_word, params.args_ptr, object);
}

/* snakearm_getPanelParamAndNext: the attacker's battle object arrives in R5;
 * the picked panel's column and row go back in R0 and R1. */
Next snakearm_getPanelParamAndNext(void) {
    call_sub_8114C90_result panel = snake_arm_get_panel(R5);
    R0 = panel.column;
    R1 = panel.row;
    RETURN_TO_CALLER();
}

/* ── snakearm_pickRandomMatchingPanel_8114C90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_collectMatchingPanels has no typed C interface yet */
static inline u32 call_battle_collectMatchingPanels(u32 r2, u32 r3, u32 r5, u32 r7) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_collectMatchingPanels);
    return R0;
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_snakearm_pickRandomMatchingPanel_8114C90;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_snakearm_pickRandomMatchingPanel_8114C90 call_GetPositiveSignedRNG_snakearm_pickRandomMatchingPanel_8114C90(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_snakearm_pickRandomMatchingPanel_8114C90){ R0, R2, R3, R7 };
}

/* The original reserves 0x18 bytes for the panel list, below the 8 bytes of its push {r7,lr}. */
#define PANEL_LIST_FRAME_SIZE (0x18 + 8)

typedef struct {
    u32 x;
    u32 y;
} SnakeArmPanel_snakearm_pickRandomMatchingPanel_8114C90;

/* Pick a random panel that matches the flag filters (r2, r3 of battle_collectMatchingPanels).
 * If no panel matches, return the battle object's own panel. */
/* register form: the panel list is a guest stack buffer whose address is passed to the callee in r7 */
static SnakeArmPanel_snakearm_pickRandomMatchingPanel_8114C90 pick_random_matching_panel(u32 required_flags, u32 forbidden_flags, u32 object) {
    SnakeArmPanel_snakearm_pickRandomMatchingPanel_8114C90 panel;
    u32 saved_r7 = R7; /* the callees change r7, but our caller expects it back */
    u32 panel_list;
    u32 count;

    SP -= PANEL_LIST_FRAME_SIZE;
    panel_list = SP;

    count = call_battle_collectMatchingPanels(required_flags, forbidden_flags, object, panel_list);
    if (count != 0) {
        u32 random = call_GetPositiveSignedRNG_snakearm_pickRandomMatchingPanel_8114C90().r0;
        u32 index = (u32)((s32)random % (s32)count);
        u32 packed = LD8(panel_list + index); /* high nibble: Y, low 3 bits: X */

        panel.x = packed & 7;
        panel.y = packed >> 4;
    } else {
        panel.x = LD8(object + oBattleObject_PanelX);
        panel.y = LD8(object + oBattleObject_PanelY);
    }

    SP += PANEL_LIST_FRAME_SIZE;
    R7 = saved_r7;
    return panel;
}

/* snakearm_pickRandomMatchingPanel(r2, r3 = panel filters, r5 = battle object) -> r0 = X, r1 = Y */
Next snakearm_pickRandomMatchingPanel_8114C90(void) {
    SnakeArmPanel_snakearm_pickRandomMatchingPanel_8114C90 panel = pick_random_matching_panel(R2, R3, R5);
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── battle_stepCycleCounter3 ── */
#define CYCLE_COUNTER_OFFSET 0x69
#define CYCLE_COUNTER_MAX    3

typedef struct {
    u32 wrapped;  /* 1 when the counter completed a cycle on this step */
    u32 count;    /* counter value after the step */
} CycleStep;

/* Advance the object's 4-step cycle counter (0..3), restarting at 0 after 3. */
static CycleStep step_cycle_counter(u32 object) {
    CycleStep step;

    step.wrapped = 0;
    step.count = LD8(object + CYCLE_COUNTER_OFFSET) + 1;
    ST8(object + CYCLE_COUNTER_OFFSET, step.count);

    if (step.count > CYCLE_COUNTER_MAX) {
        step.count = 0;
        ST8(object + CYCLE_COUNTER_OFFSET, step.count);
        step.wrapped = 1;
    }
    return step;
}

/* battle_stepCycleCounter3(r5 = object) -> r0 = wrapped, r1 = count */
Next battle_stepCycleCounter3(void) {
    CycleStep step = step_cycle_counter(R5);
    R0 = step.wrapped;
    R1 = step.count;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_updateDirectionFlip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_snakearmAI_updateDirectionFlip;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_snakearmAI_updateDirectionFlip call_object_getFrontDirection_snakearmAI_updateDirectionFlip(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_snakearmAI_updateDirectionFlip){ R0 };
}

/* Object byte compared against PanelX: the panel column the snake arm should be facing
 * (name inferred from how it is used here). */
#define SNAKEARM_FACING_PANEL_X 0x62

/* Flip the snake arm's sprite direction unless the column offset from its panel to the
 * facing column equals its normal front direction. */
static void update_direction_flip(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 frontDirection = call_object_getFrontDirection_snakearmAI_updateDirectionFlip(object_addr).r0;
    u32 panelX = object->PanelX;
    u32 facingX = LD8(object_addr + SNAKEARM_FACING_PANEL_X);
    u32 columnOffset = facingX - panelX;
    bool flip = frontDirection != columnOffset;

    object->DirectionFlip = flip;
}

/* snakearmAI_updateDirectionFlip(r5 = battle object) */
Next snakearmAI_updateDirectionFlip(void) {
    update_direction_flip(R5);
    RETURN_TO_CALLER();
}

/* ── snakearmAI_getPanelXYBasedOnEnemyActorPanelX_8114D8E ── */
typedef struct {
    u32 x;
    u32 y;
} SnakeArmPanel;

/* Pick the panel two columns from the Snake Arm user, on the side where the
 * targeted enemy is (same column counts as the +X side), in the user's row. */
static SnakeArmPanel snakearm_panel_toward_target(u32 self_addr, u32 attack_vars_addr) {
    BattleObject *self = G(BattleObject, self_addr);
    AIAttackVars *attack_vars = G(AIAttackVars, attack_vars_addr);
    s32 self_x = self->PanelX;
    BattleObject *target = G(BattleObject, attack_vars->TargetObjectPtr);
    s32 target_x = target->PanelX;
    SnakeArmPanel panel;

    if (target_x - self_x >= 0)
        panel.x = self_x + 2;
    else
        panel.x = self_x - 2;
    panel.y = self->PanelY;
    return panel;
}

/* snakearmAI_getPanelXYBasedOnEnemyActorPanelX_8114D8E(r5 = self, r7 = attack vars)
 *   -> r0 = panel X, r1 = panel Y */
Next snakearmAI_getPanelXYBasedOnEnemyActorPanelX_8114D8E(void) {
    SnakeArmPanel panel = snakearm_panel_toward_target(R5, R7);
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── battle_setStaminaDamageDisablerFromAiVersion ── */
/* Look up the stamina damage counter disabler for the object's AI version and
 * store it on the battle object. Returns the stored value. */
static u32 set_stamina_damage_disabler(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    AIData *ai_data = G(AIData, object->AIDataPtr);
    u32 version = ai_data->Version_16;
    u32 disabler = LD8(A_byte_8114758 + version);

    object->StaminaDamageCounterDisabler = disabler;
    return disabler;
}

/* battle_setStaminaDamageDisablerFromAiVersion(r5 = battle object)
 *   -> r0 = disabler value, r1 = address of the per-version table */
Next battle_setStaminaDamageDisablerFromAiVersion(void) {
    R0 = set_stamina_damage_disabler(R5);
    R1 = A_byte_8114758;
    RETURN_TO_CALLER();
}

/* ── snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52 ── */
/* Number of equal parts the range is split into. */
#define QUARTER_COUNT 4

/* BIOS Div (svc 6): signed quotient of numerator / denominator. */
static u32 bios_div_snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Which quarter of `total` the value falls in: value / (total / 4), both signed.
 * A result of exactly 4 (value at the top of the range) is capped to 3. */
u32 quarter_index(u32 value, u32 total) {
    u32 quarter_size = bios_div_snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52(total, QUARTER_COUNT);
    u32 index = bios_div_snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52(value, quarter_size);

    if (index == QUARTER_COUNT)
        return QUARTER_COUNT - 1;
    return index;
}

/* snakearmRelated_..._8114F52(r0 = value, r1 = total) -> r0 = quarter index */
Next snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52(void) {
    R0 = quarter_index(R0, R1);
    RETURN_TO_CALLER();
}

/* ── snakearmAI_setMovingThenCall_sub_80165B8_8114FAA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_setFlag1_result_snakearmAI_setMovingThenCall_sub_80165B8_8114FAA;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_snakearmAI_setMovingThenCall_sub_80165B8_8114FAA call_object_setFlag1_snakearmAI_setMovingThenCall_sub_80165B8_8114FAA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_snakearmAI_setMovingThenCall_sub_80165B8_8114FAA){ R1, R2 };
}

typedef struct { u32 r0; bool z, n; } call_battle_ResetObjectActionState_80165B8_result_snakearmAI_setMovingThenCall_sub_80165B8_8114FAA;
/* register form: generated wrapper: battle_ResetObjectActionState_80165B8 has no typed C interface yet */
static inline call_battle_ResetObjectActionState_80165B8_result_snakearmAI_setMovingThenCall_sub_80165B8_8114FAA call_battle_ResetObjectActionState_80165B8_snakearmAI_setMovingThenCall_sub_80165B8_8114FAA(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ResetObjectActionState_80165B8);
    return (call_battle_ResetObjectActionState_80165B8_result_snakearmAI_setMovingThenCall_sub_80165B8_8114FAA){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Snake arm AI: mark the arm as unable to be slid (it is on the move), then
 * reset the object's action state. */
static void snake_arm_set_moving(u32 object) {
    call_object_setFlag1_snakearmAI_setMovingThenCall_sub_80165B8_8114FAA(OBJECT_FLAGS_CANNOT_SLIDE, object);
    call_battle_ResetObjectActionState_80165B8_snakearmAI_setMovingThenCall_sub_80165B8_8114FAA(object);
}

/* snakearmAI_setMovingThenCall_sub_80165B8_8114FAA(r5 = battle object)
 * r1 is left as the callees leave it; r5 is unchanged. */
Next snakearmAI_setMovingThenCall_sub_80165B8_8114FAA(void) {
    snake_arm_set_moving(R5);
    RETURN_TO_CALLER();
}

/* ── snakearmAI_spawnCollisionRegionIfPanelTest_8115028 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5, r6; } call_convertXYToPanelXY_800E258_result_snakearmAI_spawnCollisionRegionIfPanelTest_8115028;
/* register form: generated wrapper: convertXYToPanelXY_800E258 has no typed C interface yet */
static inline call_convertXYToPanelXY_800E258_result_snakearmAI_spawnCollisionRegionIfPanelTest_8115028 call_convertXYToPanelXY_800E258_snakearmAI_spawnCollisionRegionIfPanelTest_8115028(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(convertXYToPanelXY_800E258);
    return (call_convertXYToPanelXY_800E258_result_snakearmAI_spawnCollisionRegionIfPanelTest_8115028){ R0, R1, R5, R6 };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_object_getPanelParameters_result_snakearmAI_spawnCollisionRegionIfPanelTest_8115028;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_snakearmAI_spawnCollisionRegionIfPanelTest_8115028 call_object_getPanelParameters_snakearmAI_spawnCollisionRegionIfPanelTest_8115028(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_snakearmAI_spawnCollisionRegionIfPanelTest_8115028){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3; } call_snakearmAI_spawnCollisionRegion_811504C_result;
/* register form: generated wrapper: snakearmAI_spawnCollisionRegion_811504C has no typed C interface yet */
static inline call_snakearmAI_spawnCollisionRegion_811504C_result call_snakearmAI_spawnCollisionRegion_811504C(u32 r0, u32 r1, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(snakearmAI_spawnCollisionRegion_811504C);
    return (call_snakearmAI_spawnCollisionRegion_811504C_result){ R1, R3 };
}

/* Panel parameter flag that must be set for the collision region to spawn. */
#define SNAKEARM_PANEL_TEST_MASK 0x800000

/* Looks up the panel the snake arm is moving onto (its X plus X velocity, and its Y)
 * and spawns a collision region there if that panel has the tested flag.
 * Returns the value left in r1: the panel Y, or whatever the spawn routine leaves. */
static u32 spawn_collision_region_if_panel_test(u32 object_addr, u32 r7) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 next_x = LD32(object_addr + oBattleObject_X) + object->XVelocity;
    u32 y = LD32(object_addr + oBattleObject_Y);
    call_convertXYToPanelXY_800E258_result_snakearmAI_spawnCollisionRegionIfPanelTest_8115028 panel = call_convertXYToPanelXY_800E258_snakearmAI_spawnCollisionRegionIfPanelTest_8115028(next_x, y);

    u32 panel_flags = call_object_getPanelParameters_snakearmAI_spawnCollisionRegionIfPanelTest_8115028(panel.r0, panel.r1).r0;
    if (!(panel_flags & SNAKEARM_PANEL_TEST_MASK))
        return panel.r1;

    return call_snakearmAI_spawnCollisionRegion_811504C(panel.r0, panel.r1, object_addr, r7).r1;
}

/* snakearmAI_spawnCollisionRegionIfPanelTest_8115028(r5 = snake arm object, r7) -> r1
 * r3 is left as the last callee set it; r5 is unchanged. */
Next snakearmAI_spawnCollisionRegionIfPanelTest_8115028(void) {
    R1 = spawn_collision_region_if_panel_test(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepDispatch_81151A0 ── */
/* AI attack step dispatcher.
 *
 * r7 points at the attacker's AI attack vars; the byte at
 * oAIAttackVars_HitElement selects one of six attack-step handlers
 * (charge attack, move step, throw, hop, ...). The original indexes the
 * handler table with the raw byte value (ldr [r1,r0], no shift), so the
 * offset is the element itself, not element*4.
 *
 * The selected handler is entered with r0 = HitElement and r1 = the handler
 * address that was loaded from the table. Everything the callers read after
 * this returns (r1, r5, r8-r12) is just the register state the handler left
 * behind, so the typed function computes nothing else. */

/* register form: dispatch through a jump-table address. The callee must see
 * r0 = HitElement and r1 = its own table entry, and the caller consumes the
 * callee's resulting register state (r1, r5, r8-r12) directly, which rules
 * out a typed wrapper for the call. */
static u32 call_attack_step_handler_sub_81151A0(u32 handler, u32 element) {
    R0 = element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

static void run_ai_attack_step(u32 attackVars_addr) {
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    u32 element = attackVars->HitElement;
    u32 handler = LD32(A_off_81151B4 + element);
    call_attack_step_handler_sub_81151A0(handler, element);
}

Next ai_attackStepDispatch_81151A0(void) {
    run_ai_attack_step(R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackLungeStep_811523C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r7; } call_ai_attackVarsTimerTick16_result;
/* register form: generated wrapper: ai_attackVarsTimerTick16 has no typed C interface yet */
static inline call_ai_attackVarsTimerTick16_result call_ai_attackVarsTimerTick16(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_attackVarsTimerTick16);
    return (call_ai_attackVarsTimerTick16_result){ R5, R7 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_811523C;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_811523C call_object_getFrontDirection_sub_811523C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_811523C){ R0 };
}

typedef struct { u32 r1, r2, r3; } call_object_reservePanel_result;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result call_object_reservePanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result){ R1, R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r5; } call_sub_8115492_result;
/* register form: generated wrapper: ai_attackStepHighlightFrontPanel_8115492 has no typed C interface yet */
static inline call_sub_8115492_result call_sub_8115492(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_attackStepHighlightFrontPanel_8115492);
    return (call_sub_8115492_result){ R1, R5 };
}

/* Sound played when the object lunges at its target (0x88 + 0xFF in the original). */
#define SFX_PANEL_LUNGE 0x187u

/* r1/r5 values the original leaves behind for its caller. */
typedef struct { u32 r1; u32 r5; } AttackStepResult_sub_811523C;

/* One step of the lunge attack driven by the AI state block in vars (r7):
 * tick the step timer; while it still counts down nothing else happens. Once
 * it expires, give the object (r5) an X velocity of front direction times the
 * scratch multiplier, mark the current panel as the one it will move onto and
 * reserve it, play the lunge sound and tag the hit element. The shared
 * follow-up call runs on both paths. */
static AttackStepResult_sub_811523C ai_attack_step(u32 obj, u32 vars) {
    AttackStepResult_sub_811523C out;

    call_ai_attackVarsTimerTick16_result tick = call_ai_attackVarsTimerTick16(obj, vars);
    obj = tick.r5;
    vars = tick.r7;

    u32 timer = (u32)G(AIAttackVars, vars)->StepTimer - 1;
    G(AIAttackVars, vars)->StepTimer = timer;

    if ((s32)timer < 0) {
        u32 stride = LD32(vars + oAIAttackVars_ScratchVar);
        u32 vx = call_object_getFrontDirection_sub_811523C(obj).r0 * stride;
        G(BattleObject, obj)->XVelocity = vx;

        u32 panelX = G(BattleObject, obj)->PanelX;
        G(BattleObject, obj)->FuturePanelX = panelX;
        u32 panelY = G(BattleObject, obj)->PanelY;
        G(BattleObject, obj)->FuturePanelY = panelY;

        /* The sound call takes r2 straight from reservePanel's leftover output. */
        call_object_reservePanel_result reserved =
            call_object_reservePanel(panelX, panelY, obj);
        call_PlaySoundEffect(SFX_PANEL_LUNGE, reserved.r2);

        ST16(vars + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
    }

    call_sub_8115492_result follow = call_sub_8115492(obj, vars);
    out.r1 = follow.r1;
    out.r5 = follow.r5;
    return out;
}

/* ai_attackLungeStep_811523C(r5 = battle object, r7 = AI attack vars) -> r1 r5 (r10 as left
 * by PlaySoundEffect on the lunge path, untouched otherwise). */
Next ai_attackLungeStep_811523C(void) {
    AttackStepResult_sub_811523C out = ai_attack_step(R5, R7);
    R1 = out.r1;
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── ai_throwObjectStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftoverValue; } call_object_clearCollisionRegion_result_ai_throwObjectStep;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_ai_throwObjectStep call_object_clearCollisionRegion_ai_throwObjectStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_ai_throwObjectStep){ R1 };
}

typedef struct { u32 leftoverValue, leftoverAddress; } call_battle_checkCutShortChargeAnimSetGuard_81154B8_result;
/* register form: generated wrapper: battle_checkCutShortChargeAnimSetGuard_81154B8 has no typed C interface yet */
static inline call_battle_checkCutShortChargeAnimSetGuard_81154B8_result call_battle_checkCutShortChargeAnimSetGuard_81154B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkCutShortChargeAnimSetGuard_81154B8);
    return (call_battle_checkCutShortChargeAnimSetGuard_81154B8_result){ R1, R3 };
}

typedef struct { u32 leftoverValue, leftoverAddress, object, attackVars; } call_ai_attackVarsTimerTick16_result_ai_throwObjectStep;
/* register form: generated wrapper: ai_attackVarsTimerTick16 has no typed C interface yet */
static inline call_ai_attackVarsTimerTick16_result_ai_throwObjectStep call_ai_attackVarsTimerTick16_ai_throwObjectStep(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_attackVarsTimerTick16);
    return (call_ai_attackVarsTimerTick16_result_ai_throwObjectStep){ R1, R3, R5, R7 };
}

typedef struct { u32 x, y; } call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){ R0, R1 };
}

typedef struct { u32 xSpeed, zSpeed, leftoverAddress, object; bool carry, overflow; } call_math_getThrowSpeeds_result;
/* register form: generated wrapper: math_getThrowSpeeds has no typed C interface yet */
static inline call_math_getThrowSpeeds_result call_math_getThrowSpeeds(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(math_getThrowSpeeds);
    return (call_math_getThrowSpeeds_result){ R0, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 leftoverValue, leftoverAddress, object; } call_ai_hopStepUpdate_result;
/* register form: generated wrapper: ai_hopStepUpdate has no typed C interface yet */
static inline call_ai_hopStepUpdate_result call_ai_hopStepUpdate(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ai_hopStepUpdate);
    return (call_ai_hopStepUpdate_result){ R1, R3, R5 };
}

/* register form: this value is an output of the handler that callees may leave untouched,
 * and their wrappers take no parameter for it, so it must be placed in its register. */
static inline void set_leftover_value(u32 value) {
    R1 = value;
}

/* register form: this address is an output of the handler that callees may leave untouched,
 * and their wrappers take no parameter for it, so it must be placed in its register. */
static inline void set_leftover_address(u32 address) {
    R3 = address;
}

#define THROW_STEP_FRAMES       0x1E        /* frames before the next throw step */
#define THROW_GRAVITY           0xFFFF6000  /* vertical acceleration passed to the throw solver */
#define THROW_ANIM              4
#define THROW_HIT_ELEMENT       0x10
#define COLLISION_HIT_MASK      0xC000000   /* collision flags that require clearing the region */

/* One step of an AI object that throws itself toward its target panel.
 * Counts the step timer down; when it expires, launches a hop toward the
 * future panel. Returns the leftover value of the last callee that reports one. */
static u32 throw_object_step(u32 object, u32 attackVars) {
    u32 collision = G(BattleObject, object)->CollisionDataPtr;

    set_leftover_value(COLLISION_HIT_MASK);
    set_leftover_address(collision);

    /* Drop the collision region if something hit us */
    if (G(CollisionData, collision)->FlagsFromCollision & COLLISION_HIT_MASK)
        call_object_clearCollisionRegion_ai_throwObjectStep(object);

    call_battle_checkCutShortChargeAnimSetGuard_81154B8_result cut =
        call_battle_checkCutShortChargeAnimSetGuard_81154B8(object);
    set_leftover_value(cut.leftoverValue);

    call_ai_attackVarsTimerTick16_result_ai_throwObjectStep tick =
        call_ai_attackVarsTimerTick16_ai_throwObjectStep(object, attackVars);

    /* Count the step timer down; keep waiting while it was still positive */
    u16 timer = G(AIAttackVars, attackVars)->StepTimer;
    G(AIAttackVars, attackVars)->StepTimer = timer - 1;
    if (timer != 0)
        return tick.leftoverValue;

    /* Timer expired: aim at the future panel and start the throw */
    call_object_getCoordinatesForPanels_result target =
        call_object_getCoordinatesForPanels(G(BattleObject, object)->FuturePanelX,
                                            G(BattleObject, object)->FuturePanelY);

    G(AIAttackVars, attackVars)->StepTimer = THROW_STEP_FRAMES;

    /* the solver takes the address of the object's coordinates */
    u32 startCoords = object + __builtin_offsetof(BattleObject, X);
    call_math_getThrowSpeeds_result speeds =
        call_math_getThrowSpeeds(startCoords, target.x, target.y,
                                 0, THROW_STEP_FRAMES, THROW_GRAVITY);
    G(BattleObject, object)->XVelocity = speeds.xSpeed;
    G(BattleObject, object)->ZVelocity = speeds.zSpeed;

    call_object_clearCollisionRegion_ai_throwObjectStep(object);
    call_object_clearFlag(1, object);

    G(BattleObject, object)->CurAnim = THROW_ANIM;
    /* one halfword write covering both element bytes */
    *(u16 *)&G(AIAttackVars, attackVars)->HitElement = THROW_HIT_ELEMENT;

    return call_ai_hopStepUpdate(object, attackVars).leftoverValue;
}

/* ai_throwObjectStep(r5 = battle object, r7 = AI attack vars) -> r1, r3, r5 left by callees */
Next ai_throwObjectStep(void) {
    u32 saved_r4 = R4;   /* original pushes/pops r4 and r6 */
    u32 saved_r6 = R6;
    R1 = throw_object_step(R5, R7);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_hopStepUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_ai_hopStepUpdate;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_ai_hopStepUpdate call_object_setPanelsFromCoordinates_ai_hopStepUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_ai_hopStepUpdate){ R5, R6 };
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_ai_hopStepUpdate;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_hopStepUpdate call_object_updateCollisionPanels_ai_hopStepUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_hopStepUpdate){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_ai_hopStepUpdate;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_hopStepUpdate call_object_removePanelReserve_ai_hopStepUpdate(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_hopStepUpdate){ R3 };
}

void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_hopStepUpdate(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline void call_object_setCollisionRegion_ai_hopStepUpdate(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_ai_hopStepUpdate(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r2; } call_object_setFlag1_result_ai_hopStepUpdate;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_ai_hopStepUpdate call_object_setFlag1_ai_hopStepUpdate(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_ai_hopStepUpdate){ R2 };
}

typedef struct { u32 r1, r5, r7; } call_ai_spawnHopRearEffect_result_ai_hopStepUpdate;
/* register form: generated wrapper: ai_spawnHopRearEffect has no typed C interface yet */
static inline call_ai_spawnHopRearEffect_result_ai_hopStepUpdate call_ai_spawnHopRearEffect_ai_hopStepUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_spawnHopRearEffect);
    return (call_ai_spawnHopRearEffect_result_ai_hopStepUpdate){ R1, R5, R7 };
}

typedef struct {
    u32 r1;
    u32 r5;
} hopStepUpdate_result;

/* Advance the hopper one physics tick; land and reset if the step timer expires. */
static hopStepUpdate_result hopStepUpdate(u32 obj, AIAttackVars *aiVars) {
    /* Integrate velocity into world position */
    ST32(obj + oBattleObject_X, LD32(obj + oBattleObject_X) + G(BattleObject, obj)->XVelocity);
    u32 vz = G(BattleObject, obj)->ZVelocity;
    ST32(obj + oBattleObject_Z, LD32(obj + oBattleObject_Z) + vz);

    /* Apply downward gravity to Z velocity (0xFFFF6000 = -0xA000) */
    G(BattleObject, obj)->ZVelocity = vz + 0xFFFF6000;

    /* Refresh the grid cell the object occupies */
    call_object_setPanelsFromCoordinates_result_ai_hopStepUpdate sp = call_object_setPanelsFromCoordinates_ai_hopStepUpdate(obj);
    obj = sp.r5;

    /* Recompute collision panels; r1 is a visible output to the caller */
    call_object_updateCollisionPanels_result_ai_hopStepUpdate cp = call_object_updateCollisionPanels_ai_hopStepUpdate(obj);
    u32 r1 = cp.r1;

    /* Switch to the landing animation when the hop reaches its apex */
    if (aiVars->StepTimer == AI_ATTACK_STEP_TIMER_PHASE_CHANGE)
        G(BattleObject, obj)->CurAnim = CUR_ANIM_ATTACK_START;

    /* Count down the step timer; land when it reaches zero */
    s32 remaining = (u32)aiVars->StepTimer - 1;
    aiVars->StepTimer = remaining;

    if (remaining >= 0)
        return (hopStepUpdate_result){ r1, obj };

    /* --- Timer expired: land on the reserved panel --- */
    u32 panelX = G(BattleObject, obj)->FuturePanelX;
    u32 panelY = G(BattleObject, obj)->FuturePanelY;
    G(BattleObject, obj)->PanelX = panelX;
    G(BattleObject, obj)->PanelY = panelY;
    call_object_removePanelReserve_ai_hopStepUpdate(panelX, panelY, obj);

    /* Snap to ground and rebuild the spatial data */
    ST32(obj + oBattleObject_Z, 0);
    call_object_setCoordinatesFromPanels_ai_hopStepUpdate(obj);
    call_object_updateCollisionPanels_ai_hopStepUpdate(obj);

    /* Mark the object as in-region and set movement flags */
    call_object_setCollisionRegion_ai_hopStepUpdate(1, obj);
    call_object_clearFlag_ai_hopStepUpdate(0x40, obj);
    call_object_setFlag1_ai_hopStepUpdate(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);

    /* Spawn the rear dust-cloud effect; it may return new r5 and r7 */
    call_ai_spawnHopRearEffect_result_ai_hopStepUpdate hop = call_ai_spawnHopRearEffect_ai_hopStepUpdate(obj);
    r1   = hop.r1;
    obj  = hop.r5;
    u32  effVars = hop.r7;

    /* Reset the idle timer and set the hit-reaction element */
    G(AIAttackVars, effVars)->StepTimer = AI_ATTACK_STEP_TIMER_CHARGE_FIRE;
    ST16(effVars + oAIAttackVars_HitElement, AI_ATTACK_STEP_COUNTDOWN);

    return (hopStepUpdate_result){ r1, obj };
}

/* ai_hopStepUpdate(r5 = battle object, r7 = AI attack vars) -> r1, r5 */
Next ai_hopStepUpdate(void) {
    hopStepUpdate_result res = hopStepUpdate(R5, G(AIAttackVars, R7));
    R1 = res.r1;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_advanceAttackAnimStep_8115404 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 FrameFlags, FrameAttr2, FrameAttr3; } call_sprite_getFrameParameters_result_sub_8115404;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_8115404 call_sprite_getFrameParameters_sub_8115404(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_8115404){ R0, R2, R3 };
}

typedef struct { u32 CollisionOut2, CollisionOut3, CollisionOut4, SavedAttackPtr, SavedAttackVarsPtr; } call_object_updateCollisionData_result_sub_8115404;
/* register form: generated wrapper: object_updateCollisionData has no typed C interface yet */
static inline call_object_updateCollisionData_result_sub_8115404 call_object_updateCollisionData_sub_8115404(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_updateCollisionData);
    return (call_object_updateCollisionData_result_sub_8115404){ R2, R3, R4, R6, R7 };
}

typedef struct { u32 ExitOut0, AnimResult, ExitOut2, ExitOut3, SavedAttackPtr, SavedAttackVarsPtr; bool z, n, c, v; } call_object_exitAttackState_result_sub_8115404;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_8115404 call_object_exitAttackState_sub_8115404(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_8115404){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    FRAME_FLAG_ANIM_DONE = 0x80,        /* bit 7 of the frame parameters: animation finished */
    ANIM_PLAYING_RESULT = 0x80,         /* value handed back while an animation was playing */
    COLLISION_HIT_MODIFIER_BASE = 1,
    COLLISION_SELF_TABLE_ARG = 2,
    COLLISION_TARGET_TABLE_ARG = 3
};

/* Advance the attack animation: clear the current animation flag if finished,
 * decrement the step timer, and on expiry update collision / exit the attack state.
 * Returns the animation result value; *frame_param_out is passed in and
 * updated with the last frame/exit parameter value produced on the path taken. */
static u32 update_attack_animation(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 anim_result_in, u32 *frame_param_out) {
    u32 anim_result = anim_result_in;
    u32 battle_obj_addr = (u32)(uintptr_t)battle_obj;

    /* If an animation is playing, check whether its frame has finished. */
    if (battle_obj->CurAnim != 0) {
        call_sprite_getFrameParameters_result_sub_8115404 params = call_sprite_getFrameParameters_sub_8115404(battle_obj_addr);
        if (params.FrameFlags & FRAME_FLAG_ANIM_DONE)
            battle_obj->CurAnim = 0;   /* animation complete - clear it */
        anim_result = ANIM_PLAYING_RESULT;
        *frame_param_out = params.FrameAttr3;
    }

    /* Decrement the AI attack step timer. */
    s32 timer = (u32)attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;

    /* When the timer expires (wraps below zero), update collision and leave the state. */
    if (timer < 0) {
        call_object_updateCollisionData_result_sub_8115404 coll =
            call_object_updateCollisionData_sub_8115404(COLLISION_HIT_MODIFIER_BASE, COLLISION_SELF_TABLE_ARG,
                                                        COLLISION_TARGET_TABLE_ARG, battle_obj_addr);
        call_object_exitAttackState_result_sub_8115404 exit_state =
            call_object_exitAttackState_sub_8115404(battle_obj_addr, coll.SavedAttackPtr, coll.SavedAttackVarsPtr);
        anim_result = exit_state.AnimResult;
        *frame_param_out = exit_state.ExitOut3;
    }

    return anim_result;
}

/* battle_advanceAttackAnimStep_8115404(r5=battle_obj, r6, r7=attack_vars, r10, lr) -> r1, r3 */
Next battle_advanceAttackAnimStep_8115404(void) {
    u32 frame_param = R3;
    R1 = update_attack_animation(G(BattleObject, R5), G(AIAttackVars, R7), R1, &frame_param);
    R3 = frame_param;
    RETURN_TO_CALLER();
}

/* ── ai_attackVarsTimerTick16 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 effect_result, actor, attack_vars; } call_ai_spawnHopRearEffect_result;
/* register form: generated wrapper: ai_spawnHopRearEffect has no typed C interface yet */
static inline call_ai_spawnHopRearEffect_result call_ai_spawnHopRearEffect(u32 actor) {
    R5 = actor;
    GUEST_CALL(ai_spawnHopRearEffect);
    return (call_ai_spawnHopRearEffect_result){ R1, R5, R7 };
}

/* Frames between hop-rear effect spawns: the countdown restarts from this value. */

/* Countdown timer in the AI attack-vars block: each tick decrements TimerOrCycles;
 * when it reaches 0 it is reloaded to AI_ATTACK_TIMER_RESET and
 * ai_spawnHopRearEffect runs (which may update effect_result, actor and attack_vars).
 * On the plain countdown path the original leaves the effect result and the actor
 * untouched, so they are passed in and returned unchanged on that path. */
typedef struct {
    u32 effect_result;
    u32 actor;
    u32 attack_vars;
} AttackVarsTickResult;

static AttackVarsTickResult ai_attackVarsTimerTick16_tick(u32 effect_result, u32 actor, AIAttackVars *vars) {
    if (--vars->TimerOrCycles != 0)     /* still counting down */
        return (AttackVarsTickResult){ effect_result, actor, (uintptr_t)vars };

    vars->TimerOrCycles = AI_ATTACK_TIMER_RESET;   /* reload the timer */
    call_ai_spawnHopRearEffect_result fx = call_ai_spawnHopRearEffect(actor);
    return (AttackVarsTickResult){ fx.effect_result, fx.actor, fx.attack_vars };
}

/* (actor, attack vars, return address) -> effect result, actor, attack vars */
Next ai_attackVarsTimerTick16(void) {
    AttackVarsTickResult res = ai_attackVarsTimerTick16_tick(R1, R5, G(AIAttackVars, R7));
    R1 = res.effect_result;
    R5 = res.actor;
    R7 = res.attack_vars;
    RETURN_TO_CALLER();
}

/* ── ai_spawnHopRearEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 direction; } call_object_getFrontDirection_result_ai_spawnHopRearEffect;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_spawnHopRearEffect call_object_getFrontDirection_ai_spawnHopRearEffect(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_spawnHopRearEffect){ R0 };
}

typedef struct { u32 x, y, z, object, scratch, leftover; bool carry, overflow; } call_spawn_t1_0x0_EffectObject_result_ai_spawnHopRearEffect;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_ai_spawnHopRearEffect call_spawn_t1_0x0_EffectObject_ai_spawnHopRearEffect(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_ai_spawnHopRearEffect){ R1, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Distances in 16.16 fixed point. */
#define HOP_STEP           (14 << 16)   /* how far behind the actor the effect appears */
#define HOP_EFFECT_HEIGHT  (8 << 16)    /* how far the effect is raised above the actor */

typedef struct {
    u32 x, object, leftover;            /* values the spawner leaves behind for the caller */
} ai_spawnHopRearEffect_result;

/* Spawn the dust/landing effect (kind 1) one hop-step behind the actor. */
static ai_spawnHopRearEffect_result spawnHopRearEffect(u32 actorAddr, const BattleObject *actor)
{
    /* +1 or -1: the effect goes opposite to the way the actor faces. */
    u32 facing = call_object_getFrontDirection_ai_spawnHopRearEffect(actorAddr).direction;
    u32 step = HOP_STEP * facing;

    /* Each coordinate is read as its whole fixed-point word. */
    u32 x = *(const u32 *)&actor->X;
    u32 y = *(const u32 *)&actor->Y;
    u32 z = *(const u32 *)&actor->Z;

    x -= step;
    z += HOP_EFFECT_HEIGHT;

    call_spawn_t1_0x0_EffectObject_result_ai_spawnHopRearEffect effect =
        call_spawn_t1_0x0_EffectObject_ai_spawnHopRearEffect(x, y, z, 1);

    ai_spawnHopRearEffect_result result;
    result.x = effect.x;
    result.object = effect.object;
    result.leftover = effect.leftover;
    return result;
}

/* ai_spawnHopRearEffect(r5 = actor) -> r1 r5 r7 (as left by the spawner).
 * r4 is preserved: the original saves/restores it around the calls, but
 * the guest callees run for real through the wrappers and clobber it, so
 * the adapter keeps the entry value and writes it back afterwards. */
Next ai_spawnHopRearEffect(void) {
    u32 savedR4 = R4;
    ai_spawnHopRearEffect_result out = spawnHopRearEffect(R5, G(BattleObject, R5));
    R4 = savedR4;
    R1 = out.x;
    R5 = out.object;
    R7 = out.leftover;
    RETURN_TO_CALLER();
}

/* ── battle_attackSubstepSlashTick_8115466 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_8115466;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_8115466 call_object_getFrontDirection_sub_8115466(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_8115466){ R0 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_sub_8115466;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_8115466 call_spawn_t1_0x0_EffectObject_sub_8115466(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_8115466){ R1, R2, R3, R5, R6, R7 };
}

/* Attack sub-step timing constants. */
#define SUBSTEP_RELOAD      4            /* SubStepIndex reload value */
#define SLASH_X_STEP        0x000E0000u  /* 14 px forward per facing direction (12.4 fixed-point) */
#define SLASH_Z_OFFSET      0x00080000u  /* depth offset, literal pool byte_81154E8 */
#define OBJ_POS_X           0x34         /* offset of (x,y,z) triple within battle object */

/* Decrement one AI attack sub-step tick.
 * When the counter wraps to zero, reload it with 4 and spawn a slash
 * effect in front of the acting battle object.
 *   attack_vars  - AI attack variable block (original r7)
 *   attacker     - acting battle object     (original r5)
 *
 * r4 is preserved across this function (the original push {r4,lr} / pop
 * {r4,pc}); both callee wrappers run in guest registers and may clobber it,
 * so we snapshot and restore. */
static void ai_attack_substep_tick(u32 attack_vars, u32 attacker) {
    /* register form: r4 must survive this function; wrappers use guest R4 */
    u32 saved_r4 = R4;

    u32 step = LD8(attack_vars + oAIAttackVars_SubStepIndex) - 1;
    ST8(attack_vars + oAIAttackVars_SubStepIndex, step);

    if (step != 0) {
        R4 = saved_r4;
        return;
    }

    /* Reload the sub-step counter for the next attack phase. */
    ST8(attack_vars + oAIAttackVars_SubStepIndex, SUBSTEP_RELOAD);

    /* Offset the effect along the attacker's facing direction. */
    u32 facing = call_object_getFrontDirection_sub_8115466(attacker).r0;
    u32 x_offset = facing * SLASH_X_STEP;

    /* Read the attacker's (x, y, z) and shift x forward, z deeper. */
    u32 pos = attacker + OBJ_POS_X;
    u32 x = LD32(pos)       + x_offset;
    u32 y = LD32(pos + 4);
    u32 z = LD32(pos + 8)   + SLASH_Z_OFFSET;

    /* Spawn the slash effect object at the adjusted position (type=1). */
    call_spawn_t1_0x0_EffectObject_sub_8115466(x, y, z, 1);

    R4 = saved_r4;
}

/* battle_attackSubstepSlashTick_8115466(r5 = acting object, r7 = AI attack vars) -> r5 r7 */
Next battle_attackSubstepSlashTick_8115466(void) {
    ai_attack_substep_tick(R7, R5);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepHighlightFrontPanel_8115492 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_8115492;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_8115492 call_object_getFrontDirection_sub_8115492(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_8115492){ R0 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_highlightPanelIfSomeCondition_8109660_result;
/* register form: generated wrapper: highlightPanelIfSomeCondition_8109660 has no typed C interface yet */
static inline call_highlightPanelIfSomeCondition_8109660_result call_highlightPanelIfSomeCondition_8109660(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(highlightPanelIfSomeCondition_8109660);
    return (call_highlightPanelIfSomeCondition_8109660_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance the enemy's attack-step counter and, on the steps that actually
 * attack, highlight the panel in front of the object.
 *
 * r5 = battle object, r7 = AI attack variable block. The counter at
 * oAIAttackVars_AttackStepIndex is incremented every call; only when bit 2
 * of the new count is clear does the attack run (the enemy attacks on four
 * steps out of every eight). The attack target is one panel in front of the
 * object, on the object's own row, on the side given by its alliance XOR its
 * direction flip; the AI parameter block supplies the highlight's appearance.
 *
 * Returns the value the original leaves in r1: the constant 4 on the
 * early-exit path (r1 still holds the test mask there), otherwise the r1
 * left behind by highlightPanelIfSomeCondition_8109660 (whose r5 leftover
 * also stays in place as this function's r5 output). */
static u32 advance_attack_step(u32 object_addr, u32 aiVars_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    AIAttackVars *aiVars = G(AIAttackVars, aiVars_addr);
    u32 step = aiVars->AttackStepIndex + 1;
    aiVars->AttackStepIndex = step;

    if ((step & 4) != 0)
        return 4;                    /* off-step: nothing to attack this tick */

    u32 dir = call_object_getFrontDirection_sub_8115492(object_addr).r0;
    u32 targetX = dir + object->FuturePanelX;
    u32 targetY = object->PanelY;
    u32 side = object->Alliance
             ^ object->DirectionFlip;
    u32 param = LD32(aiVars_addr + oAIAttackVars_AiAttackParam);

    call_highlightPanelIfSomeCondition_8109660_result highlight =
        call_highlightPanelIfSomeCondition_8109660(targetX, targetY, param, side);
    return highlight.r1;
}

/* ai_attackStepHighlightFrontPanel_8115492(r5 = battle object, r7 = AI attack vars) -> r1 (r5 comes from
 * the highlight call itself on the attacking path, unchanged otherwise) */
Next ai_attackStepHighlightFrontPanel_8115492(void) {
    R1 = advance_attack_step(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_checkCutShortChargeAnimSetGuard_81154B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result call_sprite_getFrameParameters(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result call_object_setFlag1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result){ R1, R2 };
}

/* Animations used by this check. */
#define ANIM_CHARGE_RELEASE 2   /* the animation that can be cut short here */
#define ANIM_FORCE_IDLE     3   /* the animation forced on when cut short */
#define FRAME_CUTOFF_BIT    0x80 /* frame-parameter bit meaning "cut short now" */

/*
 * If the battle object is playing animation 2 and the current animation
 * frame reports the "cut short" bit in its frame parameters, end the
 * animation early: switch to animation 3 and raise the object's guard flag.
 *
 * Returns the value the original leaves in r1:
 *   - incoming r1 when the object is not in animation 2 (r1 never touched),
 *   - 0x80 once sprite_getFrameParameters has run (the original loads the
 *     test bit into r1 and leaves it there even when the test fails),
 *   - object_setFlag1's r1 result when the flag path runs.
 */
static u32 maybe_cut_short_animation(u32 object_addr, u32 r1) {
    BattleObject *object = G(BattleObject, object_addr);
    if (object->CurAnim != ANIM_CHARGE_RELEASE)
        return r1;

    call_sprite_getFrameParameters_result frame = call_sprite_getFrameParameters(object_addr);
    if (!(frame.r0 & FRAME_CUTOFF_BIT))
        return FRAME_CUTOFF_BIT;              /* r1 was set to 0x80 for the test */

    object->CurAnim = ANIM_FORCE_IDLE;
    return call_object_setFlag1(OBJECT_FLAGS_GUARD, object_addr).r1;
}

/* battle_checkCutShortChargeAnimSetGuard_81154B8(r5 = battle object, r1 passed through) -> r1 */
Next battle_checkCutShortChargeAnimSetGuard_81154B8(void) {
    R1 = maybe_cut_short_animation(R5, R1);
    RETURN_TO_CALLER();
}

/* ── battle_objectPickRandomSignAndResetAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_battle_objectPickRandomSignAndResetAction;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_battle_objectPickRandomSignAndResetAction call_GetPositiveSignedRNG_battle_objectPickRandomSignAndResetAction(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_battle_objectPickRandomSignAndResetAction){ R0, R2, R3, R7 };
}

typedef struct { u32 r0; bool z, n; } call_battle_ResetObjectActionState_80165B8_result_battle_objectPickRandomSignAndResetAction;
/* register form: generated wrapper: battle_ResetObjectActionState_80165B8 has no typed C interface yet */
static inline call_battle_ResetObjectActionState_80165B8_result_battle_objectPickRandomSignAndResetAction call_battle_ResetObjectActionState_80165B8_battle_objectPickRandomSignAndResetAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ResetObjectActionState_80165B8);
    return (call_battle_ResetObjectActionState_80165B8_result_battle_objectPickRandomSignAndResetAction){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Stamina-drain disabler value written to the collision data. */
#define STAMINA_DAMAGE_COUNTER_DISABLE_VALUE 10

/* Offset of the 16-bit field cleared on reset (the original's immediate 0x6C). */
#define OBJECT_ACTION_FIELD_6C 0x6C

/* Give a battle object a random direction sign (-1 or 0), zero its 0x6C field,
 * disable its stamina-damage counter, and reset its action state.
 * Returns the 0x6C offset, which the original leaves in r1 on exit. */
static u32 pick_random_sign_and_reset_action(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    CollisionData *collision_data = G(CollisionData, battle_object->CollisionDataPtr);
    collision_data->StaminaDamageCounterDisabler = STAMINA_DAMAGE_COUNTER_DISABLE_VALUE;

    /* Random value; keep bit 1 and map 0/2 to -1/+1 as 0xFFFFFFFF/0x00000001. */
    u32 rng = call_GetPositiveSignedRNG_battle_objectPickRandomSignAndResetAction().r0;
    u32 random_sign = (rng & 2) - 1;
    ST32(battle_object_addr + oBattleObject_ExtraVars, random_sign);

    ST16(battle_object_addr + OBJECT_ACTION_FIELD_6C, 0);

    call_battle_ResetObjectActionState_80165B8_battle_objectPickRandomSignAndResetAction(battle_object_addr);

    return OBJECT_ACTION_FIELD_6C;
}

/* battle_objectPickRandomSignAndResetAction: r5 = battle object; r1 = 0x6C on exit. */
Next battle_objectPickRandomSignAndResetAction(void) {
    R1 = pick_random_sign_and_reset_action(R5);
    RETURN_TO_CALLER();
}

/* ── ai_negateExtraVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r4, r5, r6; } call_sub_811567E_result;
/* register form: generated wrapper: battle_checkRowShiftDestination has no typed C interface yet */
static inline call_sub_811567E_result call_sub_811567E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkRowShiftDestination);
    return (call_sub_811567E_result){ R0, R1, R4, R5, R6 };
}

/* Negate the battle object's ExtraVars word, but only when the check in
 * battle_checkRowShiftDestination reports that it is still necessary (r0 == 0). The check runs
 * again afterwards so callers see the updated state in r0/r1. r4-r6 come
 * straight out of the helper call; this code never touches them itself. */
static call_sub_811567E_result negate_extra_vars(u32 obj) {
    call_sub_811567E_result res = call_sub_811567E(obj);
    if (res.r0 != 0)
        return res;

    u32 extra = LD32(res.r5 + oBattleObject_ExtraVars);
    ST32(res.r5 + oBattleObject_ExtraVars, 0u - extra);

    return call_sub_811567E(res.r5);
}

/* ai_negateExtraVars(r5 = battle object) -> r0 r1 r4 r5 r6 from the helper */
Next ai_negateExtraVars(void) {
    call_sub_811567E_result res = negate_extra_vars(R5);
    R0 = res.r0;
    R1 = res.r1;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── battle_checkRowShiftDestination ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_battle_checkRowShiftDestination;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_checkRowShiftDestination call_GetAllianceDependentPanelParamArgs_battle_checkRowShiftDestination(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_checkRowShiftDestination){ R2, R3 };
}

typedef struct { u32 r0, r2, r3, r5; } call_object_checkPanelParameters_result_battle_checkRowShiftDestination;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_checkRowShiftDestination call_object_checkPanelParameters_battle_checkRowShiftDestination(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_checkRowShiftDestination){ R0, R2, R3, R5 };
}

/* Row shift check for a battle object (battle_checkRowShiftDestination).
 * Picks the object's new row from its panel row and the stored shift, saves
 * the shift in ExtraVars, then asks the panel check whether the destination is
 * valid. Returns the panel column if valid, 0 if not. The row and the check's
 * r3 are returned as well, since the adapter must set them. */
typedef struct {
    u32 panel_x;     /* r0: column if valid, else 0 */
    u32 row;         /* r1: panel row plus shift */
    u32 param_ptr;   /* r3: left by the panel check */
} RowShiftResult;

static RowShiftResult check_row_shift_destination(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    RowShiftResult result;
    u32 panel_y = object->PanelY;
    u32 extra = LD32(object_addr + oBattleObject_ExtraVars);
    u32 shift;

    /* Middle row keeps the stored shift, row 1 shifts by +1,
     * every other row shifts by -1 (1 - 2). */
    if (panel_y == 2)
        shift = extra;
    else if (panel_y == 1)
        shift = 1;
    else
        shift = -1;

    ST32(object_addr + oBattleObject_ExtraVars, shift);

    {
        u32 row = panel_y + shift;
        u32 panel_x = object->PanelX;
        call_GetAllianceDependentPanelParamArgs_result_battle_checkRowShiftDestination params =
            call_GetAllianceDependentPanelParamArgs_battle_checkRowShiftDestination(A_allianceDependentPanelFlags_81156D0, object_addr);
        call_object_checkPanelParameters_result_battle_checkRowShiftDestination check =
            call_object_checkPanelParameters_battle_checkRowShiftDestination(panel_x, row, params.r2, params.r3);

        /* Valid destination returns the column, otherwise 0. */
        if (check.r0 != 0)
            result.panel_x = panel_x;
        else
            result.panel_x = 0;
        result.row = row;
        result.param_ptr = check.r3;
    }
    return result;
}

/* battle_checkRowShiftDestination(r5 = object) -> r0 r1 r3 */
Next battle_checkRowShiftDestination(void) {
    RowShiftResult result = check_row_shift_destination(R5);
    R0 = result.panel_x;
    R1 = result.row;
    R3 = result.param_ptr;
    RETURN_TO_CALLER();
}

/* ── battle_aiDispatchByVersion_81159B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r7; bool z, n, c, v; } call_sub_80B8786_result;
/* register form: generated wrapper: battle_spawnType2LinkedChild has no typed C interface yet */
static inline call_sub_80B8786_result call_sub_80B8786(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnType2LinkedChild);
    return (call_sub_80B8786_result){ R0, R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Dispatch to the version-specific battle AI handler:
 * read the AI version, look up the handler in the jump table at byte_8115980,
 * invoke it through battle_spawnType2LinkedChild, and store the returned value into the
 * battle object's extra-vars slot. */
static call_sub_80B8786_result run_battle_ai(u32 r2, u32 r3, u32 battle_obj) {
    u32 ai_data  = LD32(battle_obj + oBattleObject_AIDataPtr);
    u32 version  = LD8(ai_data + oAIData_Version_16);
    u32 table_idx = version << 2;
    u32 handler  = LD32(A_byte_8115980 + table_idx);

    /* register form: the wrapper has no r6 parameter, but the original places
     * the handler address in r6 before the bl; save and restore so callers
     * see r6 unchanged (the original's pop {r4,r6,pc} reverts it). */
    u32 saved_r6 = R6;
    R6 = handler;
    call_sub_80B8786_result result = call_sub_80B8786(table_idx, r2, r3, version, battle_obj);
    R6 = saved_r6;

    ST32(battle_obj + oBattleObject_ExtraVars, result.r0);
    return result;
}

/* battle_aiDispatchByVersion_81159B0(r5 = battle object, r2 r3 pass-through to AI handler) -> r0..r3, flags */
Next battle_aiDispatchByVersion_81159B0(void) {
    u32 s4 = R4, sl = LR;
    call_sub_80B8786_result res = run_battle_ai(R2, R3, R5);
    R0 = res.r0, R1 = res.r1, R2 = res.r2, R3 = res.r3;
    R4 = s4, LR = sl;
    SET_FLAGS_NZ(res.r0);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdatePhaseThenExtraVars_81159C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_objectUpdateDispatchPhase_80165C2_result_sub_81159C4;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result_sub_81159C4 call_battle_objectUpdateDispatchPhase_80165C2_sub_81159C4(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result_sub_81159C4){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1; } call_sub_80B87A6_result;
/* register form: generated wrapper: battleObject_setPhaseToEight_80B87A6 has no typed C interface yet */
static inline call_sub_80B87A6_result call_sub_80B87A6(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_setPhaseToEight_80B87A6);
    return (call_sub_80B87A6_result){ R1 };
}

/* battle_objectUpdatePhaseThenExtraVars_81159C4: run one update-dispatch phase for the battle object the caller
 * selected, then — if that phase left the object at phase 8 with extra vars
 * still pending — run the extra-var handler battleObject_setPhaseToEight_80B87A6 on them.
 *
 * Every output register (r1 r5 r8 r9 r10 r11 r12) is produced by one of the
 * two callees: the dispatch phase leaves r1/r5/r8-r12 behind, and when the
 * extra-var handler runs it overwrites r1. Nothing is computed here, so the
 * callees' own guest-register writes are the result; no values are routed
 * through structs or return values. */

static void update_phase_then_extra_vars(u32 r2, u32 r3, u32 r4, u32 r5,
                                         u32 r6, u32 r7, u32 r8, u32 r9,
                                         u32 r11, u32 r12) {
    /* Dispatch the object's current update phase. It hands back the register
     * set it leaves behind; r5 is the battle object it worked on. */
    call_battle_objectUpdateDispatchPhase_80165C2_result_sub_81159C4 upd =
        call_battle_objectUpdateDispatchPhase_80165C2_sub_81159C4(r2, r3, r4, r5, r6, r7, r8, r9, r11, r12);

    u32 object = upd.r5;

    /* Phase 8 with pending extra vars: run the extra-var handler.
     * Its r1 result stays in the guest state, as the original leaves it. */
    if (G(BattleObject, object)->CurStateActionPhaseAndPhaseInitialized == 8) {
        u32 extraVars = LD32(object + oBattleObject_ExtraVars);
        if (extraVars != 0)
            call_sub_80B87A6(extraVars);
    }
}

/* inputs: c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 * outputs: r1 r5 r8 r9 r10 r11 r12
 * clobbers: nz c v r0 r2 r3 r4 r6 r7 lr
 * The entry flags c/v reach the dispatch callee untouched, exactly as in the
 * original (push {lr} does not touch flags). r10 passes through the callee
 * untouched, so the wrapper keeps it as on entry. */
Next battle_objectUpdatePhaseThenExtraVars_81159C4(void) {
    update_phase_then_extra_vars(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickColorShaderFromExtraVars_81159DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_battle_isPaused_result;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result call_battle_isPaused(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result call_battle_isTimeStop(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setColorShader_result;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result call_sprite_setColorShader(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_tickColorShaderFromExtraVars_81159DC (0x081159DC).
 * Counts down the color-shader timer in ExtraVars+4 while the battle is not paused
 * or stopped. Every 4th tick (timer bit 1 clear after decrement) it reapplies shader 0xF.
 * Returns r1: the early-exit value from the pause/time-stop checks, else 2.
 *
 * Caveat: the original leaves r1 as sprite_setColorShader leaves it. The wrapper does
 * not return r1, so this port returns 2, which is correct only if that callee preserves r1.
 * Confirm against the real callee before relying on it. */
static u32 tick_color_shader_timer(u32 obj) {
    call_battle_isPaused_result paused = call_battle_isPaused();
    if (!paused.z)
        return paused.r1;

    call_battle_isTimeStop_result time_stop = call_battle_isTimeStop();
    if (!time_stop.z)
        return time_stop.r1;

    u32 timer_addr = obj + oBattleObject_ExtraVars + 4;
    u32 timer = LD32(timer_addr);
    if (timer == 0)
        return time_stop.r1;

    timer -= 1;
    ST32(timer_addr, timer);

    /* Reapply the shader only on ticks where bit 1 of the remaining count is set. */
    if ((timer & 2) == 0)
        return 2;

    (void)call_sprite_setColorShader(0xF, obj);
    return 2;
}

/* Thin adapter: r5 = battle object, r1 = result. */
Next battleObject_tickColorShaderFromExtraVars_81159DC(void) {
    R1 = tick_color_shader_timer(R5);
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementTick_8115CD8 ── */
/* Run the current phase of a charged attack through its handler table:
 * charge update, then attack on the flagged frame, then exit after a delay.
 * The phase byte is already a byte offset into the table (0, 4, 8). */

/* register form: the handler is reached through a code address, and the original keeps r4-r7
 * intact across it, whatever the handler does with them. */
static void call_attack_phase_handler(u32 phase_offset, u32 handler) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = phase_offset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

static void run_charged_attack_phase(u32 attack_vars) {
    u32 phase_offset = LD8(attack_vars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_8115CEC + phase_offset);

    call_attack_phase_handler(phase_offset, handler);
}

/* aiAttack_dispatchHitElementTick_8115CD8(r7 = AI attack vars); r5, r6 and r10 pass through to the handler,
 * and the output registers are whatever the handler leaves. */
Next aiAttack_dispatchHitElementTick_8115CD8(void) {
    run_charged_attack_phase(R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackOnFlagFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_ai_attackOnFlagFrame;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_ai_attackOnFlagFrame call_sprite_getFrameParameters_ai_attackOnFlagFrame(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_ai_attackOnFlagFrame){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bit of the sprite frame parameters that marks the frame on which the attack starts. */
#define ATTACK_TRIGGER_FRAME_FLAG 0x80

/* Once the object's animation reaches the flagged frame, start the attack step:
 * load the step timer, switch animation and set the hit element field.
 * Returns the flag mask, which the original leaves in r1 on both paths. */
static u32 attack_on_flag_frame(BattleObject *object, AIAttackVars *attackVars) {
    u32 frameParams = call_sprite_getFrameParameters_ai_attackOnFlagFrame((uintptr_t)object).r0;

    if (frameParams & ATTACK_TRIGGER_FRAME_FLAG) {
        ST32((uintptr_t)object + oBattleObject_ExtraVars + 4, 0);
        attackVars->StepTimer = attackVars->AttackDuration;
        object->CurAnim = CUR_ANIM_DESPAWN;
        ST16(attackVars + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
    }

    return ATTACK_TRIGGER_FRAME_FLAG;
}

/* ai_attackOnFlagFrame(r5 = battle object, r7 = AI attack vars) -> r1; r3 is left by the callee */
Next ai_attackOnFlagFrame(void) {
    R1 = attack_on_flag_frame(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchScriptIdTick_8115E4C ── */
/* Call one script handler through its code address.
 * register form: the handler is reached through a jump table, and r4/r6 (the caller's
 * values, r6 = AI state) must survive it even if the handler changes them. */
static void call_script_handler_sub_8115E4C(u32 script_id, u32 handler) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;

    R0 = script_id;
    R1 = handler;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R6 = saved_r6;
}

/* Run the current step of this AI's attack script.
 * ScriptId is a byte offset into the handler table (0, 4 or 8). */
static void run_ai_script_step(u32 ai_state) {
    u32 script_id = LD8(ai_state + oAIState_ScriptId);
    u32 handler = LD32(A_off_8115E60 + script_id);

    call_script_handler_sub_8115E4C(script_id, handler);
}

/* ai_dispatchScriptIdTick_8115E4C(r6 = AI state); the other registers pass through to and from the handler */
Next ai_dispatchScriptIdTick_8115E4C(void) {
    run_ai_script_step(R6);
    RETURN_TO_CALLER();
}

/* ── battle_animEvent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline void call_object_clearCollisionRegion_battle_animEvent(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_battle_animEvent;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_battle_animEvent call_sprite_getFrameParameters_battle_animEvent(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_battle_animEvent){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_setCollisionRegion_result_battle_animEvent;
/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline call_object_setCollisionRegion_result_battle_animEvent call_object_setCollisionRegion_battle_animEvent(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
    return (call_object_setCollisionRegion_result_battle_animEvent){ R1 };
}

#define FRAME_FLAG_ANIM_END 0x80  /* frame-parameter bit: last frame of the animation */
#define NEXT_ANIM           4
#define NEXT_EXTRA_VALUE    8

/* Clear the object's collision region. Once its current animation reaches the
 * final frame, switch to animation 4, enable collision region 1 and set the
 * first extra variable to 8.
 * Returns the value the original leaves in r1. */
static u32 battle_anim_event(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    call_object_clearCollisionRegion_battle_animEvent(object_addr);

    u32 frameParams = call_sprite_getFrameParameters_battle_animEvent(object_addr).r0;
    if (!(frameParams & FRAME_FLAG_ANIM_END))
        return FRAME_FLAG_ANIM_END;

    object->CurAnim = NEXT_ANIM;
    u32 regionR1 = call_object_setCollisionRegion_battle_animEvent(1, object_addr).r1;
    ST32(object_addr + oBattleObject_ExtraVars, NEXT_EXTRA_VALUE);
    return regionR1;
}

/* battle_animEvent(r5 = battle object) -> r1 (r3 is left as the callees set it) */
Next battle_animEvent(void) {
    R1 = battle_anim_event(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8115EDC ── */
/* Byte at +0x6B of the battle object, used here as a frame counter. */
#define FRAME_TIMER_OFFSET 0x6B
#define FRAME_TIMER_LIMIT  60
#define NEXT_EXTRA_VAR     0xC

/* Count one frame on the object's timer. After 60 frames, restart the timer and
 * set the first ExtraVars word to 0xC (moving the object on to its next step).
 * Returns the value left in r1: the incremented count, or 0 when the timer expired. */
static u32 tick_frame_timer(u32 object) {
    u32 timer = LD8(object + FRAME_TIMER_OFFSET) + 1;
    ST8(object + FRAME_TIMER_OFFSET, timer);

    if (timer == FRAME_TIMER_LIMIT) {
        timer = 0;
        ST8(object + FRAME_TIMER_OFFSET, timer);
        ST32(object + oBattleObject_ExtraVars, NEXT_EXTRA_VAR);
    }
    return timer;
}

/* sub_8115EDC(r5 = battle object) -> r1 = timer value */
Next sub_8115EDC(void) {
    R1 = tick_frame_timer(R5);
    RETURN_TO_CALLER();
}

/* ── sub_81162AA ── */
/* Empty routine: the original only saves and restores registers.
 * Callers read r5 afterwards, so the value passes through unchanged. */
static u32 empty_routine(u32 value) {
    return value;
}

/* sub_81162AA(r5 = value) -> r5 (unchanged) */
Next sub_81162AA(void) {
    R5 = empty_routine(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectClearFlagAndRestartAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_alliance_permission_flags(u32 toolkit);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A_battle_objectClearFlagAndRestartAction(void) {
    return read_alliance_permission_flags(A_eToolkit);
}

enum {
    HIDE_FLAG_MASK = 0x02,        /* object header flag cleared here (visible bit) */
    STATE_UNK5C_RESTART = 0x02,   /* bit of the battle state's unk5c that requests a restart */
    RESTART_ACTION = 1
};

/* Clear the object's visible flag bit, and if the battle state asks for it, restart the
 * object at action 1 from phase 0. Returns the cleared mask. */
static u32 clear_flag_and_restart_action(BattleObject *object) {
    object->Flags &= ~HIDE_FLAG_MASK;

    if (call_battle_getStateUnk5c_800139A_battle_objectClearFlagAndRestartAction() & STATE_UNK5C_RESTART) {
        object->CurAction = RESTART_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
    }

    return HIDE_FLAG_MASK;
}

/* Adapter: passes the battle object argument in and returns the cleared mask. */
Next battle_objectClearFlagAndRestartAction(void) {
    R1 = clear_flag_and_restart_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_destroyActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: relatedToIsBattleOver_800A11C has no typed C interface yet.
 * Its only output is R5, which it leaves as the caller set it, so the typed function
 * returns the actor address and the adapter writes it back to R5. */
static inline void call_relatedToIsBattleOver_800A11C_battle_destroyActor(u32 actor_addr) {
    R5 = actor_addr;
    GUEST_CALL(relatedToIsBattleOver_800A11C);
}

typedef struct { u32 slot_addr, slot_index, slot_value; bool carry, overflow; } call_RemoveGivenAliveBattleActorFromList_result_battle_destroyActor;
/* register form: generated wrapper: RemoveGivenAliveBattleActorFromList has no typed C interface yet */
static inline call_RemoveGivenAliveBattleActorFromList_result_battle_destroyActor call_RemoveGivenAliveBattleActorFromList_battle_destroyActor(u32 actor_addr) {
    R0 = actor_addr;
    GUEST_CALL(RemoveGivenAliveBattleActorFromList);
    return (call_RemoveGivenAliveBattleActorFromList_result_battle_destroyActor){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Take a defeated actor out of the battle: run the battle-over bookkeeping, drop it
 * from the list of living actors and switch the object to its destroy state.
 * Returns the actor's address unchanged. */
static u32 destroy_battle_actor(u32 actor_addr, BattleObject *actor) {
    call_relatedToIsBattleOver_800A11C_battle_destroyActor(actor_addr);
    call_RemoveGivenAliveBattleActorFromList_battle_destroyActor(actor_addr);

    /* One word write: sets the state to "destroy" and resets action, phase and
     * phase-initialized to 0. */
    actor->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return actor_addr;
}

/* battle_destroyActor(r5 = battle object); the actor address is written back to R5 unchanged,
 * and the list removal's results (r1-r3) are left as they are */
Next battle_destroyActor(void) {
    R5 = destroy_battle_actor(R5, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_clearFlagAndSetCurAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_alliance_permission_flags(u32 toolkit);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A(void) {
    return read_alliance_permission_flags(A_eToolkit);
}

enum {
    OBJECT_FLAG_BUSY = 2,        /* the object's "busy" bit in its header flags */
    BATTLE_STATE_START_ACTION_BIT = 1  /* bit index in the battle state word that asks for a new action */
};

/* Battle AI helper: clear the object's busy flag in its header, then consult
 * the battle state: if the start-action bit of the state word is set, start
 * action 1 and reset the phase counter/initialized flag pair. Returns the
 * busy-flag mask, which the caller finds left over in its scratch value. */
static u32 ai_clearFlagAndSetCurAction_body(BattleObject *obj) {
    obj->Flags = obj->Flags & ~(u32)OBJECT_FLAG_BUSY;

    u32 state = call_battle_getStateUnk5c_800139A();

    if ((state >> BATTLE_STATE_START_ACTION_BIT) & 1u) {
        obj->CurAction = 1;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return OBJECT_FLAG_BUSY;
}

Next ai_clearFlagAndSetCurAction(void) {
    R1 = ai_clearFlagAndSetCurAction_body(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_deleteBattleObject ── */
/* Not finished: the register-free call and the R5 output.
 * relatedToIsBattleOver_800A11C has no typed interface yet, so its wrapper
 * returns nothing and the typed function cannot return the value it leaves in
 * the object register. The wrapper call stays, and the adapter writes no R5;
 * the callee's value still reaches the caller, as in the original.
 * The task names the callee remove_actor_from_battle, but the symbol is
 * relatedToIsBattleOver_800A11C, so the signature is not guessed here.
 * The list entry, value and index names below are inferred from the
 * RemoveGivenAliveBattleActorFromList summary; its result is not used. */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: relatedToIsBattleOver_800A11C has no typed C interface yet */
static inline void call_relatedToIsBattleOver_800A11C(u32 object_addr) {
    R5 = object_addr;
    GUEST_CALL(relatedToIsBattleOver_800A11C);
}

typedef struct { u32 list_entry, list_value, list_index; bool carry, overflow; } call_RemoveGivenAliveBattleActorFromList_result;
/* register form: generated wrapper: RemoveGivenAliveBattleActorFromList has no typed C interface yet */
static inline call_RemoveGivenAliveBattleActorFromList_result call_RemoveGivenAliveBattleActorFromList(u32 object_addr) {
    R0 = object_addr;
    GUEST_CALL(RemoveGivenAliveBattleActorFromList);
    return (call_RemoveGivenAliveBattleActorFromList_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Delete a battle object: run the battle-over bookkeeping check, unlink the
 * object from the alive-actor list, then mark its state as "destroyed".
 * object_addr is the object's guest address, which the wrappers need. */
static void delete_battle_object(BattleObject *object, u32 object_addr) {
    call_relatedToIsBattleOver_800A11C(object_addr);
    call_RemoveGivenAliveBattleActorFromList(object_addr);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_deleteBattleObject: the object's guest address arrives in the first argument register. */
Next battle_deleteBattleObject(void) {
    delete_battle_object(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_updateCustGauge_8116720 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool c, v; } call_SetCustGauge_result_battle_updateCustGauge_8116720;
/* register form: generated wrapper: SetCustGauge has no typed C interface yet */
static inline call_SetCustGauge_result_battle_updateCustGauge_8116720 call_SetCustGauge_battle_updateCustGauge_8116720(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCustGauge);
    return (call_SetCustGauge_result_battle_updateCustGauge_8116720){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define AI_STATE_OFFSET     0x80  /* AI state block within the object's AI data */
#define OBJ_GAUGE_PER_HP    0x80  /* halfword in the object: gauge units per point of HP lost */
#define OBJ_HEADER_FLAG_02  0x02  /* object header flag cleared after the AI script runs */

/* register form: the AI script is called through a code address and expects the AI data in r4
 * and the AI state in r6; this function must leave both registers as it found them. */
static void run_cust_gauge_ai_script(u32 script, u32 script_id, u32 ai_data, u32 ai_state) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;

    R0 = script_id;
    R1 = script;
    R4 = ai_data;
    R6 = ai_state;
    GUEST_CALL_ADDR(script);

    R4 = saved_r4;
    R6 = saved_r6;
}

/* register form: SetCustGauge can leave r1 untouched, and our callers read r1 afterwards.
 * Its wrapper only sets r0, so the lost HP has to be placed in r1 before the call.
 * Run the object's AI script, then set the Custom gauge in proportion to the HP it has lost.
 * Returns r1 as SetCustGauge leaves it. */
static u32 update_cust_gauge_from_damage(u32 object) {
    u32 ai_data = LD32(object + oBattleObject_AIDataPtr);
    u32 ai_state = ai_data + AI_STATE_OFFSET;
    u32 script_id = LD8(ai_state + oAIState_ScriptId);   /* byte offset into the script table */
    u32 script = LD32(A_off_8116754 + script_id);

    run_cust_gauge_ai_script(script, script_id, ai_data, ai_state);

    u32 flags = LD8(object + oObjectHeader_Flags);
    ST8(object + oObjectHeader_Flags, flags & ~OBJ_HEADER_FLAG_02);

    u32 hp = LD16(object + oBattleObject_HP);
    u32 max_hp = LD16(object + oBattleObject_MaxHP);
    u32 gauge_per_hp = LD16(object + OBJ_GAUGE_PER_HP);
    u32 hp_lost = max_hp - hp;

    R1 = hp_lost;
    return call_SetCustGauge_battle_updateCustGauge_8116720(hp_lost * gauge_per_hp).r1;
}

/* battle_updateCustGauge_8116720(r5 = battle object) -> r1 */
Next battle_updateCustGauge_8116720(void) {
    R1 = update_cust_gauge_from_damage(R5);
    RETURN_TO_CALLER();
}

/* ── battle_slot_spawnNavPic_811677A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r7; } call_sub_81167D2_result;
/* register form: generated wrapper: battle_randTierFromParam1Table_81167D2 has no typed C interface yet */
static inline call_sub_81167D2_result call_sub_81167D2(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_randTierFromParam1Table_81167D2);
    return (call_sub_81167D2_result){ R0, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r6, r7; } call_sub_8015C94_result;
/* register form: generated wrapper: sub_8015C94 has no typed C interface yet */
static inline call_sub_8015C94_result call_sub_8015C94(u32 r2, u32 r3, u32 r5) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_8015C94);
    return (call_sub_8015C94_result){ R0, R1, R2, R3, R4, R6, R7 };
}

typedef struct { u32 r5; } call_object_spawnObj79FromSource_result;
/* register form: generated wrapper: object_spawnObj79FromSource has no typed C interface yet */
static inline call_object_spawnObj79FromSource_result call_object_spawnObj79FromSource(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnObj79FromSource);
    return (call_object_spawnObj79FromSource_result){ R5 };
}

/* battle_slot_spawnNavPic_811677A: Scan the 8-entry battle-slot table for an empty slot,
 * look up its object type, configure parameters, and spawn object 79.
 * Preserved (pass-through): r4, r6, r7.  Output: r5 (new slot ptr from spawn). */

struct sub_811677A_result {
    u32 r5;
    u32 r6;
};

static struct sub_811677A_result battle_slot_spawn_obj79(u32 r5, u32 r6) {
    /* register form: save r4, r6, r7 so preserved values survive the
       temporary writes needed for wrapper calls below */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    /* Scan up to 8 u32 slots starting at (r5 + 0x60) for a zero entry */
    u32 slot_addr = r5 + 0x60;
    bool found = false;
    for (u32 i = 0; i < 8; i++) {
        if (LD32(slot_addr) == 0) {
            found = true;
            break;
        }
        slot_addr += 4;
    }

    u32 new_r5 = r5;

    if (found) {
        /* battle_randTierFromParam1Table_81167D2 reads R7 (slot ptr) and R5; returns type ID in R0,
           possibly updated slot ptr in R7 */
        R7 = slot_addr;  /* register form: battle_randTierFromParam1Table_81167D2 reads R7 as input,
                            not covered by the wrapper's (r5) signature */
        call_sub_81167D2_result d2 = call_sub_81167D2(r5);
        u32 type_id = d2.r0;

        /* Build lookup parameters consumed by sub_8015C94 via R4, R6, R7 */
        R4 = (LD8(A_byte_81167C8 + type_id) << 8) | type_id;
        R6 = LD8(A_byte_81167CD + type_id);
        /* R7 already reflects battle_randTierFromParam1Table_81167D2's output in the register file */

        call_sub_8015C94_result c94 =
            call_sub_8015C94(0x10000, 0xF880080, r5);

        if (c94.r0 != 0) {
            /* Spawn object 79: pass c94's computed parameters */
            call_object_spawnObj79FromSource_result spawn =
                call_object_spawnObj79FromSource(
                    c94.r0, c94.r1, 0, 0,
                    c94.r4, r5, c94.r6, c94.r7);
            new_r5 = spawn.r5;
        }
    }

    /* register form: restore preserved r4, r6, r7 (original uses push/pop) */
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;

    return (struct sub_811677A_result){ new_r5, r6 };
}

/* battle_slot_spawnNavPic_811677A(r5 = battle slot base pointer) -> r5 (new), r6 (unchanged) */
Next battle_slot_spawnNavPic_811677A(void) {
    struct sub_811677A_result res = battle_slot_spawn_obj79(R5, R6);
    R5 = res.r5;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── battle_randTierFromParam1Table_81167D2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r7; } call_battle_conditionalRngRoll_result;
/* register form: generated wrapper: battle_conditionalRngRoll has no typed C interface yet */
static inline call_battle_conditionalRngRoll_result call_battle_conditionalRngRoll(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_conditionalRngRoll);
    return (call_battle_conditionalRngRoll_result){ R0, R7 };
}

typedef struct { u32 r0, r7; } call_GetPositiveSignedRNG_result;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result call_GetPositiveSignedRNG(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result){ R0, R7 };
}

/* battle_randTierFromParam1Table_81167D2: pick a value from a 4x16 lookup table for a battle object.
 * r5 = battle object. battle_conditionalRngRoll decides whether to roll at
 * all: a result of 4 short-circuits and returns 4 unchanged. Otherwise a
 * random roll (GetPositiveSignedRNG) picks the column and the object's
 * Param1 picks the row of byte_81167F4. Both callees also leave a value in
 * r7, which this routine passes through to its caller. */
typedef struct { u32 value; u32 r7; } Sub_81167D2_Result;

static Sub_81167D2_Result sub_81167D2_impl(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    call_battle_conditionalRngRoll_result roll = call_battle_conditionalRngRoll(object_addr);
    if (roll.r0 == 4)
        return (Sub_81167D2_Result){ roll.r0, roll.r7 };

    call_GetPositiveSignedRNG_result rng = call_GetPositiveSignedRNG();

    /* column = low 4 bits of the roll, row = Param1 * 16 */
    u32 row = object->Param1 << 4;
    u32 index = (rng.r0 & 0xF) + row;
    u32 value = LD8(A_byte_81167F4 + index);

    return (Sub_81167D2_Result){ value, rng.r7 };
}

/* battle_randTierFromParam1Table_81167D2(r5 = battle object) -> r0 = table value, r7 = passthrough */
Next battle_randTierFromParam1Table_81167D2(void) {
    Sub_81167D2_Result res = sub_81167D2_impl(R5);
    R0 = res.value;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_conditionalRngRoll ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r7; } call_GetPositiveSignedRNG_result_battle_conditionalRngRoll;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_battle_conditionalRngRoll call_GetPositiveSignedRNG_battle_conditionalRngRoll(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_battle_conditionalRngRoll){ R0, R7 };
}

/* Scan the eight battle-object slots at base+0x60. Count the slots holding a
 * live object, and among those the ones whose byte-6 sub-type is >= 1
 * (signed compare). An object whose byte-4 type is 4 aborts the whole check.
 * If at least five objects are present and three are eligible, roll the RNG:
 * a value of 4 (mod 8) wins and is returned; any other outcome returns the
 * value the RNG helper leaves in r7 (the caller cleared r7 before the call,
 * and the helper passes it through, so that is 0). */
static u32 battle_conditional_rng_roll(u32 base) {
    u32 slot = base + 0x60;
    u32 present = 0;
    u32 eligible = 0;

    for (int i = 0; i < 8; i++, slot += 4) {
        u32 object = LD32(slot);
        if (object == 0)
            continue;
        present++;
        if (LD8(object + 4) == 4)
            return 0;                    /* early exit: r7 is still 0 here */
        if (LD8(object + 6) >= 1)
            eligible++;
    }

    if ((s32)present < 5 || (s32)eligible < 3)
        return 0;                        /* r7 is still 0 -> result 0 */

    call_GetPositiveSignedRNG_result_battle_conditionalRngRoll rng = call_GetPositiveSignedRNG_battle_conditionalRngRoll();
    if ((rng.r0 & 7) != 4)
        return rng.r7;                   /* mov r0, r7 with the callee's r7 */
    return 4;                            /* mov r7, r0 ; mov r0, r7 */
}

/* battle_conditionalRngRoll(r5 = object-table base) -> r0, r7.
 * r7 ends as the entry value (the epilogue pop restores it), but it must be
 * 0 while GetPositiveSignedRNG runs, since the failed-roll path returns the
 * callee's r7. */
Next battle_conditionalRngRoll(void) {
    u32 saved_r7 = R7;
    u32 result;
    R7 = 0;                              /* mov r7, #0 at the top of the routine */
    result = battle_conditional_rng_roll(R5);
    R0 = result;
    R7 = saved_r7;                       /* pop {r4,r6,r7,pc} restores entry r7 */
    RETURN_TO_CALLER();
}

/* ── battle_decrementHp ── */
/* Decrement a battle object's HP by one, unless it is already zero (or the
 * 16-bit value reads as negative, which the original also leaves alone).
 * Returns the new HP. */
static u32 battle_decrementHp_typed(BattleObject *object) {
    u32 hp = object->HP;
    if ((s32)hp <= 0)
        return hp;
    hp -= 1;
    object->HP = hp;
    return hp;
}

/* battle_decrementHp(r0 = battle object) -> r1 = new HP */
Next battle_decrementHp(void) {
    R1 = battle_decrementHp_typed(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── sub_8116904 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: reqBBS_813EE58 has no typed C interface yet */
static inline void call_reqBBS_813EE58(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_813EE58);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sub_8116904;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_8116904 call_sprite_update_sub_8116904(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_8116904){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the BBS request routine on its request data, then update the sprite of
 * the object that the caller passed in. */
static void update_bbs_request_and_sprite(u32 object) {
    call_reqBBS_813EE58(A_eReqBBS2001150);
    call_sprite_update_sub_8116904(object);
}

/* sub_8116904(r5 = object); r2, r3, r5 are left as sprite_update returns them */
Next sub_8116904(void) {
    update_bbs_request_and_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── petMenu_dispatchObjectState_8116924 ── */
/* Pet-menu object dispatcher (petMenu_dispatchObjectState_8116924).
 *
 * A trampoline: it reads the pet-menu object's state byte at [r5+8], picks
 * a handler address from the three-entry table at off_8116938, and calls
 * it with LR pointing back here, so the handler returns straight through
 * to petMenu_dispatchObjectState_8116924's caller. The handler is entered with r0 = its own
 * address (r0 still holds the table entry when `bx r0` executes) and
 * r1 = the state byte; its register results (r2, r3, r5, r10, r11) flow
 * unchanged to the caller, and the flags are whatever the handler left. */

/* register form: dispatch through a code address taken from a jump table;
 * the three handlers have no typed wrappers, and their r2/r3/r5/r10/r11
 * results must reach petMenu_dispatchObjectState_8116924's caller unfiltered, which rules out a
 * typed wrapper for them. */
static u32 call_pet_menu_handler(u32 handler, u32 state) {
    R0 = handler;   /* handler entry state: r0 = handler address ... */
    R1 = state;     /* ... r1 = the object's state byte */
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Run one pet-menu object step: dispatch on the state byte at [object+8]
 * (an index into the handler table at off_8116938). */
static void run_pet_menu_object(u32 object) {
    u32 state = LD8(object + 8);
    u32 handler = LD32(A_off_8116938 + state);
    call_pet_menu_handler(handler, state);
}

/* petMenu_dispatchObjectState_8116924(r5 = pet-menu object) -> r2 r3 r5 r10 r11 left by the handler */
Next petMenu_dispatchObjectState_8116924(void) {
    run_pet_menu_object(R5);
    RETURN_TO_CALLER();
}

/* ── petMenu_initSprite_8116944 ── */
/* register form: calls initGuiSprite_8002770 outside this file, which has no typed C interface yet */
static void init_gui_sprite_sub_8116944(int type) {
    R0 = 1;
    R1 = type;
    GUEST_CALL(initGuiSprite_8002770);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_set_anim_sub_8116944(u8 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_load_anim_data_sub_8116944(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void sprite_no_shadow_sub_8116944(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setSubEntryPaletteBank_800304A outside this file, which has no typed C interface yet */
static void sprite_set_sub_entry_palette_bank(u32 bank) {
    R0 = bank;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void sprite_set_palette_sub_8116944(int pal) {
    R0 = pal;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void sprite_set_priority_sub_8116944(void) {
    R0 = 0;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void slot_list_store_halfword_and_clear(u32 v) {
    R0 = v;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void sprite_set_sub_record_field_a_sub_8116944(void) {
    R0 = 0;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: calls sprite_setCoordinates outside this file, which has no typed C interface yet */
static void sprite_set_xy(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(sprite_setCoordinates);
}

/* register form: calls petMenu_updateObject_81169B0 outside this file, which has no typed C interface yet.
 * The original passes R0 (=6) as an argument; the function clobbers R0 on return. */
static void pet_menu_update_object(u32 arg) {
    R0 = arg;
    GUEST_CALL(petMenu_updateObject_81169B0);
}

/* Initialize a pet-menu sprite record. `obj` points to the record (R5 in the original).
 * Leaves R0 and the flags as petMenu_updateObject_81169B0 does, matching the original. */
static void pet_menu_init_sprite(u32 obj, int gui_type) {
    init_gui_sprite_sub_8116944(gui_type);
    sprite_set_anim_sub_8116944(LD8(obj + 4));
    sprite_load_anim_data_sub_8116944();
    sprite_no_shadow_sub_8116944();
    sprite_set_sub_entry_palette_bank(0xC);
    sprite_set_palette_sub_8116944(0);
    sprite_set_priority_sub_8116944();
    slot_list_store_halfword_and_clear(0x2D4);
    sprite_set_sub_record_field_a_sub_8116944();

    ST8(obj + 8, 4);

    u8 a = 0, b = 1;
    if (LD8(obj + 5) != 0) {
        a = 8;
        b = 0x23;
    }
    ST8(obj + 9, a);
    ST8(obj, b);

    sprite_set_xy(0xB0, 0x40);
    ST8(obj + 4, 0xFF);
    ST8(obj + 0xC, 6);
    pet_menu_update_object(6);
}

/* petMenu_initSprite_8116944(r1 = gui type, r5 = pet-menu object) -> r0 = petMenu_updateObject's return; flags from it */
Next petMenu_initSprite_8116944(void) {
    u32 obj = R5;
    int gui_type = (int)R1;
    pet_menu_init_sprite(obj, gui_type);
    RETURN_TO_CALLER();
}

/* ── petMenu_updateObject_81169B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_petMenu_updateObject_81169B0;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_petMenu_updateObject_81169B0 call_sprite_update_petMenu_updateObject_81169B0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_petMenu_updateObject_81169B0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls a Thumb handler through its code address (mov lr, pc; bx r0), as the original does.
 * The handler sees r0 = its own address, r5 = the pet object and r7 = ePETMenuData. */
static void call_pet_handler(u32 handler, u32 object) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R5 = object;
    R7 = A_ePETMenuData;
    GUEST_CALL_ADDR(handler);
}

/* Runs the state handler selected by the object's byte at +9, then refreshes its sprite.
 * The handler may change the object pointer in r5, and sprite_update acts on that value. */
static void pet_menu_update_object_petMenu_updateObject_81169B0(u32 object) {
    /* The byte at +9 is used as a raw byte offset into the handler table, as the original does. */
    u32 handler_offset = LD8(object + 9);
    u32 handler = LD32(A_off_81169CC + handler_offset);

    call_pet_handler(handler, object);

    /* register form: sprite_update must use the r5 the handler leaves behind, and the
     * handler helper form can only return r0. */
    u32 object_after = R5;
    call_sprite_update_petMenu_updateObject_81169B0(object_after);
}

/* petMenu_updateObject_81169B0: r5 = pet object. Restores the caller's r7 on return, as the original's pop does. */
Next petMenu_updateObject_81169B0(void) {
    u32 entry_r7 = R7;
    pet_menu_update_object_petMenu_updateObject_81169B0(R5);
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── npc_tickDisappearTimer_81169D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_npc_tickDisappearTimer_81169D8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_npc_tickDisappearTimer_81169D8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_npc_tickDisappearTimer_81169D8 call_sprite_loadAnimationData_npc_tickDisappearTimer_81169D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_npc_tickDisappearTimer_81169D8){ R2, R4, R5 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_sprite_noShadow_result_npc_tickDisappearTimer_81169D8;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_npc_tickDisappearTimer_81169D8 call_sprite_noShadow_npc_tickDisappearTimer_81169D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_npc_tickDisappearTimer_81169D8){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* npc_tickDisappearTimer_81169D8 (0x081169D8).
 * Counts down the disappear timer at npc+0xC while the controller's delay at
 * ctrl+0x10 is zero. When the timer reaches zero, the NPC switches to its
 * vanish animation and hides its shadow. */
static void npc_tick_disappear_timer(u32 npc, u32 ctrl) {
    u8 timer;

    /* Wait while the controller's delay is still running. */
    if (LDS16(ctrl + 0x10) != 0)
        return;

    /* Count the disappear timer down by one. */
    timer = (u8)(LD8(npc + 0xC) - 1);
    ST8(npc + 0xC, timer);
    if (timer != 0)
        return;

    /* Timer expired: set the vanish state and play its animation. */
    ST8(npc + 9, 4);
    ST8(npc, 0x23);
    call_sprite_setAnimation_npc_tickDisappearTimer_81169D8(1, npc);
    call_sprite_loadAnimationData_npc_tickDisappearTimer_81169D8(npc);
    call_sprite_noShadow_npc_tickDisappearTimer_81169D8(npc);
}

/* npc_tickDisappearTimer_81169D8: inputs r5 (npc), r7 (controller); outputs r5. */
Next npc_tickDisappearTimer_81169D8(void) {
    npc_tick_disappear_timer(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_reloadObjectSprite_8116A04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_battle_reloadObjectSprite_8116A04;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_battle_reloadObjectSprite_8116A04 call_sprite_getFrameParameters_battle_reloadObjectSprite_8116A04(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_battle_reloadObjectSprite_8116A04){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_reloadObjectSprite_8116A04(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_reloadObjectSprite_8116A04;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_reloadObjectSprite_8116A04 call_sprite_loadAnimationData_battle_reloadObjectSprite_8116A04(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_reloadObjectSprite_8116A04){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_reloadObjectSprite_8116A04(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r5; } call_battle_queueOamEntriesForBattleObjectStateShadow_8116A44_result_battle_reloadObjectSprite_8116A04;
/* register form: generated wrapper: battle_queueOamEntriesForBattleObjectStateShadow_8116A44 has no typed C interface yet */
static inline call_battle_queueOamEntriesForBattleObjectStateShadow_8116A44_result_battle_reloadObjectSprite_8116A04 call_battle_queueOamEntriesForBattleObjectStateShadow_8116A44_battle_reloadObjectSprite_8116A04(void) {
    GUEST_CALL(battle_queueOamEntriesForBattleObjectStateShadow_8116A44);
    return (call_battle_queueOamEntriesForBattleObjectStateShadow_8116A44_result_battle_reloadObjectSprite_8116A04){ R5 };
}

/* Reloads a battle object's sprite when its frame flags have bits 6 or 7 set.
 * Returns the object pointer, which the calls that return r5 may reassign.
 * Original: battle_reloadObjectSprite_8116A04 (0x08116A04). */
static u32 reload_battle_object_sprite(u32 objectAddr) {
    u32 frameFlags = call_sprite_getFrameParameters_battle_reloadObjectSprite_8116A04(objectAddr).r0;

    /* Nothing to reload unless bits 6 and 7 of the frame flags are set. */
    if ((frameFlags & 0xC0) == 0)
        return objectAddr;

    call_sprite_setAnimation_battle_reloadObjectSprite_8116A04(0, objectAddr);
    objectAddr = call_sprite_loadAnimationData_battle_reloadObjectSprite_8116A04(objectAddr).r5;
    call_sprite_noShadow_battle_reloadObjectSprite_8116A04(objectAddr);
    objectAddr = call_battle_queueOamEntriesForBattleObjectStateShadow_8116A44_battle_reloadObjectSprite_8116A04().r5;

    /* Store 8 into the object's state byte at offset +9. */
    ST8(objectAddr + 9, 8);
    return objectAddr;
}

Next battle_reloadObjectSprite_8116A04(void) {
    R5 = reload_battle_object_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_setCurStateAndQueueOamForShadow_8116A28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 battle_object; } call_battle_queueOamEntriesForBattleObjectStateShadow_8116A44_result;
/* register form: generated wrapper: battle_queueOamEntriesForBattleObjectStateShadow_8116A44 has no typed C interface yet */
static inline call_battle_queueOamEntriesForBattleObjectStateShadow_8116A44_result call_battle_queueOamEntriesForBattleObjectStateShadow_8116A44(void) {
    GUEST_CALL(battle_queueOamEntriesForBattleObjectStateShadow_8116A44);
    return (call_battle_queueOamEntriesForBattleObjectStateShadow_8116A44_result){ R5 };
}

/* Set the object's CurState to destroy when the state byte the caller points at
 * already says destroy, then queue the shadow's OAM entries.
 * Returns the battle object as the queueing call leaves it. */
static u32 set_cur_state_and_queue_shadow_oam(BattleObject *battle_object, u8 *state_byte) {
    if (*state_byte == CUR_STATE_DESTROY)
        battle_object->CurState = CUR_STATE_DESTROY;
    return call_battle_queueOamEntriesForBattleObjectStateShadow_8116A44().battle_object;
}

/* battleObject_setCurStateAndQueueOamForShadow_8116A28 (08116A28):
 * inputs r5 = battle object, r7 = pointer to its state byte; output r5. */
Next battleObject_setCurStateAndQueueOamForShadow_8116A28(void) {
    R5 = set_cur_state_and_queue_shadow_oam(G(BattleObject, R5), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleCounterAndReturn_8116A3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 scratch0, scratch1, scratch2, scratch3, scratch4, scale_counter_addr, scratch6, scratch7;
    bool z, n, c, v;
} call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_8116A3C;
/* register form: generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A has no typed C interface yet */
static inline call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_8116A3C call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8116A3C(u32 scale_counter_addr) {
    R5 = scale_counter_addr;
    GUEST_CALL(sprite_clearScaleCounterAndMakeUnscalable_804668A);
    return (call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_8116A3C){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of clearing a sprite's scale counter: the scale counter address after the call,
 * and the caller's return address. */
typedef struct {
    u32 scale_counter_addr;
    u32 return_addr;
} ClearScaleReturn;

/* Clears the sprite's scale counter, then hands back the scale counter address the callee
 * left and the caller's return address.
 * Note: the callee has no typed C interface that returns its value yet, so the generated
 * wrapper is still called here; it is the only source of the callee's leftover values. */
static ClearScaleReturn clear_scale_then_return(u32 scale_counter_addr, u32 return_addr) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_8116A3C callee =
        call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8116A3C(scale_counter_addr);
    ClearScaleReturn result = { callee.scale_counter_addr, return_addr };
    return result;
}

/* sprite_clearScaleCounterAndReturn_8116A3C: clears the scale counter and returns to the caller.
 * The original pushes lr, calls, and pops pc. The callee clobbers lr, so the caller's return
 * address is passed in and handed back. */
Next sprite_clearScaleCounterAndReturn_8116A3C(void) {
    ClearScaleReturn result = clear_scale_then_return(R5, LR);
    R5 = result.scale_counter_addr;
    LR = result.return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_queueOamEntriesForBattleObjectStateShadow_8116A44 ── */
/* register form: calls sprite_queueOamEntryThunk_802FE28 outside this file, which has no typed C interface yet */
static void call_sub_802FE28(u32 a1, u32 a2, u32 notUsed, u32 a4) {
    R0 = a1;
    R1 = a2;
    R2 = notUsed;
    R3 = a4;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
}

/* Drive sprite_queueOamEntryThunk_802FE28 over a packed table of (a1, a2) pairs. Each entry is 8 bytes:
 * a1 at offset 0, a2 at offset 4. notUsed is fixed at 0 and a4 at 1. */
static void run_table(u32 base, u32 count) {
    for (u32 i = 0; i < count; i++) {
        u32 entry = base + i * 8;
        call_sub_802FE28(LD32(entry), LD32(entry + 4), 0, 1);
    }
}

/* Initialize three small table-driven groups of sprite_queueOamEntryThunk_802FE28 calls (3 + 3 + 2 entries). */
static void init_three_tables(void) {
    run_table(A_dword_8116A94, 3);
    run_table(A_dword_8116AB0, 3);
    run_table(A_dword_8116ACC, 2);
}

Next battle_queueOamEntriesForBattleObjectStateShadow_8116A44(void) {
    init_three_tables();
    SET_FLAGS_CMP(2, 2);
    RETURN_TO_CALLER();
}

/* ── epetMenuVariantDispatch_8116ADC ── */
/* register form: jump-table dispatch; the original branches through a loaded
 * pointer (mov lr, pc; bx r0) so we call the computed address directly.
 * Before the call: R0 = target, R1 = variant, R7 = ePETMenuData (menu data).
 * R5 (battle object) is already set by the caller and read by the target. */
static void epet_menu_dispatch(u32 battle_obj) {
    u32 variant = (u32)LD8(battle_obj + 8);
    u32 funcptr = LD32(A_off_8116AF0 + variant);
    u32 saved_r7 = R7;
    R0 = funcptr;
    R1 = variant;
    R7 = A_ePETMenuData;
    GUEST_CALL_ADDR(funcptr);
    R7 = saved_r7;
}

/* epetMenuVariantDispatch_8116ADC: ePET menu variant dispatch (r5 = battle object pointer) */
Next epetMenuVariantDispatch_8116ADC(void) {
    epet_menu_dispatch(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_navigationArrowInit_8116B00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_8116B00(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_8116B00;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_8116B00 call_sprite_loadAnimationData_sub_8116B00(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_8116B00){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sub_8116B00(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sub_8116B00;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sub_8116B00 call_sprite_setSubEntryPaletteBank_800304A_sub_8116B00(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sub_8116B00){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_8116B00(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_sub_8116B00;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_8116B00 call_sprite_setPriority_8002E14_sub_8116B00(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_8116B00){ R1, R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sub_8116B00(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_sub_8116B00(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setCoordinates_result_sub_8116B00;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_sub_8116B00 call_sprite_setCoordinates_sub_8116B00(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_sub_8116B00){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5, r10, r11; } call_sprite_dispatchVariantUpdate_8116B9C_result;
/* register form: generated wrapper: sprite_dispatchVariantUpdate_8116B9C has no typed C interface yet */
static inline call_sprite_dispatchVariantUpdate_8116B9C_result call_sprite_dispatchVariantUpdate_8116B9C(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sprite_dispatchVariantUpdate_8116B9C);
    return (call_sprite_dispatchVariantUpdate_8116B9C_result){ R2, R3, R5, R10, R11 };
}

/* Direct call to sub-record initializer at loc_8002774 (no generated wrapper). */
/* register form: known code address, no typed wrapper provided */
static void call_loc_8002774(u32 a1, u32 a2) {
    R0 = a1;
    R1 = a2;
    GUEST_CALL(loc_8002774);
}

/* Team byte values stored at sprite offset 0. */
#define TEAM_A  0x23
#define TEAM_B  0x43

/* Animation index overrides. */
#define ANIM_DEFAULT_KIND  3
#define ANIM_PET_NAVI      8

/* Initialize a battle sprite for display: pack team byte, set animation,
 * configure palette/priority/coordinates, then dispatch its variant update. */
static call_sprite_dispatchVariantUpdate_8116B9C_result
init_sprite_variant(u32 spr, u32 player_slot) {
    /* Store team byte: 0x43 if kind is set, else 0x23. */
    u8 kind = LD8(spr + 4);
    ST8(spr, kind ? TEAM_B : TEAM_A);

    /* Initialize sub-record fields. */
    call_loc_8002774(0, kind);

    /* Determine animation index; override for current PET navi. */
    u8 anim = LD8(spr + 4);
    if (anim == ANIM_DEFAULT_KIND && call_GetCurPETNavi().r0 != 0)
        anim = ANIM_PET_NAVI;

    /* Configure sprite appearance. */
    call_sprite_setAnimation_sub_8116B00(anim, spr);

    /* Load animation data; the sprite slot may be relocated. */
    call_sprite_loadAnimationData_result_sub_8116B00 anim_res = call_sprite_loadAnimationData_sub_8116B00(spr);
    spr = anim_res.r5;

    call_sprite_noShadow_sub_8116B00(spr);
    call_sprite_setSubEntryPaletteBank_800304A_sub_8116B00(0xD, spr);
    call_sprite_setPalette_sub_8116B00(1, spr);
    call_sprite_setPriority_8002E14_sub_8116B00(0, spr);
    call_slotList_storeHalfwordAndClearField_800306C_sub_8116B00(LD32(A_off_8116B90), spr);
    call_sprite_setSubRecordFieldA_8003060_sub_8116B00(0, spr);

    /* Set state: frame 4 active, sub-frame 0. */
    ST8(spr + 8, 4);
    ST8(spr + 9, 0);

    /* Compute display coordinates based on team kind and slot alignment. */
    u32 x, y;
    if (LD8(spr + 5) != 0) {
        u8 k = LD8(spr + 4);
        y = LD8(A_byte_8116BEC + (u32)k * 2);
        x = (LD8(player_slot + 4) == k) ? 0x1E : 0x16;
    } else {
        x = 0x16;
        y = 0x20;
    }
    call_sprite_setCoordinates_sub_8116B00(x, y, spr);

    /* Mark sprite as visible and active. */
    ST8(spr + 0xD, 1);
    ST8(spr + 0xC, 0);

    /* Final variant dispatch; produces the output registers. */
    return call_sprite_dispatchVariantUpdate_8116B9C(spr, player_slot);
}

/* battleObject_navigationArrowInit_8116B00(r5 = sprite, r7 = player slot, r10, lr) -> r2 r3 r5 r10 r11 */
Next battleObject_navigationArrowInit_8116B00(void) {
    call_sprite_dispatchVariantUpdate_8116B9C_result res = init_sprite_variant(R5, R7);
    R2 = res.r2; R3 = res.r3; R5 = res.r5; R10 = res.r10; R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchVariantUpdate_8116B9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sprite_dispatchVariantUpdate_8116B9C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_dispatchVariantUpdate_8116B9C call_sprite_update_sprite_dispatchVariantUpdate_8116B9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_dispatchVariantUpdate_8116B9C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Call the variant handler at a code address. The handler gets the variant
 * index in r1 and the object in r5, and its r5 is read back afterwards,
 * since the original passes that value on to sprite_update.
 * register form: the handler is reached through a code address (mov lr, pc; bx r0). */
static u32 call_variant_handler(u32 handler, u32 variant, u32 object) {
    R1 = variant;
    R5 = object;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* Run the handler for this object's variant, then the common sprite update.
 * The variant index is the byte at object+9, used as a raw byte offset into
 * the handler table (not scaled by 4). The outputs r2 r3 r5 r10 r11 are left
 * by call_sprite_update_sprite_dispatchVariantUpdate_8116B9C. */
static void dispatch_variant_then_update(u32 object) {
    u32 variant = LD8(object + 9);
    u32 handler = LD32(A_off_8116BB4 + variant);
    u32 object_after_handler = call_variant_handler(handler, variant, object);
    call_sprite_update_sprite_dispatchVariantUpdate_8116B9C(object_after_handler);
}

/* sprite_dispatchVariantUpdate_8116B9C: r5 = object -> r2 r3 r5 r10 r11 (from sprite_update) */
Next sprite_dispatchVariantUpdate_8116B9C(void) {
    dispatch_variant_then_update(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_fallingObjectStepDown_8116BC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_addCoordinates has no typed C interface yet */
static inline void call_sprite_addCoordinates_sprite_fallingObjectStepDown_8116BC0(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_addCoordinates);
}

typedef struct { u32 r0, r1; } call_sprite_getCoordinates_result_sprite_fallingObjectStepDown_8116BC0;
/* register form: generated wrapper: sprite_getCoordinates has no typed C interface yet */
static inline call_sprite_getCoordinates_result_sprite_fallingObjectStepDown_8116BC0 call_sprite_getCoordinates_sprite_fallingObjectStepDown_8116BC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getCoordinates);
    return (call_sprite_getCoordinates_result_sprite_fallingObjectStepDown_8116BC0){ R0, R1 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setCoordinates_result_sprite_fallingObjectStepDown_8116BC0;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_sprite_fallingObjectStepDown_8116BC0 call_sprite_setCoordinates_sprite_fallingObjectStepDown_8116BC0(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_sprite_fallingObjectStepDown_8116BC0){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Falling object: each step it moves 8 units down. Once its Y reaches the
 * landing row for its fall index (a halfword table at byte_8116BEC), it snaps
 * onto that row and moves to the landed state. */
#define FALL_INDEX_OFFSET 4   /* byte: index into the landing-row table */
#define FALL_STATE_OFFSET 9   /* byte: object state */
#define FALL_STATE_LANDED 4

static void sprite_fallingObjectStepDown(u32 sprite) {
    call_sprite_addCoordinates_sprite_fallingObjectStepDown_8116BC0(0, 8, sprite);

    call_sprite_getCoordinates_result_sprite_fallingObjectStepDown_8116BC0 pos = call_sprite_getCoordinates_sprite_fallingObjectStepDown_8116BC0(sprite);

    /* Landing row for this fall index (halfword table, signed compare). */
    u32 index = LD8(sprite + FALL_INDEX_OFFSET);
    s32 landing_y = (s32)LD16(A_byte_8116BEC + index * 2);

    /* Not down far enough yet: keep falling. */
    if (landing_y > (s32)pos.r1)
        return;

    /* Reached the landing row: snap onto it and mark the object landed. */
    call_sprite_setCoordinates_sprite_fallingObjectStepDown_8116BC0(pos.r0, (u32)landing_y, sprite);
    ST8(sprite + FALL_STATE_OFFSET, FALL_STATE_LANDED);
}

Next sprite_fallingObjectStepDown_8116BC0(void) {
    sprite_fallingObjectStepDown(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_sprOutWindTick_8116BFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 object; } call_record_adjustNthSubRecordFieldC_8116C40_result;
/* register form: generated wrapper: record_adjustNthSubRecordFieldC_8116C40 has no typed C interface yet */
static inline call_record_adjustNthSubRecordFieldC_8116C40_result call_record_adjustNthSubRecordFieldC_8116C40(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(record_adjustNthSubRecordFieldC_8116C40);
    return (call_record_adjustNthSubRecordFieldC_8116C40_result){ R5 };
}

typedef struct { u32 object; } call_sprite_tickMatchPaletteAnim_8116C78_result;
/* register form: generated wrapper: sprite_tickMatchPaletteAnim_8116C78 has no typed C interface yet */
static inline call_sprite_tickMatchPaletteAnim_8116C78_result call_sprite_tickMatchPaletteAnim_8116C78(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sprite_tickMatchPaletteAnim_8116C78);
    return (call_sprite_tickMatchPaletteAnim_8116C78_result){ R5 };
}

enum {
    WIND_STATE_EXPIRED = 8 /* wind state byte once the wind-out has fully run */
};

/* Advance the sprite-out wind effect of a battle object by one tick:
 * nudge the wind sub-record, then step the palette animation. Once the wind
 * has expired, queue the object for destruction.
 * Returns the object's address as the two steps leave it, and passes the wind
 * state's address back through windStateAddrOut. */
static u32 battleObject_sprOutWindTick(BattleObject *obj, const u8 *windState, u32 *windStateAddrOut) {
    u32 windStateAddr = (u32)(uintptr_t)windState;
    u32 objectAddr = (u32)(uintptr_t)obj;

    objectAddr = call_record_adjustNthSubRecordFieldC_8116C40(objectAddr, windStateAddr).object;
    objectAddr = call_sprite_tickMatchPaletteAnim_8116C78(objectAddr, windStateAddr).object;

    if (*windState == WIND_STATE_EXPIRED) {
        obj = (BattleObject *)(uintptr_t)objectAddr;
        obj->CurAction = CUR_STATE_DESTROY;
    }

    *windStateAddrOut = windStateAddr;
    return objectAddr;
}

/* battleObject_sprOutWindTick_8116BFC(r5 = object, r7 = windState) -> r5, r7 */
Next battleObject_sprOutWindTick_8116BFC(void) {
    u32 windStateAddr;
    R5 = battleObject_sprOutWindTick(G(BattleObject, R5), G(u8, R7), &windStateAddr);
    R7 = windStateAddr;
    RETURN_TO_CALLER();
}

/* ── sprite_scrollStepAndCullOffscreen_8116C14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_add_coordinates(u32 dx, u32 dy, u32 obj);
/* generated wrapper: sprite_addCoordinates calls its typed function sprite_add_coordinates directly (C values, no guest registers) */
static inline void call_sprite_addCoordinates_sprite_scrollStepAndCullOffscreen_8116C14(u32 dx, u32 dy, u32 obj) {
    sprite_add_coordinates(dx, dy, obj);
}

typedef struct { u32 r0, r1, r3; } call_sprite_getCoordinates_result_sprite_scrollStepAndCullOffscreen_8116C14;
/* register form: generated wrapper: sprite_getCoordinates has no typed C interface yet */
static inline call_sprite_getCoordinates_result_sprite_scrollStepAndCullOffscreen_8116C14 call_sprite_getCoordinates_sprite_scrollStepAndCullOffscreen_8116C14(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getCoordinates);
    return (call_sprite_getCoordinates_result_sprite_scrollStepAndCullOffscreen_8116C14){ R0, R1, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sprite_scrollStepAndCullOffscreen_8116C14;
/* register form: generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A has no typed C interface yet */
static inline call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sprite_scrollStepAndCullOffscreen_8116C14 call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sprite_scrollStepAndCullOffscreen_8116C14(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearScaleCounterAndMakeUnscalable_804668A);
    return (call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sprite_scrollStepAndCullOffscreen_8116C14){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Scroll the sprite by its per-frame X step (stored as a signed 16-bit value
 * at +0x10 of the sprite record, shifted left 3), then check its resulting
 * X coordinate. If it has moved past the left edge (negative), clear its
 * scale counter and make it unscalable. Returns the sprite handle, which
 * the clear call may change. */
#define SPRITE_STEP_X_OFFSET 0x10

static u32 sprite_scrollStepAndCullOffscreen(u32 spriteRecord, u32 sprite) {
    s32 stepX = (s32)LDS16(spriteRecord + SPRITE_STEP_X_OFFSET) * 8;

    call_sprite_addCoordinates_sprite_scrollStepAndCullOffscreen_8116C14((u32)stepX, 0, sprite);

    call_sprite_getCoordinates_result_sprite_scrollStepAndCullOffscreen_8116C14 pos = call_sprite_getCoordinates_sprite_scrollStepAndCullOffscreen_8116C14(sprite);
    if ((s32)pos.r0 >= 0)
        return sprite;

    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sprite_scrollStepAndCullOffscreen_8116C14 cleared =
        call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sprite_scrollStepAndCullOffscreen_8116C14(sprite);
    return cleared.r5;
}

/* sprite_scrollStepAndCullOffscreen_8116C14: r5 = sprite, r7 = sprite record -> r5 */
Next sprite_scrollStepAndCullOffscreen_8116C14(void) {
    R5 = sprite_scrollStepAndCullOffscreen(R7, R5);
    RETURN_TO_CALLER();
}

/* ── record_adjustNthSubRecordFieldC_8116C40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_getNthSubRecordPtr(u32 record);
/* generated wrapper: record_getNthSubRecordPtr_8116CD4 calls its typed function record_getNthSubRecordPtr directly (C values, no guest registers) */
static inline u32 call_record_getNthSubRecordPtr_8116CD4(u32 record) {
    return record_getNthSubRecordPtr(record);
}

/* Steps a sub-record's field at +0xC by 2 toward a bound, once per call.
 * If both records have the same byte at +4, the field rises toward 30 and
 * is clamped at 30. Otherwise it falls toward 22 and is clamped at 22.
 * Returns record_a unchanged (the original preserves r5). */
static u32 adjust_sub_record_field_c(u32 record_a, u32 record_b) {
    u32 sub = call_record_getNthSubRecordPtr_8116CD4(record_a);
    s32 limit;
    s32 step;
    bool rising;

    if (LD8(record_b + 4) == LD8(record_a + 4)) {
        limit = 0x1E;
        step = 2;
        rising = true;
    } else {
        limit = 0x16;
        step = -2;
        rising = false;
    }

    /* Signed arithmetic: the original compares the sum with signed conditions. */
    s32 next = (s32)LD16(sub + 0xC) + step;

    s32 value;
    if (rising)
        value = (next >= limit) ? limit : next;   /* clamp at the upper bound */
    else
        value = (next <= limit) ? limit : next;   /* clamp at the lower bound */

    ST16(sub + 0xC, (u16)value);
    return record_a;
}

/* sub_xxxxxxx(r5 = record_a, r7 = record_b): no results beyond r5, which is passed through. */
Next record_adjustNthSubRecordFieldC_8116C40(void) {
    R5 = adjust_sub_record_field_c(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sprite_tickMatchPaletteAnim_8116C78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sub_8116C78;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sub_8116C78 call_sprite_setSubEntryPaletteBank_800304A_sub_8116C78(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sub_8116C78){ R2 };
}

typedef struct { u32 r3; } call_sprite_setPalette_result;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result call_sprite_setPalette_sub_8116C78(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result){ R3 };
}

/* Advance a battle sprite's sub-palette animation state and apply the result.
 *
 * sprite_ptr (r5): the sprite's state block.  Byte 0 bit 6 is a "match"
 * flag, byte 4 is the alliance ID, byte 0xC is the current frame index,
 * byte 0xD is a per-frame countdown timer.
 * related_ptr (r7): a second object whose byte 4 is compared against
 * the sprite's alliance to decide whether the sprite participates in the
 * match animation.
 *
 * If the alliances match we switch to an animated palette-bank pair and
 * tick the timer from a small two-entry table (byte_8116CCC).  If the
 * timer reaches zero we load the next entry's frame/timer pair.  Either
 * way the (possibly default) bank and palette are handed to the sprite
 * helpers, and bit 6 of byte 0 is cleared. */
static void sub_8116C78_impl(u32 sprite_ptr, u32 related_ptr) {
    u32 bank = 0xD;
    u32 palette = 1;
    bool animate = false;

    if (LD8(related_ptr + 4) == LD8(sprite_ptr + 4)) {
        bank = 0xC;
        palette = 0;
        animate = true;
    }

    /* Clear the match flag (bit 6) in the sprite's control byte. */
    ST8(sprite_ptr, LD8(sprite_ptr) & ~0x40);

    if (animate) {
        u32 tbl = A_byte_8116CCC;
        u32 off = LD8(sprite_ptr + 0xC) << 2;
        bank = LD8(tbl + off);
        palette = LD8(tbl + off + 1);

        /* Decrement the frame timer (32-bit wrap mirrors the original SUBS). */
        u32 timer = LD8(sprite_ptr + 0xD);
        u32 new_timer = timer - 1;
        ST8(sprite_ptr + 0xD, new_timer);

        /* On underflow (timer was 0) load the next frame/timer pair. */
        if ((s32)new_timer < 0) {
            ST8(sprite_ptr + 0xC, LD8(tbl + off + 2));
            ST8(sprite_ptr + 0xD, LD8(tbl + off + 3));
        }
    }

    call_sprite_setSubEntryPaletteBank_800304A_sub_8116C78(bank, sprite_ptr);
    call_sprite_setPalette_sub_8116C78(palette, sprite_ptr);
}

Next sprite_tickMatchPaletteAnim_8116C78(void) {
    sub_8116C78_impl(R5, R7);
    RETURN_TO_CALLER();
}

/* ── record_getNthSubRecordPtr_8116CD4 ── */
/* Return the address of the Nth sub-record of a record. The sub-record index is
 * the high nibble of the header byte at +2, scaled to a 16-byte stride (the
 * original's lsr #4 then lsl #4 is the same as masking with 0xF0). */
u32 record_getNthSubRecordPtr(u32 record) {
    u32 header = LD8(record + 2);
    u32 subRecordOffset = header & 0xF0;
    return record + subRecordOffset;
}

/* record_getNthSubRecordPtr_8116CD4(r5 = record) -> r0 = sub-record pointer */
Next record_getNthSubRecordPtr_8116CD4(void) {
    R0 = record_getNthSubRecordPtr(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchBehaviorStep_8116CE0 ── */
#define oBattleObject_BehaviorStep 8

/* register form: dispatch the battle object's behavior handler via the 3-entry jump table at
 * off_8116CF4. The table entries already have the Thumb bit set (+1). R1 carries the step
 * byte through to the handler unchanged; R0 is the loaded handler address; all other
 * registers (R2..R12, SP, LR apart from the call return) pass through. */
static void dispatch_behavior_step(u32 object_ptr) {
    u32 step_byte = LD8(object_ptr + oBattleObject_BehaviorStep);
    R1 = step_byte;
    R0 = LD32(A_off_8116CF4 + step_byte);
    GUEST_CALL_ADDR(R0);
}

/* battleObject_dispatchBehaviorStep_8116CE0(r5 = battle object pointer; r2 r3 r5 r10 r11 output, rest pass through) */
Next battleObject_dispatchBehaviorStep_8116CE0(void) {
    dispatch_behavior_step(R5);
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteType23_8116D00 ── */
/* Object offsets for the battle sprite record pointed to by R5 */
#define oBattleSprite_Type       0x00   /* class/type ID byte */
#define oBattleSprite_Animation  0x04   /* animation index */
#define oBattleSprite_Variant    0x05   /* if non-zero, use alternate coordinates */
#define oBattleSprite_State      0x08   /* current behavior step */
#define oBattleSprite_SubState   0x09   /* y-offset sub-state */
#define oBattleSprite_AnIM1      0x0C   /* animation ID primary slot */
#define oBattleSprite_AnIM2      0x0D   /* animation ID secondary slot */

/* register form: calls initGuiSprite_8002770 outside this file, which has no typed C interface yet */
static void call_initGuiSprite_sub_8116D00(u32 sprite_id, u32 gui_arg) {
    R0 = sprite_id;
    R1 = gui_arg;
    GUEST_CALL(initGuiSprite_8002770);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_sprite_setAnimation_sub_8116D00(u8 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_sprite_loadAnimationData_sub_8116D00(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void call_sprite_noShadow_sub_8116D00(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setSubEntryPaletteBank_800304A outside this file, which has no typed C interface yet */
static void call_sprite_setSubEntryPaletteBank_sub_8116D00(u32 bank) {
    R0 = bank;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void call_sprite_setPalette_sub_8116D00(u32 pal) {
    R0 = pal;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void call_sprite_setPriority_sub_8116D00(u32 priority) {
    R0 = priority;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void call_slotList_storeHalfwordAndClearField(u32 slot) {
    R0 = slot;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void call_sprite_setSubRecordFieldA_sub_8116D00(u32 value) {
    R0 = value;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: calls sprite_setCoordinates outside this file, which has no typed C interface yet */
static void call_sprite_setCoordinates_sub_8116D00(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(sprite_setCoordinates);
}

/* register form: calls battle_objectRunBehaviorStep_8116D6C outside this file, which has no typed C interface yet */
static void call_battle_objectRunBehaviorStep(u32 sub_offset) {
    R2 = sub_offset;
    GUEST_CALL(battle_objectRunBehaviorStep_8116D6C);
}

/* Initialize a battle sprite object (type 0x23) with its animation, palette, and
 * slot settings, then immediately advance to the next behavior step.
 * gui_arg: second argument to initGuiSprite (passed through from R1).
 * obj: guest pointer to the battle sprite record (R5). */
static void init_battle_sprite_and_run_step(u32 gui_arg, u32 obj) {
    /* Write the sprite class/type ID */
    ST8(obj + oBattleSprite_Type, 0x23);

    /* Initialize GUI sprite slot 2, passing the caller's R1 context */
    call_initGuiSprite_sub_8116D00(2, gui_arg);

    /* Copy animation ID from offset 4 into the two animation slots at +0xC and +0xD */
    u8 anim_id = LD8(obj + oBattleSprite_Animation);
    ST8(obj + oBattleSprite_AnIM1, anim_id);
    ST8(obj + oBattleSprite_AnIM2, anim_id);

    /* Configure sprite rendering: animation, data load, no shadow */
    call_sprite_setAnimation_sub_8116D00(anim_id);
    call_sprite_loadAnimationData_sub_8116D00();
    call_sprite_noShadow_sub_8116D00();

    /* Palette and priority setup */
    call_sprite_setSubEntryPaletteBank_sub_8116D00(0xC);
    call_sprite_setPalette_sub_8116D00(0);
    call_sprite_setPriority_sub_8116D00(0);

    /* Reserve an OAM/sprite slot and initialize sub-record field */
    call_slotList_storeHalfwordAndClearField(0x38B);
    call_sprite_setSubRecordFieldA_sub_8116D00(0);

    /* Set behavior state to step 4 (active) */
    ST8(obj + oBattleSprite_State, 4);

    /* Choose coordinates based on variant flag at offset 5 */
    u32 x_coord;
    u32 y_offset;
    if (LD8(obj + oBattleSprite_Variant) != 0) {
        x_coord = 0xAA;
        y_offset = 4;
    } else {
        x_coord = 0x11A;
        y_offset = 0;
    }
    ST8(obj + oBattleSprite_SubState, y_offset);

    /* Position the sprite on screen */
    call_sprite_setCoordinates_sub_8116D00(x_coord, 0x97);

    /* Tail-advance: run the next behavior step (sets r0-r3, flags, possibly r5) */
    call_battle_objectRunBehaviorStep(y_offset);
}

/* battle_initSpriteType23_8116D00(r5 = battle sprite ptr, r1 = gui arg) */
Next battle_initSpriteType23_8116D00(void) {
    init_battle_sprite_and_run_step(R1, R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectRunBehaviorStep_8116D6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_battle_objectRunBehaviorStep_8116D6C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_objectRunBehaviorStep_8116D6C call_sprite_update_battle_objectRunBehaviorStep_8116D6C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_objectRunBehaviorStep_8116D6C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Behavior handler table, indexed by the object's behavior byte at offset 9.
 * Each entry is a Thumb code address. */

/* register form: the handler may change r5, and the sprite update must see the value it leaves.
 * Returns the r5 left by the handler; the typed caller passes it on. */
static u32 run_behavior_handler(u32 handler_address) {
    GUEST_CALL_ADDR(handler_address);
    return R5;
}

/* Runs the object's behavior handler, then updates its sprite. */
static void battle_run_behavior_step(u32 object) {
    u32 behavior_index = LD8(object + 9);
    u32 handler_address = LD32(A_off_8116D84 + behavior_index);
    u32 object_after_handler = run_behavior_handler(handler_address);
    call_sprite_update_battle_objectRunBehaviorStep_8116D6C(object_after_handler);
}

/* battle_objectRunBehaviorStep_8116D6C(r5 = object). Outputs come from the callees. */
Next battle_objectRunBehaviorStep_8116D6C(void) {
    battle_run_behavior_step(R5);
    RETURN_TO_CALLER();
}

/* ── battle_moveSpriteLeftUntilX170_8116D90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_addCoordinates has no typed C interface yet */
static inline void call_sprite_addCoordinates(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_addCoordinates);
}

typedef struct { u32 r0, r1, r3; } call_sprite_getCoordinates_result_battle_moveSpriteLeftUntilX170_8116D90;
/* register form: generated wrapper: sprite_getCoordinates has no typed C interface yet */
static inline call_sprite_getCoordinates_result_battle_moveSpriteLeftUntilX170_8116D90 call_sprite_getCoordinates_battle_moveSpriteLeftUntilX170_8116D90(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getCoordinates);
    return (call_sprite_getCoordinates_result_battle_moveSpriteLeftUntilX170_8116D90){ R0, R1, R3 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setCoordinates_result_battle_moveSpriteLeftUntilX170_8116D90;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_battle_moveSpriteLeftUntilX170_8116D90 call_sprite_setCoordinates_battle_moveSpriteLeftUntilX170_8116D90(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_battle_moveSpriteLeftUntilX170_8116D90){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_moveSpriteLeftUntilX170_8116D90 at 0x08116D90.
 * Moves the sprite 16 px left. Once its X is at or left of 170 (0xAA),
 * it snaps X to 170 and sets the byte at +9 to 4. */

#define MOVE_STEP_LEFT   0xFFFFFFF0u  /* -16 */
#define MOVE_STOP_X      0xAA         /* 170 */
#define STATE_AFTER_STOP 4

static void move_sprite_left_until_x170(u32 sprite) {
    call_sprite_addCoordinates(MOVE_STEP_LEFT, 0, sprite);

    call_sprite_getCoordinates_result_battle_moveSpriteLeftUntilX170_8116D90 pos = call_sprite_getCoordinates_battle_moveSpriteLeftUntilX170_8116D90(sprite);

    /* Signed compare, as the original's bgt: stop once X is past the limit. */
    if ((s32)pos.r0 > MOVE_STOP_X)
        return;

    call_sprite_setCoordinates_battle_moveSpriteLeftUntilX170_8116D90(MOVE_STOP_X, pos.r1, sprite);
    ST8(sprite + 9, STATE_AFTER_STOP);
}

/* Adapter: r5 = sprite. No results or flags. */
Next battle_moveSpriteLeftUntilX170_8116D90(void) {
    move_sprite_left_until_x170(R5);
    RETURN_TO_CALLER();
}

/* ── petMenu_updateSpriteVisibility_8116DB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_petMenu_updateSpriteVisibility_8116DB4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_petMenu_updateSpriteVisibility_8116DB4;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_petMenu_updateSpriteVisibility_8116DB4 call_sprite_loadAnimationData_petMenu_updateSpriteVisibility_8116DB4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_petMenu_updateSpriteVisibility_8116DB4){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_petMenu_updateSpriteVisibility_8116DB4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r1, r2, r3, r4, r5; } call_sprite_update_result_petMenu_updateSpriteVisibility_8116DB4;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_petMenu_updateSpriteVisibility_8116DB4 call_sprite_update_petMenu_updateSpriteVisibility_8116DB4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_petMenu_updateSpriteVisibility_8116DB4){ R1, R2, R3, R4, R5 };
}

/* Pet menu sprite: visible only while the pet menu state byte is 8.
 * Each state change resets the sprite's animation. Returns the sprite
 * pointer, which the callees may update (r5). */
static u32 petMenu_updateSpriteVisibility(u32 sprite) {
    u8 visible = 0;
    if (LD8(A_ePETMenuData + (A_byte_200DF24 - 0x200DF20)) == 8)
        visible = 1;

    ST8(sprite + 0xC, visible);
    if (visible != LD8(sprite + 0xD)) {
        ST8(sprite + 0xD, visible);
        call_sprite_setAnimation_petMenu_updateSpriteVisibility_8116DB4(visible, sprite);
        sprite = call_sprite_loadAnimationData_petMenu_updateSpriteVisibility_8116DB4(sprite).r5;
        call_sprite_noShadow_petMenu_updateSpriteVisibility_8116DB4(sprite);
    }

    sprite = call_sprite_update_petMenu_updateSpriteVisibility_8116DB4(sprite).r5;

    /* Menu state 8 also marks the sprite with 8 at offset 9. */
    if (LD8(A_ePETMenuData) == 8)
        ST8(sprite + 9, 8);
    return sprite;
}

/* petMenu_updateSpriteVisibility_8116DB4: r5 -> r5 */
Next petMenu_updateSpriteVisibility_8116DB4(void) {
    R5 = petMenu_updateSpriteVisibility(R5);
    RETURN_TO_CALLER();
}

/* ── battle_stepForwardAnimWait_8116DEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_add_coordinates(u32 dx, u32 dy, u32 obj);
/* generated wrapper: sprite_addCoordinates calls its typed function sprite_add_coordinates directly (C values, no guest registers) */
static inline u32 call_sprite_addCoordinates_battle_stepForwardAnimWait_8116DEC(u32 dx, u32 dy, u32 obj) {
    return sprite_add_coordinates(dx, dy, obj);
}

/* Pose of the step-forward animation, passed to sprite_addCoordinates. */
enum { STEP_FORWARD_POSE = 0x16 };

/* Sprite X coordinate at which the step-forward animation is finished. */
enum { STEP_FORWARD_END_X = 0x11A };

/* Object state once the step-forward animation has finished. */
enum { STATE_STEP_FORWARD_DONE = 8 };

/* Step the object forward (pose STEP_FORWARD_POSE, X offset 0, Y offset 0).
 * Once the returned X reaches STEP_FORWARD_END_X, mark the object finished.
 * Returns the object, which the call leaves unchanged. */
static BattleObject *battle_stepForwardAnimWait(BattleObject *sprite) {
    u32 newX = call_sprite_addCoordinates_battle_stepForwardAnimWait_8116DEC(STEP_FORWARD_POSE, 0, (u32)sprite);
    if ((s32)newX < STEP_FORWARD_END_X)
        return sprite;
    sprite->CurState = STATE_STEP_FORWARD_DONE;
    return sprite;
}

/* battle_stepForwardAnimWait_8116DEC: the sprite object comes in and is returned unchanged. */
Next battle_stepForwardAnimWait_8116DEC(void) {
    R5 = (u32)battle_stepForwardAnimWait(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleAndMakeUnscalable_8116E08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_8116E08;
/* register form: generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A has no typed C interface yet */
static inline call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_8116E08 call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8116E08(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearScaleCounterAndMakeUnscalable_804668A);
    return (call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_8116E08){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tail-forwards to sprite_clearScaleCounterAndMakeUnscalable_804668A with r5 as its argument.
 * The callee leaves r2, r3 and r5 as its own results, so nothing is copied back here. */
static void forward_clear_scale_unscalable(u32 sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8116E08(sprite);
}

/* sprite_clearScaleAndMakeUnscalable_8116E08(r5 = sprite) -> r2 r3 r5 as left by the callee */
Next sprite_clearScaleAndMakeUnscalable_8116E08(void) {
    forward_clear_scale_unscalable(R5);
    RETURN_TO_CALLER();
}

/* ── stateDispatcher_3states_8116E10 ── */
/* stateDispatcher_3states_8116E10: state dispatcher for the object in R5.
 *
 * Reads the word offset of the current state from [R5+8] and tail-calls the
 * matching handler out of the table at off_8116E24:
 *   offset 0 -> battle_objectInit_8116E30, 4 -> battle_objectUpdateByKind_8116F34, 8 -> battleObject_stateMakeSpriteUnscalable_8116FD4.
 *
 * The original does this with `mov lr, pc; bx r0` followed by `pop {pc}`,
 * so the handler returns straight to this function's caller: it is a tail
 * call. The handler is entered with R0 = its own table entry (as the
 * original leaves the loaded target address in R0) and R1 = the table
 * offset; every other register passes through untouched, and the handler's
 * results (registers and flags) become this function's results.
 */
Next stateDispatcher_3states_8116E10(void) {
    u32 sel = LD8(R5 + 8);                      /* word offset into the handler table */
    u32 handler = LD32(A_off_8116E24 + sel);    /* Thumb address of the state handler */

    R1 = sel;
    R0 = handler;

    switch (sel) {
    case 0:
        GUEST_CALL(battle_objectInit_8116E30);
        break;
    case 4:
        GUEST_CALL(battle_objectUpdateByKind_8116F34);
        break;
    case 8:
        GUEST_CALL(battleObject_stateMakeSpriteUnscalable_8116FD4);
        break;
    }

    RETURN_TO_CALLER();
}

/* ── battle_objectInit_8116E30 ── */
/* Struct/object layout offsets for battle objects (from disassembly) */
#define oBattleObject_kind       0   /* kind byte stored here */
#define oBattleObject_flag       4   /* flag byte at offset 4 */
#define oBattleObject_team       5   /* team index at offset 5 */
#define oBattleObject_state      8   /* state byte at offset 8 */

/* Sprite kind values chosen by [obj+4] */
#define SPRITE_KIND_BASE         0x23
#define SPRITE_KIND_ALT          0xa3

/* initGuiSprite_8002770 sub-kind */
#define INITGUI_SUBKIND          6

/* Ready state stored at [obj+8] before per-kind update */
#define BATTLE_OBJ_STATE_READY   4

/* Guest addresses of the data tables referenced by the original code.
 * The original loads these addresses from off_* tables in guest memory, then
 * dereferences them; we mirror that exactly via LD8/LD32. */
#define A_off_8116F0C            0x08116F0Cu
#define A_off_8116EB8            0x08116EB8u
#define A_off_8116EC8            0x08116EC8u
#define A_off_8116EEC            0x08116EECu
#define A_off_8116EFC            0x08116EFCu
#define A_byte_8116F18           0x08116F18u
#define A_byte_8116F1D           0x08116F1Du
#define A_byte_8116F23           0x08116F23u
#define A_off_8116ED4            0x08116ED4u
#define A_byte_8116F28           0x08116F28u
#define A_byte_8116F2D           0x08116F2Du

/* ---- Register-form helpers (call game functions outside this file) ---- */

/* register form: calls initGuiSprite_8002770 outside this file, which has no typed C interface yet */
static void call_initGuiSprite(u32 kind, u32 workspace) {
    R0 = kind;
    R1 = workspace;
    GUEST_CALL(initGuiSprite_8002770);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_sprite_setAnimation(u8 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_sprite_loadAnimationData(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void call_sprite_noShadow(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void call_sprite_setPalette(u32 palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void call_sprite_setPriority(u32 priority) {
    R0 = priority;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void call_slotList_storeHalfwordAndClearField_sub_8116E30(u32 value) {
    R0 = value;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: calls sprite_setSubEntryPaletteBank_800304A outside this file, which has no typed C interface yet */
static void call_sprite_setSubEntryPaletteBank(u32 bank) {
    R0 = bank;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
}

/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void call_sprite_setSubRecordFieldA(u32 value) {
    R0 = value;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: calls battle_objectUpdateByKind_8116F34 outside this file, which has no typed C interface yet */
static void call_battle_objectUpdateByKind(void) {
    GUEST_CALL(battle_objectUpdateByKind_8116F34);
}

/* ---- Typed implementation ---- */

/* Load a u32 from the team-indexed pointer table at `table_addr` in guest memory. */
static u32 load_team_ptr(u32 table_addr, u32 team) {
    return LD32(table_addr + (team << 2));
}

/* Initialize a battle object: pick sprite kind from [obj+4], set up the GUI sprite using the
 * team-indexed workspace at [obj+5], apply per-team/per-object sprite parameters, mark the
 * object ready (state = 4), then run the per-kind update. */
static void battle_object_setup_and_update(u32 obj) {
    u8 flag   = LD8(obj + oBattleObject_flag);
    u8 team   = LD8(obj + oBattleObject_team);

    /* Choose sprite kind: 0x23 normally, 0xa3 when the flag byte is non-zero. */
    u8 kind = (flag != 0) ? SPRITE_KIND_ALT : SPRITE_KIND_BASE;
    ST8(obj + oBattleObject_kind, kind);

    /* Initialize the GUI sprite in the workspace selected by the team. */
    u32 workspace = load_team_ptr(A_off_8116F0C, team);
    call_initGuiSprite(INITGUI_SUBKIND, workspace);

    /* Animation, animation data load, no shadow, palette - all indexed by flag. */
    call_sprite_setAnimation(LD8(A_byte_8116F18 + flag));
    call_sprite_loadAnimationData();
    call_sprite_noShadow();
    call_sprite_setPalette(LD8(A_byte_8116F1D + flag));

    /* Sprite priority: priority table chosen by team, byte by flag. */
    {
        u32 prio_table = load_team_ptr(A_off_8116EB8, team);
        call_sprite_setPriority(LD8(prio_table + flag));
    }

    /* Slot-list store: u32 table chosen by team, entry by flag (each entry is a u32). */
    {
        u32 slot_table = load_team_ptr(A_off_8116EC8, team);
        call_slotList_storeHalfwordAndClearField_sub_8116E30(LD32(slot_table + (flag << 2)));
    }

    /* Sub-entry palette bank: byte table chosen by team, entry by flag. */
    {
        u32 pal_table = load_team_ptr(A_off_8116EEC, team);
        call_sprite_setSubEntryPaletteBank(LD8(pal_table + flag));
    }

    /* Sub-record field A: byte table chosen by team, entry by flag. */
    {
        u32 subf_table = load_team_ptr(A_off_8116EFC, team);
        call_sprite_setSubRecordFieldA(LD8(subf_table + flag));
    }

    /* Mark the object ready and dispatch to its per-kind update. */
    ST8(obj + oBattleObject_state, BATTLE_OBJ_STATE_READY);
    call_battle_objectUpdateByKind();
}

/* ---- Thin adapter ---- */

/* battle_objectInit_8116E30(r5 = battle object) -> r0..r12, lr clobbered by callees (per disasm contract) */
Next battle_objectInit_8116E30(void) {
    battle_object_setup_and_update(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateByKind_8116F34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_battle_objectUpdateByKind_8116F34;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_objectUpdateByKind_8116F34 call_sprite_update_battle_objectUpdateByKind_8116F34(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_objectUpdateByKind_8116F34){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_objectUpdateByKind_8116F34: 08116F34-08116F60 THUMB, bn6f asm32.s:18741
 *
 * Runs the update routine for this object's kind (the byte at +4 indexes a
 * six-entry table of code addresses), then runs the generic sprite update on
 * the object. Results (r2, r3, r5) are those left by sprite_update; r10 and
 * r11 are untouched.
 *
 *   inputs:  r5 (object pointer), lr
 *   outputs: r2 r3 r5 r10 r11
 *   clobbers: nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr
 *   preserved: -
 */

/* Calls the kind-specific routine at code address 'handler' (Thumb address). */
static void call_kind_handler(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Assumes the handler leaves r5 holding the object, as the original's
 * sprite_update call expects; the parameter below is that object. */
static void update_object_by_kind(u32 object) {
    u32 kind = LD8(object + 4);                         /* byte at +4 selects the routine */
    u32 handler = LD32(A_jt_8116F4C + (kind << 2));     /* table of 32-bit entries */

    call_kind_handler(handler);
    call_sprite_update_battle_objectUpdateByKind_8116F34(object);                         /* leaves r2 r3 r5 as sprite_update does */
}

Next battle_objectUpdateByKind_8116F34(void) {
    update_object_by_kind(R5);
    RETURN_TO_CALLER();
}

/* ── object_refreshSpriteAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_refreshSpriteAnim(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_refreshSpriteAnim;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_refreshSpriteAnim call_sprite_loadAnimationData_object_refreshSpriteAnim(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_refreshSpriteAnim){ R2, R4, R5 };
}

typedef struct { u32 r1, r3; } call_sprite_noShadow_result_object_refreshSpriteAnim;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_object_refreshSpriteAnim call_sprite_noShadow_object_refreshSpriteAnim(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_object_refreshSpriteAnim){ R1, R3 };
}

void set_palette_unless_fields_equal(u32 sprite);
/* generated wrapper: sprite_setPaletteUnlessFieldsEqual_81170AC calls its typed function set_palette_unless_fields_equal directly (C values, no guest registers) */
static inline void call_sprite_setPaletteUnlessFieldsEqual_81170AC(u32 sprite) {
    set_palette_unless_fields_equal(sprite);
}

/* object_refreshSpriteAnim (0x08116F60): refresh the sprite animation state of an
 * object. Sets the animation mode from the object's 16-bit field at +0xE, reloads
 * the animation data and shadow state, then applies the palette unless the object
 * is in mode 3 or its byte at +5 is nonzero. Returns the object pointer, which is
 * the only value the caller relies on afterwards. */
static u32 refresh_sprite_anim(u32 object) {
    /* Animation mode is 1 when the 16-bit field at +0xE is zero, else 0. */
    u32 anim_mode = (LD16(object + 0xE) == 0) ? 1 : 0;
    call_sprite_setAnimation_object_refreshSpriteAnim(anim_mode, object);

    /* loadAnimationData reports r5 back; keep using the returned pointer. */
    object = call_sprite_loadAnimationData_object_refreshSpriteAnim(object).r5;
    call_sprite_noShadow_object_refreshSpriteAnim(object);

    /* Skip the palette update for mode-3 objects and for objects whose byte at +5 is set. */
    if (LD8(object + 4) == 3)
        return object;
    if (LD8(object + 5) != 0)
        return object;

    call_sprite_setPaletteUnlessFieldsEqual_81170AC(object);
    return object;
}

/* Thin adapter: r5 = object in, r5 = object out. */
Next object_refreshSpriteAnim(void) {
    R5 = refresh_sprite_anim(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateWithFieldC_8116F8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_palette_unless_fields_equal(u32 sprite);
/* generated wrapper: sprite_setPaletteUnlessFieldsEqual_81170AC calls its typed function set_palette_unless_fields_equal directly (C values, no guest registers) */
static inline void call_sprite_setPaletteUnlessFieldsEqual_81170AC_battle_objectUpdateWithFieldC_8116F8C(u32 sprite) {
    set_palette_unless_fields_equal(sprite);
}

typedef struct { u32 r5; } call_sprite_setRandomMask_81170C0_result;
/* register form: generated wrapper: sprite_setRandomMask_81170C0 has no typed C interface yet */
static inline call_sprite_setRandomMask_81170C0_result call_sprite_setRandomMask_81170C0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setRandomMask_81170C0);
    return (call_sprite_setRandomMask_81170C0_result){ R5 };
}

/* Refresh the object's palette, then run the field-C update on it.
 * Returns the object pointer, which sprite_setRandomMask_81170C0 leaves in r5. */
static u32 update_object_with_field_c(u32 object) {
    call_sprite_setPaletteUnlessFieldsEqual_81170AC_battle_objectUpdateWithFieldC_8116F8C(object);
    u16 field_c = LD16(object + 0xC);
    return call_sprite_setRandomMask_81170C0(field_c, object).r5;
}

/* battle_objectUpdateWithFieldC_8116F8C(r5 = object) -> r5 */
Next battle_objectUpdateWithFieldC_8116F8C(void) {
    R5 = update_object_with_field_c(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_randVisibilityUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_palette_unless_fields_equal(u32 sprite);
/* generated wrapper: sprite_setPaletteUnlessFieldsEqual_81170AC calls its typed function set_palette_unless_fields_equal directly (C values, no guest registers) */
static inline void call_sprite_setPaletteUnlessFieldsEqual_81170AC_sprite_randVisibilityUpdate(u32 sprite) {
    set_palette_unless_fields_equal(sprite);
}

typedef struct { u32 r5; } call_sub_81170C0_result;
/* register form: generated wrapper: sprite_setRandomMask_81170C0 has no typed C interface yet */
static inline call_sub_81170C0_result call_sub_81170C0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setRandomMask_81170C0);
    return (call_sub_81170C0_result){ R5 };
}

typedef struct { u32 r0, r1, r3; } call_sprite_getCoordinates_result;
/* register form: generated wrapper: sprite_getCoordinates has no typed C interface yet */
static inline call_sprite_getCoordinates_result call_sprite_getCoordinates(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getCoordinates);
    return (call_sprite_getCoordinates_result){ R0, R1, R3 };
}

/* sprite_randVisibilityUpdate: 08116F9C-08116FD4 THUMB, bn6f asm32.s:18808
 * Sets the state byte at +0 to 0xA3 while the field at +0xE is nonzero, else 1.
 * Then runs the palette and position helpers. When the submenu is 0x18 or 8 and
 * the sprite's x-position is below 0x38, the state byte is set to 1. Returns the
 * sprite pointer as the helper left it. */
static u32 update_sprite_visibility(u32 sprite) {
    u16 field = LD16(sprite + 0xE);
    ST8(sprite, field != 0 ? 0xA3 : 1);

    call_sprite_setPaletteUnlessFieldsEqual_81170AC_sprite_randVisibilityUpdate(sprite);

    field = LD16(sprite + 0xE);
    sprite = call_sub_81170C0(field, sprite).r5;

    u8 submenu = sSubmenu.idx_00;
    if (submenu == 0x18 || submenu == 8) {
        u32 x = call_sprite_getCoordinates(sprite).r0;
        if ((s32)x < 0x38)
            ST8(sprite, 1);
    }
    return sprite;
}

/* sprite_randVisibilityUpdate(r5 = sprite) -> r5 */
Next sprite_randVisibilityUpdate(void) {
    R5 = update_sprite_visibility(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_positionSubmenuEntries_8116FDC ── */
/* register form: calls getStructFrom2008450 outside this file, which has no typed C interface yet */
static u32 lookupPoolEntry(u32 index) {
    R0 = index;
    GUEST_CALL(getStructFrom2008450);
    if (ZERO_FLAG())
        return 0;               /* Z set: no object registered at this index */
    return R1;                  /* address of the object's struct */
}

/* register form: calls sprite_setCoordinates outside this file, which has no typed C interface yet */
static u32 setSpriteCoordinates(u32 x, u32 y, u32 entry) {
    R0 = x;
    R1 = y;
    R5 = entry;                 /* the callee keeps working on the entry through r5 */
    GUEST_CALL(sprite_setCoordinates);
    return R5;                  /* entry pointer as the callee left it */
}

/* Move the three sprites belonging to the submenu entries starting at pool
 * index firstIndex, and set or clear each entry's "off screen" flag (bit 1
 * of its status byte).
 *
 * The selected entry (firstIndex itself) is drawn at the anchor (baseX,
 * baseY).  Its two neighbours sit 13 pixels left and right of the anchor
 * (byte_8117060 holds one {dx, dy} word pair per slot), but while their
 * halfword at +0xE is zero they crowd towards the anchor instead: 7 pixels
 * over while their counter at +0xC is still below 10, 3 pixels over after
 * that.  Bit 1 stays set unless the anchor is on screen (baseX < 0x38) and
 * the submenu id in sSubmenu is 0x18 or 8.
 *
 * r5 is clobbered by the sprite call but the original restores it on exit,
 * so it is passed in and handed back unchanged. */
static u32 moveSubmenuEntrySprites(u32 baseX, u32 baseY, u32 firstIndex, u32 r5) {
    u32 endIndex = firstIndex + 3;
    u32 slot = 0;

    for (u32 index = firstIndex; (s32)index < (s32)endIndex; index++, slot++) {
        u32 entry = lookupPoolEntry(index);
        if (entry == 0)
            continue;           /* nothing registered at this index */

        u32 xOffset;
        if (index != firstIndex && LD16(entry + 0xE) == 0) {
            /* Side entries huddle towards the selected one while it counts up. */
            xOffset = (LD16(entry + 0xC) < 10) ? 0xFFFFFFF9u : 0xFFFFFFFDu;
        } else {
            xOffset = LD32(A_byte_8117060 + slot * 8);
        }
        u32 yOffset = LD32(A_byte_8117060 + slot * 8 + 4);

        entry = setSpriteCoordinates(baseX + xOffset, baseY + yOffset, entry);

        u32 submenuId = sSubmenu.idx_00;
        u32 status = LD8(entry);
        if ((s32)baseX >= 0x38 || (submenuId != 0x18 && submenuId != 8))
            ST8(entry, status | 2);     /* anchor off screen / wrong menu: hide */
        else
            ST8(entry, status & ~2u);   /* anchor on screen: show */
    }
    return r5;
}

/* sprite_positionSubmenuEntries_8116FDC(r0 = anchor x, r1 = anchor y, r2 = first pool index) -> r3 left
 * by the sprite callee, r5 restored, r4/r6/r7 untouched. */
Next sprite_positionSubmenuEntries_8116FDC(void) {
    R5 = moveSubmenuEntrySprites(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setStructHalfwordPairOnThree_8117084 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_getStructFrom2008450_result_sprite_setStructHalfwordPairOnThree_8117084;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_sprite_setStructHalfwordPairOnThree_8117084 call_getStructFrom2008450_sprite_setStructHalfwordPairOnThree_8117084(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_sprite_setStructHalfwordPairOnThree_8117084){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the typed loop. Early exit (no struct found) returns the callee's
 * r0 and leaves the callee's flags. Normal exit returns the value_b (the
 * original r1) and the operands of the final CMP(index, end) that sets flags.
 *
 * KNOWN GAP: the adapter below sets flags with SET_FLAGS_CMP on both paths.
 * On the early-exit path the original keeps the callee's NZCV instead, and
 * the adapter cannot select between them without a branch, so flags are not
 * exact there. */
typedef struct {
    u32 r0;
    u32 cmp_lhs;
    u32 cmp_rhs;
} SetHalfwordsResult;

/* For each struct index in [first, first + 3), stop if the lookup fails,
 * otherwise write value_a and value_b as halfwords into the struct at +0xC and +0xE. */
static SetHalfwordsResult set_halfwords_on_three(u32 value_a, u32 value_b, u32 first) {
    SetHalfwordsResult res;
    u32 end = first + 3;
    u32 index = first;

    for (;;) {
        call_getStructFrom2008450_result_sprite_setStructHalfwordPairOnThree_8117084 found = call_getStructFrom2008450_sprite_setStructHalfwordPairOnThree_8117084(index);
        if (found.z) {
            /* Lookup failed: return the callee's r0 unchanged. */
            res.r0 = found.r0;
            res.cmp_lhs = 0;
            res.cmp_rhs = 0;
            return res;
        }
        ST16(found.r1 + 0xC, value_a);
        ST16(found.r1 + 0xE, value_b);

        index++;
        if ((s32)index >= (s32)end)
            break;
    }

    /* Ran through all three: r0 holds value_b, flags come from CMP(index, end). */
    res.r0 = value_b;
    res.cmp_lhs = index;
    res.cmp_rhs = end;
    return res;
}

/* sprite_setStructHalfwordPairOnThree_8117084(r0 = value_a, r1 = value_b, r2 = first index) */
Next sprite_setStructHalfwordPairOnThree_8117084(void) {
    SetHalfwordsResult res = set_halfwords_on_three(R0, R1, R2);
    R0 = res.r0;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── sprite_setPaletteUnlessFieldsEqual_81170AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setPalette_result_sprite_setPaletteUnlessFieldsEqual_81170AC;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_sprite_setPaletteUnlessFieldsEqual_81170AC call_sprite_setPalette_sprite_setPaletteUnlessFieldsEqual_81170AC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_sprite_setPaletteUnlessFieldsEqual_81170AC){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_setPaletteUnlessFieldsEqual_81170AC: compares the 16-bit fields at
 * sprite+0xC and sprite+0xE. Palette 1 is used when they differ, palette 0
 * when they match. Then sprite_setPalette is called with that palette and
 * the sprite pointer (r5). */
void set_palette_unless_fields_equal(u32 sprite) {
    u32 palette = 1;
    u16 first_field = LD16(sprite + 0xC);
    u16 second_field = LD16(sprite + 0xE);

    if (first_field == second_field)
        palette = 0;

    call_sprite_setPalette_sprite_setPaletteUnlessFieldsEqual_81170AC(palette, sprite);
}

/* sprite_setPaletteUnlessFieldsEqual_81170AC: no register outputs. */
Next sprite_setPaletteUnlessFieldsEqual_81170AC(void) {
    set_palette_unless_fields_equal(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setRandomMask_81170C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setUnk0x2c_result;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result call_sprite_setUnk0x2c(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_setRandomMask_81170C0:
 *   inputs:  r0 r5 lr
 *   outputs: r5
 *   clobbers: nz c v r0 r1 r2 r3 lr
 *
 * Draws two values from the BIOS PRNG (svc 6) and uses them to punch holes
 * out of a default bitmask (0x7FFFFE00), then hands the resulting mask to
 * sprite_setUnk0x2c (with the sprite object pointer in r5).
 *
 * The two PRNG draws are chained: each svc 6 call takes the incoming r0/r1
 * as (seed, limit) and returns a random value in r0 and the updated state in
 * r1. The original uses the first call's r1 as the second call's r0, sets
 * r1 to 0x0A, then uses r0 and r1 after the second call. Because svc 6
 * reads and writes guest registers directly, the draw is a small
 * register-form helper. */

#define DEFAULT_SPRITE_MASK   0x7FFFFE00u
#define MASK_BIT_FIRST_DRAW   0x80000000u
#define MASK_BIT_SECOND_DRAW  0x10000000u
#define MASK_BIT_SECOND_STATE 0x00040000u

/* One BIOS svc 6 (Random) draw: inputs r0/r1, outputs r0/r1. */
static u32 bios_random(u32 r0_in, u32 r1_in, u32 *r1_out) {
    /* register form: svc 6 is a BIOS service that consumes and returns r0/r1 */
    R0 = r0_in;
    R1 = r1_in;
    swi_call(6);
    u32 result = R0;
    *r1_out = R1;
    return result;
}

/* ARM register-shift LSR (no flags): shift amount is the low byte; a count
 * of 32 or more yields zero. */
static u32 lsr_byte(u32 value, u32 amount) {
    u32 s = amount & 0xFFu;
    return (s >= 32u) ? 0u : (value >> s);
}

/* Punch the mask holes out of DEFAULT_SPRITE_MASK.  The 0x10000000 bit is
 * cleared only if either PRNG draw is non-zero (the branch on the second
 * draw's value, falling through to the first draw's test); when the second
 * draw is zero the shift count is zero, i.e. the whole bit is cleared. */
static u32 build_sprite_mask(u32 first_draw, u32 second_draw, u32 second_state) {
    u32 mask = DEFAULT_SPRITE_MASK;
    mask &= ~lsr_byte(MASK_BIT_FIRST_DRAW, first_draw);
    if (first_draw != 0 || second_draw != 0)
        mask &= ~lsr_byte(MASK_BIT_SECOND_DRAW, second_draw);
    mask &= ~lsr_byte(MASK_BIT_SECOND_STATE, second_state);
    return mask;
}

static void draw_sprite_random_mask(u32 first_seed, u32 object) {
    u32 first_state, second_draw, second_state;
    u32 first_draw = bios_random(first_seed, 0x64, &first_state);
    second_draw = bios_random(first_state, 0x0A, &second_state);
    call_sprite_setUnk0x2c(build_sprite_mask(first_draw, second_draw, second_state), object);
}

Next sprite_setRandomMask_81170C0(void) {
    draw_sprite_random_mask(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchBeastOutAction_8117110 ── */
/* battleObject_dispatchBeastOutAction_8117110 (0x08117110)
 * Calls the beast-out action handler selected by the byte at object+8.
 * The table at A_off_8117124 holds three handler addresses; the selector
 * byte is used directly as the byte offset into it.
 * inputs: r5 = battle object; outputs: whatever the handler leaves in r2 r3 r5 r10 r11 */

#define oBeastOut_ActionOffset 8

/* register form: the handler takes the battle object in r5 and is reached through
 * a code address (mov lr, pc; bx rN), so it cannot be a normal typed call. */
static void call_beast_out_handler(u32 handler, u32 battleObject) {
    R5 = battleObject;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_beast_out_action(u32 battleObject) {
    u32 actionOffset = LD8(battleObject + oBeastOut_ActionOffset);
    u32 handler = LD32(A_off_8117124 + actionOffset);
    call_beast_out_handler(handler, battleObject);
}

Next battleObject_dispatchBeastOutAction_8117110(void) {
    dispatch_beast_out_action(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastOut_8117130 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_battleObject_initBeastOut_8117130;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_battleObject_initBeastOut_8117130 call_initGuiSprite_8002770_battleObject_initBeastOut_8117130(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_battleObject_initBeastOut_8117130){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initBeastOut_8117130(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initBeastOut_8117130;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initBeastOut_8117130 call_sprite_loadAnimationData_battleObject_initBeastOut_8117130(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initBeastOut_8117130){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_battleObject_initBeastOut_8117130;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_battleObject_initBeastOut_8117130 call_sprite_noShadow_battleObject_initBeastOut_8117130(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_battleObject_initBeastOut_8117130){ R1 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initBeastOut_8117130(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_battleObject_initBeastOut_8117130;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_initBeastOut_8117130 call_sprite_setPriority_8002E14_battleObject_initBeastOut_8117130(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_initBeastOut_8117130){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battleObject_initBeastOut_8117130(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initBeastOut_8117130;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initBeastOut_8117130 call_sprite_setSubEntryPaletteBank_800304A_battleObject_initBeastOut_8117130(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initBeastOut_8117130){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battleObject_initBeastOut_8117130(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r2, r3, r5; } call_battleObject_setBeastOutAnim_result;
/* register form: generated wrapper: battleObject_setBeastOutAnim has no typed C interface yet */
static inline call_battleObject_setBeastOutAnim_result call_battleObject_setBeastOutAnim(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_setBeastOutAnim);
    return (call_battleObject_setBeastOutAnim_result){ R2, R3, R5 };
}

/* Initialize a BeastLink overworld sprite: set its visibility state, resolve the
 * template, configure animation/palette/priority/slot bookkeeping, and trigger
 * the beast-out animation. Callers read r2, r3, r5 after the call. */

struct BeastOutResult {
    u32 r2;       /* animation slot index */
    u32 r3;       /* animation sub-frame */
    u32 sprite;   /* possibly updated sprite pointer */
};

static struct BeastOutResult battleObject_initBeastOut(u32 sprite) {
    /* Visibility state code: 0x23 when bit 1 of status byte is set, else 1. */
    u32 vis = (LD8(sprite + 6) & 2) ? 0x23 : 1;
    ST8(sprite, vis);

    /* Resolve the template pointer from the variant-indexed table. */
    u32 tmpl = LD32(A_off_81171AC + (LD8(sprite + 5) << 2));

    /* Allocate and initialise the GUI sprite object (sprite pointer may change). */
    sprite = call_initGuiSprite_8002770_battleObject_initBeastOut_8117130(0xB, tmpl, sprite).r5;

    /* Set up animation data and shadow state. */
    call_sprite_setAnimation_battleObject_initBeastOut_8117130(LD8(sprite + 4), sprite);
    sprite = call_sprite_loadAnimationData_battleObject_initBeastOut_8117130(sprite).r5;
    call_sprite_noShadow_battleObject_initBeastOut_8117130(sprite);

    /* Configure palette and render priority. */
    call_sprite_setPalette_battleObject_initBeastOut_8117130(0, sprite);
    call_sprite_setPriority_8002E14_battleObject_initBeastOut_8117130(2, sprite);

    /* Link to the slot-list entry chosen by the variant table. */
    u32 slot = LD32(A_off_8117198 + (LD8(sprite + 4) << 2));
    call_slotList_storeHalfwordAndClearField_800306C_battleObject_initBeastOut_8117130(slot, sprite);

    /* Palette bank: 4 for variant 2+, 0xA otherwise. */
    u32 bank = (LD8(sprite + 4) < 2) ? 0xA : 4;
    call_sprite_setSubEntryPaletteBank_800304A_battleObject_initBeastOut_8117130(bank, sprite);
    call_sprite_setSubRecordFieldA_8003060_battleObject_initBeastOut_8117130(3, sprite);

    /* Mark field A as initialised. */
    ST8(sprite + 8, 4);

    /* Set the beast-out animation; its r2/r3/r5 are the caller-visible outputs. */
    call_battleObject_setBeastOutAnim_result anim = call_battleObject_setBeastOutAnim(sprite);

    struct BeastOutResult res;
    res.r2     = anim.r2;
    res.r3     = anim.r3;
    res.sprite = anim.r5;
    return res;
}

Next battleObject_initBeastOut_8117130(void) {
    struct BeastOutResult res = battleObject_initBeastOut(R5);
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.sprite;
    RETURN_TO_CALLER();
}

/* ── battleObject_setBeastOutAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result0, result1, result2, result3, result4, object; bool zero, negative, carry, overflow; } call_sprite_update_result_battleObject_setBeastOutAnim;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_setBeastOutAnim call_sprite_update_battleObject_setBeastOutAnim(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_setBeastOutAnim){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    PARAM3_BEAST_OUT_ALT = 1 << 1,      /* Param3 bit that selects the alternate value */
    BEAST_OUT_ALT_OBJECT_FLAGS = 0x23   /* header flags stored when that bit is set */
};

/* Sets the object's header flags for Beast Out according to its third parameter,
 * then updates its sprite. */
static void set_beast_out_anim(BattleObject *obj, u32 object_addr) {
    u8 object_flags = (obj->Param3 & PARAM3_BEAST_OUT_ALT) ? BEAST_OUT_ALT_OBJECT_FLAGS : OBJECT_FLAG_ACTIVE;
    obj->Flags = object_flags;
    (void)call_sprite_update_battleObject_setBeastOutAnim(object_addr);
}

/* battleObject_setBeastOutAnim(r5 = object) -> r2 r3 r5 left by sprite_update */
Next battleObject_setBeastOutAnim(void) {
    set_beast_out_anim(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutClearSpriteScale_81171CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_81171CC;
/* register form: generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A has no typed C interface yet */
static inline call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_81171CC call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_81171CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearScaleCounterAndMakeUnscalable_804668A);
    return (call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_81171CC){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reset the sprite's scale counter and make it unscalable again.
 * r5 is the object that owns the sprite. */
static void clear_sprite_scaling(u32 object) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_81171CC(object);
}

/* battleObject_beastOutClearSpriteScale_81171CC(r5 = object); r2, r3 and r5 are left as the sprite routine sets them */
Next battleObject_beastOutClearSpriteScale_81171CC(void) {
    clear_sprite_scaling(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 entry_addr, status; bool z, n; } call_getStructFrom2008450_result_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4 call_getStructFrom2008450_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 scratch; } call_sprite_setCoordinates_result_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4 call_sprite_setCoordinates_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4){ R3 };
}

/* If the entry at `index` of the 0x2008450 struct array is active, move that
 * object's sprite to (x, y). sprite_setCoordinates takes the object's entry address.
 * Returns the caller's value, which the original restores before returning. */
static u32 set_entry_sprite_coords_if_active(u32 x, u32 y, u32 index, u32 caller_value) {
    call_getStructFrom2008450_result_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4 entry = call_getStructFrom2008450_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(index);

    /* Z set means the entry is not active; entry_addr is the entry's address */
    if (!entry.z)
        call_sprite_setCoordinates_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(x, y, entry.entry_addr);

    return caller_value;
}

/* battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(r0 = x, r1 = y, r2 = entry index) */
Next battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(void) {
    R5 = set_entry_sprite_coords_if_active(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_setFlags6Bit_81171F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_getStructFrom2008450_result;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result call_getStructFrom2008450(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_setFlags6Bit_81171F4: 081171F4-08117218 THUMB, bn6f asm32.s:19173
 *
 * Looks up the battle object for objectKey. If it exists, sets bit 1 of its
 * flags byte (offset 6) when setBit is 0, or clears it when setBit is nonzero.
 * Returns the new flags byte if an object was found, else the lookup's r2
 * unchanged (the original leaves r2 alone on that path). */
static u32 setBattleObjectFlags6Bit(u32 setBit, u32 objectKey) {
    call_getStructFrom2008450_result found = call_getStructFrom2008450(objectKey);
    if (found.z)
        return found.r2;

    u32 object = found.r1;
    u32 flags = LD8(object + 6);
    const u32 flagBit = 2;
    if (setBit != 0)
        flags &= ~flagBit;
    else
        flags |= flagBit;
    ST8(object + 6, flags);
    return flags;
}

/* battleObject_setFlags6Bit_81171F4(r0 = setBit, r1 = objectKey) -> r2 */
Next battleObject_setFlags6Bit_81171F4(void) {
    R2 = setBattleObjectFlags6Bit(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchStateHandler_8117690 ── */
/* Jump-table dispatch over a battle-context byte (offset 8). The three table
 * entries are THUMB targets (low bit set). Original behaviour:
 *   push {lr}
 *   r0 = &table; r1 = ctx[8]; r0 = table[r1]
 *   lr = retaddr (0x811769C, the pop); bx r0
 *   pop {pc}      ; returns to caller via the saved lr
 * The target is a THUMB function (bx with bit0 set); the callee runs with our
 * lr, so on return the original pops our saved pc and resumes here. We model
 * it directly so the guest stack matches the original. */

static u32 dispatch_via_table(u32 context, u32 caller_lr) {
    u32 idx    = LD8(context + 8);
    u32 target = LD32(A_off_81176A4 + idx);

    /* register form: callee (sub_81176B0/C0/C8) reads guest stack relative to SP,
     * so we must reproduce the original's push {lr}/pop {pc} to match layout. */
    SP -= 4;
    ST32(SP, caller_lr);
    R0 = target;
    R1 = idx;
    GUEST_CALL_ADDR(target);
    u32 result = R0;
    SP += 4;
    return result;
}

/* battleObject_dispatchStateHandler_8117690(r5 = battle context) -> r0 (handler result) */
Next battleObject_dispatchStateHandler_8117690(void) {
    R0 = dispatch_via_table(R5, LR);
    RETURN_TO_CALLER();
}

/* ── sub_81176B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 DispatchOut2, DispatchOut3, Object, Toolkit, DispatchOut11; } call_battleObject_runTripleSoundDispatch_81176C0_result;
/* register form: generated wrapper: battleObject_runTripleSoundDispatch_81176C0 has no typed C interface yet */
static inline call_battleObject_runTripleSoundDispatch_81176C0_result call_battleObject_runTripleSoundDispatch_81176C0(u32 object_addr) {
    R5 = object_addr;
    GUEST_CALL(battleObject_runTripleSoundDispatch_81176C0);
    return (call_battleObject_runTripleSoundDispatch_81176C0_result){ R2, R3, R5, R10, R11 };
}

/* CurState value that makes the object run its shared update routine. */
enum { OBJECT_STATE_UPDATE = 4 };

/* Set the object active and its state to update, then run the triple-sound dispatch on it.
 * The dispatch leaves its own results in the guest registers, so nothing is returned here. */
static void start_object_triple_sound(BattleObject *object) {
    object->Flags = 1;                      /* active */
    object->CurState = OBJECT_STATE_UPDATE;
    call_battleObject_runTripleSoundDispatch_81176C0((u32)object);
}

/* sub_81176B0(object = battle object) -> outputs set by the dispatch call */
Next sub_81176B0(void) {
    start_object_triple_sound(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runTripleSoundDispatch_81176C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5, r10, r11; } call_battle_playObjectTripleSound_81176D0_result;
/* register form: generated wrapper: battle_playObjectTripleSound_81176D0 has no typed C interface yet */
static inline call_battle_playObjectTripleSound_81176D0_result call_battle_playObjectTripleSound_81176D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_playObjectTripleSound_81176D0);
    return (call_battle_playObjectTripleSound_81176D0_result){ R2, R3, R5, R10, R11 };
}

/* battleObject_runTripleSoundDispatch_81176C0 (0x081176C0): plays the object's triple sound.
 * Passes the object pointer (r5) to battle_playObjectTripleSound_81176D0 and returns its
 * results unchanged. r10 is carried through as the callee leaves it. */
static call_battle_playObjectTripleSound_81176D0_result play_object_triple_sound(u32 object) {
    return call_battle_playObjectTripleSound_81176D0(object);
}

/* r5 = object, r10 -> r2 r3 r5 r10 r11 (no flags). */
Next battleObject_runTripleSoundDispatch_81176C0(void) {
    call_battle_playObjectTripleSound_81176D0_result r = play_object_triple_sound(R5);
    R2 = r.r2;
    R3 = r.r3;
    R5 = r.r5;
    R10 = r.r10;
    R11 = r.r11;
    RETURN_TO_CALLER();
}

/* ── battle_playObjectTripleSound_81176D0 ── */
/* register form: calls one of three known object getters selected by loop index;
   the callees read R5 (object pointer) and may clobber R4, so save/restore R4-R7 */
static u32 call_object_getter(u32 obj_ptr, u32 index) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R5 = obj_ptr;
    R6 = index;
    switch (index) {
    case 0: GUEST_CALL(battle_getObjectPairOddByteClamped8_811774C); break;
    case 1: GUEST_CALL(battle_getFixedSoundAttrValue_8117764); break;
    default: GUEST_CALL(battle_clampEnemyCountByBattleStartProgress_8117768); break;
    }
    u32 result = R0;
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
    return result;
}

/* register form: calls sprite_queueOamEntryThunk_802FE28 outside this file, which has no typed C interface yet;
   preserves R4-R7 per the caller's contract */
static void play_sound_event(u32 sound_id, u16 packed_attr) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = sound_id;
    R1 = packed_attr;
    R2 = 0;
    R3 = 3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
}

/* Read the 32-bit base sound-ID pair from the type-indexed ROM table.
 * Table layout at byte_8117724: two u16 entries (high, low) per 4-byte slot;
 * slot selected by the object's type byte at offset 4. */
static u32 read_sound_base(u32 obj_ptr) {
    u32 off = LD8(obj_ptr + 4) * 4;
    u32 hi = LD16(A_byte_8117724 + off);
    u32 lo = LD16(A_byte_8117724 + off + 2);
    return (hi << 16) | lo;
}

/* Play three sound events for a battle object, advancing the upper half of the
 * base sound-ID by 0x80000 each iteration.  Each call packs the getter result
 * into a 16-bit attribute alongside fixed flags 0xA000 and 0x800.
 * Returns 0x80000 (the value left in R0 by the final MOV/LSL before pop). */
static u32 battle_play_object_sounds(u32 obj_ptr) {
    u32 sound_base = read_sound_base(obj_ptr);
    for (int i = 0; i < 3; i++) {
        u32 mod = call_object_getter(obj_ptr, i);
        u16 packed = 0xA800 | mod;
        play_sound_event(sound_base, packed);
        sound_base += 0x00080000;
    }
    return 0x00080000;
}

/* battle_playObjectTripleSound_81176D0(r5 = battle-object pointer) -> r0 = 0x80000;
 * flags from CMP r6, 3 with r6 = 3 (Z=1, N=0, C=1, V=0).
 * r4-r7 preserved (push/pop in original). */
Next battle_playObjectTripleSound_81176D0(void) {
    R0 = battle_play_object_sounds(R5);
    SET_FLAGS_CMP(3, 3);
    RETURN_TO_CALLER();
}

/* ── battle_getObjectPairOddByteClamped8_811774C ── */
/* battle_getObjectPairOddByteClamped8_811774C: 0811774C-08117764 THUMB
 *
 * Reads the byte at the odd offset (index * 2 + 1) of the table at
 * A_unk_201C400, where index is the byte at +4 of the object, and clamps
 * the result to 8. Values up to 8 pass through unchanged.
 */
static u32 get_object_pair_odd_byte_clamped8(u32 object) {
    u32 pair_index = LD8(object + 4);
    u32 odd_offset = pair_index * 2 + 1;
    u32 value = LD8(A_unk_201C400 + odd_offset);

    if (value <= 8)
        return value;
    return 8;
}

/* sub_811774C(r5 = object) -> r0. r1 and the flags are clobbered, so they are not set. */
Next battle_getObjectPairOddByteClamped8_811774C(void) {
    R0 = get_object_pair_odd_byte_clamped8(R5);
    RETURN_TO_CALLER();
}

/* ── battle_getFixedSoundAttrValue_8117764 ── */
/* Fixed sound attribute value returned by battle_getFixedSoundAttrValue_8117764.
 * One of three fixed attribute getters used by battle_playObjectTripleSound_81176D0. */
enum { FIXED_SOUND_ATTR_VALUE = 9 };

static u32 get_fixed_sound_attr_value(void) {
    return FIXED_SOUND_ATTR_VALUE;
}

/* battle_getFixedSoundAttrValue_8117764(lr = return address) -> r0 */
Next battle_getFixedSoundAttrValue_8117764(void) {
    R0 = get_fixed_sound_attr_value();
    RETURN_TO_CALLER();
}

/* ── battle_clampEnemyCountByBattleStartProgress_8117768 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* CheckKeyItem returns the owned flag byte in its first result; the other
 * results are left behind by the callee and this part does not use them. */
typedef struct {
    u32 owned_flag;
    u32 scratch_1, scratch_2, scratch_3, scratch_4, scratch_5, scratch_6, scratch_7;
} call_CheckKeyItem_result;
/* register form: generated wrapper: CheckKeyItem has no typed C interface yet */
static inline call_CheckKeyItem_result call_CheckKeyItem(u32 key_item_index) {
    R0 = key_item_index;
    GUEST_CALL(CheckKeyItem);
    return (call_CheckKeyItem_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

#define ENEMY_COUNT_MIN                 4
#define ENEMY_COUNT_MAX                 8
#define KEY_ITEM_BATTLE_START_PROGRESS  0x75

/* Clamps the enemy count to [ENEMY_COUNT_MIN, ENEMY_COUNT_MAX] using the
 * battle-start progress key item. The original compares as signed values. */
static u32 clamp_enemy_count_by_battle_start_progress(void) {
    s32 battle_start_progress =
        (s32)call_CheckKeyItem(KEY_ITEM_BATTLE_START_PROGRESS).owned_flag;

    if (battle_start_progress < ENEMY_COUNT_MIN)
        return ENEMY_COUNT_MIN;
    if (battle_start_progress > ENEMY_COUNT_MAX)
        return ENEMY_COUNT_MAX;
    return battle_start_progress;
}

/* battle_clampEnemyCountByBattleStartProgress_8117768(): no arguments, r0 = clamped count */
Next battle_clampEnemyCountByBattleStartProgress_8117768(void) {
    R0 = clamp_enemy_count_by_battle_start_progress();
    RETURN_TO_CALLER();
}

/* ── object_dispatchHandler ── */
/* Call one state handler through its code address. The handler is entered with
 * r0 = its own address, r1 = the state offset and r6 = the shared work area;
 * whatever it leaves in the registers and flags goes back to our caller. */
static void call_state_handler_object_dispatchHandler(u32 handler, u32 state, u32 work) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    R6 = work;
    GUEST_CALL_ADDR(handler);
}

/* Run the object's current state: initSpawnedObject, object_updateSpriteAnimState
 * or sub_8117818. The state byte is a byte offset into the handler table. */
static void dispatch_object_state(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 state = object->CurState;
    u32 handler = LD32(A_off_8117794 + state);

    call_state_handler_object_dispatchHandler(handler, state, A_byte_2011C10);
}

/* object_dispatchHandler(r5 = object) */
Next object_dispatchHandler(void) {
    dispatch_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_updatePalette ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_sprite_playAnimationFrameSfx_result;
/* register form: generated wrapper: sprite_playAnimationFrameSfx has no typed C interface yet */
static inline call_sprite_playAnimationFrameSfx_result call_sprite_playAnimationFrameSfx(u32 r6) {
    R6 = r6;
    GUEST_CALL(sprite_playAnimationFrameSfx);
    return (call_sprite_playAnimationFrameSfx_result){ R0, R5 };
}

typedef struct { u32 r0, r2; } call_battleObject_getByIndex_813B780_result_sprite_updatePalette;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result_sprite_updatePalette call_battleObject_getByIndex_813B780_sprite_updatePalette(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result_sprite_updatePalette){ R0, R2 };
}

typedef struct { u32 r3; } call_sprite_setPalette_result_sprite_updatePalette;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_sprite_updatePalette call_sprite_setPalette_sprite_updatePalette(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_sprite_updatePalette){ R3 };
}

/* The sound effect call returns this plus the battle object's index when an object drives the palette. */
#define PALETTE_OBJECT_BASE 0x90

/* Play the current animation frame's sound effect, then apply the sprite's palette.
 * A non-zero result from the sound effect step names a battle object (index + 0x90),
 * and the palette is then taken from that object's byte at +3, minus one.
 * Zero means palette 0.
 * Returns the caller's r5 unchanged: the callees work with their own r5 in between. */
static u32 update_sprite_palette(u32 caller_r5, u32 r6) {
    call_sprite_playAnimationFrameSfx_result frame = call_sprite_playAnimationFrameSfx(r6);
    u32 palette = frame.r0;

    if (palette != 0) {
        u32 object = call_battleObject_getByIndex_813B780_sprite_updatePalette(palette - PALETTE_OBJECT_BASE).r0;
        palette = LD8(object + 3) - 1;
    }

    call_sprite_setPalette_sprite_updatePalette(palette, frame.r5);
    return caller_r5;
}

/* sprite_updatePalette(r5, r6); r4-r7 are preserved */
Next sprite_updatePalette(void) {
    R5 = update_sprite_palette(R5, R6);
    RETURN_TO_CALLER();
}

/* ── object_isLinkedObjectActive_811788C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_sprite_playAnimationFrameSfx_result_sub_811788C;
/* register form: generated wrapper: sprite_playAnimationFrameSfx has no typed C interface yet */
static inline call_sprite_playAnimationFrameSfx_result_sub_811788C call_sprite_playAnimationFrameSfx_sub_811788C(u32 r6) {
    R6 = r6;
    GUEST_CALL(sprite_playAnimationFrameSfx);
    return (call_sprite_playAnimationFrameSfx_result_sub_811788C){ R0, R5 };
}

typedef struct { u32 r0; } call_battleObject_getByIndex_813B780_result_sub_811788C;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result_sub_811788C call_battleObject_getByIndex_813B780_sub_811788C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result_sub_811788C){ R0 };
}

/* Frame-sound results are battle object indices offset by this amount. */
#define FRAME_SFX_OBJECT_BIAS 0x90
/* Byte of the battle object header that is tested for being nonzero. */
#define OBJECT_HEADER_BYTE_1 1

/* Play the sound effect of the current animation frame. If the frame result names a
 * battle object, report whether that object's header byte 1 is nonzero (1), else 0. */
static u32 play_frame_sfx_and_check_object(u32 spriteOwner) {
    u32 frameResult = call_sprite_playAnimationFrameSfx_sub_811788C(spriteOwner).r0;
    if (frameResult == 0)
        return 0;

    u32 object = call_battleObject_getByIndex_813B780_sub_811788C(frameResult - FRAME_SFX_OBJECT_BIAS).r0;
    return LD8(object + OBJECT_HEADER_BYTE_1) != 0;
}

/* object_isLinkedObjectActive_811788C(r6) -> r0; r5 is saved across the calls, as in the original */
Next object_isLinkedObjectActive_811788C(void) {
    u32 savedR5 = R5;
    R0 = play_frame_sfx_and_check_object(R6);
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── object_dispatchModeHandler_81178D8 ── */
/* Handler address for an object's mode. The byte at +8 is used as a raw byte
 * offset into a table of three handler addresses at A_off_81178EC. */
static u32 mode_handler_address(u32 object) {
    u32 mode = LD8(object + 8);
    return LD32(A_off_81178EC + mode);
}

/* Calls a mode handler through its address with r7 = byte_2011C10
 * (the original's mov lr, pc; bx r0). */
static void call_mode_handler_object_dispatchModeHandler_81178D8(u32 handler_addr) { /* register form: calls through a guest code address (noted by the tool) */
    R7 = A_byte_2011C10;
    GUEST_CALL_ADDR(handler_addr);
}

/* Looks up the object's mode handler and runs it. */
static void dispatch_mode_handler(u32 object) {
    call_mode_handler_object_dispatchModeHandler_81178D8(mode_handler_address(object));
}

/* object_dispatchModeHandler_81178D8: r5 = object. Runs the handler for the
 * object's mode, then returns to the original caller. */
Next object_dispatchModeHandler_81178D8(void) {
    u32 return_addr = LR;
    dispatch_mode_handler(R5);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── sprite_slotInitKind23_81178FC ── */
/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void set_animation_sub_81178FC(u8 anim)               { R0 = anim;             GUEST_CALL(sprite_setAnimation); }
/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void load_animation_data_sub_81178FC(void)            {                         GUEST_CALL(sprite_loadAnimationData); }
/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void sprite_no_shadow_helper(void)        {                         GUEST_CALL(sprite_noShadow); }
/* register form: calls sprite_setSubEntryPaletteBank_800304A outside this file, which has no typed C interface yet */
static void set_palette_bank(u8 bank)            { R0 = bank;              GUEST_CALL(sprite_setSubEntryPaletteBank_800304A); }
/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void store_slot_halfword_sub_81178FC(u32 val)         { R0 = val;               GUEST_CALL(slotList_storeHalfwordAndClearField_800306C); }
/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void set_sub_record_field_a_sub_81178FC(u32 val)      { R0 = val;               GUEST_CALL(sprite_setSubRecordFieldA_8003060); }
/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void set_sprite_priority(u32 prio)        { R0 = prio;              GUEST_CALL(sprite_setPriority_8002E14); }
/* register form: calls sprite_refreshAnimationAndPosition_811794C outside this file, which has no typed C interface yet */
/* leftover unused: sprite_refreshAnimationAndPosition_811794C's r0 (sprite_slotInitKind23_81178FC's callers read neither r0 nor the flags) */
static u32 call_sub_811794C(void)                {                         GUEST_CALL(sprite_refreshAnimationAndPosition_811794C); return R0; }
/* register form: calls sub_8117998 outside this file, which has no typed C interface yet */
static u8   call_sub_8117998(void)               {                         GUEST_CALL(sub_8117998); return (u8)R0; }
/* register form: calls loc_8002774 outside this file, which has no typed C interface yet */
static void run_byte_script(u32 a1, u32 a2)      { R0 = a1; R1 = a2;       GUEST_CALL(loc_8002774); }

/* Initialize the sprite state slot pointed to by slot_ptr.
 * Reads sub_kind from [slot_ptr+4], stamps kind 0x23, runs the byte script,
 * picks and loads an animation, configures palette/slot/priority,
 * sets [slot_ptr+8] = 4, and calls sprite_refreshAnimationAndPosition_811794C. Returns the r0 it left behind. */
static u32 init_sprite_slot(u32 slot_ptr) {
    u8 sub_kind = LD8(slot_ptr + 4);
    u8 anim;

    ST8(slot_ptr, 0x23);
    run_byte_script(0x10, A_byte_2030204);

    anim = call_sub_8117998();
    ST8(slot_ptr + 5, anim);
    set_animation_sub_81178FC(anim);
    load_animation_data_sub_81178FC();
    sprite_no_shadow_helper();

    set_palette_bank(9 + sub_kind);

    store_slot_halfword_sub_81178FC(0x180);
    set_sub_record_field_a_sub_81178FC(1);
    set_sprite_priority(0);

    ST8(slot_ptr + 8, 4);
    return call_sub_811794C();
}

/* sprite_slotInitKind23_81178FC(r5 = slot ptr) -> flags from sprite_refreshAnimationAndPosition_811794C */
Next sprite_slotInitKind23_81178FC(void) {
    R0 = init_sprite_slot(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_refreshAnimationAndPosition_811794C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r7; } call_sub_8047D84_result;
/* register form: generated wrapper: battle_getCursorCellAddress_8047D84 has no typed C interface yet */
static inline call_sub_8047D84_result call_sub_8047D84(void) {
    GUEST_CALL(battle_getCursorCellAddress_8047D84);
    return (call_sub_8047D84_result){ R0, R4, R5, R7 };
}

typedef struct { u32 r3; } call_sprite_setCoordinates_result;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result call_sprite_setCoordinates(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result){ R3 };
}

typedef struct { u32 r0, r5, r7; } call_sub_8117998_result;
/* register form: generated wrapper: sub_8117998 has no typed C interface yet */
static inline call_sub_8117998_result call_sub_8117998_sub_811794C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8117998);
    return (call_sub_8117998_result){ R0, R5, R7 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_811794C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r4, r5; } call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData_sub_811794C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){ R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SPRITE_ANIM_DEFAULT  0x23u
#define SPRITE_ANIM_ALT      0x21u
#define SPRITE_CHECK_TYPE    1u     /* byte at the probed record must be 1 */
#define SPRITE_CHECK_VALUE   0x70u  /* halfword at +2 must be 0x70 */

/* Refresh one object's sprite.
 * anim_ptr: sprite record (r5). obj_ptr: owning object (r7).
 * Picks the animation from a probe record, places the sprite from the
 * object's height, and restarts the animation when its index changes. */
static void refresh_sprite_animation(u32 anim_ptr, u32 obj_ptr) {
    call_sub_8047D84_result probe = call_sub_8047D84();
    anim_ptr = probe.r5;
    obj_ptr = probe.r7;

    u32 anim_id = SPRITE_ANIM_DEFAULT;
    if (LD8(probe.r0) == SPRITE_CHECK_TYPE &&
        LD16(probe.r0 + 2) == SPRITE_CHECK_VALUE)
        anim_id = SPRITE_ANIM_ALT;
    ST8(anim_ptr, anim_id);

    /* Screen position from the object's height byte at +8. */
    u32 height = LD8(obj_ptr + 8) - 0xC;
    u32 x = ((0x1E - height) << 3) + 0x24;
    call_sprite_setCoordinates(x, 0x38, anim_ptr);

    /* Animation index for this sprite; switch only when it changed. */
    call_sub_8117998_result pick = call_sub_8117998_sub_811794C(anim_ptr);
    anim_ptr = pick.r5;
    u32 new_anim = pick.r0;
    if (new_anim != LD8(anim_ptr + 5)) {
        ST8(anim_ptr + 5, new_anim);
        call_sprite_setAnimation_sub_811794C(new_anim, anim_ptr);
        anim_ptr = call_sprite_loadAnimationData_sub_811794C(anim_ptr).r5;
    }

    call_sprite_update(anim_ptr);
}

/* sprite_refreshAnimationAndPosition_811794C: 0811794C-0811798E THUMB, bn6f asm32.s:20191
 * inputs: r5 r7 lr | outputs: r2 r3 r5 | clobbers: nz c v r0 r1 r4 lr */
Next sprite_refreshAnimationAndPosition_811794C(void) {
    refresh_sprite_animation(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_8117998 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_battle_getCursorCellAddress_8047D84_result;
/* register form: generated wrapper: battle_getCursorCellAddress_8047D84 has no typed C interface yet */
static inline call_battle_getCursorCellAddress_8047D84_result call_battle_getCursorCellAddress_8047D84(void) {
    GUEST_CALL(battle_getCursorCellAddress_8047D84);
    return (call_battle_getCursorCellAddress_8047D84_result){ R0, R5 };
}

/* Look up an entry through battle_getCursorCellAddress_8047D84, then combine its first byte with the
 * byte at offset 4 of the object battle_getCursorCellAddress_8047D84 returns in r5.
 * The original restores r4-r7 from the stack, so only the result is returned. */
static u32 compute_table_offset(void) {
    call_battle_getCursorCellAddress_8047D84_result lookup = call_battle_getCursorCellAddress_8047D84();
    u32 entry = lookup.r0;
    u32 object = lookup.r5;   /* the original reads [r5,#4] after the call, so use the callee's r5 */

    u32 entry_value = LD8(entry);
    u32 scaled = (entry_value - 1) << 1;   /* 32-bit wraparound matches the original sub/lsl */
    u32 extra = LD8(object + 4);

    return scaled + extra;
}

/* sub_8117998(r5 = object) -> r0 = table offset; r5 and r7 are left as on entry */
Next sub_8117998(void) {
    R0 = compute_table_offset();
    RETURN_TO_CALLER();
}

/* ── dispatchStateHandler_81179AE ── */
/* dispatchStateHandler_81179AE: per-frame state dispatcher.
 *
 * Fetches the active work area through battle_getCursorCellAddress_8047D84 (which locates it via
 * the singleton pointer at byte_2011C10), then invokes one of four state
 * handlers depending on the state byte at the start of that work area.
 * The handlers run with r1 = state * 4 and r4 = work area; r2/r3 and
 * r5-r12 pass straight through to them. r4-r7 are preserved for the
 * caller, exactly as the original's push/pop does. */
Next dispatchStateHandler_81179AE(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;

    R7 = A_byte_2011C10;
    GUEST_CALL(battle_getCursorCellAddress_8047D84);

    u32 work = R0;
    u32 state = LD8(work);

    R1 = state << 2;
    R4 = work;
    switch (state) {
    case 0: GUEST_CALL(sub_81179E0); break;
    case 1: GUEST_CALL(keyItemMenu_renderDescription_81179E4); break;
    case 2: GUEST_CALL(folder_DrawSelectedChipCodeCounts_8117A14); break;
    default: GUEST_CALL(sub_8117AB4); break; /* state 3; larger values are unreachable */
    }

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── keyItemMenu_renderDescription_81179E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r7; } call_CheckKeyItem_result_keyItemMenu_renderDescription_81179E4;
/* register form: generated wrapper: CheckKeyItem has no typed C interface yet */
static inline call_CheckKeyItem_result_keyItemMenu_renderDescription_81179E4 call_CheckKeyItem_keyItemMenu_renderDescription_81179E4(u32 r0) {
    R0 = r0;
    GUEST_CALL(CheckKeyItem);
    return (call_CheckKeyItem_result_keyItemMenu_renderDescription_81179E4){ R0, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_renderTextGfx_8045F8C_result_keyItemMenu_renderDescription_81179E4;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_keyItemMenu_renderDescription_81179E4 call_renderTextGfx_8045F8C_keyItemMenu_renderDescription_81179E4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_keyItemMenu_renderDescription_81179E4){ R0, R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* keyItemMenu_renderDescription_81179E4 (0x081179E4): look up the key item in the menu
 * entry at `entry`, store the lookup result in the toolkit's info block (+8), then render
 * the description text using the cursor state that CheckKeyItem returned in r7. */
static void render_key_item_description(u32 entry, u32 toolkit) {
    call_CheckKeyItem_result_keyItemMenu_renderDescription_81179E4 check = call_CheckKeyItem_keyItemMenu_renderDescription_81179E4(LD16(entry + 2));
    u32 info = LD32(toolkit + oToolkit_Unk200a220_Ptr);
    ST32(info + 8, check.r0);
    call_renderTextGfx_8045F8C_keyItemMenu_renderDescription_81179E4(LD32(check.r7 + 0x24), 0x12, A_unk_2016200,
                               0x6013520, 2, 1, A_textFontGlyphTiles_86A5D60, 0);
}

/* Entry point: r4 = menu entry pointer, r10 = toolkit base pointer.
 * r4-r7 are preserved by the original (it pops them back), so restore their entry values. */
Next keyItemMenu_renderDescription_81179E4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_key_item_description(R4, R10);
    /* register form: the renderTextGfx wrapper overwrites r4-r7 with its own arguments,
     * so the entry values must be written back to the registers. */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── folder_DrawSelectedChipCodeCounts_8117A14 ── */
/* Folder screen, selected-entry redraw: render the four code letters of the
 * chip shown at *entry (chip id halfword at +2) into the 0x200-byte tile
 * buffer at folder_ChipCodeCountTileBuffer, then draw the per-code "copies in folder" tallies
 * by scanning the folder, and queue the finished tiles to VRAM at 0x6013B40.
 *
 * The drawing callees keep the tile-buffer write cursor in guest r6: each one
 * advances it and hands it back, so the cursor is threaded from call to call.
 * They also read guest r4 (the chip id whose own folder entry is skipped when
 * counting) and r5 (the chip's database entry), so those registers are loaded
 * around the calls exactly as the original does. r4-r7 themselves are
 * preserved outputs of this function: the original saves/restores them, so
 * the entry values are passed in and handed back untouched. */

#define CODE_TILE_BUFFER      A_folder_ChipCodeCountTileBuffer
#define CODE_TILE_BUFFER_SIZE 0x200u      /* 0x20 << 4 in the original */
#define CODE_TILE_VRAM_DEST   0x6013B40u

/* r0-r3 exactly as the final callee left them; callers of the original see
 * these verbatim (r4-r7 are preserved and returned separately). */
struct GfxCalleeTail {
    u32 r0, r1, r2, r3;
};

/* Everything the caller observes after the call: r0-r3 from the last callee,
 * r4-r7 unchanged (the original push/pop {r4-r7}). */
struct FolderCodeResult {
    u32 r0, r1, r2, r3;
    u32 r4, r5, r6, r7;
};

/* register form: calls ZeroFillByEightWords outside this file, which has no typed C interface yet */
static void clear_code_tile_buffer(u32 dest, u32 size) {
    R0 = dest;
    R1 = size;
    GUEST_CALL(ZeroFillByEightWords);
}

/* register form: calls getChip8021DA8 outside this file, which has no typed C interface yet */
static u32 get_chip_data_sub_8117A14(u32 which_chip) {
    R0 = which_chip;
    GUEST_CALL(getChip8021DA8);
    return R0;
}

/* register form: sub_8117A84 draws one code letter at the r6 tile cursor and
 * hands back the advanced cursor in r6; it has no typed C interface yet */
static u32 draw_code_letter(u32 code, u32 chip_data, u32 cursor) {
    R0 = code;
    R5 = chip_data;     /* callee sees the chip's database entry in r5 */
    R6 = cursor;
    GUEST_CALL(sub_8117A84);
    return R6;
}

/* register form: calls folder_CountChipsOfCodeOrSkipEntry_8117AA0 outside this file,
 * which has no typed C interface yet; it counts folder entries matching the
 * code (skipping the r4 chip id's own entry) and draws the tally at the r6
 * cursor, handing back the advanced cursor */
static u32 count_folder_chips(u32 chip_id, u32 code, u32 chip_data, u32 cursor) {
    R0 = chip_id;
    R1 = code;
    R4 = chip_id;       /* entry to skip when counting */
    R5 = chip_data;
    R6 = cursor;
    R7 = code;
    GUEST_CALL(folder_CountChipsOfCodeOrSkipEntry_8117AA0);
    return R6;
}

/* register form: calls QueueEightWordAlignedGFXTransfer outside this file, which has
 * no typed C interface yet; r0-r3 as the callee leaves them are returned */
static struct GfxCalleeTail queue_code_tile_upload(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    struct GfxCalleeTail tail = { R0, R1, R2, R3 };
    return tail;
}

static struct FolderCodeResult build_code_counter_tiles(u32 entry, u32 r5_in, u32 r6_in, u32 r7_in) {
    struct FolderCodeResult out;

    /* Clear the tile buffer the codes and tallies are rendered into. */
    clear_code_tile_buffer(CODE_TILE_BUFFER, CODE_TILE_BUFFER_SIZE);

    u32 chip_id = LD16(entry + 2);
    u32 chip = get_chip_data_sub_8117A14(chip_id);

    /* Bytes 0-3 of the chip's database entry are its four code letters. */
    u32 codes[4];
    codes[0] = LD8(chip);
    codes[1] = LD8(chip + 1);
    codes[2] = LD8(chip + 2);
    codes[3] = LD8(chip + 3);

    /* Draw the four code letters first, cursor advancing through the buffer. */
    u32 cursor = CODE_TILE_BUFFER;
    for (u32 i = 0; i < 4; i++)
        cursor = draw_code_letter(codes[i], chip, cursor);

    /* Then the per-code folder tallies; the original re-reads the id here. */
    chip_id = LD16(entry + 2);
    for (u32 i = 0; i < 4; i++)
        cursor = count_folder_chips(chip_id, codes[i], chip, cursor);

    /* Hand the finished tiles to the DMA queue; guest r4-r7 hold the values
     * the drawing callees left (chip id / chip entry / cursor / last code),
     * exactly as in the original's call. */
    struct GfxCalleeTail tail = queue_code_tile_upload(CODE_TILE_BUFFER, CODE_TILE_VRAM_DEST, CODE_TILE_BUFFER_SIZE);

    out.r0 = tail.r0;
    out.r1 = tail.r1;
    out.r2 = tail.r2;
    out.r3 = tail.r3;
    out.r4 = entry;     /* preserved: the original pops r4-r7 */
    out.r5 = r5_in;
    out.r6 = r6_in;
    out.r7 = r7_in;
    return out;
}

/* folder_DrawSelectedChipCodeCounts_8117A14(r4 -> folder cursor entry, chip id at +2; r5-r7 untouched inputs)
 * -> r0-r3 as left by QueueEightWordAlignedGFXTransfer, nz/c/v likewise,
 * r4-r7 preserved. */
Next folder_DrawSelectedChipCodeCounts_8117A14(void) {
    struct FolderCodeResult out = build_code_counter_tiles(R4, R5, R6, R7);
    R0 = out.r0, R1 = out.r1, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── sub_8117A84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_CopyByEightWords_result_sub_8117A84;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_sub_8117A84 call_CopyByEightWords_sub_8117A84(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_sub_8117A84){ R2, R3 };
}

/* Copies 64-byte slot `slot_index` of unk_2031344 to `cursor` when the index is
 * 0x1A or less, then advances the cursor by 0x40 whether or not it copied.
 * Returns the new cursor. */
static u32 copy_slot_and_advance(s32 slot_index, u32 cursor) {
    if (slot_index <= 0x1A) {
        u32 source = A_unk_2031344 + ((u32)slot_index << 6);
        call_CopyByEightWords_sub_8117A84(source, cursor, 0x40);
    }
    return cursor + 0x40;
}

/* sub_8117A84(r0 = slot index, r6 = cursor) -> r6 */
Next sub_8117A84(void) {
    R6 = copy_slot_and_advance((s32)R0, R6);
    RETURN_TO_CALLER();
}

/* ── folder_CountChipsOfCodeOrSkipEntry_8117AA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 chip_count, count_work_a, count_work_b, count_state_a, count_state_b, row_position, count_work_c; } call_GetChipCountOfCode_result;
/* register form: generated wrapper: GetChipCountOfCode has no typed C interface yet */
static inline call_GetChipCountOfCode_result call_GetChipCountOfCode(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetChipCountOfCode);
    return (call_GetChipCountOfCode_result){ R0, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 digit_work_a, row_position, digit_work_b; } call_copyTwoDigitNumberTiles_8117B94_result_folder_CountChipsOfCodeOrSkipEntry_8117AA0;
/* register form: generated wrapper: copyTwoDigitNumberTiles_8117B94 has no typed C interface yet */
static inline call_copyTwoDigitNumberTiles_8117B94_result_folder_CountChipsOfCodeOrSkipEntry_8117AA0 call_copyTwoDigitNumberTiles_8117B94_folder_CountChipsOfCodeOrSkipEntry_8117AA0(u32 r0, u32 r6) {
    R0 = r0;
    R6 = r6;
    GUEST_CALL(copyTwoDigitNumberTiles_8117B94);
    return (call_copyTwoDigitNumberTiles_8117B94_result_folder_CountChipsOfCodeOrSkipEntry_8117AA0){ R2, R6, R7 };
}

/* folder_CountChipsOfCodeOrSkipEntry_8117AA0 (08117AA0, THUMB, bn6f asm32.s:20397)
 *
 * If the chip code is LAST_COUNTED_CHIP_CODE or below, count the chips of that
 * code and draw the two-digit count. Otherwise skip the entry by advancing the
 * row position by one folder entry. state_a and state_b are returned unchanged
 * on the skip path. */

enum {
    LAST_COUNTED_CHIP_CODE = 0x1A,
    FOLDER_ENTRY_BYTES = 0x40,
};

typedef struct {
    u32 state_a;
    u32 state_b;
    u32 row_position;
} ChipCountResult;

static ChipCountResult count_chips_or_skip_entry(u32 search_bag_index, u32 chip_code, u32 state_a, u32 state_b, u32 row_position) {
    ChipCountResult res;

    /* Codes above the last counted code are not counted: move on to the next folder row. */
    if ((s32)chip_code > LAST_COUNTED_CHIP_CODE) {
        res.state_a = state_a;
        res.state_b = state_b;
        res.row_position = row_position + FOLDER_ENTRY_BYTES;
        return res;
    }

    /* GetChipCountOfCode returns the chip count and the row position to draw at. */
    call_GetChipCountOfCode_result count = call_GetChipCountOfCode(search_bag_index, chip_code);

    /* Draw the count at the row position. */
    call_copyTwoDigitNumberTiles_8117B94_result_folder_CountChipsOfCodeOrSkipEntry_8117AA0 drawn =
        call_copyTwoDigitNumberTiles_8117B94_folder_CountChipsOfCodeOrSkipEntry_8117AA0(count.chip_count, count.row_position);

    res.state_a = count.count_state_a;
    res.state_b = count.count_state_b;
    res.row_position = drawn.row_position;
    return res;
}

Next folder_CountChipsOfCodeOrSkipEntry_8117AA0(void) {
    ChipCountResult res = count_chips_or_skip_entry(R0, R1, R4, R5, R6);
    R4 = res.state_a;
    R5 = res.state_b;
    R6 = res.row_position;
    RETURN_TO_CALLER();
}

/* ── sub_8117B38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 KeyItemCount; u32 Aux2; u32 Aux3; u32 Pointer4; u32 Aux5; u32 DestBuffer; u32 Aux7; } call_npc_checkKeyItemTrampoline_803D138_result;
/* register form: generated wrapper: npc_checkKeyItemTrampoline_803D138 has no typed C interface yet */
static inline call_npc_checkKeyItemTrampoline_803D138_result call_npc_checkKeyItemTrampoline_803D138(u32 keyItemId, u32 enabled, u32 trampolineArg) {
    R0 = keyItemId;
    R1 = enabled;
    R2 = trampolineArg;
    GUEST_CALL(npc_checkKeyItemTrampoline_803D138);
    return (call_npc_checkKeyItemTrampoline_803D138_result){ R0, R2, R3, R4, R5, R6, R7 };
}

/* The digit copy stays a generated wrapper (its typed function is not declared in this part).
 * It leaves the advanced destination position in R6; the caller returns it. */
typedef struct { u32 Aux2; u32 DestBufferEnd; u32 Aux7; } call_copyTwoDigitNumberTiles_8117B94_result;
/* register form: generated wrapper: copyTwoDigitNumberTiles_8117B94 has no typed C interface yet */
static inline call_copyTwoDigitNumberTiles_8117B94_result call_copyTwoDigitNumberTiles_8117B94(u32 number, u32 destBuffer) {
    R0 = number;
    R6 = destBuffer;
    GUEST_CALL(copyTwoDigitNumberTiles_8117B94);
    return (call_copyTwoDigitNumberTiles_8117B94_result){ R2, R6, R7 };
}

/* Offset from the caller's item index to the key item id that gets looked up */
#define KEY_ITEM_ID_BASE 0x90

/* If the entry is enabled, look up key item (index + 0x90) and draw the
 * resulting number as two digit tiles. Returns the destination buffer
 * position: the copy's advanced position when drawn, else destBuffer unchanged.
 * The copy's other outputs are not passed back; they keep the values the
 * callees left in the guest registers. */
static u32 draw_key_item_count(u32 itemIndex, u32 enabled, u32 trampolineArg, u32 destBuffer) {
    if (enabled == 0)
        return destBuffer;

    call_npc_checkKeyItemTrampoline_803D138_result item =
        call_npc_checkKeyItemTrampoline_803D138(itemIndex + KEY_ITEM_ID_BASE, enabled, trampolineArg);
    call_copyTwoDigitNumberTiles_8117B94_result copied =
        call_copyTwoDigitNumberTiles_8117B94(item.KeyItemCount, item.DestBuffer);
    return copied.DestBufferEnd;
}

/* sub_8117B38(r0 = item index, r1 = enabled flag, r2, r6 = destination buffer) -> r6 */
Next sub_8117B38(void) {
    R6 = draw_key_item_count(R0, R1, R2, R6);
    RETURN_TO_CALLER();
}

/* ── palette_appendColourByIndex_8117B4A ── */
/* Append the byte_8117B78 halfword entry for `id` to the output list at `cursor`.
 * Id 0 appends nothing. Returns the cursor for the next entry. */
static u32 append_table_entry(u32 id, u32 cursor) {
    if (id != 0) {
        ST16(cursor, LD16(A_byte_8117B78 + id * 2));
        cursor += 2;
    }
    return cursor;
}

/* palette_appendColourByIndex_8117B4A(r0 = id, r6 = output cursor) -> r6 = advanced cursor */
Next palette_appendColourByIndex_8117B4A(void) {
    R6 = append_table_entry(R0, R6);
    RETURN_TO_CALLER();
}

/* ── copyTwoDigitNumberTiles_8117B94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 control_word; u32 last_word; } call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){ R2, R3 };
}

/* Each digit tile is DIGIT_TILE_BYTES long in the table at A_unk_2031204. The tens
 * tile is skipped when it is zero, and both digit slots advance dest by one tile.
 * The original's BIOS Div (SWI 6) is signed and truncates toward zero, matching C's
 * / and % on s32, so the digits are computed directly.
 * Returns the advanced destination pointer. */
enum {
    DECIMAL_BASE = 10,
    DIGIT_TILE_BYTES = 0x20,
    DIGIT_TILE_SHIFT = 5,
};

static u32 copy_two_digit_tiles(u32 number, u32 dest) {
    s32 tens = (s32)number / DECIMAL_BASE;
    s32 ones = (s32)number % DECIMAL_BASE;

    if (tens != 0)
        call_CopyByEightWords(A_unk_2031204 + ((u32)tens << DIGIT_TILE_SHIFT), dest, DIGIT_TILE_BYTES);
    dest += DIGIT_TILE_BYTES;

    call_CopyByEightWords(A_unk_2031204 + ((u32)ones << DIGIT_TILE_SHIFT), dest, DIGIT_TILE_BYTES);
    return dest + DIGIT_TILE_BYTES;
}

/* copyTwoDigitNumberTiles_8117B94(r0 = number, r6 = dest) -> r6 */
Next copyTwoDigitNumberTiles_8117B94(void) {
    R6 = copy_two_digit_tiles(R0, R6);
    RETURN_TO_CALLER();
}

/* ── object_dispatchStateHandlerByByte8_8117BC8 ── */
/* register form: dispatches via table at off_8117BDC indexed by a byte from the object at r5+8;
   the targets (sprite_initGuiSlotA_8117BE8, sprite_runSubStateHandlerAndUpdate_8117C4C, object_resetSpriteScaleHandler_8117CCC) have no typed C interface yet */
static void dispatch_handler(void) {
    u32 table = A_off_8117BDC;
    u32 idx = LD8(R5 + 8);
    R0 = LD32(table + idx);
    GUEST_CALL_ADDR(R0);
}

/* object_dispatchStateHandlerByByte8_8117BC8(r5 = handler object) -> r2 r3 r5 r10 r11 */
Next object_dispatchStateHandlerByByte8_8117BC8(void) {
    dispatch_handler();
    RETURN_TO_CALLER();
}

/* ── sprite_initGuiSlotA_8117BE8 ── */
/* register form: calls initGuiSprite_8002770 outside this file, which has no typed C interface yet */
static void call_initGuiSprite_sub_8117BE8(int a1, int a2) {
    R0 = a1; R1 = a2;
    GUEST_CALL(initGuiSprite_8002770);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_sprite_setAnimation_sub_8117BE8(u8 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_sprite_loadAnimationData_sub_8117BE8(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void call_sprite_noShadow_sub_8117BE8(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setSubEntryPaletteBank_800304A outside this file, which has no typed C interface yet */
static void call_sprite_setSubEntryPaletteBank_sub_8117BE8(int bank) {
    R0 = bank;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void call_sprite_setPalette_sub_8117BE8(int pal) {
    R0 = pal;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void call_sprite_setPriority_sub_8117BE8(int prio) {
    R0 = prio;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void call_slotList_storeHalfword_sub_8117BE8(int value) {
    R0 = value;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void call_sprite_setSubRecordFieldA_sub_8117BE8(int value) {
    R0 = value;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: calls sprite_setCoordinates outside this file, which has no typed C interface yet */
static void call_sprite_setCoordinates_sub_8117BE8(int x, int y) {
    R0 = x; R1 = y;
    GUEST_CALL(sprite_setCoordinates);
}

/* register form: calls sprite_runSubStateHandlerAndUpdate_8117C4C outside this file, which has no typed C interface yet */
/* leftover unused: sprite_runSubStateHandlerAndUpdate_8117C4C's r0 (sprite_initGuiSlotA_8117BE8's callers read neither r0 nor the flags) */
static u32 call_postInit(void) {
    R0 = 0;
    GUEST_CALL(sprite_runSubStateHandlerAndUpdate_8117C4C);
    return R0;
}

/* Initialize a GUI sprite record at recordPtr:
 * - write the sprite ID (0x23) and reset its frame counter
 * - assign the sprite to GUI slot 0xa with its shared data table
 * - configure animation, palette, priority, OAM attribute, position
 * - set the state/sub-state bytes, then run the post-init routine
 * Returns r0 from the post-init call (the original's only visible result). */
static u32 initGuiSpriteRecord(u32 recordPtr) {
    ST8(recordPtr, 0x23);                              /* sprite ID */
    call_initGuiSprite_sub_8117BE8(0xa, A_unk_2034B6C);            /* bind to GUI slot + data */
    ST8(recordPtr + 0xC, 0);                           /* reset animation tick */
    call_sprite_setAnimation_sub_8117BE8(0);                       /* start at animation 0 */
    call_sprite_loadAnimationData_sub_8117BE8();                   /* load frame set */
    call_sprite_noShadow_sub_8117BE8();                            /* disable drop shadow */
    call_sprite_setSubEntryPaletteBank_sub_8117BE8(9);             /* palette bank 9 */
    call_sprite_setPalette_sub_8117BE8(0);                         /* palette index 0 */
    call_sprite_setPriority_sub_8117BE8(2);                        /* mid-layer priority */
    call_slotList_storeHalfword_sub_8117BE8(0x170);                /* OAM attr2 (tile+flip) */
    call_sprite_setSubRecordFieldA_sub_8117BE8(0);                 /* clear sub-record field A */
    call_sprite_setCoordinates_sub_8117BE8(0xD4, 0xC);             /* screen position (0xD4,0x0C) */
    ST8(recordPtr + 8, 4);                             /* state byte */
    ST8(recordPtr + 9, 0);                             /* sub-state byte */
    return call_postInit();                            /* post-init → r0, flags */
}

/* sprite_initGuiSlotA_8117BE8(r5 = sprite record pointer) -> r0 */
Next sprite_initGuiSlotA_8117BE8(void) {
    R0 = initGuiSpriteRecord(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_runSubStateHandlerAndUpdate_8117C4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 first, second, result_a, result_b, scratch, sprite; bool z, n, c, v; } call_sprite_update_result_sub_8117C4C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_8117C4C call_sprite_update_sub_8117C4C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_8117C4C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_runSubStateHandlerAndUpdate_8117C4C: run the sprite's current sub-state handler, then the shared
 * sprite_update. The sub-state byte at [r5+9] selects a Thumb handler from
 * the table at 08117C64; the handler is entered with r0 = handler address,
 * r1 = sub-state index and r5 = sprite. It may change r5, r10 and r11, which
 * the following sprite_update call (r5) and this function's caller (r10/r11)
 * still see. */

/* Jump table of Thumb handler addresses (off_8117C60 holds this address). */
#define SUB_STATE_TABLE A_off_8117C64

/* State the sub-state handler leaves behind that later code still needs:
 * the sprite pointer for sprite_update, and the two callee-saved values
 * that this function passes through to its caller untouched. */
struct handler_exit_state {
    u32 sprite;             /* the sprite after the handler */
    u32 callee_saved_a;     /* passed through to the caller */
    u32 callee_saved_b;     /* passed through to the caller */
};

/* Register form: the handler is reached through a code address (mov lr, pc;
 * bx r0 in the original), which no generated wrapper covers. It runs with
 * exactly the entry state the original builds, and the registers it leaves
 * behind are read back out afterwards for the sprite_update call and the
 * caller of sprite_runSubStateHandlerAndUpdate_8117C4C. */
static struct handler_exit_state run_sub_state_handler(u32 sprite) {
    u32 index = LD8(sprite + 9);
    u32 handler = LD32(SUB_STATE_TABLE + index);
    R0 = handler;
    R1 = index;
    R5 = sprite;
    GUEST_CALL_ADDR(handler);
    struct handler_exit_state state = { R5, R10, R11 };
    return state;
}

/* Everything sprite_runSubStateHandlerAndUpdate_8117C4C hands back to its caller. */
struct sub_state_result {
    u32 result_a;
    u32 result_b;
    u32 sprite;
    u32 callee_saved_a;
    u32 callee_saved_b;
};

/* Dispatch the sub-state handler, then run the shared sprite_update on the
 * sprite pointer the handler left behind; sprite_update supplies the first
 * two results and the sprite pointer the caller sees, while the two
 * callee-saved values come straight from the handler. */
static struct sub_state_result sprite_state_tick(u32 sprite) {
    struct handler_exit_state after_handler = run_sub_state_handler(sprite);
    call_sprite_update_result_sub_8117C4C updated = call_sprite_update_sub_8117C4C(after_handler.sprite);
    struct sub_state_result result = {
        updated.result_a, updated.result_b, updated.sprite, after_handler.callee_saved_a, after_handler.callee_saved_b
    };
    return result;
}

/* sprite_runSubStateHandlerAndUpdate_8117C4C(sprite) -> two results, the sprite, two callee-saved values (flags are clobbered) */
Next sprite_runSubStateHandlerAndUpdate_8117C4C(void) {
    struct sub_state_result result = sprite_state_tick(R5);
    R2 = result.result_a;
    R3 = result.result_b;
    R5 = result.sprite;
    R10 = result.callee_saved_a;
    R11 = result.callee_saved_b;
    RETURN_TO_CALLER();
}

/* ── submenu_updateCursorSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_submenu_updateCursorSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_submenu_updateCursorSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_submenu_updateCursorSprite call_sprite_loadAnimationData_submenu_updateCursorSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_submenu_updateCursorSprite){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_submenu_updateCursorSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_submenu_updateCursorSprite;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_submenu_updateCursorSprite call_sprite_getFrameParameters_submenu_updateCursorSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_submenu_updateCursorSprite){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_submenu_drawCursorHighlight_8117CD4_result;
/* register form: generated wrapper: submenu_drawCursorHighlight_8117CD4 has no typed C interface yet */
static inline call_submenu_drawCursorHighlight_8117CD4_result call_submenu_drawCursorHighlight_8117CD4(void) {
    GUEST_CALL(submenu_drawCursorHighlight_8117CD4);
    return (call_submenu_drawCursorHighlight_8117CD4_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Cursor sprite constants. 0x0C is the animation-reset byte in the cursor object. */
#define CURSOR_SPRITE_MARK      0x23
#define CURSOR_ANIM_RESET_OFF   0x0C
#define CURSOR_FRAME_FLAG_MASK  0xC0

/* Marks the cursor sprite. If its animation-reset byte is set, clears it and
 * reloads the animation. Then runs the extra update when the current frame's
 * flag bits are set. Returns the cursor pointer (r5) as the original leaves it. */
static u32 update_cursor_sprite(u32 cursor) {
    ST8(cursor, CURSOR_SPRITE_MARK);

    if (LD8(cursor + CURSOR_ANIM_RESET_OFF) != 0) {
        ST8(cursor + CURSOR_ANIM_RESET_OFF, 0);
        call_sprite_setAnimation_submenu_updateCursorSprite(0, cursor);
        cursor = call_sprite_loadAnimationData_submenu_updateCursorSprite(cursor).r5;
        call_sprite_noShadow_submenu_updateCursorSprite(cursor);
    }

    u32 frame_flags = call_sprite_getFrameParameters_submenu_updateCursorSprite(cursor).r0;
    if (frame_flags & CURSOR_FRAME_FLAG_MASK)
        cursor = call_submenu_drawCursorHighlight_8117CD4().r5;

    return cursor;
}

/* submenu_updateCursorSprite (08117C70): r5 in, r5 out. */
Next submenu_updateCursorSprite(void) {
    R5 = update_cursor_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_playAnim1Once ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sprite_playAnim1Once(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sprite_playAnim1Once;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_playAnim1Once call_sprite_loadAnimationData_sprite_playAnim1Once(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_playAnim1Once){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sprite_playAnim1Once(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_sprite_playAnim1Once;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sprite_playAnim1Once call_sprite_getFrameParameters_sprite_playAnim1Once(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sprite_playAnim1Once){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte offsets inside the sprite object used by this routine. */
#define SPRITE_DONE_OFF      0x0   /* set to 1 when the frame's animation-end bits (0xC0) are seen */
#define SPRITE_ANIM_REQ_OFF  0xC   /* current animation request; 1 means the play-once anim is active */

/* Start the play-once animation (id 1) on a sprite if it is not already active,
 * refresh its frame parameters, and mark the sprite done once the end bits are set. */
static void play_anim1_once(u32 sprite) {
    if (LD8(sprite + SPRITE_ANIM_REQ_OFF) != 1) {
        ST8(sprite + SPRITE_ANIM_REQ_OFF, 1);
        call_sprite_setAnimation_sprite_playAnim1Once(1, sprite);
        call_sprite_loadAnimationData_sprite_playAnim1Once(sprite);
        call_sprite_noShadow_sprite_playAnim1Once(sprite);
    }

    call_sprite_getFrameParameters_result_sprite_playAnim1Once frame = call_sprite_getFrameParameters_sprite_playAnim1Once(sprite);
    if (frame.r0 & 0xC0)
        ST8(sprite + SPRITE_DONE_OFF, 1);
}

/* sprite_playAnim1Once: r5 = sprite object; r5 is preserved, all other clobbers are dead. */
Next sprite_playAnim1Once(void) {
    play_anim1_once(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_drawCursorHighlight_8117CD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_submenu_isOpen_81355D8_result;
/* register form: generated wrapper: submenu_isOpen_81355D8 has no typed C interface yet */
static inline call_submenu_isOpen_81355D8_result call_submenu_isOpen_81355D8(void) {
    GUEST_CALL(submenu_isOpen_81355D8);
    return (call_submenu_isOpen_81355D8_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: submenu_getStateBlockPtr_81312F4 has no typed C interface yet */
static inline u32 call_sub_81312F4(void) {
    GUEST_CALL(submenu_getStateBlockPtr_81312F4);
    return R0;
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool z, n, c, v; } call_sub_812068C_result;
/* register form: generated wrapper: sprite_queueTwoSpritePairs_812068C has no typed C interface yet */
static inline call_sub_812068C_result call_sub_812068C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueTwoSpritePairs_812068C);
    return (call_sub_812068C_result){ R0, R1, R2, R3, R4, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Submenu cursor update. If the submenu is not open (per submenu_isOpen_81355D8),
 * the submenu pointer comes from submenu_getStateBlockPtr_81312F4 instead. The position is the halfword
 * at +0x18 shifted left by 19 and subtracted from 0xC08003. The mode is 0x5140 when
 * the byte at +0x17 equals the halfword at +0x1E, else 0x6140. The result registers
 * and flags are left as the callee sets them. */
static void submenu_update_cursor(void) {
    SubMenu *submenu = G(SubMenu, A_sSubmenu);
    if (!call_submenu_isOpen_81355D8().z)
        submenu = G(SubMenu, call_sub_81312F4());

    u32 position = 0xC08003 - (LDS16((uintptr_t)submenu + 0x18) << 19);

    u32 cursor_index = LD8((uintptr_t)submenu + 0x17);
    u32 compare_value = LD16((uintptr_t)submenu + 0x1E);
    u32 mode = (cursor_index == compare_value) ? 0x5140 : 0x6140;

    call_sub_812068C(cursor_index, mode, position, compare_value);
}

Next submenu_drawCursorHighlight_8117CD4(void) {
    submenu_update_cursor();
    RETURN_TO_CALLER();
}

/* ── entity_setLookupEntryStateFromFlag_8117D10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_getStructFrom2008450_result_entity_setLookupEntryStateFromFlag_8117D10;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_entity_setLookupEntryStateFromFlag_8117D10 call_getStructFrom2008450_entity_setLookupEntryStateFromFlag_8117D10(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_entity_setLookupEntryStateFromFlag_8117D10){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Sets the state byte (+9) of the lookup entry for key to 0 when flag is zero, otherwise 4.
 * Does nothing if the lookup finds no entry. */
static void set_lookup_entry_state(u32 flag, u32 key) {
    call_getStructFrom2008450_result_entity_setLookupEntryStateFromFlag_8117D10 found = call_getStructFrom2008450_entity_setLookupEntryStateFromFlag_8117D10(key);
    if (found.z)
        return;

    u32 entry = found.r1;
    u8 state = (flag == 0) ? 0 : 4;
    ST8(entry + 9, state);
}

/* entity_setLookupEntryStateFromFlag_8117D10(r0 = flag, r1 = key) */
Next entity_setLookupEntryStateFromFlag_8117D10(void) {
    set_lookup_entry_state(R0, R1);
    RETURN_TO_CALLER();
}

/* ── objectStateDispatcher_8117D2C ── */
/* Call the handler the object's state byte selects. The table holds Thumb
 * code addresses, indexed by a byte offset (0, 4, 8). The handler runs with
 * r5 = object and returns to the caller of this routine. */

/* Call a guest code address (Thumb, bit 0 set). Sets lr to the return point in
 * this helper and clobbers the caller's LR, so the caller restores it.
 * register form: a call through a code address needs mov lr, pc; bx rN. */
static void call_guest_handler(u32 handler_addr) {
    GUEST_CALL_ADDR(handler_addr);
}

/* Pick and run the state handler for this object. */
static void run_object_state_handler(u32 object) {
    u32 state_offset = LD8(object + 8);                        /* state index byte */
    u32 handler_addr = LD32(A_off_8117D40 + state_offset);     /* table entry */
    call_guest_handler(handler_addr);
}

/* objectStateDispatcher_8117D2C: 08117D2C-08117D4C THUMB
 *   inputs:  r5 lr
 *   outputs: r2 r3 r5 r10 r11 (left by the handler)
 *   clobbers: nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr
 *   preserved: - */
Next objectStateDispatcher_8117D2C(void) {
    u32 caller_return = LR;     /* the handler's call overwrites LR */
    run_object_state_handler(R5);
    LR = caller_return;         /* restore the return address for the caller */
    RETURN_TO_CALLER();
}

/* ── battleObject_initDmgNumberCounter_8117D4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result call_initGuiSprite_8002770(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_8117D4C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_8117D4C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_8117D4C call_sprite_loadAnimationData_sub_8117D4C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_8117D4C){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result call_sprite_noShadow_sub_8117D4C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result){ R1 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_8117D4C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_sub_8117D4C;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_8117D4C call_sprite_setPriority_8002E14_sub_8117D4C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_8117D4C){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sub_8117D4C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sub_8117D4C;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sub_8117D4C call_sprite_setSubEntryPaletteBank_800304A_sub_8117D4C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sub_8117D4C){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_sub_8117D4C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r3; bool v; } call_sprite_setCoordinates_result_sub_8117D4C;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_sub_8117D4C call_sprite_setCoordinates_sub_8117D4C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_sub_8117D4C){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5, r10, r11; } call_sub_8117DC8_result;
/* register form: generated wrapper: battleObject_dispatchModeHandler_8117DC8 has no typed C interface yet.
 * r4 comes back as it was: battleObject_initDmgNumberCounter_8117D4C, whose last
 * call this is, pushes and pops r4 around it (push {r4,lr} ... pop {r4,pc}) */
static inline call_sub_8117DC8_result call_sub_8117DC8(u32 r5) {
    u32 saved_r4 = R4;
    R5 = r5;
    GUEST_CALL(battleObject_dispatchModeHandler_8117DC8);
    R4 = saved_r4;
    return (call_sub_8117DC8_result){ R2, R3, R5, R10, R11 };
}

/* off_8117DB4: two u32 palette-VRAM base pointers (0x90, 0xC0) indexed by
 * the player-slot byte at obj+3.  byte_8117DC4: four palette-bank numbers
 * (2, 3, 4, 0) likewise indexed by slot. */

/* Initialize and position one link/select portrait sprite.
 * obj (r5 on entry) is the sprite control block:
 *   +0  graphics ID byte
 *   +3  player slot (0–3)
 *   +4  current animation frame
 *   +8  animation state
 *   +0xC derived sub-record field (frame + 5)
 * Returns the registers produced by the final battleObject_dispatchModeHandler_8117DC8 call. */
static call_sub_8117DC8_result init_link_portrait(u32 obj) {
    ST8(obj, 0x23);

    call_initGuiSprite_8002770(0x61, A_unk_20251B0, obj);

    u32 frameVal = LD8(obj + 4) + 5;
    ST8(obj + 0xC, frameVal);

    call_sprite_setAnimation_sub_8117D4C(frameVal, obj);
    call_sprite_loadAnimationData_sub_8117D4C(obj);
    call_sprite_noShadow_sub_8117D4C(obj);
    call_sprite_setPalette_sub_8117D4C(0, obj);
    call_sprite_setPriority_8002E14_sub_8117D4C(2, obj);

    u8 slot = LD8(obj + 3);

    /* Select palette base by slot from the word table at off_8117DB4. */
    u32 palBase = LD32(A_off_8117DB4 + slot * 4);
    call_slotList_storeHalfwordAndClearField_800306C_sub_8117D4C(palBase, obj);

    /* Palette bank for this slot from the byte table at byte_8117DC4. */
    u32 palBank = LD8(A_byte_8117DC4 + slot);
    call_sprite_setSubEntryPaletteBank_800304A_sub_8117D4C(palBank, obj);

    call_sprite_setSubRecordFieldA_8003060_sub_8117D4C(3, obj);

    /* X = 0x78 fixed; Y = 0x28 + slot * 0x20 (four rows, 32 px apart). */
    call_sprite_setCoordinates_sub_8117D4C(0x78, 0x28 + slot * 0x20, obj);

    ST8(obj + 8, 4);

    return call_sub_8117DC8(obj);
}

/* battleObject_initDmgNumberCounter_8117D4C(r5 = sprite control block) -> r2 r3 r5 r10 r11 */
Next battleObject_initDmgNumberCounter_8117D4C(void) {
    call_sub_8117DC8_result res = init_link_portrait(R5);
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchModeHandler_8117DC8 ── */
/* Dispatch the battle-object's mode handler: the jump table at off_8117DDC is
 * indexed by (byte at [r5+5] << 2); its entry is the handler's Thumb address.
 * The call is a tail call, so r2/r3/r5/r10/r11 are whatever the handler leaves. */

/* register form: no generated wrapper covers this call — the target address is
 * loaded from the jump table (mov lr, pc; bx r0), so the helper must place R0
 * and R1 itself and GUEST_CALL_ADDR the loaded address. */
static void call_mode_handler(u32 object_ptr)
{
    u32 mode    = LD8(object_ptr + 5);
    u32 index   = mode << 2;                 /* shift the mode byte, as the lsl does */
    u32 handler = LD32(A_off_8117DDC + index);

    R0 = handler;                            /* callee sees the entry (bx r0) in r0 */
    R1 = index;                              /* and the shifted mode byte in r1 */
    GUEST_CALL_ADDR(handler);
}

Next battleObject_dispatchModeHandler_8117DC8(void) {
    call_mode_handler(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_updateSprites ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_submenu_updateSprites;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_submenu_updateSprites call_sprite_update_submenu_updateSprites(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_submenu_updateSprites){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* submenu_updateSprites: 08117DE0-08117E20 THUMB, bn6f asm32.s:20879
 *   inputs:  r5 lr
 *   outputs: r2 r3 r5 r10 r11
 *   clobbers (unused by callers): nz c v r0 r1 r4 r6 r8 r9 r12 lr
 *   preserved: r7
 *
 * Refreshes the sprites of the current submenu. sSubmenu selects the mode:
 * mode 8 runs the generic sprite update; any other mode calls the handler
 * stored in off_8117E00 at the byte offset held in sSubmenu. */

#define SUBMENU_MODE_SPRITE_UPDATE  8
#define SUBMENU_MODE_OFFSET         1   /* sSubmenu.jo_01 */
#define SUBMENU_HANDLER_OFFSET      2   /* sSubmenu.unk_02: byte offset into the handler table */

/* register form: sprite_update expects r7 = &sSubmenu; r7 is restored afterwards. */
static void call_sprite_update_for_submenu(u32 r5) {
    u32 saved_r7 = R7;
    R7 = A_sSubmenu;
    call_sprite_update_submenu_updateSprites(r5);
    R7 = saved_r7;
}

/* register form: the handler is reached through a code address (mov lr, pc; bx r0),
 * with r0 = its address, r1 = the table offset and r7 = &sSubmenu; r7 is restored afterwards. */
static void call_submenu_handler_submenu_updateSprites(u32 handler_addr, u32 table_offset) {
    u32 saved_r7 = R7;
    R0 = handler_addr;
    R1 = table_offset;
    R7 = A_sSubmenu;
    GUEST_CALL_ADDR(handler_addr);
    R7 = saved_r7;
}

static void update_submenu_sprites(u32 r5) {
    u32 mode = LD8(A_sSubmenu + SUBMENU_MODE_OFFSET);
    if (mode == SUBMENU_MODE_SPRITE_UPDATE) {
        call_sprite_update_for_submenu(r5);
        return;
    }

    /* Otherwise fetch the per-state handler from the table and call it. */
    u32 table_offset = LD8(A_sSubmenu + SUBMENU_HANDLER_OFFSET);
    u32 handler_addr = LD32(A_off_8117E00 + table_offset);
    call_submenu_handler_submenu_updateSprites(handler_addr, table_offset);
}

/* submenu_updateSprites: no results are computed here; the callee leaves r2 r3 r5 in place. */
Next submenu_updateSprites(void) {
    update_submenu_sprites(R5);
    RETURN_TO_CALLER();
}

/* ── battle_refreshObjectSprite_8117E20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_refreshObjectSprite_8117E20(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_refreshObjectSprite_8117E20;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_refreshObjectSprite_8117E20 call_sprite_loadAnimationData_battle_refreshObjectSprite_8117E20(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_refreshObjectSprite_8117E20){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_refreshObjectSprite_8117E20(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_battle_refreshObjectSprite_8117E20;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_refreshObjectSprite_8117E20 call_sprite_update_battle_refreshObjectSprite_8117E20(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_refreshObjectSprite_8117E20){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_refreshObjectSprite_8117E20: 08117E20-08117E60 THUMB, bn6f asm32.s:20914
 *
 * Refreshes a battle object's sprite animation. The object's animation id is
 * at +4, and the id last applied is cached at +0xC. The id is offset by 5 when
 * the byte at +3 differs from the owner's byte at +0xD. When the id changes,
 * the new id is cached and the sprite's animation, data, and shadow are
 * reloaded. The sprite is then updated. */
static void battle_refresh_object_sprite(u32 obj, u32 owner) {
    u32 anim;

    if (LD8(owner + 0xD) == LD8(obj + 3))
        anim = LD8(obj + 4);
    else
        anim = LD8(obj + 4) + 5;

    if (anim != LD8(obj + 0xC)) {
        ST8(obj + 0xC, anim);
        call_sprite_setAnimation_battle_refreshObjectSprite_8117E20(anim, obj);
        /* loadAnimationData returns its own r5, which later calls use. */
        obj = call_sprite_loadAnimationData_battle_refreshObjectSprite_8117E20(obj).r5;
        call_sprite_noShadow_battle_refreshObjectSprite_8117E20(obj);
    }

    call_sprite_update_battle_refreshObjectSprite_8117E20(obj);
}

/* sub_8117E20(r5 = object, r7 = owner) -> r2 r3 r5 (left by sprite_update) */
Next battle_refreshObjectSprite_8117E20(void) {
    battle_refresh_object_sprite(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sprite_pickAnimByOwnerFacing_8117E60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_8117E60(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_8117E60;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_8117E60 call_sprite_loadAnimationData_sub_8117E60(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_8117E60){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sub_8117E60(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sub_8117E60;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_8117E60 call_sprite_update_sub_8117E60(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_8117E60){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Local offsets used by the animation selector. Names describe their role in this
 * routine; they are not game-wide field names. */
#define ANIM_OWNER_STATE_OFS      0x0D   /* owner byte: state, bit 1 matched against sprite key */
#define ANIM_OWNER_FLAG_OFS       0x21   /* owner byte: nonzero adds 1 to the animation index */
#define ANIM_SPRITE_KEY_OFS       0x03   /* sprite byte: must equal owner state >> 1 */
#define ANIM_SPRITE_BASE_OFS      0x04   /* sprite byte: base animation index */
#define ANIM_SPRITE_CURRENT_OFS   0x0C   /* sprite byte: currently playing animation */

/* Picks the sprite's animation index from its owner's state and reloads the
 * animation when the index changes, then runs the per-frame sprite update.
 * sprite = r5 (sprite object), owner = r7 (owning object). */
static void update_sprite_animation(u32 sprite, u32 owner) {
    u32 ownerState = LD8(owner + ANIM_OWNER_STATE_OFS);
    u32 baseAnim = LD8(sprite + ANIM_SPRITE_BASE_OFS);
    u32 anim;

    if ((ownerState >> 1) == LD8(sprite + ANIM_SPRITE_KEY_OFS)) {
        /* Matching key: add 1 unless the state is 0 or 2. */
        anim = baseAnim;
        if (ownerState != 0 && ownerState != 2)
            anim += 1;
    } else {
        /* Other key: add 1 for states >= 2 with the owner flag set, then add 5. */
        anim = baseAnim;
        if (ownerState >= 2 && LD8(owner + ANIM_OWNER_FLAG_OFS) != 0)
            anim += 1;
        anim += 5;
    }

    /* Reload only when the animation actually changes. */
    if (anim != LD8(sprite + ANIM_SPRITE_CURRENT_OFS)) {
        ST8(sprite + ANIM_SPRITE_CURRENT_OFS, anim);
        call_sprite_setAnimation_sub_8117E60(anim, sprite);
        call_sprite_loadAnimationData_sub_8117E60(sprite);
        call_sprite_noShadow_sub_8117E60(sprite);
    }

    call_sprite_update_sub_8117E60(sprite);
}

/* sprite_pickAnimByOwnerFacing_8117E60(r5 = sprite, r7 = owner); outputs are left by the callees */
Next sprite_pickAnimByOwnerFacing_8117E60(void) {
    update_sprite_animation(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpInit_8117EE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_battleObject_beastSpInit_8117EE8;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_battleObject_beastSpInit_8117EE8 call_initGuiSprite_8002770_battleObject_beastSpInit_8117EE8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_battleObject_beastSpInit_8117EE8){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_beastSpInit_8117EE8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_beastSpInit_8117EE8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_beastSpInit_8117EE8 call_sprite_loadAnimationData_battleObject_beastSpInit_8117EE8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_beastSpInit_8117EE8){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_beastSpInit_8117EE8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_battleObject_beastSpInit_8117EE8;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_beastSpInit_8117EE8 call_sprite_setPriority_8002E14_battleObject_beastSpInit_8117EE8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_beastSpInit_8117EE8){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battleObject_beastSpInit_8117EE8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battleObject_beastSpInit_8117EE8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setCoordinates_result_battleObject_beastSpInit_8117EE8;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_battleObject_beastSpInit_8117EE8 call_sprite_setCoordinates_battleObject_beastSpInit_8117EE8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_battleObject_beastSpInit_8117EE8){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5, r10, r11; } call_battleObject_beastSpDispatchAction_8117F78_result;
/* register form: generated wrapper: battleObject_beastSpDispatchAction_8117F78 has no typed C interface yet */
static inline call_battleObject_beastSpDispatchAction_8117F78_result call_battleObject_beastSpDispatchAction_8117F78(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_beastSpDispatchAction_8117F78);
    return (call_battleObject_beastSpDispatchAction_8117F78_result){ R2, R3, R5, R10, R11 };
}

/* Initialize the beast-slot battle cursor sprite:
 * set type, load GUI sprite 0x11, configure animation/shadow/priority,
 * write slot row-pointer and sub-record, set 8-bit fields,
 * look up X-coordinate from table, store position,
 * then chain to beastSpDispatchAction which produces the output registers. */
static void init_beast_sp_cursor(u32 sprite) {
    /* byte 0 of the sprite record: slot type 0x23 */
    ST8(sprite, 0x23);

    /* Load GUI sprite 0x11 from palette table unk_201DD70 */
    call_initGuiSprite_8002770_battleObject_beastSpInit_8117EE8(0x11, A_unk_201DD70, sprite);

    /* Animation: index 0 */
    call_sprite_setAnimation_battleObject_beastSpInit_8117EE8(0, sprite);
    call_sprite_loadAnimationData_battleObject_beastSpInit_8117EE8(sprite);
    call_sprite_noShadow_battleObject_beastSpInit_8117EE8(sprite);
    call_sprite_setPriority_8002E14_battleObject_beastSpInit_8117EE8(3, sprite);

    /* Slot list: pick the row pointer indexed by the sprite's slot number (byte at +4).
     * off_8117F44 is a table of seven u32 entries (0x180, 0x140, ... 0x0). */
    u32 slot_num = LD8(sprite + 4);
    u32 row_ptr = LD32(A_off_8117F44 + (slot_num << 2));
    call_slotList_storeHalfwordAndClearField_800306C_battleObject_beastSpInit_8117EE8(row_ptr, sprite);

    /* Sub-record field A = 3 */
    call_sprite_setSubRecordFieldA_8003060_battleObject_beastSpInit_8117EE8(3, sprite);

    /* Fixed byte fields at +8, +9, +0xA */
    ST8(sprite + 8, 4);
    ST8(sprite + 9, 0);
    ST8(sprite + 0xA, 0);

    /* X coordinate from byte_8117F68 (a table of s16 values indexed by slot_num*2),
     * stored at sprite+0x14 and passed as the X argument to setCoordinates.
     * Y (r0) is fixed at 0xB8. */
    u32 x_val = LD16(A_byte_8117F68 + (slot_num << 1));
    ST16(sprite + 0x14, x_val);
    call_sprite_setCoordinates_battleObject_beastSpInit_8117EE8(0xB8, x_val, sprite);

    /* Chain into the per-frame dispatch routine; its wrapper leaves
     * R2, R3, R5, R10, R11 set for our output contract. */
    call_battleObject_beastSpDispatchAction_8117F78(sprite);
}

/* battleObject_beastSpInit_8117EE8(r5 = sprite, r10 preserved through dispatch) -> r2 r3 r5 r10 r11 */
Next battleObject_beastSpInit_8117EE8(void) {
    init_beast_sp_cursor(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_refreshRowState_8117F9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void update_submenu_entry_state(u32 entry);
/* generated wrapper: sub_8118104 calls its typed function update_submenu_entry_state directly (C values, no guest registers) */
static inline void call_sub_8118104(u32 entry) {
    update_submenu_entry_state(entry);
}

typedef struct { u32 r5, r10, r11; } call_submenu_renderEntryText_result;
/* register form: generated wrapper: submenu_renderEntryText has no typed C interface yet */
static inline call_submenu_renderEntryText_result call_submenu_renderEntryText(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_renderEntryText);
    return (call_submenu_renderEntryText_result){ R5, R10, R11 };
}

typedef struct { u32 r5; } call_submenu_applySpriteParamForRow_result;
/* register form: generated wrapper: submenu_applySpriteParamForRow has no typed C interface yet */
static inline call_submenu_applySpriteParamForRow_result call_submenu_applySpriteParamForRow(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_applySpriteParamForRow);
    return (call_submenu_applySpriteParamForRow_result){ R5 };
}

typedef struct { u32 r5; } call_battleObject_setBeastOutPhaseAndSprite_81182A4_result_sub_8117F9C;
/* register form: generated wrapper: battleObject_setBeastOutPhaseAndSprite_81182A4 has no typed C interface yet */
static inline call_battleObject_setBeastOutPhaseAndSprite_81182A4_result_sub_8117F9C call_battleObject_setBeastOutPhaseAndSprite_81182A4_sub_8117F9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_setBeastOutPhaseAndSprite_81182A4);
    return (call_battleObject_setBeastOutPhaseAndSprite_81182A4_result_sub_8117F9C){ R5 };
}

/* Register results of the submenu refresh: the outputs the adapter writes back. */
typedef struct {
    u32 r5;
    u32 r10;
    u32 r11;
} SubmenuRegs;

/* Refresh one submenu row whose state byte is at +0xA.
 * If the row is idle (state 0), mark it as state 4 and stop.
 * Otherwise run the row refresh chain, then set the row's phase byte (+0x9) to 4
 * and clear the state byte (+0xA). r10 and r11 are left unchanged on the idle path. */
static SubmenuRegs refresh_menu_row_state(u32 row, u32 r10, u32 r11) {
    SubmenuRegs out = { row, r10, r11 };

    if (LD8(row + 0xA) == 0) {
        ST8(row + 0xA, 4);
        return out;
    }

    call_sub_8118104(row);

    /* renderEntryText also yields r10 and r11 for the caller */
    call_submenu_renderEntryText_result entry = call_submenu_renderEntryText(row);
    out.r10 = entry.r10;
    out.r11 = entry.r11;
    row = entry.r5;

    row = call_submenu_applySpriteParamForRow(row).r5;
    row = call_battleObject_setBeastOutPhaseAndSprite_81182A4_sub_8117F9C(row).r5;

    ST8(row + 0x9, 4);
    ST8(row + 0xA, 0);

    out.r5 = row;
    return out;
}

/* submenu_refreshRowState_8117F9C(r5, r10, lr) -> r5, r10, r11 */
Next submenu_refreshRowState_8117F9C(void) {
    SubmenuRegs regs = refresh_menu_row_state(R5, R10, R11);
    R5 = regs.r5;
    R10 = regs.r10;
    R11 = regs.r11;
    RETURN_TO_CALLER();
}

/* ── battle_beastsp_dispatchToPhaseHandler_8117FC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_getCurStateRowPtr_8118314 has no typed C interface yet */
static inline u32 call_battleObject_getCurStateRowPtr_8118314_battle_beastsp_dispatchToPhaseHandler_8117FC4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_getCurStateRowPtr_8118314);
    return R0;
}

/* Call the phase handler whose code address came from the jump table.
 * The table entry already has the Thumb bit set, so GUEST_CALL_ADDR can use it directly.
 * R5 still holds the battle object, which the handler reads. */
/* register form: calls a code address from a jump table; no wrapper covers it */
static void call_beastsp_phase_handler(u32 handler_address) {
    GUEST_CALL_ADDR(handler_address);
}

/* Run the handler for the object's current phase, then copy its 16-bit
 * value (object + 0x14) into the current state row (+0xE).
 * The phase byte at +0xA is a byte offset into the handler table, not an index. */
static void beastsp_dispatch_to_phase_handler(u32 obj) {
    u8 phase = LD8(obj + 0xA);
    u32 handler = LD32(A_off_8117FE0 + phase);

    call_beastsp_phase_handler(handler);

    u32 state_row = call_battleObject_getCurStateRowPtr_8118314_battle_beastsp_dispatchToPhaseHandler_8117FC4(obj);
    u16 value = LD16(obj + 0x14);
    ST16(state_row + 0xE, value);
}

/* battle_beastsp_dispatchToPhaseHandler_8117FC4: r5 = battle object -> r5, r10, r11 unchanged */
Next battle_beastsp_dispatchToPhaseHandler_8117FC4(void) {
    beastsp_dispatch_to_phase_handler(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearBeastOutSubmenuFlag_8117FF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_battleObject_setBeastOutPhaseAndSprite_81182A4_result;
/* register form: generated wrapper: battleObject_setBeastOutPhaseAndSprite_81182A4 has no typed C interface yet */
static inline call_battleObject_setBeastOutPhaseAndSprite_81182A4_result call_battleObject_setBeastOutPhaseAndSprite_81182A4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_setBeastOutPhaseAndSprite_81182A4);
    return (call_battleObject_setBeastOutPhaseAndSprite_81182A4_result){ R5 };
}

/* Clears sSubmenu's beast-out flag once the battle object's beast-out state has
 * advanced past phase 0. Returns the battle object pointer, which the original
 * leaves in r5. */
static u32 clear_beast_out_submenu_flag(u32 battleObject) {
    u32 obj = call_battleObject_setBeastOutPhaseAndSprite_81182A4(battleObject).r5;

    /* Byte at +0xA of the object is zero only in the final phase. */
    if (LD8(obj + 0xA) == 0)
        ST8(A_sSubmenu + 0xD, 0);

    return obj;
}

/* battleObject_clearBeastOutSubmenuFlag_8117FF8(r5 = battle object) -> r5 */
Next battleObject_clearBeastOutSubmenuFlag_8117FF8(void) {
    R5 = clear_beast_out_submenu_flag(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastSpStepHalfwayToTarget_811800C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 step_halfway_to_target(u32 current, u32 target);
/* generated wrapper: calc_stepHalfwayToTarget_8118320 calls its typed function step_halfway_to_target directly (C values, no guest registers) */
static inline u32 call_calc_stepHalfwayToTarget_8118320_sub_811800C(u32 current, u32 target) {
    return step_halfway_to_target(current, target);
}

/* Field offsets in the r5 work struct, named for their use here */
#define OFS_STATE    0x0A  /* u8 */
#define OFS_TIMER    0x12  /* u16, presumably a delay for the next state */
#define OFS_CURRENT  0x14  /* s16 */
#define OFS_TARGET   0x16  /* s16 */

/* Ease the current value halfway toward its target; once it arrives,
 * switch to state 8 and set the halfword at 0x12 to 2. */
static void ease_toward_target(u32 work) {
    s32 target = LDS16(work + OFS_TARGET);
    s32 current = LDS16(work + OFS_CURRENT);

    ST16(work + OFS_CURRENT, call_calc_stepHalfwayToTarget_8118320_sub_811800C(target, current));

    if (LDS16(work + OFS_TARGET) == LDS16(work + OFS_CURRENT)) {
        ST8(work + OFS_STATE, 8);
        ST16(work + OFS_TIMER, 2);
    }
}

/* battle_beastSpStepHalfwayToTarget_811800C(r5 = work struct) */
Next battle_beastSpStepHalfwayToTarget_811800C(void) {
    ease_toward_target(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_reset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void update_submenu_entry_state(u32 entry);
/* generated wrapper: sub_8118104 calls its typed function update_submenu_entry_state directly (C values, no guest registers) */
static inline void call_sub_8118104_submenu_reset(u32 entry) {
    update_submenu_entry_state(entry);
}

typedef struct { u32 r5, r10, r11; } call_submenu_renderEntryText_result_submenu_reset;
/* register form: generated wrapper: submenu_renderEntryText has no typed C interface yet */
static inline call_submenu_renderEntryText_result_submenu_reset call_submenu_renderEntryText_submenu_reset(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_renderEntryText);
    return (call_submenu_renderEntryText_result_submenu_reset){ R5, R10, R11 };
}

typedef struct { u32 r5; } call_submenu_applySpriteParamForRow_result_submenu_reset;
/* register form: generated wrapper: submenu_applySpriteParamForRow has no typed C interface yet */
static inline call_submenu_applySpriteParamForRow_result_submenu_reset call_submenu_applySpriteParamForRow_submenu_reset(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_applySpriteParamForRow);
    return (call_submenu_applySpriteParamForRow_result_submenu_reset){ R5 };
}

/* Clears the submenu's byte at +0x0A and the global sSubmenu byte at +0x0C,
 * and runs the three submenu setup steps in between.
 * Returns r5, r10 and r11 as the original leaves them. */
typedef struct {
    u32 r5;
    u32 r10;
    u32 r11;
} SubmenuResetResult;

static SubmenuResetResult reset_submenu(u32 submenu) {
    SubmenuResetResult out;

    ST8(submenu + 0xA, 0);
    call_sub_8118104_submenu_reset(submenu);

    /* renderEntryText also yields r10 and r11 for the caller */
    call_submenu_renderEntryText_result_submenu_reset render = call_submenu_renderEntryText_submenu_reset(submenu);
    call_submenu_applySpriteParamForRow_result_submenu_reset sprite = call_submenu_applySpriteParamForRow_submenu_reset(render.r5);

    ST8(A_sSubmenu + 0xC, 0);

    out.r5 = sprite.r5;
    out.r10 = render.r10;
    out.r11 = render.r11;
    return out;
}

/* submenu_reset: r5 r10 lr -> r5 r10 r11 */
Next submenu_reset(void) {
    SubmenuResetResult res = reset_submenu(R5);
    R5 = res.r5;
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── sub_8118104 ── */
/* Sets the state byte of one submenu entry at `entry` (the original's r5).
 * Uses sSubmenu.unk_24 (0x24), sSubmenu.unk_1E (0x1E) and the entry's byte at +4.
 * Writes 0x23 or 1 to the entry's state byte. */
void update_submenu_entry_state(u32 entry) {
    SubMenu *submenu = G(SubMenu, A_sSubmenu);
    u32 offset = LD8(entry + 4);
    u32 step = (LD16((uintptr_t)submenu + 0x24) != 0) ? 1 : 0;

    /* Too little room on either side: state 1. */
    if ((step + offset) < 2) {
        ST8(entry, 1);
        return;
    }

    /* Compare the unclamped position against the limit at unk_1E. */
    s32 position = (s32)LD16((uintptr_t)submenu + 0x24) + (s32)offset - 2;
    s32 limit = LD16((uintptr_t)submenu + 0x1E);
    if (position < limit)
        ST8(entry, 0x23);
    else
        ST8(entry, 1);
}

/* sub_8118104(r5 = entry) -> no results; writes the entry's state byte. */
Next sub_8118104(void) {
    update_submenu_entry_state(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_renderEntryText ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){ R2, R3, R8, R9, R10, R11, R12 };
}

/* Guest registers submenu_renderEntryText hands back. The original pops r4-r7
 * from the stack, so the entry values are returned on every path. r10 and r11
 * are returned as computed (entry values on the early-out paths). */
typedef struct {
    u32 r4, r5, r6, r7, r10, r11;
} SubmenuEntryTextRegs;

/* Draws the text of one submenu entry.
 * entry   = r5, the submenu entry pointer
 * toolkit = r10, the toolkit pointer
 * r4_in, r6_in, r7_in, r11_in = values on entry, returned unchanged
 * unless the text renderer runs and sets r10/r11. Does nothing if the entry index is out of range. */
static SubmenuEntryTextRegs submenu_render_entry_text(u32 r4_in, u32 entry, u32 r6_in,
                                                      u32 r7_in, u32 toolkit, u32 r11_in) {
    SubmenuEntryTextRegs out = { r4_in, entry, r6_in, r7_in, toolkit, r11_in };

    /* index = sSubmenu.unk_24 + entry->byte_4 - 2; skip if negative or past unk_1E */
    s32 index = (s32)LD16(A_sSubmenu + 0x24) + (s32)LD8(entry + 4) - 2;
    if (index < 0 || index >= (s32)LD16(A_sSubmenu + 0x1E))
        return out;

    /* Each slot is two halfwords: an id and a second value. */
    u32 slot_addr = A_word_201DA80 + ((u32)index << 2);
    u32 id = LD16(slot_addr);

    u32 second_half;   /* stored into the toolkit's buffer */
    u32 kind;          /* stored into entry+0xE */
    if (id == 0x14C) {
        kind = 4;
        second_half = id;
    } else {
        second_half = LD16(slot_addr + 2);
        kind = (second_half != 0) ? 0 : 2;
    }
    ST8(entry + 0xE, kind);
    ST32(LD32(toolkit + oToolkit_Unk200a220_Ptr) + 8, second_half);

    /* Text index: (id - 0x90) / 4, logical shift as in the original */
    u32 text_index = ((u32)LD16(slot_addr) - 0x90) >> 2;

    /* Per-entry buffer and layout config, indexed by entry->byte_4 * 4 */
    u32 table_off = (u32)LD8(entry + 4) << 2;
    u32 buffer_addr = LD32(A_off_811819C + table_off);
    u32 layout_cfg = LD32(A_byte_81181C0 + table_off);

    call_renderTextGfx_8045F8C_result gfx = call_renderTextGfx_8045F8C(
        A_TextScript873EA50, text_index, buffer_addr, layout_cfg,
        8, 1, A_dword_86B7AE0, 0);
    out.r10 = gfx.r10;
    out.r11 = gfx.r11;
    return out;
}

/* The renderer call clobbers r4-r7 with its own arguments, so the adapter
 * writes back the values the original restores from its stack frame. */
Next submenu_renderEntryText(void) {
    SubmenuEntryTextRegs regs = submenu_render_entry_text(R4, R5, R6, R7, R10, R11);
    R4 = regs.r4; R5 = regs.r5; R6 = regs.r6; R7 = regs.r7;
    R10 = regs.r10; R11 = regs.r11;
    RETURN_TO_CALLER();
}

/* ── submenu_applySpriteParamForRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setUnk0x2c_result_submenu_applySpriteParamForRow;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result_submenu_applySpriteParamForRow call_sprite_setUnk0x2c_submenu_applySpriteParamForRow(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result_submenu_applySpriteParamForRow){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Applies the sprite parameter for the submenu row at the object's row offset.
 * Row = sSubmenu base row (unk_24) + object row byte (+4) - 2. Rows that are negative
 * or at/after the submenu row count (unk_1E) are skipped. Returns object unchanged. */
static u32 submenu_applyRowSpriteParam(u32 object) {
    s32 row = (s32)(LD16(A_sSubmenu + 0x24) + LD8(object + 4)) - 2;
    if (row < 0)
        return object;
    if (row >= (s32)LD16(A_sSubmenu + 0x1E))
        return object;

    /* word_201DA80 is an array of 4-byte entries; the u16 at +2 indexes byte_811820C
     * as a table of u32 sprite parameters. */
    u32 entry = A_word_201DA80 + ((u32)row << 2);
    u32 paramIndex = (u32)LD16(entry + 2) << 2;
    u32 spriteParam = LD32(A_byte_811820C + paramIndex);

    call_sprite_setUnk0x2c_submenu_applySpriteParamForRow(spriteParam, object);
    return object;
}

/* submenu_applySpriteParamForRow(r5 = object) -> r5 (unchanged) */
Next submenu_applySpriteParamForRow(void) {
    R5 = submenu_applyRowSpriteParam(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_updateChipPalette_8118234 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_submenu_updateChipPalette_8118234;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_submenu_updateChipPalette_8118234 call_sprite_setSubEntryPaletteBank_800304A_submenu_updateChipPalette_8118234(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_submenu_updateChipPalette_8118234){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_submenu_updateChipPalette_8118234(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* submenu_updateChipPalette_8118234: 08118234-081182A4 THUMB, bn6f asm32.s:21479
 *
 * Refreshes the palette of one chip entry in the chip-select submenu. While the
 * cursor sits on this chip, the chip's palette animates through the frame table
 * at byte_811829C. Each 4-byte row holds: [0] palette bank, [1] palette index,
 * [2] next row index, [3] next row frame count.
 */

#define SUBMENU_PHASE          0x02  /* sSubmenu byte: menu phase */
#define SUBMENU_PHASE_CHIP_PAL 4     /* phase in which chip palettes animate */
#define SUBMENU_CURSOR_ID      0x20  /* sSubmenu halfword: cursor item id */

#define CHIP_FLAGS             0x00  /* byte: bit 6 is cleared on every update */
#define CHIP_FLAG_BIT6         0x40
#define CHIP_ITEM_ID           0x04  /* byte: compared with cursor id + 2 */
#define CHIP_ANIM_INDEX        0x0C  /* byte: current row of the frame table */
#define CHIP_ANIM_COUNTER      0x0D  /* byte: frames left on the current row */
#define CHIP_PALETTE_BASE      0x0E  /* byte: first palette slot of the chip */

#define FRAME_ROW_BYTES        4     /* bytes per row of the frame table */

static void submenu_updateChipPalette(u32 chip) {
    /* Highlighted: the cursor is on this chip and the menu is in chip-palette phase. */
    bool highlighted =
        LD8(A_sSubmenu + SUBMENU_PHASE) == SUBMENU_PHASE_CHIP_PAL &&
        (u32)LD16(A_sSubmenu + SUBMENU_CURSOR_ID) + 2 == LD8(chip + CHIP_ITEM_ID);

    u32 palBank = 10;   /* default palette bank */
    u32 palIndex = 1;   /* default palette index */

    /* Clear the hold bit on every update. */
    ST8(chip + CHIP_FLAGS, (u8)(LD8(chip + CHIP_FLAGS) & ~CHIP_FLAG_BIT6));

    if (highlighted) {
        /* Step the palette animation. */
        u32 row = A_byte_811829C + LD8(chip + CHIP_ANIM_INDEX) * FRAME_ROW_BYTES;
        palBank = LD8(row);
        palIndex = LD8(row + 1);

        u8 counter = LD8(chip + CHIP_ANIM_COUNTER);
        ST8(chip + CHIP_ANIM_COUNTER, (u8)(counter - 1));

        /* Counter ran out: advance to the next row of the frame table. */
        if (counter == 0) {
            ST8(chip + CHIP_ANIM_INDEX, LD8(row + 2));
            ST8(chip + CHIP_ANIM_COUNTER, LD8(row + 3));
        }
    }

    /* Apply the bank and palette, offset by the chip's base palette slot. */
    call_sprite_setSubEntryPaletteBank_800304A_submenu_updateChipPalette_8118234(
        palBank + (LD8(chip + CHIP_PALETTE_BASE) >> 1), chip);
    call_sprite_setPalette_submenu_updateChipPalette_8118234(palIndex + LD8(chip + CHIP_PALETTE_BASE), chip);
}

Next submenu_updateChipPalette_8118234(void) {
    submenu_updateChipPalette(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_setBeastOutPhaseAndSprite_81182A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_getCurStateRowPtr_8118314 has no typed C interface yet */
static inline u32 call_battleObject_getCurStateRowPtr_8118314(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_getCurStateRowPtr_8118314);
    return R0;
}

typedef struct { u32 r5, r7; } call_sprite_makeScalable_result;
/* register form: generated wrapper: sprite_makeScalable has no typed C interface yet */
static inline call_sprite_makeScalable_result call_sprite_makeScalable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeScalable);
    return (call_sprite_makeScalable_result){ R5, R7 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_sprite_setScaleParameters_result;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result call_sprite_setScaleParameters(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result){ R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setUnk0x2c_result_battleObject_setBeastOutPhaseAndSprite_81182A4;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result_battleObject_setBeastOutPhaseAndSprite_81182A4 call_sprite_setUnk0x2c_battleObject_setBeastOutPhaseAndSprite_81182A4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result_battleObject_setBeastOutPhaseAndSprite_81182A4){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_setBeastOutPhaseAndSprite_81182A4: sets the battle object's beast-out
 * sprite values and phase from the current state row and the sSubmenu selection. */
static void set_beast_out_phase_and_sprite(u32 obj) {
    u32 row = call_battleObject_getCurStateRowPtr_8118314(obj);
    u32 submenu_state = LD8(A_sSubmenu + 0xC);
    u32 phase = 0;

    if (submenu_state == 0x10) {
        /* Copy the row's halfword at +0x0E into the object's +0x14 slot. */
        ST16(obj + 0x14, LD16(row + 0xE));
        phase = 0x14;
    } else if (submenu_state != 0) {
        s32 pos = LDS16(row + 0xE);

        ST16(row + 0xC, 0xB8);
        ST16(obj + 0x10, pos);
        ST16(obj + 0x14, pos);

        if (submenu_state == 0xC) {
            /* Scalable sprite: set up scaling, then a fixed unk_0x2C value. */
            obj = call_sprite_makeScalable(obj).r5;
            ST16(obj + 0x12, 0x40);
            obj = call_sprite_setScaleParameters(0, 0x40, 0x40, obj).r5;
            call_sprite_setUnk0x2c_battleObject_setBeastOutPhaseAndSprite_81182A4(~(0xFCu << 24), obj);
            phase = 0xC;
        } else {
            /* Other states: offset from the table entry selected by the state. */
            ST16(obj + 0x16, pos + LD32(A_byte_8118304 + submenu_state));
            phase = 4;
        }
    }

    ST8(obj + 0xA, phase);
}

Next battleObject_setBeastOutPhaseAndSprite_81182A4(void) {
    set_beast_out_phase_and_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_getCurStateRowPtr_8118314 ── */
/* Current state row of a battle object: the high nibble of the byte at +2,
 * kept in place as a byte offset (low four bits cleared), added to the object base. */
static u32 battle_object_cur_state_row_ptr(u32 object) {
    u32 state_byte = LD8(object + 2);
    u32 row_offset = state_byte & 0xF0;   /* same as (x >> 4) << 4 */
    return object + row_offset;
}

/* battleObject_getCurStateRowPtr_8118314(r5 = object) -> r0 = row pointer.
 * Flags are clobbered by the original, so none are set here. */
Next battleObject_getCurStateRowPtr_8118314(void) {
    R0 = battle_object_cur_state_row_ptr(R5);
    RETURN_TO_CALLER();
}

/* ── calc_stepHalfwayToTarget_8118320 ── */
/* Move the current value halfway toward the target, rounding toward the current
 * value. Moves only when the remaining step is more than 1; otherwise returns
 * current unchanged. */
u32 step_halfway_to_target(u32 current, u32 target) {
    s32 gap = target - current;

    if (gap >= 0) {
        u32 half_gap = (u32)gap >> 1;
        if (half_gap <= 1)
            return current;
        return current + half_gap;
    }

    /* Target is below current. Test the magnitude of the half gap, but
     * step by the arithmetic shift of the signed gap (rounds toward -infinity). */
    u32 half_magnitude = (0u - gap) >> 1;
    if (half_magnitude <= 1)
        return current;
    return current + (gap >> 1);
}

/* calc_stepHalfwayToTarget_8118320(r0 = current, r1 = target) -> r0 */
Next calc_stepHalfwayToTarget_8118320(void) {
    R0 = step_halfway_to_target(R0, R1);
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchByIndex_8118344 ── */
/* Rotate-right used to reproduce ARM7TDMI LDR behaviour on unaligned addresses. */
static u32 rotate_right_32(u32 value, u32 bits) {
    if (bits == 0)
        return value;
    return (value >> bits) | (value << (32 - bits));
}

/* Call a code address (Thumb, bit 0 set) with the usual return-to-caller link.
 * The address is passed in r0, as the original's bx r0 expects. */
static void call_through_address(u32 target) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(target);
}

/* Look up the handler in the submenu table by the actor's state byte (actor+8)
 * and run it. The table index is a raw byte offset, not scaled, and the word
 * read is done the same way the ARM LDR instruction does it. */
static void submenu_dispatch_by_index(u32 actor) {
    u32 index = LD8(actor + 8);

    u32 entry_addr = A_off_8118358 + index;
    u32 aligned_word = LD32(entry_addr & ~3u);
    u32 shift = (entry_addr & 3u) * 8;
    u32 handler = rotate_right_32(aligned_word, shift);

    call_through_address(handler);
}

/* sSubmenu base goes into r6 before the handler runs; r6 is a clobber register,
 * so the adapter sets it here. */
Next submenu_dispatchByIndex_8118344(void) {
    R6 = A_sSubmenu;
    submenu_dispatch_by_index(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastOut_initActor_8118368 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch, actor, source; } call_initGuiSprite_8002770_result_battle_beastOut_initActor_8118368;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_battle_beastOut_initActor_8118368 call_initGuiSprite_8002770_battle_beastOut_initActor_8118368(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_battle_beastOut_initActor_8118368){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_beastOut_initActor_8118368(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 scratch_a, scratch_b, actor; } call_sprite_loadAnimationData_result_battle_beastOut_initActor_8118368;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_beastOut_initActor_8118368 call_sprite_loadAnimationData_battle_beastOut_initActor_8118368(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_beastOut_initActor_8118368){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_beastOut_initActor_8118368(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 scratch_a, scratch_b; } call_sprite_setPriority_8002E14_result_battle_beastOut_initActor_8118368;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battle_beastOut_initActor_8118368 call_sprite_setPriority_8002E14_battle_beastOut_initActor_8118368(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battle_beastOut_initActor_8118368){ R1, R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battle_beastOut_initActor_8118368(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battle_beastOut_initActor_8118368(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline void call_sprite_setSubEntryPaletteBank_800304A_battle_beastOut_initActor_8118368(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
}

typedef struct { u32 scratch; bool c, v; } call_sprite_setCoordinates_result_battle_beastOut_initActor_8118368;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_battle_beastOut_initActor_8118368 call_sprite_setCoordinates_battle_beastOut_initActor_8118368(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_battle_beastOut_initActor_8118368){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 scratch_a, scratch_b, actor, toolkit, scratch_c; } call_battle_beastOut_runBattleStep_81183C4_result;
/* register form: generated wrapper: battle_beastOut_runBattleStep_81183C4 has no typed C interface yet */
static inline call_battle_beastOut_runBattleStep_81183C4_result call_battle_beastOut_runBattleStep_81183C4(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_beastOut_runBattleStep_81183C4);
    return (call_battle_beastOut_runBattleStep_81183C4_result){ R2, R3, R5, R10, R11 };
}

/* battle_beastOut_initActor_8118368: sets up the beast-out actor from the source battle object.
 * Returns the actor address left by the battle step. */

#define BEAST_OUT_GUI_SPRITE_ARG    0x12
#define BEAST_OUT_ANIM_ID           0
#define BEAST_OUT_PRIORITY          3
#define BEAST_OUT_SLOT_LIST_VALUE   0x1C0
#define BEAST_OUT_SUB_RECORD_FIELD  1
#define BEAST_OUT_PALETTE_BANK      8
#define BEAST_OUT_NO_SHADOW_STATE   4
#define BEAST_OUT_BASE_X            0xE6
#define BEAST_OUT_BASE_Y            0x1B
#define BEAST_OUT_ROW_SPACING       0x14

static u32 init_beast_out_actor(BattleObject *actor, BattleObject *source) {
    u32 actor_addr;
    u32 source_addr;

    actor->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);

    /* The GUI setup hands back the actor and source object addresses. */
    call_initGuiSprite_8002770_result_battle_beastOut_initActor_8118368 gui =
        call_initGuiSprite_8002770_battle_beastOut_initActor_8118368(BEAST_OUT_GUI_SPRITE_ARG, A_unk_201F6F0, (u32)(uintptr_t)actor);
    actor_addr = gui.actor;
    source_addr = gui.source;

    call_sprite_setAnimation_battle_beastOut_initActor_8118368(BEAST_OUT_ANIM_ID, actor_addr);
    actor_addr = call_sprite_loadAnimationData_battle_beastOut_initActor_8118368(actor_addr).actor;
    call_sprite_noShadow_battle_beastOut_initActor_8118368(actor_addr);
    call_sprite_setPriority_8002E14_battle_beastOut_initActor_8118368(BEAST_OUT_PRIORITY, actor_addr);
    call_slotList_storeHalfwordAndClearField_800306C_battle_beastOut_initActor_8118368(BEAST_OUT_SLOT_LIST_VALUE, actor_addr);
    call_sprite_setSubRecordFieldA_8003060_battle_beastOut_initActor_8118368(BEAST_OUT_SUB_RECORD_FIELD, actor_addr);
    call_sprite_setSubEntryPaletteBank_800304A_battle_beastOut_initActor_8118368(BEAST_OUT_PALETTE_BANK, actor_addr);

    actor->CurState = BEAST_OUT_NO_SHADOW_STATE;

    /* Y position is offset by the source object's row index. */
    {
        u32 row = source->Timer;
        u32 row_pos = BEAST_OUT_BASE_Y + row * BEAST_OUT_ROW_SPACING;
        call_sprite_setCoordinates_battle_beastOut_initActor_8118368(BEAST_OUT_BASE_X, row_pos, actor_addr);
    }

    actor->DirectionAngle = 0;

    /* The battle step leaves the actor address as its result. */
    return call_battle_beastOut_runBattleStep_81183C4(actor_addr, source_addr).actor;
}

/* battle_beastOut_initActor_8118368(r5 = actor, r6 = source) -> r2 r3 r5 r10 r11 */
Next battle_beastOut_initActor_8118368(void) {
    R5 = init_beast_out_actor(G(BattleObject, R5), G(BattleObject, R6));
    RETURN_TO_CALLER();
}

/* ── battle_beastOut_runBattleStep_81183C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_aiCountAliveEnemiesInRow_81185C0 has no typed C interface yet */
static inline u32 call_battle_aiCountAliveEnemiesInRow_81185C0(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_aiCountAliveEnemiesInRow_81185C0);
    return R0;
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_beastOut_runBattleStep_81183C4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r4, r5; } call_sprite_loadAnimationData_result_battle_beastOut_runBattleStep_81183C4;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_beastOut_runBattleStep_81183C4 call_sprite_loadAnimationData_battle_beastOut_runBattleStep_81183C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_beastOut_runBattleStep_81183C4){ R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_battle_beastOut_runBattleStep_81183C4;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_beastOut_runBattleStep_81183C4 call_sprite_update_battle_beastOut_runBattleStep_81183C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_beastOut_runBattleStep_81183C4){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls the state handler for the current beast-out step from the table at
 * off_81183E8. The handler is entered with r0 = handler address and
 * r1 = step index, the same as the original. r5, r6, and r10 are passed through
 * unchanged from the caller. */
static void call_beast_out_state_handler(u32 handler, u32 index) { /* register form: calls through a guest code address (noted by the tool) */
    (void)index;
    GUEST_CALL_ADDR(handler);
}

/* Runs one step of the beast-out sequence. The step index is a byte at
 * state+2, and it is used as a raw byte offset into the handler table. The
 * handler is assumed to preserve r6, the state pointer. */
static void beast_out_run_battle_step(u32 r5, u32 r6) {
    u32 step_index = LD8(r6 + 2);
    u32 handler = LD32(A_off_81183E8 + step_index);
    call_beast_out_state_handler(handler, step_index);

    /* Update the animation with the alive-enemy count for this row. */
    u32 enemies_alive = call_battle_aiCountAliveEnemiesInRow_81185C0(r5, r6);
    call_sprite_setAnimation_battle_beastOut_runBattleStep_81183C4(enemies_alive, r5);

    /* Load the animation data, then update the sprite with the returned r5. */
    call_sprite_loadAnimationData_result_battle_beastOut_runBattleStep_81183C4 loaded = call_sprite_loadAnimationData_battle_beastOut_runBattleStep_81183C4(r5);
    call_sprite_update_battle_beastOut_runBattleStep_81183C4(loaded.r5);
}

/* Thin adapter for the original entry point. */
Next battle_beastOut_runBattleStep_81183C4(void) {
    beast_out_run_battle_step(R5, R6);
    RETURN_TO_CALLER();
}

/* ── setFlagByteTrue_8118424 ── */
/* Set the flag byte pointed to by the argument to 1 and return 1.
 * The callers branch on the result (nz comes from the mov r0, #1). */
static u32 set_flag_byte_true(u8 *flag_byte) {
    *flag_byte = 1;
    return 1;
}

/* setFlagByteTrue_8118424(r5 = pointer to flag byte) -> r0 = 1, nz set */
Next setFlagByteTrue_8118424(void) {
    R0 = set_flag_byte_true(G(u8, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── beastOutOrProgramAdvanceSetTransform_811842C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result_beastOutOrProgramAdvanceSetTransform_811842C;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_beastOutOrProgramAdvanceSetTransform_811842C call_chatbox_mask_eFlags2009F38_beastOutOrProgramAdvanceSetTransform_811842C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_beastOutOrProgramAdvanceSetTransform_811842C){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_beastOutOrProgramAdvanceSetTransform_811842C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r1; } call_sprite_disableAlpha_result;
/* register form: generated wrapper: sprite_disableAlpha has no typed C interface yet */
static inline call_sprite_disableAlpha_result call_sprite_disableAlpha(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_disableAlpha);
    return (call_sprite_disableAlpha_result){ R1 };
}

typedef struct { u32 r3; } call_sprite_zeroColorShader_result_beastOutOrProgramAdvanceSetTransform_811842C;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_beastOutOrProgramAdvanceSetTransform_811842C call_sprite_zeroColorShader_beastOutOrProgramAdvanceSetTransform_811842C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_beastOutOrProgramAdvanceSetTransform_811842C){ R3 };
}

/* register form: generated wrapper: battleObject_setPaletteFromOffsetTable_81185E4 has no typed C interface yet */
static inline void call_battleObject_setPaletteFromOffsetTable_81185E4_beastOutOrProgramAdvanceSetTransform_811842C(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_setPaletteFromOffsetTable_81185E4);
}

typedef struct { u32 r10, r11; } call_battleObject_updateBeastSpSlotMask_8118604_result;
/* register form: generated wrapper: battleObject_updateBeastSpSlotMask_8118604 has no typed C interface yet */
static inline call_battleObject_updateBeastSpSlotMask_8118604_result call_battleObject_updateBeastSpSlotMask_8118604(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_updateBeastSpSlotMask_8118604);
    return (call_battleObject_updateBeastSpSlotMask_8118604_result){ R10, R11 };
}

/* Battle-object values the beast out / program advance transform reads.
 * Returns 0x23 when the transform should use the advance state, else 1. */
static u8 beast_transform_state(u32 battleObject) {
    if (LD8(battleObject) != 0x28) {
        /* chatbox flag 0x80 is set when Z is clear: the beast is not blocked */
        if (!call_chatbox_mask_eFlags2009F38_beastOutOrProgramAdvanceSetTransform_811842C(0x80).z)
            return 1;
    }
    if (LD8(battleObject + 0x0C) == 0x0C)
        return 1;

    u32 advanceSum = LD16(battleObject + 0x20) + LD16(battleObject + 0x24);
    u32 advanceLimit = LD16(battleObject + 0x1E) - 1u;
    if (advanceSum == advanceLimit)
        return 1;
    return 0x23;
}

/* Sets up the sprite for the beast transform, then updates palette and SP slot mask.
 * The sprite's per-frame state and position are derived from the battle object. */
static void beast_set_out_transform(u32 sprite, u32 battleObject) {
    u8 state = beast_transform_state(battleObject);
    ST8(sprite, state);
    ST8(sprite + 0x0C, 4);

    u32 y = 0x1B + LD16(battleObject + 0x20) * 0x12;
    call_sprite_setCoordinates_beastOutOrProgramAdvanceSetTransform_811842C(0xE6, y, sprite);
    call_sprite_disableAlpha(sprite);
    call_sprite_zeroColorShader_beastOutOrProgramAdvanceSetTransform_811842C(sprite);
    call_battleObject_setPaletteFromOffsetTable_81185E4_beastOutOrProgramAdvanceSetTransform_811842C(sprite, battleObject);
    /* Leaves r10/r11 as the callee sets them; the adapter does not write them. */
    call_battleObject_updateBeastSpSlotMask_8118604(sprite, battleObject);
}

Next beastOutOrProgramAdvanceSetTransform_811842C(void) {
    beast_set_out_transform(R5, R6);
    RETURN_TO_CALLER();
}

/* ── sub_81184A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 battle_object, sprite_arg; } call_sub_8118744_result;
/* register form: generated wrapper: battle_easeSubRecordFieldsStep_8118744 has no typed C interface yet */
static inline call_sub_8118744_result call_sub_8118744(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_easeSubRecordFieldsStep_8118744);
    return (call_sub_8118744_result){ R5, R6 };
}

/* register form: generated wrapper: battleObject_setPaletteFromOffsetTable_81185E4 has no typed C interface yet */
static inline void call_battleObject_setPaletteFromOffsetTable_81185E4_sub_81184A8(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_setPaletteFromOffsetTable_81185E4);
}

typedef struct { u32 battle_object, sprite_arg, toolkit, scratch; } call_battle_beastSpBuildSpriteMaskFromFlagTable_result_sub_81184A8;
/* register form: generated wrapper: battle_beastSpBuildSpriteMaskFromFlagTable has no typed C interface yet */
static inline call_battle_beastSpBuildSpriteMaskFromFlagTable_result_sub_81184A8 call_battle_beastSpBuildSpriteMaskFromFlagTable_sub_81184A8(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_beastSpBuildSpriteMaskFromFlagTable);
    return (call_battle_beastSpBuildSpriteMaskFromFlagTable_result_sub_81184A8){ R5, R6, R10, R11 };
}

/* Beast-out start: mark the actor active, reset its direction angle, run the easing
 * step, load its palette and build the Beast/SP sprite mask.
 * `actor` and `actor_addr` are the same object (struct view and guest address).
 * Returns the object address as the mask builder leaves it. */
static u32 init_state_and_sprite(BattleObject *actor, u32 actor_addr, u32 sprite_arg) {
    actor->Flags = OBJECT_FLAG_ACTIVE;
    actor->DirectionAngle = 0;

    call_sub_8118744_result eased = call_sub_8118744(actor_addr, sprite_arg);
    call_battleObject_setPaletteFromOffsetTable_81185E4_sub_81184A8(eased.battle_object, eased.sprite_arg);
    call_battle_beastSpBuildSpriteMaskFromFlagTable_result_sub_81184A8 masked =
        call_battle_beastSpBuildSpriteMaskFromFlagTable_sub_81184A8(eased.battle_object, eased.sprite_arg);
    return masked.battle_object;
}

/* sub_81184A8(r5 = battle object, r6 = sprite argument) -> r5 */
Next sub_81184A8(void) {
    R5 = init_state_and_sprite(G(BattleObject, R5), R5, R6);
    RETURN_TO_CALLER();
}

/* ── battle_initBeastOutForm ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void set_sprite_alpha_blend(u32 alpha_level, u32 object);
/* generated wrapper: sprite_setAlpha_8002c7a calls its typed function set_sprite_alpha_blend directly (C values, no guest registers) */
static inline void call_sprite_setAlpha_8002c7a(u32 alpha_level, u32 object) {
    set_sprite_alpha_blend(alpha_level, object);
}

typedef struct { u32 r3; } call_sprite_zeroColorShader_result;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result call_sprite_zeroColorShader(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result){ R3 };
}

typedef struct { u32 r4, r5, r6; } call_battle_beastOutScrollStep_result;
/* register form: generated wrapper: battle_beastOutScrollStep has no typed C interface yet */
static inline call_battle_beastOutScrollStep_result call_battle_beastOutScrollStep(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_beastOutScrollStep);
    return (call_battle_beastOutScrollStep_result){ R4, R5, R6 };
}

void set_palette_from_offset_table(u32 battle_object, u32 sprite_arg);
/* generated wrapper: battleObject_setPaletteFromOffsetTable_81185E4 calls its typed function set_palette_from_offset_table directly (C values, no guest registers) */
static inline void call_battleObject_setPaletteFromOffsetTable_81185E4(u32 sprite_arg, u32 battle_object) {
    set_palette_from_offset_table(battle_object, sprite_arg);
}

typedef struct { u32 r5, r6, r10, r11; } call_battle_beastSpBuildSpriteMaskFromFlagTable_result;
/* register form: generated wrapper: battle_beastSpBuildSpriteMaskFromFlagTable has no typed C interface yet */
static inline call_battle_beastSpBuildSpriteMaskFromFlagTable_result call_battle_beastSpBuildSpriteMaskFromFlagTable(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_beastSpBuildSpriteMaskFromFlagTable);
    return (call_battle_beastSpBuildSpriteMaskFromFlagTable_result){ R5, R6, R10, R11 };
}

/* battle_initBeastOutForm: sets up a battle object for the beast-out form.
 * Sprite attributes are updated and the scroll, palette and sprite-mask steps
 * run in order. The scroll step can change the object pointer and aux value,
 * so the later steps use its returned values. */
typedef struct {
    u32 r5, r6, r10, r11;
} BeastOutRegs;

static BeastOutRegs init_beast_out_form(u32 object, u32 aux) {
    /* Form 0x23 if flag 0x80 is set, otherwise 1 */
    u8 form = 1;
    if (call_chatbox_mask_eFlags2009F38(0x80).z)
        form = 0x23;
    ST8(object, form);
    ST8(object + 0xC, 0);

    call_sprite_setAlpha_8002c7a(0xA, object);
    call_sprite_zeroColorShader(object);

    /* The scroll step may change the object pointer and aux value */
    call_battle_beastOutScrollStep_result scroll = call_battle_beastOutScrollStep(object, aux);
    object = scroll.r5;
    aux = scroll.r6;

    call_battleObject_setPaletteFromOffsetTable_81185E4(object, aux);

    call_battle_beastSpBuildSpriteMaskFromFlagTable_result mask =
        call_battle_beastSpBuildSpriteMaskFromFlagTable(object, aux);
    BeastOutRegs out = { mask.r5, mask.r6, mask.r10, mask.r11 };
    return out;
}

/* battle_initBeastOutForm(r5 = object, r6 = aux) -> r5 r6 r10 r11 */
Next battle_initBeastOutForm(void) {
    BeastOutRegs out = init_beast_out_form(R5, R6);
    R5 = out.r5;
    R6 = out.r6;
    R10 = out.r10;
    R11 = out.r11;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutStartSequence_81184EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_alpha_blend(u32 alpha_level, u32 object);
/* generated wrapper: sprite_setAlpha_8002c7a calls its typed function set_sprite_alpha_blend directly (C values, no guest registers) */
static inline void call_sprite_setAlpha_8002c7a_sub_81184EC(u32 alpha_level, u32 object) {
    set_sprite_alpha_blend(alpha_level, object);
}

typedef struct { u32 r3; } call_sprite_zeroColorShader_result_sub_81184EC;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_sub_81184EC call_sprite_zeroColorShader_sub_81184EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_sub_81184EC){ R3 };
}

typedef struct { u32 r4, r5, r6; } call_battle_beastOutScrollStep_result_sub_81184EC;
/* register form: generated wrapper: battle_beastOutScrollStep has no typed C interface yet */
static inline call_battle_beastOutScrollStep_result_sub_81184EC call_battle_beastOutScrollStep_sub_81184EC(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_beastOutScrollStep);
    return (call_battle_beastOutScrollStep_result_sub_81184EC){ R4, R5, R6 };
}

void set_palette_from_offset_table(u32 battle_object, u32 sprite_arg);
/* generated wrapper: battleObject_setPaletteFromOffsetTable_81185E4 calls its typed function set_palette_from_offset_table directly (C values, no guest registers) */
static inline void call_battleObject_setPaletteFromOffsetTable_81185E4_sub_81184EC(u32 sprite_arg, u32 battle_object) {
    set_palette_from_offset_table(battle_object, sprite_arg);
}

typedef struct { u32 r5, r6, r10, r11; } call_battle_beastSpBuildSpriteMaskFromFlagTable_result_sub_81184EC;
/* register form: generated wrapper: battle_beastSpBuildSpriteMaskFromFlagTable has no typed C interface yet */
static inline call_battle_beastSpBuildSpriteMaskFromFlagTable_result_sub_81184EC call_battle_beastSpBuildSpriteMaskFromFlagTable_sub_81184EC(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_beastSpBuildSpriteMaskFromFlagTable);
    return (call_battle_beastSpBuildSpriteMaskFromFlagTable_result_sub_81184EC){ R5, R6, R10, R11 };
}

/* Registers the caller needs back from the setup sequence (r5 r6 r10 r11). */
typedef struct {
    u32 r5, r6, r10, r11;
} BeastOutResult_sub_81184EC;

/* Start the beast-out sequence for one battle object.
 * Clears the object's byte at +0xC, marks its state byte as 0x23,
 * fades its sprite alpha, then runs the scroll, palette and mask steps. */
static BeastOutResult_sub_81184EC beast_out_begin(u32 object, u32 param) {
    ST8(object + 0xC, 0);
    ST8(object, 0x23);

    call_sprite_setAlpha_8002c7a_sub_81184EC(0xA, object);
    call_sprite_zeroColorShader_sub_81184EC(object);

    /* The scroll step returns the object and parameter it advanced. */
    call_battle_beastOutScrollStep_result_sub_81184EC scroll =
        call_battle_beastOutScrollStep_sub_81184EC(object, param);
    object = scroll.r5;
    param = scroll.r6;

    call_battleObject_setPaletteFromOffsetTable_81185E4_sub_81184EC(object, param);

    call_battle_beastSpBuildSpriteMaskFromFlagTable_result_sub_81184EC mask =
        call_battle_beastSpBuildSpriteMaskFromFlagTable_sub_81184EC(object, param);

    BeastOutResult_sub_81184EC result;
    result.r5 = mask.r5;
    result.r6 = mask.r6;
    result.r10 = mask.r10;
    result.r11 = mask.r11;
    return result;
}

/* battle_beastOutStartSequence_81184EC: r5 = battle object, r6 = parameter -> r5 r6 r10 r11 */
Next battle_beastOutStartSequence_81184EC(void) {
    BeastOutResult_sub_81184EC res = beast_out_begin(R5, R6);
    R5 = res.r5;
    R6 = res.r6;
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── chatbox_setByteIfFlag80_81185A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 masked_flags, scratch; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_81185A8;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_81185A8 call_chatbox_mask_eFlags2009F38_sub_81185A8(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_81185A8){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Chatbox event flag bit that causes the caller's marker byte to be set. */
enum { CHATBOX_FLAG_MARKS_BYTE = 0x80 };

/* Set *marker to 1 when the marking bit of the chatbox event flags is set;
 * leaves *marker untouched otherwise. */
static void set_byte_if_chatbox_flag_80(u8 *marker)
{
    if (call_chatbox_mask_eFlags2009F38_sub_81185A8(CHATBOX_FLAG_MARKS_BYTE).masked_flags != 0)
        *marker = 1;
}

Next chatbox_setByteIfFlag80_81185A8(void)
{
    set_byte_if_chatbox_flag_80(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiCountAliveEnemiesInRow_81185C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_battleObject_getByIndex_813B780_result_battle_aiCountAliveEnemiesInRow_81185C0;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result_battle_aiCountAliveEnemiesInRow_81185C0 call_battleObject_getByIndex_813B780_battle_aiCountAliveEnemiesInRow_81185C0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result_battle_aiCountAliveEnemiesInRow_81185C0){ R0, R2 };
}

/* Count the enemy row's alive entries: the base count from row_info (byte at +0xC),
 * plus one if the object looked up from the grid position is alive (byte at +1 nonzero). */
static u32 count_alive_enemies_in_row(u32 row_info, u32 self_obj) {
    /* Look up the object for this grid cell: index the table by (x + y), 4 bytes per entry */
    u32 grid_sum = LD16(self_obj + 0x3A) + LD16(self_obj + 0x38);
    u32 table_entry = A_word_201DA80 + (grid_sum << 2);

    /* The table stores an object id biased by 0x90 */
    u32 object_id = LD16(table_entry) - 0x90;
    u32 target = call_battleObject_getByIndex_813B780_battle_aiCountAliveEnemiesInRow_81185C0(object_id).r0;

    /* Read the base count after the call, as the original does */
    u32 count = LD8(row_info + 0xC);
    if (LD8(target + 1) != 0)
        count += 1;
    return count;
}

/* battle_aiCountAliveEnemiesInRow_81185C0(r5 = row_info, r6 = self_obj) -> r0 */
Next battle_aiCountAliveEnemiesInRow_81185C0(void) {
    R0 = count_alive_enemies_in_row(R5, R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_setPaletteFromOffsetTable_81185E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_battleObject_getByIndex_813B780_result;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result call_battleObject_getByIndex_813B780(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result){ R0, R2 };
}

typedef struct { u32 r3; } call_sprite_setPalette_result_battleObject_setPaletteFromOffsetTable_81185E4;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battleObject_setPaletteFromOffsetTable_81185E4 call_sprite_setPalette_battleObject_setPaletteFromOffsetTable_81185E4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battleObject_setPaletteFromOffsetTable_81185E4){ R3 };
}

/* Look up the battle object at slot (table entry - 0x90) for the offsets in `battle_object`,
 * then set the sprite palette to that object's palette index minus 1.
 * The offsets at +0x38 and +0x3A select a u16 entry in the table at word_201DA80,
 * which holds the battle object slot biased by 0x90. */
void set_palette_from_offset_table(u32 battle_object, u32 sprite_arg) {
    u32 offset_a = LD16(battle_object + 0x3A);
    u32 offset_b = LD16(battle_object + 0x38);
    u32 table_entry_addr = A_word_201DA80 + ((offset_a + offset_b) << 2);
    u32 slot = LD16(table_entry_addr) - 0x90;   /* wraps mod 2^32, as the 32-bit sub does */
    u32 target = call_battleObject_getByIndex_813B780(slot).r0;
    u32 palette_index = LD8(target + 3) - 1;     /* 0 - 1 wraps to 0xFFFFFFFF, as in the original */
    call_sprite_setPalette_battleObject_setPaletteFromOffsetTable_81185E4(palette_index, sprite_arg);
}

/* battleObject_setPaletteFromOffsetTable_81185E4: r6 = battle object, r5 = sprite argument */
Next battleObject_setPaletteFromOffsetTable_81185E4(void) {
    set_palette_from_offset_table(R6, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateBeastSpSlotMask_8118604 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5, r8, r9, r10, r11, r12; } call_battleObject_runAIDispatchTable_813B7A0_result_battleObject_updateBeastSpSlotMask_8118604;
/* register form: generated wrapper: battleObject_runAIDispatchTable_813B7A0 has no typed C interface yet */
static inline call_battleObject_runAIDispatchTable_813B7A0_result_battleObject_updateBeastSpSlotMask_8118604 call_battleObject_runAIDispatchTable_813B7A0_battleObject_updateBeastSpSlotMask_8118604(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_runAIDispatchTable_813B7A0);
    return (call_battleObject_runAIDispatchTable_813B7A0_result_battleObject_updateBeastSpSlotMask_8118604){ R0, R1, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setUnk0x2c_result_battleObject_updateBeastSpSlotMask_8118604;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result_battleObject_updateBeastSpSlotMask_8118604 call_sprite_setUnk0x2c_battleObject_updateBeastSpSlotMask_8118604(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result_battleObject_updateBeastSpSlotMask_8118604){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Walk a beast sprite's animation slot table and build a bitmask of active slots,
 * then push that mask to the sprite.
 *
 * 1. Compute an index from sprite fields 0x38/0x3A into word_201DA80, offset by -0x90.
 * 2. Call the AI dispatch table with that index and the sprite's field 0x0E;
 *    it returns the animation-pattern base pointer.
 * 3. Walk 35 slot bytes (7 rows of 5, stored 6 bytes apart starting at base+8),
 *    clearing one high bit in a 0x7FFFFFFF mask per non-zero byte.
 * 4. Submit the resulting mask to the sprite via sprite_setUnk0x2c. */

typedef struct {
    u32 r1, r5, r8, r9, r10, r11, r12;   /* left in registers by the dispatch wrapper */
    u32 r2;                                /* mask bit after shifting → always 0 */
    u32 r5_preserved;                      /* original r5, clobbered by dispatch wrapper */
} BeastSlotMaskResult;

static BeastSlotMaskResult beast_update_slot_mask(u32 sprite, u32 r5_in, u32 r10_in) {
    /* Index into the AI pattern word array from the sprite's two half-word fields */
    u32 idx = (LD16(sprite + 0x3A) + LD16(sprite + 0x38)) << 2;
    u32 pattern_id = LD16(A_word_201DA80 + idx) - 0x90;   /* asm: sub r0, #0x90 on 32 bits, no 16-bit mask */
    u32 sub_index = LD8(sprite + 0x0E);

    /* Dispatch table yields the pattern base pointer and other registers */
    call_battleObject_runAIDispatchTable_813B7A0_result_battleObject_updateBeastSpSlotMask_8118604 dr =
        call_battleObject_runAIDispatchTable_813B7A0_battleObject_updateBeastSpSlotMask_8118604(pattern_id, sub_index);

    /* Walk the 35 slot bytes (7 rows of 5, 6-byte stride starting at base + 8).
     * Start mask = 0x7FFFFFFF (all 31 usable bits set).
     * Each non-zero byte clears the current high bit from the mask. */
    u32 ptr = dr.r0 + 8;
    u32 mask = 0x7FFFFFFF;
    u32 bit = 0x80u << 23;
    s32 row_pos = 0;
    s32 row_cnt = 0;

    while (row_pos < 0x31) {
        if (LD8(ptr) != 0)
            mask &= ~bit;
        bit >>= 1;
        row_cnt++;
        if (row_cnt >= 5) {
            row_cnt = 0;
            ptr += 2;
            row_pos += 2;
        }
        ptr++;
        row_pos++;
    }

    /* Submit the assembled mask to the sprite (r5 here is the dispatch's r5) */
    call_sprite_setUnk0x2c_battleObject_updateBeastSpSlotMask_8118604(mask, dr.r5);

    BeastSlotMaskResult result = {
        .r1           = dr.r1,
        .r5           = dr.r5,
        .r8           = dr.r8,
        .r9           = dr.r9,
        .r10          = dr.r10,
        .r11          = dr.r11,
        .r12          = dr.r12,
        .r2           = 0,
        .r5_preserved = r5_in,
    };
    return result;
}

/* battleObject_updateBeastSpSlotMask_8118604(r6 = sprite, r5, r10, lr)
 * → r0 mask, r1–r3, r5 (preserved), r8–r12, nzcv from sprite_setUnk0x2c */
Next battleObject_updateBeastSpSlotMask_8118604(void) {
    BeastSlotMaskResult r = beast_update_slot_mask(R6, R5, R10);
    R2 = r.r2;           /* register form: mask bit shifted out, not produced by any wrapper */
    R5 = r.r5_preserved; /* register form: dispatch wrapper clobbers R5; caller expects it preserved */
    RETURN_TO_CALLER();
}

/* ── battle_beastSpBuildSpriteMaskFromFlagTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5, r8, r9, r10, r11, r12; } call_battleObject_runAIDispatchTable_813B7A0_result_battle_beastSpBuildSpriteMaskFromFlagTable;
/* register form: generated wrapper: battleObject_runAIDispatchTable_813B7A0 has no typed C interface yet */
static inline call_battleObject_runAIDispatchTable_813B7A0_result_battle_beastSpBuildSpriteMaskFromFlagTable call_battleObject_runAIDispatchTable_813B7A0_battle_beastSpBuildSpriteMaskFromFlagTable(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_runAIDispatchTable_813B7A0);
    return (call_battleObject_runAIDispatchTable_813B7A0_result_battle_beastSpBuildSpriteMaskFromFlagTable){ R0, R1, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setUnk0x2c_result_battle_beastSpBuildSpriteMaskFromFlagTable;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result_battle_beastSpBuildSpriteMaskFromFlagTable call_sprite_setUnk0x2c_battle_beastSpBuildSpriteMaskFromFlagTable(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result_battle_beastSpBuildSpriteMaskFromFlagTable){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Build the sprite mask for a battle beast by clearing bits whose corresponding
 * flag bytes are nonzero, then write it via sprite_setUnk0x2c.
 * Returns: mask (r0 for the final set call), dispatch r5, and the final r2. */
typedef struct {
    u32 mask;
    u32 dispatch_r5;
    u32 final_r2;
} MaskBuildResult;

static MaskBuildResult build_battle_beast_mask(u32 sprite, u32 r10) {
    /* Table index = (oam_attr_hi + oam_attr_lo) * 4 */
    u32 tile_idx = LD16(sprite + 0x3A) + LD16(sprite + 0x38);
    u32 entry = LD16(tile_idx * 4 + A_word_201DA80) - 0x90;
    u32 palette = LD8(sprite + 0x0E);

    call_battleObject_runAIDispatchTable_813B7A0_result_battle_beastSpBuildSpriteMaskFromFlagTable dispatch =
        call_battleObject_runAIDispatchTable_813B7A0_battle_beastSpBuildSpriteMaskFromFlagTable(entry, palette);

    /* Walk 49 flag bytes, clearing bit n of mask when flag byte n is nonzero.
     * Every 5 bytes an extra 2-byte gap is skipped in the flag table. */
    u32 p = dispatch.r0 + 8;
    u32 mask = ~0u;
    u32 bit = 0x80000000u;
    u32 row_count = 0;
    for (u32 i = 0; (s32)i < 0x31; i++) {
        if (LD8(p) != 0)
            mask &= ~bit;
        bit >>= 1;
        row_count++;
        if (row_count >= 5) {
            row_count = 0;
            p += 2;
            i += 2;
        }
        p++;
    }

    return (MaskBuildResult){ .mask = mask, .dispatch_r5 = dispatch.r5, .final_r2 = bit };
}

/* battle_beastSpBuildSpriteMaskFromFlagTable: r5 r6 r10 -> r0-r3 r8-r12 flags */
Next battle_beastSpBuildSpriteMaskFromFlagTable(void) {
    u32 r5_save = R5;
    MaskBuildResult m = build_battle_beast_mask(R6, R10);
    call_sprite_setUnk0x2c_battle_beastSpBuildSpriteMaskFromFlagTable(m.mask, m.dispatch_r5);
    R2 = m.final_r2;
    R5 = r5_save;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutScrollStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_getSubRecordByNibbleSelector_81187DC has no typed C interface yet */
static inline u32 call_sub_81187DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getSubRecordByNibbleSelector_81187DC);
    return R0;
}

u32 step_halfway_to_target(u32 current, u32 target);
/* generated wrapper: calc_stepHalfwayToTarget_8118320 calls its typed function step_halfway_to_target directly (C values, no guest registers) */
static inline u32 call_calc_stepHalfwayToTarget_8118320(u32 current, u32 target) {
    return step_halfway_to_target(current, target);
}

/* Step both scroll axes of the beast-out effect toward their targets.
 * Returns how many axes reached their target this step (0..2). */
static u32 beast_out_scroll_step(u32 effect_index, u32 obj) {
    u32 effect = call_sub_81187DC(effect_index);
    u32 arrived = 0;

    /* Per-axis offset table, selected by the object's type byte at +0xF. */
    u32 offsets = A_byte_811873C + (LD8(obj + 0xF) << 1);

    /* X axis: target = position * 20 + table[0] - 1 */
    u32 target_x = LD16(obj + 0x28) * 0x14 + LD8(offsets) - 1;
    u32 pos_x = call_calc_stepHalfwayToTarget_8118320(target_x, LD16(effect + 0xC));
    ST16(effect + 0xC, pos_x);
    if (pos_x == target_x)
        arrived++;

    /* Y axis: same formula with table[1] and the second axis fields. */
    u32 target_y = LD16(obj + 0x2C) * 0x14 + LD8(offsets + 1) - 1;
    u32 pos_y = call_calc_stepHalfwayToTarget_8118320(target_y, LD16(effect + 0xE));
    ST16(effect + 0xE, pos_y);
    if (pos_y == target_y)
        arrived++;

    return arrived;
}

/* battle_beastOutScrollStep(r5 = effect index, r6 = object) -> flags from (arrived - 2).
 * r4-r6 are unchanged by the original, so they are not written here. */
Next battle_beastOutScrollStep(void) {
    u32 arrived = beast_out_scroll_step(R5, R6);
    SET_FLAGS_CMP(arrived, 2);
    RETURN_TO_CALLER();
}

/* ── battle_easeSubRecordFieldsStep_8118744 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_getSubRecordByNibbleSelector_81187DC has no typed C interface yet */
static inline u32 call_battle_getSubRecordByNibbleSelector_81187DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getSubRecordByNibbleSelector_81187DC);
    return R0;
}

u32 step_halfway_to_target(u32 current, u32 target);
/* generated wrapper: calc_stepHalfwayToTarget_8118320 calls its typed function step_halfway_to_target directly (C values, no guest registers) */
static inline u32 call_calc_stepHalfwayToTarget_8118320_battle_easeSubRecordFieldsStep_8118744(u32 current, u32 target) {
    return step_halfway_to_target(current, target);
}

/* Ease two 16-bit fields of a sub-record one step toward their targets.
 * Field A (+0x0C) eases toward the fixed target 0xB6.
 * Field B (+0x0E) eases toward a target derived from the 16-bit value at source+0x20.
 * Returns how many of the two fields reached their target (0..2). */
static u32 ease_sub_record_fields(u32 nibble_selector, u32 source) {
    u32 sub = call_battle_getSubRecordByNibbleSelector_81187DC(nibble_selector);
    u32 reached = 0;

    /* Field A: step toward the fixed target. */
    u32 target_a = 0xB6;
    u32 stepped_a = call_calc_stepHalfwayToTarget_8118320_battle_easeSubRecordFieldsStep_8118744(target_a, LD16(sub + 0xC));
    ST16(sub + 0xC, stepped_a);
    if (stepped_a == target_a)
        reached++;

    /* Field B: target = source->value * 0x12 + 0x1B, read after field A's step. */
    u32 target_b = (u32)LD16(source + 0x20) * 0x12 + 0x1B;
    u32 stepped_b = call_calc_stepHalfwayToTarget_8118320_battle_easeSubRecordFieldsStep_8118744(target_b, LD16(sub + 0xE));
    ST16(sub + 0xE, stepped_b);
    if (stepped_b == target_b)
        reached++;

    return reached;
}

/* battle_easeSubRecordFieldsStep_8118744(r5 = nibble selector, r6 = source) -> r0 = reached count */
Next battle_easeSubRecordFieldsStep_8118744(void) {
    R0 = ease_sub_record_fields(R5, R6);
    RETURN_TO_CALLER();
}

/* ── battle_getSubRecordByNibbleSelector_81187DC ── */
/* Return a pointer to the sub-record selected by the high nibble of the byte
 * at [base+2]: each nibble value addresses one 16-byte slot at base. */
static u32 *nibble_record_pointer(u32 *base) {
    u32 selector = LD8((u32)base + 2) & 0xF0;
    return (u32 *)((u32)base + selector);
}

/* battle_getSubRecordByNibbleSelector_81187DC(r5 = record base) -> r0 (pointer to the selected sub-record) */
Next battle_getSubRecordByNibbleSelector_81187DC(void) {
    R0 = (u32)nibble_record_pointer((u32 *)R5);
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchByIndex_81187E8 ── */
/* submenu_dispatchByIndex_81187E8: calls the handler selected by the byte at object+8.
 * Table entries are code addresses with the Thumb bit set. The index is a byte offset,
 * not a scaled word index (the original uses ldr with a register offset).
 * Outputs r2 r3 r5 r10 r11 are whatever the handler leaves behind. */

/* register form: the handler address comes from a run-time table lookup, so it can only be
 * reached through a code address (mov lr, pc; bx rN). The original sets r0 = handler and r1 = index. */
static void call_submenu_handler(u32 handler, u32 index) {
    R0 = handler;
    R1 = index;
    GUEST_CALL_ADDR(handler);
}

/* Reads the dispatch index from the object and calls the matching handler. */
static void dispatch_by_object_index(u32 object) {
    u8 index = LD8(object + 8);
    u32 handler = LD32(A_off_81187FC + index);
    call_submenu_handler(handler, index);
}

/* Thin adapter. The call clobbers LR, so the caller's return address is saved and restored
 * before returning. */
Next submenu_dispatchByIndex_81187E8(void) {
    u32 return_address = LR;
    R6 = A_sSubmenu;
    dispatch_by_object_index(R5);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastSP_811880C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_battleObject_initBeastSP_811880C;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_battleObject_initBeastSP_811880C call_initGuiSprite_8002770_battleObject_initBeastSP_811880C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_battleObject_initBeastSP_811880C){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initBeastSP_811880C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initBeastSP_811880C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initBeastSP_811880C call_sprite_loadAnimationData_battleObject_initBeastSP_811880C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initBeastSP_811880C){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_initBeastSP_811880C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_battleObject_initBeastSP_811880C;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_initBeastSP_811880C call_sprite_setPriority_8002E14_battleObject_initBeastSP_811880C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_initBeastSP_811880C){ R1, R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battleObject_initBeastSP_811880C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battleObject_initBeastSP_811880C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initBeastSP_811880C;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initBeastSP_811880C call_sprite_setSubEntryPaletteBank_800304A_battleObject_initBeastSP_811880C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initBeastSP_811880C){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initBeastSP_811880C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setCoordinates_result_battleObject_initBeastSP_811880C;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_battleObject_initBeastSP_811880C call_sprite_setCoordinates_battleObject_initBeastSP_811880C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_battleObject_initBeastSP_811880C){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5, r10, r11; } call_battleObject_dispatchSpriteUpdate_8118874_result;
/* register form: generated wrapper: battleObject_dispatchSpriteUpdate_8118874 has no typed C interface yet */
static inline call_battleObject_dispatchSpriteUpdate_8118874_result call_battleObject_dispatchSpriteUpdate_8118874(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_dispatchSpriteUpdate_8118874);
    return (call_battleObject_dispatchSpriteUpdate_8118874_result){ R2, R3, R5, R10, R11 };
}

/* Initialize a "Beast Link" battle sprite: tag the record, set up graphics/palette/coords,
 * then dispatch the per-slot update routine which finalises the OAM entries.
 * r5 = sprite record, r6 = battle data for this slot. */
static call_battleObject_dispatchSpriteUpdate_8118874_result init_beastrn_sprite(u32 sprite, u32 battle_data) {
    ST8(sprite, 0x23);
    call_initGuiSprite_8002770_battleObject_initBeastSP_811880C(0x15, A_unk_20218F0, sprite);

    ST8(sprite + 0xC, 0);
    call_sprite_setAnimation_battleObject_initBeastSP_811880C(0, sprite);
    call_sprite_loadAnimationData_battleObject_initBeastSP_811880C(sprite);
    call_sprite_noShadow_battleObject_initBeastSP_811880C(sprite);

    call_sprite_setPriority_8002E14_battleObject_initBeastSP_811880C(3, sprite);
    call_slotList_storeHalfwordAndClearField_800306C_battleObject_initBeastSP_811880C(0x1D8, sprite);

    call_sprite_setSubRecordFieldA_8003060_battleObject_initBeastSP_811880C(3, sprite);
    call_sprite_setSubEntryPaletteBank_800304A_battleObject_initBeastSP_811880C(7, sprite);
    call_sprite_setPalette_battleObject_initBeastSP_811880C(0, sprite);

    ST8(sprite + 8, 4);
    ST8(sprite + 0xD, 0xFF);

    u16 row = LD16(battle_data + 0x20);
    call_sprite_setCoordinates_battleObject_initBeastSP_811880C(0x88, 0x1B + row * 0x14, sprite);

    ST8(sprite + 0xC, 0);

    return call_battleObject_dispatchSpriteUpdate_8118874(sprite, battle_data);
}

/* battleObject_initBeastSP_811880C(r5 = sprite, r6 = battle_data) -> r2 r3 r5 r10 r11 */
Next battleObject_initBeastSP_811880C(void) {
    call_battleObject_dispatchSpriteUpdate_8118874_result res = init_beastrn_sprite(R5, R6);
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchSpriteUpdate_8118874 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_battleObject_dispatchSpriteUpdate_8118874;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_dispatchSpriteUpdate_8118874 call_sprite_update_battleObject_dispatchSpriteUpdate_8118874(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_dispatchSpriteUpdate_8118874){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls a handler through its code address, as the original's "mov lr, pc; bx r0" does.
 * The handler sees r0 = its own address and r1 = the byte index that picked it.
 * register form: sets R0/R1 and calls through a code address, which C cannot express. */
static void run_guest_handler(u32 handler_addr, u32 index) {
    R0 = handler_addr;
    R1 = index;
    GUEST_CALL_ADDR(handler_addr);
}

/* Copies the byte at +0xC to +0xD, runs the handler picked by owner+2,
 * then updates the sprite using the object register the handler left behind. */
static void dispatch_sprite_update(u32 object, u32 owner) {
    u32 table_index;
    u32 handler_addr;

    /* Mirror the state byte at +0xC into +0xD before dispatching. */
    ST8(object + 0xD, LD8(object + 0xC));

    /* The byte at owner+2 is used directly as a byte offset into the handler table. */
    table_index = LD8(owner + 2);
    handler_addr = LD32(A_off_8118890 + table_index);
    run_guest_handler(handler_addr, table_index);

    /* register form: the handler may leave a new r5 that is returned only in
     * the register, and GUEST_CALL_ADDR helpers return just R0, so read R5 directly. */
    call_sprite_update_battleObject_dispatchSpriteUpdate_8118874(R5);
}

/* battleObject_dispatchSpriteUpdate_8118874(r5 = object, r6 = owner); returns nothing.
 * Outputs (r2, r3, r5, r10, r11) are left by the callees' wrappers. */
Next battleObject_dispatchSpriteUpdate_8118874(void) {
    dispatch_sprite_update(R5, R6);
    RETURN_TO_CALLER();
}

/* ── object_forceAnimIndex2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_submenu_easeLinkedRecordToSlot_8118AB0_result_object_forceAnimIndex2;
/* register form: generated wrapper: submenu_easeLinkedRecordToSlot_8118AB0 has no typed C interface yet */
static inline call_submenu_easeLinkedRecordToSlot_8118AB0_result_object_forceAnimIndex2 call_submenu_easeLinkedRecordToSlot_8118AB0_object_forceAnimIndex2(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(submenu_easeLinkedRecordToSlot_8118AB0);
    return (call_submenu_easeLinkedRecordToSlot_8118AB0_result_object_forceAnimIndex2){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_forceAnimIndex2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_loadAnimationData_result_object_forceAnimIndex2;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_forceAnimIndex2 call_sprite_loadAnimationData_object_forceAnimIndex2(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_forceAnimIndex2){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Force animation index 2 on an object: set state to 1, run the easing
 * record submenu, store 2 as the animation index, and reload the sprite
 * animation only when the object's current index differs from 2.
 * Returns the object pointer as the callee left it in r5. */
static u32 force_anim_index2(u32 object, u32 arg_r6) {
    ST8(object, 1);

    call_submenu_easeLinkedRecordToSlot_8118AB0_result_object_forceAnimIndex2 ease =
        call_submenu_easeLinkedRecordToSlot_8118AB0_object_forceAnimIndex2(object, arg_r6);
    object = ease.r5;

    ST8(object + 0xC, 2);

    /* Already on animation 2: nothing more to do. */
    if (LD8(object + 0xD) == 2)
        return object;

    call_sprite_setAnimation_object_forceAnimIndex2(2, object);
    return call_sprite_loadAnimationData_object_forceAnimIndex2(object).r5;
}

/* object_forceAnimIndex2: r5 = object, r6 -> r5 */
Next object_forceAnimIndex2(void) {
    R5 = force_anim_index2(R5, R6);
    RETURN_TO_CALLER();
}

/* ── submenu_placeRowSpriteState23Anim3_81188EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sprite_setCoordinates_result_submenu_placeRowSpriteState23Anim3_81188EC;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_submenu_placeRowSpriteState23Anim3_81188EC call_sprite_setCoordinates_submenu_placeRowSpriteState23Anim3_81188EC(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_submenu_placeRowSpriteState23Anim3_81188EC){ R3 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_submenu_placeRowSpriteState23Anim3_81188EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_loadAnimationData_result_submenu_placeRowSpriteState23Anim3_81188EC;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_submenu_placeRowSpriteState23Anim3_81188EC call_sprite_loadAnimationData_submenu_placeRowSpriteState23Anim3_81188EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_submenu_placeRowSpriteState23Anim3_81188EC){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sprite object offsets (byte fields of the sprite object) */
#define SPRITE_OFS_STATE        0x00  /* state byte, set to 0x23 */
#define SPRITE_OFS_ANIM_REQ     0x0C  /* requested animation index */
#define SPRITE_OFS_ANIM_CUR     0x0D  /* currently loaded animation index */

#define ROW_OFS_INDEX           0x20  /* halfword row index in the row data */
#define ROW_SPRITE_X_submenu_placeRowSpriteState23Anim3_81188EC            0x88  /* fixed X position of the row sprite */
#define ROW_SPRITE_Y_BASE_submenu_placeRowSpriteState23Anim3_81188EC       0x1B  /* Y position of row 0 */
#define ROW_SPRITE_Y_STRIDE     0x12  /* Y distance between rows */
#define ROW_SPRITE_ANIM         3     /* animation used by this state */
#define ROW_SPRITE_STATE        0x23  /* state value written to the sprite */
#define ROW_SPRITE_ANIM_SETUP   4     /* animation request written before placing */

/* Place a row sprite in state 0x23 at its row position, then switch it to
 * animation 3, reloading animation data only if that animation is not already
 * the current one. */
static void place_row_sprite_state23_anim3(u32 sprite, u32 row) {
    ST8(sprite + SPRITE_OFS_STATE, ROW_SPRITE_STATE);
    ST8(sprite + SPRITE_OFS_ANIM_REQ, ROW_SPRITE_ANIM_SETUP);

    u32 row_index = (u32)LD16(row + ROW_OFS_INDEX);
    u32 y = ROW_SPRITE_Y_BASE_submenu_placeRowSpriteState23Anim3_81188EC + row_index * ROW_SPRITE_Y_STRIDE;
    call_sprite_setCoordinates_submenu_placeRowSpriteState23Anim3_81188EC(ROW_SPRITE_X_submenu_placeRowSpriteState23Anim3_81188EC, y, sprite);

    ST8(sprite + SPRITE_OFS_ANIM_REQ, ROW_SPRITE_ANIM);
    u32 current_anim = (u32)LD8(sprite + SPRITE_OFS_ANIM_CUR);
    if (current_anim != ROW_SPRITE_ANIM) {
        call_sprite_setAnimation_submenu_placeRowSpriteState23Anim3_81188EC(ROW_SPRITE_ANIM, sprite);
        call_sprite_loadAnimationData_submenu_placeRowSpriteState23Anim3_81188EC(sprite);
    }
}

/* submenu_placeRowSpriteState23Anim3_81188EC: 081188EC-0811891C THUMB
 *   inputs:  r5 (sprite), r6 (row data), lr
 *   outputs: r5 (unchanged)
 *   clobbers: nz c v r0 r1 r2 r3 lr
 *   preserved: r4 r5 r6 r7 */
Next submenu_placeRowSpriteState23Anim3_81188EC(void) {
    place_row_sprite_state23_anim3(R5, R6);
    RETURN_TO_CALLER();
}

/* ── npc_updateState23 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; bool z, n; } call_submenu_easeLinkedRecordToSlot_8118AB0_result;
/* register form: generated wrapper: submenu_easeLinkedRecordToSlot_8118AB0 has no typed C interface yet */
static inline call_submenu_easeLinkedRecordToSlot_8118AB0_result call_submenu_easeLinkedRecordToSlot_8118AB0(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(submenu_easeLinkedRecordToSlot_8118AB0);
    return (call_submenu_easeLinkedRecordToSlot_8118AB0_result){ R4, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_npc_updateState23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_loadAnimationData_result_npc_updateState23;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_npc_updateState23 call_sprite_loadAnimationData_npc_updateState23(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_npc_updateState23){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* npc_updateState23 (0x08118998): set state 0x23. If the ease step reports
 * equal (Z set), flag the partner (+0xD = 1). Then request animation 4 and,
 * if it differs from the current animation, restart the animation.
 * Returns the npc pointer in r5 as the callees leave it. */

#define NPC_STATE_23              0x23
#define NPC_ANIM_REQUEST_OFS      0xC   /* requested animation index */
#define NPC_ANIM_CURRENT_OFS      0xD   /* animation currently playing */
#define PARTNER_FLAG_OFS          0xD
#define PARTNER_FLAG_SET          1
#define ANIM_REQUEST_4            4

static u32 update_state_23(u32 npc, u32 partner) {
    call_submenu_easeLinkedRecordToSlot_8118AB0_result ease;

    ST8(npc, NPC_STATE_23);

    ease = call_submenu_easeLinkedRecordToSlot_8118AB0(npc, partner);
    npc = ease.r5;
    partner = ease.r6;
    if (ease.z)  /* Z set: the ease step finished */
        ST8(partner + PARTNER_FLAG_OFS, PARTNER_FLAG_SET);

    ST8(npc + NPC_ANIM_REQUEST_OFS, ANIM_REQUEST_4);
    {
        u8 requested = LD8(npc + NPC_ANIM_REQUEST_OFS);
        u8 current = LD8(npc + NPC_ANIM_CURRENT_OFS);
        if (requested != current) {
            call_sprite_setAnimation_npc_updateState23(requested, npc);
            npc = call_sprite_loadAnimationData_npc_updateState23(npc).r5;
        }
    }
    return npc;
}

Next npc_updateState23(void) {
    R5 = update_state_23(R5, R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpStartLinkedRecordEase_81189C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; bool z, n; } call_submenu_easeLinkedRecordToSlot_8118AB0_result_sub_81189C0;
/* register form: generated wrapper: submenu_easeLinkedRecordToSlot_8118AB0 has no typed C interface yet */
static inline call_submenu_easeLinkedRecordToSlot_8118AB0_result_sub_81189C0 call_submenu_easeLinkedRecordToSlot_8118AB0_sub_81189C0(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(submenu_easeLinkedRecordToSlot_8118AB0);
    return (call_submenu_easeLinkedRecordToSlot_8118AB0_result_sub_81189C0){ R4, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Mark the record at `record` as active, ease its linked record toward its
 * slot, and note in byte 0xD of `menu` whether the easing returned non-zero
 * (Z clear). */
static void start_linked_record_ease(u32 record, u32 menu) {
    ST8(record, 1);

    bool ease_zero = call_submenu_easeLinkedRecordToSlot_8118AB0_sub_81189C0(record, menu).z;

    ST8(menu + 0xD, ease_zero ? 0 : 1);
}

/* battleObject_beastSpStartLinkedRecordEase_81189C0(r5 = record, r6 = menu state); r5 is left as it was */
Next battleObject_beastSpStartLinkedRecordEase_81189C0(void) {
    start_linked_record_ease(R5, R6);
    RETURN_TO_CALLER();
}

/* ── sub_81189D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_submenu_easeLinkedRecordToSlot_8118AB0_result_sub_81189D4;
/* register form: generated wrapper: submenu_easeLinkedRecordToSlot_8118AB0 has no typed C interface yet */
static inline call_submenu_easeLinkedRecordToSlot_8118AB0_result_sub_81189D4 call_submenu_easeLinkedRecordToSlot_8118AB0_sub_81189D4(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(submenu_easeLinkedRecordToSlot_8118AB0);
    return (call_submenu_easeLinkedRecordToSlot_8118AB0_result_sub_81189D4){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Value written to the record's first byte before easing it toward its slot. */
#define EASE_RECORD_FIRST_BYTE 0x23

/* Set the record's leading byte, then run one easing step of the linked record toward its slot.
 * r6 is passed straight through to the easing routine. */
static void start_linked_record_ease_sub_81189D4(u32 record, u32 context) {
    ST8(record, EASE_RECORD_FIRST_BYTE);
    call_submenu_easeLinkedRecordToSlot_8118AB0_sub_81189D4(record, context);
}

/* sub_81189D4(r5 = record, r6 = context); r5 is left unchanged */
Next sub_81189D4(void) {
    start_linked_record_ease_sub_81189D4(R5, R6);
    RETURN_TO_CALLER();
}

/* ── sub_81189E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_81189E0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_loadAnimationData_result_sub_81189E0;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_81189E0 call_sprite_loadAnimationData_sub_81189E0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_81189E0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets in the object at r5 (names inferred from how this function uses them). */
#define OBJ_FLAGS            0x00
#define OBJ_ANIM             0x0C   /* requested animation */
#define OBJ_ANIM_LOADED      0x0D   /* compared against OBJ_ANIM to skip a reload */
/* Offset in the data block at r6. */
#define DATA_STARTED_FLAG    0x0D

/* Set the object's flags, mark its data as started and switch it to animation 2,
 * restarting the sprite animation only if it is not already the current one. */
static void start_object_animation_2(u32 obj, u32 data) {
    ST8(obj + OBJ_FLAGS, 0x23);
    ST8(data + DATA_STARTED_FLAG, 1);
    ST8(obj + OBJ_ANIM, 2);

    u8 anim = LD8(obj + OBJ_ANIM);
    if (anim != LD8(obj + OBJ_ANIM_LOADED)) {
        call_sprite_setAnimation_sub_81189E0(anim, obj);
        call_sprite_loadAnimationData_sub_81189E0(obj);
    }
}

/* sub_81189E0(r5 = object, r6 = its data block) */
Next sub_81189E0(void) {
    start_object_animation_2(R5, R6);
    RETURN_TO_CALLER();
}

/* ── submenu_placeRowSpriteState1Anim3_8118A58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sprite_setCoordinates_result_submenu_placeRowSpriteState1Anim3_8118A58;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_submenu_placeRowSpriteState1Anim3_8118A58 call_sprite_setCoordinates_submenu_placeRowSpriteState1Anim3_8118A58(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_submenu_placeRowSpriteState1Anim3_8118A58){ R3 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_submenu_placeRowSpriteState1Anim3_8118A58(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_loadAnimationData_result_submenu_placeRowSpriteState1Anim3_8118A58;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_submenu_placeRowSpriteState1Anim3_8118A58 call_sprite_loadAnimationData_submenu_placeRowSpriteState1Anim3_8118A58(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_submenu_placeRowSpriteState1Anim3_8118A58){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets within the row sprite state (sprite) and the row record (row). */
#define ROW_SPRITE_ACTIVE_OFS    0x00  /* set to 1 once the row sprite is placed */
#define ROW_SPRITE_STATE_OFS     0x0C  /* sprite state counter, set to 4 then 3 */
#define ROW_SPRITE_ANIM_OFS      0x0D  /* animation currently loaded */
#define ROW_RECORD_INDEX_OFS     0x20  /* u16 row index within the list */

#define ROW_SPRITE_X             0x88
#define ROW_SPRITE_Y_BASE        0x1B
#define ROW_SPRITE_Y_STEP        0x12  /* pixels between list rows */
#define ROW_STATE_PLACED         4
#define ROW_STATE_ANIM3          3
#define ROW_ANIM_STATE1_ANIM3    3

/* Place a row sprite at its list position and start its animation,
 * reloading the animation only when it is not already the one wanted. */
static void place_row_sprite_state1_anim3(u32 sprite, u32 row) {
    u16 rowIndex = LD16(row + ROW_RECORD_INDEX_OFS);
    u32 y = ROW_SPRITE_Y_BASE + (u32)rowIndex * ROW_SPRITE_Y_STEP;

    ST8(sprite + ROW_SPRITE_ACTIVE_OFS, 1);
    ST8(sprite + ROW_SPRITE_STATE_OFS, ROW_STATE_PLACED);

    call_sprite_setCoordinates_submenu_placeRowSpriteState1Anim3_8118A58(ROW_SPRITE_X, y, sprite);

    ST8(sprite + ROW_SPRITE_STATE_OFS, ROW_STATE_ANIM3);

    u8 currentAnim = LD8(sprite + ROW_SPRITE_ANIM_OFS);
    if (currentAnim != ROW_ANIM_STATE1_ANIM3) {
        call_sprite_setAnimation_submenu_placeRowSpriteState1Anim3_8118A58(ROW_ANIM_STATE1_ANIM3, sprite);
        call_sprite_loadAnimationData_submenu_placeRowSpriteState1Anim3_8118A58(sprite);
    }
}

/* submenu_placeRowSpriteState1Anim3_8118A58 (r5 = sprite, r6 = row record) */
Next submenu_placeRowSpriteState1Anim3_8118A58(void) {
    place_row_sprite_state1_anim3(R5, R6);
    RETURN_TO_CALLER();
}

/* ── sprite_applyAnimRequest ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sprite_applyAnimRequest(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r4, r5; } call_sprite_loadAnimationData_result_sprite_applyAnimRequest;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_applyAnimRequest call_sprite_loadAnimationData_sprite_applyAnimRequest(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_applyAnimRequest){ R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sprite_applyAnimRequest;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_applyAnimRequest call_sprite_update_sprite_applyAnimRequest(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_applyAnimRequest){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_applyAnimRequest: 08118A88-08118AA8 THUMB, bn6f asm32.s:22732
 *
 * Marks the sprite's animation request as pending. If the requested animation
 * (byte +0x0D) differs from the current one (byte +0x0C), switch to it and
 * load its data. Then always update the sprite.
 * Returns the sprite pointer unchanged (r5). */
static u32 sprite_apply_anim_request(u32 sprite) {
    ST8(sprite, 1);                              /* mark request pending */
    ST8(sprite + 0xC, 0);                        /* clear current animation */

    u8 current_anim = LD8(sprite + 0xC);
    u8 requested_anim = LD8(sprite + 0xD);

    if (current_anim != requested_anim) {
        call_sprite_setAnimation_sprite_applyAnimRequest(current_anim, sprite);
        call_sprite_loadAnimationData_sprite_applyAnimRequest(sprite);
    }

    call_sprite_update_sprite_applyAnimRequest(sprite);
    return sprite;
}

/* Thin adapter: r5 = sprite pointer, in and out. */
Next sprite_applyAnimRequest(void) {
    R5 = sprite_apply_anim_request(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_easeLinkedRecordToSlot_8118AB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: table_getNextLinkedRecord_8118B98 has no typed C interface yet */
static inline u32 call_table_getNextLinkedRecord_8118B98(u32 r5) {
    R5 = r5;
    GUEST_CALL(table_getNextLinkedRecord_8118B98);
    return R0;
}

u32 step_halfway_to_target(u32 current, u32 target);
/* generated wrapper: calc_stepHalfwayToTarget_8118320 calls its typed function step_halfway_to_target directly (C values, no guest registers) */
static inline u32 call_calc_stepHalfwayToTarget_8118320_submenu_easeLinkedRecordToSlot_8118AB0(u32 current, u32 target) {
    return step_halfway_to_target(current, target);
}

/* One axis of the record's position: step halfway from the current coordinate
 * toward the target, store the new 16-bit value, and return the full result
 * (the original compares the unnarrowed result against the target). */
static u32 ease_coordinate_toward(u32 target, u32 coord_addr) {
    u32 current = LD16(coord_addr);
    u32 stepped = call_calc_stepHalfwayToTarget_8118320_submenu_easeLinkedRecordToSlot_8118AB0(target, current);
    ST16(coord_addr, stepped);
    return stepped;
}

/* Ease a linked record's x and y toward the slot position given by obj's
 * fields. Returns how many of the two axes reached their target this frame. */
static u32 ease_linked_record_to_slot(u32 cursor, u32 obj) {
    u32 arrived_count = 0;
    u32 linked = call_table_getNextLinkedRecord_8118B98(cursor);

    /* Per-slot offset table: two bytes (x, y) for each value of obj+0xF */
    u32 offset_entry = A_byte_8118B40 + 2 * LD8(obj + 0xF);

    /* X axis: slot column in 20-unit cells plus the table offset */
    u32 target_x = LD16(obj + 0x28) * 20 + LD8(offset_entry);
    if (ease_coordinate_toward(target_x, linked + 0xC) == target_x)
        arrived_count++;

    /* Y axis: slot row in 20-unit cells plus the table offset */
    u32 target_y = LD16(obj + 0x2C) * 20 + LD8(offset_entry + 1);
    if (ease_coordinate_toward(target_y, linked + 0xE) == target_y)
        arrived_count++;

    return arrived_count;
}

/* submenu_easeLinkedRecordToSlot_8118AB0: r5 = cursor, r6 = object.
 * Returns the arrival count in r0; flags are set as cmp r0, #2 (Z set when both arrived). */
Next submenu_easeLinkedRecordToSlot_8118AB0(void) {
    u32 arrived_count = ease_linked_record_to_slot(R5, R6);
    R0 = arrived_count;
    SET_FLAGS_CMP(arrived_count, 2);
    RETURN_TO_CALLER();
}

/* ── table_getNextLinkedRecord_8118B98 ── */
/* Step from one record of a linked table to the next: the high nibble of
 * the byte at offset 2 within each record holds the stride (in units of
 * 16 bytes) to the following entry, so the returned pointer is the base
 * plus that stride. This is the usual "follow the link" helper used when
 * walking chains of these small records. */
static u32 next_record(u32 record) {
    u32 stride = (LD8(record + 2) >> 4) << 4;   /* high nibble * 16 */
    return record + stride;
}

Next table_getNextLinkedRecord_8118B98(void) {
    R0 = next_record(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelCursor_8118BC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_battleObject_initPanelCursor_8118BC8;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_battleObject_initPanelCursor_8118BC8 call_initGuiSprite_8002770_battleObject_initPanelCursor_8118BC8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_battleObject_initPanelCursor_8118BC8){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initPanelCursor_8118BC8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initPanelCursor_8118BC8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initPanelCursor_8118BC8 call_sprite_loadAnimationData_battleObject_initPanelCursor_8118BC8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initPanelCursor_8118BC8){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_initPanelCursor_8118BC8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_battleObject_initPanelCursor_8118BC8;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_initPanelCursor_8118BC8 call_sprite_setPriority_8002E14_battleObject_initPanelCursor_8118BC8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_initPanelCursor_8118BC8){ R1, R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battleObject_initPanelCursor_8118BC8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battleObject_initPanelCursor_8118BC8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initPanelCursor_8118BC8;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initPanelCursor_8118BC8 call_sprite_setSubEntryPaletteBank_800304A_battleObject_initPanelCursor_8118BC8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initPanelCursor_8118BC8){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initPanelCursor_8118BC8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setCoordinates_result_battleObject_initPanelCursor_8118BC8;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_battleObject_initPanelCursor_8118BC8 call_sprite_setCoordinates_battleObject_initPanelCursor_8118BC8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_battleObject_initPanelCursor_8118BC8){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5, r10, r11; } call_battleObject_updateByType_8118C2C_result;
/* register form: generated wrapper: battleObject_updateByType_8118C2C has no typed C interface yet */
static inline call_battleObject_updateByType_8118C2C_result call_battleObject_updateByType_8118C2C(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_updateByType_8118C2C);
    return (call_battleObject_updateByType_8118C2C_result){ R2, R3, R5, R10, R11 };
}

/* battleObject_initPanelCursor_8118BC8 (08118BC8): set up a battle object as a
 * panel cursor. `object` is the cursor object (r5), `owner` is the object that
 * supplies the panel row (r6). Returns the final state of the trailing
 * battleObject_updateByType call (r2, r3, r5, r10, r11). */
static call_battleObject_updateByType_8118C2C_result init_panel_cursor(u32 object, u32 owner) {
    call_initGuiSprite_8002770_result_battleObject_initPanelCursor_8118BC8 gui;
    call_sprite_loadAnimationData_result_battleObject_initPanelCursor_8118BC8 anim;
    u32 row;

    ST8(object, 0x23);                                  /* object type tag */

    /* The callees return the object pointer in r5 and the owner in r6. */
    gui = call_initGuiSprite_8002770_battleObject_initPanelCursor_8118BC8(0x13, A_unk_2021FF0, object);
    object = gui.r5;
    owner = gui.r6;

    call_sprite_setAnimation_battleObject_initPanelCursor_8118BC8(0, object);
    anim = call_sprite_loadAnimationData_battleObject_initPanelCursor_8118BC8(object);
    object = anim.r5;
    call_sprite_noShadow_battleObject_initPanelCursor_8118BC8(object);
    call_sprite_setPriority_8002E14_battleObject_initPanelCursor_8118BC8(3, object);
    call_slotList_storeHalfwordAndClearField_800306C_battleObject_initPanelCursor_8118BC8(0x1E0, object);
    call_sprite_setSubRecordFieldA_8003060_battleObject_initPanelCursor_8118BC8(4, object);
    call_sprite_setSubEntryPaletteBank_800304A_battleObject_initPanelCursor_8118BC8(6, object);
    call_sprite_setPalette_battleObject_initPanelCursor_8118BC8(0, object);
    ST8(object + 8, 4);

    /* Screen X is fixed at 0x80; screen Y is 0x1B plus 20 pixels per row of the owner. */
    row = LD16(owner + 0x20);
    call_sprite_setCoordinates_battleObject_initPanelCursor_8118BC8(0x80, 0x1B + row * 0x14, object);

    ST8(object + 0xC, 0xFF);
    ST8(object + 0xD, 0xFF);

    return call_battleObject_updateByType_8118C2C(object, owner);
}

/* battleObject_initPanelCursor_8118BC8(r5 = object, r6 = owner) -> r2 r3 r5 r10 r11 */
Next battleObject_initPanelCursor_8118BC8(void) {
    call_battleObject_updateByType_8118C2C_result res = init_panel_cursor(R5, R6);
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateByType_8118C2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_battleObject_updateByType_8118C2C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_updateByType_8118C2C call_sprite_update_battleObject_updateByType_8118C2C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_updateByType_8118C2C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_updateByType_8118C2C: 08118C2C-08118C84 THUMB
 *
 * Saves the object's byte at +0xC into +0xD, dispatches to a handler chosen by
 * the byte at type_ptr+2 (a byte offset into the handler table), then runs
 * sprite_update on the object.
 *
 * Assumption: the dispatched handler leaves r5 holding the object pointer.
 * sprite_update is passed obj directly, not r5 as the handler left it.
 */

/* Calls the handler at `handler` with r5 = obj and r6 = type_ptr, as the original does.
 * Register form: the handler reads r5/r6 and the call is through a code address. */
static void call_type_handler(u32 handler, u32 obj, u32 type_ptr) {
    R5 = obj;
    R6 = type_ptr;
    GUEST_CALL_ADDR(handler);
}

static void battle_object_update_by_type(u32 obj, u32 type_ptr) {
    u32 table_index;
    u32 handler;

    /* Copy the state byte at +0xC into +0xD. */
    ST8(obj + 0xD, LD8(obj + 0xC));

    /* Look up the handler for this object's type. The index is a byte offset into the table. */
    table_index = LD8(type_ptr + 2);
    handler = LD32(A_off_8118C48 + table_index);

    call_type_handler(handler, obj, type_ptr);

    /* Then refresh the sprite. */
    call_sprite_update_battleObject_updateByType_8118C2C(obj);
}

/* battleObject_updateByType_8118C2C(r5 = obj, r6 = type_ptr, r10 unchanged) */
Next battleObject_updateByType_8118C2C(void) {
    battle_object_update_by_type(R5, R6);
    RETURN_TO_CALLER();
}

/* ── setFlagTrue_8118C84 ── */
/* Marks a flag byte as set (true).
 * Returns 1, the value the original leaves behind (and sets NZ from). */
static u32 set_flag_true(u8 *flag) {
    *flag = 1;
    return 1;
}

/* setFlagTrue_8118C84(r5 = destination byte) -> r0 = 1, nz set */
Next setFlagTrue_8118C84(void) {
    R0 = set_flag_true(G(u8, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8118D54 ── */
/* Address of the 16-byte-aligned record inside the object at `object`: the high
 * nibble of the byte at +2 selects which 0x10-byte step past the object's start. */
static u32 object_record_by_high_nibble(u32 object) {
    u32 offset = LD8(object + 2) & 0xF0;
    return object + offset;
}

/* sub_8118D54(r5 = object) -> r0 = record address */
Next sub_8118D54(void) {
    R0 = object_record_by_high_nibble(R5);
    RETURN_TO_CALLER();
}

/* ── spawn_updateGuiSpriteEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_spawn_updateGuiSpriteEntry;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_spawn_updateGuiSpriteEntry call_sprite_update_spawn_updateGuiSpriteEntry(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_spawn_updateGuiSpriteEntry){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the GUI sprite entry's handler for its current state. The state byte is
 * already a byte offset into the handler table.
 * Returns r5 as the handler leaves it, which is the object sprite_update then works on. */
static u32 run_gui_sprite_handler(u32 handler, u32 state_offset, u32 entry) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state_offset;
    R5 = entry;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* Per-frame update of a GUI sprite entry: state logic first, then sprite animation. */
static void update_gui_sprite_entry(u32 entry) {
    u32 state_offset = LD8(entry + 9);
    u32 handler = LD32(A_off_8118DF8 + state_offset);

    entry = run_gui_sprite_handler(handler, state_offset, entry);
    call_sprite_update_spawn_updateGuiSpriteEntry(entry);
}

/* spawn_updateGuiSpriteEntry(r5 = GUI sprite entry) */
Next spawn_updateGuiSpriteEntry(void) {
    update_gui_sprite_entry(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8118DFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_sub_8118E24_result;
/* register form: generated wrapper: sub_8118E24 has no typed C interface yet */
static inline call_sub_8118E24_result call_sub_8118E24(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_8118E24);
    return (call_sub_8118E24_result){ R5, R6 };
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setUnk0x2c_result_sub_8118DFC;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result_sub_8118DFC call_sprite_setUnk0x2c_sub_8118DFC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result_sub_8118DFC){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run sub_8118E24, then set the sprite's unk0x2c value, picked from a two-entry
 * table (0x08000000 or 0x10000000) by the halfword at +0x30 of the work data.
 * Returns r5 as sub_8118E24 leaves it. */
static u32 update_sprite_unk0x2c(u32 object, u32 work) {
    call_sub_8118E24_result updated = call_sub_8118E24(object, work);
    u32 tableIndex = LD16(updated.r6 + 0x30);
    u32 value = LD32(A_off_8118E14 + tableIndex * 4);

    call_sprite_setUnk0x2c_sub_8118DFC(value, updated.r5);
    return updated.r5;
}

/* sub_8118DFC(r5 = object, r6 = work data) -> r5 */
Next sub_8118DFC(void) {
    R5 = update_sprite_unk0x2c(R5, R6);
    RETURN_TO_CALLER();
}

/* ── npc_getAttachedSubRecordPtr_8118E78 ── */
/* Mask for the part of the header's sprite offset byte that is used as the offset. */
enum { SUB_BLOCK_OFFSET_MASK = 0xF0 };

/* Return the address of a block inside the object. The high nibble of the
 * object's header sprite offset byte gives its offset from the object, in
 * 16-byte units (the low nibble is not part of the offset). */
static u8 *object_sub_block_address(ObjectHeader *object) {
    u32 offset = object->SpriteOffset & SUB_BLOCK_OFFSET_MASK;
    return (u8 *)object + offset;
}

/* npc_getAttachedSubRecordPtr_8118E78(r5 = object) -> r0 = address of the block inside the object */
Next npc_getAttachedSubRecordPtr_8118E78(void) {
    R0 = (u32)(uintptr_t)object_sub_block_address(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastOutSprite_8118EA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_battleObject_initBeastOutSprite_8118EA8;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_battleObject_initBeastOutSprite_8118EA8 call_initGuiSprite_8002770_battleObject_initBeastOutSprite_8118EA8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_battleObject_initBeastOutSprite_8118EA8){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initBeastOutSprite_8118EA8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initBeastOutSprite_8118EA8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initBeastOutSprite_8118EA8 call_sprite_loadAnimationData_battleObject_initBeastOutSprite_8118EA8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initBeastOutSprite_8118EA8){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_initBeastOutSprite_8118EA8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result call_sprite_setPriority_8002E14(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result){ R1, R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result call_sprite_setSubEntryPaletteBank_800304A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initBeastOutSprite_8118EA8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_setObjWindowMode has no typed C interface yet */
static inline void call_sprite_setObjWindowMode(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_setObjWindowMode);
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_battleObject_initBeastOutSprite_8118EA8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r2, r3, r5; } call_sprite_updateWrapper_8118F14_result;
/* register form: generated wrapper: sprite_updateWrapper_8118F14 has no typed C interface yet */
static inline call_sprite_updateWrapper_8118F14_result call_sprite_updateWrapper_8118F14(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_updateWrapper_8118F14);
    return (call_sprite_updateWrapper_8118F14_result){ R2, R3, R5 };
}

/* battleObject_initBeastOutSprite_8118EA8 (08118EA8): set up the beast-out sprite
 * for the battle object in r5, using the animation index at r6+0xF. */
static void battleObject_initBeastOutSprite(u32 obj, u32 objParams) {
    ST8(obj, 0x23);
    call_initGuiSprite_8002770_battleObject_initBeastOutSprite_8118EA8(0x17, A_unk_20226F0, obj);

    u32 animId = LD8(objParams + 0xF);
    call_sprite_setAnimation_battleObject_initBeastOutSprite_8118EA8(animId, obj);
    call_sprite_loadAnimationData_battleObject_initBeastOutSprite_8118EA8(obj);
    call_sprite_noShadow_battleObject_initBeastOutSprite_8118EA8(obj);

    call_sprite_setPriority_8002E14(0, obj);
    call_slotList_storeHalfwordAndClearField_800306C(0x220, obj);
    call_sprite_setSubRecordFieldA_8003060(4, obj);
    call_sprite_setSubEntryPaletteBank_800304A(4, obj);
    call_sprite_setPalette_battleObject_initBeastOutSprite_8118EA8(0, obj);
    call_sprite_setObjWindowMode(obj);
    ST8(obj + 8, 4);

    /* Re-read the animation index: the calls above may have changed memory. */
    u32 coordIndex = LD8(objParams + 0xF);
    u32 coordTable = A_byte_8118F0C + (coordIndex << 1);
    u32 x = LD8(coordTable);
    u32 y = LD8(coordTable + 1);
    call_sprite_setCoordinates_battleObject_initBeastOutSprite_8118EA8(x, y, obj);

    call_sprite_updateWrapper_8118F14(obj);
}

/* Thin adapter: the sprite results are left in r2/r3/r5 by the final wrapper call. */
Next battleObject_initBeastOutSprite_8118EA8(void) {
    battleObject_initBeastOutSprite(R5, R6);
    RETURN_TO_CALLER();
}

/* ── sprite_updateWrapper_8118F14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sub_8118F14;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_8118F14 call_sprite_update_sub_8118F14(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_8118F14){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_updateWrapper_8118F14 is nothing but a tail-call shim around sprite_update: the caller
 * hands it a pointer in r5, it runs the sprite update, and every result --
 * r0-r5, the N/Z/C/V flags, and even the LR the BL leaves behind -- passes
 * straight through to its own caller. The typed function therefore only
 * forwards the call; the adapter unpacks the register results. The flags and
 * LR are outputs the original leaves behind from the callee, and the wrapper
 * call has already left them in place, so they are not set again here. */

static call_sprite_update_result_sub_8118F14 sub_8118F14_forward(u32 object)
{
    return call_sprite_update_sub_8118F14(object);
}

Next sprite_updateWrapper_8118F14(void) {
    call_sprite_update_result_sub_8118F14 res = sub_8118F14_forward(R5);

    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R4 = res.r4;
    R5 = res.r5;

    RETURN_TO_CALLER();
}

/* ── sub_8118F24 ── */
/* sub_8118F24: 08118F24-08118F44 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r2 r3 r5 r10 r11 (left by the handler, not written here)
 *   clobbers (unused by callers): nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr
 *   preserved: -
 *
 * Calls the state handler selected by the byte at object+8. The handler
 * table off_8118F38 holds Thumb code addresses (low bit set). Because the
 * original pops the saved LR after the handler returns, the return address
 * is preserved for RETURN_TO_CALLER().
 */

/* Call a guest code address with r0 = handler and r1 = state, as the
 * original's `mov lr, pc; bx r0` does. */
static void call_state_handler_code(u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Pick the handler for this object's state byte (object+8) and call it. */
static void dispatch_object_state_sub_8118F24(u32 object) {
    u32 state = LD8(object + 8);
    u32 handler = LD32(A_off_8118F38 + state);
    call_state_handler_code(handler, state);
}

/* sub_8118F24: r5 = object pointer. Results come from the handler. */
Next sub_8118F24(void) {
    dispatch_object_state_sub_8118F24(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_initBattle_8118F44 ── */
/* Coordinate table for battle sprites (x,y pairs, indexed by sprite field +5 * 4) */
#define SPRITE_TYPE_INIT        0x23
#define COORD_TABLE_ADDR        A_byte_8118FA4

/* register form: calls loc_8002774 outside this file, which has no typed C interface yet */
static void call_configureSpriteFlag(u32 a1, u32 a2) {
    R0 = a1;
    R1 = a2;
    GUEST_CALL(loc_8002774);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_setAnimation_sub_8118F44(u32 animId) {
    R0 = animId;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_loadAnimationData_sub_8118F44(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void call_noShadow_sub_8118F44(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void call_setPalette_sub_8118F44(u32 palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void call_setPriority_sub_8118F44(u32 priority) {
    R0 = priority;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void call_storeHalfwordAndClear(u32 value) {
    R0 = value;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: calls sprite_setPaletteBankFromIndexTable_81190E0 outside this file, which has no typed C interface yet */
static void call_initSubSlot(void) {
    GUEST_CALL(sprite_setPaletteBankFromIndexTable_81190E0);
}

/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void call_setSubRecordFieldA_sub_8118F44(u32 value) {
    R0 = value;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: calls sprite_setCoordinates outside this file, which has no typed C interface yet */
static void call_setCoordinates(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(sprite_setCoordinates);
}

/* register form: calls sprite_dispatchUpdate_8118FC0 outside this file, which has no typed C interface yet */
static void call_dispatchUpdate(u32 tablePtr) {
    R2 = tablePtr;
    GUEST_CALL(sprite_dispatchUpdate_8118FC0);
}

/* Initialize a battle sprite object: set type, animation, visual properties,
 * coordinates, and dispatch its first update.  sprite is the GBA address
 * of the sprite record (caller's R5). */
static void init_battle_sprite(u32 sprite) {
    /* Mark the sprite as type 0x23 (battle entity). */
    ST8(sprite, SPRITE_TYPE_INIT);

    /* Enable per-sprite configuration slot. */
    call_configureSpriteFlag(8, A_unk_201E284);

    /* Copy animation ID (field +4) into the sub-animation slot (field +0xC). */
    u32 animId = LD8(sprite + 4);
    ST8(sprite + 0xC, animId);

    /* Load and apply the animation, disable shadow. */
    call_setAnimation_sub_8118F44(animId);
    call_loadAnimationData_sub_8118F44();
    call_noShadow_sub_8118F44();

    /* Palette 0, priority 2. */
    call_setPalette_sub_8118F44(0);
    call_setPriority_sub_8118F44(2);

    /* Clear sub-slot halfword and reset state. */
    call_storeHalfwordAndClear(0);
    call_initSubSlot();
    call_setSubRecordFieldA_sub_8118F44(4);

    /* Look up (x, y) from the coordinate table using sprite field +5. */
    u32 offset = (LD8(sprite + 5)) << 2;
    u32 x = LD16(COORD_TABLE_ADDR + offset);
    u32 y = LD16(COORD_TABLE_ADDR + offset + 2);
    call_setCoordinates(x, y);

    /* Set active state (field +8 = 4) and trigger the first update tick. */
    ST8(sprite + 8, 4);
    call_dispatchUpdate(COORD_TABLE_ADDR);
}

/* sprite_initBattle_8118F44(r5 = sprite record pointer) -> void (registers preserved per callee chain) */
Next sprite_initBattle_8118F44(void) {
    init_battle_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchUpdate_8118FC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sprite_dispatchUpdate_8118FC0;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_dispatchUpdate_8118FC0 call_sprite_update_sprite_dispatchUpdate_8118FC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_dispatchUpdate_8118FC0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Indirect call to a dispatch target (bx rN). The target runs with the sprite
 * object in r5 and may leave a different r5, which the sprite_update call below
 * must see, so this returns r5 as the callee left it.
 * register form: the target is a code address read from a table, so there is
 * no typed function to call, and the updated r5 must be carried out of the call. */
static u32 call_dispatch_target(u32 target, u32 sprite) {
    R5 = sprite;
    GUEST_CALL_ADDR(target);
    return R5;
}

/* Run the handler chosen by the sprite's dispatch index, then update the sprite.
 * The index is the byte at sprite+6 and selects a word in the handler table. */
static void update_sprite(u32 sprite) {
    u32 dispatch_index = LD8(sprite + 6);
    u32 handler = LD32(A_off_8118FD8 + (dispatch_index << 2));
    u32 sprite_after_handler = call_dispatch_target(handler, sprite);
    call_sprite_update_sprite_dispatchUpdate_8118FC0(sprite_after_handler);
}

/* sprite_dispatchUpdate_8118FC0(r5 = sprite) -> r2 r3 r5 r10 r11
 * The return address is saved first because the calls above overwrite LR. */
Next sprite_dispatchUpdate_8118FC0(void) {
    u32 return_address = LR;
    update_sprite(R5);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── nullsub_8118FE0 ── */
/* nullsub_8118FE0: a do-nothing routine. Its only job is to return to the caller
 * (the original pushes LR and pops it straight back into PC). Nothing is read,
 * written, or changed, so there is no state to pass in or out. */
static void nullsub_8118FE0_body(void) {
}

/* nullsub_8118FE0: 08118FE0-08118FE4 THUMB, bn6f asm32.s:23515
 *   inputs:  lr
 *   outputs: -
 *   clobbers: -
 *   preserved: - */
Next nullsub_8118FE0(void) {
    nullsub_8118FE0_body();
    RETURN_TO_CALLER();
}

/* ── battleObject_tickStateAndRefreshAnim_8118FE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_8118FE4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2_value, r4_value, object; } call_sprite_loadAnimationData_result_sub_8118FE4;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_8118FE4 call_sprite_loadAnimationData_sub_8118FE4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_8118FE4){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sub_8118FE4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

void set_sub_entry_palette_bank(u32 object);
/* generated wrapper: sprite_setPaletteBankFromIndexTable_81190E0 calls its typed function set_sub_entry_palette_bank directly (C values, no guest registers) */
static inline void call_sub_81190E0(u32 object) {
    set_sub_entry_palette_bank(object);
}

/* Jump to the object's state handler at code address `handler`, with the
 * object passed to it. This is the original's `mov lr, pc; bx r0` through a table entry. */
void call_state_handler(u32 handler, u32 obj) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R5 = obj;
    GUEST_CALL_ADDR(handler);
}

/* Look up the state handler in the handler table (the action byte is a byte
 * offset into it) and jump to it with the object. */
static void call_state_handler_from_table(u32 action_offset, u32 obj) { /* register form: handler table has no struct; call goes through a guest code address */
    u32 handler = LD32(A_off_8119010 + action_offset);
    R0 = handler;
    R5 = obj;
    GUEST_CALL_ADDR(handler);
}

/* Run the object's state handler (chosen by the current action byte), then,
 * if the requested animation (Param1) differs from the current one
 * (DirectionAngle slot), store the new one and reload the sprite's animation.
 * Returns the object's address, which the caller expects to be left behind. */
static u32 tick_state_and_refresh_animation(BattleObject *object, u32 object_address) {
    call_state_handler_from_table(object->CurAction, object_address);

    u8 requested = object->Param1;
    if (requested == object->DirectionAngle)
        return object_address;

    object->DirectionAngle = requested;
    call_sprite_setAnimation_sub_8118FE4(requested, object_address);
    call_sprite_loadAnimationData_sub_8118FE4(object_address);
    call_sprite_noShadow_sub_8118FE4(object_address);
    call_sub_81190E0(object_address);
    return object_address;
}

void update_object_animation(u32 obj) { /* register form: entry used by other files, builds the object pointer from its guest address */
    R5 = tick_state_and_refresh_animation(G(BattleObject, obj), obj);
}

/* battleObject_tickStateAndRefreshAnim_8118FE4(r5 = object) -> r5 */
Next battleObject_tickStateAndRefreshAnim_8118FE4(void) {
    R5 = tick_state_and_refresh_animation(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchEventScript_8119018 ── */
/* register form: calls battle_getPlayerCurState_8137884 outside this file, which has no typed C interface yet */
static u32 lookup_script_entry(u32 index, u32 obj_ptr, u32 script_data) {
    R0 = index;
    R1 = index;
    R2 = obj_ptr;
    R3 = script_data;
    GUEST_CALL(battle_getPlayerCurState_8137884);
    return R0;
}

/* register form: calls chatbox_getTextScriptPointerByIndex_804A24C outside this file, which has no typed C interface yet */
static u32 advance_event_script(u32 value) {
    R0 = value;
    GUEST_CALL(chatbox_getTextScriptPointerByIndex_804A24C);
    return R0;
}

/* register form: calls textGfx_renderScriptToBuffer_3006B94 outside this file, which has no typed C interface yet */
static void run_text_script(u32 r0val, u32 obj_ptr, u32 script_data) {
    R0 = r0val;
    R1 = A_textGfx_renderScriptToBuffer_3006B94 | 1;
    R2 = obj_ptr;
    R3 = script_data;
    R4 = 8;
    R5 = 1;
    R6 = A_dword_86B7AE0;
    R7 = 0;
    GUEST_CALL(textGfx_renderScriptToBuffer_3006B94);
}

/* Dispatch a battle event script for the given object.
 * Writes active-state 4 to the object, resolves the script type from its
 * action byte (offset 3) via two parallel lookup tables, validates the entry,
 * then tail-calls the text-script interpreter. */
static void do_battle_event_script(u32 object) {
    ST8(object + 9, 4);

    u32 index = LD8(object + 3) - 7;
    u32 offset = index << 2;
    u32 obj_table_val = LD32(A_off_811905C + offset);
    u32 script_table_val = LD32(A_byte_811906C + offset);

    u32 validated = lookup_script_entry(index, obj_table_val, script_table_val);
    validated >>= 4;
    validated = advance_event_script(validated);

    run_text_script(validated, obj_table_val, script_table_val);
}

/* battle_dispatchEventScript_8119018(r5 = battle object ptr) -> r0-r3, flags via tail call to textGfx_renderScriptToBuffer_3006B94 */
Next battle_dispatchEventScript_8119018(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    do_battle_event_script(saved_r5);
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7; LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamRowOf8_8119084 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result){ R4, R5, R6, R7 };
}

/* A row of eight 8x16 sprites, drawn left to right. */
#define ROW_SPRITE_COUNT 8
#define ROW_SPRITE_X_STEP (8u << 16)   /* 8 pixels right (X lives in the upper halfword, attr1) */
#define ROW_SPRITE_TILE_STEP 2         /* each 8x16 sprite uses two tiles */
#define ROW_FIRST_VARIANT 7            /* value of the object's byte 3 that selects row 0 */

/* Queue the row of sprites chosen by the byte at object+3 (7, 8 or 9).
 * Each variant has its own screen position and starting tile. */
static void queue_oam_row_of_8(u32 object) {
    u32 table_offset = (LD8(object + 3) - ROW_FIRST_VARIANT) * 4;
    u32 attr2 = LD32(A_byte_81190CC + table_offset);    /* tile, priority and palette */
    u32 attr01 = LD32(A_byte_81190B8 + table_offset);   /* shape, Y and X */

    for (int i = 0; i < ROW_SPRITE_COUNT; i++) {
        call_sprite_queueOamEntryThunk_802FE28(attr01, attr2, 0, 5);
        attr01 += ROW_SPRITE_X_STEP;
        attr2 += ROW_SPRITE_TILE_STEP;
    }
}

/* sprite_queueOamRowOf8_8119084(r5 = object); r5 is left unchanged */
Next sprite_queueOamRowOf8_8119084(void) {
    queue_oam_row_of_8(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_resetScaleAndMakeUnscalable_81190D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result;
/* register form: generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A has no typed C interface yet */
static inline call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result call_sprite_clearScaleCounterAndMakeUnscalable_804668A(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearScaleCounterAndMakeUnscalable_804668A);
    return (call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_resetScaleAndMakeUnscalable_81190D8: clear a sprite's scale counter and mark it unscalable.
 *
 * The original is a bare tail-call stub: it forwards the sprite object
 * pointer in r5 to sprite_clearScaleCounterAndMakeUnscalable_804668A and
 * returns immediately. Everything the caller sees afterwards (r2, r3, the
 * flags, and the untouched r4/r5/r6/r7) is simply whatever that callee
 * leaves behind, so the wrapper's execution of the callee already puts the
 * guest registers in their final state and the adapter has nothing to copy. */

/* Forward the object pointer to the scale-reset routine. The generated
 * wrapper runs the callee in place, leaving its register results (r2, r3,
 * ...) and flags exactly as the original tail call does. */
static void reset_sprite_scale(u32 sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A(sprite);
}

/* sprite_resetScaleAndMakeUnscalable_81190D8(r5 = sprite object pointer) */
Next sprite_resetScaleAndMakeUnscalable_81190D8(void) {
    reset_sprite_scale(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setPaletteBankFromIndexTable_81190E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_sprite_setSubEntryPaletteBank_800304A_result_sub_81190E0;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sub_81190E0 call_sprite_setSubEntryPaletteBank_800304A_sub_81190E0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sub_81190E0){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Palette-bank table: a word at off_81190F4 (value 0x100) indexed by the byte
 * at object+4. The word is passed to sprite_setSubEntryPaletteBank_800304A
 * along with the object pointer. */

/* sprite_setPaletteBankFromIndexTable_81190E0(r5 = object) -> nothing (r0-r3 and flags are clobbered) */
void set_sub_entry_palette_bank(u32 object) {
    u8 table_index = LD8(object + 4);
    u32 palette_value = LD32(A_off_81190F4 + table_index);
    call_sprite_setSubEntryPaletteBank_800304A_sub_81190E0(palette_value, object);
}

Next sprite_setPaletteBankFromIndexTable_81190E0(void) {
    set_sub_entry_palette_bank(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_testFrameParamsMaskC0_81190F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 entry_addr, lookup_aux; bool z, n; } call_getStructFrom2008450_result_sprite_testFrameParamsMaskC0_81190F8;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_sprite_testFrameParamsMaskC0_81190F8 call_getStructFrom2008450_sprite_testFrameParamsMaskC0_81190F8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_sprite_testFrameParamsMaskC0_81190F8){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 attribute_byte, tile_index, flip_disable; } call_sprite_getFrameParameters_result_sprite_testFrameParamsMaskC0_81190F8;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sprite_testFrameParamsMaskC0_81190F8 call_sprite_getFrameParameters_sprite_testFrameParamsMaskC0_81190F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sprite_testFrameParamsMaskC0_81190F8){ R0, R2, R3 };
}

/* Result of the frame-parameter test: flag is 1 when the frame attribute bits (0xC0) are set.
 * preserved_arg is the caller's value, passed through unchanged (the original restores it with pop). */
typedef struct {
    u32 flag;
    u32 preserved_arg;
} frame_mask_result;

#define FRAME_PARAM_MASK_C0 0xC0u

/* Looks up the struct for lookup_key. If it exists, reads its frame parameters and checks the
 * 0xC0 attribute bits. Returns 1 when that check passes, else 0. */
static frame_mask_result test_frame_params_mask_c0(u32 lookup_key, u32 preserved_arg) {
    frame_mask_result res;
    u32 found = 0;

    call_getStructFrom2008450_result_sprite_testFrameParamsMaskC0_81190F8 lookup =
        call_getStructFrom2008450_sprite_testFrameParamsMaskC0_81190F8(lookup_key);
    if (!lookup.z) {
        /* The entry's address is the object whose frame parameters are read. */
        call_sprite_getFrameParameters_result_sprite_testFrameParamsMaskC0_81190F8 params =
            call_sprite_getFrameParameters_sprite_testFrameParamsMaskC0_81190F8(lookup.entry_addr);
        if ((params.attribute_byte & FRAME_PARAM_MASK_C0) != 0)
            found = 1;
    }

    res.flag = found;
    res.preserved_arg = preserved_arg;   /* returned unchanged on every path */
    return res;
}

/* sprite_testFrameParamsMaskC0_81190F8(first argument = lookup key, second argument preserved) -> nz */
Next sprite_testFrameParamsMaskC0_81190F8(void) {
    frame_mask_result res = test_frame_params_mask_c0(R0, R5);
    R0 = res.flag;
    R5 = res.preserved_arg;
    SET_FLAGS_NZ(res.flag);
    RETURN_TO_CALLER();
}

/* ── sub_8119118 ── */
/* sub_8119118(r0):
 * If the global struct lookup succeeds, set its field at offset 8 to 8. */
Next sub_8119118(void) {
    /* Call lookup helper; on success r1 points at the struct. */
    GUEST_CALL(getStructFrom2008450);
    if (!ZERO_FLAG())
        ST8(R1 + 8, 8);
    RETURN_TO_CALLER();
}

/* ── npc_StateModeDispatcher_8119364 ── */
/* npc_StateModeDispatcher_8119364: dispatcher for the state machine object in r5. Reads the mode
 * byte at [r5+8] and calls one of three handlers via the table at
 * off_8119378 (battle_spriteInit_8119384 / battle_dispatchSpriteAction_81196A0 / npc_clearSpriteScaleCounter_8119804).
 *
 * Note the table is indexed with the raw mode byte (`ldr r0, [r0, r1]`), so
 * the byte itself holds the byte offset: 0, 4 or 8, one entry per 4-byte
 * word. The handler is entered with r0 = its own table entry (thumb address)
 * and r1 = the mode byte; r2..r12 and the flags pass through untouched.
 *
 * The original uses the `mov lr, pc; bx r0` trick with LR pointing at the
 * trailing `pop {pc}`, so when the handler returns, that pop returns straight
 * to this function's caller. Net effect: a plain call, with the handler's
 * registers and flags becoming this function's outputs. */
Next npc_StateModeDispatcher_8119364(void) {
    u32 mode = LD8(R5 + 8);

    R1 = mode;
    R0 = LD32(A_off_8119378 + mode); /* handler address, as the callee sees it */

    switch (mode) {
    case 0:
        GUEST_CALL(battle_spriteInit_8119384);
        break;
    case 4:
        GUEST_CALL(battle_dispatchSpriteAction_81196A0);
        break;
    case 8:
        GUEST_CALL(npc_clearSpriteScaleCounter_8119804);
        break;
    default:
        /* Not reachable in practice: the original would jump through a
         * garbage pointer here. */
        break;
    }

    RETURN_TO_CALLER();
}

/* ── battle_spriteInit_8119384 ── */
/*
 * battle_spriteInit_8119384: Initialize a battle sprite object from its character/team indices.
 *
 * Reads char_idx [obj+4] and team_idx [obj+5].  Clears bit 0x10 ("forced")
 * from char_idx if present and marks [obj+0xA].  Writes a sprite-type byte
 * (0x23 for Net.EXE, 0x83 otherwise) to [obj].  If char_idx==0, invokes a
 * special handler.  Then populates the GUI sprite with base graphic, pointer,
 * animation, palette, priority, slot halfword, sub-entry palette bank, and
 * sub-record field A looked up from per-team/per-char tables.  Finally sets
 * object state fields and calls the sprite-finalize tail.
 */

/* register form: calls clearObjectTileBlocks_81195E4 outside this file, which has no typed C interface yet */
static void zero_char_handler(u32 sprite_type) {
    R0 = sprite_type;
    GUEST_CALL(clearObjectTileBlocks_81195E4);
}

/* register form: calls initGuiSprite_8002770 outside this file, which has no typed C interface yet */
static void init_gui_sprite(u8 base_graphic, u32 sprite_ptr, u8 char_idx) {
    R0 = base_graphic;
    R1 = sprite_ptr;
    R4 = char_idx;
    GUEST_CALL(initGuiSprite_8002770);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void set_animation(u8 anim_id) {
    R0 = anim_id;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void load_animation_data(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void disable_shadow(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void set_palette(u32 palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void set_priority(u8 value) {
    R0 = value;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void store_slot_halfword(u32 value) {
    R0 = value;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: calls sprite_setSubEntryPaletteBank_800304A outside this file, which has no typed C interface yet */
static void set_sub_palette_bank(u8 value) {
    R0 = value;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
}

/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void set_sub_record_field_a(u8 value) {
    R0 = value;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: calls object_writeSubstructField30_8002FEC outside this file, which has no typed C interface yet */
static void write_substruct_field30(u32 ptr) {
    R0 = ptr;
    GUEST_CALL(object_writeSubstructField30_8002FEC);
}

/* register form: calls battle_dispatchSpriteAction_81196A0 outside this file, which has no typed C interface yet */
static void finalize_sprite(void) {
    R0 = 0;
    GUEST_CALL(battle_dispatchSpriteAction_81196A0);
}

/* --- typed implementation --- */

static void init_battle_sprite_sub_8119384(u32 obj) {
    /* Read character index; clear the "forced" bit (0x10) if set */
    u8 char_idx = LD8(obj + 4);
    if (char_idx & 0x10) {
        char_idx &= ~0x10;
        ST8(obj + 4, char_idx);
        ST8(obj + 0xA, 1);
    }

    /* Sprite-type byte: 0x23 for Net.EXE (char 1), 0x83 otherwise */
    u8 sprite_type = (char_idx == 1) ? 0x23 : 0x83;
    ST8(obj, sprite_type);

    /* Character 0 triggers a special initial handler */
    if (char_idx == 0)
        zero_char_handler(sprite_type);

    /* Team index used for all per-team table lookups */
    u8 team_idx = LD8(obj + 5);

    /* Look up sprite pointer: off_81191B4[team] -> row, row[char] -> ptr */
    u32 team_row   = LD32(A_off_81191B4 + (team_idx << 2));
    u32 sprite_ptr = LD32(team_row + (char_idx << 2));

    /* Initialize GUI sprite with base graphic and pointer */
    u8 base_graphic = LD8(A_dword_8119624 + char_idx);
    init_gui_sprite(base_graphic, sprite_ptr, char_idx);

    /* Set animation, load data, disable shadow, zero palette */
    u8 anim_id = LD8(A_dword_811963C + char_idx);
    set_animation(anim_id);
    load_animation_data();
    disable_shadow();
    set_palette(0);

    /* Display priority from team/char table */
    u32 prio_table = LD32(A_off_8119208 + (team_idx << 2));
    u8 priority    = LD8(prio_table + char_idx);
    set_priority(priority);

    /* Slot-list halfword from team/char table (stride 4) */
    u32 slot_table = LD32(A_off_8119128 + (team_idx << 2));
    u32 slot_value = LD32(slot_table + (char_idx << 2));
    store_slot_halfword(slot_value);

    /* Sub-entry palette bank from team/char table */
    u32 pal_table = LD32(A_off_8119170 + (team_idx << 2));
    u8 pal_bank   = LD8(pal_table + char_idx);
    set_sub_palette_bank(pal_bank);

    /* Sub-record field A from team/char table */
    u32 fld_table = LD32(A_off_8119228 + (team_idx << 2));
    u8 field_a    = LD8(fld_table + char_idx);
    set_sub_record_field_a(field_a);

    /* Character 0 also writes to the battle-object substruct */
    if (char_idx == 0) {
        u32 sub_ptr = LD32(A_off_811924C + (team_idx << 2));
        write_substruct_field30(sub_ptr);
    }

    /* Set final object state fields.
     * The original does mov r0,#0xFF then strh r0,[r5,#0x10]: THUMB strh
     * stores only the low 16 bits (0x00FF), not 0xFFFF. */
    ST8(obj + 0x08, 4);
    ST16(obj + 0x10, 0x00FF);
    ST8(obj + 0x0D, 0xFF);
    ST16(obj + 0x1A, 0x00FF);
    ST8(obj + 0x13, 0);

    /* Tail: finalize */
    finalize_sprite();
}

/* battle_spriteInit_8119384(r5 = battle sprite object pointer) -> r0-r5, lr, nz/c/v via callee */
Next battle_spriteInit_8119384(void) {
    init_battle_sprite_sub_8119384(R5);
    RETURN_TO_CALLER();
}
