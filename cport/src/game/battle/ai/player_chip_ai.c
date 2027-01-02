/*
 * battle/ai/player_chip_ai.c
 * Picks the next action of the player object from its timers, chips and flags.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_aiAttack_checkMysteryDataUnk_80F02A2 ── */
/* battle_aiAttack_checkMysteryDataUnk_80F02A2 (080F02A2-080F0354, THUMB). Returns 1 (pass) by default.
 * Returns 0 if the attack's timer/cycle counter is nonzero and the battle object's AI flags have the
 * mystery-data bit set. test_mask is the mystery-data bit if the flags were read, otherwise the
 * incoming value. */
#define MYSTERY_DATA_FLAG 0x8000u

struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);

MysteryCheckResult check_mystery_data(BattleObject *battle_object, AIAttackVars *attack_vars, u32 entry_mask,
                                      u32 *ai_data_address) {
    MysteryCheckResult out;
    out.verdict = 1;
    out.test_mask = entry_mask;

    /* No timer or cycles left: nothing to check, the default verdict stands. */
    if (attack_vars->TimerOrCycles == 0) {
        return out;
    }

    /* The flag read also yields the AI data address, and the mystery-data bit stays as the test value. */
    struct AIDataFlagsResult_GetAIDataUnk0x48Flag ai = read_ai_data_flags_GetAIDataUnk0x48Flag(battle_object);
    *ai_data_address = (uintptr_t)ai.ai_data;
    out.test_mask = MYSTERY_DATA_FLAG;
    if (ai.flags & MYSTERY_DATA_FLAG) {
        out.verdict = 0;
    }
    return out;
}

/* The AI data address is kept unless the flags were read. */
Next battle_aiAttack_checkMysteryDataUnk_80F02A2(void) {
    u32 ai_data_address = R3;
    MysteryCheckResult res = check_mystery_data(G(BattleObject, R5), G(AIAttackVars, R7), R1, &ai_data_address);
    R0 = res.verdict;
    R1 = res.test_mask;
    R3 = ai_data_address;
    RETURN_TO_CALLER();
}

/* ── playerAI_sub_80F0354 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2;
} call_battle_networkInvert_result;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result call_battle_networkInvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result){R0, R1, R2};
}

typedef struct {
    u32 r0, r2;
} call_battle_canAllianceAct_800A772_result;
/* register form: generated wrapper: battle_canAllianceAct_800A772 has no typed C interface yet */
static inline call_battle_canAllianceAct_800A772_result call_battle_canAllianceAct_800A772(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_canAllianceAct_800A772);
    return (call_battle_canAllianceAct_800A772_result){R0, R2};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_dispatch_801DA48_result;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result call_dispatch_801DA48(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result){R1, R2, R3,  R4,  R5,  R6,           R7,
                                          R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){R1, R2, R3,  R4,  R5,  R6,           R7,
                                          R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    AIData *r3;
} call_SetAIDataUnk0x48Flag_result_playerAI_sub_80F0354;
/* register form: generated wrapper: SetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_SetAIDataUnk0x48Flag_result_playerAI_sub_80F0354 call_SetAIDataUnk0x48Flag_playerAI_sub_80F0354(
    u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIDataUnk0x48Flag);
    return (call_SetAIDataUnk0x48Flag_result_playerAI_sub_80F0354){G(AIData, R3)};
}

typedef struct {
    AIData *r3;
} call_ClearAIDataUnk0x48Flag_result_playerAI_sub_80F0354;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_playerAI_sub_80F0354 call_ClearAIDataUnk0x48Flag_playerAI_sub_80F0354(
    u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_playerAI_sub_80F0354){G(AIData, R3)};
}

typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result
call_GetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result){R0, R6};
}

typedef struct {
    u32 r0, r1;
    AIData *r3;
    BattleObject *r5;
    u32 r6, r8, r9, r10, r11, r12;
} call_ai_tickPlayerCustomState_result;
u32 tick_player_custom_state(BattleObject *object);
/* register form: generated wrapper: ai_tickPlayerCustomState runs its typed function tick_player_custom_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_ai_tickPlayerCustomState_result call_ai_tickPlayerCustomState(u32 r2, AIData *r3, u32 r4,
                                                                                 BattleObject *r5, u32 r8, u32 r9,
                                                                                 u32 r11, u32 r12) {
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    R0 = tick_player_custom_state(G(BattleObject, R5));
    R4 = r4, R8 = r8, R9 = r9, R11 = r11, R12 = r12;
    return (call_ai_tickPlayerCustomState_result){R0,  R1, G(AIData, R3), G(BattleObject, R5), R6, R8, R9, R10,
                                                  R11, R12};
}

typedef struct {
    u32 r0, r2;
} call_getCurChipInBattleHand_8010004_result;
/* register form: generated wrapper: getCurChipInBattleHand_8010004 has no typed C interface yet */
static inline call_getCurChipInBattleHand_8010004_result call_getCurChipInBattleHand_8010004(u32 r5) {
    R5 = r5;
    GUEST_CALL(getCurChipInBattleHand_8010004);
    return (call_getCurChipInBattleHand_8010004_result){R0, R2};
}

typedef struct {
    u32 r2, r3;
} call_battleObject_tickAITimerFlags_802E4E4_result;
void consume_ai_timer_flags(BattleObject *object, u32 *last_cleared_offset);
/* register form: generated wrapper: battleObject_tickAITimerFlags_802E4E4 runs its typed function consume_ai_timer_flags directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_tickAITimerFlags_802E4E4_result call_battleObject_tickAITimerFlags_802E4E4(u32 r5) {
    R5 = r5;
    consume_ai_timer_flags(G(BattleObject, R5), &R2);
    return (call_battleObject_tickAITimerFlags_802E4E4_result){R2, R3};
}

typedef struct {
    u32 r0, r7;
} call_battle_getAllianceEntryStatus_802E4B8_result;
/* register form: generated wrapper: battle_getAllianceEntryStatus_802E4B8 has no typed C interface yet */
static inline call_battle_getAllianceEntryStatus_802E4B8_result call_battle_getAllianceEntryStatus_802E4B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getAllianceEntryStatus_802E4B8);
    return (call_battle_getAllianceEntryStatus_802E4B8_result){R0, R7};
}

