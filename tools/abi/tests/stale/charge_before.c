/* battle_ai_updatePowerAttackCharge_8012EBC before the 2026-12-21 audit: the AI data pointer came back from r4. */
/* expect battle_ai_updatePowerAttackCharge_8012EBC: r4 */
/* ── battle_ai_updatePowerAttackCharge_8012EBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_battle_isTimeStop_result_battle_ai_updatePowerAttackCharge_8012EBC;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battle_ai_updatePowerAttackCharge_8012EBC call_battle_isTimeStop_battle_ai_updatePowerAttackCharge_8012EBC(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battle_ai_updatePowerAttackCharge_8012EBC){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; bool z, n; } call_returnBoolIfAIDataFlagsAreSet_8012F3E_result_battle_ai_updatePowerAttackCharge_8012EBC;
/* register form: generated wrapper: returnBoolIfAIDataFlagsAreSet_8012F3E has no typed C interface yet */
static inline call_returnBoolIfAIDataFlagsAreSet_8012F3E_result_battle_ai_updatePowerAttackCharge_8012EBC call_returnBoolIfAIDataFlagsAreSet_8012F3E_battle_ai_updatePowerAttackCharge_8012EBC(u32 r5) {
    R5 = r5;
    GUEST_CALL(returnBoolIfAIDataFlagsAreSet_8012F3E);
    return (call_returnBoolIfAIDataFlagsAreSet_8012F3E_result_battle_ai_updatePowerAttackCharge_8012EBC){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r4; } call_DeterminePowerAttackChargeTime_result;
/* register form: generated wrapper: DeterminePowerAttackChargeTime has no typed C interface yet */
static inline call_DeterminePowerAttackChargeTime_result call_DeterminePowerAttackChargeTime(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(DeterminePowerAttackChargeTime);
    return (call_DeterminePowerAttackChargeTime_result){ R0, R4 };
}

typedef struct { u32 r0; } call_GetAIData_Unk_44_Flag_result_battle_ai_updatePowerAttackCharge_8012EBC;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result_battle_ai_updatePowerAttackCharge_8012EBC call_GetAIData_Unk_44_Flag_battle_ai_updatePowerAttackCharge_8012EBC(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result_battle_ai_updatePowerAttackCharge_8012EBC){ R0 };
}

/* battle_ai_updatePowerAttackCharge_8012EBC: advances the power attack charge
 * of a battle object's AI data each frame. Takes the battle object in r5.
 * Returns nothing; the original's register contract lists no outputs. */

/* Stop charging: clear the button, charge time and state. */
static void clear_power_attack(AIData *aiData) {
    aiData->PwrAtkButton = 0;
    aiData->PwrAtkCurChargeTime = 0;
    aiData->PwrAtkState = 0;
}

/* Restart the charge counter and state, keeping the button value. */
static void reset_charge_and_state(AIData *aiData) {
    aiData->PwrAtkCurChargeTime = 0;
    aiData->PwrAtkState = 0;
}

void update_power_attack_charge(BattleObject *battleObject) {
    u32 aiData = battleObject->AIDataPtr;

    /* Nothing advances while time is stopped. */
    if (!call_battle_isTimeStop_battle_ai_updatePowerAttackCharge_8012EBC().z)
        return;

    /* Not a power attack state for this object: clear everything. */
    if (call_returnBoolIfAIDataFlagsAreSet_8012F3E_battle_ai_updatePowerAttackCharge_8012EBC((u32)(uintptr_t)battleObject).z) {
        clear_power_attack(G(AIData, aiData));
        return;
    }

    /* The callee returns the maximum charge time and also leaves r4 set;
     * the original keeps using that r4 as the AI data pointer afterwards. */
    call_DeterminePowerAttackChargeTime_result charge =
        call_DeterminePowerAttackChargeTime(G(AIData, aiData)->PwrAtkButton, (u32)(uintptr_t)battleObject);
    u32 maxChargeTime = charge.r0;
    aiData = charge.r4;

    u32 flags = call_GetAIData_Unk_44_Flag_battle_ai_updatePowerAttackCharge_8012EBC((u32)(uintptr_t)battleObject).r0;

    /* Neither charge flag is set: clear everything. */
    if ((flags & 0x60000) == 0) {
        clear_power_attack(G(AIData, aiData));
        return;
    }

    /* Button press handling. A previous button value other than the new
     * one (and other than 0) restarts the charge. */
    if (flags & 0x20000) {
        u8 previousButton = G(AIData, aiData)->PwrAtkButton;
        G(AIData, aiData)->PwrAtkButton = 1;
        if (previousButton != 0 && previousButton != 1)
            reset_charge_and_state(G(AIData, aiData));
    } else if (flags & 0x40000) {
        u8 previousButton = G(AIData, aiData)->PwrAtkButton;
        G(AIData, aiData)->PwrAtkButton = 2;
        if (previousButton != 0 && previousButton != 2)
            reset_charge_and_state(G(AIData, aiData));
    }

    /* Advance the charge counter by one frame. The comparisons use the
     * unwrapped sum, as the original does before the byte store. */
    u32 chargeTime = (u32)G(AIData, aiData)->PwrAtkCurChargeTime + 1;
    G(AIData, aiData)->PwrAtkCurChargeTime = chargeTime;

    s32 state = 0;  /* 0: not charged yet */
    if (chargeTime < 10) {
        state = 0;
    } else if ((s32)chargeTime < (s32)maxChargeTime) {
        state = 1;  /* charging, past the minimum */
    } else {
        /* Fully charged: clamp the counter to the maximum. */
        G(AIData, aiData)->PwrAtkCurChargeTime = maxChargeTime;
        state = 2;
    }
    G(AIData, aiData)->PwrAtkState = state;
}

/* battle_ai_updatePowerAttackCharge_8012EBC: r5 = battle object */
Next battle_ai_updatePowerAttackCharge_8012EBC(void) {
    update_power_attack_charge(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

