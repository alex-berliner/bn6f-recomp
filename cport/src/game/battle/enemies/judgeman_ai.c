/*
 * battle/enemies/judgeman_ai.c
 * The AI of JudgeMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchJudgeManScriptStep_80FF8E4 ── */
AiTurnResult_sub_80FF904 ai_choose_attack(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars, u32 r3);

enum {
    AI_STATE_OFFSET_ai_dispatchJudgeManScriptStep_80FF8E4 = 0x80,
    AI_ATTACK_VARS_OFFSET = 0xA0,
    SCRIPT_PICK_NEXT_ATTACK = 0, /* byte offset into the script table */
};

/* AI data of a battle object, layout as this function uses it: the script state and the attack variables. */
typedef union {
    struct {
        u8 pad_00[AI_STATE_OFFSET_ai_dispatchJudgeManScriptStep_80FF8E4];
        AIState State;
    };
    struct {
        u8 pad_vars_00[AI_ATTACK_VARS_OFFSET];
        AIAttackVars AttackVars;
    };
} JudgeManAIData;

/* Runs the AI script step selected by the script id in the battle object's AI state. */
static AiTurnResult_sub_80FF904 run_ai_script_sub_80FF8E4(BattleObject *battle_obj, u32 incoming_value) {
    JudgeManAIData *ai_data = (JudgeManAIData *)battle_obj->AIDataPtr;
    AIState *ai_state = &ai_data->State;
    AiTurnResult_sub_80FF904 result = {0, incoming_value};

    switch (ai_state->ScriptId) {
    case SCRIPT_PICK_NEXT_ATTACK:
        result = ai_choose_attack(battle_obj, ai_state, &ai_data->AttackVars, incoming_value);
        break;
    default:
        /* the table has one entry: any other id is out of domain */
        break;
    }
    return result;
}

/* ai_dispatchJudgeManScriptStep_80FF8E4: runs the AI script of the battle object in r5. */
Next ai_dispatchJudgeManScriptStep_80FF8E4(void) {
    AiTurnResult_sub_80FF904 result = run_ai_script_sub_80FF8E4(G(BattleObject, R5), R3);
    RETURN_TO_CALLER();
}

/* ── ai_judgeMan_pickNextAttack_80FF904 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_object_has_extra_vars(BattleObject *object_addr);
/* generated wrapper: battle_objectHasExtraVars calls its typed function battle_object_has_extra_vars directly (C values, no guest registers) */
static inline u32 call_battle_objectHasExtraVars(BattleObject *object_addr) {
    return battle_object_has_extra_vars(object_addr);
}

PositiveRngResult step_positive_rng(void);
typedef struct {
    u32 value;
    u32 seed_sign;
} call_GetPositiveSignedRNG_result_sub_80FF904;
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline call_GetPositiveSignedRNG_result_sub_80FF904 call_GetPositiveSignedRNG_sub_80FF904(void) {
    PositiveRngResult result = step_positive_rng();
    return (call_GetPositiveSignedRNG_result_sub_80FF904){result.value, result.seed_sign};
}

AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);

u32 ai_load_attack_damage_pair(u32 attackIndex, BattleObject *battleObject);
/* generated wrapper: battle_aiLoadAttackParamPair calls its typed function ai_load_attack_damage_pair directly (C values, no guest registers) */
static inline u32 call_battle_aiLoadAttackParamPair(u32 attackIndex, BattleObject *battleObject) {
    return ai_load_attack_damage_pair(attackIndex, battleObject);
}

TierLookupResult lookup_tier_value_with_bonus(BattleObject *object);
/* generated wrapper: ai_judgeMan_lookupTierValueWithBonus_80FFAA0 calls its typed function lookup_tier_value_with_bonus directly (C values, no guest registers) */
static inline u32 call_ai_judgeMan_lookupTierValueWithBonus_80FFAA0(BattleObject *object) {
    return lookup_tier_value_with_bonus(object).value;
}