typedef struct {
    u32 r1, r3;
} call_sub_802F068_result;
/* register form: generated wrapper: battle_tickAllianceEntryTimer_802F068 has no typed C interface yet */
static inline call_sub_802F068_result call_sub_802F068(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickAllianceEntryTimer_802F068);
    return (call_sub_802F068_result){R1, R3};
}

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline Rec_ai_handle_normal_turn_entry *call_getEntryPtr_2036120_1D0_802E070(u32 index) {
    return G(Rec_ai_handle_normal_turn_entry, entry_slot_address(index, (u8 *)&unk_2036120).sum);
}

typedef struct {
    u32 r1, r2;
    bool c, v;
} call_object_setAttack0_result_playerAI_sub_80F0354;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_playerAI_sub_80F0354 call_object_setAttack0_playerAI_sub_80F0354(u32 r0,
                                                                                                             u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_playerAI_sub_80F0354){R1, R2, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r3, r5, r6, r8, r9, r10, r11, r12;
} call_sub_802D4C6_result;
/* register form: generated wrapper: playerAI_dispatchPickStateStep_802D4C6 has no typed C interface yet */
static inline call_sub_802D4C6_result call_sub_802D4C6(u32 r2, u32 r3, u32 r4, u32 r5, u32 r8, u32 r9, u32 r11,
                                                       u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(playerAI_dispatchPickStateStep_802D4C6);
    return (call_sub_802D4C6_result){R0, R1, R3, R5, R6, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0;
    AIData *r3;
} call_GetAIData_Unk_44_Flag_result_playerAI_sub_80F0354;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result_playerAI_sub_80F0354 call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result_playerAI_sub_80F0354){R0, G(AIData, R3)};
}

typedef struct {
    u32 r1, r2, r3, r5, r8, r9, r10, r11, r12;
    bool c, v;
} call_ai_useChipAttack_result_playerAI_sub_80F0354;
/* register form: generated wrapper: ai_useChipAttack has no typed C interface yet */
static inline call_ai_useChipAttack_result_playerAI_sub_80F0354 call_ai_useChipAttack_playerAI_sub_80F0354(
    u32 r0, u32 r1, u32 r2, u32 r4, BattleObject *r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ai_useChipAttack);
    return (call_ai_useChipAttack_result_playerAI_sub_80F0354){
        R1, R2, R3, R5, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r3, r4;
    BattleObject *r5;
    u32 r6;
} call_battle_lowHPTileTrigger_8010660_result;
/* register form: generated wrapper: battle_lowHPTileTrigger_8010660 has no typed C interface yet */
static inline call_battle_lowHPTileTrigger_8010660_result call_battle_lowHPTileTrigger_8010660(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_lowHPTileTrigger_8010660);
    return (call_battle_lowHPTileTrigger_8010660_result){R0, R1, R3, R4, G(BattleObject, R5), R6};
}

typedef struct {
    u32 r1;
} call_object_setAttack1_result;
/* register form: generated wrapper: object_setAttack1 has no typed C interface yet */
static inline call_object_setAttack1_result call_object_setAttack1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack1);
    return (call_object_setAttack1_result){R1};
}

typedef struct {
    u32 r0, r3, r5, r8, r9, r10, r11, r12;
} call_calledOnBAtkProbInit_8011764_result;
/* register form: generated wrapper: calledOnBAtkProbInit_8011764 has no typed C interface yet */
static inline call_calledOnBAtkProbInit_8011764_result call_calledOnBAtkProbInit_8011764(u32 r5) {
    R5 = r5;
    GUEST_CALL(calledOnBAtkProbInit_8011764);
    return (call_calledOnBAtkProbInit_8011764_result){R0, R3, R5, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r3, r5, r6, r8, r9, r10, r11, r12;
} call_battle_dispatchBusterAtkHandler_result;
/* register form: generated wrapper: battle_dispatchBusterAtkHandler has no typed C interface yet */
static inline call_battle_dispatchBusterAtkHandler_result call_battle_dispatchBusterAtkHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchBusterAtkHandler);
    return (call_battle_dispatchBusterAtkHandler_result){R0, R3, R5, R6, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1;
} call_object_setAttack2_result;
/* register form: generated wrapper: object_setAttack2 has no typed C interface yet */
static inline call_object_setAttack2_result call_object_setAttack2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack2);
    return (call_object_setAttack2_result){R1};
}

typedef struct {
    u32 r0;
    AIData *r3;
    BattleObject *r5;
    u32 r8, r9, r10, r11, r12;
} call_ai_dispatchBLeftAbility_result;
void dispatch_b_left_ability(AIData *aiData);
/* register form: generated wrapper: ai_dispatchBLeftAbility runs its typed function dispatch_b_left_ability directly (the adapter's statements, no GUEST_CALL) */
static inline call_ai_dispatchBLeftAbility_result call_ai_dispatchBLeftAbility(u32 r2, AIData *r3, u32 r4,
                                                                               BattleObject *r5, u32 r6, u32 r8, u32 r9,
                                                                               u32 r11, u32 r12) {
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    dispatch_b_left_ability(G(AIData, R6));
    return (call_ai_dispatchBLeftAbility_result){R0, G(AIData, R3), G(BattleObject, R5), R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1;
} call_object_setAttack3_result;
/* register form: generated wrapper: object_setAttack3 has no typed C interface yet */
static inline call_object_setAttack3_result call_object_setAttack3(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack3);
    return (call_object_setAttack3_result){R1};
}

