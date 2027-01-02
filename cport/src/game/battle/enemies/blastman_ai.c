/*
 * battle/enemies/blastman_ai.c
 * The AI of BlastMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_runScriptHandlerFromTable80FD154_80FD138 ── */
void choose_ai_attack_sub_80FD158(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars,
                                  u32 incoming_difficulty);

/* The AI data block up to its AI state, layout as this function uses it. */
typedef struct {
    u8 pad_00[oAIData_AIState];
    AIState State;
} AIDataStateView;

/* Byte offsets into the AI script handler table (off_80FD154). */
enum { AI_SCRIPT_BLASTMAN_ATTACK = 0 };

/* Runs the AI script handler selected by the object's current script id. */
static void run_battle_object_ai(BattleObject *battle_obj, u32 incoming_difficulty) {
    AIData *ai_data = battle_obj->AIDataPtr;
    AIState *ai_state = &((AIDataStateView *)ai_data)->State;
    AIAttackVars *attack_vars = (AIAttackVars *)ai_data->AttackVars;

    switch (ai_state->ScriptId) {
    case AI_SCRIPT_BLASTMAN_ATTACK:
        choose_ai_attack_sub_80FD158(battle_obj, ai_state, attack_vars, incoming_difficulty);
        break;
    default: /* the table has no other entry */
        break;
    }
}