u32 sub_80FFAC4_body(BattleObject *tier_index);
/* generated wrapper: ai_judgeMan_getTierByte_80FFAC4 calls its typed function sub_80FFAC4_body directly (C values, no guest registers) */
static inline u32 call_sub_80FFAC4(BattleObject *tier_index) {
    return sub_80FFAC4_body(tier_index);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_sub_80FF904(u32 alliance) {
    return find_player_actor(alliance).actor;
}

u32 set_attack_zero(u32 attack, BattleObject *object);

u32 lookup_tier_table_a(BattleObject *tier_index);
/* generated wrapper: ai_judgeMan_lookupTierTableA_80FFA78 calls its typed function lookup_tier_table_a directly (C values, no guest registers) */
static inline u32 call_ai_judgeMan_lookupTierTableA_80FFA78(BattleObject *tier_index) {
    return lookup_tier_table_a(tier_index);
}

u32 sub_80FFA8C_body(BattleObject *tier_index);
/* generated wrapper: ai_judgeMan_lookupTierTableB_80FFA8C calls its typed function sub_80FFA8C_body directly (C values, no guest registers) */
static inline u32 call_sub_80FFA8C(BattleObject *tier_index) {
    return sub_80FFA8C_body(tier_index);
}

u32 fetch_packed_entry(BattleObject *selector);
/* generated wrapper: ai_judgeMan_getDifficultyTierByte_80FFAD8 calls its typed function fetch_packed_entry directly (C values, no guest registers) */
static inline u32 call_sub_80FFAD8(BattleObject *selector) {
    return fetch_packed_entry(selector);
}

u32 sub_80FFA54_typed(BattleObject *object);
/* generated wrapper: ai_judgeManTierValueWithFlagBonus_80FFA54 calls its typed function sub_80FFA54_typed directly (C values, no guest registers) */
static inline u32 call_sub_80FFA54(BattleObject *object) {
    return sub_80FFA54_typed(object);
}

void start_attack4(u32 action, u32 object);

/* ai_judgeMan_pickNextAttack_80FF904: AI turn logic. Picks the next attack pattern and fills in the attack vars. */

#define AI_ROLL_MASK      0xF
#define AI_ROLL_THRESHOLD 0xE

enum {
    TURNS_BEFORE_ATTACK = 2,
    ATTACKS_PER_CYCLE = 5,
    PANEL_ATTACKS_BEFORE_LONG = 2,

    ACTION_FALLBACK = 9,
    ACTION_PANEL_ATTACK = 0xA,
    ACTION_LONG_ATTACK = 0xB,
    ACTION_SHORT_ATTACK = 0xC,
};

/* Point the attack vars at the first object of the opposing alliance. */
static void ai_store_target(BattleObject *battleObj, AIAttackVars *attackVars) {
    u32 enemyAlliance = battleObj->Alliance ^ 1;
    attackVars->TargetObjectPtr = call_battle_findPlayer_sub_80FF904(enemyAlliance);
}

/* Refresh the difficulty tier used by the attack. */
static void ai_store_difficulty(BattleObject *battleObj, AIAttackVars *attackVars) {
    attackVars->AttackVariant = get_ai_difficulty_tier(battleObj, 0).tier;
}

/* Fallback: advance the turn counter and queue the fallback action. */
static void ai_fallback_attack(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars) {
    aiState->TurnCounter++;
    attackVars->PanelChooseCallback = A_ai_judgeMan_choosePanelTarget_80FFFBC + 1;
    attackVars->AttackDuration = call_sub_80FFA54(battleObj);
    ai_store_target(battleObj, attackVars);

    start_attack4(ACTION_FALLBACK, (uintptr_t)battleObj);
}

/* Long attack (loads attack params with mode 1). Returns the loaded parameter word. */
static u32 ai_start_long_attack(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars) {
    u32 attackParams;

    aiState->StepCounter = 0;
    ai_store_difficulty(battleObj, attackVars);
    attackVars->HitElementFlags = 0;
    attackParams = call_battle_aiLoadAttackParamPair(1, battleObj);
    attackVars->AttackDuration = call_ai_judgeMan_lookupTierValueWithBonus_80FFAA0(battleObj);
    attackVars->AttackBoost2 = call_sub_80FFAC4(battleObj);
    attackVars->ScratchVarWord = (uintptr_t)battleObj->ExtraVars;
    ai_store_target(battleObj, attackVars);

    set_attack_zero(ACTION_LONG_ATTACK, battleObj);
    return attackParams;
}

/* Panel-choosing attack (loads attack params with mode 0). Returns the loaded parameter word. */
static u32 ai_start_panel_attack(BattleObject *battleObj, AIAttackVars *attackVars) {
    u32 attackParams;

    ai_store_difficulty(battleObj, attackVars);
    attackVars->HitElementFlags = AI_ATTACK_INIT_RESET;
    attackParams = call_battle_aiLoadAttackParamPair(0, battleObj);
    attackVars->AttackBoost2 = call_ai_judgeMan_lookupTierTableA_80FFA78(battleObj);
    attackVars->TimerOrCycles = call_sub_80FFA8C(battleObj);
    attackVars->PanelChooseCallback = A_battle_findClosestPanelOnObjectRow_8100070 + 1;
    ai_store_target(battleObj, attackVars);

    set_attack_zero(ACTION_PANEL_ATTACK, battleObj);
    return attackParams;
}

/* Short attack. */
static void ai_start_short_attack(BattleObject *battleObj, AIAttackVars *attackVars) {
    ai_store_difficulty(battleObj, attackVars);
    attackVars->HitElementFlags = 0;
    attackVars->AttackBoost2 = call_sub_80FFAD8(battleObj);
    attackVars->ScratchVarWord = (uintptr_t)battleObj->ExtraVars;
    ai_store_target(battleObj, attackVars);

    set_attack_zero(ACTION_SHORT_ATTACK, battleObj);
}

/* Choose and start this turn's action. Returns the attack parameter word or RNG seed sign
 * of the path taken, or incomingValue on the paths that produce neither. */
static u32 ai_run_turn(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars, u32 incomingValue) {
    /* Not enough turns have passed: advance and use the fallback. */
    if (aiState->TurnCounter < TURNS_BEFORE_ATTACK) {
        ai_fallback_attack(battleObj, aiState, attackVars);
        return incomingValue;
    }

    aiState->TurnCounter = 0;

    /* Attack cycle finished: reset the counter and toggle aggression. */
    if (aiState->AttackCounter >= ATTACKS_PER_CYCLE) {
        u32 aggression;

        aiState->AttackCounter = 0;
        aggression = aiState->AggressionFlag;
        aiState->AggressionFlag = aggression ^ 1;
        if (aggression != 0) {
            ai_start_short_attack(battleObj, attackVars);
            return incomingValue;
        }
        return ai_start_long_attack(battleObj, aiState, attackVars);
    }

    aiState->AttackCounter++;

    if (call_battle_objectHasExtraVars(battleObj) != 0) {
        call_GetPositiveSignedRNG_result_sub_80FF904 rng = call_GetPositiveSignedRNG_sub_80FF904();
        if ((rng.value & AI_ROLL_MASK) < AI_ROLL_THRESHOLD) {
            return ai_start_panel_attack(battleObj, attackVars);
        }
        ai_fallback_attack(battleObj, aiState, attackVars);
        return rng.seed_sign;
    }

    if (aiState->StepCounter >= PANEL_ATTACKS_BEFORE_LONG) {
        return ai_start_long_attack(battleObj, aiState, attackVars);
    }

    {
        call_GetPositiveSignedRNG_result_sub_80FF904 rng = call_GetPositiveSignedRNG_sub_80FF904();
        if ((rng.value & AI_ROLL_MASK) < AI_ROLL_THRESHOLD) {
            aiState->StepCounter++;
        }
    }
    return ai_start_panel_attack(battleObj, attackVars);
}

/* The first member of the result is not computed here and is left 0. */
AiTurnResult_sub_80FF904 ai_choose_attack(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars,
                                          u32 incomingValue) {
    return (AiTurnResult_sub_80FF904){0, ai_run_turn(battleObj, aiState, attackVars, incomingValue)};
}

Next ai_judgeMan_pickNextAttack_80FF904(void) {
    AiTurnResult_sub_80FF904 result = ai_choose_attack(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── stub_noop_80FFA1A ── */
/* stub_noop_80FFA1A: an empty stub — it returns immediately to its caller
 * (push {lr} / pop {pc}, i.e. a plain return with no effect). */

static void sub_80FFA1A_body(void) {
    /* nothing happens */
}

/* stub_noop_80FFA1A() -> no outputs */
Next stub_noop_80FFA1A(void) {
    sub_80FFA1A_body();
    RETURN_TO_CALLER();
}

/* ── object_initCollisionSelfDamage ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_object_initCollisionSelfDamage(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);

enum {
    SELF_DAMAGE_CLEARED_OBJECT_FLAGS = 0x40,
    SELF_DAMAGE_SELF_TABLE_ARG = 1,
    SELF_DAMAGE_TARGET_TABLE_ARG = 2,
    SELF_DAMAGE_HIT_MODIFIER_BASE = 3
};

typedef struct {
    u32 upper_half;
    bool carry;
} init_self_damage_result;

/* Initialise collision data for self-damage on a battle object.
 * Clears an object flag, claims a battle status list slot, refreshes the collision
 * data and sets collision region 1, then writes the object's damage/stamina-counter
 * field into its collision data (low halfword to SelfDamage, low byte to the
 * stamina damage counter disabler).
 * collision_addr is set from the last update_collision_data call. */
static init_self_damage_result object_initCollisionSelfDamage_impl(BattleObject *battleObj, u32 *collision_addr) {
    clear_object_flags(SELF_DAMAGE_CLEARED_OBJECT_FLAGS, battleObj);
    status_list_add(0, 0, battleObj);
    *collision_addr = refresh_collision_data(battleObj, SELF_DAMAGE_HIT_MODIFIER_BASE, SELF_DAMAGE_SELF_TABLE_ARG,
                                             SELF_DAMAGE_TARGET_TABLE_ARG)
                          .self_damage.collision_addr;
    call_object_setCollisionRegion_object_initCollisionSelfDamage(1, battleObj);

    u32 field = battleObj->DamageAndStaminaDamageCounterDisabler;
    u32 low_half = field & 0xFFFF;
    u32 high_half = field >> 16;
    CollisionData *collision = battleObj->CollisionDataPtr;

    collision->SelfDamage = low_half;
    /* only the low byte of the halfword is stored */
    collision->StaminaDamageCounterDisabler = low_half;

    init_self_damage_result result;
    result.upper_half = high_half;
    /* carry is the last bit shifted out when taking the upper half */
    result.carry = (field >> 15) & 1;
    return result;
}

Next object_initCollisionSelfDamage(void) {
    init_self_damage_result r = object_initCollisionSelfDamage_impl(G(BattleObject, R5), &R3);
    R1 = r.upper_half;
    cpu.c = r.carry;
    RETURN_TO_CALLER();
}

/* ── ai_judgeManTierValueWithFlagBonus_80FFA54 ── */
/* Constants for the object flag check and the bonus added to the tier value. */
#define OBJECT_FLAG_TIER_BONUS_BITS 0xA000 /* object flag bits 13 and 15 */
#define FLAG_BONUS_VALUE            0x3C   /* 60, added when the object has those bits */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FFA54(u32 valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(G(u8, valuesByTier), tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80FFA54(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* ai_judgeManTierValueWithFlagBonus_80FFA54: looks up the base tier value for the object
 * in the difficulty table and adds FLAG_BONUS_VALUE when the object's flags have the
 * tier bonus bits set. Returns the adjusted value. */
u32 sub_80FFA54_typed(BattleObject *object) {
    u32 base_value = call_sub_800FE28_sub_80FFA54(A_dword_80FFA74, object);

    if (call_object_getFlag_sub_80FFA54(object) & OBJECT_FLAG_TIER_BONUS_BITS) {
        base_value += FLAG_BONUS_VALUE;
    }

    return base_value;
}

/* ai_judgeManTierValueWithFlagBonus_80FFA54(object) -> r0; the object register is handed back unchanged */
Next ai_judgeManTierValueWithFlagBonus_80FFA54(void) {
    u32 object = R5;
    R0 = sub_80FFA54_typed(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_judgeMan_lookupTierTableA_80FFA78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FFA78(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Looks up one byte of the AI difficulty tier table for the given tier index.
 * The fixed table word at dword_80FFA88 (0xC101216) is passed along with the index.
 * The second result of the lookup is not needed here. */
u32 lookup_tier_table_a(BattleObject *tier_index) {
    return call_sub_800FE28_sub_80FFA78(dword_80FFA88, tier_index);
}

/* ai_judgeMan_lookupTierTableA_80FFA78(r5) -> r0 */
Next ai_judgeMan_lookupTierTableA_80FFA78(void) {
    R0 = lookup_tier_table_a(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_judgeMan_lookupTierTableB_80FFA8C ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The ROM table byte_80FFA9C has one byte for each enemy AI difficulty tier, lowest first:
 * 30, 28, 26, 20. An AI version above the last tier reads the bytes after it. */

/* Returns JudgeMan's table B value for the AI difficulty tier of tier_source. */
u32 sub_80FFA8C_body(BattleObject *tier_source) {
    return read_ai_tier_byte(byte_80FFA9C, tier_source);
}

/* ai_judgeMan_lookupTierTableB_80FFA8C(AI object) -> tier byte */
Next ai_judgeMan_lookupTierTableB_80FFA8C(void) {
    R0 = sub_80FFA8C_body(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_judgeMan_lookupTierValueWithBonus_80FFAA0 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
u32 object_read_flags(BattleObject *object);

/* Battle-object status bits that add the flagged bonus: bit 15 or bit 13. */
#define OBJECT_STATUS_BONUS_FLAG_MASK 0xA000u
/* Added to the tier value when the object has one of the bonus status bits set. */
#define FLAGGED_OBJECT_TIER_BONUS 0x3C

/* The ROM table dword_80FFAC0 has one byte for each enemy AI difficulty tier, lowest first:
 * 36, 30, 24, 18. An AI version above the last tier reads the bytes after it. */

/* Both results: the looked-up tier value and the object, which is returned unchanged. */

/* Look up the tier value for the object in the difficulty table, then add the
 * flagged bonus if the object's status word has a bonus bit set. */
TierLookupResult lookup_tier_value_with_bonus(BattleObject *object) {
    TierLookupResult result;

    result.value = read_ai_tier_byte(dword_80FFAC0, object);

    /* the object's first flag word: a bonus bit set adds the tier bonus */
    if (object_read_flags(object) & OBJECT_STATUS_BONUS_FLAG_MASK) {
        result.value += FLAGGED_OBJECT_TIER_BONUS;
    }

    result.object = (uintptr_t)object;
    return result;
}

Next ai_judgeMan_lookupTierValueWithBonus_80FFAA0(void) {
    TierLookupResult result = lookup_tier_value_with_bonus(G(BattleObject, R5));
    R0 = result.value;
    R5 = result.object;
    RETURN_TO_CALLER();
}

/* ── ai_judgeMan_getTierByte_80FFAC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FFAC4(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Loads the address of the 4-byte value 0x12181E24 (a packed list of four
 * flag/event IDs) and hands it, along with the difficulty tier index, to
 * ai_getTableByteByDifficultyTier_800FE28, returning that call's tier value. Effectively "check the
 * flag list at dword_80FFAD4". */

u32 sub_80FFAC4_body(BattleObject *tier_index) {
    return call_sub_800FE28_sub_80FFAC4(dword_80FFAD4, tier_index);
}

/* ai_judgeMan_getTierByte_80FFAC4(r5) -> r0 */
Next ai_judgeMan_getTierByte_80FFAC4(void) {
    R0 = sub_80FFAC4_body(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_judgeMan_getDifficultyTierByte_80FFAD8 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The ROM table dword_80FFAE8 has one byte for each enemy AI difficulty tier, lowest first:
 * 24, 20, 18, 16. An AI version above the last tier reads the bytes after it. */

/* Returns the attack value matching the AI difficulty tier of the selector's battle object. */
u32 fetch_packed_entry(BattleObject *selector) {
    return read_ai_tier_byte(dword_80FFAE8, selector);
}

/* ai_judgeMan_getDifficultyTierByte_80FFAD8(r5 = selector) -> r0 */
Next ai_judgeMan_getDifficultyTierByte_80FFAD8(void) {
    R0 = fetch_packed_entry(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectHasExtraVars ── */
/* Does the battle object carry any extra-variables bits?
 * (reads oBattleObject_ExtraVars; yields 1 when nonzero, else 0) */
u32 battle_object_has_extra_vars(BattleObject *object) {
    return object->ExtraWord60 != 0;
}

/* battle_objectHasExtraVars(r5 = object) -> r0 */
Next battle_objectHasExtraVars(void) {
    R0 = battle_object_has_extra_vars(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiLoadAttackParamPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackParamPair(
    u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { ATTACK_PARAM_ENTRY_SIZE = 8 };

/* Load the version-specific damage and extra damage for this attack. */
u32 ai_load_attack_damage_pair(u32 attackIndex, BattleObject *battleObject) {
    u32 tableOffset = attackIndex * ATTACK_PARAM_ENTRY_SIZE;
    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackParamPair(A_byte_80FFB54 + tableOffset,
                                                                                           battleObject);
    u32 extraDamage = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackParamPair(
        A_byte_80FFB6C + tableOffset, battleObject);

    AIAttackVars *attackVars = (AIAttackVars *)battleObject->AIDataPtr->AttackVars;
    attackVars->DamageAndExtraDamage = damage | (extraDamage << 16);
    return (uintptr_t)attackVars;
}

Next battle_aiLoadAttackParamPair(void) {
    ai_load_attack_damage_pair(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiGetVersionedChanceParams ── */
/*
 * battle_aiGetVersionedChanceParams: Looks up a pair of AI tuning values (a percent-like value and a constant
 * 10) from version-indexed tables and returns them packed into one word.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080FFB26-080FFB88 THUMB, bn6f asm31.s:165756). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_aiGetVersionedChanceParams_typed) */
static Next L_battle_aiGetVersionedChanceParams(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, lr = LR;
    /* 080FFB26: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080FFB28: mov r4, r0 */
    r4 = r0;
    /* 080FFB2A: ldr r1, off_80FFB4C // =byte_80FFB54 */
    r1 = A_byte_80FFB54;
    /* 080FFB2C: mov r2, #8 */
    r2 = 8;
    /* 080FFB2E: mul r0, r2 */
    r0 = r0 * r2;
    /* 080FFB30: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080FFB32: bl battle_aiGetVersionedTableEntry_800FE12 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6) LR = (u32)0x80FFB36 | 1u;
        CALL_LEAF(battle_aiGetVersionedTableEntry_800FE12, 0x80FFB36);
        SYNC_CHECK(0x80FFB36, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FFB36);
    }
    /* 080FFB36: mov r6, r0 */
    r6 = r0;
    /* 080FFB38: mov r0, r4 */
    r0 = r4;
    /* 080FFB3A: ldr r1, off_80FFB64 // =byte_80FFB6C */
    r1 = A_byte_80FFB6C;
    /* 080FFB3C: mov r2, #8 */
    r2 = 8;
    /* 080FFB3E: mul r0, r2 */
    r0 = r0 * r2;
    /* 080FFB40: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080FFB42: bl battle_aiGetVersionedTableEntry_800FE12 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6) LR = (u32)0x80FFB46 | 1u;
        CALL_LEAF(battle_aiGetVersionedTableEntry_800FE12, 0x80FFB46);
        SYNC_CHECK(0x80FFB46, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FFB46);
    }
    /* 080FFB46: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 080FFB48: orr r0, r6 */
    r0 = r0 | r6;
    /* 080FFB4A: pop {r4,r6,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_aiGetVersionedChanceParams_typed(u32 ai_version_index, u32 a5) {
    R0 = ai_version_index;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_aiGetVersionedChanceParams);
    LR = return_address;
}

/*
 * battle_aiGetVersionedChanceParams(r0 = ai_version_index, r5 = a5) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_aiGetVersionedChanceParams(void) {
    battle_aiGetVersionedChanceParams_typed(R0, R5);
    return DONE;
}

/* ── ai_attackDispatchByHitElement_80FFB88 ── */
/* the handlers of off_80FFB9C (typed functions, called directly) */
void ai_attack_step_reserve_panel(BattleObject *attacker, AIAttackVars *vars);
u32 ai_attack_strike_step(BattleObject *obj, AIAttackVars *vars, u32 collisionDataAddr, CollisionPanelsResult *panels);
ExitAttackResult ai_attack_step_sub_80FFC5E(BattleObject *object, AIAttackVars *vars);
/* ai_attackDispatchByHitElement_80FFB88 -- AI attack dispatch by attack step.
 *
 * r7 points to the AI attack variables; the AttackStep byte selects one of
 * three handler routines through the table at off_80FFB9C:
 *   +0: ai_attackStepReservePanel   +4: ai_attackStrikeStep   +8: ai_attackStepTick_80FFC5E
 * The index is used unscaled (the original's `ldr r1,[r1,r0]` does not shift
 * it), so AttackStep already holds a byte offset into the table. The handler
 * is entered with r0 = element and r1 = its own table entry, exactly as the
 * original leaves them after `ldrb r0` / `ldr r1,[r1,r0]`.
 *
 * The original is a tail call: it pushes {r7,lr}, calls the handler with
 * lr = 0x80FFB94 (the following `pop {r7,pc}`), and that pop both restores
 * r7 and jumps straight to this function's caller. So the handler's results
 * in r1 and r5/r8-r12 must flow through untouched, r7 must come back as it
 * came in, and the return goes to the incoming lr. Nothing here touches any
 * of those registers: they still hold their entry values when the guest call
 * runs, and RETURN_TO_CALLER() uses the incoming lr.
 */

/* Selectors of off_80FFB9C (a byte offset; the ROM words, in order: 0x080ffba9, 0x080ffc19, 0x080ffc5f). */
enum {
    RUN_AI_ATTACK_STEP_RESERVE_PANEL = 0,
    RUN_AI_ATTACK_STRIKE_STEP = 4,
    RUN_AI_ATTACK_STEP_TICK_80FFC5E = 8,
};

static void update_ai_attackDispatchByHitElement_80FFB88(AIAttackVars *attackVars, BattleObject *attacker) {
    u32 element = attackVars->AttackStep;
    switch (element) {
    case RUN_AI_ATTACK_STEP_RESERVE_PANEL:
        ai_attack_step_reserve_panel(attacker, attackVars);
        break;
    case RUN_AI_ATTACK_STRIKE_STEP: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        ai_attack_strike_step(attacker, attackVars, 0, &panels);
        break;
    }
    case RUN_AI_ATTACK_STEP_TICK_80FFC5E:
        ai_attack_step_sub_80FFC5E(attacker, attackVars);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* ai_attackDispatchByHitElement_80FFB88(r4, r5, r6, r7 = AI attack vars, lr) -> r5, r8, r9, r10, r11, r12 */
Next ai_attackDispatchByHitElement_80FFB88(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    update_ai_attackDispatchByHitElement_80FFB88(G(AIAttackVars, R7), G(BattleObject, R5));
    R7 = saved_r7;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepReservePanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    RESERVE_FAILED_DURATION = 0x3C /* attack duration set when no panel can be taken */
};

/*
 * AI attack step: reserve a panel for the attacker.
 *
 * On the first call (StepInitialized == 0) the step initializes the element,
 * asks whether the attacker can move, and if so uses an alliance-keyed table
 * plus the panel-choose callback to pick a target panel. The chosen panel is
 * stored and reserved, sliding is disabled, and the attack animation is started
 * with a 2-frame step timer.
 *
 * On subsequent calls the step timer is decremented; when it hits zero or
 * below, the step that fires the attack hitbox begins.
 */
void ai_attack_step_reserve_panel(BattleObject *attacker, AIAttackVars *vars) {
    if (vars->StepInitialized != 0) {
        /* Timer is active: count it down each frame. */
        s32 framesLeft = vars->StepTimer - 1;
        vars->StepTimer = framesLeft;
        if (framesLeft > 0) {
            return;
        }
        /* Timer expired: mark the attack step. */
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        return;
    }

    /* First invocation: initialize the attack element. */
    vars->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(attacker)) {
        /* Cannot move: abandon the attack. */
        vars->AttackDuration = RESERVE_FAILED_DURATION;
        vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return;
    }

    /* Look up the panel-search flags for this alliance. */
    const Rec_byte_80FFC08 *searchFlags = &byte_80FFC08[attacker->Alliance];
    u32 requiredFlags = searchFlags->unk_00;
    u32 excludedFlags = searchFlags->unk_04;

    /* Let the panel-choose callback pick a panel near the target object. */
    AiPanelPosition panel = choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback,
                                                   requiredFlags, excludedFlags, attacker, vars);

    if (panel.x == 0) {
        /* Callback found no valid panel: abandon. */
        vars->AttackDuration = RESERVE_FAILED_DURATION;
        vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return;
    }

    /* Store the chosen panel and reserve it for the attacker. */
    attacker->FuturePanelX = panel.x;
    attacker->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)attacker);

    /* Disable sliding, begin attack animation, set 2-frame step timer. */
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, attacker);
    attacker->CurAnim = CUR_ANIM_DESPAWN;
    vars->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
}

Next ai_attackStepReservePanel(void) {
    ai_attack_step_reserve_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStrikeStep ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    AI_STRIKE_START_TIMER = 2,        /* initial StepTimer after starting */
    AI_STRIKE_ATTACK_STEP = 8,        /* AttackStep stored when the timer lapses */
    STRIKE_START_CLEARED_FLAGS = 0x40 /* object flags dropped as the strike starts */
};

/* ai_attackStrikeStep — one AI step of the "strike" attack.
 *
 * While StepInitialized is still 0 the strike has not begun: pick the strike
 * element, play the attack animation, move the object onto the panel that was
 * reserved in advance (freeing the reservation), refresh its coordinates and
 * collision panels, mark it as currently moving, and start a 2-frame step
 * timer.  Afterwards the step timer counts down; when it reaches zero the hit
 * element is recorded so the strike connects on the next damage step.
 *
 * Returns the collision data address given by object_setFlag1 on the starting
 * frame; on the countdown frames the value passed in is returned unchanged. */
u32 ai_attack_strike_step(BattleObject *obj, AIAttackVars *vars, u32 collisionDataAddr, CollisionPanelsResult *panels) {
    if (vars->StepInitialized != 0) {
        /* Strike already underway: tick the timer down, and once it expires
           record the attack step. */
        s32 timer = vars->StepTimer - 1;
        vars->StepTimer = timer;
        if (timer > 0) {
            return collisionDataAddr;
        }
        vars->StepAndInitFlag = AI_STRIKE_ATTACK_STEP;
        return collisionDataAddr;
    }

    /* Begin the strike: switch element and animation, then step onto the
       panel reserved on the previous frames. */
    vars->StepInitialized = AI_STEP_INITIALIZED;
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;

    u32 nextX = obj->FuturePanelX;
    u32 nextY = obj->FuturePanelY;
    obj->PanelX = nextX;
    obj->PanelY = nextY;

    remove_panel_reserve(nextX, nextY, (uintptr_t)obj);
    set_coordinates_from_panels(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);
    clear_object_flags(STRIKE_START_CLEARED_FLAGS, obj);
    SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);

    vars->StepTimer = AI_STRIKE_START_TIMER;
    return (uintptr_t)moving.collisionData;
}

/* inputs: r5 r7 lr; outputs: r1 (from object_setFlag1 on the start path),
 * r3 (left by the callees); clobbers: nz c v r0 r2 lr; preserved: r4 r6 */
Next ai_attackStrikeStep(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = ai_attack_strike_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTick_80FFC5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Advance one AI attack step for an object. If no attack element is queued yet, start one: set the element to
 * 4, put the object into animation 0 and load the step timer from the attack duration. */
ExitAttackResult ai_attack_step_sub_80FFC5E(BattleObject *object, AIAttackVars *vars) {
    u32 element = vars->StepInitialized;

    if (element == 0) {
        /* No attack queued: begin a new one. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        vars->StepTimer = vars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    /* Attack in progress: tick the timer and exit the attack state at zero. */
    u32 timer = (u32)vars->StepTimer - 1;
    vars->StepTimer = timer;

    if ((s32)timer > 0) {
        return ATTACK_GOES_ON;
    }

    return exit_attack_state_object_exitAttackState(object);
}

Next ai_attackStepTick_80FFC5E(void) {
    ExitAttackResult result = ai_attack_step_sub_80FFC5E(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchElementAttackStep_80FFC82 ── */
/* AI attack dispatcher (ai_dispatchElementAttackStep_80FFC82).
 *
 * The AI's attack variables hold a hit-element byte that selects one of five
 * attack step routines from the jump table at off_80FFC94:
 *   0 ai_panelTargetAttackStep   1 ai_attackStep_80FFD20      2 ai_chargeAttack_step_80FFD6A
 *   3 ai_chargeShotAttackStep    4 ai_chipAttackTick
 * The chosen step runs with the element, its own table entry and the incoming
 * step inputs unchanged. The attack variables pointer is handed back to the
 * caller unchanged. */

/* the handlers of off_80FFC94 (typed functions, called directly) */
void ai_panel_target_attack_step(BattleObject *object, AIAttackVars *vars);
u32 ai_attack_step_sub_80FFD20(BattleObject *battle_obj, AIAttackVars *ai_vars, u32 incoming_value,
                               CollisionPanelsResult *panels);
HighlightRegionLeftovers ai_attack_step_sub_80FFD6A(BattleObject *battleObj, AIAttackVars *aiVars,
                                                    HighlightRegionLeftovers incomingLeftovers);
void ai_charge_shot_attack_step(u32 effectX, u32 effectY, u32 effectZ, BattleObject *battleObj,
                                AIAttackVars *attackVars);
ExitAttackResult chip_attack_tick_impl(u32 exit_value, u32 ai_data, BattleObject *obj, AIAttackVars *ai);

/* Selectors of off_80FFC94 (a byte offset; the ROM words, in order: 0x080ffca9, 0x080ffd21, 0x080ffd6b, 0x080ffdad, 0x080ffdf9). */
enum {
    RUN_AI_PANEL_TARGET_ATTACK_STEP = 0,
    RUN_AI_ATTACK_STEP_80FFD20 = 4,
    RUN_AI_CHARGE_ATTACK_STEP_80FFD6A = 8,
    RUN_AI_CHARGE_SHOT_ATTACK_STEP = 12,
    RUN_AI_CHIP_ATTACK_TICK = 16,
};

/* Look up the step for the current attack step and run it. The toolkit is
 * always the global eToolkit, so it is passed on as that address. */
static void element_attack_step(AIAttackVars *hitVars, BattleObject *object, u32 effect_y, u32 effect_z) {
    u32 element = hitVars->AttackStep;
    switch (element) {
    case RUN_AI_PANEL_TARGET_ATTACK_STEP:
        ai_panel_target_attack_step(object, hitVars);
        break;
    case RUN_AI_ATTACK_STEP_80FFD20: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        ai_attack_step_sub_80FFD20(object, hitVars, off_80FFC94[element / sizeof(*off_80FFC94)], &panels);
        break;
    }
    case RUN_AI_CHARGE_ATTACK_STEP_80FFD6A: {
        HighlightRegionLeftovers incomingLeftovers = {0, effect_z};
        ai_attack_step_sub_80FFD6A(object, hitVars, incomingLeftovers);
        break;
    }
    case RUN_AI_CHARGE_SHOT_ATTACK_STEP:
        ai_charge_shot_attack_step(off_80FFC94[element / sizeof(*off_80FFC94)], effect_y, effect_z, object, hitVars);
        break;
    case RUN_AI_CHIP_ATTACK_TICK:
        chip_attack_tick_impl(off_80FFC94[element / sizeof(*off_80FFC94)], effect_z, object, hitVars);
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* ai_dispatchElementAttackStep_80FFC82(R2, R3, R5, R6, R7 = AIAttackVars, R10) -> R1 R5 R8 R9 R10 R11 R12
 * All outputs are whatever the dispatched step leaves behind. */
Next ai_dispatchElementAttackStep_80FFC82(void) {
    element_attack_step(G(AIAttackVars, R7), G(BattleObject, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── ai_panelTargetAttackStep ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* One step of the AI's "walk to the target's panel and strike" attack.
 *
 * First invocation (StepInitialized == 0): latch the element id, make sure the
 * object is able to move, then ask the panel-choose routine for a destination
 * panel. If one is chosen, store it as the future panel, reserve it, forbid
 * sliding and start the wind-up animation with its step timer.
 * If the object cannot move or no panel was chosen, abandon the attack.
 * Later invocations (StepInitialized != 0): tick the step timer down once per
 * call; when it runs out, advance to the next step so the attack itself fires. */
void ai_panel_target_attack_step(BattleObject *object, AIAttackVars *vars) {
    if (vars->StepInitialized != 0) {
        /* Wind-up in progress: a timer of 0 or 1 counts as expired (the
         * decremented value is compared as signed, before truncation). */
        s32 timer = vars->StepTimer - 1;
        vars->StepTimer = timer;
        if (timer > 0) {
            return;
        }
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        return;
    }

    /* First activation: remember the element so later steps take the timer
     * path above. */
    vars->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(object)) {
        /* Object cannot move: give up and leave the attack state. */
        vars->AttackSucceeded = 0;
        exit_attack_state_object_exitAttackState(object);
        return;
    }

    /* Panel flag requirements are looked up per alliance. */
    const Rec_byte_80FFD10 *entry = &byte_80FFD10[object->Alliance];
    u32 requiredFlags = entry->unk_00;
    u32 excludedFlags = entry->unk_04;

    AiPanelPosition panel = choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback,
                                                   requiredFlags, excludedFlags, object, vars);

    if (panel.x == 0) {
        /* No usable panel: give up and leave the attack state. */
        vars->AttackSucceeded = 0;
        exit_attack_state_object_exitAttackState(object);
        return;
    }

    /* Move to the chosen panel and lock the object in place. */
    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    /* Begin the wind-up: attack animation, clear scratch, mark as moved and
     * start the step timer. */
    object->CurAnim = CUR_ANIM_DESPAWN;
    vars->ScratchVarWord = 0;
    vars->AttackSucceeded = 1;
    vars->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
}

/* ai_panelTargetAttackStep: r5 = battle object, r7 = AI attack variables.
 * The output registers are left as they were, and the flags are clobbered,
 * so nothing needs to be written here. */
Next ai_panelTargetAttackStep(void) {
    ai_panel_target_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStep_80FFD20 ── */
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackStep_80FFD20(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackStep_80FFD20(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_attackStep_80FFD20(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackStep_80FFD20(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum {
    FLAGS_CLEARED_ON_MOVE_START = 0x40 /* object flag dropped when the attack's panel move is committed */
};

/* AI attack step: the first frame commits the panel move and starts the attack animation;
 * later frames tick a countdown timer and finish the attack when it expires.
 * Returns the object's collision data address on the first frame, else incoming_value unchanged. */
u32 ai_attack_step_sub_80FFD20(BattleObject *battle_obj, AIAttackVars *ai_vars, u32 incoming_value,
                               CollisionPanelsResult *panels) {
    if (ai_vars->StepInitialized != 0) {
        /* Countdown path: decrement timer, end attack when it reaches 0. */
        s32 new_timer = ai_vars->StepTimer - 1;
        ai_vars->StepTimer = new_timer;
        if (new_timer > 0) {
            return incoming_value;
        }
        battle_obj->CurAnim = 0;
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return incoming_value;
    }

    /* Init path: choose element, play attack anim, commit panel destination. */
    ai_vars->StepInitialized = AI_STEP_INITIALIZED;
    battle_obj->CurAnim = CUR_ANIM_ANIM_WAIT;

    u8 panel_x = battle_obj->FuturePanelX;
    u8 panel_y = battle_obj->FuturePanelY;
    battle_obj->PanelX = panel_x;
    battle_obj->PanelY = panel_y;

    call_object_removePanelReserve_ai_attackStep_80FFD20(panel_x, panel_y, (uintptr_t)battle_obj);
    call_object_setCoordinatesFromPanels_ai_attackStep_80FFD20(battle_obj);
    *panels = update_collision_panels_object_updateCollisionPanels(battle_obj);

    /* Clear the old object flag, then mark the object as currently moving. */
    call_object_clearFlag_ai_attackStep_80FFD20(FLAGS_CLEARED_ON_MOVE_START, battle_obj);
    u32 collision_data_addr =
        call_object_setFlag1_ai_attackStep_80FFD20(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battle_obj);

    ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
    return collision_data_addr;
}

/* ai_attackStep_80FFD20(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next ai_attackStep_80FFD20(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = ai_attack_step_sub_80FFD20(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_chargeAttack_step_80FFD6A ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    CHARGE_HIGHLIGHT_SHAPE = 6, /* panel shape lit in front of the charging object */
};

/*
 * AI attack-step logic: manages the charge timer, cycles, and panel highlight
 * for the current attack. Called each frame while an attack is in progress.
 * Returns the highlight's leftover values, or the incoming ones when nothing is highlighted.
 */
HighlightRegionLeftovers ai_attack_step_sub_80FFD6A(BattleObject *battleObj, AIAttackVars *aiVars,
                                                    HighlightRegionLeftovers incomingLeftovers) {
    if (aiVars->StepInitialized == 0) {
        /* First invocation: initialize attack element, timer, and cycle counter. */
        aiVars->StepInitialized = AI_STEP_INITIALIZED;
        aiVars->StepTimer = aiVars->AttackBoost2;
        aiVars->ChargeCycles = 0;
        return incomingLeftovers;
    }

    /* Tick down the step timer. */
    s32 timer = aiVars->StepTimer - 1;
    aiVars->StepTimer = timer;
    if (timer <= 0) {
        /* Timer expired: record the attack step and stop. */
        aiVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        return incomingLeftovers;
    }

    /* Advance the charge cycle counter; the highlight is off for 4 ticks out of every 8. */
    u32 newCycles = aiVars->ChargeCycles + 1;
    aiVars->ChargeCycles = newCycles;
    if ((newCycles >> 2) & 1) {
        return incomingLeftovers;
    }

    /* Highlight the panel directly in front of the battle object. */
    u32 column = front_direction_of(battleObj).facing_multiplier + battleObj->PanelX;
    u32 row = battleObj->PanelY;
    return highlight_panel_region(column, row, CHARGE_HIGHLIGHT_SHAPE, battleObj->AllianceAndDirectionFlip);
}

Next ai_chargeAttack_step_80FFD6A(void) {
    HighlightRegionLeftovers incomingLeftovers = {0, R3};
    HighlightRegionLeftovers leftovers =
        ai_attack_step_sub_80FFD6A(G(BattleObject, R5), G(AIAttackVars, R7), incomingLeftovers);
    RETURN_TO_CALLER();
}

/* ── ai_chargeShotAttackStep ── */
SpawnedBattleObject spawn_and_link_battle_spawnRelatedType4Object(u32 x, u32 y, u32 z, u32 params,
                                                                  BattleObject *related);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
CollisionRegionResult ai_attackSpawnThreeAhead_impl(BattleObject *battleObj, AIAttackVars *attackVars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CHARGE_ANIM_CHARGING = 6,
    CHARGE_ANIM_FIRING = 7,
    CHARGE_EFFECT_PARAMS_ai_chargeShotAttackStep = 0,
    CHARGE_COUNTER_FRAMES_ai_chargeShotAttackStep = 12,
    CHARGE_EXTRA_FRAMES = 15,
    CHARGE_SHOT_FIRE_SOUND = 0xBA,
    CHARGE_NEXT_ATTACK_STEP = 0x10
};

/* Charge-shot attack step. Uses the same AI attack vars as the other attack steps.
 * Arming happens on the first step. Later steps count the 16-bit step timer down
 * and fire when it reaches the cycle count. */
void ai_charge_shot_attack_step(u32 effectX, u32 effectY, u32 effectZ, BattleObject *battleObj,
                                AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* First step: arm the charge, spawn the charge effect, start the countdown. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CHARGE_ANIM_CHARGING;

        SpawnedBattleObject effect = spawn_and_link_battle_spawnRelatedType4Object(
            effectX, effectY, effectZ, CHARGE_EFFECT_PARAMS_ai_chargeShotAttackStep, battleObj);
        attackVars->ScratchVarWord = (uintptr_t)effect.object;

        set_counter_time(CHARGE_COUNTER_FRAMES_ai_chargeShotAttackStep, battleObj, effect.z_or_pool_end);

        attackVars->StepTimer = attackVars->TimerOrCycles + CHARGE_EXTRA_FRAMES;
        return;
    }

    /* Later steps: count the step timer down. A zero timer goes negative here
     * and is stored back truncated to 16 bits. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;

    if (stepTimer == attackVars->TimerOrCycles) {
        /* Countdown reached the cycle count: fire the shot. */
        CollisionRegionResult shot = ai_attackSpawnThreeAhead_impl(battleObj, attackVars);
        battleObj->CurAnim = CHARGE_ANIM_FIRING;
        play_sound_effect(CHARGE_SHOT_FIRE_SOUND, shot.panel_y);
    } else if (stepTimer <= 0) {
        /* Countdown ran out: move on to the next attack step and clear its init flag. */
        attackVars->StepAndInitFlag = CHARGE_NEXT_ATTACK_STEP;
    }
}

/* ai_chargeShotAttackStep(r1, r2, r3 = effect position, r5 = battle object, r7 = attack vars) */
Next ai_chargeShotAttackStep(void) {
    u32 saved_r5 = R5;
    u32 callerValue = R4;
    ai_charge_shot_attack_step(R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = callerValue;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_chipAttackTick ── */
/* AI_ATTACK_STEP_TIMER_CHIP_ATTACK: countdown set when a chip attack starts its tick sequence (AIAttackVars.StepTimer). */
#define AI_ATTACK_STEP_TIMER_CHIP_ATTACK 0x28

u32 mark_object_destroyed_battle_markObjectDead_80E71B8(BattleObject *object, u32 unchanged_value);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* One tick of the AI's chip-attack state.
 *
 * When the step-initialized flag is still unset this is the first tick: pick the
 * element, reset the animation, start the step timer and destroy the object
 * held in the attack vars, if any.
 * Otherwise count the timer down each tick and leave the attack state once
 * it reaches zero.
 *
 * The result has the shape of the attack exit's result: its first member is
 * the value handed back to the caller, its last the AI data pointer. Both
 * keep their incoming values on the paths that do not set them. */
ExitAttackResult chip_attack_tick_impl(u32 exit_value, u32 ai_data, BattleObject *obj, AIAttackVars *ai) {
    if (ai->StepInitialized == 0) {
        /* First tick: arm the attack (default element, idle anim, step timer). */
        ai->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;
        ai->StepTimer = AI_ATTACK_STEP_TIMER_CHIP_ATTACK;

        BattleObject *doomed = ai->ScratchObject;
        if (doomed != 0) {
            exit_value = mark_object_destroyed_battle_markObjectDead_80E71B8(doomed, exit_value);
        }
    } else {
        /* Later ticks: tick the timer down; exit the attack when it hits 0. */
        s32 remaining = ai->StepTimer - 1;
        ai->StepTimer = remaining;
        if (remaining <= 0) {
            ExitAttackResult left = exit_attack_state_object_exitAttackState(obj);
            left.ai_data |= ai_data & left.keep_mask;
            return left;
        }
    }
    return (ExitAttackResult){exit_value, 0, 0, 0, ai_data};
}

Next ai_chipAttackTick(void) {
    ExitAttackResult result = chip_attack_tick_impl(R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackHitElementBranchTable ── */
/* the handlers of off_80FFE38 (typed functions, called directly) */
u32 ai_attack_delay_hit(u32 arm_result, AIAttackVars *vars);
ArmTickResult ai_attack_tick_sub_80FFE72(BattleObject *battle_obj, AIAttackVars *attack_vars);
void spawn_or_countdown(BattleObject *object, AIAttackVars *vars);
ExitAttackResult attack_timer_tick(BattleObject *object, AIAttackVars *attack_vars);
/*
 * AI "attack hit" state dispatch. The AI work area's AttackStep byte selects
 * one of four state handlers from the table at off_80FFE38; the original
 * tail-calls it (mov lr,pc / bx r1, with its epilogue pop {r7,pc} returning
 * straight to this function's caller), so r1/r5/r8/r9/r10/r11/r12 end up
 * holding whatever the chosen handler leaves behind.
 */

/* Selectors of off_80FFE38 (a byte offset; the ROM words, in order: 0x080ffe49, 0x080ffe73, 0x080ffec1, 0x080ffee5). */
enum {
    RUN_AI_ATTACK_DELAY_HIT = 0,
    RUN_AI_ATTACK_ARM_TARGET_PANEL_AND_TICK_80FFE72 = 4,
    RUN_AI_ATTACK_SPAWN_OBJECTS_THEN_COUNTDOWN_80FFEC0 = 8,
    RUN_AI_ATTACK_TIMER_TICK = 12,
};

/* Look up the handler for the current AttackStep and run it. */
static void ai_attack_step_branch(u32 object_ptr, u32 aux_value, AIAttackVars *attack_vars, BattleObject *battle_obj) {
    u32 hit_element = attack_vars->AttackStep;
    /* Handler table, the index is a byte offset */
    switch (hit_element) {
    case RUN_AI_ATTACK_DELAY_HIT:
        ai_attack_delay_hit(0, attack_vars);
        break;
    case RUN_AI_ATTACK_ARM_TARGET_PANEL_AND_TICK_80FFE72:
        ai_attack_tick_sub_80FFE72(battle_obj, attack_vars);
        break;
    case RUN_AI_ATTACK_SPAWN_OBJECTS_THEN_COUNTDOWN_80FFEC0:
        spawn_or_countdown(battle_obj, attack_vars);
        break;
    case RUN_AI_ATTACK_TIMER_TICK:
        attack_timer_tick(battle_obj, attack_vars);
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* ai_attackHitElementBranchTable(r5, r6, r7 = AI attack vars):
 * tail-call the handler selected by AttackStep. */
Next ai_attackHitElementBranchTable(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r7 = R7;
    ai_attack_step_branch(R5, R6, G(AIAttackVars, R7), G(BattleObject, R5));
    R7 = saved_r7;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_attackDelayHit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 arm_attack_step(BattleObject *object);
/* generated wrapper: object_setWord50To1_80D29B2 calls its typed function arm_attack_step directly (C values, no guest registers) */
static inline u32 call_sub_80D29B2(BattleObject *object) {
    return arm_attack_step(object);
}

/* AI attack state "delay before the hit lands".
 * On the first call with no element queued yet it starts the attack (default
 * element and settle-delay timer) and, if the AI's scratch variable leads to an
 * object, arms that object's attack step. Every call then counts the timer
 * down; once it expires the attack's step is set so that the hit comes out.
 *
 * Returns arm_result unchanged, except on the path that arms an object, where
 * it is the result of that call. */
u32 ai_attack_delay_hit(u32 arm_result, AIAttackVars *vars) {
    /* First entry: arm the attack. */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;

        BattleObject **target_slot = vars->ScratchObjects;
        BattleObject *target = *target_slot;
        if (target != NULL) {
            arm_result = call_sub_80D29B2(target);
        }
    }

    /* Count the delay down; the hit lands when it expires. */
    s32 time_left = vars->StepTimer - 1;
    vars->StepTimer = time_left;
    if (time_left <= 0) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }

    return arm_result;
}

Next ai_attackDelayHit(void) {
    ai_attack_delay_hit(R1, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_armTargetPanelAndTick_80FFE72 ── */
u32 get_panel_behind_scan_hit(BattleObject *object);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
HighlightRegionLeftovers highlight_target_panel(BattleObject *objectPtr, AIAttackVars *attackVarsPtr);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define KEEP_ALL 0xFFFFFFFF /* keep mask that leaves a value as it was */

enum {
    COUNTER_WINDOW_TIME_aiAttack_armTargetPanelAndTick_80FFE72 =
        0x12,                   /* counter time given to the object when the attack is armed */
    HIGHLIGHT_BLINK_OFF_BIT = 4 /* charge cycles with this bit set skip the panel highlight */
};

/* What one tick leaves for the caller. A keep mask is all ones when the caller's
 * value (or the one a callee left) stays, and 0 when it is replaced. */

/* Attack-phase AI for one battle object. The first pass arms the attack: it picks
 * the target panel and starts the counter. Later passes count down the step timer
 * and, on some charge cycles, re-highlight the target panel. */
ArmTickResult ai_attack_tick_sub_80FFE72(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    ArmTickResult out = {.result_keep_mask = KEEP_ALL, .address_keep_mask = KEEP_ALL};

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;

        u32 panel_x = get_panel_behind_scan_hit(battle_obj);
        attack_vars->TargetPanelX = panel_x;

        if (panel_x == 0) {
            /* No panel found: leave the attack state. */
            out.exited = exit_attack_state_object_exitAttackState(battle_obj);
            out.result_keep_mask = 0;
            out.address_keep_mask = out.exited.keep_mask;
            return out;
        }

        battle_obj->CurAnim = CUR_ANIM_ATTACK_START;
        /* With 0 as the previous address, a returned 0 means no address was produced. */
        CounterResult counter =
            set_counter_time(COUNTER_WINDOW_TIME_aiAttack_armTargetPanelAndTick_80FFE72, battle_obj, 0);
        attack_vars->StepTimer = attack_vars->AttackBoost2;
        attack_vars->ChargeCycles = 0;

        out.result_keep_mask = 0;
        out.counter_actor_type = counter.actor_type_or_mask;
        if (counter.collision_address != 0) {
            out.address_keep_mask = 0;
            out.counter_collision_address = counter.collision_address;
        }
        return out;
    }

    /* Attack already armed: count down the step timer. */
    s32 step_timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = step_timer;
    if (step_timer <= 0) {
        /* The original stores a halfword here: AttackStep gets the next step, and
         * the byte after it (StepInitialized) is cleared. */
        attack_vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
        attack_vars->StepInitialized = 0;
        return out;
    }

    u32 charge_cycles = attack_vars->ChargeCycles + 1;
    attack_vars->ChargeCycles = charge_cycles;

    /* Blink the target panel highlight as the charge cycles advance. */
    if ((charge_cycles & HIGHLIGHT_BLINK_OFF_BIT) == 0) {
        out.highlight = highlight_target_panel(battle_obj, attack_vars);
        out.address_keep_mask = 0;
    }
    return out;
}

Next aiAttack_armTargetPanelAndTick_80FFE72(void) {
    u32 saved_r4 = R4;
    ArmTickResult out = ai_attack_tick_sub_80FFE72(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnObjectsThenCountdown_80FFEC0 ── */
/* aiAttack_spawnObjectsThenCountdown_80FFEC0: 080FFEC0-080FFEE4 THUMB, bn6f asm31.s:164401
 *
 * If the attack has not started yet (StepInitialized == 0), switch it to element 4,
 * spawn the object rows, and start a 30-step countdown.
 * Otherwise tick the countdown down, and when it reaches zero set AttackStep to 0xC. */

void spawn_objects_on_target_rows(BattleObject *object, AIAttackVars *attack);

void spawn_or_countdown(BattleObject *object, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        /* First step: mark the attack as started and spawn the object rows. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        spawn_objects_on_target_rows(object, vars);
        vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        return;
    }

    /* Countdown: decrement the step timer; when it runs out, set AttackStep. */
    s32 remaining = vars->StepTimer - 1;
    vars->StepTimer = remaining;
    if (remaining <= 0) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }
}

Next aiAttack_spawnObjectsThenCountdown_80FFEC0(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    spawn_or_countdown(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackTimerTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Run one frame of a timed attack. The first call starts the timer from AttackDuration; later calls count it
 * down and leave the attack state when it expires. */
ExitAttackResult attack_timer_tick(BattleObject *object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    s32 time_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = time_left;

    if (time_left <= 0) {
        return exit_attack_state_object_exitAttackState(object);
    }

    return ATTACK_GOES_ON;
}

Next ai_attackTimerTick(void) {
    ExitAttackResult result = attack_timer_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_judgeManAttackHitElementDispatch ── */
/* the handlers of off_80FFF1C (typed functions, called directly) */
void judge_man_charge_attack(u32 *work_value, BattleObject *obj, AIAttackVars *ai_vars);
void attack_fire_and_wait(AIAttackVars *attackVars, BattleObject *battleObj, u32 spawnParam);
/* Selectors of off_80FFF1C (a byte offset; the ROM words, in order: 0x080fff25, 0x080fff85). */
enum {
    RUN_AI_JUDGE_MAN_CHARGE_ATTACK = 0,
    RUN_AI_ATTACK_FIRE_AND_WAIT_STATE = 4,
};

/* Looks up the handler for this attack's attack step and calls it.
 * The element value is used directly as the byte offset into the table. */
static void dispatch_attack_step_ai_judgeManAttackHitElementDispatch(const AIAttackVars *attack_vars, BattleObject *obj,
                                                                     AIAttackVars *ai_vars, u32 spawnParam) {
    u32 index = attack_vars->AttackStep;
    switch (index) {
    case RUN_AI_JUDGE_MAN_CHARGE_ATTACK: {
        u32 left_r3 = 0;
        judge_man_charge_attack(&left_r3, obj, ai_vars);
        break;
    }
    case RUN_AI_ATTACK_FIRE_AND_WAIT_STATE:
        attack_fire_and_wait(ai_vars, obj, spawnParam);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* ai_judgeManAttackHitElementDispatch: 080FFF08-080FFF24 THUMB
 * Dispatches to the handler for the attack's attack step.
 * Inputs: r7 = attack vars. Preserves r7; other results come from the handler. */
Next ai_judgeManAttackHitElementDispatch(void) {
    dispatch_attack_step_ai_judgeManAttackHitElementDispatch(G(AIAttackVars, R7), G(BattleObject, R5),
                                                             G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── ai_judgeManChargeAttack ── */
u32 arm_attack_step(BattleObject *object);
FrontPanelPick pick_random_front_panel(BattleObject *battle_obj, AIAttackVars *ai_vars, u32 *random_quotient);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
highlight_result highlight_panel(u32 panel, u32 arg1);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    CHARGE_COUNTER_FRAMES = 0x12, /* counter time given when the charge starts */
    HIGHLIGHT_BLINK_SPAN = 4      /* cycle bit: the panel is lit while it is clear */
};

/* First frame of the charge: find a panel to aim at. If none is found, leave the attack state.
 * Otherwise start the charge animation and countdown.
 * work_value is the scratch value that the callees read and leave behind. */
static void begin_charge_ai_judgeManChargeAttack(u32 *work_value, BattleObject *obj, AIAttackVars *ai_vars) {
    FrontPanelPick target;
    CounterResult counter;
    BattleObject **hit_object_slot;
    BattleObject *hit_object;

    ai_vars->StepInitialized = AI_STEP_INITIALIZED;
    target = pick_random_front_panel(obj, ai_vars, work_value);

    if (target.column == 0) {
        /* No panel found: end the attack. */
        ExitAttackResult leave = exit_attack_state_object_exitAttackState(obj);
        return;
    }

    /* Remember the target panel and start the charge animation. */
    ai_vars->TargetPanelX = target.column;
    ai_vars->TargetPanelY = target.row;
    obj->CurAnim = CUR_ANIM_ATTACK_START;
    counter = set_counter_time(CHARGE_COUNTER_FRAMES, obj, *work_value);

    /* Reset the countdown and cycle counter. */
    ai_vars->StepTimer = ai_vars->AttackBoost2;
    ai_vars->ChargeCycles = 0;

    /* If the scratch slot holds an object, arm its attack step. */
    hit_object_slot = (BattleObject **)ai_vars->ScratchWords;
    hit_object = *hit_object_slot;
    if (hit_object != NULL) {
        arm_attack_step(hit_object);
    }
}

/* One countdown frame while charging. Times out into the next step, or
 * highlights the target panel in alternating 4-frame spans so that it blinks. */
static void charge_step_ai_judgeManChargeAttack(AIAttackVars *ai_vars) {
    s32 time_left;
    u32 cycles;
    highlight_result highlight;

    time_left = ai_vars->StepTimer - 1;
    ai_vars->StepTimer = time_left;

    if (time_left <= 0) {
        /* Charge finished: move on. */
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        return;
    }

    cycles = ai_vars->ChargeCycles + 1;
    ai_vars->ChargeCycles = cycles;
    if (cycles & HIGHLIGHT_BLINK_SPAN) {
        return;
    }

    highlight = highlight_panel(ai_vars->TargetPanelX, ai_vars->TargetPanelY);
}

void judge_man_charge_attack(u32 *work_value, BattleObject *obj, AIAttackVars *ai_vars) {
    if (ai_vars->StepInitialized == 0) {
        return begin_charge_ai_judgeManChargeAttack(work_value, obj, ai_vars);
    }
    return charge_step_ai_judgeManChargeAttack(ai_vars);
}

Next ai_judgeManChargeAttack(void) {
    u32 saved_r4 = R4;
    judge_man_charge_attack(&R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_attackFireAndWaitState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
LinkedObjectSpawn spawn_type70_linked_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                             BattleObject *parent, BattleObject **ownerSlot, u32 extraVar);
/* generated wrapper: battle_spawnType70LinkedObject calls its typed function spawn_type70_linked_object directly (C values, no guest registers) */
static inline void call_battle_spawnType70LinkedObject(u32 panelX, u32 panelY, u32 element, u32 spawnArg3,
                                                       u32 spawnArg4, BattleObject *parent, u32 r6, u32 extraVar) {
    spawn_type70_linked_object(panelX, panelY, element, spawnArg3, spawnArg4, parent, G(BattleObject *, r6), extraVar);
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
/* generated wrapper: object_exitAttackState calls its typed function exit_attack_state_object_exitAttackState directly (C values, no guest registers) */
static inline void call_object_exitAttackState_ai_attackFireAndWaitState(BattleObject *battle_object) {
    exit_attack_state_object_exitAttackState(battle_object);
}

/* Attack state of the AI's fire-and-wait step. The first call spawns the linked attack
 * object and arms the wait timer. Later calls count the timer down and, once it runs
 * out, clear the battle object's animation and leave the attack state.
 *   attackVars: AI attack variables
 *   battleObj:  the AI's battle object
 *   spawnParam: passed through to the spawn call */
void attack_fire_and_wait(AIAttackVars *attackVars, BattleObject *battleObj, u32 spawnParam) {
    if (attackVars->StepInitialized == 0) {
        /* First call: mark the element as set and spawn the linked attack object */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        u32 targetPanelX = attackVars->TargetPanelX;
        u32 targetPanelY = attackVars->TargetPanelY;
        u32 initFlag = attackVars->HitElementFlags;
        u32 difficultyTier = attackVars->AttackVariant;
        /* 32-bit scratch value: ScratchVar is the low half, Unk_32 the high half */
        u32 scratch = attackVars->ScratchVar | (attackVars->Unk_32 << 16);
        u32 targetObject = (uintptr_t)attackVars->TargetObjectPtr;
        call_battle_spawnType70LinkedObject(targetPanelX, targetPanelY, initFlag, spawnParam, difficultyTier, battleObj,
                                            scratch, targetObject);
        /* Wait 30 steps before the next call */
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        return;
    }

    /* Later calls: count the wait timer down */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    /* Timer expired: clear the animation and leave the attack state */
    battleObj->CurAnim = 0;
    call_object_exitAttackState_ai_attackFireAndWaitState(battleObj);
}

/* ai_attackFireAndWaitState: r3 r5 r6 r7 in, r1 r3 r5 out, r4 r6 preserved */
Next ai_attackFireAndWaitState(void) {
    /* The spawn call leaves r4 and r6 holding its own arguments; the original restores
     * its entry values, so put them back here. */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    attack_fire_and_wait(G(AIAttackVars, R7), G(BattleObject, R5), R3);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_judgeMan_choosePanelTarget_80FFFBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80FFFBC(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_sub_80FFFBC(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

PanelScan scan_panels_in_front(BattleObject *object);
/* generated wrapper: battle_scanPanelsInFront_800D58C calls its typed function scan_panels_in_front directly (C values, no guest registers) */
static inline u32 call_battle_scanPanelsInFront_800D58C_sub_80FFFBC(BattleObject *object) {
    return scan_panels_in_front(object).column;
}

u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);

RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_80FFFBC(u32 gridX, u32 gridY, u32 reserver, u32 *checked_index) {
    *checked_index = release_panel_reservation(gridX, gridY, reserver).checkedIndex;
}

/* ai_judgeMan_choosePanelTarget_80FFFBC: pick a panel for JudgeMan from the scan results, then release the
 * panel reservation taken for the search. Returns the column and row of the picked panel. */

enum {
    NEAR_COLUMN = 1, /* column the walk starts at for alliance 0 */
    FAR_COLUMN = 6,  /* column the walk starts at for the other alliance */
    CANDIDATE_LIST_SIZE_ai_judgeMan_choosePanelTarget_80FFFBC = 0x18, /* bytes of the candidate panel list */
    CANDIDATE_COLUMN_MASK_ai_judgeMan_choosePanelTarget_80FFFBC =
        7 /* low bits of a candidate: its column; the high nibble is its row */
};

typedef struct {
    u32 panelX; /* column of the picked panel, or 0 for none */
    u32 panelY; /* row of the picked panel */
} PanelPick_sub_80FFFBC;

/* Start column of a scan, by the object's alliance. */
static s32 initial_scan_column(BattleObject *obj) {
    return obj->Alliance != 0 ? FAR_COLUMN : NEAR_COLUMN;
}

/* Choose one entry at random from the candidate list (count entries). */
static PanelPick_sub_80FFFBC pick_random_candidate(const u8 *candidates, u32 count) {
    u32 roll = step_positive_rng().value;
    u32 entry = candidates[bios_divide(roll, count).remainder];
    PanelPick_sub_80FFFBC pick = {entry & CANDIDATE_COLUMN_MASK_ai_judgeMan_choosePanelTarget_80FFFBC, entry >> 4};
    return pick;
}

/* Scan for a panel. The candidate list is filled by the object_getPanels* callees as the search goes. */
static PanelPick_sub_80FFFBC search_panel(BattleObject *target, u32 required_flags, u32 forbidden_flags,
                                          BattleObject *obj, u8 *candidates) {
    u32 row = target->PanelY;
    u32 step = call_object_getFrontDirection_sub_80FFFBC(obj);

    call_object_reservePanel_sub_80FFFBC(obj->PanelX, obj->PanelY, (ObjectHeader *)obj);
    u32 scanned = call_battle_scanPanelsInFront_800D58C_sub_80FFFBC(obj);
    u32 stop_column = scanned - call_object_getFrontDirection_sub_80FFFBC(obj);

    /* Walk the columns from the start column toward the stop column, stepping by `step`. */
    s32 column = initial_scan_column(obj);
    u32 count = 0;
    while (column != stop_column) {
        count = scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(column, row, required_flags,
                                                                            forbidden_flags, candidates);
        if (count != 0) {
            break;
        }
        column += step;
        if (column < NEAR_COLUMN || column >= FAR_COLUMN) {
            break;
        }
    }
    if (count != 0) {
        return pick_random_candidate(candidates, count);
    }

    /* No candidate in the column walk: look at the first panel in the scan direction. */
    PanelSearch_object_getFirstPanelInDirectionFiltered first =
        find_first_panel_in_direction(initial_scan_column(obj), row, required_flags, forbidden_flags, step);
    if (first.panelX == 0 || first.panelX != stop_column) {
        PanelPick_sub_80FFFBC direct = {first.panelX, first.panelY};
        return direct;
    }

    /* It is the stop column: choose among all the other matching panels instead. */
    u32 other_count = get_other_panels_filtered(required_flags, forbidden_flags, obj, candidates);
    if (other_count == 0) {
        PanelPick_sub_80FFFBC none = {0, 0};
        return none;
    }
    return pick_random_candidate(candidates, other_count);
}

/* checked_index is set by the reservation release. */
static PanelPick_sub_80FFFBC choose_panel_target(BattleObject *target, u32 required_flags, u32 forbidden_flags,
                                                 BattleObject *obj, u32 *checked_index) {
    u8 candidates[CANDIDATE_LIST_SIZE_ai_judgeMan_choosePanelTarget_80FFFBC];
    PanelPick_sub_80FFFBC pick = search_panel(target, required_flags, forbidden_flags, obj, candidates);
    call_object_removePanelReserve_sub_80FFFBC(obj->PanelX, obj->PanelY, (uintptr_t)obj, checked_index);
    return pick;
}

Next ai_judgeMan_choosePanelTarget_80FFFBC(void) {
    /* The original pushes and pops r4 and r7, so restore their entry values on return. */
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    PanelPick_sub_80FFFBC pick = choose_panel_target(G(BattleObject, R0), R2, R3, G(BattleObject, R5), &R3);
    R0 = pick.panelX;
    R1 = pick.panelY;
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_findClosestPanelOnObjectRow_8100070 ── */
PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);

/* The panel picked by the row search, and the row that was searched. */
typedef struct {
    u32 position;
    u32 row;
} closest_panel_result;

/* Find the closest panel on the row that row_obj stands on, searching for the
 * asking object's alliance. The two panel filters go straight to the search. */
static closest_panel_result find_closest_panel(BattleObject *row_obj, u32 panel_filter_first, u32 panel_filter_second,
                                               u32 caller_value, BattleObject *asking_obj) {
    u32 row = row_obj->PanelY;
    u32 alliance = asking_obj->Alliance;

    PanelSearchWithCompare found = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(
        alliance, row, panel_filter_first, panel_filter_second, caller_value, asking_obj);

    closest_panel_result closest;
    closest.position = found.search.position;
    closest.row = row;
    return closest;
}

/* battle_findClosestPanelOnObjectRow_8100070(r0 = row source object, r2/r3 = panel filters, r5 = asking object)
 * -> r0 = closest matching panel, r1 = searched row. The filters, the value in r4 and
 * the asking object are put back after the search, which can change them. */
Next battle_findClosestPanelOnObjectRow_8100070(void) {
    u32 filter_first = R2, filter_second = R3;
    u32 caller_value = R4, asking_object = R5;
    closest_panel_result closest = find_closest_panel(G(BattleObject, R0), filter_first, filter_second, caller_value,
                                                      G(BattleObject, asking_object));
    R0 = closest.position;
    R1 = closest.row;
    R2 = filter_first, R3 = filter_second;
    R4 = caller_value, R5 = asking_object;
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnThreeAhead ── */
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/*
 * AI attack action: lays down a line of collision regions one, two and three
 * panels in front of the acting battle object, re-reading the object's facing
 * direction before each spawn.
 */

enum {
    FIRST_PANEL_AHEAD = 1,
    SECOND_PANEL_AHEAD = 2,
    THIRD_PANEL_AHEAD = 3,
    AHEAD_REGION_LENGTH = 3,
};

/* The region's color bytes, stored in the spawned object's extra vars. */
#define AHEAD_REGION_COLORS 0x4050301u

/* Spawn one collision region `distance` panels in front of battleObj, with the
 * element taken from the attack parameters. */
static CollisionRegionResult spawn_ahead_panel(BattleObject *battleObj, AIAttackVars *attackVars, u32 distance) {
    u32 direction = front_direction_of(battleObj).facing_multiplier;
    u32 panelX = direction * distance + battleObj->PanelX;
    u32 panelY = battleObj->PanelY;
    u32 element = attackVars->HitElementFlags;
    return spawn_collision_region_impl(panelX, panelY, element, 0, AHEAD_REGION_COLORS, battleObj,
                                       attackVars->DamageAndExtraDamage, AHEAD_REGION_LENGTH);
}

/* Spawn the three-panel line ahead of the object, nearest panel first. Returns
 * the result of the farthest panel's spawn. */
CollisionRegionResult ai_attackSpawnThreeAhead_impl(BattleObject *battleObj, AIAttackVars *attackVars) {
    spawn_ahead_panel(battleObj, attackVars, FIRST_PANEL_AHEAD);
    spawn_ahead_panel(battleObj, attackVars, SECOND_PANEL_AHEAD);
    return spawn_ahead_panel(battleObj, attackVars, THIRD_PANEL_AHEAD);
}

/* ai_attackSpawnThreeAhead(r5 = battle object, r7 = attack vars) -> r1, r2, r3 */
Next ai_attackSpawnThreeAhead(void) {
    CollisionRegionResult last = ai_attackSpawnThreeAhead_impl(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = last.panel_x, R2 = last.panel_y, R3 = last.element;
    RETURN_TO_CALLER();
}

/* ── battle_getPanelBehindScanHit ── */
PanelScan scan_panels_in_front(BattleObject *object);

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_battle_getPanelBehindScanHit(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

/* battle_getPanelBehindScanHit: scan the panels in front of the battle object. If a hit
 * is found, return its column minus the enemy's direction (the panel behind the hit).
 * Otherwise return the scan result unchanged (0). */
u32 get_panel_behind_scan_hit(BattleObject *object) {
    u32 hit_column = scan_panels_in_front(object).column;

    if (hit_column == 0) {
        return hit_column;
    }

    u32 enemy_direction = call_object_getEnemyDirection_battle_getPanelBehindScanHit(object);
    return hit_column - enemy_direction;
}

/* battle_getPanelBehindScanHit(r5 = battle object) -> r0 */
Next battle_getPanelBehindScanHit(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R0 = get_panel_behind_scan_hit(G(BattleObject, R5));
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_highlightTargetPanel ── */
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

/* Where and what to flash around the targeted column. */
enum {
    TARGET_HIGHLIGHT_ROW = 2,
    TARGET_HIGHLIGHT_SHAPE = 5,
};

/* Highlight the panel the AI is currently targeting.
 * objectPtr: battle object (its alliance/flip word selects the highlight side).
 * attackVarsPtr: AI attack state (TargetPanelX is the column to flash).
 * Returns the values the region highlight leaves behind for callers. */
HighlightRegionLeftovers highlight_target_panel(BattleObject *objectPtr, AIAttackVars *attackVarsPtr) {
    u32 panelX = attackVarsPtr->TargetPanelX;
    u32 alliance = objectPtr->AllianceAndDirectionFlip;

    return highlight_panel_region(panelX, TARGET_HIGHLIGHT_ROW, TARGET_HIGHLIGHT_SHAPE, alliance);
}

Next ai_highlightTargetPanel(void) {
    HighlightRegionLeftovers leftovers = highlight_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    /* the second output is whatever the region highlight left there, so it is not written here */
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnObjectsOnTargetRows_8100106 ── */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
SpawnObject6dResult spawn_object_6d_on_panel(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *parent, u32 damage, u32 extraVars);

enum { TARGET_ROW_FIRST = 1, TARGET_ROW_LAST = 3, TARGET_ROW_STEP = 2 };

/* Spawn an object 0x6D on the outer two rows of the target column, where the panel passes the check. */
void spawn_objects_on_target_rows(BattleObject *object, AIAttackVars *attack) {
    for (u32 row = TARGET_ROW_FIRST; row <= TARGET_ROW_LAST; row += TARGET_ROW_STEP) {
        u32 checked_index = target_row_filter->clear_flags;
        PanelTest panel = test_panel_with_checked_index(attack->TargetPanelX, row, target_row_filter->set_flags,
                                                        target_row_filter->clear_flags, &checked_index);
        if (panel.check.result != 0) {
            /* the spawn's height is what the panel check leaves */
            spawn_object_6d_on_panel(attack->TargetPanelX, row, attack->HitElementFlags, checked_index,
                                     attack->AttackVariant, object, attack->DamageAndExtraDamage,
                                     (uintptr_t)attack->TargetObjectPtr);
        }
    }
}

/* aiAttack_spawnObjectsOnTargetRows_8100106(r5 = battle object, r7 = attack vars) */
Next aiAttack_spawnObjectsOnTargetRows_8100106(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_objects_on_target_rows(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickRandomFrontPanel_8100144 ── */
PanelScan scan_panels_in_front(BattleObject *object);
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);
PositiveRngResult step_positive_rng(void);

enum {
    FILTER_WORDS = 2, /* per alliance: flags a panel must have, flags it must not have */
    FILTER_WANTED_SET = 0,
    FILTER_WANTED_CLEAR = 1,
    PANEL_LIST_SIZE_sub_8100144 = 0x18, /* room for the encoded panel IDs of one column */
    PANEL_ID_X_MASK_sub_8100144 = 7,    /* panel ID: column in the low bits */
    PANEL_ID_Y_SHIFT_sub_8100144 = 4    /* panel ID: row in the high nibble */
};

/* Pick the panel in front of the attacker that an AI attack should use: a random one of
 * the matching panels in the column one step short of what the forward scan found.
 * random_quotient receives |quotient| of the random draw; it is written only when a panel
 * is drawn, and otherwise keeps what the panel search left there. */
FrontPanelPick pick_random_front_panel(BattleObject *battle_obj, AIAttackVars *ai_vars, u32 *random_quotient) {
    FrontPanelPick pick;
    u32 wanted_set = byte_81001AC[battle_obj->Alliance * FILTER_WORDS + FILTER_WANTED_SET];
    u32 wanted_clear = byte_81001AC[battle_obj->Alliance * FILTER_WORDS + FILTER_WANTED_CLEAR];
    u8 panel_ids[PANEL_LIST_SIZE_sub_8100144];

    /* Scan the panels in front of the attacker; no panel means no target. */
    PanelScan scan = scan_panels_in_front(battle_obj);
    pick.column = scan.column;
    pick.row = scan.leftover_row;
    if (scan.column == 0) {
        return pick;
    }

    /* Step one column back toward the attacker. */
    u32 column = scan.column - get_alliance_direction_object_getEnemyDirection(battle_obj).direction;
    u32 target_row = ai_vars->TargetObjectPtr->PanelY;

    /* If the panel of that column in the target's row passes the filter, return it. */
    if (check_panel_flags(column, target_row, wanted_set, wanted_clear).result != 0) {
        pick.column = column;
        pick.row = target_row;
        return pick;
    }

    /* Collect the matching panels of that column. */
    PanelColumnScan list = scan_panel_column(column, panel_ids, wanted_set, wanted_clear);
    s32 count = list.count;
    pick.column = list.count;
    pick.row = list.last_row_value;
    if (count == 0) {
        return pick;
    }

    /* Pick one of them at random (the BIOS Div: remainder and |quotient|). */
    s32 rng = step_positive_rng().value;
    s32 quotient = rng / count;
    u8 panel_id = panel_ids[rng % count];

    pick.column = panel_id & PANEL_ID_X_MASK_sub_8100144;
    pick.row = panel_id >> PANEL_ID_Y_SHIFT_sub_8100144;
    if (quotient < 0) {
        quotient = -quotient;
    }
    *random_quotient = quotient;
    return pick;
}

Next aiAttack_pickRandomFrontPanel_8100144(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    FrontPanelPick pick = pick_random_front_panel(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R0 = pick.column;
    R1 = pick.row;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