typedef struct {
    u32 r0, r3;
    BattleObject *r5;
    u32 r8, r9, r10, r11, r12;
} call_battle_dispatchNaviBonusHandler_result;
void dispatch_navi_bonus(BattleObject *battleObject);
/* register form: generated wrapper: battle_dispatchNaviBonusHandler runs its typed function dispatch_navi_bonus directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_dispatchNaviBonusHandler_result call_battle_dispatchNaviBonusHandler(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    dispatch_navi_bonus(G(BattleObject, R5));
    return (call_battle_dispatchNaviBonusHandler_result){R0, R3, G(BattleObject, R5), R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_playerAI_tryExecuteAttackChip_800FB54_result;
/* register form: generated wrapper: playerAI_tryExecuteAttackChip_800FB54 has no typed C interface yet */
static inline call_playerAI_tryExecuteAttackChip_800FB54_result call_playerAI_tryExecuteAttackChip_800FB54(
    BattleObject *r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R5 = (u32)(uintptr_t)r5;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(playerAI_tryExecuteAttackChip_800FB54);
    return (call_playerAI_tryExecuteAttackChip_800FB54_result){R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r2, r6, r7;
} call_playerObject_checkDirectionButtons_800FA54_result;
/* register form: generated wrapper: playerObject_checkDirectionButtons_800FA54 has no typed C interface yet */
static inline call_playerObject_checkDirectionButtons_800FA54_result call_playerObject_checkDirectionButtons_800FA54(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(playerObject_checkDirectionButtons_800FA54);
    return (call_playerObject_checkDirectionButtons_800FA54_result){R0, R1, R2, R6, R7};
}

typedef struct {
    u32 r0, r4, r6;
} call_battle_getCrossNaviTableByte_8010332_result;
u32 cross_navi_table_byte(BattleObject *object);
/* register form: generated wrapper: battle_getCrossNaviTableByte_8010332 runs its typed function cross_navi_table_byte directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_getCrossNaviTableByte_8010332_result call_battle_getCrossNaviTableByte_8010332(
    BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    R0 = cross_navi_table_byte(G(BattleObject, R5));
    return (call_battle_getCrossNaviTableByte_8010332_result){R0, R4, R6};
}

typedef struct {
    u32 r0, r6;
} call_battle_GetAllianceFactionFromBattleObject_80103A8_result;
u32 alliance_faction_from_battle_object(BattleObject *battleObject);
/* register form: generated wrapper: battle_GetAllianceFactionFromBattleObject_80103A8 runs its typed function alliance_faction_from_battle_object directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_GetAllianceFactionFromBattleObject_80103A8_result
call_battle_GetAllianceFactionFromBattleObject_80103A8(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    R0 = alliance_faction_from_battle_object(G(BattleObject, R5));
    return (call_battle_GetAllianceFactionFromBattleObject_80103A8_result){R0, R6};
}

typedef struct {
    u32 r0, r1, r2, r3, r5, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_aiAttack_initVarsAndStart_80116AE_result;
/* register form: generated wrapper: aiAttack_initVarsAndStart_80116AE has no typed C interface yet */
static inline call_aiAttack_initVarsAndStart_80116AE_result call_aiAttack_initVarsAndStart_80116AE(u32 r0, u32 r1,
                                                                                                   u32 r2, u32 r5,
                                                                                                   u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(aiAttack_initVarsAndStart_80116AE);
    return (call_aiAttack_initVarsAndStart_80116AE_result){
        R0, R1, R2, R3, R5, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2;
    bool z, n, c, v;
} call_object_setAttack4_result;
/* register form: generated wrapper: object_setAttack4 has no typed C interface yet */
static inline call_object_setAttack4_result call_object_setAttack4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack4);
    return (call_object_setAttack4_result){R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r3, r5, r8, r9, r10, r11, r12;
} call_aiAttack_startBoostedAttack_result;
/* register form: generated wrapper: aiAttack_startBoostedAttack has no typed C interface yet */
static inline call_aiAttack_startBoostedAttack_result call_aiAttack_startBoostedAttack(u32 r0, u32 r1, u32 r4, u32 r5,
                                                                                       u32 r6) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(aiAttack_startBoostedAttack);
    return (call_aiAttack_startBoostedAttack_result){R1, R3, R5, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r3;
    BattleObject *r5;
    u32 r6, r7;
} call_battle_applyInvisibleClear_80106C0_result;
/* register form: generated wrapper: battle_applyInvisibleClear_80106C0 has no typed C interface yet */
static inline call_battle_applyInvisibleClear_80106C0_result call_battle_applyInvisibleClear_80106C0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_applyInvisibleClear_80106C0);
    return (call_battle_applyInvisibleClear_80106C0_result){R0, R3, G(BattleObject, R5), R6, R7};
}

typedef struct {
    u32 r3;
    bool c, v;
} call_object_exitAttackState_result_playerAI_sub_80F0354;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_playerAI_sub_80F0354 call_object_exitAttackState_playerAI_sub_80F0354(
    u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_playerAI_sub_80F0354){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r2, r3, r4;
    BattleObject *r5;
    u32 r6, r7;
} call_battleObject_stealChipFromEnemyNavi_8010740_result;
/* register form: generated wrapper: battleObject_stealChipFromEnemyNavi_8010740 has no typed C interface yet */
static inline call_battleObject_stealChipFromEnemyNavi_8010740_result call_battleObject_stealChipFromEnemyNavi_8010740(
    u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_stealChipFromEnemyNavi_8010740);
    return (call_battleObject_stealChipFromEnemyNavi_8010740_result){R0, R2, R3, R4, G(BattleObject, R5), R6, R7};
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
typedef struct {
    u32 addr;
    u32 stride;
} call_getChip8021DA8_result_playerAI_sub_80F0354;
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline call_getChip8021DA8_result_playerAI_sub_80F0354 call_getChip8021DA8_playerAI_sub_80F0354(u32 which_chip) {
    ChipDataPtr result = chip_data_ptr_getChip8021DA8(which_chip);
    return (call_getChip8021DA8_result_playerAI_sub_80F0354){(u32)(uintptr_t)result.addr, result.stride};
}