Next ai_runScriptHandlerFromTable80FD154_80FD138(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    run_battle_object_ai(G(BattleObject, R5), R2);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80FD158 ── */
u32 detect_enemy_attack(BattleObject *player_obj);
PositiveRngResult step_positive_rng(void);
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_attack_damage(u32 index, BattleObject *battleObj);
FindPlayerResult find_player_actor(u32 alliance);
AiChoice choose_ai_value(BattleObject *battleObject);

enum {
    OPENING_TURNS = 3,           /* turns that use the opening attack */
    AIMED_ATTACKS_PER_CYCLE = 2, /* aimed attacks before a random pick */
    ATTACK_ROLL_MASK_sub_80FD158 = 0xF,
    ROW_ATTACK_ROLL_LIMIT = 8, /* rolls below this give the row attack */

    ACTION_OPENING_ATTACK = 9,
    ACTION_AIMED_ATTACK = 0xA,
    ACTION_ROW_ATTACK = 0xB,
    ACTION_COLUMN_ATTACK = 0xC,

    DAMAGE_AIMED_ATTACK = 0,
    DAMAGE_ROW_ATTACK = 1,
    DAMAGE_COLUMN_ATTACK = 2
};

u32 select_state_by_flag(BattleObject *object, u32 *object_out);
/* generated wrapper: sub_80FD29C calls its typed function select_state_by_flag directly (C values, no guest registers) */
static inline u32 call_sub_80FD29C(BattleObject *r5) {
    u32 object;
    u32 result = select_state_by_flag(r5, &object);
    return result;
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_sub_80FD158(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

u32 compute_flagged_offset(BattleObject *object);
/* generated wrapper: battle_getAiTierByteWithFlagBonus_80FD2C0 calls its typed function compute_flagged_offset directly (C values, no guest registers) */
static inline u32 call_sub_80FD2C0(BattleObject *object) {
    return compute_flagged_offset(object);
}

u32 run_table_80FD2F4(BattleObject *tier_index);
/* generated wrapper: battle_getAiTierByte_80FD2E4 calls its typed function run_table_80FD2F4 directly (C values, no guest registers) */
static inline u32 call_sub_80FD2E4(BattleObject *tier_index) {
    return run_table_80FD2F4(tier_index);
}

u32 blast_man_attack_interval(BattleObject *object);
/* generated wrapper: ai_blastManAttackInterval calls its typed function blast_man_attack_interval directly (C values, no guest registers) */
static inline u32 call_ai_blastManAttackInterval(BattleObject *object) {
    return blast_man_attack_interval(object);
}

u32 get_ai_state_table(BattleObject *object, u32 *object_out);
/* generated wrapper: sub_80FD27A calls its typed function get_ai_state_table directly (C values, no guest registers) */
static inline u32 call_sub_80FD27A(BattleObject *r5) {
    u32 object;
    u32 result = get_ai_state_table(r5, &object);
    return result;
}

void start_attack4(u32 action, u32 object);
/* generated wrapper: object_setAttack4 calls its typed function start_attack4 directly (C values, no guest registers) */
static inline void call_object_setAttack4_sub_80FD158(u32 action, u32 object) {
    start_attack4(action, object);
}

/* Stores the difficulty tier and panel callback for a new attack.
 * mark_init sets HitElementFlags too, which the opening attack leaves alone. */
static void start_attack_sub_80FD158(BattleObject *object, AIAttackVars *attack_vars, u32 panel_callback,
                                     bool mark_init, u32 incoming_difficulty) {
    AiTierResult difficulty = get_ai_difficulty_tier(object, incoming_difficulty);
    attack_vars->AttackVariant = difficulty.tier;
    if (mark_init) {
        attack_vars->HitElementFlags = 1;
    }
    attack_vars->PanelChooseCallback = panel_callback;
}

/* Records the opposing player object as the target. */
static void aim_at_opponent_sub_80FD158(BattleObject *object, AIAttackVars *attack_vars) {
    u32 opponent_side = object->Alliance ^ 1;
    FindPlayerResult found = find_player_actor(opponent_side);
    attack_vars->TargetObjectPtr = found.actor;
}

/* Aimed attack at the opponent. */
static void aimed_attack(BattleObject *object, AIAttackVars *attack_vars, u32 incoming_difficulty) {
    start_attack_sub_80FD158(object, attack_vars, A_aiBlastMan_pickTargetPanel_80FDAC4 + 1, true, incoming_difficulty);
    u32 duration = call_sub_80FD29C(object);
    attack_vars->AttackDuration = duration;
    store_attack_damage(DAMAGE_AIMED_ATTACK, object);
    aim_at_opponent_sub_80FD158(object, attack_vars);
    call_object_setAttack0_sub_80FD158(ACTION_AIMED_ATTACK, object);
}

/* Row attack aimed at the opponent, with extra boost values. */
static void row_attack(BattleObject *object, AIAttackVars *attack_vars, u32 incoming_difficulty) {
    start_attack_sub_80FD158(object, attack_vars, A_aiBlastMan_pickRowPanel_80FDB84 + 1, true, incoming_difficulty);
    u32 duration = call_sub_80FD2C0(object);
    attack_vars->AttackDuration = duration;
    u32 boost = call_sub_80FD2E4(object);
    attack_vars->AttackBoost2 = boost;
    store_attack_damage(DAMAGE_ROW_ATTACK, object);
    aim_at_opponent_sub_80FD158(object, attack_vars);
    call_object_setAttack0_sub_80FD158(ACTION_ROW_ATTACK, object);
}

/* Column attack: no target; rolls its boost and cycle values by difficulty. */
static void column_attack(BattleObject *object, AIAttackVars *attack_vars, u32 incoming_difficulty) {
    start_attack_sub_80FD158(object, attack_vars, A_battleObject_pickRandomColumnPanel_80FDBCC + 1, true,
                             incoming_difficulty);
    u32 duration = call_ai_blastManAttackInterval(object);
    attack_vars->AttackDuration = duration;
    AiChoice boost = choose_ai_value(object);
    attack_vars->AttackBoost2 = boost.value;
    attack_vars->TimerOrCycles = boost.extra;
    store_attack_damage(DAMAGE_COLUMN_ATTACK, object);
    call_object_setAttack0_sub_80FD158(ACTION_COLUMN_ATTACK, object);
}

/* Opening-turn attack: no damage setup, starts through object_setAttack4. */
static void opening_attack(BattleObject *object, AIAttackVars *attack_vars, u32 incoming_difficulty) {
    start_attack_sub_80FD158(object, attack_vars, A_aiAttack_pickRandomPanelTarget_80FDA62 + 1, false,
                             incoming_difficulty);
    u32 duration = call_sub_80FD27A(object);
    attack_vars->AttackDuration = duration;
    aim_at_opponent_sub_80FD158(object, attack_vars);
    call_object_setAttack4_sub_80FD158(ACTION_OPENING_ATTACK, (uintptr_t)object);
}

/* Decides this turn's attack and starts it. */
void choose_ai_attack_sub_80FD158(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars,
                                  u32 incoming_difficulty) {
    if (ai_state->TurnCounter < OPENING_TURNS) {
        ai_state->TurnCounter++;
        opening_attack(object, attack_vars, incoming_difficulty);
        return;
    }

    ai_state->TurnCounter = 0;
    if (detect_enemy_attack(object) != 0) {
        row_attack(object, attack_vars, incoming_difficulty);
        return;
    }

    if (ai_state->AttackCounter < AIMED_ATTACKS_PER_CYCLE) {
        ai_state->AttackCounter++;
        aimed_attack(object, attack_vars, incoming_difficulty);
        return;
    }

    ai_state->AttackCounter = 0;
    PositiveRngResult rng = step_positive_rng();
    if ((rng.value & ATTACK_ROLL_MASK_sub_80FD158) < ROW_ATTACK_ROLL_LIMIT) {
        row_attack(object, attack_vars, rng.seed_shl1);
    } else {
        column_attack(object, attack_vars, rng.seed_shl1);
    }
}

Next sub_80FD158(void) {
    choose_ai_attack_sub_80FD158(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── nullReturn_80FD240 ── */
/* nullReturn_80FD240: a bare return stub. The original pushes LR and pops it into PC,
 * so it does nothing except return to its caller. */
static void return_to_caller_only(void) {
    /* Nothing to do: the return itself is handled by RETURN_TO_CALLER(). */
}

/* nullReturn_80FD240(lr = return address) -> (no outputs) */
Next nullReturn_80FD240(void) {
    return_to_caller_only();
    RETURN_TO_CALLER();
}

/* ── sub_80FD27A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FD27A(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80FD27A(BattleObject *object) {
    return object_read_flags(object);
}

/* sub_80FD27A: 080FD27A-080FD29C THUMB, bn6f asm31.s:154838.
 * Looks up the AI state table for the current difficulty tier, and skips past
 * its first 0x3C bytes when either bit of 0xA000 is set in the object's flags.
 * The object is also handed back to the caller through object_out. */
#define AI_STATE_OBJECT_FLAG_MASK 0xA000u
#define FLAGGED_TABLE_SKIP_BYTES  0x3Cu

u32 get_ai_state_table(BattleObject *object, u32 *object_out) {
    u32 state_table = call_sub_800FE28_sub_80FD27A(dword_80FD298, object);
    u32 object_flags = call_object_getFlag_sub_80FD27A(object);
    if ((object_flags & AI_STATE_OBJECT_FLAG_MASK) != 0) {
        state_table += FLAGGED_TABLE_SKIP_BYTES;
    }
    *object_out = (uintptr_t)object;
    return state_table;
}

/* sub_80FD27A(r5 = object) -> r0 */
Next sub_80FD27A(void) {
    u32 object;
    R0 = get_ai_state_table(G(BattleObject, R5), &object);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sub_80FD29C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FD29C(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80FD29C(BattleObject *object) {
    return object_read_flags(object);
}

/* Mask on object_getFlag's result that selects the alternate entry. */
#define OBJECT_FLAG_MASK_A000 0xA000u
/* Added to the difficulty-tier value to reach the alternate entry. */
#define ALT_STATE_STEP 0x3Cu

/* Returns the difficulty-tier value looked up for this object, plus
 * ALT_STATE_STEP when the object's flags have any bit of OBJECT_FLAG_MASK_A000 set.
 * Also hands the object back through object_out for the caller. */
u32 select_state_by_flag(BattleObject *object, u32 *object_out) {
    u32 state = call_sub_800FE28_sub_80FD29C(dword_80FD2BC, object);
    u32 flags = call_object_getFlag_sub_80FD29C(object);

    if ((flags & OBJECT_FLAG_MASK_A000) != 0) {
        state += ALT_STATE_STEP;
    }

    *object_out = (uintptr_t)object;
    return state;
}

/* sub_80FD29C: r5 (object) -> r0; r5 is left holding the object */
Next sub_80FD29C(void) {
    u32 object;
    R0 = select_state_by_flag(G(BattleObject, R5), &object);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_getAiTierByteWithFlagBonus_80FD2C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierByte look_up_ai_tier_byte(const u8 *valuesByTier, BattleObject *enemy, u32 incomingDifficulty);

/* Object flag bits that add the bonus to the AI tier value, and the bonus itself. */
#define FLAGGED_OBJECT_MASK 0xA000
#define FLAGGED_BASE_BONUS  0x3C

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_read_object_flags(BattleObject *object) {
    return object_read_flags(object);
}

/* Picks the enemy AI value for the object's difficulty tier from the table at dword_80FD2E0.
 * If the object has any of the flagged bits set, the bonus is added to it. */
u32 compute_flagged_offset(BattleObject *object) {
    u32 value = look_up_ai_tier_byte(dword_80FD2E0, object, 0).value;
    u32 objectFlags = call_read_object_flags(object);

    if (objectFlags & FLAGGED_OBJECT_MASK) {
        value += FLAGGED_BASE_BONUS;
    }
    return value;
}

/* battle_getAiTierByteWithFlagBonus_80FD2C0(r5 = object) -> r0. The object stays in R5 as the entry leaves it. */
Next battle_getAiTierByteWithFlagBonus_80FD2C0(void) {
    u32 object = R5;
    R0 = compute_flagged_offset(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_getAiTierByte_80FD2E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FD2E4(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Looks up the byte for tier_index in the AI difficulty tier table dword_80FD2F4
 * through ai_getTableByteByDifficultyTier_800FE28. Returns that byte. */
u32 run_table_80FD2F4(BattleObject *tier_index) {
    return call_sub_800FE28_sub_80FD2E4(dword_80FD2F4, tier_index);
}

/* battle_getAiTierByte_80FD2E4(r5 = tier index) -> r0 */
Next battle_getAiTierByte_80FD2E4(void) {
    R0 = run_table_80FD2F4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_blastManAttackInterval ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
u32 object_read_flags(BattleObject *object_addr);

/* Attack-interval tuning: the base delay between attacks depends on the AI
 * difficulty tier, and it grows by the extra frames when any bit of the extend
 * mask is set in the object's flags. */
enum {
    ATTACK_INTERVAL_EXTEND_FLAG_MASK = 0xA000,
    ATTACK_INTERVAL_EXTRA_FRAMES = 60,
};

/* The ROM table dword_80FD318 has one byte for each enemy AI difficulty tier, lowest first:
 * 60, 50, 40, 30. An AI version above the last tier reads the bytes after it. */

/* ai_blastManAttackInterval (080FD2F8): returns the attack interval.
 * Starts from the base interval for the object's difficulty tier, then adds the
 * extra frames when the object's flags have an extend bit set. */
u32 blast_man_attack_interval(BattleObject *object) {
    u32 interval = read_ai_tier_byte(dword_80FD318, object);
    u32 flags = object_read_flags(object);
    if ((flags & ATTACK_INTERVAL_EXTEND_FLAG_MASK) != 0) {
        interval += ATTACK_INTERVAL_EXTRA_FRAMES;
    }
    return interval;
}

/* ai_blastManAttackInterval(r5 = object) -> r0 */
Next ai_blastManAttackInterval(void) {
    R0 = blast_man_attack_interval(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_isPlayerThreatenedByEnemyAttack_80FD31C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer(u32 alliance) {
    return find_player_actor(alliance).actor;
}

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

enum {
    BATTLE_OBJECT_SLOTS = 8,     /* entries of the BattleState object list */
    THREAT_ATTACK_NAME_ID = 0xD2 /* NameID of the attack object that threatens a player */
};

/* The battle object list inside BattleState, layout as this function uses it. */
typedef struct {
    u8 pad_00[oBattleState_BattleObjectList];
    BattleObject *objects[BATTLE_OBJECT_SLOTS];
} ThreatBattleState;

/* Scan the battle object list for a live threatening attack object on the
 * opposing player's panel row whose column distance, multiplied by the facing
 * direction of player_obj, equals 1, i.e. the attack is about to hit.
 * Returns 1 if such a threat is found, 0 otherwise. */
u32 detect_enemy_attack(BattleObject *player_obj) {
    BattleObject *opponent = call_battle_findPlayer(player_obj->Alliance ^ 1u);
    u32 opponent_panel_x = opponent->PanelX;
    u32 opponent_panel_y = opponent->PanelY;
    ThreatBattleState *battle_state = (ThreatBattleState *)eToolkit.BattleStatePtr;

    for (s32 slot = 0; slot < BATTLE_OBJECT_SLOTS; slot++) {
        BattleObject *attack = battle_state->objects[slot];
        if (attack == NULL) {
            continue;
        }
        if (attack->NameID != THREAT_ATTACK_NAME_ID) {
            continue;
        }
        if (attack->PanelY != opponent_panel_y) {
            continue;
        }

        /* Column distance from the attack to the opponent (may wrap). */
        u32 distance_x = opponent_panel_x - attack->PanelX;
        u32 direction = call_object_getEnemyDirection(player_obj);

        if (distance_x * direction == 1) {
            return 1;
        }
    }

    return 0;
}

/* battle_isPlayerThreatenedByEnemyAttack_80FD31C(r5 = player BattleObject*, r10 = Toolkit*) -> r0 = threat flag; r5, r6 preserved */
Next battle_isPlayerThreatenedByEnemyAttack_80FD31C(void) {
    R0 = detect_enemy_attack(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_rollDifficultyWeightedValue_80FD376 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_sub_80FD376(void) {
    return step_positive_rng().value;
}

u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FD376(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

enum {
    AI_VALUE_ROLL_MASK = 0xF,        /* random column of the AI value table: 0..15 */
    AI_VALUES_PER_ALLIANCE_SHIFT = 4 /* each alliance has its own row of 16 values */
};

/* Picks the AI value for a battle object: a random entry from its alliance's
 * row of the table when the AI difficulty tier is nonzero, else 0.
 * The second result is the table byte for the object's difficulty tier,
 * looked up on every path. */
AiChoice choose_ai_value(BattleObject *battleObject) {
    u32 value = 0;

    /* only the tier is used, so no incoming difficulty value is handed in */
    if (get_ai_difficulty_tier(battleObject, 0).tier != 0) {
        u32 roll = call_GetPositiveSignedRNG_sub_80FD376() & AI_VALUE_ROLL_MASK;
        u32 alliance = battleObject->Alliance;
        u32 index = roll + (alliance << AI_VALUES_PER_ALLIANCE_SHIFT);
        value = byte_80FD3A4[index];
    }

    AiChoice choice;
    choice.value = value;
    choice.extra = call_sub_800FE28_sub_80FD376(dword_80FD3C8, battleObject);
    return choice;
}

/* aiAttack_rollDifficultyWeightedValue_80FD376(r5 = battle object) -> r0 = AI value, r1 = difficulty tier table byte.
 * r7 is not touched. */
Next aiAttack_rollDifficultyWeightedValue_80FD376(void) {
    AiChoice choice = choose_ai_value(G(BattleObject, R5));
    R0 = choice.value;
    R1 = choice.extra;
    RETURN_TO_CALLER();
}

/* ── aiAttack_storeDamageFromTables_80FD3CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_sub_80FD3CC(u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum {
    ATTACK_SLOT_RECORD_SIZE = 8 /* bytes per attack slot in each damage table */
};

/* Table entries for attack slot `index`: one record in each of two tables.
 * The low half of the damage word comes from the first table entry, the
 * high half from the second. Stores the packed damage into the battle
 * object's AI attack vars and returns that block. */
AIAttackVars *store_attack_damage(u32 index, BattleObject *battleObj) {
    u32 lowEntry = call_battle_aiGetVersionedTableEntry_800FE12_sub_80FD3CC(
        A_byte_80FD408 + index * ATTACK_SLOT_RECORD_SIZE, battleObj);
    u32 highEntry = call_battle_aiGetVersionedTableEntry_800FE12_sub_80FD3CC(
        A_byte_80FD42C + index * ATTACK_SLOT_RECORD_SIZE, battleObj);

    u32 damage = lowEntry | (highEntry << 16);

    AIAttackVars *attackVars = (AIAttackVars *)battleObj->AIDataPtr->AttackVars;
    attackVars->DamageAndExtraDamage = damage;
    return attackVars;
}

/* aiAttack_storeDamageFromTables_80FD3CC(r0 = attack index, r5 = battle object) -> r3 */
Next aiAttack_storeDamageFromTables_80FD3CC(void) {
    R3 = (uintptr_t)store_attack_damage(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiGetVersionedParamPair ── */
/*
 * battle_aiGetVersionedParamPair: Looks up two AI-version-dependent halfword parameters from hard-coded tables
 * and returns them packed into one word.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080FD444-080FD4C8 THUMB, bn6f asm31.s:160348). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_aiGetVersionedParamPair_typed) */
static Next L_battle_aiGetVersionedParamPair(void) {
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
    /* 080FD444: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080FD446: mov r4, r0 */
    r4 = r0;
    /* 080FD448: ldr r1, off_80FD46C // =byte_80FD478 */
    r1 = A_byte_80FD478;
    /* 080FD44A: mov r2, #8 */
    r2 = 8;
    /* 080FD44C: mul r0, r2 */
    r0 = r0 * r2;
    /* 080FD44E: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080FD450: bl battle_aiGetVersionedTableEntry_800FE12 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6) LR = (u32)0x80FD454 | 1u;
        CALL_LEAF(battle_aiGetVersionedTableEntry_800FE12, 0x80FD454);
        SYNC_CHECK(0x80FD454, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FD454);
    }
    /* 080FD454: mov r6, r0 */
    r6 = r0;
    /* 080FD456: mov r0, r4 */
    r0 = r4;
    /* 080FD458: ldr r1, off_80FD490 // =byte_80FD49C */
    r1 = A_byte_80FD49C;
    /* 080FD45A: mov r2, #8 */
    r2 = 8;
    /* 080FD45C: mul r0, r2 */
    r0 = r0 * r2;
    /* 080FD45E: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080FD460: bl battle_aiGetVersionedTableEntry_800FE12 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6) LR = (u32)0x80FD464 | 1u;
        CALL_LEAF(battle_aiGetVersionedTableEntry_800FE12, 0x80FD464);
        SYNC_CHECK(0x80FD464, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FD464);
    }
    /* 080FD464: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 080FD466: orr r0, r6 */
    r0 = r0 | r6;
    /* 080FD468: pop {r4,r6,pc} */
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
static void battle_aiGetVersionedParamPair_typed(u32 index_selecting_one, u32 a5) {
    R0 = index_selecting_one;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_aiGetVersionedParamPair);
    LR = return_address;
}

/*
 * battle_aiGetVersionedParamPair(r0 = index_selecting_one, r5 = a5) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_aiGetVersionedParamPair(void) {
    battle_aiGetVersionedParamPair_typed(R0, R5);
    return DONE;
}

/* ── aiAttack_dispatchEnemyAttack_80FD4C8 ── */
/* Enemy AI attack dispatcher. The AI state block holds an attack index in
 * its AttackStep byte. That index selects an entry of the handler jump table
 * at off_80FD4DC, and the matching attack routine is called. The handler
 * decides what the caller sees afterwards. The state block pointer is
 * restored on return, matching the original's save and restore around the
 * handler call. */

/* the handlers of off_80FD4DC (typed functions, called directly) */
void try_move_to_target_panel(BattleObject *object, AIAttackVars *attack);
CollisionPanelsResult tick_attack_step_sub_80FD548(BattleObject *battle_object, AIAttackVars *attack_vars);
ExitAttackResult advance_timed_attack_step(BattleObject *object, AIAttackVars *attack_vars, u32 data_address,
                                           u32 ai_data);

/* Selectors of off_80FD4DC (a byte offset; the ROM words, in order: 0x080fd4e9, 0x080fd549, 0x080fd575). */
enum {
    RUN_AI_ATTACK_TRY_MOVE_TO_TARGET_PANEL_80FD4E8 = 0,
    RUN_AI_ATTACK_RECOVER_COMMIT_80FD548 = 4,
    RUN_AI_ATTACK_ADVANCE_ATTACK_STEP_80FD574 = 8,
};

/* Read the attack index from the AI state block and run the handler it
 * selects. The handler's results are left as they are. */
void run_ai_attack(AIAttackVars *state, BattleObject *object, u32 ai_data) {
    u32 attack_index = state->AttackStep;
    switch (attack_index) {
    case RUN_AI_ATTACK_TRY_MOVE_TO_TARGET_PANEL_80FD4E8:
        try_move_to_target_panel(object, state);
        break;
    case RUN_AI_ATTACK_RECOVER_COMMIT_80FD548:
        tick_attack_step_sub_80FD548(object, state);
        break;
    case RUN_AI_ATTACK_ADVANCE_ATTACK_STEP_80FD574:
        advance_timed_attack_step(object, state, off_80FD4DC[attack_index / sizeof(*off_80FD4DC)], ai_data);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf711b500) */
        break;
    }
}

/* aiAttack_dispatchEnemyAttack_80FD4C8(state block pointer in R7).
 * The handler's results are already in the output registers when it returns,
 * so the adapter writes none of them. */
Next aiAttack_dispatchEnemyAttack_80FD4C8(void) {
    /* the state block pointer comes back as it was: the handler may change it */
    u32 saved_state_addr = R7;
    run_ai_attack(G(AIAttackVars, R7), G(BattleObject, R5), R3);
    R7 = saved_state_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tryMoveToTargetPanel_80FD4E8 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { NO_PANEL_ATTACK_DURATION_80FD4E8 = 0x50 }; /* attack duration when it cannot move */

/* Reserve the panel that the attack's panel chooser picks and start moving there; without one, go to the next step at once. */
void try_move_to_target_panel(BattleObject *object, AIAttackVars *attack) {
    if (object_can_move(object)) {
        const Rec_byte_80FD538 *panelFlags = &byte_80FD538[object->Alliance];
        AiPanelPosition panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback,
                                                       panelFlags->unk_00, panelFlags->unk_04, object, attack);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object->CurAnim = CUR_ANIM_DESPAWN;
            attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
            attack->StepAndInitFlag = AI_ATTACK_STEP_START;
            return;
        }
    }
    attack->AttackDuration = NO_PANEL_ATTACK_DURATION_80FD4E8;
    attack->StepTimer = 1;
    attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
}

Next aiAttack_tryMoveToTargetPanel_80FD4E8(void) {
    try_move_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_recoverCommit_80FD548 ── */
/* Typed interface of object_setCoordinatesFromPanels: recomputes the object's pixel X/Y from its panel grid. */
void set_coordinates_from_panels(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Counts down the attack step timer. While it is still positive, nothing happens.
 * When it runs out, the object snaps onto its reserved panel, releases the reservation,
 * refreshes its position and collision, and the timer and attack step are reloaded. */
CollisionPanelsResult tick_attack_step_sub_80FD548(BattleObject *battle_object, AIAttackVars *attack_vars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 step_timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = step_timer;
    if (step_timer > 0) {
        return panels;
    }

    /* Switch to the animation for the step and move onto the reserved panel. */
    battle_object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 future_x = battle_object->FuturePanelX;
    u8 future_y = battle_object->FuturePanelY;
    battle_object->PanelX = future_x;
    battle_object->PanelY = future_y;

    remove_panel_reserve(future_x, future_y, (uintptr_t)battle_object);
    set_coordinates_from_panels(battle_object);
    panels = update_collision_panels_object_updateCollisionPanels(battle_object);

    /* Reload the step timer and the attack step for the next step.
     * The attack step is a 16-bit value over AttackStep (low byte) and StepInitialized (high byte). */
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
    attack_vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attack_vars->StepInitialized = AI_ATTACK_STEP_NEXT_STEP >> 8;

    return panels;
}

Next aiAttack_recoverCommit_80FD548(void) {
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = tick_attack_step_sub_80FD548(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = caller_r4;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_advanceAttackStep_80FD574 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_aiAttack_advanceAttackStep_80FD574(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_aiAttack_advanceAttackStep_80FD574(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* aiAttack_advanceAttackStep_80FD574: AI attack-state step, run once per frame.
 * Counts down the step timer. When it runs out, a fresh attack (element 0)
 * starts its active phase, and an active attack (element != 0) ends. */

enum {
    ACTIVE_PHASE_CLEARED_FLAGS = 0x40 /* object flag cleared when the active phase starts */
};

/* Decrements StepTimer and stores it back. Returns true while time remains. */
static bool tick_step_timer(AIAttackVars *attack_vars) {
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    return timer > 0;
}

/* The result carries what the step leaves behind for its caller: the address of
 * the data the last callee worked on and the AI data address. Both are the
 * values from entry on paths where no callee replaces them. */
ExitAttackResult advance_timed_attack_step(BattleObject *object, AIAttackVars *attack_vars, u32 data_address,
                                           u32 ai_data) {
    if (attack_vars->StepInitialized != 0) {
        /* Attack is active: when the timer runs out, leave the attack state. */
        if (!tick_step_timer(attack_vars)) {
            ExitAttackResult exit_result = exit_attack_state_object_exitAttackState(object);
            exit_result.ai_data |= ai_data & exit_result.keep_mask;
            return exit_result;
        }
    } else if (!tick_step_timer(attack_vars)) {
        /* Attack was idle and the wait is over: start the active phase. */
        object->CurAnim = 0;
        call_object_clearFlag_aiAttack_advanceAttackStep_80FD574(ACTIVE_PHASE_CLEARED_FLAGS, object);
        data_address =
            call_object_setFlag1_aiAttack_advanceAttackStep_80FD574(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

        attack_vars->StepTimer = attack_vars->AttackDuration;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    return (ExitAttackResult){data_address, 0, 0, 0, ai_data};
}

Next aiAttack_advanceAttackStep_80FD574(void) {
    ExitAttackResult result = advance_timed_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchCommandHandler_80FD5AE ── */
/* the handlers of off_80FD5C0 (typed functions, called directly) */
void choose_and_reserve_panel(BattleObject *object, AIAttackVars *attackVars);
CollisionPanelsResult advance_attack_step_aiAttack_tickWindupAndCommitPanel_80FD638(AIAttackVars *attackVars,
                                                                                    BattleObject *object);
void attack_step_timer_tick(AIAttackVars *attack_vars, BattleObject *object);
void update_attack_step_aiAttack_armHitAfterTimerStep_80FD682(BattleObject *battleObject, AIAttackVars *attackVars);
PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6 ai_attack_step_aiAttack_windupAndFireAtFrontPanel_80FD6A6(
    u32 incomingValue, u32 collisionAddress, BattleObject *obj, AIAttackVars *attackVars);
ExitAttackResult tick_attack_step_sub_80FD6F4(BattleObject *battleObj, AIAttackVars *aiVars);
/* AI attack command dispatcher.
 *
 * r7 points to an AI attack variable block; the byte at
 * oAIAttackVars_HitElement is a raw byte offset into the handler table at
 * off_80FD5C0. The selected handler is entered with the dispatcher's live
 * register state (r0 = command byte, r1 = handler address, the caller's
 * r3/r5/r6/r7/r10 untouched, SP shifted down by the push {r7,lr}) and
 * returns straight through the dispatcher's pop {r7,pc} to the dispatcher's
 * caller, so this behaves as a tail call that additionally restores r7.
 * Everything the caller sees afterwards (r1/r5/r8-r12, flags) is whatever
 * the handler left in the guest register file. */

/* Selectors of off_80FD5C0 (a byte offset; the ROM words, in order: 0x080fd5d9, 0x080fd639, 0x080fd665, 0x080fd683, 0x080fd6a7, 0x080fd6f5). */
enum {
    RUN_AI_ATTACK_CHOOSE_PANEL_AND_RESERVE_80FD5D8 = 0,
    RUN_AI_ATTACK_TICK_WINDUP_AND_COMMIT_PANEL_80FD638 = 4,
    RUN_AI_ATTACK_TICK_STEP_TIMER_RESUME_MOVE_80FD664 = 8,
    RUN_AI_ATTACK_ARM_HIT_AFTER_TIMER_STEP_80FD682 = 12,
    RUN_AI_ATTACK_WINDUP_AND_FIRE_AT_FRONT_PANEL_80FD6A6 = 16,
    RUN_AI_ATTACK_RUN_DURATION_THEN_EXIT_80FD6F4 = 20,
};

/* Typed body: pick the handler for the command byte and run it. */
static void dispatch_ai_attack(AIAttackVars *vars, u32 collisionAddress, BattleObject *object) {
    u32 cmd = vars->AttackStep;
    /* The table is indexed by the raw byte value, not by entry number. */
    switch (cmd) {
    case RUN_AI_ATTACK_CHOOSE_PANEL_AND_RESERVE_80FD5D8:
        choose_and_reserve_panel(object, vars);
        break;
    case RUN_AI_ATTACK_TICK_WINDUP_AND_COMMIT_PANEL_80FD638:
        advance_attack_step_aiAttack_tickWindupAndCommitPanel_80FD638(vars, object);
        break;
    case RUN_AI_ATTACK_TICK_STEP_TIMER_RESUME_MOVE_80FD664:
        attack_step_timer_tick(vars, object);
        break;
    case RUN_AI_ATTACK_ARM_HIT_AFTER_TIMER_STEP_80FD682:
        update_attack_step_aiAttack_armHitAfterTimerStep_80FD682(object, vars);
        break;
    case RUN_AI_ATTACK_WINDUP_AND_FIRE_AT_FRONT_PANEL_80FD6A6:
        ai_attack_step_aiAttack_windupAndFireAtFrontPanel_80FD6A6(0, collisionAddress, object, vars);
        break;
    case RUN_AI_ATTACK_RUN_DURATION_THEN_EXIT_80FD6F4:
        tick_attack_step_sub_80FD6F4(object, vars);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf711b500) */
        break;
    }
}

Next aiAttack_dispatchCommandHandler_80FD5AE(void) {
    u32 saved_r5 = R5;
    dispatch_ai_attack(G(AIAttackVars, R7), R3, G(BattleObject, R5));
    R5 = saved_r5; /* a handler may work on another object; the caller goes on with its own */
    RETURN_TO_CALLER();
}

/* ── aiAttack_choosePanelAndReserve_80FD5D8 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Give up on this attack step: mark the attack as failed and leave the attack state. */
static void abandon_attack(BattleObject *object, AIAttackVars *attackVars) {
    attackVars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

/* Try to pick a panel for the AI attack, reserve it and start the attack. */
void choose_and_reserve_panel(BattleObject *object, AIAttackVars *attackVars) {
    /* Only continue if the object is allowed to move. */
    if (!object_can_move(object)) {
        abandon_attack(object, attackVars);
        return;
    }

    /* The alliance selects the pair of panel flag masks given to the panel chooser. */
    const Rec_byte_80FD628 *panelMasks = &byte_80FD628[object->Alliance];

    AiPanelPosition panel =
        choose_ai_target_panel((uintptr_t)attackVars->TargetObjectPtr, attackVars->PanelChooseCallback,
                               panelMasks->unk_00, panelMasks->unk_04, object, attackVars);

    /* No panel was chosen: give up. */
    if (panel.x == 0) {
        abandon_attack(object, attackVars);
        return;
    }

    /* Remember the chosen panel and reserve it. */
    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    /* Start the attack animation and timers. */
    object->CurAnim = CUR_ANIM_DESPAWN;
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->AttackSucceeded = 1;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* aiAttack_choosePanelAndReserve_80FD5D8 */
Next aiAttack_choosePanelAndReserve_80FD5D8(void) {
    choose_and_reserve_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickWindupAndCommitPanel_80FD638 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_80FD638(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80FD638(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Count down the attack's step timer. While it stays positive, do nothing.
 * When it reaches zero, snap the object onto its future panel, reserve and
 * update the panels, then reset the timer to 4 and set the attack step to 8.
 * The original stores AttackStep at [r7,#oAIAttackVars_HitElement]; the old
 * translation omitted the offset, so this uses the offset from the assembly. */
CollisionPanelsResult advance_attack_step_aiAttack_tickWindupAndCommitPanel_80FD638(AIAttackVars *attackVars,
                                                                                    BattleObject *object) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return panels;
    }

    object->CurAnim = CUR_ANIM_ANIM_WAIT;

    u32 futureX = object->FuturePanelX;
    u32 futureY = object->FuturePanelY;
    object->PanelX = futureX;
    object->PanelY = futureY;

    call_object_removePanelReserve_sub_80FD638(futureX, futureY, (uintptr_t)object);
    call_object_setCoordinatesFromPanels_sub_80FD638(object);
    panels = update_collision_panels_object_updateCollisionPanels(object);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    return panels;
}

Next aiAttack_tickWindupAndCommitPanel_80FD638(void) {
    CollisionPanelsResult panels =
        advance_attack_step_aiAttack_tickWindupAndCommitPanel_80FD638(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickStepTimerResumeMove_80FD664 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_80FD664(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_80FD664(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

enum { ATTACK_STEP_FLAG_TO_CLEAR_aiAttack_tickStepTimerResumeMove_80FD664 = 0x40, ATTACK_STATE_AFTER_STEP_TIMER = 0xC };

/* Resume movement when the attack step timer expires, and move the attack on to its next state. */
void attack_step_timer_tick(AIAttackVars *attack_vars, BattleObject *object) {
    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    call_object_clearFlag_sub_80FD664(ATTACK_STEP_FLAG_TO_CLEAR_aiAttack_tickStepTimerResumeMove_80FD664, object);
    call_object_setFlag1_sub_80FD664(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* Set the new state and clear the byte after it with one halfword store. */
    u16 state_and_next_byte = ATTACK_STATE_AFTER_STEP_TIMER;
    __builtin_memcpy(&attack_vars->AttackStep, &state_and_next_byte, sizeof(state_and_next_byte));
}

Next aiAttack_tickStepTimerResumeMove_80FD664(void) {
    attack_step_timer_tick(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_armHitAfterTimerStep_80FD682 ── */
/* Attack-step sequencing for the AI attack. Element 0 means "not started": switch to the
 * attacking element, stop the owner's animation, and arm a 30-frame step timer. Otherwise
 * count the timer down, and once it runs out, arm the attack step. */
#define ATTACK_ELEMENT_IDLE 0x00
#define ATTACK_TIMER_FRAMES 0x1E
#define ATTACK_STEP_ARMED   0x10

void update_attack_step_aiAttack_armHitAfterTimerStep_80FD682(BattleObject *battleObject, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == ATTACK_ELEMENT_IDLE) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = 0;
        attackVars->StepTimer = ATTACK_TIMER_FRAMES;
        return;
    }

    /* The timer is a zero-extended halfword; the signed "greater than" test is made on
     * the decremented value before it is stored back into the 16-bit field. */
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    /* Arming the attack step is one 16-bit store over AttackStep and the byte after it,
     * so the step-initialized flag is cleared as well. Written as the two byte stores it is. */
    attackVars->AttackStep = ATTACK_STEP_ARMED;
    attackVars->StepInitialized = 0;
}

/* aiAttack_armHitAfterTimerStep_80FD682(r5 = battle object, r7 = AI attack vars); no register outputs. */
Next aiAttack_armHitAfterTimerStep_80FD682(void) {
    update_attack_step_aiAttack_armHitAfterTimerStep_80FD682(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupAndFireAtFrontPanel_80FD6A6 ── */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80FD6A6(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6
spawn_panel_object_battleObject_spawnProjectileAtPanel_80C81A6(u32 panelX, u32 panelY, u32 element, u32 arg3, u32 arg4,
                                                               BattleObject *sourceObj, u32 damage);

enum {
    COUNTER_WINDOW_TIME = 0x12, /* counter time set when the windup starts */
    ATTACK_PARAM_SHIFT = 8      /* position of the per-variant byte in the attack parameters */
};

/* AI attack step machine for a battle object.
 * First tick: begin the windup (attack animation, counter time, step timer).
 * Later ticks: count the step timer down.
 * Timer expired: fire at the panel directly in front of the object.
 * byte_80FD6F0 holds {0xE, 0xC, 0xA, 0x8}, indexed by the attack variant. */
PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6 ai_attack_step_aiAttack_windupAndFireAtFrontPanel_80FD6A6(
    u32 incomingValue, u32 collisionAddress, BattleObject *obj, AIAttackVars *attackVars) {
    /* First tick: begin the windup. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_ATTACK_START;
        CounterResult counter = set_counter_time(COUNTER_WINDOW_TIME, obj, collisionAddress);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_CHARGE_FIRE;
        return (PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6){
            counter.actor_type_or_mask, counter.collision_address, (uintptr_t)obj};
    }

    /* Windup still running. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return (PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6){incomingValue, collisionAddress,
                                                                              (uintptr_t)obj};
    }

    /* Timer expired: the low byte is the variant, the next byte comes from the table. */
    u32 variant = attackVars->AttackVariant;
    u32 attackParams = variant | (byte_80FD6F0[variant] << ATTACK_PARAM_SHIFT);

    /* Spawn the hit on the panel in front of the object. */
    u32 targetX = call_object_getFrontDirection_sub_80FD6A6(obj) + obj->PanelX;
    PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6 spawned =
        spawn_panel_object_battleObject_spawnProjectileAtPanel_80C81A6(
            targetX, obj->PanelY, attackVars->HitElementFlags, collisionAddress, attackParams, obj,
            attackVars->DamageAndExtraDamage);

    /* Move on to the recovery countdown. */
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;

    return spawned;
}

Next aiAttack_windupAndFireAtFrontPanel_80FD6A6(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R6 = G(AIAttackVars, R7)->DamageAndExtraDamage; /* the projectile spawn takes its damage here */
    PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6 res =
        ai_attack_step_aiAttack_windupAndFireAtFrontPanel_80FD6A6(R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runDurationThenExit_80FD6F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Advance the attack's step timer. On the first frame of an attack (StepInitialized
 * is 0) mark it as active and load the duration. Afterwards count the timer down,
 * and when it runs out clear the battle object's animation and leave the attack state. */
ExitAttackResult tick_attack_step_sub_80FD6F4(BattleObject *battleObj, AIAttackVars *aiVars) {
    if (aiVars->StepInitialized == 0) {
        aiVars->StepInitialized = AI_STEP_INITIALIZED;
        aiVars->StepTimer = aiVars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    s32 stepTimer = aiVars->StepTimer - 1;
    aiVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return ATTACK_GOES_ON;
    }

    battleObj->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(battleObj);
}

Next aiAttack_runDurationThenExit_80FD6F4(void) {
    ExitAttackResult result = tick_attack_step_sub_80FD6F4(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchCurrentStep_80FD718 ── */
void ai_attack_select_panel(BattleObject *obj, AIAttackVars *ai_vars);
u32 update_attack_step_timer(BattleObject *battle_object, AIAttackVars *attack_vars, CollisionPanelsResult *panels);
u32 tick_attack_step_timer(AIAttackVars *attack_vars, BattleObject *object, u32 previous_result);
void tick_boost_step(BattleObject *obj, AIAttackVars *attack, u32 highlight_result);
void ai_attack_charge_step_tick(BattleObject *battleObj, AIAttackVars *aiVars, u32 highlightResult);
void ai_attack_step_sub_80FD852(BattleObject *battle_object, AIAttackVars *attack_vars, u32 previous_collision_address);
ExitAttackResult tick_attack_state(BattleObject *battle_object, AIAttackVars *attack_vars);

/* AttackStep values (byte offsets into the handler table) */
enum {
    SLIDE_ATTACK_SELECT_PANEL = 0,
    SLIDE_ATTACK_COMMIT = 4,
    SLIDE_ATTACK_TIMER = 8,
    SLIDE_ATTACK_BOOST = 0xC,
    SLIDE_ATTACK_CHARGE = 0x10,
    SLIDE_ATTACK_WIND_UP = 0x14,
    SLIDE_ATTACK_DURATION = 0x18
};

/* Runs the current step of an attack that slides to a panel, charges and strikes. */
static void dispatch_slide_attack_step(BattleObject *object, AIAttackVars *vars) {
    switch (vars->AttackStep) {
    case SLIDE_ATTACK_SELECT_PANEL:
        ai_attack_select_panel(object, vars);
        break;
    case SLIDE_ATTACK_COMMIT: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        update_attack_step_timer(object, vars, &panels);
        break;
    }
    case SLIDE_ATTACK_TIMER:
        tick_attack_step_timer(vars, object, 0);
        break;
    case SLIDE_ATTACK_BOOST:
        tick_boost_step(object, vars, 0);
        break;
    case SLIDE_ATTACK_CHARGE:
        ai_attack_charge_step_tick(object, vars, 0);
        break;
    case SLIDE_ATTACK_WIND_UP:
        ai_attack_step_sub_80FD852(object, vars, 0);
        break;
    case SLIDE_ATTACK_DURATION:
        tick_attack_state(object, vars);
        break;
    default: /* past the handler table */
        break;
    }
}

/* aiAttack_dispatchCurrentStep_80FD718(r5 = battle object), r7 = AI attack vars */
Next aiAttack_dispatchCurrentStep_80FD718(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    dispatch_slide_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_selectPanelAndStartSlide_80FD748 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* AI attack panel selection for an enemy object.
 * If the object can move, ask the attack's panel chooser for a destination
 * (with the panel flags for its alliance), reserve that panel, lock sliding
 * and start the slide animation.  If the object cannot move or no panel is
 * found, mark the attack as failed and exit the attack state. */
void ai_attack_select_panel(BattleObject *obj, AIAttackVars *ai_vars) {
    if (!object_can_move(obj)) {
        ai_vars->AttackSucceeded = 0;
        exit_attack_state_object_exitAttackState(obj);
        return;
    }

    /* The alliance selects the required and excluded panel flags */
    const Rec_byte_80FD798 *panel_flags = &byte_80FD798[obj->Alliance];
    u32 required_flags = panel_flags->unk_00;
    u32 excluded_flags = panel_flags->unk_04;
    BattleObject *target = ai_vars->TargetObjectPtr;
    u32 chooser = ai_vars->PanelChooseCallback;

    AiPanelPosition panel =
        choose_ai_target_panel((uintptr_t)target, chooser, required_flags, excluded_flags, obj, ai_vars);

    if (panel.x == 0) {
        ai_vars->AttackSucceeded = 0;
        exit_attack_state_object_exitAttackState(obj);
        return;
    }

    /* Commit the chosen panel and lock the object into slide state */
    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    obj->CurAnim = CUR_ANIM_DESPAWN; /* slide animation */
    ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    ai_vars->AttackSucceeded = 1;
    ai_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* aiAttack_selectPanelAndStartSlide_80FD748(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_selectPanelAndStartSlide_80FD748(void) {
    ai_attack_select_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttackObject_commitApproach_80FD7A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_aiAttackObject_commitApproach_80FD7A8(u32 gridX, u32 gridY,
                                                                                        u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttackObject_commitApproach_80FD7A8(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Reload value for the step timer after each action step. */
#define ATTACK_STEP_TIMER_RELOAD 4
/* Value written to the attack step field once the step fires. */
#define ATTACK_STEP_ARMED 8
/* CurAnim value for the attack animation. */
#define BATTLE_ANIM_ATTACK 3

/* Count down the attack step timer. When it reaches zero, snap the object to its
 * queued panel, reserve that panel, refresh its coordinates and collision, then
 * reload the timer and arm the attack step. Otherwise do nothing.
 * Returns the battle object's address, which the caller writes back unchanged. */
u32 update_attack_step_timer(BattleObject *battle_object, AIAttackVars *attack_vars, CollisionPanelsResult *panels) {
    BattleObject *battle_object_addr = battle_object;

    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return (uintptr_t)battle_object_addr;
    }

    battle_object->CurAnim = BATTLE_ANIM_ATTACK;

    u32 future_x = battle_object->FuturePanelX;
    u32 future_y = battle_object->FuturePanelY;
    battle_object->PanelX = future_x;
    battle_object->PanelY = future_y;

    call_object_removePanelReserve_aiAttackObject_commitApproach_80FD7A8(future_x, future_y,
                                                                         (uintptr_t)battle_object_addr);
    call_object_setCoordinatesFromPanels_aiAttackObject_commitApproach_80FD7A8(battle_object_addr);
    *panels = update_collision_panels_object_updateCollisionPanels(battle_object_addr);

    attack_vars->StepTimer = ATTACK_STEP_TIMER_RELOAD;
    /* The original arms the attack step with one halfword store: the element byte
     * at AttackStep, then zero in StepInitialized (little-endian, same bytes). */
    attack_vars->AttackStep = ATTACK_STEP_ARMED;
    attack_vars->StepInitialized = 0;
    return (uintptr_t)battle_object_addr;
}

/* aiAttackObject_commitApproach_80FD7A8: takes the battle object and the AI attack vars.
 * The battle object's address is written back unchanged. */
Next aiAttackObject_commitApproach_80FD7A8(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    R5 = update_attack_step_timer(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickStepTimerAndFinish_80FD7D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_80FD7D4(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_sub_80FD7D4(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum { ATTACK_STEP_FLAG_TO_CLEAR = 0x40 };

u32 tick_attack_step_timer(AIAttackVars *attack_vars, BattleObject *object, u32 previous_result) {
    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;

    if (remaining > 0) {
        return previous_result;
    }

    call_object_clearFlag_sub_80FD7D4(ATTACK_STEP_FLAG_TO_CLEAR, object);
    u32 result = call_object_setFlag1_sub_80FD7D4(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* Reset AttackStep and StepInitialized together in one halfword store. */
    const u16 elements = AI_ATTACK_STEP_INTRO;
    __builtin_memcpy(&attack_vars->AttackStep, &elements, sizeof elements);
    return result;
}

Next aiAttack_tickStepTimerAndFinish_80FD7D4(void) {
    tick_attack_step_timer(G(AIAttackVars, R7), G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_boostStepTick_80FD7F2 ── */
u32 highlight_front_panels_last(BattleObject *object_addr, s32 last_step);

/* Highlight the panels ahead of the attacker during the boost countdown. */
void tick_boost_step(BattleObject *obj, AIAttackVars *attack, u32 highlight_result) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;
        attack->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        return;
    }

    if ((attack->StepTimer & AI_ATTACK_STEP_TIMER_TELEGRAPH) == 0) {
        highlight_result = highlight_front_panels_last(obj, attack->AttackBoost2);
    }

    /* Test the countdown before truncating a possible underflow. */
    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining <= 0) {
        /* The move step replaces both AttackStep and StepInitialized together. */
        const u16 move = AI_ATTACK_STEP_MOVE;
        __builtin_memcpy(attack, &move, sizeof(move));
    }
}

Next aiAttack_boostStepTick_80FD7F2(void) {
    tick_boost_step(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_chargeStepTick_80FD822 ── */
u32 highlight_front_panels_last(BattleObject *object_addr, s32 last_step);

/* Start the charge, then flash the targeted panel row until the timer expires. */
void ai_attack_charge_step_tick(BattleObject *battleObj, AIAttackVars *aiVars, u32 highlightResult) {
    if (aiVars->StepInitialized == 0) {
        aiVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_CHARGE_HOLD;
        aiVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        return;
    }

    if ((aiVars->StepTimer & AI_ATTACK_STEP_TIMER_TELEGRAPH) == 0) {
        highlightResult = highlight_front_panels_last(battleObj, aiVars->AttackBoost2);
    }

    s32 remaining = aiVars->StepTimer - 1;
    aiVars->StepTimer = remaining;
    if (remaining <= 0) {
        /* Set AttackStep and clear StepInitialized in one halfword store. */
        const u16 countdown = AI_ATTACK_STEP_COUNTDOWN;
        __builtin_memcpy(&aiVars->AttackStep, &countdown, sizeof(countdown));
    }
}

/* The panel highlight's results are passed back to the caller. */
Next aiAttack_chargeStepTick_80FD822(void) {
    ai_attack_charge_step_tick(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_windUpTick_80FD852 ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
PanelHitSpawnResult spawn_panel_object_sub_80C82A8(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                   u32 counter_disabler, BattleObject *related_obj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    WINDUP_COUNTER_TIME_aiAttack_windUpTick_80FD852 =
        0x18,                   /* counter time armed on the attacker when the wind-up starts */
    WINDUP_ATTACK_SOUND = 0x17E /* sound effect played once the hit has been spawned */
};

/* One frame of the AI attack's wind-up.
 * First run (StepInitialized == 0): arm the counter time, play the wind-up
 * animation, spawn the panel hit, play the sound and load StepTimer from the
 * per-variant byte table.
 * Later runs: count StepTimer down and advance the step once it runs out. */
void ai_attack_step_sub_80FD852(BattleObject *battle_object, AIAttackVars *attack_vars,
                                u32 previous_collision_address) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        CounterResult counter = set_counter_time(WINDUP_COUNTER_TIME_aiAttack_windUpTick_80FD852, battle_object,
                                                 previous_collision_address);
        battle_object->CurAnim = CUR_ANIM_WINDUP;

        /* Pack the variant, its table byte and the boost into one spawn argument. */
        u32 variant = attack_vars->AttackVariant;
        u32 windup_frames = dword_80FD8AC[variant];
        u32 boost = attack_vars->AttackBoost2;
        u32 spawn_params = variant | (windup_frames << 8) | (boost << 16);

        /* The collision data address left by the counter call goes in as the spawn Z. */
        PanelHitSpawnResult hit = spawn_panel_object_sub_80C82A8(
            battle_object->PanelX, battle_object->PanelY, attack_vars->HitElementFlags, counter.collision_address,
            spawn_params, attack_vars->DamageAndExtraDamage, battle_object);

        play_sound_effect(WINDUP_ATTACK_SOUND, hit.header_flags);

        /* Re-read the variant: the calls above may have changed memory. */
        attack_vars->StepTimer = dword_80FD8AC[attack_vars->AttackVariant];
        return;
    }

    /* Countdown: decrement StepTimer, and mark the hit when it runs out. */
    s32 step_timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = step_timer;
    if (step_timer <= 0) {
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
    }
}

/* aiAttack_windUpTick_80FD852: thin adapter. */
Next aiAttack_windUpTick_80FD852(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    ai_attack_step_sub_80FD852(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runDurationTick_80FD8B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Attack-state tick for a battle object. The first call sets the attack's element to 4, stops the current
 * animation, and loads the step timer from the attack duration. */
ExitAttackResult tick_attack_state(BattleObject *battle_object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        /* First tick: start the attack and load its duration. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_object->CurAnim = 0;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    /* Count the step timer down. The signed result matches the original's bgt test. */
    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    if (remaining > 0) {
        return ATTACK_GOES_ON;
    }

    /* Timer expired: leave the attack state. */
    return exit_attack_state_object_exitAttackState(battle_object);
}

Next aiAttack_runDurationTick_80FD8B0(void) {
    ExitAttackResult result = tick_attack_state(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackRunHitElementPhase_80FD8D4 ── */
/* the handlers of off_80FD8E8 (typed functions, called directly) */
void choose_future_panel_and_start_move(BattleObject *object, AIAttackVars *attack_vars);
CollisionPanelsResult commit_future_panel_move(BattleObject *battleObject, AIAttackVars *attackVars);
void attack_timer_tick_ai_attackTimerExpired(BattleObject *object, AIAttackVars *attackVars);
void advance_attack_step_sub_80FD9AA(BattleObject *obj, AIAttackVars *attack);
void attack_step_timer(u32 x, u32 y, u32 z, BattleObject *obj, AIAttackVars *attack);
void attack_step_element4(BattleObject *obj, AIAttackVars *attack);
ExitAttackResult attack_wait_update(BattleObject *object, AIAttackVars *attackVars);
/* Selectors of off_80FD8E8 (a byte offset; the ROM words, in order: 0x080fd905, 0x080fd961, 0x080fd98d, 0x080fd9ab, 0x080fd9cf, 0x080fda0f, 0x080fda3f). */
enum {
    RUN_AI_ATTACK_CHOOSE_FUTURE_PANEL_AND_START_MOVE_80FD904 = 0,
    RUN_AI_ATTACK_COMMIT_FUTURE_PANEL_MOVE_80FD960 = 4,
    RUN_AI_ATTACK_TIMER_EXPIRED = 8,
    RUN_BATTLE_ATTACK_WAIT20_THEN_SET_PHASE10_80FD9AA = 12,
    RUN_AI_ATTACK_STEP_SPAWN_LINKED_AND_WAIT_80FD9CE = 16,
    RUN_AI_ATTACK_STEP_ELEMENT4 = 20,
    RUN_AI_ATTACK_WAIT_UPDATE = 24,
};

/* Run the current AI attack phase. AttackStep is a byte offset into the handler table. */
static void dispatch_attack_step_handler_sub_80FD8D4(AIAttackVars *attackVars, BattleObject *object, u32 y, u32 z) {
    u32 hitElement = attackVars->AttackStep;
    switch (hitElement) {
    case RUN_AI_ATTACK_CHOOSE_FUTURE_PANEL_AND_START_MOVE_80FD904:
        choose_future_panel_and_start_move(object, attackVars);
        break;
    case RUN_AI_ATTACK_COMMIT_FUTURE_PANEL_MOVE_80FD960:
        commit_future_panel_move(object, attackVars);
        break;
    case RUN_AI_ATTACK_TIMER_EXPIRED:
        attack_timer_tick_ai_attackTimerExpired(object, attackVars);
        break;
    case RUN_BATTLE_ATTACK_WAIT20_THEN_SET_PHASE10_80FD9AA:
        advance_attack_step_sub_80FD9AA(object, attackVars);
        break;
    case RUN_AI_ATTACK_STEP_SPAWN_LINKED_AND_WAIT_80FD9CE:
        /* attack_step_timer takes the handler's address, which the original leaves in its register */
        attack_step_timer(off_80FD8E8[RUN_AI_ATTACK_STEP_SPAWN_LINKED_AND_WAIT_80FD9CE / sizeof(*off_80FD8E8)], y, z,
                          object, attackVars);
        break;
    case RUN_AI_ATTACK_STEP_ELEMENT4:
        attack_step_element4(object, attackVars);
        break;
    case RUN_AI_ATTACK_WAIT_UPDATE:
        attack_wait_update(object, attackVars);
        break;
    default: /* out of domain: byte offset 28 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf710b500) */
        break;
    }
}

Next ai_attackRunHitElementPhase_80FD8D4(void) {
    u32 saved_r5 = R5;
    u32 attackVars = R7;
    u32 returnAddress = LR;
    dispatch_attack_step_handler_sub_80FD8D4(G(AIAttackVars, attackVars), G(BattleObject, R5), R2, R3);
    R7 = attackVars;
    LR = returnAddress;
    R5 = saved_r5; /* a handler may work on another object; the caller goes on with its own */
    RETURN_TO_CALLER();
}

/* ── aiAttack_chooseFuturePanelAndStartMove_80FD904 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* aiAttack_chooseFuturePanelAndStartMove_80FD904: 080FD904-080FD960 THUMB.
 * Picks the panel the object will move to next. If the object can move and the
 * panel-choice callback returns a panel, it reserves that panel and starts the
 * move. Otherwise it clears AttackSucceeded and exits the attack state. */

/* Looks up this alliance's table row, calls the attack's panel-choice callback
 * with the row's two words, and returns true if it chose a panel (nonzero
 * panel X). */
static bool choose_future_panel(BattleObject *object, AIAttackVars *attack_vars, AiPanelPosition *panel) {
    Rec_byte_80FD950 *table_entry = &byte_80FD950[object->Alliance];
    u32 word0 = table_entry->unk_00;
    u32 word1 = table_entry->unk_04;
    u32 callback = attack_vars->PanelChooseCallback;

    *panel = choose_ai_target_panel((uintptr_t)table_entry, callback, word0, word1, object, attack_vars);
    return panel->x != 0;
}

void choose_future_panel_and_start_move(BattleObject *object, AIAttackVars *attack_vars) {
    AiPanelPosition panel;

    /* Stop if the object cannot move, or if no panel was chosen. */
    if (!object_can_move(object) || !choose_future_panel(object, attack_vars, &panel)) {
        attack_vars->AttackSucceeded = 0;
        exit_attack_state_object_exitAttackState(object);
        return;
    }

    /* Reserve the chosen panel and start the move. */
    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    object->CurAnim = CUR_ANIM_DESPAWN;
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack_vars->AttackSucceeded = 1;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* Thin entry point: r5 = object, r7 = AI attack vars. */
Next aiAttack_chooseFuturePanelAndStartMove_80FD904(void) {
    choose_future_panel_and_start_move(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_commitFuturePanelMove_80FD960 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_aiAttack_commitFuturePanelMove_80FD960(u32 gridX, u32 gridY,
                                                                                         u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttack_commitFuturePanelMove_80FD960(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* aiAttack_commitFuturePanelMove_80FD960: count down the attack's step timer.
 * While the timer is still positive, only the decremented value is stored.
 * When it runs out, commit the future panel move: set the object to its wait
 * animation, move it onto its future panel, and reset the timer and attack step. */
CollisionPanelsResult commit_future_panel_move(BattleObject *battleObject, AIAttackVars *attackVars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* The timer is a signed count: it can reach zero or below, so compare as signed. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return panels;
    }

    battleObject->CurAnim = CUR_ANIM_ANIM_WAIT;

    u8 futurePanelX = battleObject->FuturePanelX;
    u8 futurePanelY = battleObject->FuturePanelY;
    battleObject->PanelX = futurePanelX;
    battleObject->PanelY = futurePanelY;

    /* The helpers take the object's guest address as a number. */
    BattleObject *objectAddr = battleObject;

    /* Release the old reservation, then refresh the panel coordinates and collision. */
    call_object_removePanelReserve_aiAttack_commitFuturePanelMove_80FD960(futurePanelX, futurePanelY,
                                                                          (uintptr_t)objectAddr);
    call_object_setCoordinatesFromPanels_aiAttack_commitFuturePanelMove_80FD960(objectAddr);
    panels = update_collision_panels_object_updateCollisionPanels(objectAddr);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
    /* The original stores a halfword at AttackStep, so the byte after it (StepInitialized) is cleared too. */
    attackVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attackVars->StepInitialized = 0;

    return panels;
}

/* aiAttack_commitFuturePanelMove_80FD960: no results are computed here; the
 * output values are left as the helpers and the early return leave them. */
Next aiAttack_commitFuturePanelMove_80FD960(void) {
    CollisionPanelsResult panels = commit_future_panel_move(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackTimerExpired ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_attackTimerExpired(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackTimerExpired(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum {
    ATTACK_EXPIRY_CLEAR_FLAG = 0x40,
    /* AI_ATTACK_STEP_INTRO describes an attack phase, not an element. */
    ATTACK_HIT_ELEMENT_RANDOM = 0xC
};

/* Count down the attack step timer and resume movement on expiry. */
void attack_timer_tick_ai_attackTimerExpired(BattleObject *object, AIAttackVars *attackVars) {
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;

    if (remaining > 0) {
        return;
    }

    call_object_clearFlag_ai_attackTimerExpired(ATTACK_EXPIRY_CLEAR_FLAG, object);
    call_object_setFlag1_ai_attackTimerExpired(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* The halfword write sets AttackStep to Random and clears StepInitialized. */
    const u16 elements = ATTACK_HIT_ELEMENT_RANDOM;
    __builtin_memcpy(attackVars, &elements, sizeof(elements));
}

Next ai_attackTimerExpired(void) {
    attack_timer_tick_ai_attackTimerExpired(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_attackWait20ThenSetPhase10_80FD9AA ── */
/* One step of the attack state machine. First call (element still 0): switch the element
 * to 4, reset the battle object's animation, and arm the step timer to 0x14 frames.
 * Later calls: count the timer down, and when it reaches zero or below, set AttackStep to 0x10. */
void advance_attack_step_sub_80FD9AA(BattleObject *obj, AIAttackVars *attack) {
    u8 element = attack->StepInitialized;

    if (element == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;
        attack->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        return;
    }

    /* Timer is a 16-bit value; the decrement is done at 32 bits, so a zero timer
     * becomes -1 and counts as expired. */
    u32 timer = (u32)attack->StepTimer - 1;
    attack->StepTimer = timer;
    if ((s32)timer > 0) {
        return;
    }

    attack->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
}

/* battle_attackWait20ThenSetPhase10_80FD9AA(r5 = battle object, r7 = AI attack vars); no results, flags not used by callers. */
Next battle_attackWait20ThenSetPhase10_80FD9AA(void) {
    advance_attack_step_sub_80FD9AA(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepSpawnLinkedAndWait_80FD9CE ── */
u32 spawn_child_effect(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    ANIM_ATTACK_RELEASE_sub_80FD9CE = 0x0C, /* animation shown when the step timer reaches the cycle count */
    COUNTER_TIME_FRAMES = 0x12,             /* counter time given to the attacker when the attack is armed */
    STEP_TIMER_EXTRA_FRAMES = 9             /* added to the cycle count to start the step timer */
};

/* What the attack step leaves behind for its caller. */

/* Arms the attack on its first step, otherwise counts the step timer down.
 * First step (StepInitialized == 0): set the element, switch to the start animation, spawn the
 * linked object, set the counter time, and load the step timer from the cycle count.
 * Later steps: when the timer reaches the cycle count, switch to the release animation.
 * Otherwise, when it is <= 0 (signed), move the attack on to its next phase. */
void attack_step_timer(u32 x, u32 y, u32 z, BattleObject *obj, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        /* Arm the attack and play the start animation. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_DELAY;

        /* The spawn takes the boost as a halfword. */
        u32 boost = *(const u16 *)&attack->AttackBoost2;
        spawn_child_effect(x, y, z, boost, obj);
        /* The last argument is kept only when no counter time is written. */
        set_counter_time(COUNTER_TIME_FRAMES, obj, z);

        attack->StepTimer = attack->TimerOrCycles + STEP_TIMER_EXTRA_FRAMES;

        return;
    }

    /* Count the step timer down. The 32-bit result is compared signed,
     * so it can go negative. */
    s32 timer = attack->StepTimer - 1;
    s32 cycles = attack->TimerOrCycles;
    attack->StepTimer = timer;

    /* No calls on this path: the cycle count is handed back, the last argument passes through. */

    if (timer == cycles) {
        obj->CurAnim = ANIM_ATTACK_RELEASE_sub_80FD9CE;
    } else if (timer <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    }
}

/* The original leaves r4 and r5 as they were on entry, so both are restored here after the calls. */
Next aiAttack_stepSpawnLinkedAndWait_80FD9CE(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    attack_step_timer(R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepElement4 ── */
SpawnObject21Result fire_attack_volley(BattleObject *attacker, AIAttackVars *vars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ANIM_ELEMENT_ATTACK = 0x0B,
    ELEMENT_STEP_FRAMES = 9,
    SOUND_ELEMENT_VOLLEY = 0x17F,
    ATTACK_STEP_FIRE_ai_attackStepElement4 = 0x18
};

void attack_step_element4(BattleObject *obj, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = ANIM_ELEMENT_ATTACK;
        attack->StepTimer = ELEMENT_STEP_FRAMES;
        return;
    }

    /* An already expired timer also fires the volley. */
    s32 framesLeft = attack->StepTimer - 1;
    attack->StepTimer = framesLeft;
    if (framesLeft > 0) {
        return;
    }

    SpawnObject21Result lastSpawn = fire_attack_volley(obj, attack);
    play_sound_effect(SOUND_ELEMENT_VOLLEY, lastSpawn.panelXOrFlag);

    /* Set AttackStep and clear StepInitialized in one halfword store. */
    u16 hitElement = ATTACK_STEP_FIRE_ai_attackStepElement4;
    __builtin_memcpy(&attack->AttackStep, &hitElement, sizeof(hitElement));
}

Next ai_attackStepElement4(void) {
    attack_step_element4(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackWaitUpdate: one frame of an attack's wait step.
 * First frame (element not yet set): switch to the wait step and load its duration.
 * Later frames: count the timer down. When it reaches zero, clear the object's
 * current animation and leave the attack state. */
ExitAttackResult attack_wait_update(BattleObject *object, AIAttackVars *attackVars) {
    u8 element = attackVars->StepInitialized;

    if (element == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        u16 duration = attackVars->AttackDuration;
        attackVars->StepTimer = duration;
        return ATTACK_GOES_ON;
    }

    /* Signed compare, as the original's bgt: the timer is zero-extended, so 0 - 1 is negative. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return ATTACK_GOES_ON;
    }

    object->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(object);
}

Next ai_attackWaitUpdate(void) {
    ExitAttackResult result = attack_wait_update(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickRandomPanelTarget_80FDA62 ── */
u32 get_panels_in_row_filtered(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out, u32 *second_result);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
s32 scan_panels_filtered(u32 ignore_row, u32 wanted_set, u32 wanted_clear, u8 *panel_list);
/* Pick a random entry of a list of COUNT panels. Every picker below ends with this draw. */
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count) {
    BiosDivision draw = bios_divide(step_positive_rng().value, count);
    u32 panel = panels[draw.remainder];
    return (PickedPanelWithValue){panel & LISTED_PANEL_COLUMN, panel >> LISTED_PANEL_ROW_SHIFT, draw.magnitude};
}

/* Pick a random panel that passes the flags, at best outside the target's row. The object's own panel is reserved
 * for the time of the scan, so that it is not picked. Column 0: no panel passed. */
static PickedPanelWithValue pick_panel_off_target_row(BattleObject *target, u32 required, u32 forbidden,
                                                      BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    PickedPanelWithValue pick = {0, 0, 0};

    reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);
    u32 count = scan_panels_filtered(target->PanelY, required, forbidden, panels);
    if (count == 0) {
        count = get_panels_in_row_filtered(target->PanelY, required, forbidden, panels, &pick.row);
    }
    if (count != 0) {
        pick = pick_listed_panel(panels, count);
    }
    pick.last_value = release_panel_reservation(object->PanelX, object->PanelY, (uintptr_t)object).checkedIndex;
    return pick;
}

/* aiAttack_pickRandomPanelTarget_80FDA62(r0 = target, r2, r3 = panel flags, r5 = battle object) -> r0 = column,
 * r1 = row, r3 */
Next aiAttack_pickRandomPanelTarget_80FDA62(void) {
    PickedPanelWithValue pick = pick_panel_off_target_row(G(BattleObject, R0), R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── aiBlastMan_pickTargetPanel_80FDAC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_sub_80FDAC4(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);
PositiveRngResult step_positive_rng(void);

RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_80FDAC4(u32 gridX, u32 gridY, u32 reserver, u32 *checked_index) {
    *checked_index = release_panel_reservation(gridX, gridY, reserver).checkedIndex;
}

/* aiBlastMan_pickTargetPanel_80FDAC4 (bn6f 080FDAC4): reserves the battle object's own panel, picks a
 * panel from the candidates for its alliance on the target's row, then releases
 * the own-panel reservation. */

enum {
    COLUMNS_PER_ALLIANCE_aiBlastMan_pickTargetPanel_80FDAC4 = 2, /* entries of byte_80FDB80 for each alliance */
    CANDIDATE_LIST_SIZE = 0x18,                                  /* bytes available for packed candidate panels */
    CANDIDATE_COLUMN_MASK = 7,                                   /* a packed panel holds the column in its low bits */
    CANDIDATE_ROW_SHIFT = 4                                      /* and the row in its high nibble */
};

typedef struct {
    u32 panelX;
    u32 panelY;
} PickedPanel_aiBlastMan_pickTargetPanel_80FDAC4;

/* Candidate column at list index i for the battle object's alliance. */
static u32 alliance_column(BattleObject *battle, u32 i) {
    return byte_80FDB80[battle->Alliance * COLUMNS_PER_ALLIANCE_aiBlastMan_pickTargetPanel_80FDAC4 + i];
}

/* True when the object is on the target's row, in one of its alliance's candidate columns. */
static bool own_panel_listed(BattleObject *battle, BattleObject *target) {
    u32 panelX = battle->PanelX;
    u32 panelY = battle->PanelY;
    u32 i;

    if (panelY != target->PanelY) {
        return false;
    }
    for (i = 0; i < COLUMNS_PER_ALLIANCE_aiBlastMan_pickTargetPanel_80FDAC4; i++) {
        if (panelX == alliance_column(battle, i)) {
            return true;
        }
    }
    return false;
}

/* checked_index is set from the last remove_panel_reserve call. */
static PickedPanel_aiBlastMan_pickTargetPanel_80FDAC4 pick_reserved_panel(BattleObject *target, u32 wantedSet,
                                                                          u32 wantedClear, BattleObject *battle,
                                                                          u32 *checked_index) {
    PickedPanel_aiBlastMan_pickTargetPanel_80FDAC4 result;
    u8 candidates[CANDIDATE_LIST_SIZE]; /* packed column and row of each candidate */
    u32 count = 0;
    u32 i;

    call_object_reservePanel_sub_80FDAC4(battle->PanelX, battle->PanelY, (ObjectHeader *)battle);

    /* Queue each alliance column on the target's row that passes the panel check. */
    for (i = 0; i < COLUMNS_PER_ALLIANCE_aiBlastMan_pickTargetPanel_80FDAC4; i++) {
        u32 column = alliance_column(battle, i);
        u32 row = target->PanelY;

        if (check_panel_flags(column, row, wantedSet, wantedClear).result != 0) {
            candidates[count] = column | (row << CANDIDATE_ROW_SHIFT);
            count++;
        }
    }

    /* Nothing queued: gather candidates from the whole columns, unless the own panel
     * already qualifies (then it is used directly). */
    if (count == 0 && !own_panel_listed(battle, target)) {
        for (i = 0; i < COLUMNS_PER_ALLIANCE_aiBlastMan_pickTargetPanel_80FDAC4; i++) {
            u32 column = alliance_column(battle, i);

            count += scan_panel_column(column, &candidates[count], wantedSet, wantedClear).count;
        }
    }

    if (count == 0) {
        /* No candidates: keep the object's own panel. */
        result.panelX = battle->PanelX;
        result.panelY = battle->PanelY;
    } else {
        /* Choose a random candidate. */
        u32 packedPanel = candidates[step_positive_rng().value % count];

        result.panelX = packedPanel & CANDIDATE_COLUMN_MASK;
        result.panelY = packedPanel >> CANDIDATE_ROW_SHIFT;
    }

    /* Release the reservation on the object's own panel. */
    call_object_removePanelReserve_sub_80FDAC4(battle->PanelX, battle->PanelY, (uintptr_t)battle, checked_index);

    return result;
}

Next aiBlastMan_pickTargetPanel_80FDAC4(void) {
    PickedPanel_aiBlastMan_pickTargetPanel_80FDAC4 picked =
        pick_reserved_panel(G(BattleObject, R0), R2, R3, G(BattleObject, R5), &R3);
    R0 = picked.panelX;
    R1 = picked.panelY;
    RETURN_TO_CALLER();
}

/* ── aiBlastMan_pickRowPanel_80FDB84 ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
/* Choose a panel to move to: the first one of the target's row that passes the flags, seen from the object's side,
 * or else a random other panel. If no panel passes, the object stays where it is. */
static PickedPanelWithValue pick_panel_in_target_row(BattleObject *target, u32 required, u32 forbidden,
                                                     BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    u32 row = target->PanelY;
    u32 column = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(object->Alliance, row, required,
                                                                                forbidden, 0, object)
                     .search.position;
    if (column != 0) {
        return (PickedPanelWithValue){column, row, forbidden};
    }
    u32 count = get_other_panels_filtered(required, forbidden, object, panels);
    if (count == 0) {
        return (PickedPanelWithValue){object->PanelX, object->PanelY, forbidden};
    }
    return pick_listed_panel(panels, count);
}

/* aiBlastMan_pickRowPanel_80FDB84(r0 = target, r2, r3 = panel flags, r5 = battle object) -> r0 = column, r1 = row, r3 */
Next aiBlastMan_pickRowPanel_80FDB84(void) {
    PickedPanelWithValue pick = pick_panel_in_target_row(G(BattleObject, R0), R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── battleObject_pickRandomColumnPanel_80FDBCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_sub_80FDBCC(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);
PositiveRngResult step_positive_rng(void);

RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_80FDBCC(u32 gridX, u32 gridY, u32 reserver, u32 *checked_index) {
    *checked_index = release_panel_reservation(gridX, gridY, reserver).checkedIndex;
}

enum {
    ALLIANCE_0_SEARCH_COLUMN = 1, /* column searched when the object's alliance is 0 */
    ALLIANCE_1_SEARCH_COLUMN = 6, /* column searched otherwise */
    PANEL_ID_X_MASK_battleObject_pickRandomColumnPanel_80FDBCC = 7,  /* panel ID: column in the low bits */
    PANEL_ID_Y_SHIFT_battleObject_pickRandomColumnPanel_80FDBCC = 4, /* panel ID: row in the high nibble */
    PANEL_LIST_CAPACITY_battleObject_pickRandomColumnPanel_80FDBCC = 0x18,
};

/* Stack scratch of the picker, layout as this function uses it: the panel filter, then the found panel IDs. */
typedef struct {
    u32 wanted_set;
    u32 wanted_clear;
    u8 panel_ids[PANEL_LIST_CAPACITY_battleObject_pickRandomColumnPanel_80FDBCC];
} PickColumnPanelFrame;

/* Result of choose_column_panel: the chosen panel. */
struct PanelChoice_sub_80FDBCC {
    u32 x;
    u32 y;
};

/* Reserves the object's panel, picks one panel from the column search (a random
 * found panel; if none were found, the object's row, with its column only if it
 * is the searched one, else 0), then releases the reservation.
 * checked_index is set from the last remove_panel_reserve call. */
static struct PanelChoice_sub_80FDBCC choose_column_panel(PickColumnPanelFrame *frame, BattleObject *object,
                                                          u32 wanted_set, u32 wanted_clear, u32 *checked_index) {
    u32 column;
    PanelColumnScan found;
    struct PanelChoice_sub_80FDBCC choice;

    frame->wanted_set = wanted_set;
    frame->wanted_clear = wanted_clear;

    call_object_reservePanel_sub_80FDBCC(object->PanelX, object->PanelY, (ObjectHeader *)object);

    column = ALLIANCE_0_SEARCH_COLUMN;
    if (object->Alliance != 0) {
        column = ALLIANCE_1_SEARCH_COLUMN;
    }

    found = scan_panel_column(column, frame->panel_ids, frame->wanted_set, frame->wanted_clear);

    if (found.count != 0) {
        /* random pick among the found panels */
        PositiveRngResult roll = step_positive_rng();
        u8 panel_id = frame->panel_ids[roll.value % found.count];
        choice.x = panel_id & PANEL_ID_X_MASK_battleObject_pickRandomColumnPanel_80FDBCC;
        choice.y = panel_id >> PANEL_ID_Y_SHIFT_battleObject_pickRandomColumnPanel_80FDBCC;
    } else if (object->PanelX == column) {
        /* nothing found and the object stands in the searched column: use its own panel */
        choice.x = object->PanelX;
        choice.y = object->PanelY;
    } else {
        choice.x = 0;
        choice.y = object->PanelY;
    }

    call_object_removePanelReserve_sub_80FDBCC(object->PanelX, object->PanelY, (uintptr_t)object, checked_index);
    return choice;
}

/* battleObject_pickRandomColumnPanel_80FDBCC: panel choice returned in r0 r1.
 * The original's push {r4,r6,r7,lr} / pop is not reproduced, but SP is lowered by the
 * same 0x30 in total so the panel list lands at the same guest address. The original
 * pops r4, r6, r7 and lr, so those are restored here. r3 is left as the panel release
 * leaves it. */
Next battleObject_pickRandomColumnPanel_80FDBCC(void) {
    /* register form: the panel list is a guest stack buffer whose address the callees
     * receive, so SP is really lowered by 0x30 around the typed call, as the original does. */
    u32 return_address = LR, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    SP -= 0x30;
    struct PanelChoice_sub_80FDBCC choice =
        choose_column_panel(G(PickColumnPanelFrame, SP), G(BattleObject, R5), R2, R3, &R3);
    SP += 0x30;
    R0 = choice.x, R1 = choice.y;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7, LR = return_address;
    RETURN_TO_CALLER();
}

/* ── ai_attackVolley ── */
SpawnObject21Result spawn_object21(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                   BattleObject *parent, u32 damage);

enum {
    VOLLEY_HIGH_BOOST = 2,
    VOLLEY_SHORT_COUNT = 3,
    VOLLEY_LONG_COUNT = 6,
    VOLLEY_UNBOOSTED_LANE = 7,
    VOLLEY_HIGH_BOOST_LANE = 4
};

static SpawnObject21Result spawn_object21_with_damage(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                                      BattleObject *parent, u32 damage) {
    SpawnObject21Result result = spawn_object21(panelX, panelY, element, spawnArg3, spawnArg4, parent, damage);
    return result;
}

/* Spawn one shot with the attack's element, boost, difficulty and combined damage. */
static SpawnObject21Result spawn_volley_shot(u32 firstParameter, u32 secondParameter, BattleObject *attacker,
                                             AIAttackVars *vars) {
    u32 boost = vars->AttackBoost2;
    u32 element = vars->HitElementFlags;
    u32 boostBits = boost << 8;
    u32 difficulty = vars->AttackVariant;
    u32 damage;

    /* Damage and ExtraDamage are passed together as one word. */
    __builtin_memcpy(&damage, &vars->Damage, sizeof(damage));

    return spawn_object21_with_damage(firstParameter, secondParameter, element, boostBits, difficulty | boostBits,
                                      attacker, damage);
}

/* Choose the volley length once, then check the boost again for each shot.
 * Returns what the last spawn left behind. */
SpawnObject21Result fire_attack_volley(BattleObject *attacker, AIAttackVars *vars) {
    SpawnObject21Result lastSpawn = {0};

    if (vars->AttackBoost2 >= VOLLEY_HIGH_BOOST) {
        for (u32 shot = 1; shot <= VOLLEY_LONG_COUNT; shot++) {
            u32 boost = vars->AttackBoost2;
            u32 lane = boost == VOLLEY_HIGH_BOOST ? VOLLEY_HIGH_BOOST_LANE : 0;
            lastSpawn = spawn_volley_shot(shot, lane, attacker, vars);
        }
    } else {
        /* Short volleys pass the lane before the shot number. */
        for (u32 shot = 1; shot <= VOLLEY_SHORT_COUNT; shot++) {
            u32 boost = vars->AttackBoost2;
            u32 lane = boost == 0 ? VOLLEY_UNBOOSTED_LANE : 0;
            lastSpawn = spawn_volley_shot(lane, shot, attacker, vars);
        }
    }
    return lastSpawn;
}

Next ai_attackVolley(void) {
    SpawnObject21Result lastSpawn = fire_attack_volley(G(BattleObject, R5), G(AIAttackVars, R7));
    R2 = lastSpawn.panelYOrFlags;
    RETURN_TO_CALLER();
}

/* ── object_highlightFrontPanelRow_80FDCA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80FDCA4(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_sub_80FDCA4(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

/* Highlight successive panels in front of the object, always including the first. */
u32 highlight_front_panels_last(BattleObject *object_addr, s32 last_step) {
    BattleObject *object = (BattleObject *)(uintptr_t)(u32)(uintptr_t)object_addr;
    u32 step = 1;
    u32 last;

    do {
        u32 direction = call_object_getFrontDirection_sub_80FDCA4(object_addr);
        u32 panel_x = object->PanelX;
        u32 panel_y = object->PanelY;
        u32 target_x = panel_x + direction * step;

        last = call_object_highlightPanel_sub_80FDCA4(target_x, panel_y);
        step++;
    } while ((s32)step <= last_step);
    return last;
}

Next object_highlightFrontPanelRow_80FDCA4(void) {
    highlight_front_panels_last(G(BattleObject, R5), (s32)R0);
    RETURN_TO_CALLER();
}
