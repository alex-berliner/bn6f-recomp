/*
 * battle/enemies/dustman_ai.c
 * The AI of DustMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_dispatchEnemyAiThink_80FADD0 ── */
/* Script ids of the enemy AI routines, as byte offsets into the routine table. */
enum { AI_SCRIPT_THINK = 0 };

/* Offsets inside a battle object's AI data. */
enum {
    AI_DATA_STATE_BLOCK = 0x80, /* AI state; holds the script id */
    AI_DATA_WORK_BLOCK = 0xA0   /* attack variables of the AI routine */
};

/* The two blocks of the AI data that an AI routine works on, layout as this function uses it. */
typedef struct {
    u8 pad_00[AI_DATA_STATE_BLOCK];
    u8 state[AI_DATA_WORK_BLOCK - AI_DATA_STATE_BLOCK];
    u8 attack_vars[];
} EnemyAiBlocks;

EnemyAiResult enemy_ai_think(u32 r3_in, BattleObject *battle_object, AIState *ai_state, AIAttackVars *r7);

/* Run the AI routine selected by the battle object's script id.
 * think_value is handed on to the routine, which returns it updated. */
static EnemyAiResult run_enemy_ai(u32 think_value, BattleObject *battle_object) {
    EnemyAiBlocks *blocks = (EnemyAiBlocks *)battle_object->AIDataPtr;
    AIState *ai_state = (AIState *)blocks->state;
    AIAttackVars *attack_vars = (AIAttackVars *)blocks->attack_vars;

    switch (ai_state->ScriptId) {
    case AI_SCRIPT_THINK:
        return enemy_ai_think(think_value, battle_object, ai_state, attack_vars);
    default:
        break; /* no other script id has a routine */
    }

    EnemyAiResult unchanged = {0, think_value, (uintptr_t)battle_object};
    return unchanged;
}

/* battle_dispatchEnemyAiThink_80FADD0(r5 = battle object); outputs are what the AI routine leaves behind */
Next battle_dispatchEnemyAiThink_80FADD0(void) {
    u32 held_r6 = R6, held_r7 = R7;
    EnemyAiResult out = run_enemy_ai(R3, G(BattleObject, R5));
    R5 = out.r5;
    R6 = held_r6;
    R7 = held_r7;
    RETURN_TO_CALLER();
}

/* ── battle_enemyAiThink ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_battle_enemyAiThink(void) {
    return step_positive_rng().value;
}

void init_enemy_panel_row_attack(BattleObject *battleObject, AIAttackVars *attackVars);
void init_enemy_panel_choose_attack(BattleObject *battle_object, AIAttackVars *ai_vars);
void begin_panel_choose_attack(BattleObject *object, AIAttackVars *attack_vars);

AiAttackInitResult ai_attack_init(BattleObject *object, AIAttackVars *ai_vars);
typedef struct {
    u32 first_value;
    u32 second_value;
    u32 object_address;
} call_battle_aiAttackInit_result;
/* generated wrapper: battle_aiAttackInit calls its typed function ai_attack_init directly (C values, no guest registers) */
static inline call_battle_aiAttackInit_result call_battle_aiAttackInit(BattleObject *object, AIAttackVars *ai_vars) {
    AiAttackInitResult result = ai_attack_init(object, ai_vars);
    return (call_battle_aiAttackInit_result){result.r1, result.r3, result.r5};
}

/* battle_enemyAiThink: 080FADF0-080FAE54 THUMB, bn6f asm31.s:153176 */

enum {
    ATTACK_LIMIT = 7,        /* attacks before a new attack is chosen */
    LOW_HP_ATTACK_LIMIT = 5, /* the same, for an enemy below half HP */
    STEP_ROLL_MASK = 0xF,    /* the step roll is 0..15 */
    STEP_ADVANCE_ROLLS = 0xC /* rolls below this advance the step counter */
};

/* One AI tick for an enemy. Counts turns and, after a set number of attacks,
 * moves on to the next attack or panel choice. Enemies below half HP switch sooner.
 * The result is two working values followed by the enemy's address. The panel attack
 * setups leave 0 and the attack variables' address as the two working values. */
EnemyAiResult enemy_ai_think(u32 carried_value, BattleObject *battle_object, AIState *ai_state,
                             AIAttackVars *attack_vars) {
    u8 turn_counter = ai_state->TurnCounter;

    if (turn_counter == 0) {
        /* First tick of the turn: count it and choose the panel for this attack. */
        ai_state->TurnCounter = turn_counter + 1;
        begin_panel_choose_attack(battle_object, attack_vars);
        return (EnemyAiResult){0, carried_value, (uintptr_t)battle_object};
    }

    ai_state->TurnCounter = 0;

    /* HP below half of max allows fewer attacks before the counter resets. */
    s32 attack_limit = ATTACK_LIMIT;
    s32 half_max_hp = battle_object->MaxHP >> 1;
    s32 hp = battle_object->HP;
    if (half_max_hp > hp) {
        attack_limit = LOW_HP_ATTACK_LIMIT;
    }

    u8 attack_counter = ai_state->AttackCounter;
    if (attack_counter >= attack_limit) {
        /* Enough attacks used: reset the counter and choose a new attack. */
        ai_state->AttackCounter = 0;
        init_enemy_panel_choose_attack(battle_object, attack_vars);
        return (EnemyAiResult){0, (uintptr_t)attack_vars, (uintptr_t)battle_object};
    }

    ai_state->AttackCounter = attack_counter + 1;

    if (ai_state->StepCounter >= 1) {
        /* A step is already done: start the attack. */
        ai_state->StepCounter = 0;
        call_battle_aiAttackInit_result init = call_battle_aiAttackInit(battle_object, attack_vars);
        return (EnemyAiResult){init.first_value, init.second_value, init.object_address};
    }

    /* No step yet: a random roll decides whether the step counter advances. */
    u32 roll = call_GetPositiveSignedRNG_battle_enemyAiThink() & STEP_ROLL_MASK;
    if (roll < STEP_ADVANCE_ROLLS) {
        ai_state->StepCounter++;
    }

    init_enemy_panel_row_attack(battle_object, attack_vars);
    return (EnemyAiResult){0, (uintptr_t)attack_vars, (uintptr_t)battle_object};
}

/* Thin adapter. */
Next battle_enemyAiThink(void) {
    u32 object = R5;
    EnemyAiResult out = enemy_ai_think(R3, G(BattleObject, object), G(AIState, R6), G(AIAttackVars, R7));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_doNothingStub_80FAE54 ── */
/* Empty stub in the original game: does nothing. */
static void do_nothing_80FAE54(void) {
}

/* battleObject_doNothingStub_80FAE54() */
Next battleObject_doNothingStub_80FAE54(void) {
    do_nothing_80FAE54();
    RETURN_TO_CALLER();
}

/* ── battleObject_doNothingStub_80FAE5C ── */
/* Empty stub in the original game: does nothing. */
void do_nothing_battleObject_doNothingStub_80FAE5C(void) {
}

/* battleObject_doNothingStub_80FAE5C() */
Next battleObject_doNothingStub_80FAE5C(void) {
    do_nothing_battleObject_doNothingStub_80FAE5C();
    RETURN_TO_CALLER();
}

/* ── battleObject_reinitCollisionAndClearExtraVars_80FAE60 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 reset_entity_fields(BattleObject *entity);

enum {
    REINIT_CLEARED_OBJECT_FLAG = 0x40, /* object flag dropped when collision is set up again */
    SELF_COLLISION_TYPE_ARG = 1,       /* picks the object's own collision type entry */
    TARGET_COLLISION_TYPE_ARG = 2,     /* picks the target collision type entry */
    HIT_MODIFIER_BASE = 3,
    COLLISION_REGION = 1,
    COLLISION_UPDATE_LEFTOVER_ADDR = 0x08019C7C /* ROM address the collision data update leaves behind */
};

typedef struct {
    u32 damageHighOrResetValue; /* high half of the damage word, or what the entity reset returned */
    u32 updateLeftoverAddr;     /* ROM address left by the collision data update */
} SetupCollisionResult;

/* Set up a battle object's collision: claim a status list slot, register the collision
 * data and region, copy in its self damage, and reset the entity held in ExtraVars. */
static SetupCollisionResult setup_object_collision_sub_80FAE60(BattleObject *obj) {
    SetupCollisionResult result;
    u32 damageWord;
    CollisionData *collisionData;
    BattleObject *linkedEntity;

    clear_object_flags(REINIT_CLEARED_OBJECT_FLAG, obj);
    status_list_add(0, 0, obj);
    update_collision_data(obj, HIT_MODIFIER_BASE, SELF_COLLISION_TYPE_ARG, TARGET_COLLISION_TYPE_ARG);
    set_collision_region_object_setCollisionRegion(obj, COLLISION_REGION);

    damageWord = obj->DamageAndStaminaDamageCounterDisabler;
    collisionData = obj->CollisionDataPtr;
    collisionData->SelfDamage = damageWord & 0xFFFF;
    /* the original stores the low byte of the damage here, not of the high half */
    collisionData->StaminaDamageCounterDisabler = damageWord & 0xFF;

    result.damageHighOrResetValue = damageWord >> 16;
    result.updateLeftoverAddr = COLLISION_UPDATE_LEFTOVER_ADDR;

    linkedEntity = obj->ExtraObject60;
    if (linkedEntity != NULL) {
        result.damageHighOrResetValue = reset_entity_fields(linkedEntity);
        obj->ExtraWord60 = 0;
    }
    return result;
}

Next battleObject_reinitCollisionAndClearExtraVars_80FAE60(void) {
    SetupCollisionResult result = setup_object_collision_sub_80FAE60(G(BattleObject, R5));
    R1 = result.damageHighOrResetValue;
    R3 = result.updateLeftoverAddr;
    /* Z set, N and V clear, C = carry: (-carry) + carry is always 0 */
    RETURN_TO_CALLER();
}

/* ── battleGetPanelChooseDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battleGetPanelChooseDuration(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Typed interface of object_getFlag: returns the first object-flag word of the object.
 * Defined with the battle object code; it must exist in the project. */
u32 object_read_flags(BattleObject *object);

/* Object flags that lengthen the time allowed to choose a panel. */
#define PANEL_CHOOSE_EXTRA_TIME_FLAGS 0xA000
#define PANEL_CHOOSE_EXTRA_FRAMES     0x3C

/* The duration and the object it was computed for (the object is returned unchanged). */

/* How long (in frames) the battle object gets to choose a panel.
 * The base duration comes from the AI difficulty tier table, indexed by the object.
 * Objects with either of the 0xA000 flags get 60 more frames. */
ChooseDurationResult get_panel_choose_duration(BattleObject *object) {
    u32 duration = call_sub_800FE28_battleGetPanelChooseDuration(dword_80FAEC0, object);

    if (object_read_flags(object) & PANEL_CHOOSE_EXTRA_TIME_FLAGS) {
        duration += PANEL_CHOOSE_EXTRA_FRAMES;
    }

    return (ChooseDurationResult){duration, (uintptr_t)object};
}

/* battleGetPanelChooseDuration(r5 = battle object) -> r0 */
Next battleGetPanelChooseDuration(void) {
    ChooseDurationResult result = get_panel_choose_duration(G(BattleObject, R5));
    R0 = result.duration;
    R5 = result.object;
    RETURN_TO_CALLER();
}

/* ── ai_getAttackBoostAndCycleDefaults ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getAttackBoostAndCycleDefaults(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Offset of the cycle default within the table; the attack-boost default is at offset 0. */
enum { CYCLE_DEFAULT_TABLE_OFFSET = 4 };

/* Two defaults read from the AI attack tuning table. */

/* Look up the attack-boost default (table offset 0) and the cycle default
 * (table offset CYCLE_DEFAULT_TABLE_OFFSET), both with the caller's lookup index. */
attack_defaults_t read_attack_boost_defaults(BattleObject *lookup_index) {
    attack_defaults_t out;
    out.attack_boost_default = call_sub_800FE28_ai_getAttackBoostAndCycleDefaults(byte_80FAEE0, lookup_index);
    out.cycles_default =
        call_sub_800FE28_ai_getAttackBoostAndCycleDefaults(&byte_80FAEE0[CYCLE_DEFAULT_TABLE_OFFSET], lookup_index);
    return out;
}