typedef struct {
    u32 r4;
    BattleObject *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
} call_submenu_refreshChipListLine_result;
/* register form: generated wrapper: submenu_refreshChipListLine has no typed C interface yet */
static inline call_submenu_refreshChipListLine_result call_submenu_refreshChipListLine(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(submenu_refreshChipListLine);
    return (call_submenu_refreshChipListLine_result){R4, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3;
    bool c, v;
} call_battle_drawCardToHand_800FC7C_result;
/* register form: generated wrapper: battle_drawCardToHand_800FC7C has no typed C interface yet */
static inline call_battle_drawCardToHand_800FC7C_result call_battle_drawCardToHand_800FC7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawCardToHand_800FC7C);
    return (call_battle_drawCardToHand_800FC7C_result){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Register mirror used while the function runs. The callees take and return
 * values in guest registers, so the current value of each one is tracked here. */
typedef struct {
    u32 r1, r2, r3, r4;
    BattleObject *r5;
    AIData *r6;
    u32 r7, r8, r9, r11, r12;
} AiRegs;

typedef struct {
    u32 r4; /* entry values of the registers the original saves and restores */
    u32 r6;
    u32 r7;
} PlayerAiResult;

/* Does the alliance of the current battle object count as "network inverted"? */
static bool is_network_inverted(AiRegs *s) {
    call_battle_networkInvert_result r = call_battle_networkInvert(s->r5->Alliance);
    s->r1 = r.r1;
    s->r2 = r.r2;
    return r.r0 != 0;
}

static void dispatch_801DA48_flags(AiRegs *s, u32 flags) {
    call_dispatch_801DA48_result r = call_dispatch_801DA48(flags);
    s->r1 = r.r1;
    s->r2 = r.r2;
    s->r3 = r.r3;
    s->r4 = r.r4;
    s->r5 = G(BattleObject, r.r5);
    s->r8 = r.r8;
    s->r9 = r.r9;
    s->r11 = r.r11;
    s->r12 = r.r12;
}

static void dispatch_801DACC_flags(AiRegs *s, u32 flags) {
    call_dispatch_801DACC_result r = call_dispatch_801DACC(flags);
    s->r1 = r.r1;
    s->r2 = r.r2;
    s->r3 = r.r3;
    s->r4 = r.r4;
    s->r5 = G(BattleObject, r.r5);
    s->r8 = r.r8;
    s->r9 = r.r9;
    s->r11 = r.r11;
    s->r12 = r.r12;
}

static void set_ai_flag48(AiRegs *s, u32 flag) {
    s->r3 = (uintptr_t)call_SetAIDataUnk0x48Flag_playerAI_sub_80F0354(flag, (uintptr_t)s->r5).r3;
}

static void clear_ai_flag48(AiRegs *s, u32 flag) {
    s->r3 = (uintptr_t)call_ClearAIDataUnk0x48Flag_playerAI_sub_80F0354(flag, (uintptr_t)s->r5).r3;
}

/* Clear flag 0x40 on the dispatcher unless the alliance is network inverted. */
static void release_player_hook(AiRegs *s) {
    if (!is_network_inverted(s)) {
        dispatch_801DACC_flags(s, 0x40);
    }
}

/* Drop the 0x10 flag and release the hook (common start of every attack choice). */
static void clear_charge_and_release(AiRegs *s) {
    clear_ai_flag48(s, 0x10);
    release_player_hook(s);
}

/* Normal attack: attack type comes from the buster attack probability init. */
static u32 start_prob_attack(AiRegs *s) {
    clear_charge_and_release(s);
    call_calledOnBAtkProbInit_8011764_result p = call_calledOnBAtkProbInit_8011764((uintptr_t)s->r5);
    s->r3 = p.r3;
    s->r5 = G(BattleObject, p.r5);
    s->r8 = p.r8;
    s->r9 = p.r9;
    s->r11 = p.r11;
    s->r12 = p.r12;
    s->r1 = call_object_setAttack1(p.r0, (uintptr_t)s->r5).r1;
    return 1;
}

static void exit_attack_state_playerAI_sub_80F0354(AiRegs *s) {
    s->r3 = call_object_exitAttackState_playerAI_sub_80F0354((uintptr_t)s->r5, (uintptr_t)s->r6, s->r7).r3;
}

/* Use the chip in chipWord: handle invisible clear / chip stealing, mark the AI
 * flags, refresh the chip list line, draw a card, then release the hook. */
static u32 use_chip(AiRegs *s, u32 chipWord) {
    s->r7 = chipWord;

    call_battle_applyInvisibleClear_80106C0_result inv =
        call_battle_applyInvisibleClear_80106C0(chipWord, (uintptr_t)s->r5);
    s->r3 = inv.r3;
    s->r5 = inv.r5;

    if (inv.r0 != 0) {
        exit_attack_state_playerAI_sub_80F0354(s);
    } else {
        call_battleObject_stealChipFromEnemyNavi_8010740_result steal =
            call_battleObject_stealChipFromEnemyNavi_8010740(s->r7, (uintptr_t)s->r5);
        s->r2 = steal.r2;
        s->r3 = steal.r3;
        s->r4 = steal.r4;
        s->r5 = steal.r5;

        if (steal.r0 != 0) {
            exit_attack_state_playerAI_sub_80F0354(s);
        } else {
            u32 chipId = (s->r7 << 17) >> 17;
            call_getChip8021DA8_result_playerAI_sub_80F0354 cd = call_getChip8021DA8_playerAI_sub_80F0354(chipId);
            u32 chipData = cd.addr;
            s->r2 = cd.stride;
            s->r4 = chipData;

            clear_ai_flag48(s, 0x10);
            set_ai_flag48(s, 0x40);

            s->r1 = 1;
            if ((LD8(chipData + 9) & 1) == 0 && is_network_inverted(s)) {
                s->r3 = (uintptr_t)s->r6 + 0xA0;
                u32 attackChip = LD16(s->r3 + oAIAttackVars_ChipID);
                if (attackChip != 0 && attackChip != 0x185) {
                    s->r1 = LD16(s->r3 + oAIAttackVars_Damage);
                    s->r2 = LD16(s->r3 + oAIAttackVars_AttackBoost);
                    call_submenu_refreshChipListLine_result l =
                        call_submenu_refreshChipListLine(attackChip, s->r1, s->r2);
                    s->r4 = l.r4;
                    s->r5 = l.r5;
                    s->r8 = l.r8;
                    s->r9 = l.r9;
                    s->r11 = l.r11;
                    s->r12 = l.r12;
                }
            }

            s->r3 = (uintptr_t)s->r6 + 0xA0;
            if (LD8(s->r3 + oAIAttackVars_IsInvincible) == 0 && LD8(s->r3 + oAIAttackVars_Unk_1c) != 5) {
                s->r3 = call_battle_drawCardToHand_800FC7C((uintptr_t)s->r5).r3;
            }
        }
    }

    release_player_hook(s);
    return 1;
}

/* Custom-state AI (stats byte >= 0x17). */
static u32 ai_handle_custom_state(AiRegs *s) {
    call_ai_tickPlayerCustomState_result t =
        call_ai_tickPlayerCustomState(s->r2, G(AIData, s->r3), s->r4, s->r5, s->r8, s->r9, s->r11, s->r12);
    s->r1 = t.r1;
    s->r3 = (uintptr_t)t.r3;
    s->r5 = t.r5;
    s->r8 = t.r8;
    s->r9 = t.r9;
    s->r11 = t.r11;
    s->r12 = t.r12;

    if (t.r0 == 1) {
        call_getCurChipInBattleHand_8010004_result c = call_getCurChipInBattleHand_8010004((uintptr_t)s->r5);
        s->r2 = c.r2;
        return use_chip(s, c.r0);
    }
    if (t.r0 == 2) {
        return start_prob_attack(s);
    }
    return t.r0 == 0 ? 0 : 1;
}

/* Regular AI turn (stats byte < 0x17). */
static u32 ai_handle_normal_turn(AiRegs *s) {
    call_battleObject_tickAITimerFlags_802E4E4_result tm = call_battleObject_tickAITimerFlags_802E4E4((uintptr_t)s->r5);
    s->r2 = tm.r2;
    s->r3 = tm.r3;

    u32 status = call_battle_getAllianceEntryStatus_802E4B8((uintptr_t)s->r5).r0;

    if (status == 0xD) {
        Rec_ai_handle_normal_turn_entry *entry = call_getEntryPtr_2036120_1D0_802E070(s->r5->Alliance);
        s->r1 = entry->unk_30;
        if (s->r1 == 0) {
            entry->unk_54 = 0;
            call_object_setAttack0_result_playerAI_sub_80F0354 a =
                call_object_setAttack0_playerAI_sub_80F0354(0x59, (uintptr_t)s->r5);
            s->r1 = a.r1;
            s->r2 = a.r2;
            return 1;
        }

        call_sub_802D4C6_result r =
            call_sub_802D4C6(s->r2, s->r3, s->r4, (uintptr_t)s->r5, s->r8, s->r9, s->r11, s->r12);
        s->r1 = r.r1;
        s->r3 = r.r3;
        s->r5 = G(BattleObject, r.r5);
        s->r8 = r.r8;
        s->r9 = r.r9;
        s->r11 = r.r11;
        s->r12 = r.r12;

        if (r.r0 == 1) {
            s->r3 = (uintptr_t)s->r6 + 0xA0;
            return use_chip(s, LD16(s->r3 + oAIAttackVars_ChipID));
        }
        if (r.r0 == 2) {
            return start_prob_attack(s);
        }
        return r.r0 == 0 ? 0 : 1;
    }

    if (status == 9) {
        call_sub_802F068_result f = call_sub_802F068((uintptr_t)s->r5);
        s->r1 = f.r1;
        s->r3 = f.r3;
        return 1;
    }

    /* Decide what to do from the AI flag word. */
    call_GetAIData_Unk_44_Flag_result_playerAI_sub_80F0354 fl =
        call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354((uintptr_t)s->r5);
    u32 flags = fl.r0;
    s->r3 = (uintptr_t)fl.r3;
    s->r1 = 0x600;

    if (flags & 0x600) {
        s->r1 = 0;
        s->r2 = 0;
        call_ai_useChipAttack_result_playerAI_sub_80F0354 u = call_ai_useChipAttack_playerAI_sub_80F0354(
            flags, 0, 0, s->r4, s->r5, (uintptr_t)s->r6, s->r8, s->r9, s->r11, s->r12);
        s->r1 = u.r1;
        s->r2 = u.r2;
        s->r3 = u.r3;
        s->r5 = G(BattleObject, u.r5);
        s->r8 = u.r8;
        s->r9 = u.r9;
        s->r11 = u.r11;
        s->r12 = u.r12;
        return 1;
    }

    call_battle_lowHPTileTrigger_8010660_result lh = call_battle_lowHPTileTrigger_8010660((uintptr_t)s->r5);
    s->r1 = lh.r1;
    s->r3 = lh.r3;
    s->r4 = lh.r4;
    s->r5 = lh.r5;
    if (lh.r0 != 0) {
        return 1;
    }

    fl = call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354((uintptr_t)s->r5);
    flags = fl.r0;
    s->r3 = (uintptr_t)fl.r3;

    s->r1 = 0x20;
    if (flags & 0x20) {
        clear_charge_and_release(s);
        s->r1 = call_object_setAttack1(0x16, (uintptr_t)s->r5).r1;
        return 1;
    }

    s->r1 = 1;
    if (flags & 1) {
        return start_prob_attack(s);
    }

    s->r1 = 2;
    if (flags & 2) {
        /* Buster attack */
        clear_charge_and_release(s);
        call_battle_dispatchBusterAtkHandler_result b = call_battle_dispatchBusterAtkHandler((uintptr_t)s->r5);
        s->r3 = b.r3;
        s->r5 = G(BattleObject, b.r5);
        s->r8 = b.r8;
        s->r9 = b.r9;
        s->r11 = b.r11;
        s->r12 = b.r12;
        u32 power = s->r6->BPwrAtk;
        s->r1 = power;
        if (power >= 0x21 && power <= 0x26) {
            s->r1 = call_object_setAttack2(b.r0, (uintptr_t)s->r5).r1;
        } else {
            s->r1 = call_object_setAttack1(b.r0, (uintptr_t)s->r5).r1;
        }
        return 1;
    }

    fl = call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354((uintptr_t)s->r5);
    flags = fl.r0;
    s->r3 = (uintptr_t)fl.r3;
    s->r1 = 0x10;
    if (flags & 0x10) {
        /* B+Left ability */
        clear_charge_and_release(s);
        call_ai_dispatchBLeftAbility_result b = call_ai_dispatchBLeftAbility(
            s->r2, G(AIData, s->r3), s->r4, s->r5, (uintptr_t)s->r6, s->r8, s->r9, s->r11, s->r12);
        s->r3 = (uintptr_t)b.r3;
        s->r5 = b.r5;
        s->r8 = b.r8;
        s->r9 = b.r9;
        s->r11 = b.r11;
        s->r12 = b.r12;
        s->r1 = call_object_setAttack3(b.r0, (uintptr_t)s->r5).r1;
        return 1;
    }

    fl = call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354((uintptr_t)s->r5);
    flags = fl.r0;
    s->r3 = (uintptr_t)fl.r3;
    s->r1 = 0x10000000;
    if (flags & 0x10000000) {
        /* Navi bonus */
        clear_charge_and_release(s);
        call_battle_dispatchNaviBonusHandler_result b = call_battle_dispatchNaviBonusHandler(s->r5);
        s->r3 = b.r3;
        s->r5 = b.r5;
        s->r8 = b.r8;
        s->r9 = b.r9;
        s->r11 = b.r11;
        s->r12 = b.r12;
        s->r1 = call_object_setAttack1(b.r0, (uintptr_t)s->r5).r1;
        return 1;
    }

    /* Try to play an attack chip from the hand; 0xFFFF means none was chosen. */
    call_playerAI_tryExecuteAttackChip_800FB54_result ex =
        call_playerAI_tryExecuteAttackChip_800FB54(s->r5, s->r8, s->r9, s->r11, s->r12);
    s->r2 = ex.r2;
    s->r4 = ex.r4;
    s->r5 = G(BattleObject, ex.r5);
    s->r8 = ex.r8;
    s->r9 = ex.r9;
    s->r11 = ex.r11;
    s->r12 = ex.r12;
    s->r3 = 0xFFFF;
    if (ex.r0 != 0xFFFF) {
        return use_chip(s, ex.r0);
    }

    call_playerObject_checkDirectionButtons_800FA54_result dir =
        call_playerObject_checkDirectionButtons_800FA54((uintptr_t)s->r5);
    s->r1 = dir.r1;
    s->r2 = dir.r2;

    if (dir.r0 != 0) {
        call_battle_getCrossNaviTableByte_8010332_result cross = call_battle_getCrossNaviTableByte_8010332(s->r5);
        s->r4 = cross.r4;
        call_battle_GetAllianceFactionFromBattleObject_80103A8_result fac =
            call_battle_GetAllianceFactionFromBattleObject_80103A8(s->r5);
        s->r1 = cross.r0;
        s->r2 = fac.r0;
        call_aiAttack_initVarsAndStart_80116AE_result st =
            call_aiAttack_initVarsAndStart_80116AE(dir.r0, cross.r0, fac.r0, (uintptr_t)s->r5, (uintptr_t)s->r6);
        s->r1 = st.r1;
        s->r2 = st.r2;
        s->r3 = st.r3;
        s->r5 = G(BattleObject, st.r5);
        s->r8 = st.r8;
        s->r9 = st.r9;
        s->r11 = st.r11;
        s->r12 = st.r12;
        return st.r0;
    }

    fl = call_GetAIData_Unk_44_Flag_playerAI_sub_80F0354((uintptr_t)s->r5);
    flags = fl.r0;
    s->r3 = (uintptr_t)fl.r3;
    s->r1 = 0x3000;
    if (flags & 0x3000) {
        call_object_setAttack4_result a = call_object_setAttack4(0x3B, (uintptr_t)s->r5);
        s->r1 = a.r1;
        s->r2 = a.r2;
        return a.r0;
    }

    u32 teardown = s->r6->QueuedAttackBoost;
    if (teardown != 0) {
        call_battle_getCrossNaviTableByte_8010332_result cross = call_battle_getCrossNaviTableByte_8010332(s->r5);
        s->r4 = cross.r4;
        s->r1 = cross.r0;
        call_aiAttack_startBoostedAttack_result bo =
            call_aiAttack_startBoostedAttack(teardown, cross.r0, s->r4, (uintptr_t)s->r5, (uintptr_t)s->r6);
        s->r1 = bo.r1;
        s->r3 = bo.r3;
        s->r5 = G(BattleObject, bo.r5);
        s->r8 = bo.r8;
        s->r9 = bo.r9;
        s->r11 = bo.r11;
        s->r12 = bo.r12;
    }
    return 0;
}

static PlayerAiResult playerAI_sub_80F0354_typed(AIData *r3, u32 r4, BattleObject *r5, u32 r8, u32 r9, u32 r11, u32 r12,
                                                 u32 r6, u32 r7) {
    AiRegs regs = {0, 0, (uintptr_t)r3, r4, r5, 0, 0, r8, r9, r11, r12};
    AiRegs *s = &regs;
    u32 result;

    s->r6 = G(AIData, LD32((uintptr_t)s->r5 + oBattleObject_AIDataPtr));

    /* Keep the dispatcher hook in sync with the alliance. */
    if (!is_network_inverted(s)) {
        call_battle_canAllianceAct_800A772_result act =
            call_battle_canAllianceAct_800A772(LD8((uintptr_t)s->r5 + oBattleObject_Alliance), (uintptr_t)s->r5);
        s->r2 = act.r2;
        if (act.r0 != 0) {
            dispatch_801DA48_flags(s, 0x40);
        } else {
            dispatch_801DACC_flags(s, 0x40);
        }
    }

    /* Idle phase: set up once, then count down the timer. */
    if (LD8((uintptr_t)s->r5 + oBattleObject_CurPhase) == 0) {
        if (LD8((uintptr_t)s->r5 + oBattleObject_PhaseInitialized) == 0) {
            dispatch_801DA48_flags(s, 2);
            ST16((uintptr_t)s->r5 + oBattleObject_Timer, BATTLE_OBJECT_TIMER_ACTION_WAIT);
            set_ai_flag48(s, 0x10);
            clear_ai_flag48(s, 0x40);
            ST8((uintptr_t)s->r5 + oBattleObject_PhaseInitialized, BATTLE_OBJECT_PHASE_INITIALIZED);
        }
        u32 timer = LD16((uintptr_t)s->r5 + oBattleObject_Timer) - 1;
        ST16((uintptr_t)s->r5 + oBattleObject_Timer, timer);
        if ((s32)timer <= 0) {
            ST16((uintptr_t)s->r5 + oBattleObject_CurPhaseAndPhaseInitialized, BATTLE_OBJ_PHASE_TEARDOWN);
        }
    }

    s->r1 = 0x2C;
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result stats =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x2C, s->r5);

    if ((s32)stats.r0 >= 0x17) {
        result = ai_handle_custom_state(s);
    } else {
        result = ai_handle_normal_turn(s);
    }

    /* r4, r6, r7 are saved/restored by the original: hand back their entry values. */
    PlayerAiResult out = {r4, r6, r7};
    return out;
}

