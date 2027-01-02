/*
 * battle/enemies/diveman_ai.c
 * The AI of DiveMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_dispatchDiveManAiScript_80FDDE4 ── */
void ai_start_attack(BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars);

/* AI data of a battle object, layout as this function uses it: the AI state block and,
 * after it, the variables of the current attack. */
typedef struct {
    u8 pad_00[0x80];
    u8 State[0x20];
    u8 AttackVars;
} AiScriptRecord;

/* Script ids are byte offsets into the AI script handler table. */
enum { AI_SCRIPT_DIVEMAN_STEP = 0 };

/* Runs the AI script handler selected by the script id of one battle object. */
static void run_ai_script_sub_80FDDE4(BattleObject *battle_object) {
    AiScriptRecord *record = (AiScriptRecord *)battle_object->AIDataPtr;
    AIState *ai_state = (AIState *)record->State;
    AIAttackVars *attack_vars = (AIAttackVars *)&record->AttackVars;

    switch (ai_state->ScriptId) {
    case AI_SCRIPT_DIVEMAN_STEP:
        ai_start_attack(battle_object, ai_state, attack_vars);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* battle_dispatchDiveManAiScript_80FDDE4: r5 = battle object. Runs its AI script handler. */
Next battle_dispatchDiveManAiScript_80FDDE4(void) {
    run_ai_script_sub_80FDDE4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiDiveMan_advanceTurnAndPickAttack_80FDE04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 call_800FE28_with_table_word(BattleObject *arg_r5);
/* generated wrapper: aiDiveMan_getTierByte42To24_80FDF98 calls its typed function call_800FE28_with_table_word directly (C values, no guest registers) */
static inline u32 call_sub_80FDF98(BattleObject *arg_r5) {
    return call_800FE28_with_table_word(arg_r5);
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_sub_80FDE04(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

u32 flag_adjusted_tier_value(BattleObject *object, u32 *object_out);
/* generated wrapper: battle_ai_getFlagAdjustedTierValue_80FDF60 calls its typed function flag_adjusted_tier_value directly (C values, no guest registers) */
static inline u32 call_sub_80FDF60(BattleObject *r5) {
    u32 object;
    u32 result = flag_adjusted_tier_value(r5, &object);
    return result;
}

u32 call_sub_800FE28_with_const_ptr(BattleObject *r5);
/* generated wrapper: aiDiveMan_getTierByteAll2_80FDF84 calls its typed function call_sub_800FE28_with_const_ptr directly (C values, no guest registers) */
static inline u32 call_sub_80FDF84(BattleObject *r5) {
    return call_sub_800FE28_with_const_ptr(r5);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_sub_80FDE04(u32 alliance) {
    return find_player_actor(alliance).actor;
}

u32 select_tier_value(BattleObject *object, u32 *object_out);
/* generated wrapper: ai_selectTierOffsetByObjectFlags_80FDFAC calls its typed function select_tier_value directly (C values, no guest registers) */
static inline u32 call_ai_selectTierOffsetByObjectFlags_80FDFAC(BattleObject *r5) {
    u32 object;
    u32 result = select_tier_value(r5, &object);
    return result;
}

u32 run_with_config_table(BattleObject *tier_index);
/* generated wrapper: aiDiveMan_getTierByte20_80FDFD0 calls its typed function run_with_config_table directly (C values, no guest registers) */
static inline u32 call_sub_80FDFD0(BattleObject *tier_index) {
    return run_with_config_table(tier_index);
}

u32 forward_to_sub_800FE28(BattleObject *arg);
/* generated wrapper: aiDiveMan_getTierByteZero_80FDF4C calls its typed function forward_to_sub_800FE28 directly (C values, no guest registers) */
static inline u32 call_sub_80FDF4C(BattleObject *arg) {
    return forward_to_sub_800FE28(arg);
}

void start_attack4(u32 action, u32 object);
/* generated wrapper: object_setAttack4 calls its typed function start_attack4 directly (C values, no guest registers) */
static inline void call_object_setAttack4_sub_80FDE04(u32 action, u32 object) {
    start_attack4(action, object);
}

PositiveRngResult step_positive_rng(void);
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
void store_ai_damage(u32 index, BattleObject *object);

enum {
    OPENING_TURNS_aiDiveMan_advanceTurnAndPickAttack_80FDE04 = 2, /* turns that only use the panel-choosing attack */
    ATTACKS_BEFORE_SPECIAL = 3,                                   /* random attacks between two special attacks */
    PATTERN_ROLL_MASK = 0xF,                                      /* the pattern roll is 0..15 */
    PATTERN_A_MIN_ROLL = 6,                                       /* rolls from here up pick pattern A */
    ACTION_PANEL_ATTACK_aiDiveMan_advanceTurnAndPickAttack_80FDE04 = 9,
    ACTION_PATTERN_B_ATTACK = 0xA,
    ACTION_SPECIAL_ATTACK = 0xB,
    ACTION_PATTERN_A_ATTACK = 0xC,
    PATTERN_B_HIT_ELEMENT_FLAGS = 1,
    SPECIAL_HIT_ELEMENT_FLAGS = 2
};

/* Start the AI's next attack for this turn. The AI cycles through attack sets: after two early turns
 * it opens with a panel-choosing attack, then alternates between two random attack patterns and a
 * third one every fourth attack. */
static void start_attack_aiDiveMan_advanceTurnAndPickAttack_80FDE04(BattleObject *battle_obj, AIState *ai_state,
                                                                    AIAttackVars *attack_vars,
                                                                    u32 incoming_difficulty) {
    u8 turn_counter = ai_state->TurnCounter;
    u8 attack_counter;
    PositiveRngResult rng;
    AiTierResult difficulty;

    if (turn_counter < OPENING_TURNS_aiDiveMan_advanceTurnAndPickAttack_80FDE04) {
        /* Opening turns: count the turn and start the panel-choosing attack. */
        ai_state->TurnCounter = turn_counter + 1;
        difficulty = get_ai_difficulty_tier(battle_obj, incoming_difficulty);
        attack_vars->AttackVariant = difficulty.tier;
        attack_vars->PanelChooseCallback = A_battle_pickAdjacentPanel_80FE4D0 + 1;
        attack_vars->AttackDuration = call_sub_80FDF4C(battle_obj);
        attack_vars->TargetObjectPtr = call_battle_findPlayer_sub_80FDE04(battle_obj->Alliance ^ 1);
        attack_vars->ScratchVarWord = battle_obj->ExtraWord64;
        call_object_setAttack4_sub_80FDE04(ACTION_PANEL_ATTACK_aiDiveMan_advanceTurnAndPickAttack_80FDE04,
                                           (uintptr_t)battle_obj);
        return;
    }

    /* A full turn has passed: reset the turn counter and check the attack count. */
    ai_state->TurnCounter = 0;
    attack_counter = ai_state->AttackCounter;

    if (attack_counter >= ATTACKS_BEFORE_SPECIAL) {
        /* Every fourth attack: reset the cycle and start the special attack. */
        ai_state->AttackCounter = 0;
        difficulty = get_ai_difficulty_tier(battle_obj, incoming_difficulty);
        attack_vars->AttackVariant = difficulty.tier;
        attack_vars->HitElementFlags = SPECIAL_HIT_ELEMENT_FLAGS;
        attack_vars->AttackDuration = call_ai_selectTierOffsetByObjectFlags_80FDFAC(battle_obj);
        attack_vars->AttackBoost2 = call_sub_80FDFD0(battle_obj);
        store_ai_damage(1, battle_obj);
        call_object_setAttack0_sub_80FDE04(ACTION_SPECIAL_ATTACK, battle_obj);
        return;
    }

    ai_state->AttackCounter = attack_counter + 1;

    /* Pick one of two random attack patterns. */
    rng = step_positive_rng();

    if ((rng.value & PATTERN_ROLL_MASK) >= PATTERN_A_MIN_ROLL) {
        /* Pattern A: attack with the duration from aiDiveMan_getTierByte42To24_80FDF98. */
        difficulty = get_ai_difficulty_tier(battle_obj, rng.seed_shl1);
        attack_vars->AttackVariant = difficulty.tier;
        attack_vars->AttackDuration = call_sub_80FDF98(battle_obj);
        call_object_setAttack0_sub_80FDE04(ACTION_PATTERN_A_ATTACK, battle_obj);
        return;
    }

    /* Pattern B: aim at the opposing player and attack. */
    difficulty = get_ai_difficulty_tier(battle_obj, rng.seed_shl1);
    attack_vars->AttackVariant = difficulty.tier;
    attack_vars->HitElementFlags = PATTERN_B_HIT_ELEMENT_FLAGS;
    store_ai_damage(0, battle_obj);
    attack_vars->AttackDuration = call_sub_80FDF60(battle_obj);
    /* this pattern writes the boost as a halfword */
    *(u16 *)&attack_vars->AttackBoost2 = call_sub_80FDF84(battle_obj);
    attack_vars->TargetObjectPtr = call_battle_findPlayer_sub_80FDE04(battle_obj->Alliance ^ 1);
    call_object_setAttack0_sub_80FDE04(ACTION_PATTERN_B_ATTACK, battle_obj);
}

void ai_start_attack(BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars) {
    start_attack_aiDiveMan_advanceTurnAndPickAttack_80FDE04(battle_obj, ai_state, attack_vars, 0);
}

Next aiDiveMan_advanceTurnAndPickAttack_80FDE04(void) {
    start_attack_aiDiveMan_advanceTurnAndPickAttack_80FDE04(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7),
                                                            R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_attackOpponentAndCachePanel_80FDEC4 ── */
PlayerSearch search_player_actor(u32 alliance, u32 version);
u32 ai_lookup_packed(u32 index, BattleObject *mode);
u32 spawn_linked_child_36(u32 extra_vars, u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 damage,
                          BattleObject **owner_slot);

enum { OPPONENT_ATTACK_KIND = 2 /* the index of its damage, and the element of the attack object */ };

/* Start an attack aimed at the opposing player, by the AI's difficulty tier, then clear one state word and remember
 * the attacker's panel. Returns what the spawn leaves. */
static u32 start_attack_on_opponent(BattleObject *self, u32 spawn_z) {
    u32 tier = get_ai_difficulty_tier(self, 0).tier;
    u32 damage = ai_lookup_packed(OPPONENT_ATTACK_KIND, self);
    PlayerSearch opponent = search_player_actor(self->Alliance ^ 1, 0);
    u32 left = spawn_linked_child_36((uintptr_t)opponent.found.actor, opponent.side_bytes_or_ai_index,
                                     OPPONENT_ATTACK_KIND, spawn_z, tier, self, damage, &self->ExtraObject60);
    self->ExtraWord64 = 0;
    self->ExtraWord68 = self->PanelX | (self->PanelY << 4);
    return left;
}

/* battleObject_attackOpponentAndCachePanel_80FDEC4(r3 = spawn Z, r5 = battle object) -> r3 */
Next battleObject_attackOpponentAndCachePanel_80FDEC4(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R3 = start_attack_on_opponent(G(BattleObject, R5), R3);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_syncPanelCacheTick_80FDEFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
/* generated wrapper: GetAIDataUnk0x48Flag calls its typed function read_ai_data_flags_GetAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline u32 call_GetAIDataUnk0x48Flag(BattleObject *battle_object) {
    return read_ai_data_flags_GetAIDataUnk0x48Flag(battle_object).flags;
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_80FDEFC(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

enum { CACHED_PANEL_X_MASK = 0x07, AI_FLAG_ABOUT_TO_ACT = 0x20 };

/* When the object moves, save its previous panel and cache its current panel.
 * Packed positions store the column in the low three bits and the row above bit 3. */
static void update_panel_cache(BattleObject *obj) {
    u32 cached = obj->ExtraWord68;
    u32 cached_x = cached & CACHED_PANEL_X_MASK;
    u32 cached_y = cached >> 4;
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;

    if (cached_x == panel_x && cached_y == panel_y) {
        return;
    }

    obj->ExtraWord64 = cached_x | (cached_y << 4);
    obj->ExtraWord68 = panel_x | (panel_y << 4);
}

/* Mark the object as about to act when requested by its AI, then track its panel. */
void sync_object_panel(BattleObject *obj) {
    if (call_GetAIDataUnk0x48Flag(obj) & AI_FLAG_ABOUT_TO_ACT) {
        call_object_setFlag1_sub_80FDEFC(OBJECT_FLAGS_UNK_4, obj);
    }

    update_panel_cache(obj);
}

/* battleObject_syncPanelCacheTick_80FDEFC(r5 = object), no results */
Next battleObject_syncPanelCacheTick_80FDEFC(void) {
    sync_object_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearObjectAndAiFlags_80FDF38 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);

/* Object flag bit cleared in the battle object's flag word */
#define CLEARED_OBJECT_FLAG 0x4
/* Bit cleared by ClearAIDataUnk0x48Flag in the object's AI data */
#define CLEARED_AI_DATA_FLAG 0x20

typedef struct {
    u32 ai_flags;
    AIData *ai_data;
} ClearObjectAndAiFlagsResult;

/* Clear one object flag and one AI data flag on the battle object.
 * Returns both updated flag words and the object's AI data. */
static ClearObjectAndAiFlagsResult clear_object_and_ai_flags(BattleObject *object) {
    clear_object_flags(CLEARED_OBJECT_FLAG, object);
    ClearAIFlagResult ai_result = clear_ai_data_flags_ClearAIDataUnk0x48Flag(CLEARED_AI_DATA_FLAG, object);

    return (ClearObjectAndAiFlagsResult){ai_result.flags, ai_result.ai_data};
}

/* battleObject_clearObjectAndAiFlags_80FDF38(r5 = battle object) */
Next battleObject_clearObjectAndAiFlags_80FDF38(void) {
    ClearObjectAndAiFlagsResult result = clear_object_and_ai_flags(G(BattleObject, R5));
    R1 = result.ai_flags;
    R3 = (u32)(uintptr_t)result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiDiveMan_getTierByteZero_80FDF4C ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The ROM table dword_80FDF5C has one byte for each enemy AI difficulty tier, lowest first:
 * 0, 0, 0, 0. An AI version above the last tier reads the bytes after it. */

/* aiDiveMan_getTierByteZero_80FDF4C: looks up the byte for the enemy AI difficulty tier of the given
 * battle object in the all-zero tier table. */
u32 forward_to_sub_800FE28(BattleObject *tier_source) {
    return read_ai_tier_byte(dword_80FDF5C, tier_source);
}

/* aiDiveMan_getTierByteZero_80FDF4C(r5 = battle object) -> r0 = tier byte */
Next aiDiveMan_getTierByteZero_80FDF4C(void) {
    R0 = forward_to_sub_800FE28(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_ai_getFlagAdjustedTierValue_80FDF60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FDF60(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80FDF60(BattleObject *object) {
    return object_read_flags(object);
}

/* Flag bits tested on the object's collision flags. */
#define OBJECT_FLAG_MASK_sub_80FDF60 0xA000u
/* Added to the difficulty tier value when a tested flag bit is set. */
#define FLAGGED_TIER_BONUS_sub_80FDF60 0x3Cu

/* Looks up the AI difficulty tier value for the object in the table at
 * A_off_80FDF80, adding FLAGGED_TIER_BONUS_sub_80FDF60 when the object's flags include
 * OBJECT_FLAG_MASK_sub_80FDF60. The object is also handed back through
 * object_out for the caller to keep. */
u32 flag_adjusted_tier_value(BattleObject *object, u32 *object_out) {
    u32 value = call_sub_800FE28_sub_80FDF60(off_80FDF80, object);
    u32 flags = call_object_getFlag_sub_80FDF60(object);
    if ((flags & OBJECT_FLAG_MASK_sub_80FDF60) != 0) {
        value += FLAGGED_TIER_BONUS_sub_80FDF60;
    }
    *object_out = (uintptr_t)object;
    return value;
}

/* battle_ai_getFlagAdjustedTierValue_80FDF60(r5 = object) -> r0 */
Next battle_ai_getFlagAdjustedTierValue_80FDF60(void) {
    u32 object;
    R0 = flag_adjusted_tier_value(G(BattleObject, R5), &object);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiDiveMan_getTierByteAll2_80FDF84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FDF84(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* ai_getTableByteByDifficultyTier_800FE28(r0 = &dword_80FDF94, r5 = r5) -> r0.
 * R5 passes through unchanged; the result is ai_getTableByteByDifficultyTier_800FE28's r0. */
u32 call_sub_800FE28_with_const_ptr(BattleObject *r5) {
    return call_sub_800FE28_sub_80FDF84(G(u8, A_dword_80FDF94), r5);
}

/* aiDiveMan_getTierByteAll2_80FDF84: tail-calls ai_getTableByteByDifficultyTier_800FE28 with the address of the constant 0x02020202.
 * Returns ai_getTableByteByDifficultyTier_800FE28's r0; the original's pop {pc} returns straight to the caller. */
Next aiDiveMan_getTierByteAll2_80FDF84(void) {
    R0 = call_sub_800FE28_with_const_ptr(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiDiveMan_getTierByte42To24_80FDF98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FDF98(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Calls ai_getTableByteByDifficultyTier_800FE28 with the address of the word 0x181E242A (dword_80FDFA8) as its
 * first argument, passing the caller's r5 through unchanged. Returns ai_getTableByteByDifficultyTier_800FE28's r0. */
u32 call_800FE28_with_table_word(BattleObject *arg_r5) {
    return call_sub_800FE28_sub_80FDF98(G(u8, A_dword_80FDFA8), arg_r5);
}

/* aiDiveMan_getTierByte42To24_80FDF98(r5) -> r0: thin adapter for the typed function above. */
Next aiDiveMan_getTierByte42To24_80FDF98(void) {
    R0 = call_800FE28_with_table_word(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_selectTierOffsetByObjectFlags_80FDFAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FDFAC(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80FDFAC(BattleObject *object) {
    return object_read_flags(object);
}

/* Object flag bits that earn a bonus on the difficulty tier value, and the bonus itself. */
enum { TIER_BONUS_OBJECT_FLAGS = 0xA000, FLAGGED_TIER_BONUS = 0x3C };

/* Difficulty tier value for the object (table at A_dword_80FDFCC), plus a bonus
 * when the object's flags have any of the bonus bits set. Also hands the object
 * back through object_out for the caller to keep using. */
u32 select_tier_value(BattleObject *object, u32 *object_out) {
    u32 value = call_sub_800FE28_sub_80FDFAC(dword_80FDFCC, object);
    u32 flags = call_object_getFlag_sub_80FDFAC(object);

    if ((flags & TIER_BONUS_OBJECT_FLAGS) != 0) {
        value += FLAGGED_TIER_BONUS;
    }
    *object_out = (uintptr_t)object;
    return value;
}

/* ai_selectTierOffsetByObjectFlags_80FDFAC(r5 = object) -> r0 */
Next ai_selectTierOffsetByObjectFlags_80FDFAC(void) {
    u32 object;
    R0 = select_tier_value(G(BattleObject, R5), &object);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiDiveMan_getTierByte20_80FDFD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FDFD0(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* aiDiveMan_getTierByte20_80FDFD0: look up the difficulty tier byte for the given tier index,
 * passing ai_getTableByteByDifficultyTier_800FE28 the address of the constant table at dword_80FDFE0
 * (0x14141414). Returns the byte the callee produced. */
u32 run_with_config_table(BattleObject *tier_index) {
    return call_sub_800FE28_sub_80FDFD0(dword_80FDFE0, tier_index);
}

Next aiDiveMan_getTierByte20_80FDFD0(void) {
    R0 = run_with_config_table(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setAIAttackDamage_80FDFE4 ── */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* Store the damage of DiveMan's attack INDEX in the attack variables: the low half from the damage table, the high half
 * from the extra damage table, both by the AI's version. */
void store_ai_damage(u32 index, BattleObject *object) {
    u32 damage = lookup_versioned_table_entry(dive_man_damage[index], object).table_entry;
    u32 extra_damage = lookup_versioned_table_entry(dive_man_extra_damage[index], object).table_entry;
    AIAttackVars *attack = (AIAttackVars *)object->AIDataPtr->AttackVars;
    attack->DamageAndExtraDamage = (extra_damage << 16) | damage;
}

/* battle_setAIAttackDamage_80FDFE4(r0 = attack index, r5 = battle object) */
Next battle_setAIAttackDamage_80FDFE4(void) {
    store_ai_damage(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_lookupPackedTableEntryPair_80FE05C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_sub_80FE05C(u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

/* Each versioned table entry is 8 bytes (the original scales the index by 8). */
#define AI_ENTRY_SIZE 8

/* Looks up the entry for `index` in two parallel tables and packs the results:
 * the first table's full word goes in the low half, the second table's
 * low halfword goes in the high half. */
u32 ai_lookup_packed(u32 index, BattleObject *mode) {
    u32 first = call_battle_aiGetVersionedTableEntry_800FE12_sub_80FE05C(A_byte_80FE090 + index * AI_ENTRY_SIZE, mode);
    u32 second = call_battle_aiGetVersionedTableEntry_800FE12_sub_80FE05C(A_byte_80FE0B4 + index * AI_ENTRY_SIZE, mode);
    return (second << 16) | first;
}

/* ai_lookupPackedTableEntryPair_80FE05C(r0 = index, r5 = mode) -> r0. r4 is saved and restored by the
 * original, so it is left untouched here. */
Next ai_lookupPackedTableEntryPair_80FE05C(void) {
    R0 = ai_lookup_packed(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiDispatchAttackPhase_80FE0D4 ── */
void glide_windup_step(BattleObject *battle_obj, AIAttackVars *attack_vars);
void glide_to_chosen_panel(BattleObject *object, AIAttackVars *attack);
void step_battle_object_motion(BattleObject *object, AIAttackVars *attack);
ExitAttackResult tick_attack_timer_battle_aiTickAttackTimer_80FE1FE(BattleObject *object, AIAttackVars *attackVars,
                                                                    ExitAttackResult notExited);

/* Selectors of off_80FE0E8 (a byte offset; the ROM words, in order: aiAttack_windupStepTick_80FE0F8,
 * aiAttack_glideToChosenPanel_80FE130, battle_aiAttack_stepGlide_80FE1B4, battle_aiTickAttackTimer_80FE1FE) */
enum { GLIDE_ATTACK_WINDUP = 0x0, GLIDE_ATTACK_START = 0x4, GLIDE_ATTACK_MOVE = 0x8, GLIDE_ATTACK_REST = 0xC };

/* One frame of an attack in which the object glides to another panel. */
static void run_glide_attack(BattleObject *object, AIAttackVars *attack) {
    switch (attack->AttackStep) {
    case GLIDE_ATTACK_WINDUP:
        glide_windup_step(object, attack);
        break;
    case GLIDE_ATTACK_START:
        glide_to_chosen_panel(object, attack);
        break;
    case GLIDE_ATTACK_MOVE:
        step_battle_object_motion(object, attack);
        break;
    case GLIDE_ATTACK_REST:
        tick_attack_timer_battle_aiTickAttackTimer_80FE1FE(object, attack, (ExitAttackResult){0});
        break;
    }
}

Next battle_aiDispatchAttackPhase_80FE0D4(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    run_glide_attack(G(BattleObject, object), G(AIAttackVars, saved_r7));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupStepTick_80FE0F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
typedef struct {
    u32 flags;
    u32 ai_data_ptr;
} call_GetAIDataUnk0x48Flag_result_sub_80FE0F8;
/* generated wrapper: GetAIDataUnk0x48Flag calls its typed function read_ai_data_flags_GetAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline call_GetAIDataUnk0x48Flag_result_sub_80FE0F8 call_GetAIDataUnk0x48Flag_sub_80FE0F8(
    BattleObject *battle_object) {
    struct AIDataFlagsResult_GetAIDataUnk0x48Flag result = read_ai_data_flags_GetAIDataUnk0x48Flag(battle_object);
    return (call_GetAIDataUnk0x48Flag_result_sub_80FE0F8){result.flags, (u32)(uintptr_t)result.ai_data};
}

AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object);
typedef struct {
    u32 updated_flags;
    u32 ai_data_ptr;
} call_SetAIDataUnk0x48Flag_result;
/* generated wrapper: SetAIDataUnk0x48Flag calls its typed function set_ai_data_flag_bits directly (C values, no guest registers) */
static inline call_SetAIDataUnk0x48Flag_result call_SetAIDataUnk0x48Flag(u32 flag_bits, BattleObject *battle_object) {
    AIDataFlagsResult result = set_ai_data_flag_bits(flag_bits, battle_object);
    return (call_SetAIDataUnk0x48Flag_result){result.flags, (u32)(uintptr_t)result.ai_data};
}

/* aiAttack_windupStepTick_80FE0F8: AI attack step. Chooses the attack element once, sets the
 * AI flag and the animation/step timer on the first pass, then counts the
 * timer down. When the timer runs out, it sets the attack step.
 *
 * The skip path (element already set, timer still running) hands back the
 * two incoming flag and AI data values unchanged, so they are passed in and
 * returned on that path. */

#define AI_DATA_UNK48_FLAG   0x20u /* bit tested and set in the AI data flags */
#define AI_WINDUP_STEP_TIMER 0xE   /* step timer value when the windup starts */

/* Sets the attack step for the attack, as the timer-expired path does.
 * The original stored 16 bits over AttackStep and the byte after it
 * (StepInitialized), so both bytes are written here, low byte first. */
static void set_attack_step(AIAttackVars *attack_vars) {
    attack_vars->AttackStep = AI_ATTACK_STEP_START & 0xFF;
    attack_vars->StepInitialized = AI_ATTACK_STEP_START >> 8;
}

void glide_windup_step(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        /* First pass: pick the attack element. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;

        call_GetAIDataUnk0x48Flag_result_sub_80FE0F8 got = call_GetAIDataUnk0x48Flag_sub_80FE0F8(battle_obj);
        if (got.flags & AI_DATA_UNK48_FLAG) {
            /* Flag already set: skip straight to the attack step. */
            set_attack_step(attack_vars);
            return;
        }

        /* Flag clear: set it, start the attack animation and the step timer. */
        call_SetAIDataUnk0x48Flag(AI_DATA_UNK48_FLAG, battle_obj);
        battle_obj->CurAnim = CUR_ANIM_READY;
        attack_vars->StepTimer = AI_WINDUP_STEP_TIMER;
        return;
    }

    /* Element already chosen: count the step timer down. */
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    /* Timer expired: set the attack step. */
    set_attack_step(attack_vars);
}

Next aiAttack_windupStepTick_80FE0F8(void) {
    glide_windup_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_glideToChosenPanel_80FE130 ── */
AiPanelPosition choose_ai_target_panel_with(u32 argument, u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                            BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
void panel_to_pixel_offset(u32 panel_x, u32 panel_y, u32 multiplier, BattleObject *obj, u32 *x_offset, u32 *y_offset,
                           u32 *scaled_offset, u32 *panel_scale);
void step_battle_object_motion(BattleObject *object, AIAttackVars *ai_vars);

/* Start gliding to the panel that the attack's panel chooser picks, at the speed of the attack's variant; without one, go to
 * the step that ends the glide. */
void glide_to_chosen_panel(BattleObject *object, AIAttackVars *attack) {
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    if (object_can_move(object)) {
        const Rec_byte_80FE190 *panelFlags = &byte_80FE190[object->Alliance];
        AiPanelPosition panel = choose_ai_target_panel_with(attack->ScratchVarWord, (uintptr_t)attack->TargetObjectPtr,
                                                            attack->PanelChooseCallback, panelFlags->unk_00,
                                                            panelFlags->unk_04, object, attack);
        if (panel.x != 0) {
            u32 xVelocity, yVelocity, glideFrames, panelScale;
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            panel_to_pixel_offset(object->FuturePanelX, object->FuturePanelY, byte_80FE1A4[attack->AttackVariant],
                                  object, &xVelocity, &yVelocity, &glideFrames, &panelScale);
            object->XVelocity = xVelocity;
            object->YVelocity = yVelocity;
            attack->StepTimer = glideFrames;
            step_battle_object_motion(object, attack);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
            return;
        }
    }
    attack->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
}

Next aiAttack_glideToChosenPanel_80FE130(void) {
    glide_to_chosen_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttack_stepGlide_80FE1B4 ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_collision_panels_to_current(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { GLIDE_RESERVED_PANEL_FLAG = 0x40, STEP_AFTER_GLIDE = 0x0C };

/* One frame of a glide: go on by the speed, and land on the reserved panel when the step timer runs out. */
void step_battle_object_motion(BattleObject *object, AIAttackVars *attack) {
    object->XCoord += object->XVelocity;
    object->YCoord += object->YVelocity;
    update_object_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);

    s32 framesLeft = attack->StepTimer - 1;
    attack->StepTimer = framesLeft;
    if (framesLeft >= 0) {
        return;
    }
    object->PanelX = object->FuturePanelX;
    object->PanelY = object->FuturePanelY;
    remove_panel_reserve(object->PanelX, object->PanelY, (uintptr_t)object);
    set_coordinates_from_panels(object);
    set_collision_panels_to_current(object);
    clear_object_flags(GLIDE_RESERVED_PANEL_FLAG, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    attack->StepAndInitFlag = STEP_AFTER_GLIDE;
}

Next battle_aiAttack_stepGlide_80FE1B4(void) {
    step_battle_object_motion(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiTickAttackTimer_80FE1FE ── */
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* StepInitialized value while the attack's step timer is running */

/* Start the attack's step timer on first entry. Once it is running, count it
 * down, and when it reaches zero, exit the attack state.
 * Returns the exit routine's result if the attack was exited, else the
 * passed-in "nothing changed" result. */
ExitAttackResult tick_attack_timer_battle_aiTickAttackTimer_80FE1FE(BattleObject *object, AIAttackVars *attackVars,
                                                                    ExitAttackResult notExited) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackDuration;
        return notExited;
    }

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return notExited;
    }

    return exit_attack_state_object_exitAttackState_801171C(object);
}

/* Adapter: the attack vars are passed in the last argument register */
Next battle_aiTickAttackTimer_80FE1FE(void) {
    ExitAttackResult untouched = {.ai_or_collision_data = R1, .keep_mask = 0xFFFFFFFF};
    ExitAttackResult result =
        tick_attack_timer_battle_aiTickAttackTimer_80FE1FE(G(BattleObject, R5), G(AIAttackVars, R7), untouched);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackPhaseDispatch_80FE21E ── */
AiAttackStepResult_sub_80FE240 ai_attack_step_sub_80FE240(AIAttackVars *attackVars, BattleObject *battleObj,
                                                          u32 carriedValue, u32 soundParam, u32 carriedAiDataAddress);
void attack_windup_tick_battle_aiAttackWindupTick_80FE284(BattleObject *battle_object, AIAttackVars *attack_vars);
void step_attack_spawn_next(BattleObject *attacker, AIAttackVars *attack);
void ai_attack_countdown_tick(BattleObject *object, AIAttackVars *attack);

/* AI attack phase values: byte offsets into the handler jump table. */
enum {
    ATTACK_PHASE_START_TIMER = 0,
    ATTACK_PHASE_WINDUP = 4,
    ATTACK_PHASE_SPAWN_NEXT = 8,
    ATTACK_PHASE_COUNTDOWN = 12
};

/* Run the handler of the current AI attack phase.
 * The phase byte in the attack vars is the offset into the handler table.
 * The handler's table entry is left as the carried value unless the handler replaces it. */
static void ai_attack_dispatch_sub_80FE21E(AIAttackVars *attackVars, BattleObject *battleObj, u32 *carriedValue,
                                           u32 soundParam, u32 *aiDataAddress, u32 countdownCarriedValue) {
    u32 phase = attackVars->AttackStep;

    /* Attack phase handler table; written first because a handler may overwrite it */
    *carriedValue = off_80FE230[phase / sizeof(*off_80FE230)];

    switch (phase) {
    case ATTACK_PHASE_START_TIMER: {
        AiAttackStepResult_sub_80FE240 step =
            ai_attack_step_sub_80FE240(attackVars, battleObj, *carriedValue, soundParam, *aiDataAddress);
        *carriedValue = step.value;
        *aiDataAddress = step.aiDataAddress;
        break;
    }
    case ATTACK_PHASE_WINDUP:
        attack_windup_tick_battle_aiAttackWindupTick_80FE284(battleObj, attackVars);
        break;
    case ATTACK_PHASE_SPAWN_NEXT:
        step_attack_spawn_next(battleObj, attackVars);
        break;
    case ATTACK_PHASE_COUNTDOWN:
        ai_attack_countdown_tick(battleObj, attackVars);
        break;
    default: /* outside the handler table */
        break;
    }
}

Next battle_aiAttackPhaseDispatch_80FE21E(void) {
    u32 savedR4 = R4, saved_r6 = R6;
    u32 attackVarsAddress = R7;
    ai_attack_dispatch_sub_80FE21E(G(AIAttackVars, R7), G(BattleObject, R5), &R1, R2, &R3, R6);
    R7 = attackVarsAddress;
    R4 = savedR4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startAndTickTimer_80FE240 ── */
/* aiAttack_startAndTickTimer_80FE240: per-frame attack-step logic for the AI.
 *  - If the attack has already started (StepInitialized set), count the step timer
 *    down. When it runs out, mark AttackStep.
 *  - Otherwise start the attack: reset the target panel, then check the unk48 ready
 *    bit. If it is clear, mark AttackStep and stop. If it is set, clear it, play the
 *    start animation and sound, and arm the step timer. */

enum {
    AI_UNK48_FLAG_MASK = 0x20,   /* ready bit in the AI flags word */
    AI_ATTACK_ELEMENT_START = 4, /* value stored for StepInitialized and AttackStep */
    AI_START_ANIM = 7,           /* CurAnim set when the attack starts */
    AI_START_SOUND = 0xE1,       /* sound effect played when the attack starts */
    AI_STEP_TIMER_START = 0x13   /* frames until the attack step expires */
};

struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* What one attack step hands back to its caller. */

/* Marks the hit. The original does this with one halfword store at offset 0, which
 * covers AttackStep and the byte after it, so StepInitialized is cleared as well. */
static void mark_attack_step(AIAttackVars *attackVars) {
    attackVars->AttackStep = AI_ATTACK_ELEMENT_START;
    attackVars->StepInitialized = 0;
}

AiAttackStepResult_sub_80FE240 ai_attack_step_sub_80FE240(AIAttackVars *attackVars, BattleObject *battleObj,
                                                          u32 carriedValue, u32 soundParam, u32 carriedAiDataAddress) {
    AiAttackStepResult_sub_80FE240 result = {carriedValue, carriedAiDataAddress};

    if (attackVars->StepInitialized != 0) {
        /* Attack already running: count the step timer down. */
        s32 timeLeft = attackVars->StepTimer - 1;
        attackVars->StepTimer = timeLeft;
        if (timeLeft <= 0) {
            mark_attack_step(attackVars);
        }
        return result;
    }

    /* Attack not started yet: reset the target panel and mark the attack as started. */
    attackVars->StepInitialized = AI_STEP_INITIALIZED;
    attackVars->TargetPanelX = 0;
    attackVars->TargetPanelY = 0;

    struct AIDataFlagsResult_GetAIDataUnk0x48Flag ai = read_ai_data_flags_GetAIDataUnk0x48Flag(battleObj);
    if ((ai.flags & AI_UNK48_FLAG_MASK) == 0) {
        /* Ready bit not set: nothing to start. */
        mark_attack_step(attackVars);
        result.value = AI_UNK48_FLAG_MASK;
        result.aiDataAddress = (uintptr_t)ai.ai_data;
        return result;
    }

    /* Ready bit set: consume it and start the attack. */
    ClearAIFlagResult cleared = clear_ai_data_flags_ClearAIDataUnk0x48Flag(AI_UNK48_FLAG_MASK, battleObj);
    battleObj->CurAnim = AI_START_ANIM;
    play_sound_effect(AI_START_SOUND, soundParam);
    attackVars->StepTimer = AI_STEP_TIMER_START;
    result.value = cleared.flags;
    result.aiDataAddress = (uintptr_t)cleared.ai_data;
    return result;
}

Next aiAttack_startAndTickTimer_80FE240(void) {
    AiAttackStepResult_sub_80FE240 result =
        ai_attack_step_sub_80FE240(G(AIAttackVars, R7), G(BattleObject, R5), R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackWindupTick_80FE284 ── */
/* Frames the attack winds up before it fires. */
/* Value of StepInitialized while the attack is armed. */
/* Value of AttackStep when the attack fires. */
enum {
    ATTACK_WINDUP_FRAMES_battle_aiAttackWindupTick_80FE284 = 30,
    ATTACK_STEP_FIRE = 8,
};

/* Attack windup tick. While the step-initialized flag is unset, arm the attack:
 * element 4, animation 0, and a 30-frame step timer. Otherwise count the
 * timer down, and when it reaches zero or below, set the attack step to 8. */
void attack_windup_tick_battle_aiAttackWindupTick_80FE284(BattleObject *battle_object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED; /* element: attack armed */
        battle_object->CurAnim = 0;
        attack_vars->StepTimer = ATTACK_WINDUP_FRAMES_battle_aiAttackWindupTick_80FE284;
    } else {
        s32 timer = attack_vars->StepTimer - 1;
        attack_vars->StepTimer = timer;
        if (timer <= 0) {
            attack_vars->AttackStep = ATTACK_STEP_FIRE; /* element: attack hit */
            /* The original stores AttackStep as a halfword, so the byte after it
             * (StepInitialized) is written with 0 as well. */
            attack_vars->StepInitialized = 0;
        }
    }
}

/* battle_aiAttackWindupTick_80FE284(r5 = battle object, r7 = attack vars) */
Next battle_aiAttackWindupTick_80FE284(void) {
    attack_windup_tick_battle_aiAttackWindupTick_80FE284(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_stepAttackSpawnNext ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
PickedPanelWithValue pick_panel_at_or_near_target(ListedPanel last, BattleObject *target, BattleObject *object);

struct SpawnConfigResult configure_spawned_object(u32 future_x, u32 future_y, u32 element, u32 spawn_z,
                                                  u32 spawn_params, BattleObject *source_obj, u32 damage_disabler);

enum {
    SPAWN_NEXT_COUNTER_FRAMES = 18,
    SPAWN_NEXT_STEP_FRAMES = 26,
    SPAWN_NEXT_FRAMES_REMAINING = 16,
    SPAWN_NEXT_SOUND_EFFECT = 0xAE
};

/* Choose a passable panel at or next to the target and launch a strike there. */
static void launch_next_strike(BattleObject *attacker, AIAttackVars *attack) {
    ListedPanel last = {attack->TargetPanelX, attack->TargetPanelY};
    PickedPanelWithValue panel = pick_panel_at_or_near_target(last, attack->TargetObjectPtr, attacker);
    attack->TargetPanelX = panel.column;
    attack->TargetPanelY = panel.row;
    configure_spawned_object(panel.column, panel.row, attack->HitElementFlags, panel.last_value, attack->AttackVariant,
                             attacker, attack->DamageAndExtraDamage);
    play_sound_effect(SPAWN_NEXT_SOUND_EFFECT, 0);
}

/* Attack step that launches AttackBoost2 strikes, one after the other, each with its own wind-up. */
void step_attack_spawn_next(BattleObject *attacker, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        /* Start the wind-up and open the counter window. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        attacker->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;
        attacker->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
        set_counter_time(SPAWN_NEXT_COUNTER_FRAMES, attacker, 0);
        attack->StepTimer = SPAWN_NEXT_STEP_FRAMES;
        return;
    }

    s32 timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer == SPAWN_NEXT_FRAMES_REMAINING) {
        launch_next_strike(attacker, attack);
    } else if (timer <= 0) {
        if (--attack->AttackBoost2 != 0) {
            /* Restart the wind-up for the next strike. */
            attack->StepInitialized = 0;
        } else {
            attack->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        }
    }
}

/* ai_stepAttackSpawnNext(r5 = battle object, r7 = attack vars) */
Next ai_stepAttackSpawnNext(void) {
    step_attack_spawn_next(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackCountdownTick_80FE30C ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
/* Last step of an attack: the object keeps its animation and waits for the duration of the attack. Then it leaves the attack state, idle. */
void ai_attack_countdown_tick(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        attack->StepTimer = attack->AttackDuration;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        object->CurAnim = 0;
        exit_attack_state_object_exitAttackState(object);
    }
}

/* battle_aiAttackCountdownTick_80FE30C(r5 = battle object, r7 = attack vars) */
Next battle_aiAttackCountdownTick_80FE30C(void) {
    ai_attack_countdown_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_runHitElementStep_80FE330 ── */
/* Byte offsets into the attack step table, as stored in AttackStep. */
enum { STEP_WOOD_WINDUP = 0, STEP_CHARGE_SHAKE = 4, STEP_DIVEMAN_WAVE = 8, STEP_STATE_TIMER = 0xC };

/* The ROM table of attack step code addresses, layout as this function uses it. */
typedef struct {
    u32 woodWindup;
    u32 chargeShake;
    u32 diveManWave;
    u32 stateTimer;
} ElementStepTable;

ElementWoodWindupResult element_wood_windup_step(BattleObject *object, AIAttackVars *attack, u32 sound_param,
                                                 u32 previous_ai_flags, u32 previous_ai_data_address);
u32 ai_charge_shake_update(BattleObject *battle_obj, AIAttackVars *vars, u32 leftover_value);
void dive_man_wave_attack_step(BattleObject *diveMan, AIAttackVars *attack, u32 *sharedValue, u32 *collisionAddress);
ExitAttackResult step_attack_timer_ai_attackStateStepTimer(BattleObject *object, AIAttackVars *attackVars);

/* Run the attack step selected by AttackStep. Each step starts with its
 * own code address as the shared value, which it may replace. */
static void run_hit_element_step(const ElementStepTable *steps, BattleObject *object, AIAttackVars *attackVars,
                                 u32 soundParam, u32 *sharedValue, u32 *collisionAddress,
                                 ExitAttackResult *timerResult) {
    switch (attackVars->AttackStep) {
    case STEP_WOOD_WINDUP: {
        *sharedValue = steps->woodWindup;
        ElementWoodWindupResult windup =
            element_wood_windup_step(object, attackVars, soundParam, *sharedValue, *collisionAddress);
        *sharedValue = windup.ai_flags;
        *collisionAddress = windup.ai_data_address;
        break;
    }
    case STEP_CHARGE_SHAKE:
        *sharedValue = steps->chargeShake;
        *sharedValue = ai_charge_shake_update(object, attackVars, *sharedValue);
        break;

    case STEP_DIVEMAN_WAVE:
        *sharedValue = steps->diveManWave;
        dive_man_wave_attack_step(object, attackVars, sharedValue, collisionAddress);
        break;

    case STEP_STATE_TIMER:
        *timerResult = step_attack_timer_ai_attackStateStepTimer(object, attackVars);
        *sharedValue = steps->stateTimer & timerResult->goes_on;
        *collisionAddress = (*collisionAddress & timerResult->keep_mask) | timerResult->ai_data;
        break;

    default:
        /* Past the end of the attack step table. */
        break;
    }
}

Next aiAttack_runHitElementStep_80FE330(void) {
    u32 object = R5;
    u32 attackVars = R7;
    ExitAttackResult timerResult = {0};
    run_hit_element_step(G(ElementStepTable, A_off_80FE344), G(BattleObject, R5), G(AIAttackVars, R7), R2, &R1, &R3,
                         &timerResult);
    R1 |= timerResult.ai_or_collision_data;
    R5 = object;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── ai_elementWoodWindupStep ── */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    WOOD_ELEMENT_ai_elementWoodWindupStep = 4,
    WINDUP_FLAG = 0x20,
    WINDUP_ANIM_ai_elementWoodWindupStep = 7,
    WINDUP_SOUND_ai_elementWoodWindupStep = 0xE1,
    WINDUP_FRAMES_ai_elementWoodWindupStep = 0x22
};

/* The AI flags value and AI data address this step leaves for its caller. */

ElementWoodWindupResult element_wood_windup_step(BattleObject *object, AIAttackVars *attack, u32 sound_param,
                                                 u32 previous_ai_flags, u32 previous_ai_data_address) {
    ElementWoodWindupResult result = {previous_ai_flags, previous_ai_data_address};

    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;

        /* Play the windup once if the AI requested it. */
        struct AIDataFlagsResult_GetAIDataUnk0x48Flag current = read_ai_data_flags_GetAIDataUnk0x48Flag(object);
        result.ai_data_address = (uintptr_t)current.ai_data;
        if (current.flags & WINDUP_FLAG) {
            ClearAIFlagResult cleared = clear_ai_data_flags_ClearAIDataUnk0x48Flag(WINDUP_FLAG, object);
            result.ai_flags = cleared.flags;
            result.ai_data_address = (uintptr_t)cleared.ai_data;
            object->CurAnim = WINDUP_ANIM_ai_elementWoodWindupStep;
            play_sound_effect(WINDUP_SOUND_ai_elementWoodWindupStep, sound_param);
            attack->StepTimer = WINDUP_FRAMES_ai_elementWoodWindupStep;
            return result;
        }

        result.ai_flags = WINDUP_FLAG;
    } else {
        s32 remaining = attack->StepTimer - 1;
        attack->StepTimer = remaining;
        if (remaining > 0) {
            return result;
        }
    }

    /* Apply the Wood attack step when the windup finishes or is skipped. */
    attack->StepAndInitFlag = WOOD_ELEMENT_ai_elementWoodWindupStep;
    return result;
}

Next ai_elementWoodWindupStep(void) {
    ElementWoodWindupResult result = element_wood_windup_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, R1, R3);
    RETURN_TO_CALLER();
}

/* ── ai_chargeShakeUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

u32 highlight_target_columns(BattleObject *object);

enum {
    SHAKE_CYCLE_FRAMES = 0xA /* length of one camera shake before it is restarted */
};

/* ai_chargeShakeUpdate (0x080fe394): drives one frame of the charge/shake attack animation.
 * Initializes the animation on first call, then each frame ticks the camera shake countdown,
 * periodically highlights the target columns, and advances to the next phase when the
 * duration expires.
 * Returns the value left behind by the last call made, or leftover_value if none was made. */
u32 ai_charge_shake_update(BattleObject *battle_obj, AIAttackVars *vars, u32 leftover_value) {
    if (vars->StepInitialized == 0) {
        /* First entry: initialize the attack animation state. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_obj->CurAnim = CUR_ANIM_DESPAWN;
        vars->StepTimer = vars->AttackBoost2;
        vars->TimerOrCycles = 0;
        call_camera_initShakeEffect_80302a8(0, SHAKE_CYCLE_FRAMES);
        vars->ChargeCycles = SHAKE_CYCLE_FRAMES;
        return SHAKE_CYCLE_FRAMES; /* shake duration passed to the camera */
    }

    /* Decrement shake cycle counter; restart shake effect when expired. */
    u32 shake = vars->ChargeCycles - 1;
    vars->ChargeCycles = shake;
    if ((s32)shake <= 0) {
        call_camera_initShakeEffect_80302a8(0, SHAKE_CYCLE_FRAMES);
        leftover_value = SHAKE_CYCLE_FRAMES; /* shake duration passed to the camera */
        vars->ChargeCycles = SHAKE_CYCLE_FRAMES;
    }

    /* Increment step counter; highlight target columns unless bit 2 of the value is set. */
    u32 step = vars->TimerOrCycles + 1;
    vars->TimerOrCycles = step;
    if (((step >> 2) & 1) == 0) {
        leftover_value = highlight_target_columns(battle_obj);
    }

    /* Countdown animation duration; advance to next phase when finished. */
    u32 ticks = vars->StepTimer - 1;
    vars->StepTimer = ticks;
    if ((s32)ticks <= 0) {
        *(u16 *)&vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP; /* halfword store: also clears StepInitialized */
    }

    return leftover_value;
}

Next ai_chargeShakeUpdate(void) {
    u32 object = R5;
    ai_charge_shake_update(G(BattleObject, object), G(AIAttackVars, R7), R1);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_diveManWaveAttackStep ── */
DiveManWaveResult spawn_dive_man_waves(BattleObject *object, AIAttackVars *attackVars);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);

enum {
    COUNTER_TIME_FRAMES_ai_diveManWaveAttackStep = 18, /* DiveMan's counter window */
    WAVE_ATTACK_FRAMES = 29,                           /* length of the step after the wave spawns */
    SHAKE_AT_FRAMES_LEFT = 10,                         /* timer value at which the camera shakes */
    SHAKE_MAGNITUDE = 2,
    SHAKE_DURATION_FRAMES = 30
};

/* sharedValue and collisionAddress are scratch outputs that the step leaves to its caller;
 * each keeps its value on the paths that do not produce one. */
void dive_man_wave_attack_step(BattleObject *diveMan, AIAttackVars *attack, u32 *sharedValue, u32 *collisionAddress) {
    if (attack->StepInitialized == 0) {
        /* Start the wave and open DiveMan's counter window. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        DiveManWaveResult wave = spawn_dive_man_waves(diveMan, attack);
        *sharedValue = wave.lastRow;
        if (wave.waveCount != 0) {
            diveMan->CurAnim = CUR_ANIM_ATTACK_START;
            /* The collision address is read here, after the spawn has run. */
            CounterResult counter =
                set_counter_time(COUNTER_TIME_FRAMES_ai_diveManWaveAttackStep, diveMan, *collisionAddress);
            *sharedValue = counter.actor_type_or_mask;
            *collisionAddress = counter.collision_address;
            attack->StepTimer = WAVE_ATTACK_FRAMES;
            return;
        }
    } else {
        s32 framesLeft = attack->StepTimer - 1;
        attack->StepTimer = framesLeft;

        if (framesLeft == SHAKE_AT_FRAMES_LEFT) {
            camera_initShakeEffect(SHAKE_MAGNITUDE, SHAKE_DURATION_FRAMES);
            *sharedValue = SHAKE_DURATION_FRAMES;
        }
        if (framesLeft > 0) {
            return;
        }
    }

    /* Advance the attack when the wave fails to spawn or the timer expires. */
    attack->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
}

Next ai_diveManWaveAttackStep(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    dive_man_wave_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_attackStateStepTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

ExitAttackResult step_attack_timer_ai_attackStateStepTimer(BattleObject *object, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* Initialize the timer on the first frame. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        u16 duration = attackVars->AttackDuration;
        attackVars->StepTimer = duration;
        return ATTACK_GOES_ON;
    }

    /* Check expiration before truncating the countdown to 16 bits. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return ATTACK_GOES_ON;
    }

    object->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(object);
}

Next ai_attackStateStepTimer(void) {
    ExitAttackResult result = step_attack_timer_ai_attackStateStepTimer(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttackDispatchHandler_80FE452 ── */
StageWoodAttackHitResult stage_wood_attack_hit(BattleObject *object, AIAttackVars *attack, u32 sound_param,
                                               u32 ai_flags, u32 ai_data_address);
ExitAttackResult tick_attack_timer_aiAttackState_tickTimer_sub_80FE4AC(BattleObject *object, AIAttackVars *attackVars,
                                                                       ExitAttackResult unchanged);

#define WORD_ALL_ONES_aiAttackDispatchHandler_80FE452 0xFFFFFFFF /* a word with every bit set */

/* Byte offsets into the two-entry handler table, as held in the attack step. */
enum { HANDLER_STAGE_WOOD_HIT = 0, HANDLER_TICK_TIMER = 4 };

/* The value the dispatch hands back: a new value, merged with whichever bits
 * of the value left by the handler are kept. */

/* Runs the handler selected by the attack's attack step: stage the wood hit, or
 * tick the attack timer. */
static void dispatch_attack_hit(BattleObject *object, AIAttackVars *attack, u32 soundArg, u32 ai_data_address) {
    switch (attack->AttackStep) {
    case HANDLER_STAGE_WOOD_HIT:
        /* The stage handler receives its own code address (its table entry) as the previous value. */
        stage_wood_attack_hit(object, attack, soundArg, off_80FE464[HANDLER_STAGE_WOOD_HIT / sizeof(*off_80FE464)],
                              ai_data_address);
        break;
    case HANDLER_TICK_TIMER:
        tick_attack_timer_aiAttackState_tickTimer_sub_80FE4AC(
            object, attack, (ExitAttackResult){.keep_mask = WORD_ALL_ONES_aiAttackDispatchHandler_80FE452});
        break;
    default: /* past the two-entry table: out of domain */
        break;
    }
}

/* aiAttackDispatchHandler_80FE452: runs the hit handler for the current attack vars. */
Next aiAttackDispatchHandler_80FE452(void) {
    u32 attack = R7;
    u32 returnAddress = LR;
    dispatch_attack_hit(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    R7 = attack;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── ai_stageWoodAttackHit ── */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

StageWoodAttackHitResult stage_wood_attack_hit(BattleObject *object, AIAttackVars *attack, u32 sound_param,
                                               u32 ai_flags, u32 ai_data_address) {
    enum {
        WOOD_ELEMENT_ai_stageWoodAttackHit = 4,
        DELAY_HIT_FLAG = 0x20,
        HIT_DELAY_FRAMES = 19,
        WOOD_WINDUP_SOUND = 0xE1
    };

    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;

        struct AIDataFlagsResult_GetAIDataUnk0x48Flag current = read_ai_data_flags_GetAIDataUnk0x48Flag(object);
        ai_data_address = (uintptr_t)current.ai_data;

        /* Play the windup animation if this hit is delayed. */
        if (current.flags & DELAY_HIT_FLAG) {
            ClearAIFlagResult cleared = clear_ai_data_flags_ClearAIDataUnk0x48Flag(DELAY_HIT_FLAG, object);
            object->CurAnim = CUR_ANIM_CHARGE_HOLD;
            play_sound_effect(WOOD_WINDUP_SOUND, sound_param);
            attack->StepTimer = HIT_DELAY_FRAMES;
            return (StageWoodAttackHitResult){cleared.flags, (uintptr_t)cleared.ai_data};
        }

        ai_flags = DELAY_HIT_FLAG;
    } else {
        s32 remaining = attack->StepTimer - 1;
        attack->StepTimer = remaining;
        if (remaining > 0) {
            return (StageWoodAttackHitResult){ai_flags, ai_data_address};
        }
    }

    /* Apply the Wood hit immediately or when the windup ends. */
    attack->StepAndInitFlag = WOOD_ELEMENT_ai_stageWoodAttackHit;
    return (StageWoodAttackHitResult){ai_flags, ai_data_address};
}

Next ai_stageWoodAttackHit(void) {
    StageWoodAttackHitResult result = stage_wood_attack_hit(G(BattleObject, R5), G(AIAttackVars, R7), R2, R1, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttackState_tickTimer_sub_80FE4AC ── */
/* aiAttackState_tickTimer_sub_80FE4AC: 080FE4AC-080FE4D0 THUMB, bn6f asm31.s:157398
 *
 * AI attack-state tick. If the attack has not started yet (element == 0), mark it
 * started, clear the object's animation, and load the step timer from the attack's
 * duration. Otherwise count the step timer down, and when it reaches zero or below,
 * exit the attack state.
 */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Returns what leaving the attack state hands back, or `unchanged` while the attack
 * state goes on. */
ExitAttackResult tick_attack_timer_aiAttackState_tickTimer_sub_80FE4AC(BattleObject *object, AIAttackVars *attackVars,
                                                                       ExitAttackResult unchanged) {
    u8 element = attackVars->StepInitialized;

    if (element == 0) {
        /* Start the attack: mark the element as active, reset the animation,
         * and load the step timer from the attack's duration. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        u16 duration = attackVars->AttackDuration;
        attackVars->StepTimer = duration;
        return unchanged;
    }

    /* Count the step timer down by one. The original compares the 32-bit result
     * as signed, so keep it signed here. */
    u16 timer = attackVars->StepTimer;
    s32 remaining = timer - 1;
    attackVars->StepTimer = remaining;

    if (remaining > 0) {
        return unchanged;
    }

    /* Timer expired: leave the attack state. */
    return exit_attack_state_object_exitAttackState(object);
}

Next aiAttackState_tickTimer_sub_80FE4AC(void) {
    ExitAttackResult unchanged = {.ai_or_collision_data = R1, .keep_mask = 0xFFFFFFFF};
    ExitAttackResult result =
        tick_attack_timer_aiAttackState_tickTimer_sub_80FE4AC(G(BattleObject, R5), G(AIAttackVars, R7), unchanged);
    RETURN_TO_CALLER();
}

/* ── battle_pickAdjacentPanel_80FE4D0 ── */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PositiveRngResult step_positive_rng(void);

enum {
    PANEL_COLUMN_MASK_battle_pickAdjacentPanel_80FE4D0 = 7, /* packed panel: column in the low bits */
    PANEL_ROW_SHIFT_battle_pickAdjacentPanel_80FE4D0 = 4,   /* packed panel: row above the column */
    ADJACENT_PANEL_COUNT_battle_pickAdjacentPanel_80FE4D0 = 4,
    PANEL_AXIS_COUNT = 2,
    AXIS_COLUMN = 0,
    AXIS_ROW = 1
};

/* Panel pick result. */
typedef struct {
    u32 column;
    u32 row;
    u32 quotientOrCheckedIndex; /* random pick: size of the RNG quotient; otherwise the start row counted from 0 */
} PanelPick_battle_pickAdjacentPanel_80FE4D0;

/* Adjacent-panel offsets in search order: left, up, right, down (dx, dy). */
static const s8 kAdjacentOffsets[ADJACENT_PANEL_COUNT_battle_pickAdjacentPanel_80FE4D0][PANEL_AXIS_COUNT] = {
    {-1, 0},
    {0, -1},
    {1, 0},
    {0, 1},
};

/* Packs a panel into one byte. */
static u8 packPanel(u32 column, u32 row) {
    return column | (row << PANEL_ROW_SHIFT_battle_pickAdjacentPanel_80FE4D0);
}

/* Picks one of the listed panels at random: the index is the RNG value modulo the count. */
static PanelPick_battle_pickAdjacentPanel_80FE4D0 pick_adjacent_listed_panel(const u8 *picks, u32 count) {
    BiosDivision division = bios_divide(step_positive_rng().value, count);
    u8 packed = picks[division.remainder];
    PanelPick_battle_pickAdjacentPanel_80FE4D0 panel;

    panel.column = packed & PANEL_COLUMN_MASK_battle_pickAdjacentPanel_80FE4D0;
    panel.row = packed >> PANEL_ROW_SHIFT_battle_pickAdjacentPanel_80FE4D0;
    panel.quotientOrCheckedIndex = division.magnitude;
    return panel;
}

static PanelPick_battle_pickAdjacentPanel_80FE4D0 pickAdjacentPanel(BattleObject *ownerPtr, BattleObject *battleObj,
                                                                    u32 wantedSet, u32 wantedClear, u32 startPacked) {
    u32 startColumn = startPacked & PANEL_COLUMN_MASK_battle_pickAdjacentPanel_80FE4D0;
    u32 startRow = startPacked >> PANEL_ROW_SHIFT_battle_pickAdjacentPanel_80FE4D0;
    u8 offRowPicks[ADJACENT_PANEL_COUNT_battle_pickAdjacentPanel_80FE4D0];
    u8 sameRowPicks[ADJACENT_PANEL_COUNT_battle_pickAdjacentPanel_80FE4D0];
    u32 offRowCount = 0;
    u32 sameRowCount = 0;
    u32 dir;
    PanelPick_battle_pickAdjacentPanel_80FE4D0 fallback;

    /* Collect valid neighbours, split by whether they share the owner's row. */
    for (dir = 0; dir < ADJACENT_PANEL_COUNT_battle_pickAdjacentPanel_80FE4D0; dir++) {
        u32 column = battleObj->PanelX + kAdjacentOffsets[dir][AXIS_COLUMN];
        u32 row = battleObj->PanelY + kAdjacentOffsets[dir][AXIS_ROW];

        if (test_panel_with_checked_index(column, row, wantedSet, wantedClear, &fallback.quotientOrCheckedIndex)
                .check.result == 0) {
            continue; /* not a valid panel */
        }
        if (column == startColumn && row == startRow) {
            continue; /* the start panel itself */
        }

        if (row == ownerPtr->PanelY) {
            sameRowPicks[sameRowCount++] = packPanel(column, row);
        } else {
            offRowPicks[offRowCount++] = packPanel(column, row);
        }
    }

    /* Prefer a random pick from the other-row list, then the same-row list. */
    if (offRowCount != 0) {
        return pick_adjacent_listed_panel(offRowPicks, offRowCount);
    }
    if (sameRowCount != 0) {
        return pick_adjacent_listed_panel(sameRowPicks, sameRowCount);
    }

    /* No neighbour: fall back to the start panel if it is valid, else column 0. */
    fallback.column = 0;
    fallback.row = startRow;
    /* left behind by the panel check below */
    if (test_panel_with_checked_index(startColumn, startRow, wantedSet, wantedClear, &fallback.quotientOrCheckedIndex)
            .check.result != 0) {
        fallback.column = startColumn;
    }
    return fallback;
}

/* battle_pickAdjacentPanel_80FE4D0(r0 = owner, r2, r3, r5 = battle object, r6 = packed start panel) -> r0 = column, r1 = row, r3 */
Next battle_pickAdjacentPanel_80FE4D0(void) {
    PanelPick_battle_pickAdjacentPanel_80FE4D0 panel =
        pickAdjacentPanel(G(BattleObject, R0), G(BattleObject, R5), R2, R3, R6);
    R0 = panel.column;
    R1 = panel.row;
    R3 = panel.quotientOrCheckedIndex;
    RETURN_TO_CALLER();
}

/* ── object_checkStepX ── */
/*
 * object_checkStepX: Checks whether stepping one tile horizontally toward a target x from an object's current
 * panel is a valid panel, returning the candidate x or 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080FE59C-080FE5C0
 * THUMB, bn6f asm31.s:162840). Contract: inputs r0 r2 r3 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_checkStepX_typed) */
static Next L_object_checkStepX(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080FE59C: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080FE59E: mov r4, #1 */
    r4 = 1;
    /* 080FE5A0: ldrb r1, [r5,#0x12] */
    r1 = LD8(r5 + 0x12);
    /* 080FE5A2: cmp r1, r0 */
    if ((s32)r1 < (s32)r0) {
        goto L_080FE5A8;
    }
    /* 080FE5A4: blt loc_80FE5A8 */
    /* 080FE5A6: neg r4, r4 */
    r4 = 0 - r4;
L_080FE5A8:;
    /* 080FE5A8: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 080FE5AA: add r0, r0, r4 */
    r0 = r0 + r4;
    /* 080FE5AC: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 080FE5AE: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 080FE5B0: bl object_checkPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x80FE5B4 | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x80FE5B4);
        SYNC_CHECK(0x80FE5B4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FE5B4);
    }
    /* 080FE5B4: tst r0, r0 */
    nz = r0 & r0;
    /* 080FE5B6: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080FE5B8: bne locret_80FE5BE */
    if (COND_NE) {
        goto L_080FE5BE;
    }
    /* 080FE5BA: mov r0, #0 */
    r0 = 0;
    /* 080FE5BC: b locret_80FE5BE */
    goto L_080FE5BE;
L_080FE5BE:;
    /* 080FE5BE: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r2,
 * r3, r5, and LR is kept as GUEST_CALL keeps it
 */
static void object_checkStepX_typed(u32 target_x, u32 a2, u32 a3, u32 a5) {
    R0 = target_x;
    R2 = a2;
    R3 = a3;
    R5 = a5;
    u32 return_address = LR;
    run(L_object_checkStepX);
    LR = return_address;
}

/*
 * object_checkStepX(r0 = target_x, r2 = a2, r3 = a3, r5 = a5) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next object_checkStepX(void) {
    object_checkStepX_typed(R0, R2, R3, R5);
    return DONE;
}

/* ── battleObject_panelToPixelOffset_80FE5C0 ── */
/* A battle panel is PANEL_WIDTH_PX pixels wide and PANEL_HEIGHT_PX pixels tall. */
#define PANEL_WIDTH_PX  40u
#define PANEL_HEIGHT_PX 24u

static u32 bios_svc6_scale(u32 scale, u32 count) {
    return bios_divide(scale, count).quotient;
}

/* Turn a panel position into a pixel offset. If the panel column differs from the
 * object's column, the object moves along X by the column difference; otherwise it
 * moves along Y by the row difference. Both deltas are multiplied by the multiplier.
 * The panel size gives the fixed-point scale, which is divided by the multiplier. */
void panel_to_pixel_offset(u32 panel_x, u32 panel_y, u32 multiplier, BattleObject *obj, u32 *x_offset, u32 *y_offset,
                           u32 *scaled_offset, u32 *panel_scale) {
    u32 x_delta, y_delta, scale;

    if (panel_x != obj->PanelX) {
        /* Column changed: move along X, scaled by the panel width. */
        x_delta = (panel_x - obj->PanelX) * multiplier;
        y_delta = 0;
        scale = PANEL_WIDTH_PX << 16;
    } else {
        /* Same column: move along Y, scaled by the panel height. */
        y_delta = (panel_y - obj->PanelY) * multiplier;
        x_delta = 0;
        scale = PANEL_HEIGHT_PX << 16;
    }

    *x_offset = x_delta;
    *y_offset = y_delta;
    *panel_scale = scale;
    *scaled_offset = bios_svc6_scale(scale, multiplier);
}

Next battleObject_panelToPixelOffset_80FE5C0(void) {
    u32 x_offset, y_offset, scaled_offset, panel_scale;

    panel_to_pixel_offset(R0, R1, R2, G(BattleObject, R5), &x_offset, &y_offset, &scaled_offset, &panel_scale);

    R0 = x_offset;
    R1 = y_offset;
    R2 = scaled_offset;
    RETURN_TO_CALLER();
}

/* ── nav_pickAdjacentPanel_80FE5EE ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
PanelScanResult_object_getPanelsIgnoreRowFiltered scan_panels_ignore_row(u32 skipColumn, u8 *outBuf, u32 wantedSet,
                                                                         u32 wantedClear);

enum { ADJACENT_PANELS = 4 };

/* List the panels next to the target that pass the flags, except the one at LAST. Returns how many there are. */
static u32 list_adjacent_panels(ListedPanel last, BattleObject *target, PanelParamPair flags, u8 *panels) {
    u32 count = 0;
    for (u32 i = 0; i < ADJACENT_PANELS; i++) {
        u32 column = target->PanelX + adjacent_panel_offsets[i].column;
        u32 row = target->PanelY + adjacent_panel_offsets[i].row;
        bool is_last = column == last.column && row == last.row;
        if (!is_last && check_panel_flags(column, row, flags.param, flags.args).result != 0) {
            panels[count++] = column | (row << LISTED_PANEL_ROW_SHIFT);
        }
    }
    return count;
}

/* Choose the next panel to strike: the target's own if it was not the last one struck and passes the flags, else a
 * random one next to it, else a random one outside the last one's column. Column 0: none passes. */
PickedPanelWithValue pick_panel_at_or_near_target(ListedPanel last, BattleObject *target, BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    PanelParamPair flags = get_alliance_dependent_panel_param_args(beside_target_panel_filters, object);

    if (target->PanelX != last.column || target->PanelY != last.row) {
        u32 checked_index = 0;
        PanelTest test =
            test_panel_with_checked_index(target->PanelX, target->PanelY, flags.param, flags.args, &checked_index);
        if (test.check.result != 0) {
            return (PickedPanelWithValue){target->PanelX, target->PanelY, checked_index};
        }
    }

    u32 count = list_adjacent_panels(last, target, flags, panels);
    if (count == 0) {
        PanelScanResult_object_getPanelsIgnoreRowFiltered scan =
            scan_panels_ignore_row(last.column, panels, flags.param, flags.args);
        if (scan.count == 0) {
            return (PickedPanelWithValue){0, scan.row, flags.args};
        }
        count = scan.count;
    }
    return pick_listed_panel(panels, count);
}

/* nav_pickAdjacentPanel_80FE5EE(r0, r1 = column and row of the last panel, r2 = target, r5 = battle object)
 * -> r0 = column, r1 = row, r3 */
Next nav_pickAdjacentPanel_80FE5EE(void) {
    PickedPanelWithValue pick =
        pick_panel_at_or_near_target((ListedPanel){R0, R1}, G(BattleObject, R2), G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── ai_diveManWaveAttackSpawn ── */
PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

DivemanSpawnRegs spawn_diverman_wave_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                            BattleObject *source_obj, u32 counter_disabler);
/* generated wrapper: spawnDivemanWaveObject_80CB1E2 calls its typed function spawn_diverman_wave_object directly (C values, no guest registers) */
static inline u32 call_spawnDivemanWaveObject_80CB1E2(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                      u32 spawn_params, BattleObject *source_obj,
                                                      u32 counter_disabler) {
    return spawn_diverman_wave_object(panel_x, panel_y, element, spawn_z, spawn_params, source_obj, counter_disabler)
        .r1;
}

enum { FIRST_PANEL_ROW_ai_diveManWaveAttackSpawn = 1, LAST_PANEL_ROW_ai_diveManWaveAttackSpawn = 3 };

/* Try to spawn one wave on the closest eligible panel in each row. */
DiveManWaveResult spawn_dive_man_waves(BattleObject *object, AIAttackVars *attackVars) {
    DiveManWaveResult result = {0, 0};

    for (u32 row = FIRST_PANEL_ROW_ai_diveManWaveAttackSpawn; row <= LAST_PANEL_ROW_ai_diveManWaveAttackSpawn; ++row) {
        u32 alliance = object->Alliance;
        const Rec_byte_80FE780 *searchFilter = &byte_80FE780[alliance];
        PanelSearchWithCompare found = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(
            alliance, row, searchFilter->unk_00, searchFilter->unk_04, row, object);
        u32 panelX = found.search.position;

        result.lastRow = row;
        if (panelX == 0) {
            continue;
        }

        /* The panel must also pass the spawn filter for this side. */
        alliance = object->Alliance;
        const Rec_byte_80FE794 *spawnFilter = &byte_80FE794[alliance];
        u32 checkedIndex = spawnFilter->unk_04;
        PanelTest test =
            test_panel_with_checked_index(panelX, row, spawnFilter->unk_00, spawnFilter->unk_04, &checkedIndex);

        if (test.check.result == 0) {
            continue;
        }

        u32 wave =
            call_spawnDivemanWaveObject_80CB1E2(panelX, row, attackVars->HitElementFlags, checkedIndex,
                                                attackVars->AttackVariant, object, attackVars->DamageAndExtraDamage);

        result.lastRow = wave;
        ++result.waveCount;
    }

    return result;
}

Next ai_diveManWaveAttackSpawn(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    DiveManWaveResult result = spawn_dive_man_waves(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.waveCount;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_highlightTargetColumns ── */
PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_battle_highlightTargetColumns(u32 object, u32 aux, u32 wanted_set,
                                                                                 u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    FIRST_ROW = 1,
    LAST_ROW = 3,
    TARGET_HIGHLIGHT_SHAPE_battle_highlightTargetColumns = 6 /* offset list of the 6-panel column region */
};

/* For each battlefield row, find the closest matching panel for this object's side. If that panel
 * passes the parameter check, highlight a region there.
 * The search filters and the check parameters are per alliance. */
u32 highlight_target_columns(BattleObject *object) {
    for (u32 row = FIRST_ROW; row <= LAST_ROW; row++) {
        u32 alliance = object->Alliance;
        const Rec_byte_80FE780 *filter = &byte_80FE780[alliance];
        PanelSearchWithCompare found = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(
            alliance, row, filter->unk_00, filter->unk_04, row, object);
        u32 column = found.search.position;
        if (column == 0) {
            continue; /* no panel found in this row */
        }

        const Rec_byte_80FE794 *params = &byte_80FE794[object->Alliance];
        if (call_object_checkPanelParameters_battle_highlightTargetColumns(column, row, params->unk_00,
                                                                           params->unk_04) == 0) {
            continue;
        }

        highlight_panel_region(column, row, TARGET_HIGHLIGHT_SHAPE_battle_highlightTargetColumns,
                               object->AllianceAndDirectionFlip);
    }
    return LAST_ROW; /* the row of the last search, which one caller keeps */
}

Next battle_highlightTargetColumns(void) {
    highlight_target_columns(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