/* ai_getAttackBoostAndCycleDefaults: returns the attack-boost default and the cycle default. */
Next ai_getAttackBoostAndCycleDefaults(void) {
    attack_defaults_t d = read_attack_boost_defaults(G(BattleObject, R5));
    R0 = d.attack_boost_default;
    R1 = d.cycles_default;
    RETURN_TO_CALLER();
}

/* ── ai_getTierValueFlagOffsetA_80FAEE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FAEE8(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80FAEE8(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* Object flags that lengthen the value picked below (either bit is enough). */
#define LONGER_VALUE_FLAGS 0xA000
/* Extra amount for those objects (60, i.e. one second if this is a frame count). */
#define LONGER_VALUE_BONUS 0x3C

/* Pick this object's value from the four-entry byte table at dword_80FAF08
 * (30, 24, 18, 12) using the difficulty tier lookup, adding 60 if the object
 * has either of the 0xA000 flags. */
u32 pick_flag_adjusted_value(BattleObject *object) {
    u32 tier_value = call_sub_800FE28_sub_80FAEE8(dword_80FAF08, object);

    if (call_object_getFlag_sub_80FAEE8(object) & LONGER_VALUE_FLAGS) {
        tier_value += LONGER_VALUE_BONUS;
    }

    return tier_value;
}