/* One turn of a player that is free to act. */
/* register form: the body below still passes values between its calls in registers */
void player_ai_turn(BattleObject *object) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R6 = (uintptr_t)object->AIDataPtr;
    playerAI_sub_80F0354_typed(0, 0, object, R8, R9, R11, R12, 0, 0);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
}

Next playerAI_sub_80F0354(void) {
    u32 object = R5;
    player_ai_turn(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── nullsub_104 ── */
/* nullsub_104 does nothing; it exists only to fill a call slot in its caller. */
void nullsub_104_noop(void) {
}

Next nullsub_104(void) {
    nullsub_104_noop();
    RETURN_TO_CALLER();
}

/* ── battleObject_aiHandleChipsAndFlinchZ_80F0608 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

AllianceTeamLookup lookup_alliance_team(BattleObject *battle_object);
/* generated wrapper: battle_getObjectAllianceTeam_800F49E calls its typed function lookup_alliance_team directly (C values, no guest registers) */
static inline u32 call_battle_getObjectAllianceTeam_800F49E(BattleObject *battle_object) {
    return lookup_alliance_team(battle_object).team;
}

struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_find_charge_slot_chip *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_find_charge_slot_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_aiHandleChipsAndFlinchZ_80F0608(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* battleObject_aiHandleChipsAndFlinchZ_80F0608: 080F0608-080F06CE THUMB, bn6f asm31.s:127677
 * Chip AI charges a chip power counter when the battle is not paused; then the flinch/Z
 * logic runs. */

enum {
    NAVI_STAT_CHIP_GATE = 0x29,   /* stat byte gating chip charging */
    NAVI_STAT_FLINCH_GATE = 0x2C, /* stat byte gating the flinch/Z logic */
    CHIP_GATE_TEAM_LIMIT = 5,     /* chip gate value: charge limit depends on the alliance team */
    FLINCH_GATE_CHARGE_FIRST = 5, /* flinch gate values that also allow charging */
    FLINCH_GATE_CHARGE_SECOND = 0x11,
    FLINCH_GATE_FLOATING = 0x18, /* flinch gate value that raises the object */
    NO_ALLIANCE_TEAM = 0xFF,
    CHIP_FLAG_USABLE = 0x02,  /* chip flag bit: chip may be charged */
    CHIP_KIND_CHARGEABLE = 1, /* chip type byte that allows charging */
    POWER_BUTTON_HELD = 1,
    CHARGE_READY_TIME = 15, /* minimum charge time before a power attack fires */
    CHARGE_RESET_TIME = 10, /* charge time written after a power attack */
    DEFAULT_CHARGE_LIMIT = 100,
    HAND_CHIP_SLOTS = 18,
    FLOATING_Z = 0x140000,
    CUR_ACTION_KEEPS_Z = 0x50
};

#define OBJECT_FLAG_KEEPS_Z 0x80000000u

/* Battle hand, layout as this function uses it. */
typedef struct {
    u8 ChipIndex; /* current entry of the hand */
    u8 pad_01[1];
    u16 ChipIds[HAND_CHIP_SLOTS];
    u16 PowerCounters[]; /* one per hand entry */
} BattleHandChargeRecord;

/* Finds the power counter this navi may charge. Returns NULL when no charge applies. */
static u16 *find_charge_counter(BattleObject *obj) {
    s32 charge_limit = DEFAULT_CHARGE_LIMIT;

    if (get_alliance_navi_stats_byte(obj, NAVI_STAT_CHIP_GATE) == CHIP_GATE_TEAM_LIMIT) {
        s32 team = call_battle_getObjectAllianceTeam_800F49E(obj);
        if (team == NO_ALLIANCE_TEAM) {
            return NULL;
        }
        if (team < *(const s32 *)byte_8021300) {
            return NULL;
        }
        charge_limit = powerChargeLimitTable_802136D[team];
    } else {
        u8 flinch_gate = get_alliance_navi_stats_byte(obj, NAVI_STAT_FLINCH_GATE);
        if (flinch_gate != FLINCH_GATE_CHARGE_FIRST && flinch_gate != FLINCH_GATE_CHARGE_SECOND) {
            return NULL;
        }
    }

    /* Look up the chip in this object's hand. */
    BattleHandChargeRecord *hand =
        (BattleHandChargeRecord *)get_battle_hand_addr_getBattleHandAddr_8010018(obj->Alliance).entry_address;
    Rec_find_charge_slot_chip *chip = call_getChip8021DA8(hand->ChipIds[hand->ChipIndex]);
    if ((chip->unk_09 & CHIP_FLAG_USABLE) == 0) {
        return NULL;
    }
    if (chip->unk_04 != CHIP_KIND_CHARGEABLE) {
        return NULL;
    }

    /* Counter for this hand entry. */
    u16 *counter = &hand->PowerCounters[hand->ChipIndex];
    if (*counter >= charge_limit) {
        return NULL;
    }

    return counter;
}

/* Charges the chip power counter (or clears it when the AI is not holding the button). */
static void charge_chip_power(BattleObject *obj) {
    u16 *counter = find_charge_counter(obj);
    if (counter == NULL) {
        return;
    }

    AIData *ai = obj->AIDataPtr;
    if (ai->PwrAtkButton != POWER_BUTTON_HELD) {
        *counter = 0;
        return;
    }
    if (ai->PwrAtkCurChargeTime < CHARGE_READY_TIME) {
        return;
    }

    ai->PwrAtkCurChargeTime = CHARGE_RESET_TIME;
    (*counter)++;
}

/* Sets the object's Z from the flinch gates. */
static void update_flinch_z(BattleObject *obj) {
    if (get_alliance_navi_stats_byte(obj, NAVI_STAT_CHIP_GATE) != 0) {
        return;
    }

    if (get_alliance_navi_stats_byte(obj, NAVI_STAT_FLINCH_GATE) == FLINCH_GATE_FLOATING) {
        obj->ZCoord = FLOATING_Z;
        return;
    }
    if (obj->CurAction == CUR_ACTION_KEEPS_Z) {
        return;
    }
    if (call_object_getFlag_battleObject_aiHandleChipsAndFlinchZ_80F0608(obj) & OBJECT_FLAG_KEEPS_Z) {
        return;
    }

    obj->ZCoord = 0;
}

void battleObject_aiHandleChipsAndFlinchZ(BattleObject *obj) {
    /* The chip charge runs only while the battle is not paused. */
    if (call_battle_isPaused()) {
        charge_chip_power(obj);
    }
    update_flinch_z(obj);
}

Next battleObject_aiHandleChipsAndFlinchZ_80F0608(void) {
    battleObject_aiHandleChipsAndFlinchZ(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_EndRelatedObject2Anim_80F06CE ── */
/* battle_EndRelatedObject2Anim_80F06CE: 080F06CE-080F0700 THUMB, bn6f asm31.s:127780.
 * Ends the current animation of the object's related object 2, if it has one. */
EndAnimResult end_anim_and_refresh(BattleObject *object, u32 secondValue, u32 paletteRecord, u32 lastUpdateValue,
                                   bool carry, bool overflow);

/* Returns the N/Z/C/V state: with no related object, Z is set and carry/overflow stay as passed in;
 * otherwise the flags are those of ending the animation.
 * second_value is set from the last end_object_current_anim call; it stays as it is when there is none.
 * last_update_value is set from the last end_anim_and_refresh call; it stays as it is when there is none. */
static EndAnimFlags end_related_object2_anim_battle_EndRelatedObject2Anim_80F06CE(BattleObject *related, bool carry,
                                                                                  bool overflow, u32 *second_value,
                                                                                  u32 *last_update_value) {
    if (related == NULL) {
        return (EndAnimFlags){0, carry, overflow};
    }

    EndAnimResult anim_result = end_anim_and_refresh(related, *second_value, 0, *last_update_value, carry, overflow);
    *last_update_value = anim_result.lastUpdateValue;
    *second_value = anim_result.secondValue;
    return anim_result.flags;
}

Next battle_EndRelatedObject2Anim_80F06CE(void) {
    u32 object = R5, carry = CARRY_FLAG(), overflow = OVERFLOW_FLAG();
    BattleObject *related = G(BattleObject, R5)->RelatedObject2Ptr;
    R0 = (u32)(uintptr_t)related, cpu.c = 0, cpu.v = 0;
    EndAnimFlags r = end_related_object2_anim_battle_EndRelatedObject2Anim_80F06CE(related, carry, overflow, &R1, &R3);
    R5 = object;
    SET_FLAGS_NZ(r.nzValue);
    cpu.c = r.carry, cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_endRelatedObject2Anim_80F0700 ── */
EndAnimResult end_anim_and_refresh(BattleObject *object, u32 secondValue, u32 paletteRecord, u32 lastUpdateValue,
                                   bool carry, bool overflow);

/* End the current animation of the object's second related object, if it has one.
 * NOTE: the code of the branch taken without a related object (loc_80F073E) is not part of
 * this function's listing; it is assumed to be a plain return that changes nothing. */
static EndAnimResult end_related_object_anim(BattleObject *object, u32 secondValue, u32 paletteRecord,
                                             u32 lastUpdateValue, bool carry, bool overflow) {
    BattleObject *related = object->RelatedObject2Ptr;

    if (related == NULL) {
        return (EndAnimResult){
            .firstValue = 0,
            .secondValue = secondValue,
            .paletteRecord = paletteRecord,
            .lastUpdateValue = lastUpdateValue,
            .flags = {.nzValue = 0, .carry = carry, .overflow = overflow},
        };
    }

    return end_anim_and_refresh(related, secondValue, paletteRecord, lastUpdateValue, carry, overflow);
}

/* battle_endRelatedObject2Anim_80F0700(r5 = battle object) -> r0, r1, r2, r3, nz, c, v */
Next battle_endRelatedObject2Anim_80F0700(void) {
    u32 object = R5;
    EndAnimResult r = end_related_object_anim(G(BattleObject, R5), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = r.firstValue, R1 = r.secondValue;
    R2 = r.paletteRecord, R3 = r.lastUpdateValue;
    R5 = object;
    SET_FLAGS_NZ(r.flags.nzValue);
    cpu.c = r.flags.carry, cpu.v = r.flags.overflow;
    RETURN_TO_CALLER();
}
