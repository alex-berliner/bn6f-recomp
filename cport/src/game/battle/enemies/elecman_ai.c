/*
 * battle/enemies/elecman_ai.c
 * The AI of ElecMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_dispatchByScriptId_80F3A04 ── */
void select_attack_branch(BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars);

/* AI script ids are byte offsets into the game's routine table. */
enum {
    AI_SCRIPT_SELECT_ATTACK_BRANCH = 0,
};

/* Run the current AI script routine of a battle object. */
static void run_ai_script(BattleObject *battleObject) {
    AIData *aiData = battleObject->AIDataPtr;
    AIState *attackState = &((AIDataStateRecord *)aiData)->State;
    AIAttackVars *attackVars = (AIAttackVars *)aiData->AttackVars;

    switch (attackState->ScriptId) {
    case AI_SCRIPT_SELECT_ATTACK_BRANCH:
        select_attack_branch(battleObject, attackState, attackVars);
        break;
    default: /* past the end of the routine table: out of domain */
        break;
    }
}

/* aiAttack_dispatchByScriptId_80F3A04(r5 = battle object); the other registers and flags are as the AI routine leaves them */
Next aiAttack_dispatchByScriptId_80F3A04(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_ai_script(G(BattleObject, saved_r5));
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_selectAttackBranch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_linked_data_byte(BattleObject *object);
/* generated wrapper: ai_getObjectPtr60Byte5_80F3C1C calls its typed function get_linked_data_byte directly (C values, no guest registers) */
static inline u32 call_sub_80F3C1C(BattleObject *object) {
    return get_linked_data_byte(object);
}

AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
/* generated wrapper: battle_getAiDifficultyTier_800FE36 calls its typed function get_ai_difficulty_tier directly (C values, no guest registers) */
static inline u32 call_battle_getAiDifficultyTier_800FE36_ai_selectAttackBranch(BattleObject *battleObject) {
    return get_ai_difficulty_tier(battleObject, 0).tier;
}

u32 ai_attack_move_index(BattleObject *object);
/* generated wrapper: ai_getAttackMoveIndex calls its typed function ai_attack_move_index directly (C values, no guest registers) */
static inline u32 call_ai_getAttackMoveIndex(BattleObject *object) {
    return ai_attack_move_index(object);
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_ai_selectAttackBranch(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_ai_selectAttackBranch(void) {
    return step_positive_rng().value;
}

u32 query_with_table_80F3B88(BattleObject *object);
/* generated wrapper: ai_getDifficultyTierDefault_80F3B7A calls its typed function query_with_table_80F3B88 directly (C values, no guest registers) */
static inline u32 call_ai_getDifficultyTierDefault_80F3B7A(BattleObject *object) {
    return query_with_table_80F3B88(object);
}

typedef struct {
    BattleObject *player;
} call_battle_findPlayer_result_ai_selectAttackBranch;
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline call_battle_findPlayer_result_ai_selectAttackBranch call_battle_findPlayer_ai_selectAttackBranch(u32 r0) {
    FindPlayerResult result = find_player_actor(r0);
    return (call_battle_findPlayer_result_ai_selectAttackBranch){result.actor};
}

void start_attack4(u32 action, u32 object);
/* generated wrapper: object_setAttack4 calls its typed function start_attack4 directly (C values, no guest registers) */
static inline void call_object_setAttack4_ai_selectAttackBranch(u32 action, u32 object) {
    start_attack4(action, object);
}

AIAttackVars *set_attack_vars_damage_pair(u32 attackIndex, BattleObject *battleObj);
/* generated wrapper: ai_setAttackVarsDamagePair calls its typed function set_attack_vars_damage_pair directly (C values, no guest registers) */
static inline void call_ai_setAttackVarsDamagePair(u32 attackIndex, BattleObject *battleObj) {
    set_attack_vars_damage_pair(attackIndex, battleObj);
}

u32 lookup_value_for_object_flags(BattleObject *object);
/* generated wrapper: ai_getTierValueWithFlagBonus_80F3BB0 calls its typed function lookup_value_for_object_flags directly (C values, no guest registers) */
static inline u32 call_ai_getTierValueWithFlagBonus_80F3BB0(BattleObject *object) {
    return lookup_value_for_object_flags(object);
}

u32 get_flag_adjusted_value_sub_80F3BD4(const u8 *values_by_tier, BattleObject *object, BattleObject *tier_source);
/* generated wrapper: ai_getTierValueWithFlagBonus_80F3BD4 calls its typed function get_flag_adjusted_value_sub_80F3BD4 directly (C values, no guest registers) */
static inline u32 call_ai_getTierValueWithFlagBonus_80F3BD4(BattleObject *r5) {
    return get_flag_adjusted_value_sub_80F3BD4(G(u8, A_dword_80F3BF4), r5, r5);
}

u32 get_tier_value_with_flag_bonus_sub_80F3BF8(BattleObject *object, u32 *object_out);
/* generated wrapper: ai_getTierByteWithFlagBonus_80F3BF8 calls its typed function get_tier_value_with_flag_bonus_sub_80F3BF8 directly (C values, no guest registers) */
static inline u32 call_sub_80F3BF8(BattleObject *r5) {
    u32 object;
    u32 result = get_tier_value_with_flag_bonus_sub_80F3BF8(r5, &object);
    return result;
}

/* ai_selectAttackBranch (080F3A24-080F3B24): choose and start an AI attack for battle_obj,
 * filling in its attack variables. The final setAttack call leaves its results and flags
 * for the caller, as the original does. */

enum {
    /* turns counted before the setup attack is started */
    SETUP_ATTACK_TURN_COUNT = 3,

    /* hit element flags stored with the difficulty tier */
    ATTACK_HIT_ELEMENT_FLAGS = 3,

    /* random roll in 0..15; each branch ends below its limit */
    ATTACK_ROLL_MASK_ai_selectAttackBranch = 0xF,
    TARGETED_ROLL_END = 4,
    ADJACENT_PANEL_ROLL_END = 6,
    AIMED_ROLL_END = 8,

    /* attack actions started by this routine */
    ATTACK_ACTION_DEFAULT_TIER = 9,
    ATTACK_ACTION_SETUP = 0xA,
    ATTACK_ACTION_TARGETED = 0xB,
    ATTACK_ACTION_ADJACENT_PANEL = 0xC,
    ATTACK_ACTION_AIMED = 0xD,

    /* which damage pair each attack loads */
    DAMAGE_PAIR_TARGETED = 0,
    DAMAGE_PAIR_ADJACENT_PANEL = 1,
    DAMAGE_PAIR_AIMED = 2,
};

/* Opponent battle object: the player on the other side (alliance flipped). */
static BattleObject *find_opponent_ai_selectAttackBranch(BattleObject *battle_obj) {
    return call_battle_findPlayer_ai_selectAttackBranch(battle_obj->Alliance ^ 1).player;
}

/* Store the AI difficulty tier and mark the attack as initialised. */
static void set_tier_and_init_flag(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    attack_vars->AttackVariant = call_battle_getAiDifficultyTier_800FE36_ai_selectAttackBranch(battle_obj);
    attack_vars->HitElementFlags = ATTACK_HIT_ELEMENT_FLAGS;
}

/* Low roll: damage-pair attack with target and aux parameter. */
static void branch_low_roll(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    set_tier_and_init_flag(battle_obj, attack_vars);
    call_ai_setAttackVarsDamagePair(DAMAGE_PAIR_TARGETED, battle_obj);
    attack_vars->AttackDuration = call_ai_getTierValueWithFlagBonus_80F3BB0(battle_obj);
    attack_vars->ScratchVarWord = (uintptr_t)&battle_obj->ExtraWord60;
    attack_vars->AiAttackParamWord = (uintptr_t)&battle_obj->ExtraWord64;
    attack_vars->TargetObjectPtr = find_opponent_ai_selectAttackBranch(battle_obj);
    attack_vars->PanelChooseCallback = A_ai_pickAttackTargetIndex_80F4658 + 1;
    call_object_setAttack0_ai_selectAttackBranch(ATTACK_ACTION_TARGETED, battle_obj);
}

/* First middle roll: damage-pair attack with the flag-bonus tier value. */
static void branch_mid_roll_a(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    set_tier_and_init_flag(battle_obj, attack_vars);
    call_ai_setAttackVarsDamagePair(DAMAGE_PAIR_ADJACENT_PANEL, battle_obj);
    attack_vars->AttackDuration = call_ai_getTierValueWithFlagBonus_80F3BD4(battle_obj);
    attack_vars->ScratchVarWord = (uintptr_t)&battle_obj->ExtraWord68;
    attack_vars->PanelChooseCallback = A_battle_pickRandomAdjacentPanel_80F45B8 + 1;
    call_object_setAttack0_ai_selectAttackBranch(ATTACK_ACTION_ADJACENT_PANEL, battle_obj);
}

/* Second middle roll: damage-pair attack aimed at the opponent. */
static void branch_mid_roll_b(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    set_tier_and_init_flag(battle_obj, attack_vars);
    call_ai_setAttackVarsDamagePair(DAMAGE_PAIR_AIMED, battle_obj);
    attack_vars->AttackDuration = call_sub_80F3BF8(battle_obj);
    attack_vars->TargetObjectPtr = find_opponent_ai_selectAttackBranch(battle_obj);
    call_object_setAttack0_ai_selectAttackBranch(ATTACK_ACTION_AIMED, battle_obj);
}

/* High roll: default-tier attack using the setAttack4 path. */
static void branch_high_roll(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    attack_vars->AttackVariant = call_battle_getAiDifficultyTier_800FE36_ai_selectAttackBranch(battle_obj);
    attack_vars->PanelChooseCallback = A_battle_pickRandomAdjacentPanel_80F45B8 + 1;
    attack_vars->AttackDuration = call_ai_getDifficultyTierDefault_80F3B7A(battle_obj);
    attack_vars->TargetObjectPtr = find_opponent_ai_selectAttackBranch(battle_obj);
    call_object_setAttack4_ai_selectAttackBranch(ATTACK_ACTION_DEFAULT_TIER, (uintptr_t)battle_obj);
}

void select_attack_branch(BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars) {
    /* Early turns: count the turn. Once enough are counted, start the setup attack. */
    if ((s32)call_sub_80F3C1C(battle_obj) <= 1) {
        u32 turn = ai_state->TurnCounter;
        if (turn < SETUP_ATTACK_TURN_COUNT) {
            ai_state->TurnCounter = turn + 1;
        } else {
            ai_state->TurnCounter = 0;
            set_tier_and_init_flag(battle_obj, attack_vars);
            attack_vars->AttackDuration = call_ai_getAttackMoveIndex(battle_obj);
            attack_vars->ScratchVarWord = (uintptr_t)&battle_obj->ExtraWord60;
            call_object_setAttack0_ai_selectAttackBranch(ATTACK_ACTION_SETUP, battle_obj);
            return;
        }
    }

    /* Otherwise pick a branch from a random roll. */
    {
        u32 roll = call_GetPositiveSignedRNG_ai_selectAttackBranch() & ATTACK_ROLL_MASK_ai_selectAttackBranch;
        if (roll < TARGETED_ROLL_END) {
            branch_low_roll(battle_obj, attack_vars);
        } else if (roll < ADJACENT_PANEL_ROLL_END) {
            branch_mid_roll_a(battle_obj, attack_vars);
        } else if (roll < AIMED_ROLL_END) {
            branch_mid_roll_b(battle_obj, attack_vars);
        } else {
            branch_high_roll(battle_obj, attack_vars);
        }
    }
}

/* Thin adapter: the original saves and restores r4-r7 around its body. */
Next ai_selectAttackBranch(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    select_attack_branch(G(BattleObject, saved_r5), G(AIState, saved_r6), G(AIAttackVars, saved_r7));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initAiDifficulty ── */
AiParamPairResult ai_indexed_param_pair(u32 index, BattleObject *battle_object);
SpawnLinkedResult spawn_linked_object_object_spawnType26Linked(u32 *linkSlot, u32 x, u32 element, u32 z, u32 params,
                                                               BattleObject *parent, u32 damage, u32 *extraWordSlot);

enum { DIFFICULTY_LINKED_OBJECT_ELEMENT = 3 };

/* Spawn the AI's linked object by its difficulty tier; it is kept in the object's extra variables. Returns what the
 * spawn leaves. */
static u32 spawn_difficulty_object(u32 spawn_z, BattleObject *object) {
    u32 tier = get_ai_difficulty_tier(object, 0).tier;
    AiParamPairResult params = ai_indexed_param_pair(0, object);
    return spawn_linked_object_object_spawnType26Linked(&object->ExtraWord60, params.ai_data,
                                                        DIFFICULTY_LINKED_OBJECT_ELEMENT, spawn_z, tier, object,
                                                        params.pair, &object->ExtraWord64)
        .elementOrAlliance;
}

/* battle_initAiDifficulty(r3 = spawn Z, r5 = battle object) -> r3 */
Next battle_initAiDifficulty(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R3 = spawn_difficulty_object(R3, G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_getDifficultyTierDefault_80F3B7A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F3B7A(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Look up the difficulty tier for the object in the 4-byte tier table (every byte is 0x1E)
 * and return that tier. */
u32 query_with_table_80F3B88(BattleObject *object) {
    return call_sub_800FE28_sub_80F3B7A(dword_80F3B88, object);
}

/* ai_getDifficultyTierDefault_80F3B7A(r5 = object) -> r0 */
Next ai_getDifficultyTierDefault_80F3B7A(void) {
    R0 = query_with_table_80F3B88(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getAttackMoveIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getAttackMoveIndex(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_getAttackMoveIndex(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* Constants from the original literal pools. */
#define ATTACK_MOVE_TABLE     dword_80F3BAC /* pointer passed to ai_getTableByteByDifficultyTier_800FE28 */
#define ATTACK_MOVE_FLAG_MASK 0xA000u       /* object flags that select the alternate move */
/* Added to the attack move index when a masked flag is set. This is an index
 * shift, not a struct field offset, so no bn6f member applies. */
#define ATTACK_MOVE_ALT_INDEX_SHIFT 0x3C

/* Base attack move index for the object, plus ATTACK_MOVE_ALT_INDEX_SHIFT
 * when any of ATTACK_MOVE_FLAG_MASK is set on the object. */
u32 ai_attack_move_index(BattleObject *object) {
    u32 index = call_sub_800FE28_ai_getAttackMoveIndex(ATTACK_MOVE_TABLE, object);
    u32 objectFlags = call_object_getFlag_ai_getAttackMoveIndex(object);

    if ((objectFlags & ATTACK_MOVE_FLAG_MASK) != 0) {
        index += ATTACK_MOVE_ALT_INDEX_SHIFT;
    }
    return index;
}

/* ai_getAttackMoveIndex(object) -> attack move index */
Next ai_getAttackMoveIndex(void) {
    R0 = ai_attack_move_index(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierValueWithFlagBonus_80F3BB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F3BB0(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80F3BB0(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* Flags from object_getFlag that select the second value range */
#define SUB_80F3BB0_FLAG_MASK  0xA000
#define SUB_80F3BB0_FLAG_BONUS 0x3C

/* Look up the object's value in the byte table at dword_80F3BD0 (via ai_getTableByteByDifficultyTier_800FE28),
 * adding 0x3C if the object has either of the 0xA000 flags set. */
u32 lookup_value_for_object_flags(BattleObject *object) {
    u32 value = call_sub_800FE28_sub_80F3BB0(dword_80F3BD0, object);

    if (call_object_getFlag_sub_80F3BB0(object) & SUB_80F3BB0_FLAG_MASK) {
        value += SUB_80F3BB0_FLAG_BONUS;
    }

    return value;
}

/* ai_getTierValueWithFlagBonus_80F3BB0(r5 = battle object) -> r0 */
Next ai_getTierValueWithFlagBonus_80F3BB0(void) {
    R0 = lookup_value_for_object_flags(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierValueWithFlagBonus_80F3BD4 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80F3BD4(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

#define BONUS_OBJECT_FLAGS 0xA000
#define FLAGGED_BONUS      0x3C

/* Pick the object's value from the byte table by enemy AI difficulty tier
 * (40, 30, 25, 20), and add 60 if the object has either of the 0xA000 flags. */
u32 get_flag_adjusted_value_sub_80F3BD4(const u8 *values_by_tier, BattleObject *object, BattleObject *tier_source) {
    u32 value = read_ai_tier_byte(values_by_tier, tier_source);

    if (call_object_getFlag_sub_80F3BD4(object) & BONUS_OBJECT_FLAGS) {
        value += FLAGGED_BONUS;
    }
    return value;
}

/* ai_getTierValueWithFlagBonus_80F3BD4(battle object) -> tier value */
Next ai_getTierValueWithFlagBonus_80F3BD4(void) {
    R0 = get_flag_adjusted_value_sub_80F3BD4(G(u8, A_dword_80F3BF4), G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierByteWithFlagBonus_80F3BF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F3BF8(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80F3BF8(BattleObject *object) {
    return object_read_flags(object);
}

/* Object flag bits that earn the bonus, and the amount it adds */
#define BONUS_OBJECT_FLAGS_sub_80F3BF8 0xA000
#define FLAG_BONUS_sub_80F3BF8         0x3C

/* Reads the object's difficulty-tier byte from the table at dword_80F3C18 and adds
 * the bonus if either of the bonus flags is set on the object.
 * Also hands back the object, which the entry point leaves for its caller. */
u32 get_tier_value_with_flag_bonus_sub_80F3BF8(BattleObject *object, u32 *object_out) {
    u32 value = call_sub_800FE28_sub_80F3BF8(dword_80F3C18, object);

    if (call_object_getFlag_sub_80F3BF8(object) & BONUS_OBJECT_FLAGS_sub_80F3BF8) {
        value += FLAG_BONUS_sub_80F3BF8;
    }

    *object_out = (uintptr_t)object;
    return value;
}

/* ai_getTierByteWithFlagBonus_80F3BF8(r5 = battle object) -> r0 */
Next ai_getTierByteWithFlagBonus_80F3BF8(void) {
    u32 object;
    R0 = get_tier_value_with_flag_bonus_sub_80F3BF8(G(BattleObject, R5), &object);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_getObjectPtr60Byte5_80F3C1C ── */
/* Return byte 5 of the record linked to this object, or 0 if it has none. */
u32 get_linked_data_byte(BattleObject *object) {
    Rec_get_linked_data_byte_data *data = (Rec_get_linked_data_byte_data *)object->ExtraBytes60;

    if (data == NULL) {
        return 0;
    }
    return data->unk_05;
}

/* ai_getObjectPtr60Byte5_80F3C1C(r5 = object) -> r0 */
Next ai_getObjectPtr60Byte5_80F3C1C(void) {
    R0 = get_linked_data_byte(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_setAttackVarsDamagePair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_ai_setAttackVarsDamagePair(u32 table,
                                                                                          BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { AI_DAMAGE_TABLE_ENTRY_SIZE = 8 };

/* Pack the attack's damage and extra damage into a single word. */
AIAttackVars *set_attack_vars_damage_pair(u32 attackIndex, BattleObject *battleObj) {
    u32 tableOffset = attackIndex * AI_DAMAGE_TABLE_ENTRY_SIZE;
    u32 damageTable = A_byte_80F3C68 + tableOffset;
    u32 extraDamageTable = A_byte_80F3C8C + tableOffset;

    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_ai_setAttackVarsDamagePair(damageTable, battleObj);
    u32 extraDamage =
        call_battle_aiGetVersionedTableEntry_800FE12_ai_setAttackVarsDamagePair(extraDamageTable, battleObj);

    AIAttackVars *attackVars = (AIAttackVars *)battleObj->AIDataPtr->AttackVars;
    attackVars->DamageAndExtraDamage = damage | (extraDamage << 16);
    return attackVars;
}

/* ai_setAttackVarsDamagePair(r0 = attack index, r5 = battle object) -> r3 */
Next ai_setAttackVarsDamagePair(void) {
    R3 = (uintptr_t)set_attack_vars_damage_pair(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiGetIndexedParamPair ── */
/* The lookup of one halfword in an AI parameter table for the battle object's AI version. */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);

/* Each AI parameter table is an array of 8-byte entries, indexed by the caller's index. */
#define AI_PARAM_ENTRY_HALFWORDS 4

/* Read the indexed entry of both parameter tables through the versioned lookup
 * and pack the two values into one word. */
AiParamPairResult ai_indexed_param_pair(u32 index, BattleObject *battle_object) {
    u32 first = index * AI_PARAM_ENTRY_HALFWORDS;
    TableEntryResult low = lookup_versioned_table_entry(&byte_80F3CD8[first], battle_object);
    TableEntryResult high = lookup_versioned_table_entry(&byte_80F3CFC[first], battle_object);
    return (AiParamPairResult){(high.table_entry << 16) | low.table_entry, high.ai_data_address};
}

/* battle_aiGetIndexedParamPair(r0 = index, r5 = battle object) -> r0 = packed pair, r1 = AI data pointer */
Next battle_aiGetIndexedParamPair(void) {
    AiParamPairResult result = ai_indexed_param_pair(R0, G(BattleObject, R5));
    R0 = result.pair;
    R1 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchMoveStateTick_80F3D24 ── */
/* the handlers of off_80F3D38 (typed functions, called directly) */
u32 choose_panel_and_move(BattleObject *object, AIAttackVars *attack);
MoveStepResult advance_move_and_arrive(BattleObject *obj, AIAttackVars *attack_vars);
void tick_attack_duration(BattleObject *object, AIAttackVars *attack);
/* Selectors of off_80F3D38 (a byte offset; the ROM words, in order: 0x080f3d45, 0x080f3dc1, 0x080f3e0b). */
enum {
    RUN_AI_ATTACK_START_MOVE_TO_CHOSEN_PANEL_80F3D44 = 0,
    RUN_AI_ATTACK_ADVANCE_MOVE_AND_ARRIVE_80F3DC0 = 4,
    RUN_AI_ATTACK_DURATION_TICK = 8,
};

/* Run the current step of an AI attack. The first byte of the attack vars is the
 * step, stored as a byte offset (0, 4, 8) into the handler table:
 * aiAttack_startMoveToChosenPanel_80F3D44, aiAttack_advanceMoveAndArrive_80F3DC0, ai_attackDurationTick. */
static void run_attack_step_sub_80F3D24(AIAttackVars *attack_vars, BattleObject *obj, AIAttackVars *aiVars,
                                        u32 moveArg) {
    u32 state = attack_vars->AttackStep;

    switch (state) {
    case RUN_AI_ATTACK_START_MOVE_TO_CHOSEN_PANEL_80F3D44:
        choose_panel_and_move(obj, aiVars);
        break;
    case RUN_AI_ATTACK_ADVANCE_MOVE_AND_ARRIVE_80F3DC0:
        advance_move_and_arrive(obj, aiVars);
        break;
    case RUN_AI_ATTACK_DURATION_TICK:
        tick_attack_duration(obj, aiVars);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf71ab500) */
        break;
    }
}

/* aiAttack_dispatchMoveStateTick_80F3D24(r7 = AI attack vars), r7 is kept across the handler */
Next aiAttack_dispatchMoveStateTick_80F3D24(void) {
    u32 attack_vars = R7;
    run_attack_step_sub_80F3D24(G(AIAttackVars, attack_vars), G(BattleObject, R5), G(AIAttackVars, R7), R6);
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startMoveToChosenPanel_80F3D44 ── */
bool object_can_move(BattleObject *object);
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
PanelPixelOffset calc_pixel_offset_to_panel(u32 target_x, u32 target_y, u32 scale, BattleObject *obj);
MoveStepResult advance_move_and_arrive(BattleObject *obj, AIAttackVars *attack_vars);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    MOVE_STEP_ADVANCE = 4, /* the steps that the attack goes on to */
    MOVE_STEP_WAIT = 8
};

/* Start the move to the panel that the attack's panel chooser picks: reserve it, work out the speed and take the first
 * step. When the object cannot move or no panel fits, the attack only waits. Returns the attack's next step. */
u32 choose_panel_and_move(BattleObject *object, AIAttackVars *attack) {
    if (object_can_move(object)) {
        const Rec_byte_80F3D9C *panelFlags = &byte_80F3D9C[object->Alliance];
        AiPanelPosition panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback,
                                                       panelFlags->unk_00, panelFlags->unk_04, object, attack);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            PanelPixelOffset offset = calc_pixel_offset_to_panel(
                object->FuturePanelX, object->FuturePanelY, chosen_panel_move_speeds[attack->AttackVariant], object);
            object->XVelocity = offset.offset_x;
            object->YVelocity = offset.offset_y;
            attack->StepTimer = offset.scaled_step;
            advance_move_and_arrive(object, attack);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            attack->StepAndInitFlag = MOVE_STEP_ADVANCE;
            return MOVE_STEP_ADVANCE;
        }
    }
    attack->StepAndInitFlag = MOVE_STEP_WAIT;
    return MOVE_STEP_WAIT;
}

/* aiAttack_startMoveToChosenPanel_80F3D44(r5 = object, r7 = AI attack vars) -> r0 = the next step */
Next aiAttack_startMoveToChosenPanel_80F3D44(void) {
    R0 = choose_panel_and_move(G(BattleObject, R5), G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_advanceMoveAndArrive_80F3DC0 ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_collision_panels_to_current(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* Object flag cleared once the object has arrived on its destination panel. */
#define ARRIVAL_CLEARED_OBJECT_FLAG 0x40

/* What one movement step hands back to its caller, with the carry and overflow it ends on. */

/* Move the object by its velocity for one frame. When the step timer runs out,
 * snap it onto its destination (future) panel and end the attack state. */
MoveStepResult advance_move_and_arrive(BattleObject *obj, AIAttackVars *attack_vars) {
    obj->XCoord = obj->XCoord + obj->XVelocity;
    obj->YCoord = obj->YCoord + obj->YVelocity;

    update_object_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    s32 time_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = time_left;
    if (time_left >= 0) {
        /* still moving: the timer decrement neither borrowed nor overflowed */
        return (MoveStepResult){true, false};
    }

    /* arrived: the reserved future panel becomes the current one */
    u32 panel_x = obj->FuturePanelX;
    u32 panel_y = obj->FuturePanelY;
    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    remove_panel_reserve(panel_x, panel_y, (uintptr_t)obj);
    set_coordinates_from_panels(obj);
    set_collision_panels_to_current(obj);
    clear_object_flags(ARRIVAL_CLEARED_OBJECT_FLAG, obj);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);

    ExitAttackResult exit_state = exit_attack_state_object_exitAttackState_801171C(obj);
    return (MoveStepResult){exit_state.carry, false};
}

Next aiAttack_advanceMoveAndArrive_80F3DC0(void) {
    MoveStepResult result = advance_move_and_arrive(G(BattleObject, R5), G(AIAttackVars, R7));
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_attackDurationTick ── */
/* Last step of an attack: the object keeps its animation and waits for the duration of the attack. Then it leaves the attack state without a change of its animation. */
void tick_attack_duration(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        attack->StepTimer = attack->AttackDuration;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        exit_attack_state_object_exitAttackState_801171C(object);
    }
}

/* ai_attackDurationTick(r5 = battle object, r7 = attack vars) */
Next ai_attackDurationTick(void) {
    tick_attack_duration(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchHitElementHandler ── */
ChargeStepResult_aiAttack_elementChargeStepA_80F3E48 charge_step_a(BattleObject *battle_object, AIAttackVars *vars);
AttackStepResult_sub_80F3E7A update_attack_step_sub_80F3E7A(AIAttackVars *attack_vars);
AttackTickResult_ai_attackTickEndOnTimer ai_attackTickEndOnTimer_core(BattleObject *battleObj, AIAttackVars *attackVars,
                                                                      u32 heldValue, u32 *objectFlags, u32 *aiData,
                                                                      bool carry, bool overflow);

/* Byte offsets into the hit-element handler table, as stored in AttackStep. */
enum { HANDLER_CHARGE_STEP = 0, HANDLER_LINK_AND_WAIT = 4, HANDLER_END_ON_TIMER = 8 };

/* What the handler that ran leaves for the caller. */
typedef struct {
    bool carry;
    bool overflow;
} AttackStepResult_battle_dispatchHitElementHandler;

/* Dispatch to the attack's handler for its attack step. AttackStep is stored as a
 * byte offset into the handler table (0, 4 or 8), so it is not scaled here.
 * The handler's address is left in the held value before the handler runs; a
 * handler may replace it. The object flags and AI data values are only updated
 * by the timer handler. */
static AttackStepResult_battle_dispatchHitElementHandler dispatch_attack_step_handler_battle_dispatchHitElementHandler(
    BattleObject *battle_object, AIAttackVars *attack_vars, u32 *object_flags, u32 *ai_data, bool carry,
    bool overflow) {
    u32 table_offset = attack_vars->AttackStep;
    /* Table of hit-element handler addresses, indexed by byte offset */
    u32 handler = off_80F3E3C[table_offset / sizeof(*off_80F3E3C)];
    AttackStepResult_battle_dispatchHitElementHandler result = {carry, overflow};

    switch (table_offset) {
    case HANDLER_CHARGE_STEP: {
        ChargeStepResult_aiAttack_elementChargeStepA_80F3E48 charge = charge_step_a(battle_object, attack_vars);
        u32 difference = charge.cmp_a - charge.cmp_b;

        result.carry = charge.cmp_a >= charge.cmp_b;
        result.overflow = (((charge.cmp_a ^ charge.cmp_b) & (charge.cmp_a ^ difference)) >> 31) != 0;
        break;
    }
    case HANDLER_LINK_AND_WAIT: {
        AttackStepResult_sub_80F3E7A step = update_attack_step_sub_80F3E7A(attack_vars);

        if (step.counted_down) {
            /* carry and overflow of the timer's decrement by one */
            u32 new_timer = step.old_timer - 1;

            result.carry = step.old_timer >= 1;
            result.overflow = (((step.old_timer ^ 1) & (step.old_timer ^ new_timer)) >> 31) != 0;
        }
        break;
    }
    case HANDLER_END_ON_TIMER: {
        AttackTickResult_ai_attackTickEndOnTimer tick =
            ai_attackTickEndOnTimer_core(battle_object, attack_vars, handler, object_flags, ai_data, carry, overflow);

        result.carry = tick.carry;
        result.overflow = tick.overflow;
        break;
    }
    default: /* past the table: out of domain */
        break;
    }
    return result;
}

/* battle_dispatchHitElementHandler(r5 = battle object, r7 = attack vars); results are the handler's */
Next battle_dispatchHitElementHandler(void) {
    u32 attack_vars = R7;
    AttackStepResult_battle_dispatchHitElementHandler result =
        dispatch_attack_step_handler_battle_dispatchHitElementHandler(G(BattleObject, R5), G(AIAttackVars, R7), &R2,
                                                                      &R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R7 = attack_vars;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_elementChargeStepA_80F3E48 ── */
/* aiAttack_elementChargeStepA_80F3E48 (080F3E48-080F3E7A, THUMB). Step A of the element charge. The
 * first frame switches the attack element to 4, sets the animation, opens the counter window and
 * starts the step timer. Later frames count the timer down and mark the attack step once it runs out. */

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    COUNTER_WINDOW_FRAMES_aiAttack_elementChargeStepA_80F3E48 = 12,
};

/* The word the scratch variable points at; layout as this function uses it. */

ChargeStepResult_aiAttack_elementChargeStepA_80F3E48 charge_step_a(BattleObject *battle_object, AIAttackVars *vars) {
    ChargeStepResult_aiAttack_elementChargeStepA_80F3E48 out;

    if (vars->StepInitialized == 0) {
        /* First frame: switch to element 4, play the charge animation,
         * and start the step timer. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_object->CurAnim = CUR_ANIM_PANEL_MOVE;

        BattleObject **link = vars->ScratchObjects;
        (*link)->PhaseInitialized = 1;

        /* The previous collision address is only handed back, and is not used here. */
        CounterResult counter =
            set_counter_time(COUNTER_WINDOW_FRAMES_aiAttack_elementChargeStepA_80F3E48, battle_object, 0);

        vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;

        /* The MOV leaves C/V as the counter window's last compare set them. */
        out.result = AI_ATTACK_STEP_TIMER_TIMEOUT;
        out.cmp_a = counter.flag_lhs;
        out.cmp_b = counter.flag_rhs;
        return out;
    }

    /* Later frames: count the timer down. */
    u32 timer = vars->StepTimer;
    u32 next = timer - 1;
    vars->StepTimer = next;

    out.result = next;
    out.cmp_a = timer;
    out.cmp_b = 1;

    /* Timer expired (signed result not greater than zero): mark the attack step. */
    if ((s32)next <= 0) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        out.result = AI_ATTACK_STEP_START;
    }
    return out;
}

Next aiAttack_elementChargeStepA_80F3E48(void) {
    ChargeStepResult_aiAttack_elementChargeStepA_80F3E48 flags =
        charge_step_a(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_setLinkedByteAndWait10Frames_80F3E7A ── */
enum {
    ATTACK_LINKED_STATE = 2, /* written to byte 0xB of the linked object */
    ATTACK_STEP_FRAMES_sub_80F3E7A = 10,
    ATTACK_EXPIRED_VALUE = 8 /* written over the step when the timer runs out */
};

/* layout as this function uses it: the slot ScratchVar points to */

/* One frame of a timed attack step. The first call sets up the step and starts a
 * 10-frame timer. Later calls count it down and end the step once it runs out. */
AttackStepResult_sub_80F3E7A update_attack_step_sub_80F3E7A(AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;

        (*attack_vars->ScratchObjects)->PhaseInitialized = ATTACK_LINKED_STATE;

        attack_vars->StepTimer = ATTACK_STEP_FRAMES_sub_80F3E7A;
        return (AttackStepResult_sub_80F3E7A){ATTACK_STEP_FRAMES_sub_80F3E7A, false, 0};
    }

    u32 timer = attack_vars->StepTimer;
    s32 remaining = timer - 1;
    attack_vars->StepTimer = remaining;

    if (remaining <= 0) {
        attack_vars->StepAndInitFlag = ATTACK_EXPIRED_VALUE;
        return (AttackStepResult_sub_80F3E7A){ATTACK_EXPIRED_VALUE, true, timer};
    }
    return (AttackStepResult_sub_80F3E7A){remaining, true, timer};
}

Next aiAttack_setLinkedByteAndWait10Frames_80F3E7A(void) {
    AttackStepResult_sub_80F3E7A result = update_attack_step_sub_80F3E7A(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackTickEndOnTimer ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackTickEndOnTimer: count the attack's step timer down. On the first tick,
 * start the attack. When the timer runs out, clear the battle object's animation
 * and leave the attack state. */

/* heldValue is handed back untouched unless the attack ends. objectFlags and aiData
 * change only when it ends. carry and overflow are the incoming flags, which the
 * first tick keeps. */
AttackTickResult_ai_attackTickEndOnTimer ai_attackTickEndOnTimer_core(BattleObject *battleObj, AIAttackVars *attackVars,
                                                                      u32 heldValue, u32 *objectFlags, u32 *aiData,
                                                                      bool carry, bool overflow) {
    AttackTickResult_ai_attackTickEndOnTimer tick;
    tick.leave = (ExitAttackResult){heldValue, 0, 0, 0, 0};

    if (attackVars->StepInitialized == 0) {
        /* First tick: enter the attack and load the step timer from its duration. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        u16 duration = attackVars->AttackDuration;
        attackVars->StepTimer = duration;
        tick.value = duration;
        tick.flagValue = AI_STEP_INITIALIZED;
        tick.carry = carry;
        tick.overflow = overflow;
        return tick;
    }

    /* Later ticks: count the step timer down. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;

    if (remaining > 0) {
        /* Timer still running. */
        tick.value = remaining;
        tick.flagValue = remaining;
        tick.carry = true;
        tick.overflow = false;
        return tick;
    }

    /* Timer expired: clear the animation and leave the attack state. */
    battleObj->CurAnim = 0;
    tick.leave = exit_attack_state_object_exitAttackState(battleObj);

    *objectFlags = (*objectFlags & tick.leave.keep_mask) | tick.leave.object_flags;
    *aiData = (*aiData & tick.leave.keep_mask) | tick.leave.ai_data;
    tick.value = 0;
    tick.flagValue = 0;
    tick.carry = tick.leave.carry;
    tick.overflow = false;
    return tick;
}

Next ai_attackTickEndOnTimer(void) {
    AttackTickResult_ai_attackTickEndOnTimer t = ai_attackTickEndOnTimer_core(
        G(BattleObject, R5), G(AIAttackVars, R7), R1, &R2, &R3, CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = t.carry;
    cpu.v = t.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runHitElementStepTable_80F3EC6 ── */
/* the handlers of off_80F3ED8 (typed functions, called directly) */
void attack_check_row(BattleObject *object, AIAttackVars *attack);
void try_step_toward_target_row(BattleObject *obj, AIAttackVars *attackVars);
SlideTickResult advance_object_step_aiAttack_slideTowardFuturePanelTick_80F3FB0(BattleObject *object,
                                                                                AIAttackVars *aiVars, u32 *rowOut,
                                                                                u32 *detailOut,
                                                                                CollisionPanelsResult *panels);
AttackTickResult_aiAttack_spawnMarkerAndWaitTick_80F4008 attack_tick_marker(BattleObject *obj, AIAttackVars *attackVars,
                                                                            u32 entryActorTypeOrMask,
                                                                            u32 entryAiDataAddress,
                                                                            u32 entryCollisionAddress);
ChargeTickResult_ai_woodAttackChargeTick wood_attack_charge_tick(u32 detail, u32 element, u32 spawn_arg,
                                                                 BattleObject *battle_obj, AIAttackVars *vars);
void wait_duration_then_exit(BattleObject *object, AIAttackVars *attack);
/* Selectors of off_80F3ED8 (a byte offset; the ROM words, in order: 0x080f3ef1, 0x080f3f25, 0x080f3fb1, 0x080f4009, 0x080f404f, 0x080f40b5). */
enum {
    RUN_AI_ATTACK_CHECK_ROW = 0,
    RUN_AI_TRY_STEP_TOWARD_TARGET_ROW = 4,
    RUN_AI_ATTACK_SLIDE_TOWARD_FUTURE_PANEL_TICK_80F3FB0 = 8,
    RUN_AI_ATTACK_SPAWN_MARKER_AND_WAIT_TICK_80F4008 = 12,
    RUN_AI_WOOD_ATTACK_CHARGE_TICK = 16,
    RUN_AI_ATTACK_WAIT_DURATION_THEN_EXIT_TICK_80F40B4 = 20,
};

/* Looks up the step handler for the attack's attack step and runs it.
 * The table is indexed by the raw element byte (a byte offset into word entries). */
static void run_attack_step_aiAttack_runHitElementStepTable_80F3EC6(struct AIAttackVars *attackVars,
                                                                    BattleObject *object, AIAttackVars *attack,
                                                                    u32 spawn_arg) {
    u8 hitElement = attackVars->AttackStep;

    switch (hitElement) {
    case RUN_AI_ATTACK_CHECK_ROW:
        attack_check_row(object, attack);
        break;
    case RUN_AI_TRY_STEP_TOWARD_TARGET_ROW:
        try_step_toward_target_row(object, attack);
        break;
    case RUN_AI_ATTACK_SLIDE_TOWARD_FUTURE_PANEL_TICK_80F3FB0: {
        u32 rowOut = 0;
        u32 detailOut = 0;
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        advance_object_step_aiAttack_slideTowardFuturePanelTick_80F3FB0(object, attack, &rowOut, &detailOut, &panels);
        break;
    }
    case RUN_AI_ATTACK_SPAWN_MARKER_AND_WAIT_TICK_80F4008:
        attack_tick_marker(object, attack, 0, 0, 0);
        break;
    case RUN_AI_WOOD_ATTACK_CHARGE_TICK:
        wood_attack_charge_tick(0, 0, spawn_arg, object, attack);
        break;
    case RUN_AI_ATTACK_WAIT_DURATION_THEN_EXIT_TICK_80F40B4:
        wait_duration_then_exit(object, attack);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf71ab500) */
        break;
    }
}

/* aiAttack_runHitElementStepTable_80F3EC6: 080F3EC6-080F3EF0 THUMB
 * inputs: r7 (attack vars), lr (return address)
 * outputs: lr, r0-r1 and flags as left by the handler; r7 preserved */
Next aiAttack_runHitElementStepTable_80F3EC6(void) {
    u32 attackVars = R7;
    u32 returnAddress = LR;

    run_attack_step_aiAttack_runHitElementStepTable_80F3EC6(G(struct AIAttackVars, attackVars), G(BattleObject, R5),
                                                            G(AIAttackVars, R7), R3);

    /* The handler call overwrites LR and R7; the original pops both back. */
    LR = returnAddress;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── ai_attackCheckRow ── */
AiPanelPosition choose_ai_target_panel_with(u32 argument, u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                            BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Attack steps by where the picked row is */
enum { STEP_TARGET_IN_OTHER_ROW = 4, STEP_TARGET_IN_OWN_ROW = 0xC };

/* Ask the panel chooser for the row to attack (0 when there is none, then the attack ends) and pick the next step by whether
 * the object stands in that row. */
void attack_check_row(BattleObject *object, AIAttackVars *attack) {
    if (object_can_move(object)) {
        attack->PanelParamFlags2 = 0;
        u32 row = choose_ai_target_panel_with(attack->AiAttackParamWord, (uintptr_t)attack->TargetObjectPtr,
                                              attack->PanelChooseCallback, 0, 0, object, attack)
                      .x;
        if (row != 0) {
            attack->AttackBoost2 = row;
            attack->StepAndInitFlag = row == object->PanelY ? STEP_TARGET_IN_OWN_ROW : STEP_TARGET_IN_OTHER_ROW;
            return;
        }
    }

    exit_attack_state_object_exitAttackState(object);
}

Next ai_attackCheckRow(void) {
    attack_check_row(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_tryStepTowardTargetRow ── */
bool object_can_move(BattleObject *object);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
PanelPixelOffset calc_pixel_offset_to_panel(u32 target_x, u32 target_y, u32 scale, BattleObject *obj);
SlideTickResult advance_object_step_aiAttack_slideTowardFuturePanelTick_80F3FB0(BattleObject *object,
                                                                                AIAttackVars *aiVars, u32 *rowOut,
                                                                                u32 *detailOut,
                                                                                CollisionPanelsResult *panels);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_tryStepTowardTargetRow (0x080F3F24): try to step one panel toward the
 * target row. If the object can move and the destination panel is free,
 * reserve it and start the slide; otherwise leave the attack state. */
void try_step_toward_target_row(BattleObject *obj, AIAttackVars *attackVars) {
    /* Nothing to do if the object cannot move right now. */
    if (!object_can_move(obj)) {
        exit_attack_state_object_exitAttackState(obj);
        return;
    }

    /* Step one row toward the target row: back up if we are past it, else forward. */
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 targetRow = attackVars->AttackBoost2;
    u32 nextRow = (panelY > targetRow) ? panelY - 1 : panelY + 1;

    /* Check the destination panel using the two table words for this alliance. */
    const Rec_byte_80F3F8C *panelRule = &byte_80F3F8C[obj->Alliance];
    if (check_panel_flags(panelX, nextRow, panelRule->unk_00, panelRule->unk_04).result == 0) {
        exit_attack_state_object_exitAttackState(obj);
        return;
    }

    /* Reserve the panel and record it as the future panel. */
    obj->FuturePanelX = panelX;
    obj->FuturePanelY = nextRow;
    reserve_panel(panelX, nextRow, (ObjectHeader *)obj);

    /* Pixel offset to that panel, scaled by the difficulty tier. The panel
     * coordinates are read back from the object, as the original does. */
    u32 futureX = obj->FuturePanelX;
    u32 futureY = obj->FuturePanelY;
    u32 framesPerPanel = byte_80F3FA0[attackVars->AttackVariant];
    PanelPixelOffset offset = calc_pixel_offset_to_panel(futureX, futureY, framesPerPanel, obj);
    obj->XVelocity = offset.offset_x;
    obj->YVelocity = offset.offset_y;
    attackVars->StepTimer = offset.scaled_step;

    /* Run the first slide tick and mark the object as unable to slide again. */
    u32 slideRow = 0;
    u32 slideDetail = 0;
    CollisionPanelsResult slidePanels = {0};
    advance_object_step_aiAttack_slideTowardFuturePanelTick_80F3FB0(obj, attackVars, &slideRow, &slideDetail,
                                                                    &slidePanels);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* Move the attack on to its next step. */
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
}

Next ai_tryStepTowardTargetRow(void) {
    u32 savedR4 = R4, returnAddr = LR;
    try_step_toward_target_row(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_slideTowardFuturePanelTick_80F3FB0 ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 set_collision_panels_to_current(BattleObject *object_addr);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    SLIDE_END_CLEARED_OBJECT_FLAGS = 0x40, /* object flag cleared when the slide ends */
    ATTACK_STEP_OFF_ATTACK_ROW = 4,
    ATTACK_STEP_ON_ATTACK_ROW = 0xC
};

/* Result of one tick of the slide: the value the tick ends on, and the two operands of its
 * deciding compare (timer against 1, or panel row against attack row). */

/* Advance the object by its velocity and refresh its panel bookkeeping. While the
 * step timer is still running, just store the decremented timer. When it runs out,
 * snap the object onto its target panel, release the reservation, and set the hit
 * element from whether the object sits on the attack row.
 * rowOut and detailOut receive the values the tick leaves behind for its caller:
 * the panel row and Z position before the collision sync (which may replace them),
 * then, once the step finishes, the attack row and the object's flag word. */
SlideTickResult advance_object_step_aiAttack_slideTowardFuturePanelTick_80F3FB0(BattleObject *object,
                                                                                AIAttackVars *aiVars, u32 *rowOut,
                                                                                u32 *detailOut,
                                                                                CollisionPanelsResult *panels) {
    SlideTickResult result;
    SetFlagResult movingFlag;
    u16 stepTimer;
    u8 futureX, futureY, panelY, attackRow;
    u16 hitElement;

    /* Move by velocity. */
    object->XCoord += object->XVelocity;
    object->YCoord += object->YVelocity;

    /* Recompute the panels under the object. */
    update_object_panels(object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);
    *rowOut = panels->delta_y;
    *detailOut = panels->old_x;

    /* Count down the step timer; keep going while it has not run out. */
    stepTimer = aiVars->StepTimer;
    aiVars->StepTimer = stepTimer - 1;
    if (stepTimer != 0) {
        result.value = stepTimer - 1;
        result.compareLeft = stepTimer;
        result.compareRight = 1;
        return result;
    }

    /* Step finished: land on the target panel. */
    futureX = object->FuturePanelX;
    futureY = object->FuturePanelY;
    object->PanelX = futureX;
    object->PanelY = futureY;
    remove_panel_reserve(futureX, futureY, (uintptr_t)object);
    set_coordinates_from_panels(object);
    set_collision_panels_to_current(object);
    clear_object_flags(SLIDE_END_CLEARED_OBJECT_FLAGS, object);
    movingFlag = object_set_flag1(1 << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* Attack step depends on whether the object is on the attack row. */
    panelY = object->PanelY;
    attackRow = aiVars->AttackBoost2;
    if (panelY == attackRow) {
        hitElement = ATTACK_STEP_ON_ATTACK_ROW;
    } else {
        hitElement = ATTACK_STEP_OFF_ATTACK_ROW;
    }
    aiVars->StepAndInitFlag = hitElement;

    *rowOut = attackRow;
    *panels = PANELS_NOT_UPDATED; /* the landing left its own r3 */
    *detailOut = movingFlag.flags;
    result.value = hitElement;
    result.compareLeft = panelY;
    result.compareRight = attackRow;
    return result;
}

/* aiAttack_slideTowardFuturePanelTick_80F3FB0(r5 = object, r7 = AI attack vars) */
Next aiAttack_slideTowardFuturePanelTick_80F3FB0(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 savedR4 = R4, savedR6 = R6, returnAddr = LR;
    SlideTickResult res = advance_object_step_aiAttack_slideTowardFuturePanelTick_80F3FB0(
        G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R2, &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R0 = res.value;
    R4 = savedR4, R6 = savedR6, LR = returnAddr;
    SET_FLAGS_CMP(res.compareLeft, res.compareRight);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnMarkerAndWaitTick_80F4008 ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
u32 spawn_linked_object31(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

/* aiAttack_spawnMarkerAndWaitTick_80F4008 (0x080F4008): one tick of the marker attack.
 * First tick (StepInitialized == 0): set the element to 4, spawn the marker on the
 * object's panel, and start a 30-tick wait.
 * Later ticks: count the wait down; when it runs out, set AttackStep to 0x10.
 */

enum {
    MARKER_SPAWN_VARIANT = 5,    /* low byte of the marker's spawn parameters; the alliance goes above it */
    MARKER_HEIGHT = 0,           /* the marker starts on the ground */
    MARKER_COUNTER_TIME = 6,     /* counter time given to the attacker when the marker appears */
    WAIT_DONE_ATTACK_STEP = 0x10 /* stored in AttackStep when the wait runs out */
};

AttackTickResult_aiAttack_spawnMarkerAndWaitTick_80F4008 attack_tick_marker(BattleObject *obj, AIAttackVars *attackVars,
                                                                            u32 entryActorTypeOrMask,
                                                                            u32 entryAiDataAddress,
                                                                            u32 entryCollisionAddress) {
    AttackTickResult_aiAttack_spawnMarkerAndWaitTick_80F4008 result;

    if (attackVars->StepInitialized == 0) {
        /* First tick: take the element and spawn the marker on the object's panel. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_PANEL_WAIT;

        PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(obj->PanelX, obj->PanelY);
        u32 spawnParams = (obj->Alliance << 8) | MARKER_SPAWN_VARIANT;
        attackVars->PanelParamFlags2 = spawn_linked_object31(position.x, position.y, MARKER_HEIGHT, spawnParams, obj);

        /* Set the counter time and start the wait. No earlier collision address to hand on. */
        CounterResult counter = set_counter_time(MARKER_COUNTER_TIME, obj, 0);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;

        result.value = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        result.actorTypeOrMask = counter.actor_type_or_mask;
        result.aiDataAddress = (uintptr_t)counter.ai_data;
        result.collisionAddress = counter.collision_address;
        /* Carry and overflow stay as the counter time setup left them. */
        result.compareLhs = counter.flag_lhs;
        result.compareRhs = counter.flag_rhs;
        return result;
    }

    /* Later ticks: count the wait down. */
    u32 timer = attackVars->StepTimer;
    s32 remaining = timer - 1;
    attackVars->StepTimer = remaining;

    if (remaining > 0) {
        result.value = remaining;
    } else {
        /* Wait over: set AttackStep. */
        attackVars->StepAndInitFlag = WAIT_DONE_ATTACK_STEP;
        result.value = WAIT_DONE_ATTACK_STEP;
    }
    result.actorTypeOrMask = entryActorTypeOrMask;
    result.aiDataAddress = entryAiDataAddress;
    result.collisionAddress = entryCollisionAddress;
    result.compareLhs = timer;
    result.compareRhs = 1;
    return result;
}

/* aiAttack_spawnMarkerAndWaitTick_80F4008(r5 = obj, r7 = attackVars) -> r0, flags */
Next aiAttack_spawnMarkerAndWaitTick_80F4008(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6; /* kept across the calls */
    AttackTickResult_aiAttack_spawnMarkerAndWaitTick_80F4008 res =
        attack_tick_marker(G(BattleObject, object), G(AIAttackVars, R7), R1, R2, R3);
    R0 = res.value;
    R1 = res.actorTypeOrMask, R2 = res.aiDataAddress, R3 = res.collisionAddress;
    R4 = savedR4, R5 = object, R6 = savedR6;
    SET_FLAGS_CMP(res.compareLhs, res.compareRhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_woodAttackChargeTick ── */
SpawnObj1EResult spawn_obj1e(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                             u32 damage);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 set_object_destroy_state(BattleObject *object);

typedef struct {
    u32 element;
    u32 spawn_arg;
} call_battle_spawnObj1E_result;
/* generated wrapper: battle_spawnObj1E calls its typed function spawn_obj1e directly (C values, no guest registers) */
static inline call_battle_spawnObj1E_result call_battle_spawnObj1E(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg,
                                                                   u32 variant, BattleObject *parent, u32 damage) {
    SpawnObj1EResult result = spawn_obj1e(panel_x, panel_y, element, spawn_arg, variant, parent, damage);
    return (call_battle_spawnObj1E_result){result.r2, result.r3};
}

/* ai_woodAttackChargeTick (080F404E-080F40B4)
 * Wood attack charge. The first tick marks the attack as charging, spawns the
 * charge effect, plays its sound and starts the step timer from a per-tier table.
 * Later ticks count the timer down and set the hit element when it runs out.
 */

enum {
    CHARGE_SOUND = 0xBA,
    LINKED_PHASE_CHARGING = 4, /* byte written to the linked object while the charge runs */
    LINKED_PHASE_RELEASED = 5  /* and when the charge timer has run out */
};

/* What the tick leaves behind for its caller. */

/* Later ticks: count the step timer down. When it has run out, set the hit element. */
static ChargeTickResult_ai_woodAttackChargeTick charge_countdown(u32 detail, u32 element, u32 spawn_arg,
                                                                 AIAttackVars *vars) {
    ChargeTickResult_ai_woodAttackChargeTick res;
    u32 timer = vars->StepTimer;

    vars->StepTimer = timer - 1;

    res.element = element;
    res.spawn_arg = spawn_arg;
    res.carry = timer >= 1; /* no borrow from the decrement */
    res.overflow = false;

    if (timer > 1) {
        res.value = timer - 1;
        res.detail = detail;
        res.last_result = timer - 1;
        return res;
    }

    /* The timer has run out. */
    BattleObject **link = vars->ScratchObjects;
    (*link)->PhaseInitialized = LINKED_PHASE_RELEASED;
    vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    res.value = AI_ATTACK_STEP_COUNTDOWN;
    res.detail = LINKED_PHASE_RELEASED;
    res.last_result = AI_ATTACK_STEP_COUNTDOWN;
    return res;
}

/* First tick: start the charge. */
static ChargeTickResult_ai_woodAttackChargeTick charge_start(u32 spawn_arg, BattleObject *battle_obj,
                                                             AIAttackVars *vars) {
    ChargeTickResult_ai_woodAttackChargeTick res;

    vars->StepInitialized = AI_STEP_INITIALIZED;
    battle_obj->CurAnim = CUR_ANIM_COLUMN_ATTACK;

    call_battle_spawnObj1E_result spawn =
        call_battle_spawnObj1E(battle_obj->PanelX, battle_obj->PanelY, vars->HitElementFlags, spawn_arg,
                               vars->AttackVariant, battle_obj, vars->DamageAndExtraDamage);

    SoundQueueFlags sound = play_sound_effect(CHARGE_SOUND, spawn.element);

    BattleObject **link = vars->ScratchObjects;
    (*link)->PhaseInitialized = LINKED_PHASE_CHARGING;

    /* The step timer depends on the attack's tier. */
    vars->StepTimer = byte_80F40AC[vars->AttackVariant];

    u32 sound_sum = sound.lhs + sound.rhs;
    res.element = spawn.element;
    res.spawn_arg = spawn.spawn_arg;
    res.carry = false; /* doubling the tier byte into a table offset carries nothing out */
    res.overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sound_sum)) >> 31) != 0;

    BattleObject *target = vars->PanelParamObject;
    res.value = (uintptr_t)target;
    res.detail = A_byte_80F40AC;
    res.last_result = (uintptr_t)target;
    if (target == 0) {
        return res;
    }

    /* Destroy the object the attack still refers to. */
    u32 destroy_result = set_object_destroy_state(target);
    res.detail = destroy_result;
    res.last_result = destroy_result;
    return res;
}

ChargeTickResult_ai_woodAttackChargeTick wood_attack_charge_tick(u32 detail, u32 element, u32 spawn_arg,
                                                                 BattleObject *battle_obj, AIAttackVars *vars) {
    if (vars->StepInitialized != 0) {
        return charge_countdown(detail, element, spawn_arg, vars);
    }
    return charge_start(spawn_arg, battle_obj, vars);
}

/* Entry point. r4 and r6 are saved and restored here, because the callees may
 * change them and the original pushes and pops them. */
Next ai_woodAttackChargeTick(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    ChargeTickResult_ai_woodAttackChargeTick res =
        wood_attack_charge_tick(R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = res.value, R1 = res.detail, R2 = res.element, R3 = res.spawn_arg;
    R4 = saved_r4, R6 = saved_r6;
    SET_FLAGS_NZ(res.last_result);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitDurationThenExitTick_80F40B4 ── */
/* Last step of an attack: the object goes back to its idle animation and waits for the duration of the attack. Then it leaves the attack state. */
void wait_duration_then_exit(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attack->StepTimer = attack->AttackDuration;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        exit_attack_state_object_exitAttackState(object);
    }
}

/* aiAttack_waitDurationThenExitTick_80F40B4(r5 = battle object, r7 = attack vars) */
Next aiAttack_waitDurationThenExitTick_80F40B4(void) {
    wait_duration_then_exit(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementState_80F40D8 ── */
/* the handlers of off_80F40EC (typed functions, called directly) */
struct linked_spawn_leftovers select_attack_state(BattleObject *battle_obj, AIAttackVars *ai_vars);
u32 begin_dash(BattleObject *object, AIAttackVars *attack);
attack_step_result_ai_attackStepMovement attack_step_movement(BattleObject *object, AIAttackVars *attack_vars,
                                                              u32 *collision_record_out, u32 *object_flags_out,
                                                              CollisionPanelsResult *panels);
ScratchHitElement set_attack_step_from_scratch_tile(AIAttackVars *attack_vars, bool carry, bool overflow);
WindupResult_ai_stepAttackWindup step_attack_windup_ai_stepAttackWindup(BattleObject *object, AIAttackVars *vars,
                                                                        u32 collision_address);
void setup_attack_step(BattleObject *obj, AIAttackVars *attackVars);
AttackTickResult_aiAttack_tickDurationThenExit_80F4274 tick_attack_duration_aiAttack_tickDurationThenExit_80F4274(
    BattleObject *object, AIAttackVars *attackVars, u32 passThrough, u32 *objectFlags, u32 *aiData, bool carry,
    bool overflow);
/* Selectors of off_80F40EC (a byte offset; the ROM words, in order: 0x080f4109, 0x080f4145, 0x080f41c1, 0x080f420b, 0x080f422d, 0x080f4257, 0x080f4275). */
enum {
    RUN_AI_SELECT_ATTACK_STATE = 0,
    RUN_AI_ATTACK_BEGIN_DASH = 4,
    RUN_AI_ATTACK_STEP_MOVEMENT = 8,
    RUN_BATTLE_SET_ATTACK_STEP_FROM_SCRATCH_TILE = 12,
    RUN_AI_STEP_ATTACK_WINDUP = 16,
    RUN_AI_ATTACK_INIT_ELEMENT_AND_HIT_STATE_80F4256 = 20,
    RUN_AI_ATTACK_TICK_DURATION_THEN_EXIT_80F4274 = 24,
};

/* AttackStep holds a byte offset into the attack-state handler table. */
static void run_attack_state_handler_sub_80F40D8(AIAttackVars *attack_vars, BattleObject *battle_obj,
                                                 AIAttackVars *ai_vars) {
    u32 hit_element = attack_vars->AttackStep;

    switch (hit_element) {
    case RUN_AI_SELECT_ATTACK_STATE:
        select_attack_state(battle_obj, ai_vars);
        break;
    case RUN_AI_ATTACK_BEGIN_DASH:
        begin_dash(battle_obj, ai_vars);
        break;
    case RUN_AI_ATTACK_STEP_MOVEMENT: {
        u32 left_r1 = 0;
        u32 left_r2 = 0;
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        attack_step_movement(battle_obj, ai_vars, &left_r1, &left_r2, &panels);
        break;
    }
    case RUN_BATTLE_SET_ATTACK_STEP_FROM_SCRATCH_TILE:
        set_attack_step_from_scratch_tile(ai_vars, false, false);
        break;
    case RUN_AI_STEP_ATTACK_WINDUP:
        step_attack_windup_ai_stepAttackWindup(battle_obj, ai_vars, 0);
        break;
    case RUN_AI_ATTACK_INIT_ELEMENT_AND_HIT_STATE_80F4256:
        setup_attack_step(battle_obj, ai_vars);
        break;
    case RUN_AI_ATTACK_TICK_DURATION_THEN_EXIT_80F4274: {
        u32 left_r2 = 0;
        u32 left_r3 = 0;
        tick_attack_duration_aiAttack_tickDurationThenExit_80F4274(battle_obj, ai_vars, 0, &left_r2, &left_r3, false,
                                                                   false);
        break;
    }
    default: /* out of domain: byte offset 28 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2403b550) */
        break;
    }
}

Next aiAttack_dispatchHitElementState_80F40D8(void) {
    u32 attack_vars_addr = R7;
    u32 return_addr = LR;
    run_attack_state_handler_sub_80F40D8(G(AIAttackVars, attack_vars_addr), G(BattleObject, R5), G(AIAttackVars, R7));
    R7 = attack_vars_addr;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_selectAttackState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_selectAttackState(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

struct linked_spawn_leftovers spawn_linked_element_object(u32 unused_arg, u32 spawn_x, u32 spawn_y, u32 spawn_z,
                                                          u32 spawn_param, BattleObject *parent, u32 damage,
                                                          BattleObject **owner_slot);

static struct linked_spawn_leftovers spawn_attack_element(u32 flags, u32 flag_mask, u32 element_flags, u32 variant,
                                                          u32 packed_mode, BattleObject *parent, u32 damage,
                                                          BattleObject **scratch) {
    return spawn_linked_element_object(flags, flag_mask, element_flags, variant, packed_mode, parent, damage, scratch);
}

/* Battle-AI attack selection: picks an attack mode from the object's HP and
 * status flags, spawns the linked attack element, and records the hit element. */

enum {
    AI_MODE_FLAGGED = 1, /* object has one of the flags in AI_FLAG_MASK */
    AI_MODE_DEFAULT = 3, /* normal attack */
    AI_MODE_LOW_HP = 4,  /* HP at or below half of max HP */
    AI_FLAG_MASK = 0xA000,
    HIT_ELEMENT_ID = 4
};

/* Returns what the spawn call leaves behind, which the caller of this function receives. */
struct linked_spawn_leftovers select_attack_state(BattleObject *battle_obj, AIAttackVars *ai_vars) {
    u32 max_hp_half = battle_obj->MaxHP >> 1;
    u32 hp = battle_obj->HP;

    u32 attack_mode = AI_MODE_DEFAULT;
    if (max_hp_half >= hp) {
        attack_mode = AI_MODE_LOW_HP;
    }

    u32 flags = call_object_getFlag_ai_selectAttackState(battle_obj);
    if (flags & AI_FLAG_MASK) {
        attack_mode = AI_MODE_FLAGGED;
    }

    u32 element_flags = ai_vars->HitElementFlags;
    u32 variant = ai_vars->AttackVariant;
    u32 packed_mode = (attack_mode << 8) | variant;
    /* each word spans two adjacent u16 fields (little-endian) */
    u32 damage = ai_vars->Damage | (ai_vars->ExtraDamage << 16);
    BattleObject **scratch = ai_vars->ScratchObjects;

    struct linked_spawn_leftovers leftovers =
        spawn_attack_element(flags, AI_FLAG_MASK, element_flags, variant, packed_mode, battle_obj, damage, scratch);

    /* the hit element goes in the low byte, the high byte (StepInitialized) is cleared */
    ai_vars->AttackStep = HIT_ELEMENT_ID;
    ai_vars->StepInitialized = 0;
    return leftovers;
}

/* ai_selectAttackState(r5 = battle object, r7 = AI attack vars) -> r0 = hit element id, r1-r3 = spawn leftovers */
Next ai_selectAttackState(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_lr = LR;
    struct linked_spawn_leftovers left = select_attack_state(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = HIT_ELEMENT_ID;
    R1 = left.r1, R2 = left.r2, R3 = left.r3;
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7, LR = entry_lr;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── ai_attackBeginDash ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
PanelPixelOffset calc_pixel_offset_to_panel(u32 target_x, u32 target_y, u32 scale, BattleObject *obj);
attack_step_result_ai_attackStepMovement attack_step_movement(BattleObject *object, AIAttackVars *attack_vars,
                                                              u32 *collision_record_out, u32 *object_flags_out,
                                                              CollisionPanelsResult *panels);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Values stored in the attack's AttackStep by ai_attackBeginDash (also its return value). */
enum {
    ATTACK_STEP_DASH = 0x8,        /* dash started */
    ATTACK_STEP_DASH_BLOCKED = 0xC /* no dash: object cannot move, or no panel was chosen */
};

/* Sets the dash velocity and step timer toward the reserved panel, takes the first movement
 * step, then blocks panel sliding. */
static void start_dash_movement(BattleObject *object, AIAttackVars *attack) {
    u32 tier = attack->AttackVariant;
    u32 speed = byte_80F41B0[tier];
    PanelPixelOffset movement;
    u32 collision_record;
    u32 object_flags;
    CollisionPanelsResult panels = {0};

    movement = calc_pixel_offset_to_panel(object->FuturePanelX, object->FuturePanelY, speed, object);
    object->XVelocity = movement.offset_x;
    object->YVelocity = movement.offset_y;
    attack->StepTimer = movement.scaled_step;

    collision_record = movement.offset_y;
    object_flags = movement.scaled_step;
    attack_step_movement(object, attack, &collision_record, &object_flags, &panels);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
}

/* Tries to start the dash for battle object `object` with attack variables at `attack`.
 * Returns the AttackStep value it stored. */
u32 begin_dash(BattleObject *object, AIAttackVars *attack) {
    u32 hit_element = ATTACK_STEP_DASH_BLOCKED;

    if (object_can_move(object)) {
        /* Alliance selects an 8-byte entry holding two dash parameter words */
        const Rec_byte_80F419C *table = &byte_80F419C[object->Alliance];
        /* The alliance's callback picks the destination panel */
        AiPanelPosition panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback,
                                                       table->unk_00, table->unk_04, object, attack);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(object->FuturePanelX, object->FuturePanelY, (ObjectHeader *)object);
            start_dash_movement(object, attack);
            hit_element = ATTACK_STEP_DASH;
        }
    }

    attack->StepAndInitFlag = hit_element;
    return hit_element;
}

Next ai_attackBeginDash(void) {
    begin_dash(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepMovement ── */
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 set_collision_panels_to_current(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    FLAG_CLEARED_ON_LANDING = 0x40, /* object flag dropped when the step ends */
    LANDED_ATTACK_STEP = 0xC        /* attack step set when the step ends */
};

/* Second operand of a compare against 0 that leaves N, Z, C and V all clear. */
#define FLAGS_ALL_CLEAR_RHS 0x80000001u

/* ai_attackStepMovement (080F41C0): one step of an attack's movement.
 * Moves the object by its velocity and refreshes its panels. When the step
 * timer runs out it snaps the object onto its future panel, releases the old
 * panel reservation, sets the moving flag, and marks the attack step.
 *
 * Flags: while the timer runs they are those of CMP(timer, 1). Once it has
 * expired, N, Z, C and V are all clear. */

/* The collision record and object flags outputs are written only on landing. */
attack_step_result_ai_attackStepMovement attack_step_movement(BattleObject *object, AIAttackVars *attack_vars,
                                                              u32 *collision_record_out, u32 *object_flags_out,
                                                              CollisionPanelsResult *panels) {
    attack_step_result_ai_attackStepMovement result;

    /* Advance the object by its velocity. */
    object->XCoord += object->XVelocity;
    object->YCoord += object->YVelocity;

    set_panels_from_object(object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);
    *collision_record_out = panels->delta_y;
    *object_flags_out = panels->old_x;

    /* Count down the step timer. */
    u32 step_timer = attack_vars->StepTimer;
    u32 remaining = step_timer - 1;
    attack_vars->StepTimer = remaining;

    if (step_timer != 0) {
        /* Step still in progress. */
        result.value = remaining;
        result.flag_lhs = step_timer;
        result.flag_rhs = 1;
        return result;
    }

    /* Timer expired: land on the future panel. */
    u8 future_x = object->FuturePanelX;
    u8 future_y = object->FuturePanelY;
    object->PanelX = future_x;
    object->PanelY = future_y;

    remove_panel_reserve(future_x, future_y, (uintptr_t)object);
    set_coordinates_from_panels(object);
    set_collision_panels_to_current(object);

    clear_object_flags(FLAG_CLEARED_ON_LANDING, object);
    SetFlagResult moving_flag = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    *collision_record_out = (uintptr_t)moving_flag.collisionData;
    *object_flags_out = moving_flag.flags;
    *panels = PANELS_NOT_UPDATED; /* the landing left its own r3 */

    attack_vars->StepAndInitFlag = LANDED_ATTACK_STEP;

    result.value = LANDED_ATTACK_STEP;
    result.flag_lhs = 0;
    result.flag_rhs = FLAGS_ALL_CLEAR_RHS;
    return result;
}

/* Thin adapter: r5 = object, r7 = attack vars. */
Next ai_attackStepMovement(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 caller_r4 = R4, caller_r6 = R6, return_addr = LR;
    attack_step_result_ai_attackStepMovement res =
        attack_step_movement(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R2, &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4, R6 = caller_r6;
    LR = return_addr;
    R0 = res.value;
    SET_FLAGS_CMP(res.flag_lhs, res.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── battle_setHitElementFromScratchTile ── */
#define SCRATCH_TILE_TYPE_SPECIAL 4

#define ATTACK_STEP_ORDINARY_TILE 0x4
#define ATTACK_STEP_SPECIAL_TILE  0x10
#define ATTACK_STEP_NO_TILE       0x18

/* Choose the attack's attack step from its scratch tile. */
ScratchHitElement set_attack_step_from_scratch_tile(AIAttackVars *attack_vars, bool carry, bool overflow) {
    ScratchHitElement result;
    Rec_set_hit_element_from_scratch_tile_tile *tile =
        *(Rec_set_hit_element_from_scratch_tile_tile **)attack_vars->ScratchVarWord;

    if (tile != NULL) {
        u8 type = tile->unk_09;

        result.element = type == SCRATCH_TILE_TYPE_SPECIAL ? ATTACK_STEP_SPECIAL_TILE : ATTACK_STEP_ORDINARY_TILE;
        result.carry = type >= SCRATCH_TILE_TYPE_SPECIAL;
        result.overflow = false;
    } else {
        /* With no tile, preserve the incoming carry and overflow flags. */
        result.element = ATTACK_STEP_NO_TILE;
        result.carry = carry;
        result.overflow = overflow;
    }

    attack_vars->StepAndInitFlag = result.element;
    return result;
}

Next battle_setHitElementFromScratchTile(void) {
    ScratchHitElement result = set_attack_step_from_scratch_tile(G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_stepAttackWindup ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

/* ai_stepAttackWindup (0x080F422C): windup step of an AI attack.
 * First step: set the attack element, play the windup animation and start
 * the counter. Later steps: count the step timer down, and when it runs out
 * set the attack step. */

enum { WINDUP_ANIMATION = 0x12, WINDUP_COUNTER_TIME = 0xC, WINDUP_STEP_FRAMES = 0x14, WINDUP_ATTACK_STEP = 0x14 };

/* What the step leaves for its caller: the timer value (also the N/Z result),
 * the values left by starting the counter, and the carry/overflow flags. */

/* The counter values are passed in and returned unchanged by the countdown steps. */
WindupResult_ai_stepAttackWindup step_attack_windup_ai_stepAttackWindup(BattleObject *object, AIAttackVars *vars,
                                                                        u32 collision_address) {
    WindupResult_ai_stepAttackWindup out;

    if (vars->StepInitialized == 0) {
        /* First step: start the windup */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = WINDUP_ANIMATION;
        CounterResult counter = set_counter_time(WINDUP_COUNTER_TIME, object, collision_address);
        vars->StepTimer = WINDUP_STEP_FRAMES;

        out.timer_value = WINDUP_STEP_FRAMES;
        /* Carry and overflow are those of the counter's last comparison */
        out.carry = counter.flag_lhs >= counter.flag_rhs;
        out.overflow =
            (((counter.flag_lhs ^ counter.flag_rhs) & (counter.flag_lhs ^ (counter.flag_lhs - counter.flag_rhs))) >>
             31) != 0;
    } else {
        /* Count down the step timer */
        u32 timer = vars->StepTimer;
        u32 next = timer - 1;
        vars->StepTimer = next;

        /* Carry and overflow of timer - 1 */
        out.carry = timer != 0;
        out.overflow = false;

        if ((s32)next > 0) {
            out.timer_value = next;
        } else {
            /* Timer expired: set the attack step. The original stores a halfword
             * at the AttackStep offset, which also clears the StepInitialized
             * byte after it. */
            vars->AttackStep = WINDUP_ATTACK_STEP;
            vars->StepInitialized = 0;
            out.timer_value = WINDUP_ATTACK_STEP;
        }
    }
    return out;
}

Next ai_stepAttackWindup(void) {
    WindupResult_ai_stepAttackWindup result =
        step_attack_windup_ai_stepAttackWindup(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    SET_FLAGS_NZ(R0 = result.timer_value);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_initElementAndHitState_80F4256 ── */
/* If the attack has no element yet, give it element 4 and switch the object to animation 0x13. Then,
 * if the word the scratch variable points to is zero, move the attack to the hit step. */
void setup_attack_step(BattleObject *obj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_DASH;
    }

    u32 *scratchPtr = attackVars->ScratchWords;
    u32 value = *scratchPtr;
    if (value != 0) {
        return;
    }

    attackVars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
}

Next aiAttack_initElementAndHitState_80F4256(void) {
    setup_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickDurationThenExit_80F4274 ── */
/* Written to StepInitialized on the first frame, where it doubles as the "countdown started" marker. */

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Run the attack's countdown for one frame. When it expires, reset the object's animation and leave
 * the attack state; only then are `objectFlags`, `aiData` and the passed-through value replaced by
 * what leaving the state hands back. */
AttackTickResult_aiAttack_tickDurationThenExit_80F4274 tick_attack_duration_aiAttack_tickDurationThenExit_80F4274(
    BattleObject *object, AIAttackVars *attackVars, u32 passThrough, u32 *objectFlags, u32 *aiData, bool carry,
    bool overflow) {
    AttackTickResult_aiAttack_tickDurationThenExit_80F4274 result;
    ExitAttackResult notLeft = {passThrough, 0, 0, 0, 0};
    u32 timer;

    result.leaving = notLeft;

    if (attackVars->StepInitialized == 0) {
        u32 duration;

        /* Written to StepInitialized on the first frame, where it doubles as the "countdown started" marker */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        duration = attackVars->AttackDuration;
        attackVars->StepTimer = duration;

        result.carry = carry;
        result.overflow = overflow;
        return result;
    }

    timer = attackVars->StepTimer;
    attackVars->StepTimer = timer - 1;

    result.carry = timer >= 1;
    result.overflow = false; /* a 16-bit timer minus 1 cannot overflow */

    if (timer > 1) {
        return result;
    }

    /* Time is up. */
    object->CurAnim = 0;
    result.leaving = exit_attack_state_object_exitAttackState(object);

    *objectFlags = (*objectFlags & result.leaving.keep_mask) | result.leaving.object_flags;
    *aiData = (*aiData & result.leaving.keep_mask) | result.leaving.ai_data;

    result.carry = result.leaving.carry != 0;
    result.overflow = false;
    return result;
}

/* aiAttack_tickDurationThenExit_80F4274(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_tickDurationThenExit_80F4274(void) {
    AttackTickResult_aiAttack_tickDurationThenExit_80F4274 r =
        tick_attack_duration_aiAttack_tickDurationThenExit_80F4274(G(BattleObject, R5), G(AIAttackVars, R7), R1, &R2,
                                                                   &R3, CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runHitElementStateHandler_80F4298 ── */
void set_attack_step_ai_setHitElementForAttack(BattleObject *attacker, AIAttackVars *attack);
StartMoveResult reserve_adjacent_panel_and_start_move(BattleObject *obj, AIAttackVars *vars, u32 *requiredFlags,
                                                      u32 *forbiddenFlags);
SlideCompare advance_sliding_attack(BattleObject *object, AIAttackVars *attackVars, u32 *value, u32 *targetRowOut,
                                    u32 *objectFlags, CollisionPanelsResult *panels);
void attack_step_sub_80F43DC(BattleObject *obj, AIAttackVars *vars);
void update_slide_attack(BattleObject *obj, AIAttackVars *vars);
void attack_spawn_region_step(BattleObject *object, AIAttackVars *attackVars);
void land_on_future_panel_and_exit(BattleObject *battleObj, AIAttackVars *attackVars);

/* Byte offsets into the hit-element attack's handler table. */
enum {
    STEP_SET_ATTACK_STEP = 0,
    STEP_RESERVE_PANEL_AND_START_MOVE = 4,
    STEP_ADVANCE_MOVE_AND_COMMIT_PANEL = 8,
    STEP_SPAWN_PANEL_MARKER_AND_WAIT = 12,
    STEP_SLIDE_TOWARD_TARGET_COLUMN = 16,
    STEP_SPAWN_ATTACK_REGION = 20,
    STEP_LAND_AND_EXIT = 24,
};

/* Runs the current step of the hit-element attack. The state byte is a byte offset into the
 * handler table: set element, reserve the adjacent panel and start moving, commit the panel,
 * spawn the panel marker, slide toward the target column, spawn the attack region, then land
 * on the future panel and exit. */
static void run_attack_step_state_handler(BattleObject *obj, AIAttackVars *attack_vars, u32 ai_data_address,
                                          u32 required_flags, u32 forbidden_flags) {
    u32 state = attack_vars->AttackStep;

    switch (state) {
    case STEP_SET_ATTACK_STEP:
        set_attack_step_ai_setHitElementForAttack(obj, attack_vars);
        break;
    case STEP_RESERVE_PANEL_AND_START_MOVE:
        reserve_adjacent_panel_and_start_move(obj, attack_vars, &required_flags, &forbidden_flags);
        break;
    case STEP_ADVANCE_MOVE_AND_COMMIT_PANEL: {
        u32 value = state;
        u32 target_row = off_80F42AC[state / sizeof(*off_80F42AC)];
        CollisionPanelsResult panels = {0};

        advance_sliding_attack(obj, attack_vars, &value, &target_row, &required_flags, &panels);
        break;
    }
    case STEP_SPAWN_PANEL_MARKER_AND_WAIT:
        attack_step_sub_80F43DC(obj, attack_vars);
        break;
    case STEP_SLIDE_TOWARD_TARGET_COLUMN:
        update_slide_attack(obj, attack_vars);
        break;
    case STEP_SPAWN_ATTACK_REGION:
        attack_spawn_region_step(obj, attack_vars);
        break;
    case STEP_LAND_AND_EXIT:
        land_on_future_panel_and_exit(obj, attack_vars);
        break;
    default:
        /* past the handler table: out of domain */
        break;
    }
}

/* aiAttack_runHitElementStateHandler_80F4298(r5 = battle object, r7 = AI attack vars);
 * r2, r3 and r6 are passed on to the state handlers that read them; r5 and r7 are kept */
Next aiAttack_runHitElementStateHandler_80F4298(void) {
    u32 object = R5;
    u32 attack_vars = R7;
    run_attack_step_state_handler(G(BattleObject, R5), G(AIAttackVars, R7), R6, R2, R3);
    R5 = object;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── ai_setHitElementForAttack ── */
PanelOnGrid panel_on_grid(u32 column, u32 row);
enum { ATTACK_STEP_CHANGE_ROW = 4, ATTACK_STEP_SAME_ROW = 0xC };

/* First step of an attack along a row: move to the target's row first, unless the object is in it. When the target is
 * not on a panel, the attack ends. */
void set_attack_step_ai_setHitElementForAttack(BattleObject *attacker, AIAttackVars *attack) {
    attack->PanelParamFlags2 = 0;
    BattleObject *target = attack->TargetObjectPtr;
    u32 target_row = target->PanelY;
    if (target_row == attacker->PanelY) {
        attack->StepAndInitFlag = ATTACK_STEP_SAME_ROW;
        return;
    }
    attack->ScratchVarWord = target_row;
    if (panel_on_grid(target->PanelX, target_row).valid != 0) {
        attack->StepAndInitFlag = ATTACK_STEP_CHANGE_ROW;
    } else {
        exit_attack_state_object_exitAttackState(attacker);
    }
}

/* ai_setHitElementForAttack(r5 = battle object, r7 = attack vars) */
Next ai_setHitElementForAttack(void) {
    set_attack_step_ai_setHitElementForAttack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_reserveAdjacentPanelAndStartMove_80F42F6 ── */
bool object_can_move(BattleObject *object);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
PanelPixelOffset calc_pixel_offset_to_panel(u32 target_x, u32 target_y, u32 scale, BattleObject *obj);
SlideCompare advance_sliding_attack(BattleObject *object, AIAttackVars *attackVars, u32 *value, u32 *targetRowOut,
                                    u32 *objectFlags, CollisionPanelsResult *panels);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    SLIDE_STARTED_VALUE = 8 /* left behind once the slide has started */
};

/* Reserve the panel one row above or below the object and start moving onto it.
 * The attack ends if the object can't move or the panel can't be entered.
 * requiredFlags and forbiddenFlags hold the panel masks once they are looked up,
 * and are left with whatever the last step put there. */
StartMoveResult reserve_adjacent_panel_and_start_move(BattleObject *obj, AIAttackVars *vars, u32 *requiredFlags,
                                                      u32 *forbiddenFlags) {
    StartMoveResult result;

    if (object_can_move(obj)) {
        u32 panelX = obj->PanelX;
        u32 panelY = obj->PanelY;
        s32 targetRow = vars->ScratchVarWord;

        /* Step one row down towards the target row (or level with it), else one row up. */
        s32 rowStep = ((s32)panelY <= targetRow) ? 1 : -1;
        u32 destY = panelY + rowStep;

        /* Each alliance has its own pair of panel requirements. */
        const Rec_byte_80F4360 *panelParams = &byte_80F4360[obj->Alliance];
        *requiredFlags = panelParams->unk_00;
        *forbiddenFlags = panelParams->unk_04;

        if (check_panel_flags(panelX, destY, *requiredFlags, *forbiddenFlags).result != 0) {
            obj->FuturePanelX = panelX;
            obj->FuturePanelY = destY;
            reserve_panel(panelX, destY, (ObjectHeader *)obj);

            /* The movement speed depends on the AI difficulty tier. */
            u32 futureX = obj->FuturePanelX;
            u32 futureY = obj->FuturePanelY;
            u32 tier = vars->AttackVariant;
            *forbiddenFlags = A_byte_80F4374; /* the speed table's address is left here */
            u32 speed = byte_80F4374[tier];
            PanelPixelOffset move = calc_pixel_offset_to_panel(futureX, futureY, speed, obj);

            obj->XVelocity = move.offset_x;
            obj->YVelocity = move.offset_y;
            vars->StepTimer = move.scaled_step;

            /* Run the first frame of the slide. */
            u32 slideValue = move.offset_x;
            u32 slideTargetRow = move.offset_y;
            u32 slideObjectFlags = move.scaled_step;
            SlideCompare compare = advance_sliding_attack(obj, vars, &slideValue, &slideTargetRow, &slideObjectFlags,
                                                          &(CollisionPanelsResult){0});
            SetFlagResult flagResult = object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
            vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

            *requiredFlags = flagResult.flags;
            result.value = SLIDE_STARTED_VALUE;
            result.dataPointer = (uintptr_t)flagResult.collisionData;
            /* Carry and overflow stay as the slide's last comparison set them. */
            result.carry = compare.left >= compare.right;
            result.overflow =
                (((compare.left ^ compare.right) & (compare.left ^ (compare.left - compare.right))) >> 31) != 0;
            return result;
        }
    }

    ExitAttackResult exitResult = exit_attack_state_object_exitAttackState(obj);
    *requiredFlags = (*requiredFlags & exitResult.keep_mask) | exitResult.object_flags;
    *forbiddenFlags = (*forbiddenFlags & exitResult.keep_mask) | exitResult.ai_data;
    result.value = 0;
    result.dataPointer = exitResult.ai_or_collision_data;
    result.carry = exitResult.carry;
    result.overflow = false;
    return result;
}

/* aiAttack_reserveAdjacentPanelAndStartMove_80F42F6(r5 = object, r6, r7 = attack vars) */
Next aiAttack_reserveAdjacentPanelAndStartMove_80F42F6(void) {
    u32 callerR4 = R4, callerR6 = R6, returnAddress = LR;
    StartMoveResult result = reserve_adjacent_panel_and_start_move(G(BattleObject, R5), G(AIAttackVars, R7), &R2, &R3);
    R0 = result.value, R1 = result.dataPointer;
    R4 = callerR4, R6 = callerR6, LR = returnAddress;
    SET_FLAGS_NZ(result.value);
    cpu.c = result.carry, cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_advanceMoveAndCommitPanel_80F4384 ── */
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 set_collision_panels_to_current(BattleObject *object_addr);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { FLAGS_CLEARED_ON_ARRIVAL = 0x40, ATTACK_STEP_OFF_TARGET_ROW = 4, ATTACK_STEP_ON_TARGET_ROW = 0xC };

/* The two values of the last comparison the move step made. */

/* Advance a sliding attack object by its velocity and tick the step timer.
 * When the timer runs out, commit the object to its destination panel, mark it as moving,
 * and set AttackStep according to whether it ended on the row held in ScratchVar.
 * value receives the time left, or the attack step on arrival; targetRowOut and
 * objectFlags are written only on arrival. */
SlideCompare advance_sliding_attack(BattleObject *object, AIAttackVars *attackVars, u32 *value, u32 *targetRowOut,
                                    u32 *objectFlags, CollisionPanelsResult *panels) {
    object->XCoord += object->XVelocity;
    object->YCoord += object->YVelocity;
    set_panels_from_object(object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);
    *targetRowOut = panels->delta_y;
    *objectFlags = panels->old_x;

    u32 timer = attackVars->StepTimer;
    u32 timeLeft = timer - 1;
    attackVars->StepTimer = timeLeft;
    if ((s32)timeLeft >= 0) {
        *value = timeLeft;
        return (SlideCompare){timer, 1};
    }

    /* Arrived: the reserved destination becomes the current panel. */
    u32 panelX = object->FuturePanelX;
    u32 panelY = object->FuturePanelY;
    object->PanelX = panelX;
    object->PanelY = panelY;
    remove_panel_reserve(panelX, panelY, (uintptr_t)object);
    set_coordinates_from_panels(object);
    set_collision_panels_to_current(object);
    clear_object_flags(FLAGS_CLEARED_ON_ARRIVAL, object);
    *objectFlags = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object).flags;

    *panels = PANELS_NOT_UPDATED; /* the landing left its own r3 */
    u32 row = object->PanelY;
    u32 targetRow = attackVars->ScratchVarWord;
    u32 hitElement = (row == targetRow) ? ATTACK_STEP_ON_TARGET_ROW : ATTACK_STEP_OFF_TARGET_ROW;
    attackVars->StepAndInitFlag = hitElement;

    *value = hitElement;
    *targetRowOut = targetRow;
    return (SlideCompare){row, targetRow};
}

/* aiAttack_advanceMoveAndCommitPanel_80F4384(r5 = battle object, r7 = AI attack vars)
 *   -> r0, r1, r2, flags */
Next aiAttack_advanceMoveAndCommitPanel_80F4384(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 callerR4 = R4, callerR6 = R6, returnAddress = LR;
    SlideCompare compare = advance_sliding_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R0, &R1, &R2, &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = callerR4, R6 = callerR6;
    LR = returnAddress;
    SET_FLAGS_CMP(compare.left, compare.right);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnPanelMarkerAndWait_80F43DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80F43DC;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80F43DC call_object_getCoordinatesForPanels_sub_80F43DC(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80F43DC){result.x, result.y};
}

u32 spawn_linked_object31(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent);

void attack_step_sub_80F43DC(BattleObject *obj, AIAttackVars *vars) {
    enum { PANEL_MARKER_SPAWN_KIND = 6, SPAWN_ALLIANCE_SHIFT = 8 };

    if (vars->StepInitialized == 0) {
        /* First frame of the attack: set the animation and spawn the marker object on the panel. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_WAIT_TIMER;

        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        call_object_getCoordinatesForPanels_result_sub_80F43DC screen =
            call_object_getCoordinatesForPanels_sub_80F43DC(panel_x, panel_y);

        u32 alliance = obj->Alliance;
        u32 spawn_params = PANEL_MARKER_SPAWN_KIND | (alliance << SPAWN_ALLIANCE_SHIFT);

        /* Remember the marker and start the wait. */
        vars->PanelParamFlags2 = spawn_linked_object31(screen.x, screen.y, 0, spawn_params, obj);
        vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;

        /* The spawn leaves carry and overflow clear, as 0 - 1 does. */
    } else {
        /* Attack already running: count the step timer down. */
        s32 timer = vars->StepTimer;
        s32 remaining = timer - 1;
        vars->StepTimer = remaining;

        if (remaining > 0) {
        } else {
            /* Timer ran out: move to the next step. One halfword write covers AttackStep and StepInitialized. */
            *(u16 *)&vars->AttackStep = AI_ATTACK_STEP_MOVE;
        }
    }
}

Next aiAttack_spawnPanelMarkerAndWait_80F43DC(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, return_address = LR;
    attack_step_sub_80F43DC(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R5 = object, R6 = saved_r6, LR = return_address;
    RETURN_TO_CALLER();
}

/* ── aiAttack_slideTowardTargetColumnTick_80F441C ── */
enum {
    SLIDE_DONE_ACTION = 0x14,       /* next action once the slide has run its course */
    SLIDE_STOPPED_ACTION = 0x18,    /* next action when the slide cannot go on */
    SLIDE_COUNTER_TIME = 6,         /* counter time set when the slide starts */
    SLIDE_PANEL_FILTER = 0x3800000, /* panel flags that stop the slide */
    PANEL_WIDTH_FIXED = 0x280000,   /* 40 pixels in 16.16 fixed point */
    SLIDE_LINKED_ANIM = 0xF         /* animation of the linked object when the slide starts */
};

#define SLIDE_SPEEDS byte_80F44D0 /* u32 speed per AI difficulty tier */

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Advance the sliding object by one frame and count down the slide timer.
 * The slide stops early if the panel it has reached fails the panel check. */
static void advance_slide(BattleObject *obj, AIAttackVars *vars) {
    obj->XCoord += obj->XVelocity;

    PanelPosition_convertXYToPanelXY_800E258 panel = position_to_panel(obj->XCoord, obj->YCoord);
    if (check_panel_flags(panel.column, panel.row, 0, SLIDE_PANEL_FILTER).result == 0) {
        vars->StepAndInitFlag = SLIDE_STOPPED_ACTION;
        return;
    }

    update_object_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer <= 0) {
        vars->StepAndInitFlag = SLIDE_DONE_ACTION;
    }
}

/* Slide attack: on the first frame, set up a horizontal slide towards the panel
 * just short of the target; then move every frame until the timer runs out. */
void update_slide_attack(BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized != 0) {
        advance_slide(obj, vars);
        return;
    }

    vars->StepInitialized = AI_STEP_INITIALIZED; /* mark the slide as set up */

    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    obj->FuturePanelX = panel_x;
    obj->FuturePanelY = panel_y;
    reserve_panel(panel_x, panel_y, (ObjectHeader *)obj);

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    object_set_flag1(1 << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
    /* the previous collision address only feeds a result that is not used here */
    set_counter_time(SLIDE_COUNTER_TIME, obj, 0);

    u32 direction = get_alliance_direction_object_getEnemyDirection(obj).direction;
    u32 tier = vars->AttackVariant;
    s32 speed = SLIDE_SPEEDS[tier];
    obj->XVelocity = speed * direction;

    BattleObject *target = vars->TargetObjectPtr;
    u32 target_x = target->PanelX;
    u32 target_y = target->PanelY;
    if (panel_on_grid(target_x, target_y).valid == 0) {
        vars->StepAndInitFlag = SLIDE_STOPPED_ACTION;
        return;
    }

    /* panels to travel: up to the one in front of the target */
    s32 distance = (target_x - obj->PanelX) * direction - 1;
    if (distance <= 0) {
        vars->StepAndInitFlag = SLIDE_DONE_ACTION;
        return;
    }

    /* frames needed to cover that distance */
    vars->StepTimer = bios_divide(PANEL_WIDTH_FIXED * distance, speed).quotient;
    obj->CurAnim = CUR_ANIM_COUNTDOWN;

    if (vars->PanelParamObject != NULL) {
        vars->PanelParamObject->CurAnim = SLIDE_LINKED_ANIM;
    }

    advance_slide(obj, vars);
}

/* aiAttack_slideTowardTargetColumnTick_80F441C(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_slideTowardTargetColumnTick_80F441C(void) {
    update_slide_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnRegionStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_ai_attackSpawnRegionStep(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

typedef struct {
    u32 panel_x, panel_y, element, template_object;
} call_object_spawnCollisionRegion_result_ai_attackSpawnRegionStep;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_ai_attackSpawnRegionStep
call_object_spawnCollisionRegion_ai_attackSpawnRegionStep(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5,
                                                          u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_ai_attackSpawnRegionStep){
        region.panel_x, region.panel_y, region.element, (u32)(uintptr_t)region.template_object};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ai_attackSpawnRegionStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void spawn_effect_on_front_panel_ai_spawnEffectOnFrontPanel_80F4778(BattleObject *battleObject);
/* generated wrapper: ai_spawnEffectOnFrontPanel_80F4778 calls its typed function spawn_effect_on_front_panel_ai_spawnEffectOnFrontPanel_80F4778 directly (C values, no guest registers) */
static inline void call_ai_spawnEffectOnFrontPanel_80F4778(BattleObject *battleObject) {
    spawn_effect_on_front_panel_ai_spawnEffectOnFrontPanel_80F4778(battleObject);
}

/* ai_attackSpawnRegionStep: 080F44E4-080F455C (THUMB)
 * Attack state machine on StepInitialized:
 *   1 -> spawn wait: count StepTimer down; when it runs out, fire the collision region and
 *        the front-panel effect, then move to the hit wait (element 2) with a new timer
 *   2 -> hit wait: count down; when it runs out, move the attack on to its hit step
 *   other -> start the spawn wait (element 1) with a 10-step timer
 */
enum {
    ATTACK_ELEMENT_SPAWN_WAIT = 1,
    ATTACK_ELEMENT_HIT_WAIT = 2,
    REGION_SPAWN_PARAMS = 0x705FF04, /* spawn parameters of the collision region */
    REGION_SPAWN_MODE = 3,           /* region colors of the collision region */
    REGION_SPAWN_SOUND = 0xB0,       /* sound effect played with the region */
    HIT_WAIT_BASE_FRAMES = 14,       /* added to AttackDuration for the hit wait */
    PANEL_PARAM_MARK = 0x10          /* written into the panel parameter block */
};

/* Counts StepTimer down by one; true while the wait is still running. */
static bool count_down_step_timer(AIAttackVars *attackVars) {
    u32 timerBefore = attackVars->StepTimer;
    attackVars->StepTimer = timerBefore - 1;
    return timerBefore > 1;
}

void attack_spawn_region_step(BattleObject *object, AIAttackVars *attackVars) {
    u32 element = attackVars->StepInitialized;

    if (element == ATTACK_ELEMENT_SPAWN_WAIT) {
        if (count_down_step_timer(attackVars)) {
            return;
        }

        /* Timer expired: fire the collision region and the front-panel effect. */
        object->CurAnim = CUR_ANIM_STEP_BACK;
        u32 direction = call_object_getEnemyDirection_ai_attackSpawnRegionStep(object);
        u32 regionX = direction + object->PanelX;
        u32 regionY = object->PanelY;
        u32 initFlag = attackVars->HitElementFlags;
        u32 damage = attackVars->DamageAndExtraDamage;
        call_object_spawnCollisionRegion_result_ai_attackSpawnRegionStep region =
            call_object_spawnCollisionRegion_ai_attackSpawnRegionStep(
                regionX, regionY, initFlag, 0, REGION_SPAWN_PARAMS, object, damage, REGION_SPAWN_MODE);
        call_PlaySoundEffect_ai_attackSpawnRegionStep(REGION_SPAWN_SOUND, region.element);
        call_ai_spawnEffectOnFrontPanel_80F4778(object);

        /* Move to the hit wait. */
        attackVars->StepTimer = HIT_WAIT_BASE_FRAMES + attackVars->AttackDuration;
        attackVars->StepInitialized = ATTACK_ELEMENT_HIT_WAIT;

        /* Optional panel parameter block: mark it when present. */
        BattleObject *linked_object = attackVars->PanelParamObject;
        if (linked_object != NULL) {
            linked_object->CurAnim = PANEL_PARAM_MARK;
        }
        return;
    }

    if (element == ATTACK_ELEMENT_HIT_WAIT) {
        if (count_down_step_timer(attackVars)) {
            return;
        }
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
        return;
    }

    /* Any other element: start the spawn wait with a 10-step timer. */
    attackVars->StepInitialized = ATTACK_ELEMENT_SPAWN_WAIT;
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
}

/* ai_attackSpawnRegionStep (080F44E4): takes the battle object and its attack vars.
 * The called functions do not keep all of the caller's saved values, so they are restored here. */
Next ai_attackSpawnRegionStep(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    attack_spawn_region_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_landOnFuturePanelAndExit_80F455C ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 set_object_destroy_state(BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum { OBJECT_FLAGS_CLEARED_ON_LANDING = 0x40, OBJECT_FLAGS_SECOND_LANDING_CLEAR_BIT = 0x16 };

/* aiAttack_landOnFuturePanelAndExit_80F455C: 080F455C-080F45B8 THUMB, bn6f asm31.s:139122
 *
 * First run (StepInitialized == 0): move the object onto its future panel, release
 * the panel reservation, update its coordinates, collision and flags, start the
 * landing timer, and destroy the linked object if there is one.
 * Later runs: count the landing timer down and leave the attack state when it
 * runs out.
 */
void land_on_future_panel_and_exit(BattleObject *battleObj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        u32 futureX, futureY;

        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_ANIM_WAIT;

        futureX = battleObj->FuturePanelX;
        futureY = battleObj->FuturePanelY;
        battleObj->PanelX = futureX;
        battleObj->PanelY = futureY;

        remove_panel_reserve(futureX, futureY, (uintptr_t)battleObj);
        set_coordinates_from_panels(battleObj);
        update_collision_panels_object_updateCollisionPanels(battleObj);
        clear_object_flags(OBJECT_FLAGS_CLEARED_ON_LANDING, battleObj);
        object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battleObj);
        clear_object_flags(1u << OBJECT_FLAGS_SECOND_LANDING_CLEAR_BIT, battleObj);

        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;

        if (attackVars->PanelParamFlags2 != 0) {
            set_object_destroy_state(attackVars->PanelParamObject);
        }
    } else {
        s32 remaining = attackVars->StepTimer - 1;

        attackVars->StepTimer = remaining;
        if (remaining <= 0) {
            battleObj->CurAnim = 0;
            exit_attack_state_object_exitAttackState(battleObj);
        }
    }
}

/* aiAttack_landOnFuturePanelAndExit_80F455C(r5 = battle object, r7 = attack vars) */
Next aiAttack_landOnFuturePanelAndExit_80F455C(void) {
    land_on_future_panel_and_exit(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomAdjacentPanel_80F45B8 ── */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PositiveRngResult step_positive_rng(void);

/* Panel search for battle_pickRandomAdjacentPanel_80F45B8 (bn6f). The four panels next to the battle object are tested
 * with test_panel_with_checked_index. Each valid hit is packed as (y << 4) | x into one of two lists:
 * the same-row list if y equals the other object's panel row, else the other-row list.
 * One random hit is then picked from the other-row list if it is non-empty, else from the
 * same-row list. */

enum { NEIGHBOUR_COUNT = 4, PACKED_PANEL_X_MASK_sub_80F45B8 = 0x7 };

/* Neighbour offsets (dx, dy) from the table at A_byte_80F4650: left, up, right, down. */
static const s8 PANEL_NEIGHBOUR[NEIGHBOUR_COUNT][2] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};

typedef struct {
    u32 panel_x; /* picked panel column, or 0 when nothing was found */
    u32 panel_y; /* picked panel row, or the last tested row when nothing was found */
} PanelPick_sub_80F45B8;

/* Picks entry (random % count) from a packed list, with truncating division as the BIOS Div does.
 * Also hands back the RNG's shifted old seed and the magnitude of the quotient. */
static PanelPick_sub_80F45B8 pick_random_entry(const u8 *entries, u32 count, u32 *shifted_seed_out, u32 *quotient_out) {
    PositiveRngResult rng = step_positive_rng();
    s32 divisor = count;
    s32 quotient = (s32)rng.value / divisor;
    s32 index = (s32)rng.value % divisor;
    u8 packed = entries[index];

    PanelPick_sub_80F45B8 pick;
    pick.panel_x = packed & PACKED_PANEL_X_MASK_sub_80F45B8;
    pick.panel_y = packed >> 4;
    *shifted_seed_out = rng.seed_shl1;
    if (quotient < 0) {
        *quotient_out = 0 - quotient;
    } else {
        *quotient_out = quotient;
    }
    return pick;
}

/* The two extra outputs come from the pick, or from the last panel check when no panel passed. */
static PanelPick_sub_80F45B8 pick_adjacent_panel(BattleObject *row_object, u32 wanted_set, u32 wanted_clear,
                                                 BattleObject *battle_object, u32 *shifted_seed_out,
                                                 u32 *quotient_out) {
    u8 other_row_panels[NEIGHBOUR_COUNT]; /* hits whose row differs from the other object's */
    u8 same_row_panels[NEIGHBOUR_COUNT];  /* hits on the other object's row */
    u32 other_row_count = 0;
    u32 same_row_count = 0;
    u32 last_y = 0;

    for (u32 i = 0; i < NEIGHBOUR_COUNT; i++) {
        u32 x = PANEL_NEIGHBOUR[i][0] + battle_object->PanelX;
        u32 y = PANEL_NEIGHBOUR[i][1] + battle_object->PanelY;

        PanelTest test = test_panel_with_checked_index(x, y, wanted_set, wanted_clear, quotient_out);
        *shifted_seed_out = A__object_getPanelDataOffset + 1; /* what the check leaves there */
        last_y = y;

        if (test.check.result == 0) { /* this panel is not a valid target */
            continue;
        }

        u8 packed = x | (y << 4);
        if (y == row_object->PanelY) {
            same_row_panels[same_row_count++] = packed;
        } else {
            other_row_panels[other_row_count++] = packed;
        }
    }

    if (other_row_count != 0) {
        return pick_random_entry(other_row_panels, other_row_count, shifted_seed_out, quotient_out);
    }
    if (same_row_count != 0) {
        return pick_random_entry(same_row_panels, same_row_count, shifted_seed_out, quotient_out);
    }

    PanelPick_sub_80F45B8 none;
    none.panel_x = 0;
    none.panel_y = last_y;
    return none;
}

/* battle_pickRandomAdjacentPanel_80F45B8(r0 = row object, r2, r3 = panel masks, r5 = battle object) ->
 * r0, r1, r2, r3 */
Next battle_pickRandomAdjacentPanel_80F45B8(void) {
    PanelPick_sub_80F45B8 pick = pick_adjacent_panel(G(BattleObject, R0), R2, R3, G(BattleObject, R5), &R2, &R3);
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    RETURN_TO_CALLER();
}

/* ── ai_pickAttackTargetIndex_80F4658 ── */
PositiveRngResult step_positive_rng(void);
PanelOnGrid panel_on_grid(u32 column, u32 row);
RowPick pick_occupied_row(Rec_pick_present_type_slots *slots_addr, u32 remainder, u32 quotient_magnitude);

enum {
    TARGET_ROLL_MASK = 3,       /* the roll is 0 to 3 */
    HEALTHY_ROLL_THRESHOLD = 3, /* minimum roll for the lookup while HP is above a quarter */
    LOW_HP_ROLL_THRESHOLD = 1   /* minimum roll for the lookup at a quarter of max HP or less */
};

/* Outcome of the picker. compare_a and compare_b are the operands of the comparison
 * that determines the carry and overflow flags the picker ends with. */

/* Pick an attack target row: on a high enough roll, take a row from the objects in
 * the slots; otherwise, or if that finds none, use the row of the fallback object's
 * panel if that panel is on the grid.
 * quarter_or_row and roll_needed are further values the picker leaves behind. They are
 * stored before the lookup because the lookup may overwrite both. */
static u32 pick_panel_target(BattleObject *panel_ref, Rec_pick_present_type_slots **slots_ref, BattleObject *obj,
                             u32 *quarter_or_row, u32 *roll_needed) {
    u32 roll = step_positive_rng().value & TARGET_ROLL_MASK;
    u32 hp_quarter = obj->MaxHP >> 2;
    u32 hp = obj->HP;
    u32 threshold = (hp_quarter < hp) ? HEALTHY_ROLL_THRESHOLD : LOW_HP_ROLL_THRESHOLD;

    *quarter_or_row = hp_quarter;
    *roll_needed = threshold;

    if (roll >= threshold) {
        RowPick row_pick = pick_occupied_row(*slots_ref, *quarter_or_row, *roll_needed);
        *roll_needed = row_pick.quotient_magnitude;
        *quarter_or_row = row_pick.remainder;
        PickResult_sub_80F4728 lookup = row_pick.pick;
        if (lookup.type != 0) {
            return lookup.type;
        }
    }

    /* Fall back to the panel of the given object. */
    u32 panel_x = panel_ref->PanelX;
    u32 panel_y = panel_ref->PanelY;
    PanelOnGrid grid = panel_on_grid(panel_x, panel_y);
    *quarter_or_row = panel_y;

    if (grid.valid != 0) {
        /* copying the row into the result clears carry and overflow (0 compared with 1) */
        return panel_y;
    }
    return 0;
}

/* ai_pickAttackTargetIndex_80F4658(r0 = panel_ref, r1 = slots_ref, r5 = obj) -> r0 */
Next ai_pickAttackTargetIndex_80F4658(void) {
    u32 res =
        pick_panel_target(G(BattleObject, R0), G(Rec_pick_present_type_slots *, R1), G(BattleObject, R5), &R1, &R3);
    R0 = res;
    RETURN_TO_CALLER();
}

/* ── ai_calcPixelOffsetToPanel ── */
/* Panel metrics: pixels the object moves per panel along each axis. */
enum {
    PANEL_WIDTH_PX_ai_calcPixelOffsetToPanel = 0x28,
    PANEL_HEIGHT_PX_ai_calcPixelOffsetToPanel = 0x18,
};

/* Result of ai_calcPixelOffsetToPanel: the pixel offset on each axis (the axis
 * that did not move is 0) and the BIOS Div quotient of the scale. */

/* BIOS Div (SWI 6): signed numerator / denominator, returns the quotient in r0. */
static u32 bios_div_ai_calcPixelOffsetToPanel(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* Pixel offset from the object's current panel to the target panel, scaled by
 * 'scale'. Moving along X uses PANEL_WIDTH_PX_ai_calcPixelOffsetToPanel pixels per panel, along Y PANEL_HEIGHT_PX_ai_calcPixelOffsetToPanel. */
PanelPixelOffset calc_pixel_offset_to_panel(u32 target_x, u32 target_y, u32 scale, BattleObject *obj) {
    PanelPixelOffset out;
    u32 pixels_per_panel;
    u32 panel_x = obj->PanelX;

    if (target_x != panel_x) {
        /* Horizontal move */
        out.offset_x = (target_x - panel_x) * scale;
        out.offset_y = 0;
        pixels_per_panel = PANEL_WIDTH_PX_ai_calcPixelOffsetToPanel << 16;
    } else {
        /* Vertical move */
        u32 panel_y = obj->PanelY;
        out.offset_x = 0;
        out.offset_y = (target_y - panel_y) * scale;
        pixels_per_panel = PANEL_HEIGHT_PX_ai_calcPixelOffsetToPanel << 16;
    }

    out.scaled_step = bios_div_ai_calcPixelOffsetToPanel(pixels_per_panel, scale);
    return out;
}

/* ai_calcPixelOffsetToPanel(r0 = target x, r1 = target y, r2 = scale, r5 = object) -> r0, r1, r2 */
Next ai_calcPixelOffsetToPanel(void) {
    PanelPixelOffset off = calc_pixel_offset_to_panel(R0, R1, R2, G(BattleObject, R5));
    R0 = off.offset_x;
    R1 = off.offset_y;
    R2 = off.scaled_step;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomOccupiedRow_80F4728 ── */
PositiveRngResult step_positive_rng(void);

enum {
    FIRST_ROW_battle_pickRandomOccupiedRow_80F4728 = 1, /* lowest panel row considered */
    LAST_ROW_battle_pickRandomOccupiedRow_80F4728 = 3,  /* highest panel row considered */
    OBJECT_SLOTS = 3                                    /* object pointers in the list */
};

/* The pick (chosen row, carry and the value left over from the search or the RNG),
 * together with what the divide by the number of occupied rows leaves. */

/* True if one of the listed objects exists and stands on this panel row. */
static bool row_is_occupied(BattleObject **objects, u8 row) {
    for (u32 i = 0; i < OBJECT_SLOTS; i++) {
        BattleObject *obj = objects[i];
        if (obj != NULL && obj->PanelY == row) {
            return true;
        }
    }
    return false;
}

/* Picks at random one of the panel rows that the listed objects stand on (0 if none).
 * With no occupied row the RNG is not advanced, carry is set, and the divide values stay as passed in. */
RowPick pick_occupied_row(Rec_pick_present_type_slots *slots_addr, u32 remainder, u32 quotient_magnitude) {
    /* The list is three object pointers; the record type only names the last one. */
    BattleObject **objects = (BattleObject **)slots_addr;
    u8 occupied[LAST_ROW_battle_pickRandomOccupiedRow_80F4728];
    u32 count = 0;

    for (u8 row = FIRST_ROW_battle_pickRandomOccupiedRow_80F4728; row <= LAST_ROW_battle_pickRandomOccupiedRow_80F4728;
         row++) {
        if (row_is_occupied(objects, row)) {
            occupied[count++] = row;
        }
    }
    if (count == 0) {
        /* Left over from the search: the last object's row, or 0 if there is no object. */
        BattleObject *last = objects[OBJECT_SLOTS - 1];
        u32 last_row = 0;
        if (last != NULL) {
            last_row = last->PanelY;
        }
        return (RowPick){{0, 1, last_row}, remainder, quotient_magnitude};
    }

    PositiveRngResult rng = step_positive_rng();
    BiosDivision division = bios_divide(rng.value, count);
    /* The BIOS divide keeps the flags, so the carry is the one from the RNG's last add. */
    bool carry = rng.flag_lhs + rng.flag_rhs < rng.flag_lhs;
    /* The remainder indexes the occupied rows. */
    return (RowPick){{occupied[division.remainder], carry, rng.seed_shl1}, division.remainder, division.magnitude};
}

PickResult_sub_80F4728 pick_present_type(Rec_pick_present_type_slots *slots_addr) {
    return pick_occupied_row(slots_addr, 0, 0).pick;
}

/* battle_pickRandomOccupiedRow_80F4728(r0 = pointer to three object pointers) -> r0 = chosen row, or 0 if none.
 * r1 and r3 are the divide's remainder and quotient magnitude, unchanged if there was no divide.
 * C is taken from the pick result; V is 0 on every path (the compare of 0/1 with 1 never overflows). */
Next battle_pickRandomOccupiedRow_80F4728(void) {
    RowPick picked = pick_occupied_row(G(Rec_pick_present_type_slots, R0), R1, R3);
    R0 = picked.pick.type;
    R1 = picked.remainder;
    R2 = picked.pick.r2;
    R3 = picked.quotient_magnitude;
    SET_FLAGS_CMP(picked.pick.carry, 1);
    RETURN_TO_CALLER();
}

/* ── ai_spawnEffectOnFrontPanel_80F4778 ── */
ObjectFlip read_object_flip(BattleObject *obj);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    /* Spawn parameter word of the effect: id in bits 0..7, the owner's flip in
     * bits 8..15, a fixed value in bits 16..23. */
    FRONT_PANEL_EFFECT_ID = 0x16,
    FRONT_PANEL_EFFECT_PARAM_BYTE2 = 3,
    /* Spawn height of the effect, 16.16 fixed point. */
    FRONT_PANEL_EFFECT_Z_ai_spawnEffectOnFrontPanel_80F4778 = 0x10 << 16
};

/* Spawn an effect object on the panel directly in front of a battle object,
 * carrying the object's flip state in its parameters. */
void spawn_effect_on_front_panel_ai_spawnEffectOnFrontPanel_80F4778(BattleObject *battleObject) {
    u32 flip = read_object_flip(battleObject).flipped;
    u32 effectParams = FRONT_PANEL_EFFECT_ID + (flip << 8) + (FRONT_PANEL_EFFECT_PARAM_BYTE2 << 16);

    u32 frontDirection = front_direction_of(battleObject).facing_multiplier;
    u32 panelColumn = battleObject->PanelX;
    u32 panelRow = battleObject->PanelY;

    /* Screen coordinates of the panel in front of the object. */
    PanelPos_object_getCoordinatesForPanels panel = panel_to_screen_coords(frontDirection + panelColumn, panelRow);

    spawn_effect_object_0(panel.x, panel.y, FRONT_PANEL_EFFECT_Z_ai_spawnEffectOnFrontPanel_80F4778, effectParams);
}

/* ai_spawnEffectOnFrontPanel_80F4778(r5 = battle object) */
Next ai_spawnEffectOnFrontPanel_80F4778(void) {
    /* The original restores r4 and lr from its stack frame on return, and keeps r5. */
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedLr = LR;

    spawn_effect_on_front_panel_ai_spawnEffectOnFrontPanel_80F4778(G(BattleObject, R5));

    R4 = savedR4;
    R5 = savedR5;
    LR = savedLr;
    RETURN_TO_CALLER();
}