/* ai_getTierValueFlagOffsetA_80FAEE8(r5 = battle object) -> r0 */
Next ai_getTierValueFlagOffsetA_80FAEE8(void) {
    R0 = pick_flag_adjusted_value(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierTableValuePlus60IfFlagged_80FAF0C ── */
/* Note: object_read_flags does not exist in this part. The object's flags come from the
 * generated object_getFlag wrapper below, the only typed-or-wrapper interface it has.
 * That wrapper is a register form and stays, because no typed object_getFlag function
 * is available to replace it. It leaves the object in R5, as the entry does, so the
 * adapter does not need to write R5. */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FAF0C(u32 valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(G(u8, valuesByTier), tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80FAF0C(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* object_getFlag bits that lengthen the value (either one is enough) */
#define EXTENDING_OBJECT_FLAGS 0xA000
#define EXTENSION_AMOUNT       0x3C

/* Look up this object's base value from the four-byte table at dword_80FAF2C
 * (via ai_getTableByteByDifficultyTier_800FE28), and add 60 if the object has either of the 0xA000 flags.
 * The object is only read, so the caller's copy of it is left unchanged. */
u32 flag_extended_table_value(BattleObject *object) {
    u32 table_value = call_sub_800FE28_sub_80FAF0C(A_dword_80FAF2C, object);
    u32 object_flags = call_object_getFlag_sub_80FAF0C(object);

    if (object_flags & EXTENDING_OBJECT_FLAGS) {
        table_value += EXTENSION_AMOUNT;
    }

    return table_value;
}

/* ai_getTierTableValuePlus60IfFlagged_80FAF0C(object) -> result. The object is passed in unchanged and is not written back. */
Next ai_getTierTableValuePlus60IfFlagged_80FAF0C(void) {
    R0 = flag_extended_table_value(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_getDefaultAttackBoost2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_getDefaultAttackBoost2(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Look up the default attack boost for the battle object, using this function's
 * parameter word (0x0C0C1212, stored at dword_80FAF40) in ai_getTableByteByDifficultyTier_800FE28. */
u32 get_default_attack_boost2(BattleObject *battle_object) {
    return call_sub_800FE28_battle_getDefaultAttackBoost2(dword_80FAF40, battle_object);
}

/* battle_getDefaultAttackBoost2(r5 = battle object) -> r0 */
Next battle_getDefaultAttackBoost2(void) {
    R0 = get_default_attack_boost2(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackLoadTierParams_80FAF44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FAF44(u32 valuesByTier, u32 tier_source) {
    return read_ai_tier_byte(G(u8, valuesByTier), G(BattleObject, tier_source));
}

/* Byte offsets of the three tier entries inside the AI difficulty table at byte_80FAF70. */
enum {
    TIER_TABLE_FIRST_OFFSET = 0,
    TIER_TABLE_SECOND_OFFSET = 4,
    TIER_TABLE_THIRD_OFFSET = 8,
};

/* Results of three lookups into the table at byte_80FAF70 (entries at +0, +4, +8).
 * Each lookup goes through ai_getTableByteByDifficultyTier_800FE28, which takes the table entry address and the
 * attack index unchanged. Only the tier byte of each call is kept. */

query_results query_three_entries(u32 attack_index) {
    query_results q;
    q.first = call_sub_800FE28_sub_80FAF44(A_byte_80FAF70 + TIER_TABLE_FIRST_OFFSET, attack_index);
    q.second = call_sub_800FE28_sub_80FAF44(A_byte_80FAF70 + TIER_TABLE_SECOND_OFFSET, attack_index);
    q.third = call_sub_800FE28_sub_80FAF44(A_byte_80FAF70 + TIER_TABLE_THIRD_OFFSET, attack_index);
    return q;
}

/* battle_aiAttackLoadTierParams_80FAF44(r5 = lr) -> r0, r1, r2 */
Next battle_aiAttackLoadTierParams_80FAF44(void) {
    query_results q = query_three_entries(R5);
    R0 = q.first;
    R1 = q.second;
    R2 = q.third;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackDurationFromTierOrFlag ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
u32 object_read_flags(BattleObject *object_addr);

enum {
    LONG_ATTACK_FLAGS = 0xA000,    /* object flag bits 0x8000 and 0x2000, which lengthen the attack */
    LONG_ATTACK_BONUS_FRAMES = 60, /* added to the duration when either flag is set */
};

/* The ROM table dword_80FAF9C has one byte for each enemy AI difficulty tier, lowest first:
 * 30, 30, 24, 24. An AI version above the last tier reads the bytes after it. */

/* How long a battle AI attack lasts: a base duration for the object's AI difficulty
 * tier, plus 60 frames if the object has one of the long-attack flags.
 * The object is also handed back to the caller unchanged through object_out. */
u32 attack_duration(BattleObject *object, u32 *object_out) {
    u32 duration = read_ai_tier_byte(dword_80FAF9C, object);

    if (object_read_flags(object) & LONG_ATTACK_FLAGS) {
        duration += LONG_ATTACK_BONUS_FRAMES;
    }

    *object_out = (uintptr_t)object;
    return duration;
}

/* battle_aiAttackDurationFromTierOrFlag(r5 = battle object) -> r0 = duration, r5 = object */
Next battle_aiAttackDurationFromTierOrFlag(void) {
    u32 object_after;
    R0 = attack_duration(G(BattleObject, R5), &object_after);
    R5 = object_after;
    RETURN_TO_CALLER();
}

/* ── ai_beginPanelChooseAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChooseDurationResult get_panel_choose_duration(BattleObject *object);
/* generated wrapper: battleGetPanelChooseDuration calls its typed function get_panel_choose_duration directly (C values, no guest registers) */
static inline u32 call_battleGetPanelChooseDuration(BattleObject *object) {
    return get_panel_choose_duration(object).duration;
}

void start_attack4(u32 action, u32 object);
/* generated wrapper: object_setAttack4 calls its typed function start_attack4 directly (C values, no guest registers) */
static inline void call_object_setAttack4_ai_beginPanelChooseAttack(u32 action, u32 object) {
    start_attack4(action, object);
}

/* Start a panel-choosing attack: pick a random panel (avoiding a column) as the
 * choose callback, set how long the choosing lasts, and switch to attack 9.
 * r1 is left as object_setAttack4 leaves it. */
void begin_panel_choose_attack(BattleObject *object, AIAttackVars *attack_vars) {
    enum { PANEL_CHOOSE_ATTACK = 9 };

    attack_vars->PanelChooseCallback = A_object_pickRandomPanelAvoidingColumn + 1; /* +1: Thumb code pointer */
    attack_vars->AttackDuration = call_battleGetPanelChooseDuration(object);
    call_object_setAttack4_ai_beginPanelChooseAttack(PANEL_CHOOSE_ATTACK, (uintptr_t)object);
}

/* ai_beginPanelChooseAttack(r5 = battle object, r7 = AI attack vars) */
Next ai_beginPanelChooseAttack(void) {
    begin_panel_choose_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_initEnemyPanelChooseAttack_80FAFB4 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 store_attack_damage_sub_80FB062(u32 index, BattleObject *battleObject);
u32 pick_flag_adjusted_value(BattleObject *object);
attack_defaults_t read_attack_boost_defaults(BattleObject *lookup_index);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum { PANEL_CHOOSE_HIT_ELEMENT_FLAGS = 0x10, PANEL_CHOOSE_ATTACK_ACTION = 0x0A };

/* Initialize the enemy AI attack state for a panel choice. */
static void setup_enemy_panel_choose_attack(BattleObject *battle_object, AIAttackVars *ai_vars,
                                            u32 incoming_difficulty) {
    AiTierResult difficulty;
    attack_defaults_t defaults;
    u32 target_alliance;

    difficulty = get_ai_difficulty_tier(battle_object, incoming_difficulty);
    ai_vars->AttackVariant = difficulty.tier;
    ai_vars->HitElementFlags = PANEL_CHOOSE_HIT_ELEMENT_FLAGS;

    store_attack_damage_sub_80FB062(0, battle_object);

    ai_vars->AttackDuration = pick_flag_adjusted_value(battle_object);

    defaults = read_attack_boost_defaults(battle_object);
    ai_vars->AttackBoost2 = defaults.attack_boost_default;
    ai_vars->TimerOrCycles = defaults.cycles_default;

    /* Scratch points at the battle object's extra vars. */
    ai_vars->ScratchVarWord = (uintptr_t)battle_object->ExtraVars;
    ai_vars->PanelChooseCallback = A_aiAttack_findCheckedPanelInRow_80FB76A + 1;

    /* Target the opposing side: flip the low bit of the alliance byte. */
    target_alliance = battle_object->Alliance ^ 1;
    ai_vars->TargetObjectPtr = find_player_actor(target_alliance).actor;

    set_attack_zero(PANEL_CHOOSE_ATTACK_ACTION, battle_object);
}

/* aiAttack_initEnemyPanelChooseAttack_80FAFB4: initialize the enemy AI attack state
 * for a panel choice. battle_object is the enemy, ai_vars is the AI state. */
void init_enemy_panel_choose_attack(BattleObject *battle_object, AIAttackVars *ai_vars) {
    setup_enemy_panel_choose_attack(battle_object, ai_vars, 0);
}

Next aiAttack_initEnemyPanelChooseAttack_80FAFB4(void) {
    setup_enemy_panel_choose_attack(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initEnemyPanelRowAttack_80FAFF2 ── */
u32 flag_extended_table_value(BattleObject *object);
u32 get_default_attack_boost2(BattleObject *battle_object);
u32 set_attack_zero(u32 attack, BattleObject *object);
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 store_attack_damage_sub_80FB062(u32 index, BattleObject *battleObject);
FindPlayerResult find_player_actor(u32 alliance);

enum { PANEL_ROW_HIT_ELEMENT_FLAGS = 0x10, ENEMY_PANEL_ROW_ATTACK_ACTION = 0xB };

/* Initializes the AI attack state for an enemy panel-row attack, targets the opposing side's player
 * and starts the attack. */
static void setup_enemy_panel_row_attack(BattleObject *battleObject, AIAttackVars *attackVars) {
    /* Store the AI difficulty tier. The incoming difficulty is not used here. */
    AiTierResult difficulty = get_ai_difficulty_tier(battleObject, 0);
    attackVars->AttackVariant = difficulty.tier;
    attackVars->HitElementFlags = PANEL_ROW_HIT_ELEMENT_FLAGS;

    store_attack_damage_sub_80FB062(1, battleObject);

    /* Store the attack duration and the second attack boost. */
    attackVars->AttackDuration = flag_extended_table_value(battleObject);
    attackVars->AttackBoost2 = get_default_attack_boost2(battleObject);

    /* Use the panel-row chooser callback (thumb bit set). */
    attackVars->PanelChooseCallback = A_object_getPanelRowInColumn + 1;

    /* Find the player on the opposing alliance and store it as the target. */
    FindPlayerResult player = find_player_actor(battleObject->Alliance ^ 1);
    attackVars->TargetObjectPtr = player.actor;

    set_attack_zero(ENEMY_PANEL_ROW_ATTACK_ACTION, battleObject);
}

void init_enemy_panel_row_attack(BattleObject *battleObject, AIAttackVars *attackVars) {
    setup_enemy_panel_row_attack(battleObject, attackVars);
}

Next aiAttack_initEnemyPanelRowAttack_80FAFF2(void) {
    setup_enemy_panel_row_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackInit ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 store_attack_damage_sub_80FB062(u32 index, BattleObject *battleObject);
u32 attack_duration(BattleObject *object, u32 *object_out);
query_results query_three_entries(u32 attack_index);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum { AI_ATTACK_DAMAGE_INDEX = 2, AI_ATTACK_START_ACTION = 0xC };

/* Initialize the AI attack and target the opposing player. */
AiAttackInitResult ai_attack_init(BattleObject *object, AIAttackVars *ai_vars) {
    u32 object_address = (uintptr_t)object;

    /* Select the difficulty tier and enable generic attack setup. */
    ai_vars->AttackVariant = get_ai_difficulty_tier(object, 0).tier;
    ai_vars->HitElementFlags = AI_ATTACK_INIT_GENERIC_SETUP;

    u32 damage_result = store_attack_damage_sub_80FB062(AI_ATTACK_DAMAGE_INDEX, object);

    u32 object_after;
    ai_vars->AttackDuration = attack_duration(object, &object_after);

    /* Load the tier-specific boost, cycle count and starting sub-step. */
    query_results params = query_three_entries(object_address);
    ai_vars->AttackBoost2 = params.first;
    ai_vars->TimerOrCycles = params.second;
    ai_vars->SubStepIndex = params.third;

    /* Choose a matching panel on the opponent's side. */
    ai_vars->PanelChooseCallback = A_battle_getClosestMatchingPanelFromOpponentSide + 1;

    FindPlayerResult target = find_player_actor(object->Alliance ^ 1);
    ai_vars->TargetObjectPtr = target.actor;

    /* Start the action on the attacker and clear its attack slot. */
    set_attack_zero(AI_ATTACK_START_ACTION, object);

    return (AiAttackInitResult){0, damage_result, object_address};
}

Next battle_aiAttackInit(void) {
    AiAttackInitResult out = ai_attack_init(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_loadDamageFromVersionedTable_80FB062 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_sub_80FB062(u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { AI_TABLE_ENTRY_SIZE_sub_80FB062 = 8 };

/* Load damage and extra damage for the attack's AI version. */
u32 store_attack_damage_sub_80FB062(u32 index, BattleObject *battleObject) {
    u32 tableOffset = index * AI_TABLE_ENTRY_SIZE_sub_80FB062;
    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_sub_80FB062(A_byte_80FB0C4 + tableOffset, battleObject);
    u32 extraDamage =
        call_battle_aiGetVersionedTableEntry_800FE12_sub_80FB062(A_byte_80FB0E8 + tableOffset, battleObject);

    AIAttackVars *attackVars = (AIAttackVars *)battleObject->AIDataPtr->AttackVars;
    attackVars->DamageAndExtraDamage = damage | (extraDamage << 16);
    return (uintptr_t)attackVars;
}

Next aiAttack_loadDamageFromVersionedTable_80FB062(void) {
    store_attack_damage_sub_80FB062(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStepByHitElement_80FB114 ── */
/* the handlers of off_80FB128 (typed functions, called directly) */
void update_attack_step_sub_80FB134(BattleObject *obj, AIAttackVars *ai);
u32 startMoveToFuturePanel(BattleObject *battleObject, AIAttackVars *attackVars, u32 collisionDataAddr,
                           CollisionPanelsResult *panels);
ExitAttackResult attack_step_wait_by_duration(BattleObject *battleObject, u32 heldValue, AIAttackVars *attackVars);
/* Selectors of off_80FB128 (a byte offset; the ROM words, in order: 0x080fb135, 0x080fb19d, 0x080fb1e3). */
enum {
    RUN_AI_ATTACK_STEP_CHOOSE_AND_RESERVE_PANEL_80FB134 = 0,
    RUN_AI_ATTACK_START_MOVE_TO_FUTURE_PANEL_80FB19C = 4,
    RUN_AI_ATTACK_STEP_WAIT_BY_DURATION = 8,
};

/* Dispatch the current step of this attack. The first byte of the attack
 * variables (named AttackStep by the disassembly here) is used as a byte offset
 * into the step table: 0 = aiAttack_stepChooseAndReservePanel_80FB134, 4 = aiAttack_startMoveToFuturePanel_80FB19C,
 * 8 = ai_attackStepWaitByDuration. */
static void run_attack_step_sub_80FB114(AIAttackVars *attackVars, BattleObject *obj, AIAttackVars *ai) {
    u32 stepOffset = attackVars->AttackStep;

    switch (stepOffset) {
    case RUN_AI_ATTACK_STEP_CHOOSE_AND_RESERVE_PANEL_80FB134:
        update_attack_step_sub_80FB134(obj, ai);
        break;
    case RUN_AI_ATTACK_START_MOVE_TO_FUTURE_PANEL_80FB19C: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        startMoveToFuturePanel(obj, ai, 0, &panels);
        break;
    }
    case RUN_AI_ATTACK_STEP_WAIT_BY_DURATION:
        attack_step_wait_by_duration(obj, 0, ai);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* aiAttack_dispatchStepByHitElement_80FB114(object, object data, AI attack variables); the attack variables pointer is kept across the step */
Next aiAttack_dispatchStepByHitElement_80FB114(void) {
    u32 attackVars = R7;

    run_attack_step_sub_80FB114(G(AIAttackVars, attackVars), G(BattleObject, R5), G(AIAttackVars, R7));
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepChooseAndReservePanel_80FB134 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    IMMOBILE_ATTACK_DURATION = 0x50 /* attack duration set when the object cannot move */
};

/* Drives one step of the AI attack for the battle object, using its attack-vars block. */
void update_attack_step_sub_80FB134(BattleObject *obj, AIAttackVars *ai) {
    if (ai->StepInitialized != 0) {
        /* Attack already started: count the step timer down; when it expires, go to the next phase. */
        s32 timer = ai->StepTimer - 1;
        ai->StepTimer = timer;
        if (timer > 0) {
            return;
        }
        ai->StepAndInitFlag = AI_ATTACK_STEP_START;
        return;
    }

    /* First step of the attack: mark it in progress. */
    ai->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(obj)) {
        /* Object cannot move: set the attack duration and skip the panel reservation. */
        ai->AttackDuration = IMMOBILE_ATTACK_DURATION;
        ai->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return;
    }

    /* Object can move: pick a target panel, reserve it, and lock the object's sliding. */
    {
        u32 alliance = obj->Alliance;
        const Rec_byte_80FB18C *entry = &byte_80FB18C[alliance];
        AiPanelPosition panel =
            choose_ai_target_panel(0, ai->PanelChooseCallback, entry->unk_00, entry->unk_04, obj, ai);

        obj->FuturePanelX = panel.x;
        obj->FuturePanelY = panel.y;
        reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);
        object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

        obj->CurAnim = CUR_ANIM_DESPAWN;
        ai->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
    }
}

/* aiAttack_stepChooseAndReservePanel_80FB134(r5 = battle object, r7 = attack-vars block) */
Next aiAttack_stepChooseAndReservePanel_80FB134(void) {
    update_attack_step_sub_80FB134(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_startMoveToFuturePanel_80FB19C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_aiAttack_startMoveToFuturePanel_80FB19C(u32 gridX, u32 gridY,
                                                                                          u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttack_startMoveToFuturePanel_80FB19C(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_aiAttack_startMoveToFuturePanel_80FB19C(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_aiAttack_startMoveToFuturePanel_80FB19C(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum {
    OBJECT_FLAG1_CLEARED_ON_MOVE_START = 0x40,
};

/* aiAttack_startMoveToFuturePanel_80FB19C: first frame claims the future panel
 * and arms the step timer; later frames count the timer down and, when it runs
 * out, set the attack step to 8.
 * Returns the address of the object's collision data on the first frame; later
 * frames return the value passed in unchanged. */
u32 startMoveToFuturePanel(BattleObject *battleObject, AIAttackVars *attackVars, u32 collisionDataAddr,
                           CollisionPanelsResult *panels) {
    if (attackVars->StepInitialized != 0) {
        /* Already started: count the step timer down. */
        s32 timer = attackVars->StepTimer - 1;
        attackVars->StepTimer = timer;
        if (timer > 0) {
            return collisionDataAddr;
        }
        /* Timer expired. */
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return collisionDataAddr;
    }

    /* First frame: take the future panel as the current panel. */
    attackVars->StepInitialized = AI_STEP_INITIALIZED;
    battleObject->CurAnim = CUR_ANIM_ANIM_WAIT;

    u32 futurePanelX = battleObject->FuturePanelX;
    u32 futurePanelY = battleObject->FuturePanelY;
    battleObject->PanelX = futurePanelX;
    battleObject->PanelY = futurePanelY;

    call_object_removePanelReserve_aiAttack_startMoveToFuturePanel_80FB19C(futurePanelX, futurePanelY,
                                                                           (uintptr_t)battleObject);
    call_object_setCoordinatesFromPanels_aiAttack_startMoveToFuturePanel_80FB19C(battleObject);
    *panels = update_collision_panels_object_updateCollisionPanels(battleObject);
    call_object_clearFlag_aiAttack_startMoveToFuturePanel_80FB19C(OBJECT_FLAG1_CLEARED_ON_MOVE_START, battleObject);
    u32 newCollisionDataAddr = call_object_setFlag1_aiAttack_startMoveToFuturePanel_80FB19C(
        1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battleObject);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
    return newCollisionDataAddr;
}

/* aiAttack_startMoveToFuturePanel_80FB19C(r5 = battle object, r7 = attack vars)
 * Outputs r1 and r3 are whatever the callees leave behind (r3 is left in place
 * by the collision panel update). r4, r6 and the return address are held across
 * the calls. */
Next aiAttack_startMoveToFuturePanel_80FB19C(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 held_r4 = R4;
    u32 held_r6 = R6;
    R1 = startMoveToFuturePanel(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = held_r4;
    R6 = held_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWaitByDuration ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackStepWaitByDuration: 080FB1E2-080FB206 THUMB */

/* A keep mask that leaves the caller's held values as they were. */
#define KEEP_ALL_BITS 0xFFFFFFFF

/* First call (StepInitialized == 0): enter the wait step, set the object's
 * animation to 0 and load the step timer from the attack duration.
 * Later calls: count the timer down. When it reaches zero or below, leave
 * the attack state and return what leaving it produced. Otherwise the result
 * keeps the value passed in and the caller's other held values. */
ExitAttackResult attack_step_wait_by_duration(BattleObject *battleObject, u32 heldValue, AIAttackVars *attackVars) {
    /* passed-in value, carry, keep mask, object flags, AI data */
    ExitAttackResult stillWaiting = {heldValue, 0, KEEP_ALL_BITS, 0, 0};

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = 0;
        attackVars->StepTimer = attackVars->AttackDuration;
        return stillWaiting;
    }

    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0) {
        return stillWaiting;
    }

    return exit_attack_state_object_exitAttackState(battleObject);
}

Next ai_attackStepWaitByDuration(void) {
    ExitAttackResult result = attack_step_wait_by_duration(G(BattleObject, R5), R1, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackHandlerDispatch ── */
void attack_step_sub_80FB230(BattleObject *obj, AIAttackVars *vars);
u32 ai_attack_panel_lock_in_step(BattleObject *object, AIAttackVars *attack_vars, u32 passed_through,
                                 CollisionPanelsResult *panels);
void update_attack_pose_timer(BattleObject *object, AIAttackVars *attack_vars);
void attack_countdown_tick(u32 sound_param, u32 previous_collision_address, BattleObject *obj, AIAttackVars *vars);
u32 battle_aiAttackQuakeState_core(u32 r1, u32 r2, u32 r3, BattleObject *r5, AIAttackVars *r7);
void attack_hold_state(BattleObject *object, AIAttackVars *ai_vars);

/* Byte offsets into the step handler table, as held in the attack step. */
enum {
    STEP_RESERVE_PANEL_ai_attackHandlerDispatch = 0x0,
    STEP_PANEL_LOCK_IN = 0x4,
    STEP_HOLD_FOR_BOOST_TIMER = 0x8,
    STEP_COUNTDOWN_ai_attackHandlerDispatch = 0xC,
    STEP_QUAKE = 0x10,
    STEP_HOLD_ai_attackHandlerDispatch = 0x14,
};

/* Runs the current step of an AI attack. The attack step byte is used directly as a byte offset
 * into the step handler table. Returns the attacking object's address, which only the quake step
 * can replace. */
static u32 run_attack_handler_ai_attackHandlerDispatch(BattleObject *object, u32 object_address,
                                                       AIAttackVars *attack_vars, u32 sound_param,
                                                       u32 previous_collision_address) {
    u32 step = attack_vars->AttackStep;
    u32 handler_address = off_80FB218[step / sizeof(*off_80FB218)];

    switch (step) {
    case STEP_RESERVE_PANEL_ai_attackHandlerDispatch:
        attack_step_sub_80FB230(object, attack_vars);
        break;
    case STEP_PANEL_LOCK_IN: {
        CollisionPanelsResult panels = {0};
        ai_attack_panel_lock_in_step(object, attack_vars, handler_address, &panels);
        break;
    }
    case STEP_HOLD_FOR_BOOST_TIMER:
        update_attack_pose_timer(object, attack_vars);
        break;
    case STEP_COUNTDOWN_ai_attackHandlerDispatch:
        attack_countdown_tick(sound_param, previous_collision_address, object, attack_vars);
        break;
    case STEP_QUAKE:
        return battle_aiAttackQuakeState_core(handler_address, sound_param, previous_collision_address, object,
                                              attack_vars);
    case STEP_HOLD_ai_attackHandlerDispatch:
        attack_hold_state(object, attack_vars);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    return object_address;
}

/* ai_attackHandlerDispatch: r5 = battle object, r7 = attack vars. Preserves r7; no flags are output. */
Next ai_attackHandlerDispatch(void) {
    u32 saved_r4 = R4, return_addr = LR;
    u32 object = R5, attack_vars = R7;
    R5 = run_attack_handler_ai_attackHandlerDispatch(G(BattleObject, object), object, G(AIAttackVars, attack_vars), R2,
                                                     R3);
    R4 = saved_r4;
    R7 = attack_vars;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepReservePanelClearParams_80FB230 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Duration set on the attack when it cannot start. */
enum { FALLBACK_ATTACK_DURATION_ai_attackStepReservePanelClearParams_80FB230 = 0x50 };

/* Attack step for an AI object. Counts down the wind-up timer while StepInitialized is set.
 * Otherwise it starts the attack: picks a panel with the panel callback and reserves it,
 * or falls back to the short timeout if the object cannot move or no panel is chosen. */

/* Fallback when the attack cannot start: set the short duration and go to the countdown step. */
static void attack_fallback(AIAttackVars *vars) {
    vars->AttackDuration = FALLBACK_ATTACK_DURATION_ai_attackStepReservePanelClearParams_80FB230;
    vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
}

void attack_step_sub_80FB230(BattleObject *obj, AIAttackVars *vars) {
    /* Wind-up phase: count the step timer down; when it runs out, go back to the start step. */
    if (vars->StepInitialized != 0) {
        s32 timer = vars->StepTimer - 1;
        vars->StepTimer = timer;
        if (timer > 0) {
            return;
        }
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        return;
    }

    /* Start of the attack. */
    vars->StepInitialized = AI_STEP_INITIALIZED;
    if (!object_can_move(obj)) {
        attack_fallback(vars);
        return;
    }

    /* Ask the panel callback for a target panel, using the alliance's table entry. */
    const Rec_byte_80FB294 *entry = &byte_80FB294[obj->Alliance];
    AiPanelPosition panel = choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback,
                                                   entry->unk_00, entry->unk_04, obj, vars);
    if (panel.x == 0) {
        attack_fallback(vars);
        return;
    }

    /* Reserve the chosen panel and lock the object's sliding. */
    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    obj->CurAnim = CUR_ANIM_DESPAWN;
    vars->PanelParamFlags2 = 0;
    vars->ScratchPointerOrPanel = 0;
    vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
}

/* ai_attackStepReservePanelClearParams_80FB230: inputs r5 (battle object), r7 (AI attack vars). */
Next ai_attackStepReservePanelClearParams_80FB230(void) {
    attack_step_sub_80FB230(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackPanelLockInStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackPanelLockInStep(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackPanelLockInStep(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_attackPanelLockInStep(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackPanelLockInStep(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum {
    LOCK_IN_CLEARED_OBJECT_FLAGS = 0x40, /* object flag bits dropped when the panel is locked in */
    LOCK_IN_STRIKE_ATTACK_STEP = 8       /* attack step armed when the wait ends, to trigger the strike */
};

/* ai_attackPanelLockInStep (0x080FB2A4): one step of the attack-panel lock-in AI.
 * If the step-initialized flag is still 0, claim the panel at the future position, set the
 * lock-in animation and start the step timer. Otherwise count the timer down,
 * and when it reaches zero, arm the attack step.
 * Returns the object's collision data address on the first step, and passed_through
 * unchanged on later steps. */
u32 ai_attack_panel_lock_in_step(BattleObject *object, AIAttackVars *attack_vars, u32 passed_through,
                                 CollisionPanelsResult *panels) {
    if (attack_vars->StepInitialized == 0) {
        /* First step: take the element and lock the panel in */
        u32 future_x = object->FuturePanelX;
        u32 future_y = object->FuturePanelY;
        u32 collision_data;

        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;

        /* Move the current panel to the future panel */
        object->PanelX = future_x;
        object->PanelY = future_y;

        call_object_removePanelReserve_ai_attackPanelLockInStep(future_x, future_y, (uintptr_t)object);
        call_object_setCoordinatesFromPanels_ai_attackPanelLockInStep(object);
        *panels = update_collision_panels_object_updateCollisionPanels(object);
        call_object_clearFlag_ai_attackPanelLockInStep(LOCK_IN_CLEARED_OBJECT_FLAGS, object);
        collision_data =
            call_object_setFlag1_ai_attackPanelLockInStep(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        return collision_data;
    } else {
        /* Later steps: count down, and arm the attack step when the timer runs out */
        s32 remaining = attack_vars->StepTimer - 1;

        attack_vars->StepTimer = remaining;
        if (remaining <= 0) {
            attack_vars->StepAndInitFlag = LOCK_IN_STRIKE_ATTACK_STEP;
        }
        return passed_through;
    }
}

/* sub_080FB2A4 adapter: r5 = object, r7 = attack vars -> r1, r3 (r3 as the callees leave it). No flags. */
Next ai_attackPanelLockInStep(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4, caller_r6 = R6;
    R1 = ai_attack_panel_lock_in_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y;
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_holdAnimForBoostTimer_80FB2EA ── */
/* Timed attack pose: the first call starts the animation and loads the timer,
 * later calls count it down and signal when it runs out.
 * StepInitialized is used here as the "already started" marker. */
void update_attack_pose_timer(BattleObject *object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_COUNTDOWN;
        attack_vars->StepTimer = attack_vars->AttackBoost2;
        return;
    }

    s32 time_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = time_left;
    if (time_left <= 0) {
        /* The original wrote the step as one 16-bit value: the low byte goes to
         * AttackStep and the high byte (zero, since the step fits in a byte) to StepInitialized. */
        attack_vars->AttackStep = AI_ATTACK_STEP_INTRO;
        attack_vars->StepInitialized = 0;
    }
}

/* aiAttack_holdAnimForBoostTimer_80FB2EA(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_holdAnimForBoostTimer_80FB2EA(void) {
    update_attack_pose_timer(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackCountdownTick ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
SpawnedBattleObject spawn_linked_type41_object(u32 spawnZ, u32 spawnParams, BattleObject *owner);
SpawnedBattleObject spawn_alliance_linked_effect(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);

enum {
    ATTACK_START_SOUND_ai_attackCountdownTick = 0xAD,
    ATTACK_COUNTER_TIME_ai_attackCountdownTick = 0x18,
    ATTACK_HELPER_PARAMS = 1,
    ATTACK_EFFECT_Z = 0xA00,
    ATTACK_EFFECT_PARAMS_ai_attackCountdownTick = 0xA00,
    ATTACK_ANIM_SWITCH_OFFSET = 9 /* the step timer value for the animation switch is this far below the duration */
};

/* ai_attackCountdownTick (080FB30E): on the first step, start the attack. On later steps, count the
 * step timer down and react when it reaches the end. */

/* First step: pick the attack, play the sound, spawn the effects. */
static void attack_start_ai_attackCountdownTick(u32 sound_param, u32 previous_collision_address, BattleObject *obj,
                                                AIAttackVars *vars) {
    CounterResult counter;
    SpawnedBattleObject helper;
    SpawnedBattleObject effect;
    u32 scratch_address;

    vars->StepInitialized = AI_STEP_INITIALIZED;
    obj->CurAnim = CUR_ANIM_STEP_BACK;

    play_sound_effect(ATTACK_START_SOUND_ai_attackCountdownTick, sound_param);
    counter = set_counter_time(ATTACK_COUNTER_TIME_ai_attackCountdownTick, obj, previous_collision_address);
    helper = spawn_linked_type41_object(counter.collision_address, ATTACK_HELPER_PARAMS, obj);

    /* Store the new helper object through the pointer kept in the AI vars. */
    scratch_address = vars->ScratchVarWord;
    *vars->ScratchWords = (uintptr_t)helper.object;

    effect = spawn_alliance_linked_effect(scratch_address, helper.neighbor_or_slot_mask, ATTACK_EFFECT_Z,
                                          ATTACK_EFFECT_PARAMS_ai_attackCountdownTick, obj);

    vars->PanelParamFlags2 = (uintptr_t)effect.object;
    vars->StepTimer = vars->TimerOrCycles;
}

/* Later steps: count the step timer down. Switch the animation when it reaches the switch value, or
 * move on to the next attack step once it is no longer positive. */
static void attack_countdown_step(BattleObject *obj, AIAttackVars *vars) {
    s32 step_timer = vars->StepTimer - 1;
    s32 switch_step = vars->TimerOrCycles - ATTACK_ANIM_SWITCH_OFFSET;

    vars->StepTimer = step_timer;

    if (step_timer == switch_step) {
        obj->CurAnim = CUR_ANIM_PANEL_MOVE;
    } else if (step_timer <= 0) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    }
}

void attack_countdown_tick(u32 sound_param, u32 previous_collision_address, BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        attack_start_ai_attackCountdownTick(sound_param, previous_collision_address, obj, vars);
    } else {
        attack_countdown_step(obj, vars);
    }
}

/* Thin adapter: the original preserves r4 and r5, so restore them after the direct calls. */
Next ai_attackCountdownTick(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    attack_countdown_tick(R2, R3, G(BattleObject, object), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackQuakeState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
LinkedSpawn spawn_linked_type4_object(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
typedef struct {
    u32 spawned_object;
    u32 list_head_or_slot_map;
    u32 z_or_pool_end;
    u32 parent;
} call_setRelatedObject1FromR5_result_battle_aiAttackQuakeState;
/* generated wrapper: setRelatedObject1FromR5 calls its typed function spawn_linked_type4_object directly (C values, no guest registers) */
static inline call_setRelatedObject1FromR5_result_battle_aiAttackQuakeState
call_setRelatedObject1FromR5_battle_aiAttackQuakeState(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    LinkedSpawn result = spawn_linked_type4_object(x, y, z, params, parent);
    return (call_setRelatedObject1FromR5_result_battle_aiAttackQuakeState){
        (u32)(uintptr_t)result.spawned.object, result.spawned.list_head_or_slot_map, result.spawned.z_or_pool_end,
        (u32)(uintptr_t)result.parent};
}

u32 reset_entity_fields(BattleObject *entity);
/* generated wrapper: entity_resetTimerAndCounter_80E5410 calls its typed function reset_entity_fields directly (C values, no guest registers) */
static inline void call_entity_resetTimerAndCounter_80E5410(BattleObject *entity) {
    reset_entity_fields(entity);
}

DestroyObjectResult_sub_80E8894 destroy_object_if_present(BattleObject *object, u32 previousStateWord);
/* generated wrapper: battleObject_destroyIfPresent_80E8894 calls its typed function destroy_object_if_present directly (C values, no guest registers) */
static inline void call_sub_80E8894_battle_aiAttackQuakeState(BattleObject *object) {
    destroy_object_if_present(object, 0);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_aiAttackQuakeState(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void spawn_quake_collision_in_front(BattleObject *object, AIAttackVars *attack_vars);

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_battle_aiAttackQuakeState(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

/* battle_aiAttackQuakeState: 080FB366-080FB3CA. Typed core; the entry
 * adapter at the bottom moves the registers in and out. */

enum {
    QUAKE_ANIM = 0x14,
    QUAKE_SPAWN_PARAMS = 0xA,
    QUAKE_START_TIMER = 0x16,
    QUAKE_IMPACT_TIMER = 0xC,
    QUAKE_STEP_LANDED = 0x14,
    QUAKE_SOUND_ID = 0x7C + 0xFF,
    QUAKE_SHAKE_MAGNITUDE = 2,
    QUAKE_SHAKE_FRAMES_battle_aiAttackQuakeState = 0x1E
};

/* Quake impact frame: play the sound, spawn the quake collision, shake the camera. */
static void quake_attack_impact(u32 sound_param, BattleObject *object, AIAttackVars *vars) {
    call_PlaySoundEffect_battle_aiAttackQuakeState(QUAKE_SOUND_ID, sound_param);
    spawn_quake_collision_in_front(object, vars);
    call_camera_initShakeEffect_80302a8_battle_aiAttackQuakeState(QUAKE_SHAKE_MAGNITUDE,
                                                                  QUAKE_SHAKE_FRAMES_battle_aiAttackQuakeState);
}

/* First frame of the attack (StepInitialized was 0): set the quake animation
 * and start timer, spawn the linked object, reset and forget the object in the
 * scratch slot if there is one, then destroy the second stored object if any.
 * Returns the parent object reported by the spawn. */
static u32 quake_attack_start(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *object, AIAttackVars *vars) {
    call_setRelatedObject1FromR5_result_battle_aiAttackQuakeState spawn;
    BattleObject *previous;

    vars->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = QUAKE_ANIM;

    spawn =
        call_setRelatedObject1FromR5_battle_aiAttackQuakeState(spawn_x, spawn_y, spawn_z, QUAKE_SPAWN_PARAMS, object);
    vars->ScratchPointerOrPanel = spawn.spawned_object;
    vars->StepTimer = QUAKE_START_TIMER;

    previous = *vars->ScratchObjects;
    if (previous != NULL) {
        call_entity_resetTimerAndCounter_80E5410(previous);
        *vars->ScratchObjects = NULL;
    }

    if (vars->PanelParamObject != NULL) {
        call_sub_80E8894_battle_aiAttackQuakeState(vars->PanelParamObject);
    }
    return spawn.parent;
}

/* Later frames (StepInitialized already set): count the timer down. At the
 * impact timer the quake lands. Once the timer is zero or below, set the next step. */
static void quake_attack_step(u32 sound_param, BattleObject *object, AIAttackVars *vars) {
    s32 timer = vars->StepTimer - 1;

    vars->StepTimer = timer;

    if (timer == QUAKE_IMPACT_TIMER) {
        quake_attack_impact(sound_param, object, vars);
    } else if (timer <= 0) {
        vars->StepAndInitFlag = QUAKE_STEP_LANDED;
    }
}

u32 battle_aiAttackQuakeState_core(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *object, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        return quake_attack_start(spawn_x, spawn_y, spawn_z, object, vars);
    }
    /* The second spawn value doubles as the sound parameter on later frames. */
    quake_attack_step(spawn_y, object, vars);
    return (uintptr_t)object;
}

/* The original keeps the attacking object and the caller's saved value across
 * the whole state, so both are saved here and written back before returning. */
Next battle_aiAttackQuakeState(void) {
    u32 entry_r4 = R4;
    u32 object = R5;
    battle_aiAttackQuakeState_core(R1, R2, R3, G(BattleObject, object), G(AIAttackVars, R7));
    R5 = object;
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── ai_attackHoldState ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
u32 set_attack_param_cooldown(BattleObject *attackParams, u32 *cooldown);

/* ai_attackHoldState: keep the attack's hold timer running. On the first frame the
 * attack element is set and the timer is loaded from the attack duration. Once the
 * timer runs out, the battle object leaves the attack state, and the attack's
 * parameter structure, if set, is passed to the cooldown routine. */
void attack_hold_state(BattleObject *object, AIAttackVars *ai_vars) {
    /* First frame of the attack: arm the element and start the timer. */
    if (ai_vars->StepInitialized == 0) {
        ai_vars->StepInitialized = AI_STEP_INITIALIZED;
        ai_vars->StepTimer = ai_vars->AttackDuration;
        return;
    }

    /* Count the hold timer down; keep holding while it is still positive. */
    s32 timer = ai_vars->StepTimer - 1;
    ai_vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    /* Hold time is over: clear the animation and leave the attack state. */
    object->CurAnim = 0;
    ExitAttackResult exited = exit_attack_state_object_exitAttackState(object);

    /* Run the cooldown only if the parameter pointer is set. */
    BattleObject *attack_params = ai_vars->ScratchObjectPtr;
    if (attack_params == NULL) {
        return;
    }
    u32 cooldown = exited.ai_or_collision_data;
    set_attack_param_cooldown(attack_params, &cooldown);
}

/* ai_attackHoldState(r5 = object, r7 = AI attack vars) */
Next ai_attackHoldState(void) {
    attack_hold_state(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepDispatch_80FB3F8 ── */
/* the handlers of off_80FB40C (typed functions, called directly) */
void ai_attack_step_sub_80FB424(BattleObject *object, AIAttackVars *attack_vars);
u32 ai_attack_step_commit_move(u32 carried_value, BattleObject *object, AIAttackVars *attackVars,
                               CollisionPanelsResult *panels);
void run_timed_attack_pose(BattleObject *object, AIAttackVars *attack_vars);
void charge_target_panel_attack(BattleObject *battleObj, AIAttackVars *aiVars, u32 lookupRoutine, u32 checkedIndex);
void attack_init_wait(BattleObject *obj, AIAttackVars *vars);
ExitAttackResult ai_attack_wait(BattleObject *obj, AIAttackVars *attack_vars);
/* Attack step dispatcher: calls the handler for the attack's attack step.
 * The handler table at A_off_80FB40C is indexed by the raw byte value (not
 * scaled by 4), as the original does. The handler's results stay in the
 * guest registers. r7 and lr are restored on return. */

/* Selectors of off_80FB40C (a byte offset; the ROM words, in order: 0x080fb425, 0x080fb495, 0x080fb4db, 0x080fb4ff, 0x080fb541, 0x080fb595). */
enum {
    RUN_AI_ATTACK_RESERVE_PANEL_STEP_80FB424 = 0,
    RUN_AI_ATTACK_STEP_COMMIT_MOVE = 4,
    RUN_AI_ATTACK_PLAY_WINDUP_ANIM_THEN_ADVANCE_80FB4DA = 8,
    RUN_AI_CHARGE_TARGET_PANEL_ATTACK = 12,
    RUN_AI_ATTACK_INIT_WAIT = 16,
    RUN_AI_ATTACK_WAIT_STATE = 20,
};

/* Look up the handler for the attack's attack step and run it. */
static void run_attack_step_handler_sub_80FB3F8(AIAttackVars *attack_vars, BattleObject *object,
                                                AIAttackVars *attack_vars_2) {
    u32 hit_element = attack_vars->AttackStep;
    switch (hit_element) {
    case RUN_AI_ATTACK_RESERVE_PANEL_STEP_80FB424:
        ai_attack_step_sub_80FB424(object, attack_vars_2);
        break;
    case RUN_AI_ATTACK_STEP_COMMIT_MOVE: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        ai_attack_step_commit_move(0, object, attack_vars_2, &panels);
        break;
    }
    case RUN_AI_ATTACK_PLAY_WINDUP_ANIM_THEN_ADVANCE_80FB4DA:
        run_timed_attack_pose(object, attack_vars_2);
        break;
    case RUN_AI_CHARGE_TARGET_PANEL_ATTACK:
        charge_target_panel_attack(object, attack_vars_2, 0, 0);
        break;
    case RUN_AI_ATTACK_INIT_WAIT:
        attack_init_wait(object, attack_vars_2);
        break;
    case RUN_AI_ATTACK_WAIT_STATE:
        ai_attack_wait(object, attack_vars_2);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* ai_attackStepDispatch_80FB3F8(r7 = attack vars): dispatches the attack's hit-element handler.
 * The handler may overwrite r7 and lr, so both are saved at entry and restored
 * before returning, as the original's pop {r7,pc} does. */
Next ai_attackStepDispatch_80FB3F8(void) {
    u32 return_address = LR;
    u32 attack_vars = R7;
    run_attack_step_handler_sub_80FB3F8(G(AIAttackVars, attack_vars), G(BattleObject, R5), G(AIAttackVars, R7));
    R7 = attack_vars;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── aiAttack_reservePanelStep_80FB424 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { FAILED_ATTACK_DURATION = 0x50 };

/* Attack setup failed: give the attack a duration and move on to the hit phase. */
static void attack_cannot_start(AIAttackVars *attack_vars) {
    attack_vars->AttackDuration = FAILED_ATTACK_DURATION;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
}

/* One AI step of an attack. Counts down the step timer while an attack is
 * running. Otherwise it starts the attack: check that the object can move,
 * choose and reserve a panel, then begin the attack animation. */
void ai_attack_step_sub_80FB424(BattleObject *object, AIAttackVars *attack_vars) {
    const Rec_byte_80FB484 *panel_rule;
    u32 required_panel_flags;
    u32 excluded_panel_flags;
    AiPanelPosition panel;

    if (attack_vars->StepInitialized != 0) {
        /* Attack already running: count the step timer down. */
        s32 time_left = attack_vars->StepTimer - 1;
        attack_vars->StepTimer = time_left;
        if (time_left > 0) {
            return;
        }
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        return;
    }

    /* Start the attack. */
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    if (!object_can_move(object)) {
        attack_cannot_start(attack_vars);
        return;
    }

    /* The panel flag table holds one entry per alliance. */
    panel_rule = &byte_80FB484[object->Alliance];
    required_panel_flags = panel_rule->unk_00;
    excluded_panel_flags = panel_rule->unk_04;

    /* Ask the attack's panel chooser for a panel; X is 0 when there is none. */
    panel = choose_ai_target_panel((uintptr_t)attack_vars->TargetObjectPtr, attack_vars->PanelChooseCallback,
                                   required_panel_flags, excluded_panel_flags, object, attack_vars);
    if (panel.x == 0) {
        attack_cannot_start(attack_vars);
        return;
    }

    /* Reserve the chosen panel and lock the object's sliding. */
    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    object->CurAnim = CUR_ANIM_DESPAWN;
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
}

/* aiAttack_reservePanelStep_80FB424: AI attack step. Inputs r5 = object, r7 = attack vars. */
Next aiAttack_reservePanelStep_80FB424(void) {
    ai_attack_step_sub_80FB424(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepCommitMove ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackStepCommitMove(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackStepCommitMove(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_attackStepCommitMove(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackStepCommitMove(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum {
    /* object flag bits dropped when the move is committed */
    ATTACK_STEP_CLEARED_OBJECT_FLAGS = 0x40
};

/* ai_attackStepCommitMove (0x080FB494): if the attack element is idle, start the move.
 * Otherwise count the step timer down, and when it reaches zero set AttackStep.
 * Returns carried_value unchanged, except after a commit, where it returns the
 * collision data address given back by setting the moving flag. */
u32 ai_attack_step_commit_move(u32 carried_value, BattleObject *object, AIAttackVars *attackVars,
                               CollisionPanelsResult *panels) {
    if (attackVars->StepInitialized == 0) {
        /* Begin the move */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;

        /* Snap the current panel to the future panel */
        u8 futurePanelX = object->FuturePanelX;
        u8 futurePanelY = object->FuturePanelY;
        object->PanelX = futurePanelX;
        object->PanelY = futurePanelY;

        /* Release the old reservation, refresh the position, and mark the object as moving */
        call_object_removePanelReserve_ai_attackStepCommitMove(futurePanelX, futurePanelY, (uintptr_t)object);
        call_object_setCoordinatesFromPanels_ai_attackStepCommitMove(object);
        *panels = update_collision_panels_object_updateCollisionPanels(object);
        call_object_clearFlag_ai_attackStepCommitMove(ATTACK_STEP_CLEARED_OBJECT_FLAGS, object);
        u32 collisionDataAddress =
            call_object_setFlag1_ai_attackStepCommitMove(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        return collisionDataAddress;
    }

    /* Count the step timer down; when it runs out, set the attack step */
    u16 timer = attackVars->StepTimer;
    s32 remaining = timer - 1;
    attackVars->StepTimer = remaining;
    if (remaining <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
    return carried_value;
}

/* ai_attackStepCommitMove(r1 = unused on entry, r5 = object, r7 = attack vars) -> r1 */
Next ai_attackStepCommitMove(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = ai_attack_step_commit_move(R1, G(BattleObject, R5), G(AIAttackVars, R7), &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_playWindupAnimThenAdvance_80FB4DA ── */
enum {
    WINDUP_ANIM_FRAMES = 0x19, /* how long the windup pose is held */
};

/* Two-step attack state: on the first frame, start the pose and its timer;
 * afterwards count the timer down and write AttackStep once it expires.
 * StepInitialized doubles as the "already started" marker here. */
void run_timed_attack_pose(BattleObject *object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_WAIT_TIMER;
        attack_vars->StepTimer = WINDUP_ANIM_FRAMES;
        return;
    }

    /* signed result of the unsigned halfword minus one: a timer of 0 also expires */
    s32 time_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = time_left;
    if (time_left <= 0) {
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }
}

/* aiAttack_playWindupAnimThenAdvance_80FB4DA(r5 = battle object, r7 = its AI attack vars) */
Next aiAttack_playWindupAnimThenAdvance_80FB4DA(void) {
    run_timed_attack_pose(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chargeTargetPanelAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPickResult_sub_80FB886 pick_target_panel_sub_80FB886(BattleObject *battleObj, AIAttackVars *aiVars);
typedef struct {
    u32 panelX;
    u32 panelY;
    u32 unused;
} call_sub_80FB886_result;
/* generated wrapper: aiAttack_pickChargeTargetColumn_80FB886 calls its typed function pick_target_panel_sub_80FB886 directly (C values, no guest registers) */
static inline call_sub_80FB886_result call_sub_80FB886(BattleObject *battleObj, AIAttackVars *aiVars) {
    PanelPickResult_sub_80FB886 result = pick_target_panel_sub_80FB886(battleObj, aiVars);
    return (call_sub_80FB886_result){result.r0, result.r1, result.r3};
}

PanelHighlight highlight_panel_with_lookup(u32 column, u32 row, u32 lookupRoutine, u32 checkedIndex);

enum {
    CHARGE_BLINK_OFF_BIT_ai_chargeTargetPanelAttack =
        4 /* the target panel is not highlighted while this bit of the cycle counter is set */
};

/* ai_chargeTargetPanelAttack (080FB4FE): the charge step of the AI attack. battleObj is the attacking
 * battle object, aiVars its AI attack variables; lookupRoutine and checkedIndex are handed on to the
 * panel highlight. */

void charge_target_panel_attack(BattleObject *battleObj, AIAttackVars *aiVars, u32 lookupRoutine, u32 checkedIndex) {
    if (aiVars->StepInitialized == 0) {
        /* First frame: start the charge and aim at the target panel. */
        call_sub_80FB886_result target;

        aiVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_STEP_BACK;
        target = call_sub_80FB886(battleObj, aiVars);
        aiVars->TargetPanelX = target.panelX;
        aiVars->TargetPanelY = target.panelY;

        aiVars->StepTimer = aiVars->AttackBoost2;
        aiVars->ChargeCycles = 0;
        return;
    }

    /* Charging: advance the cycle counter and blink the highlight on the target panel. */
    {
        u32 cycles = aiVars->ChargeCycles + 1;
        aiVars->ChargeCycles = cycles;

        if ((cycles & CHARGE_BLINK_OFF_BIT_ai_chargeTargetPanelAttack) == 0) {
            highlight_panel_with_lookup(aiVars->TargetPanelX, aiVars->TargetPanelY, lookupRoutine, checkedIndex);
        }
    }

    /* Count down the step timer. When it runs out, signal the next part of the attack. */
    {
        s32 stepTimer = aiVars->StepTimer - 1;

        aiVars->StepTimer = stepTimer;
        if (stepTimer <= 0) {
            aiVars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
        }
    }
}

Next ai_chargeTargetPanelAttack(void) {
    charge_target_panel_attack(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    RETURN_TO_CALLER();
}

/* ── ai_attackInitWait ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

u32 spawn_type3_as_type83(u32 panelX, u32 panelY, u32 element, u32 z, u32 spawnParams, BattleObject *parent,
                          u32 damage);

ObjectFlip read_object_flip(BattleObject *obj);

/* The first frame yields the attacker's X and Z; later frames hand back the
 * values the handler was entered with. */

enum {
    INIT_WAIT_ANIM = 0x17,
    INIT_WAIT_COUNTER = 0x12, /* counter-hit window */
    INIT_WAIT_SOUND = 0xFF,
    INIT_WAIT_FRAMES = 0x23,
    INIT_WAIT_NEXT = 0x14 /* stored over the step and init flag when the wait ends */
};

/* First frame: pose the attacker, open the counter window, play the sound,
 * spawn the attack object and start the wait timer. Later frames: count the
 * timer down and move the attack on once it runs out. */
void attack_init_wait(BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = INIT_WAIT_ANIM;

        /* the sound call takes the AI data address the counter setup returns as its parameter */
        CounterResult counter = set_counter_time(INIT_WAIT_COUNTER, obj, 0);
        play_sound_effect(INIT_WAIT_SOUND, (uintptr_t)counter.ai_data);

        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        u32 init_flag = vars->HitElementFlags;
        u32 tier = vars->AttackVariant;
        /* both target panel bytes are read together as one halfword */
        u32 target = *(const u16 *)&vars->TargetPanelX << 8;
        u32 damage = vars->DamageAndExtraDamage;
        spawn_type3_as_type83(panel_x, panel_y, init_flag, target, tier | target, obj, damage);

        /* the original builds a value from the flip and then discards it */
        read_object_flip(obj);

        vars->StepTimer = INIT_WAIT_FRAMES;
    } else {
        s32 timer = vars->StepTimer - 1;
        vars->StepTimer = timer;
        if (timer <= 0) {
            vars->StepAndInitFlag = INIT_WAIT_NEXT;
        }
    }
}

Next ai_attackInitWait(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    attack_init_wait(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Value written to StepInitialized once the wait has been set up. This state
 * uses that byte as its "already initialized" marker. */

/* Wait state of an AI attack: on the first frame, switch to animation 0 and start the timer from
 * AttackDuration. */
ExitAttackResult ai_attack_wait(BattleObject *obj, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    /* Signed test on the unwrapped value: a timer of 0 or 1 ends the wait. */
    s32 time_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = time_left;
    if (time_left <= 0) {
        return exit_attack_state_object_exitAttackState(obj);
    }

    return ATTACK_GOES_ON;
}

Next ai_attackWaitState(void) {
    ExitAttackResult result = ai_attack_wait(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchStateStep ── */
/* the handlers of off_80FB5CC (typed functions, called directly) */
void panel_move_step_sub_80FB5E0(BattleObject *object, AIAttackVars *state, u32 *last_value, u32 *last_address);
u32 ai_move_object_to_target_panel(BattleObject *object, AIAttackVars *ai, u32 previousCollisionData,
                                   CollisionPanelsResult *panels);
PreActionWaitResult battle_step_pre_action_wait(BattleObject *object, AIAttackVars *state, u32 actor_type_or_mask,
                                                u32 collision_address);
void battle_sweep_tick(BattleObject *object, AIAttackVars *sweep, u32 *last_value, u32 *last_address);
ExitAttackResult attack_state_timer_tick(BattleObject *owner, AIAttackVars *state);

/* Selectors of off_80FB5CC (a byte offset; the ROM words, in order: 0x080fb5e1, 0x080fb651, 0x080fb697, 0x080fb6c1, 0x080fb701). */
enum {
    RUN_AI_ATTACK_RESERVE_PANEL_THEN_WAIT_STEP_80FB5E0 = 0,
    RUN_AI_MOVE_OBJECT_TO_TARGET_PANEL = 4,
    RUN_BATTLE_STEP_PRE_ACTION_WAIT = 8,
    RUN_BATTLE_SWEEP_TICK = 12,
    RUN_OBJECT_ATTACK_STATE_TIMER_TICK = 16,
};

/* Run the current step of an AI attack's state machine. The first byte of the
 * state block is the step, stored as a byte offset into the handler table:
 * aiAttack_reservePanelThenWaitStep_80FB5E0, ai_moveObjectToTargetPanel, battle_stepPreActionWait,
 * battleSweepTick, object_attackStateTimerTick. */
static u32 dispatch_state_step(AIAttackVars *state, BattleObject *object, u32 *last_value, u32 *last_address) {
    u8 step = state->AttackStep;

    u32 status = step;
    *last_value =
        off_80FB5CC[step / sizeof(*off_80FB5CC)]; /* the original enters the handler with this in the register */
    switch (step) {
    case RUN_AI_ATTACK_RESERVE_PANEL_THEN_WAIT_STEP_80FB5E0:
        panel_move_step_sub_80FB5E0(object, state, last_value, last_address);
        break;
    case RUN_AI_MOVE_OBJECT_TO_TARGET_PANEL: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        *last_value = ai_move_object_to_target_panel(object, state, *last_value, &panels);
        *last_address = (*last_address & ~panels.done_mask) | panels.old_y;
        break;
    }
    case RUN_BATTLE_STEP_PRE_ACTION_WAIT: {
        PreActionWaitResult result = battle_step_pre_action_wait(object, state, *last_value, *last_address);
        *last_value = result.actor_type_or_mask;
        *last_address = result.collision_address;
        break;
    }
    case RUN_BATTLE_SWEEP_TICK:
        battle_sweep_tick(object, state, last_value, last_address);
        break;
    case RUN_OBJECT_ATTACK_STATE_TIMER_TICK: {
        ExitAttackResult result = attack_state_timer_tick(object, state);
        *last_value = (*last_value & result.goes_on) | result.ai_or_collision_data;
        *last_address = (*last_address & result.keep_mask) | result.ai_data;
        break;
    }
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
    return status;
}

/* ai_dispatchStateStep(r7 = state block); outputs are whatever the step handler leaves */
Next ai_dispatchStateStep(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R0 = dispatch_state_step(G(AIAttackVars, R7), G(BattleObject, R5), &R1, &R3);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_reservePanelThenWaitStep_80FB5E0 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    STEP_FINISH = 4,      /* step that follows the wait */
    STEP_NO_PANEL = 0x10, /* step taken when no panel could be chosen */
    /* ticks given to the despawn animation; a wait to leave the panel, not an attack telegraph */
    DESPAWN_WAIT_TICKS = 4,
    RECOVER_DURATION = 0x50
};

/* First run: if the object can move and its chooser finds a panel, reserve it, block sliding,
 * start the despawn animation and a short wait; otherwise go to the recovery step.
 * Later runs count the wait down and then finish the step.
 * Returns the immobile flag mask, chosen panel row or collision data address, else moveDetail.
 * panelCheckValue receives the chooser's excluded flags, then the index checked by the reservation. */
static u32 run_panel_move_step(BattleObject *object, AIAttackVars *state, u32 moveDetail, u32 *panelCheckValue) {
    if (state->StepInitialized != 0) {
        s32 timer = state->StepTimer - 1;
        state->StepTimer = timer;
        if (timer > 0) {
            return moveDetail;
        }
        state->StepAndInitFlag = STEP_FINISH;
        return moveDetail;
    }

    state->StepInitialized = AI_STEP_INITIALIZED;
    bool canMove = object_can_move(object);
    moveDetail = OBJECT_IMMOBILE_FLAGS;
    if (canMove) {
        const Rec_byte_80FB640 *filter = &byte_80FB640[object->Alliance];
        u32 requiredFlags = filter->unk_00;
        u32 excludedFlags = filter->unk_04;
        /* set before the chooser runs, which may replace it */
        *panelCheckValue = excludedFlags;
        AiPanelPosition panel = choose_ai_target_panel((uintptr_t)state->TargetObjectPtr, state->PanelChooseCallback,
                                                       requiredFlags, excludedFlags, object, state);
        moveDetail = panel.y;
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            ReservePanelAttempt attempt = reserve_panel_with_lookup(panel.x, panel.y, (ObjectHeader *)object);
            *panelCheckValue = attempt.checkedIndex;
            SetFlagResult flagged = object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object->CurAnim = CUR_ANIM_DESPAWN;
            state->StepTimer = DESPAWN_WAIT_TICKS;
            return (uintptr_t)flagged.collisionData;
        }
    }

    state->AttackDuration = RECOVER_DURATION;
    state->StepAndInitFlag = STEP_NO_PANEL;
    return moveDetail;
}

/* The same; LAST_VALUE and LAST_ADDRESS are kept or replaced as above. */
void panel_move_step_sub_80FB5E0(BattleObject *object, AIAttackVars *state, u32 *last_value, u32 *last_address) {
    *last_value = run_panel_move_step(object, state, *last_value, last_address);
}

/* aiAttack_reservePanelThenWaitStep_80FB5E0: inputs r5 (object), r7 (state block). */
Next aiAttack_reservePanelThenWaitStep_80FB5E0(void) {
    panel_move_step_sub_80FB5E0(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    RETURN_TO_CALLER();
}

/* ── ai_moveObjectToTargetPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_moveObjectToTargetPanel(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_moveObjectToTargetPanel(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_moveObjectToTargetPanel(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_moveObjectToTargetPanel(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum {
    AI_STEP_AFTER_PANEL_MOVE = 8,
    PANEL_MOVE_CLEAR_MASK = 0x40,
    /* This delay follows a panel move rather than an attack intro. */
    PANEL_MOVE_WAIT_FRAMES = 10
};

u32 ai_move_object_to_target_panel(BattleObject *object, AIAttackVars *ai, u32 previousCollisionData,
                                   CollisionPanelsResult *panels) {
    if (ai->StepInitialized != 0) {
        /* Advance the AI step when the movement delay expires. */
        s32 framesLeft = ai->StepTimer - 1;
        ai->StepTimer = framesLeft;
        if (framesLeft <= 0) {
            ai->StepAndInitFlag = AI_STEP_AFTER_PANEL_MOVE;
        }
        return previousCollisionData;
    }

    ai->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_ANIM_WAIT;

    /* Occupy the target panel and release its reservation. */
    u8 targetX = object->FuturePanelX;
    u8 targetY = object->FuturePanelY;
    object->PanelX = targetX;
    object->PanelY = targetY;
    call_object_removePanelReserve_ai_moveObjectToTargetPanel(targetX, targetY, (uintptr_t)object);

    call_object_setCoordinatesFromPanels_ai_moveObjectToTargetPanel(object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);

    /* Mark the object as moving for the duration of the delay. */
    call_object_clearFlag_ai_moveObjectToTargetPanel(PANEL_MOVE_CLEAR_MASK, object);
    u32 collisionData =
        call_object_setFlag1_ai_moveObjectToTargetPanel(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    ai->StepTimer = PANEL_MOVE_WAIT_FRAMES;
    return collisionData;
}

/* ai_moveObjectToTargetPanel: r5 = object, r7 = AI state; returns r1. */
Next ai_moveObjectToTargetPanel(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    R1 = ai_move_object_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y;
    RETURN_TO_CALLER();
}

/* ── battle_stepPreActionWait ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    STEP_COUNT_DOWN = 4,            /* step: the wait timer is running */
    PRE_ACTION_COUNTER_TIME = 0x12, /* counter time set when the wait starts */
    ACTION_AFTER_WAIT = 0xC         /* action entered once the wait runs out */
};

/* The two values from setting the counter time that callers of the wait step see. */

/* battle_stepPreActionWait: 080FB696-080FB6C0 THUMB
 *
 * Pre-action wait step for a battle object. On the first frame it starts the
 * step-back pose, sets the counter time and loads the wait timer. After that
 * it counts the timer down and, once it is no longer positive, moves on to the
 * next action with its step reset.
 */
PreActionWaitResult battle_step_pre_action_wait(BattleObject *object, AIAttackVars *state, u32 actor_type_or_mask,
                                                u32 collision_address) {
    PreActionWaitResult result = {actor_type_or_mask, collision_address};

    if (state->StepInitialized == 0) {
        state->StepInitialized = STEP_COUNT_DOWN;
        object->CurAnim = CUR_ANIM_STEP_BACK;
        CounterResult counter = set_counter_time(PRE_ACTION_COUNTER_TIME, object, collision_address);
        state->StepTimer = state->AttackBoost2;
        result.actor_type_or_mask = counter.actor_type_or_mask;
        result.collision_address = counter.collision_address;
        return result;
    }

    /* The test is signed, so a timer that was already 0 also ends the wait. */
    s32 remaining = state->StepTimer - 1;
    state->StepTimer = remaining;
    if (remaining > 0) {
        return result;
    }

    state->StepAndInitFlag = ACTION_AFTER_WAIT;
    return result;
}

/* battle_stepPreActionWait(r5 = object, r7 = state) -> r1, r3 */
Next battle_stepPreActionWait(void) {
    PreActionWaitResult result = battle_step_pre_action_wait(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result.actor_type_or_mask;
    R3 = result.collision_address;
    RETURN_TO_CALLER();
}

/* ── battleSweepTick ── */
ChildSpawnValues80D5C00 spawn_attack_at_own_panel(u32 spawn_z, BattleObject *object, AIAttackVars *attack);

void call_sub_80D5C00_at_object_panel(u32 arg3, BattleObject *object, AIAttackVars *params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleSweepTick(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SWEEP_START_SOUND_battleSweepTick = 0x120, /* sound played when a sweep starts */
    SWEEP_FINISHED_STEP = 0x10                 /* step set once the last sweep is used up */
};

/* battleSweepTick: advances a battle object's sweep effect.
 * Idle (StepInitialized is 0): arm the sweep, spawn the child at the panel,
 * play its sound, and load the step timer from SubStepIndex.
 * Running: count the timer down. When it runs out, consume one sweep; end the
 * effect once none are left. */
void battle_sweep_tick(BattleObject *object, AIAttackVars *sweep, u32 *last_value, u32 *last_address) {
    if (sweep->StepInitialized == 0) {
        sweep->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_PANEL_MOVE;
        ChildSpawnValues80D5C00 child = spawn_attack_at_own_panel(*last_address, object, sweep);
        *last_value = child.panelXOrFlagBit;
        *last_address = child.elementOrAlliance;
        call_PlaySoundEffect_battleSweepTick(SWEEP_START_SOUND_battleSweepTick,
                                             0); /* only the sound id selects what plays */
        sweep->StepTimer = sweep->SubStepIndex;
        return;
    }

    /* Timer still running: the signed result decides whether to keep waiting. */
    s32 timer = sweep->StepTimer - 1;
    sweep->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    s32 sweeps_left = sweep->TimerOrCycles - 1;
    sweep->TimerOrCycles = sweeps_left;
    if (sweeps_left > 0) {
        sweep->StepInitialized = 0; /* go idle for the next sweep */
    } else {
        sweep->StepAndInitFlag = SWEEP_FINISHED_STEP; /* also clears StepInitialized */
    }
}

/* battleSweepTick(r3 = spawn Z, r5 = object, r7 = attack vars) -> r1, r3 */
Next battleSweepTick(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    battle_sweep_tick(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_attackStateTimerTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Attack-state timer tick. The state block (r7) holds a phase byte at +0x01 and a 16-bit countdown at +0x10,
 * with a reload value at +0x18. The owner (r5) has a byte at +0x10 that is cleared when a phase restarts. When
 * the countdown runs out, the attack state is exited. */
#define ATTACK_PHASE_RESTART 4

ExitAttackResult attack_state_timer_tick(BattleObject *owner, AIAttackVars *state) {
    if (state->StepInitialized == 0) {
        /* Phase finished: start the next one and reload the countdown. */
        state->StepInitialized = ATTACK_PHASE_RESTART;
        owner->CurAnim = 0;
        state->StepTimer = state->AttackDuration;
        return ATTACK_GOES_ON;
    }

    /* Count down one tick. The exit fires when the new value is not above zero. */
    s32 remaining = state->StepTimer - 1;
    state->StepTimer = remaining;
    if (remaining > 0) {
        return ATTACK_GOES_ON;
    }

    return exit_attack_state_object_exitAttackState(owner);
}

/* object_attackStateTimerTick(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next object_attackStateTimerTick(void) {
    ExitAttackResult result = attack_state_timer_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & result.goes_on) | result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── object_pickRandomPanelAvoidingColumn ── */
s32 scan_panels_filtered(u32 ignore_row, u32 wanted_set, u32 wanted_clear, u8 *panel_list);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);

enum {
    PANEL_LIST_CAPACITY = 0x18, /* bytes of the frame left for the panel list */
    PANEL_FRAME_SIZE = 0x2C,    /* stack the function takes: saved words and locals */
    PANEL_ENTRY_X_MASK = 7      /* a list entry is column | row << 4 */
};

/* Stack locals, layout as this function uses it: the two panel filters and the list of matching panels. */
typedef struct {
    u32 wanted_set;
    u32 wanted_clear;
    u8 panel_list[PANEL_LIST_CAPACITY];
} PickPanelFrame;

typedef struct {
    u32 panel_x;
    u32 panel_y;
} PanelPick_object_pickRandomPanelAvoidingColumn;

/* Pick a random panel that passes the filters, first skipping the row of the object, then
 * allowing any panel but its own. With no candidate at all, return the object's own panel. */
static PanelPick_object_pickRandomPanelAvoidingColumn pick_random_panel_avoiding_column(PickPanelFrame *frame,
                                                                                        BattleObject *object,
                                                                                        u32 wanted_set,
                                                                                        u32 wanted_clear) {
    PanelPick_object_pickRandomPanelAvoidingColumn pick;
    s32 count;

    frame->wanted_set = wanted_set;
    frame->wanted_clear = wanted_clear;

    count = scan_panels_filtered(object->PanelY, frame->wanted_set, frame->wanted_clear, frame->panel_list);
    if (count == 0) {
        count = get_other_panels_filtered(frame->wanted_set, frame->wanted_clear, object, frame->panel_list);
    }

    if (count != 0) {
        /* the random value is non-negative, so the remainder is a valid index */
        s32 roll = step_positive_rng().value;
        u32 entry = frame->panel_list[roll % count];
        pick.panel_x = entry & PANEL_ENTRY_X_MASK;
        pick.panel_y = entry >> 4;
    } else {
        pick.panel_x = object->PanelX;
        pick.panel_y = object->PanelY;
    }
    return pick;
}

Next object_pickRandomPanelAvoidingColumn(void) {
    u32 entry_r7 = R7; /* the original pops r7 back to its entry value on exit */
    /* register form: the panel filters and the list are stack locals of the original, so SP is
     * lowered over the frame for the duration of the calls */
    SP -= PANEL_FRAME_SIZE;
    PanelPick_object_pickRandomPanelAvoidingColumn pick =
        pick_random_panel_avoiding_column(G(PickPanelFrame, SP), G(BattleObject, R5), R2, R3);
    SP += PANEL_FRAME_SIZE;
    R7 = entry_r7;
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    RETURN_TO_CALLER();
}

/* ── aiAttack_findCheckedPanelInRow_80FB76A ── */
PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

typedef struct {
    u32 position;  /* the checked panel, or 0 if none */
    u32 panel_row; /* the row that was searched */
} CheckedPanelInRow;

/* Finds the closest panel in the object's row that passes the caller's parameter check.
 * The search uses the owner's alliance and that alliance's pair of panel masks.
 * The position is 0 if the search finds no panel or the panel fails the check.
 * *mask_left receives the "must be clear" mask of the panel test about to be made or last made;
 * the parameter check may then replace it with its own leftover value. */
static CheckedPanelInRow find_closest_checked_panel(BattleObject *object, BattleObject *owner, u32 wanted_set,
                                                    u32 wanted_clear, u32 caller_value, u32 *mask_left) {
    u32 panel_row = object->PanelY;
    u32 alliance = owner->Alliance;
    const Rec_byte_80FB7A4 *search_masks = &byte_80FB7A4[alliance]; /* 8-byte table entry per alliance */
    u32 search_set = search_masks->unk_00;
    u32 search_clear = search_masks->unk_04;

    PanelSearchWithCompare found = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(
        alliance, panel_row, search_set, search_clear, caller_value, owner);
    if (found.search.position == 0) {
        *mask_left = search_clear;
        return (CheckedPanelInRow){0, panel_row};
    }

    /* stored ahead of the check, so that what the check leaves there is kept */
    *mask_left = wanted_clear;
    PanelCheckResult_object_checkPanelParameters check =
        test_panel_with_checked_index(found.search.position, panel_row, wanted_set, wanted_clear, mask_left).check;
    if (check.result == 0) {
        return (CheckedPanelInRow){0, panel_row};
    }

    return (CheckedPanelInRow){found.search.position, panel_row};
}

/* aiAttack_findCheckedPanelInRow_80FB76A(r0 = object, r2 = wanted set, r3 = wanted clear, r5 = owner)
 * -> r0 = panel or 0, r1 = searched row, r3 = mask left by the last panel test */
Next aiAttack_findCheckedPanelInRow_80FB76A(void) {
    CheckedPanelInRow panel = find_closest_checked_panel(G(BattleObject, R0), G(BattleObject, R5), R2, R3, R4, &R3);
    R0 = panel.position;
    R1 = panel.panel_row;
    RETURN_TO_CALLER();
}

/* ── object_getPanelRowInColumn ── */
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
typedef struct {
    u32 result;
    u32 value;
    u32 forbidden_flags;
} call_object_getPanelsInColumnIgnoreRowFiltered_result_object_getPanelRowInColumn;
/* generated wrapper: object_getPanelsInColumnIgnoreRowFiltered calls its typed function scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered directly (C values, no guest registers) */
static inline call_object_getPanelsInColumnIgnoreRowFiltered_result_object_getPanelRowInColumn
call_object_getPanelsInColumnIgnoreRowFiltered_object_getPanelRowInColumn(u32 column, u32 ignored_row,
                                                                          u32 required_flags, u32 forbidden_flags,
                                                                          u8 *out_panels) {
    u32 result = scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(column, ignored_row, required_flags,
                                                                             forbidden_flags, out_panels);
    return (call_object_getPanelsInColumnIgnoreRowFiltered_result_object_getPanelRowInColumn){result, 4,
                                                                                              forbidden_flags};
}

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_object_getPanelRowInColumn(void) {
    return step_positive_rng().value;
}

PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* object_getPanelRowInColumn: 080FB7B4-080FB812 THUMB
 *
 * Picks a panel for the object, starting from the edge column chosen by the
 * owner's alliance and the object's current row. If that panel passes the flag
 * check it is returned as is. Otherwise the other rows of the column are
 * scanned and one of the matching panels is picked at random. The column
 * result is 0 when no panel matches.
 */

enum {
    LEFT_EDGE_COLUMN = 1,
    RIGHT_EDGE_COLUMN = 6,
    PACKED_PANEL_COLUMN_MASK = 7 /* list entry: column in the low bits, row in the high nibble */
};

typedef struct {
    u32 column;
    u32 row;
} PanelPickResult_object_getPanelRowInColumn;

/* Edge column to search, by the owner's alliance. */
static u32 panel_search_column(BattleObject *owner) {
    if (owner->Alliance != 0) {
        return RIGHT_EDGE_COLUMN;
    }
    return LEFT_EDGE_COLUMN;
}

/* third_out is the function's third result. It is left as the panel check left
 * it when the current row passes. Otherwise it gets the forbidden flags (no
 * match) or the |quotient| of the random pick's division. */
static PanelPickResult_object_getPanelRowInColumn get_panel_row_in_column(BattleObject *object, u32 required_flags,
                                                                          u32 forbidden_flags, BattleObject *owner,
                                                                          u8 *panel_list, u32 *third_out) {
    PanelPickResult_object_getPanelRowInColumn out;
    u32 current_row = object->PanelY;
    u32 column = panel_search_column(owner);
    PanelCheckResult_object_checkPanelParameters check =
        test_panel_with_checked_index(column, current_row, required_flags, forbidden_flags, third_out).check;

    /* The panel in the current row passes: use it. */
    if (check.result != 0) {
        out.column = column;
        out.row = current_row;
        return out;
    }

    /* The column is worked out again after the check, as in the original. */
    column = panel_search_column(owner);
    call_object_getPanelsInColumnIgnoreRowFiltered_result_object_getPanelRowInColumn listed =
        call_object_getPanelsInColumnIgnoreRowFiltered_object_getPanelRowInColumn(column, current_row, required_flags,
                                                                                  forbidden_flags, panel_list);
    u32 count = listed.result;

    /* No matching panel. */
    if (count == 0) {
        out.column = 0;
        out.row = listed.value;
        *third_out = listed.forbidden_flags;
        return out;
    }

    /* Pick a random list entry: signed division, the remainder is the index. */
    u32 rng = call_GetPositiveSignedRNG_object_getPanelRowInColumn();
    s32 numerator = rng;
    s32 divisor = count;
    s32 quotient = numerator / divisor;
    s32 remainder = numerator % divisor;

    u32 panel = panel_list[remainder];
    out.column = panel & PACKED_PANEL_COLUMN_MASK;
    out.row = panel >> 4;
    *third_out = quotient < 0 ? -quotient : quotient;
    return out;
}

/* object_getPanelRowInColumn(r0 = object, r2 = required flags, r3 = forbidden flags, r5 = owner) -> r0 r1 r3 r7 */
Next object_getPanelRowInColumn(void) {
    /* register form: the 0x30-byte frame is reserved on the guest stack so
     * the 24-byte panel list sits at SP+0xC, the address the callee takes in r7. */
    SP -= 0x30;
    u32 held_r7 = R7;
    PanelPickResult_object_getPanelRowInColumn res =
        get_panel_row_in_column(G(BattleObject, R0), R2, R3, G(BattleObject, R5), G(u8, SP + 0xC), &R3);
    SP += 0x30;
    R0 = res.column;
    R1 = res.row;
    R7 = held_r7;
    RETURN_TO_CALLER();
}

/* ── battle_getClosestMatchingPanelFromOpponentSide ── */
PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);

typedef struct {
    u32 position;  /* what the panel search found, 0 if no panel qualified */
    u32 targetRow; /* row the search was made with */
} ClosestOpposingPanel;

/* Find the closest panel on the opposing side that matches the caller's filters,
 * searching with respect to the row that `target` stands in and the alliance of `self`. */
static ClosestOpposingPanel get_closest_matching_panel_from_opponent_side(BattleObject *target, BattleObject *self,
                                                                          u32 wantedSet, u32 wantedClear,
                                                                          u32 callerValue) {
    u8 row = target->PanelY;
    u8 alliance = self->Alliance;

    PanelSearchWithCompare found = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(
        alliance, row, wantedSet, wantedClear, callerValue, self);

    return (ClosestOpposingPanel){found.search.position, row};
}

/* battle_getClosestMatchingPanelFromOpponentSide: the target object, the two panel filters
 * and the caller's own battle object come in as arguments; returns the panel found and
 * the target's row. The filters and the caller's values are kept across the search. */
Next battle_getClosestMatchingPanelFromOpponentSide(void) {
    u32 wantedSet = R2, wantedClear = R3, callerValue = R4, callerObject = R5;
    ClosestOpposingPanel closest = get_closest_matching_panel_from_opponent_side(
        G(BattleObject, R0), G(BattleObject, callerObject), wantedSet, wantedClear, callerValue);
    R0 = closest.position;
    R1 = closest.targetRow;
    R2 = wantedSet, R3 = wantedClear, R4 = callerValue, R5 = callerObject;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnQuakeCollisionInFront_80FB81E ── */
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    QUAKE_REGION_COLOR_BYTES = 0x06050A01, /* stored in the region's extra vars */
    QUAKE_REGION_EXTRA_PARAM = 3           /* passed to the region spawn along with the damage */
};

/* Spawn the quake's collision region one panel in front of the object, on the same row.
 * The region takes its element from the attack vars and copies its side from the object. */
void spawn_quake_collision_in_front(BattleObject *object, AIAttackVars *attack_vars) {
    u32 column = front_direction_of(object).facing_multiplier + object->PanelX;
    u32 row = object->PanelY;
    u32 element = attack_vars->HitElementFlags;

    spawn_collision_region_impl(column, row, element, 0, QUAKE_REGION_COLOR_BYTES, object,
                                attack_vars->DamageAndExtraDamage, QUAKE_REGION_EXTRA_PARAM);
}

/* aiAttack_spawnQuakeCollisionInFront_80FB81E(r5 = object, r7 = attack vars) */
Next aiAttack_spawnQuakeCollisionInFront_80FB81E(void) {
    spawn_quake_collision_in_front(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildAtPanelFromParams_80FB874 ── */
ChildSpawnValues80D5C00 spawn_child_object_80D5C00(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                   BattleObject *parent, u32 damage);

/* Spawn the attack object 0x84 on the object's own panel, with the attack's element, variant and damage. */
ChildSpawnValues80D5C00 spawn_attack_at_own_panel(u32 spawn_z, BattleObject *object, AIAttackVars *attack) {
    return spawn_child_object_80D5C00(object->PanelX, object->PanelY, attack->HitElementFlags, spawn_z,
                                      attack->AttackVariant, object, attack->DamageAndExtraDamage);
}

/* battleObject_spawnChildAtPanelFromParams_80FB874(r3 = spawn Z, r5 = battle object, r7 = attack vars) -> r1, r3 */
Next battleObject_spawnChildAtPanelFromParams_80FB874(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    ChildSpawnValues80D5C00 child = spawn_attack_at_own_panel(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = child.panelXOrFlagBit;
    R3 = child.elementOrAlliance;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickChargeTargetColumn_80FB886 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_sub_80FB886(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_80FB886(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

enum { CHARGE_RIGHTMOST_COLUMN = 6 };

/* Aim at the target's column if it lies ahead on the attacker's row.
 * Keep the previous distance when the projected panel is outside the grid. */
static PanelPickResult_sub_80FB886 pick_charge_target_column_sub_80FB886(BattleObject *battleObj, AIAttackVars *aiVars,
                                                                         u32 previousDistance) {
    u32 direction = call_object_getEnemyDirection_sub_80FB886(battleObj);
    BattleObject *targetObj = aiVars->TargetObjectPtr;
    u32 targetColumn = targetObj->PanelX;
    u32 row = battleObj->PanelY;
    u32 distance = previousDistance;
    u32 column;

    if (call_object_isValidPanel_sub_80FB886(targetColumn, row)) {
        distance = (targetColumn - battleObj->PanelX) * direction;
        if ((s32)distance > 0) {
            return (PanelPickResult_sub_80FB886){targetColumn, row, distance};
        }
    }

    /* Otherwise charge toward the far edge of the battlefield. */
    if (battleObj->Alliance != 0) {
        column = 1;
    } else {
        column = CHARGE_RIGHTMOST_COLUMN;
    }

    return (PanelPickResult_sub_80FB886){column, row, distance};
}

/* Direct callers use zero distance for an invalid panel. */
PanelPickResult_sub_80FB886 pick_target_panel_sub_80FB886(BattleObject *battleObj, AIAttackVars *aiVars) {
    return pick_charge_target_column_sub_80FB886(battleObj, aiVars, 0);
}

Next aiAttack_pickChargeTargetColumn_80FB886(void) {
    PanelPickResult_sub_80FB886 res =
        pick_charge_target_column_sub_80FB886(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R0 = res.r0;
    R1 = res.r1;
    RETURN_TO_CALLER();
}
