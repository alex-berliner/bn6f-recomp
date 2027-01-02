/*
 * battle/enemies/tomahawkman_ai.c
 * The AI of TomahawkMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_callEnemyAiActionByScriptId ── */
/* battle_callEnemyAiActionByScriptId: 080F8428-080F8448 THUMB
 *
 * Runs the enemy AI action handler selected by the current AI script id.
 * The handler table at off_80F8444 is indexed by the raw script id byte
 * (a byte offset into the table); it holds a single handler. */

u32 ai_enemy_action(BattleObject *battle, AIState *ai_state, AIAttackVars *vars);

enum {
    AI_SCRIPT_ENEMY_BATTLE_AI = 0, /* byte offset of the handler in the table */
    AI_STATE_BYTES = 0x20
};

/* The AI data of a battle object, layout as this function uses it: the AI
 * state, followed by the attack variables of the AI action. */
typedef struct {
    u8 pad_00[0x80];
    u8 State[AI_STATE_BYTES];
    u8 AttackVars[];
} EnemyAiRecord;

static void run_enemy_ai_action(BattleObject *battle_object, u32 action_result) {
    EnemyAiRecord *record = (EnemyAiRecord *)battle_object->AIDataPtr;
    AIState *ai_state = (AIState *)record->State;
    AIAttackVars *attack_vars = (AIAttackVars *)record->AttackVars;

    switch (ai_state->ScriptId) {
    case AI_SCRIPT_ENEMY_BATTLE_AI:
        action_result = ai_enemy_action(battle_object, ai_state, attack_vars);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* battle_callEnemyAiActionByScriptId(r5 = battle object) */
Next battle_callEnemyAiActionByScriptId(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    run_enemy_ai_action(G(BattleObject, R5), R3);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiEnemyAiActionHandler_80F8448 ── */
u32 distance_to_opposing_battler(BattleObject *self);
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
FindPlayerResult find_player_actor(u32 alliance);

u32 load_attack_vars(u32 entryIndex, BattleObject *battleObject);
/* generated wrapper: battle_aiLoadAttackVarsFromTables calls its typed function load_attack_vars directly (C values, no guest registers) */
static inline u32 call_battle_aiLoadAttackVarsFromTables(u32 entryIndex, BattleObject *battleObject) {
    return load_attack_vars(entryIndex, battleObject);
}

u32 sub_80F85D4_body(BattleObject *tier_index);
/* generated wrapper: battle_getAiTierByte_80F85D4 calls its typed function sub_80F85D4_body directly (C values, no guest registers) */
static inline u32 call_sub_80F85D4(BattleObject *tier_index) {
    return sub_80F85D4_body(tier_index);
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_battle_aiEnemyAiActionHandler_80F8448(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

u32 get_random_attack_duration(BattleObject *battle_object);
/* generated wrapper: battle_getRandomAttackDuration calls its typed function get_random_attack_duration directly (C values, no guest registers) */
static inline u32 call_battle_getRandomAttackDuration(BattleObject *battle_object) {
    return get_random_attack_duration(battle_object);
}

u32 lookup_object_value_80F860C(BattleObject *object);
/* generated wrapper: battle_getAiTierByte80F860C_80F85FC calls its typed function lookup_object_value_80F860C directly (C values, no guest registers) */
static inline u32 call_sub_80F85FC(BattleObject *object) {
    return lookup_object_value_80F860C(object);
}

u32 ai_pick_attack(u8 *config, BattleObject *object, u32 *object_out);
/* generated wrapper: battle_aiGetAttackIndex calls its typed function ai_pick_attack directly (C values, no guest registers) */
static inline u32 call_battle_aiGetAttackIndex(BattleObject *object) {
    u32 object_out;
    u32 result = ai_pick_attack(G(u8, A_dword_80F85D0), object, &object_out);
    return result;
}

void start_attack4(u32 action, u32 object);
/* generated wrapper: object_setAttack4 calls its typed function start_attack4 directly (C values, no guest registers) */
static inline void call_object_setAttack4_battle_aiEnemyAiActionHandler_80F8448(u32 action, u32 object) {
    start_attack4(action, object);
}

/* battle_aiEnemyAiActionHandler_80F8448: 080F8448-080F8540 THUMB
 * Picks the enemy's next attack. */

enum {
    TURNS_PER_DECISION_HEALTHY = 4,
    TURNS_PER_DECISION_LOW_HP = 2,

    NEAR_ATTACK_DISTANCE_LIMIT = 3,

    FAR_ATTACK_TABLE_ENTRY = 0,
    NEAR_ATTACK_TABLE_ENTRY = 1,
    COOLDOWN_TABLE_ENTRY = 2,

    OFFENSIVE_HIT_ELEMENT_FLAGS = 4,
    COOLDOWN_HIT_ELEMENT_FLAGS = 0,

    WAIT_TURN_ACTION = 9,
    FAR_ATTACK_ACTION = 0xA,
    NEAR_ATTACK_ACTION = 0xB,
    COOLDOWN_ACTION = 0xC
};

/* Turns to wait between attack decisions: longer while HP is at least half of max. */
static u32 turns_per_decision(BattleObject *battle, u32 hp) {
    u32 half_max_hp = battle->MaxHP >> 1;
    if (half_max_hp <= hp) {
        return TURNS_PER_DECISION_HEALTHY;
    }
    return TURNS_PER_DECISION_LOW_HP;
}

/* Writes the difficulty tier and hit element flags at the start of an attack. */
static void begin_attack_vars(BattleObject *battle, AIAttackVars *vars, u32 incoming_difficulty,
                              u32 hit_element_flags) {
    u32 tier = get_ai_difficulty_tier(battle, incoming_difficulty).tier;
    vars->AttackVariant = tier;
    vars->HitElementFlags = hit_element_flags;
}

/* Targets the opposing side's player (alliance is inverted) and sets the panel-choice callback. */
static void aim_at_opponent(BattleObject *battle, AIAttackVars *vars, u32 panel_callback) {
    FindPlayerResult opponent = find_player_actor(battle->Alliance ^ 1);
    vars->TargetObjectPtr = opponent.actor;
    vars->PanelChooseCallback = panel_callback;
}

/* Turn not yet due: count the turn and start a wait-style attack. */
static void pick_wait_turn_attack(BattleObject *battle, AIState *ai_state, AIAttackVars *vars,
                                  u32 incoming_difficulty) {
    ai_state->TurnCounter++;
    u32 tier = get_ai_difficulty_tier(battle, incoming_difficulty).tier;
    vars->AttackVariant = tier;
    vars->PanelChooseCallback = A_battle_getRandomFilteredPanel_80F8CF8 + 1;
    u32 duration = call_battle_aiGetAttackIndex(battle);
    vars->AttackDuration = duration;
    call_object_setAttack4_battle_aiEnemyAiActionHandler_80F8448(WAIT_TURN_ACTION, (uintptr_t)battle);
}

/* Opponent is close: panel-targeted attack. Returns the table loader's result. */
static u32 start_near_attack(BattleObject *battle, AIAttackVars *vars, u32 incoming_difficulty) {
    begin_attack_vars(battle, vars, incoming_difficulty, OFFENSIVE_HIT_ELEMENT_FLAGS);
    u32 load_result = call_battle_aiLoadAttackVarsFromTables(NEAR_ATTACK_TABLE_ENTRY, battle);
    u32 duration = call_sub_80F85D4(battle);
    vars->AttackDuration = duration;
    aim_at_opponent(battle, vars, A_battle_pickRandomPanelInFrontColumn + 1);
    call_object_setAttack0_battle_aiEnemyAiActionHandler_80F8448(NEAR_ATTACK_ACTION, battle);
    return load_result;
}

/* Opponent is far: random-duration attack with a scratch word. Returns the table loader's result. */
static u32 start_far_attack(BattleObject *battle, AIAttackVars *vars, u32 incoming_difficulty) {
    begin_attack_vars(battle, vars, incoming_difficulty, OFFENSIVE_HIT_ELEMENT_FLAGS);
    u32 load_result = call_battle_aiLoadAttackVarsFromTables(FAR_ATTACK_TABLE_ENTRY, battle);
    u32 duration = call_battle_getRandomAttackDuration(battle);
    vars->AttackDuration = duration;
    aim_at_opponent(battle, vars, A_battle_pickRandomRow2PanelBehindObject_80F8D3E + 1);
    vars->ScratchVarWord = (uintptr_t)&battle->ExtraWord64;
    call_object_setAttack0_battle_aiEnemyAiActionHandler_80F8448(FAR_ATTACK_ACTION, battle);
    return load_result;
}

/* Attack counter reached its limit: cooldown-style attack. Returns the table loader's result. */
static u32 start_cooldown_attack(BattleObject *battle, AIAttackVars *vars, u32 incoming_difficulty) {
    begin_attack_vars(battle, vars, incoming_difficulty, COOLDOWN_HIT_ELEMENT_FLAGS);
    u32 load_result = call_battle_aiLoadAttackVarsFromTables(COOLDOWN_TABLE_ENTRY, battle);
    u32 duration = call_sub_80F85FC(battle);
    vars->AttackDuration = duration;
    aim_at_opponent(battle, vars, A_sub_80F8DFE + 1);
    vars->ScratchVarWord = (uintptr_t)&battle->ExtraWord60;
    call_object_setAttack0_battle_aiEnemyAiActionHandler_80F8448(COOLDOWN_ACTION, battle);
    return load_result;
}

/* Returns the turns per decision while waiting, else the attack table loader's result. */
u32 ai_enemy_action(BattleObject *battle, AIState *ai_state, AIAttackVars *vars) {
    u32 hp = battle->HP;
    u32 turns = turns_per_decision(battle, hp);

    /* Not yet time to decide: wait for the next turn. */
    if (ai_state->TurnCounter < turns) {
        pick_wait_turn_attack(battle, ai_state, vars, hp);
        return turns;
    }

    /* Time to decide: reset the turn counter and look up this tier's attack limit. */
    ai_state->TurnCounter = 0;
    AiTierResult difficulty = get_ai_difficulty_tier(battle, hp);
    u32 max_attacks = dword_80F853C[difficulty.tier];

    if (ai_state->AttackCounter >= max_attacks) {
        ai_state->AttackCounter = 0;
        return start_cooldown_attack(battle, vars, difficulty.difficulty);
    }

    ai_state->AttackCounter++;
    s32 distance = distance_to_opposing_battler(battle);

    if (distance < NEAR_ATTACK_DISTANCE_LIMIT) {
        return start_near_attack(battle, vars, difficulty.difficulty);
    }
    return start_far_attack(battle, vars, difficulty.difficulty);
}

Next battle_aiEnemyAiActionHandler_80F8448(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    ai_enemy_action(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_fireLaserAttackAtOpponent_80F8540 ── */
PlayerSearch search_player_actor(u32 alliance, u32 version);
LaserObjectSpawnResult spawn_laser_object_at_panel(u32 panel_x, u32 panel_y, u32 spawn_y, u32 spawn_z, u32 spawn_params,
                                                   BattleObject *alliance_source);
void spawn_linked_laser_shot(u32 panel_x, u32 panel_y, u32 y, u32 z, u32 params, BattleObject *related, u32 extra_word,
                             BattleObject **owner_slot, u32 *shot_value, u32 *shot_mask);

/* Fire a linked laser shot at the opposing player from the start panel of the attacker's side, then spawn the laser
 * object on the same panel. Returns what the last spawn leaves. */
static LaserObjectSpawnResult spawn_laser_attack(BattleObject *attacker, u32 spawn_z) {
    u32 tier = get_ai_difficulty_tier(attacker, 0).tier;
    PlayerSearch opponent = search_player_actor(attacker->Alliance ^ 1, 0);
    const LaserStartPanel *panel = &laser_start_panels[attacker->Alliance];
    u32 shot_value, shot_mask;
    spawn_linked_laser_shot(panel->column, panel->row, opponent.version, spawn_z, tier, attacker,
                            (uintptr_t)opponent.found.actor, &attacker->ExtraObject60, &shot_value, &shot_mask);
    return spawn_laser_object_at_panel(panel->column, panel->row, shot_value, shot_mask, tier, attacker);
}

/* ai_fireLaserAttackAtOpponent_80F8540(r3 = spawn Z, r5 = attacker) -> r3 */
Next ai_fireLaserAttackAtOpponent_80F8540(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    LaserObjectSpawnResult laser = spawn_laser_attack(G(BattleObject, R5), R3);
    R3 = laser.fourth_value;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80F857C ── */
/*
 * sub_80F857C: Proposed name: battleObject_initCollisionAndStatusSlot_80F857C. Sets up a battle object at spawn
 * by clearing a flag, claiming a status list slot, refreshing its collision data and region, and copying its
 * position and HP into the status fields.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080F857C-080F85B2
 * THUMB, bn6f asm31.s:149508). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80F857C_typed) */
static Next L_sub_80F857C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 080F857C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080F857E: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80F857C_typed(void) {
    u32 return_address = LR;
    run(L_sub_80F857C);
    LR = return_address;
}

/*
 * sub_80F857C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80F857C(void) {
    sub_80F857C_typed();
    return DONE;
}

/* ── battle_aiGetAttackIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_aiGetAttackIndex(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_aiGetAttackIndex(BattleObject *object) {
    return object_read_flags(object);
}

enum {
    /* object flag bits (15 and 13) that make the AI use the alternate attack */
    AI_ALT_ATTACK_FLAG_MASK = 0xA000,
    /* distance from the base attack index to the alternate attack index */
    AI_ALT_ATTACK_OFFSET = 60,
};

/* battle_aiGetAttackIndex: pick the attack the AI wants to use.
 * ai_getTableByteByDifficultyTier_800FE28 looks up the base attack index from the AI config data
 * (dword_80F85D0 holds a pointer to it); if the battle object's flag word
 * has bits 15 or 13 set, the alternate attack (base index + 60) is used.
 * The battle object is also handed back through object_out, as the original
 * leaves it in the object register after the flag read. */
u32 ai_pick_attack(u8 *config, BattleObject *object, u32 *object_out) {
    u32 attack_index = call_sub_800FE28_battle_aiGetAttackIndex(config, object);
    u32 flags = call_object_getFlag_battle_aiGetAttackIndex(object);

    *object_out = (uintptr_t)object;
    if (flags & AI_ALT_ATTACK_FLAG_MASK) {
        attack_index += AI_ALT_ATTACK_OFFSET;
    }
    return attack_index;
}

/* battle_aiGetAttackIndex(r5 = battle object) -> r0, r5 left as the object */
Next battle_aiGetAttackIndex(void) {
    u32 object_out;
    R0 = ai_pick_attack(G(u8, A_dword_80F85D0), G(BattleObject, R5), &object_out);
    R5 = object_out;
    RETURN_TO_CALLER();
}

/* ── battle_getAiTierByte_80F85D4 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The ROM table dword_80F85E4 has one byte for each enemy AI difficulty tier, lowest first:
 * 38, 30, 24, 16. An AI version above the last tier reads the bytes after it. */

/* ai_lookupDifficultyTierEntry: the table byte for the enemy AI difficulty tier
 * of the given battle object. */
u32 sub_80F85D4_body(BattleObject *tier_source) {
    return read_ai_tier_byte(dword_80F85E4, tier_source);
}

Next battle_getAiTierByte_80F85D4(void) {
    R0 = sub_80F85D4_body(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_getRandomAttackDuration ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The ROM table dword_80F85F8 has one byte for each enemy AI difficulty tier, lowest first:
 * 20, 16, 8, 0. An AI version above the last tier reads the bytes after it. */

/* Attack duration for the battle object, chosen by its enemy AI difficulty tier. */
u32 get_random_attack_duration(BattleObject *battle_object) {
    return read_ai_tier_byte(dword_80F85F8, battle_object);
}

/* battle_getRandomAttackDuration(r5 = battle object) -> r0 = duration */
Next battle_getRandomAttackDuration(void) {
    R0 = get_random_attack_duration(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_getAiTierByte80F860C_80F85FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F85FC(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Look up this object's entry for the 4-byte table at dword_80F860C
 * (bytes 0x3C, 0x32, 0x1E, 0x10) through ai_getTableByteByDifficultyTier_800FE28 and return the result. */
u32 lookup_object_value_80F860C(BattleObject *object) {
    return call_sub_800FE28_sub_80F85FC(dword_80F860C, object);
}

/* battle_getAiTierByte80F860C_80F85FC(object) -> the object's difficulty tier value */
Next battle_getAiTierByte80F860C_80F85FC(void) {
    R0 = lookup_object_value_80F860C(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_getSignedDistanceToOpposingBattler_80F8610 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_sub_80F8610(u32 alliance) {
    return find_player_actor(alliance).actor;
}

PanelSearchResult_object_getClosestPanelMatchingRowFiltered
find_closest_panel_object_getClosestPanelMatchingRowFiltered(u32 object, u32 filterArg1, u32 filterArg2, u32 filterArg3,
                                                             u32 callerValueA, BattleObject *callerValueB);

/* Per-side parameters for the closest-panel lookup (byte_80F864C), indexed
 * by alliance with an 8-byte stride: side 0 -> {0, 0x20},
 * side 1 -> {0x20, 0}. */

/* Signed horizontal distance between the battler fighting from the opposite
 * side of the field and the closest panel in that battler's row, searched
 * with this object's side's parameters. Returns 0 when no panel was found.
 * The sign of the result depends on which side this object is on. */
u32 distance_to_opposing_battler(BattleObject *self) {
    /* Find the battler on the other side of the field. */
    u32 foe_alliance = self->Alliance ^ 1;
    BattleObject *foe = call_battle_findPlayer_sub_80F8610(foe_alliance);
    u32 foe_x = foe->PanelX;
    u32 foe_y = foe->PanelY;

    /* This object's own side, re-read after the lookup as the original does. */
    u32 alliance = self->Alliance;
    const Rec_byte_80F864C *params = &byte_80F864C[alliance];

    u32 panel = find_closest_panel_object_getClosestPanelMatchingRowFiltered(alliance, foe_y, params->unk_00,
                                                                             params->unk_04, foe_x, self)
                    .position;

    if (panel == 0) {
        return 0; /* no panel found */
    }
    if (self->Alliance == 0) {
        return foe_x - panel; /* foe sits to the right of the panel */
    } else {
        return panel - foe_x; /* foe sits to the left of the panel */
    }
}

/* battle_getSignedDistanceToOpposingBattler_80F8610(r5 = this BattleObject, r10 = battle state) -> r0, r5 (unchanged) */
Next battle_getSignedDistanceToOpposingBattler_80F8610(void) {
    BattleObject *self = G(BattleObject, R5);
    R0 = distance_to_opposing_battler(self);
    R5 = (u32)(uintptr_t)self; /* output r5: the original leaves it unchanged */
    RETURN_TO_CALLER();
}

/* ── battle_aiLoadAttackVarsFromTables ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackVarsFromTables(
    u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

/* Each table entry is 8 bytes; the two tables are read at fixed offsets from their base. */
enum {
    TABLE_ENTRY_STRIDE = 8,
    /* offset of the attack vars block inside the object's AI data block */
    ATTACK_VARS_OFFSET = 0xA0,
};

/* Load the AI attack parameters for one battle object from the two
 * versioned data tables (low and high half of the damage word) and store
 * the combined value in the object's AI attack vars block.
 * Returns the address of that attack vars block. */
u32 load_attack_vars(u32 entryIndex, BattleObject *battleObject) {
    u32 tableOffset = entryIndex * TABLE_ENTRY_STRIDE;
    u32 lowWord = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackVarsFromTables(
        tableOffset + A_byte_80F86BC, battleObject);
    u32 highWord = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackVarsFromTables(
        tableOffset + A_byte_80F86E0, battleObject);
    u32 damage = lowWord | (highWord << 16);

    AIAttackVars *attackVars = (AIAttackVars *)((u8 *)battleObject->AIDataPtr + ATTACK_VARS_OFFSET);
    attackVars->DamageAndExtraDamage = damage;
    return (uintptr_t)attackVars;
}

Next battle_aiLoadAttackVarsFromTables(void) {
    load_attack_vars(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_attack_dispatchByHitElement_80F870C ── */
/* the handlers of off_80F8720 (typed functions, called directly) */
void ai_attack_step_sub_80F872C(BattleObject *object, AIAttackVars *ai_vars);
u32 ai_attackStepWindupAnim3Hit8_run(BattleObject *object, AIAttackVars *vars, u32 collisionDataAddress,
                                     CollisionPanelsResult *panels);
ExitAttackResult tick_attack_windup_ai_tickAttackWindup_80F87DA(BattleObject *object, AIAttackVars *attack,
                                                                u32 unchanged_value);
/* ai_attack_dispatchByHitElement_80F870C -- AI attack dispatcher.
 *
 * Reads the AttackStep byte from the AI attack vars and calls one of
 * three element handlers through the table at off_80F8720:
 *   entry 0 -> battle_aiAttackStep_80F872C
 *   entry 1 -> ai_attackStepWindupAnim3Hit8
 *   entry 2 -> ai_tickAttackWindup_80F87DA
 * The raw AttackStep byte is used directly as the BYTE offset into the
 * table (the game stores it already scaled to 0/4/8), and the handler is
 * entered with the element value as its first argument and its own table
 * entry as its second.
 * The other live registers simply stay live for the handler; whatever it
 * leaves behind is what this function leaves for its caller, and the AI
 * attack vars pointer comes back as it was on entry.
 */

/* register form: indirect call through the element handler table (a ROM
   table with no struct, indexed by byte offset); the table holds thumb
   addresses, and the AI attack vars pointer must be restored after the
/* Selectors of off_80F8720 (a byte offset; the ROM words, in order: 0x080f872d, 0x080f8795, 0x080f87db). */
enum {
    RUN_BATTLE_AI_ATTACK_STEP_80F872C = 0,
    RUN_AI_ATTACK_STEP_WINDUP_ANIM3_HIT8 = 4,
    RUN_AI_TICK_ATTACK_WINDUP_80F87DA = 8,
};

/* Look up the handler for the current attack step and run it. */
static void dispatch_element_attack(AIAttackVars *attack_vars, BattleObject *object) {
    u32 element = attack_vars->AttackStep;
    switch (element) {
    case RUN_BATTLE_AI_ATTACK_STEP_80F872C:
        ai_attack_step_sub_80F872C(object, attack_vars);
        break;
    case RUN_AI_ATTACK_STEP_WINDUP_ANIM3_HIT8: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        ai_attackStepWindupAnim3Hit8_run(object, attack_vars, 0, &panels);
        break;
    }
    case RUN_AI_TICK_ATTACK_WINDUP_80F87DA:
        tick_attack_windup_ai_tickAttackWindup_80F87DA(object, attack_vars, 0);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* ai_attack_dispatchByHitElement_80F870C(r5/r6 pass through, r7 = AI attack vars, lr = return address)
 * -> r1 r5 r8 r9 r10 r11 r12 as left by the handler, r7 preserved. */
Next ai_attack_dispatchByHitElement_80F870C(void) {
    dispatch_element_attack(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStep_80F872C ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* battle_aiAttackStep_80F872C: AI attack step logic – chooses a panel, reserves it, and
 * advances the attack state machine for one battle object. */

enum {
    IMMOBILE_ATTACK_DURATION_battle_aiAttackStep_80F872C = 0x50 /* attack duration set when the object cannot move */
};

/* On the first tick: pick and reserve a target panel with the attack's chooser callback and start
 * the slide. On later ticks: count down the step timer and move on when it runs out. */
void ai_attack_step_sub_80F872C(BattleObject *object, AIAttackVars *ai_vars) {
    /* --- StepInitialized already set: tick the step timer --- */
    if (ai_vars->StepInitialized != 0) {
        s32 timer = ai_vars->StepTimer - 1;
        ai_vars->StepTimer = timer;
        if (timer > 0) {
            return; /* still waiting */
        }
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        return;
    }

    /* --- First tick: begin the attack --- */
    ai_vars->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(object)) {
        /* Cannot move – cancel the attack with a fixed duration. */
        ai_vars->AttackDuration = IMMOBILE_ATTACK_DURATION_battle_aiAttackStep_80F872C;
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return;
    }

    /* --- Move possible: pick a panel via the callback, with the alliance's panel flags --- */
    const Rec_byte_80F8784 *panel_flags = &byte_80F8784[object->Alliance];
    AiPanelPosition panel = choose_ai_target_panel(0, ai_vars->PanelChooseCallback, panel_flags->unk_00,
                                                   panel_flags->unk_04, object, ai_vars);

    /* Store chosen panel coordinates into the object. */
    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;

    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    /* Begin the slide animation. */
    object->CurAnim = CUR_ANIM_DESPAWN;
    ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
}

/* ---- thin adapter ---- */

/* battle_aiAttackStep_80F872C(r5 = battle object, r7 = AI attack vars); preserves r5, r8-r12 */
Next battle_aiAttackStep_80F872C(void) {
    u32 object = R5;
    ai_attack_step_sub_80F872C(G(BattleObject, object), G(AIAttackVars, R7));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWindupAnim3Hit8 ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    WINDUP_CLEARED_OBJECT_FLAG = 0x40 /* object flag dropped when the wind-up starts */
};

/* AI attack step "windup -> anim 3 -> 8-frame hit".
 *
 * First entry (StepInitialized == 0): switch the attack element to 4, play
 * animation 3, commit the planned future panel as the current panel, refresh
 * the panel reservation / coordinates / collision, clear a flag, set the
 * "currently moving" flag and reload the step timer with 3.
 *
 * Later entries (StepInitialized != 0): count the step timer down; while it is
 * still positive nothing else happens.  When it reaches zero (or wraps from
 * 0), store attack step 8 to end the wind-up.
 *
 * Returns the object's collision data address (from setting the moving flag)
 * on the first entry, else the passed-in value unchanged. */
u32 ai_attackStepWindupAnim3Hit8_run(BattleObject *object, AIAttackVars *vars, u32 collisionDataAddress,
                                     CollisionPanelsResult *panels) {
    if (vars->StepInitialized != 0) {
        /* Winding up: tick the step timer, start the hit when it expires. */
        s32 timer = vars->StepTimer - 1;

        vars->StepTimer = timer;

        if (timer <= 0) {
            vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        }
        return collisionDataAddress;
    }

    /* First step of the attack: begin the wind-up animation and move onto
     * the panel that was planned for this attack. */
    vars->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_ANIM_WAIT;

    u32 futureX = object->FuturePanelX;
    u32 futureY = object->FuturePanelY;
    object->PanelX = futureX;
    object->PanelY = futureY;

    remove_panel_reserve(futureX, futureY, (uintptr_t)object);
    set_coordinates_from_panels(object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);

    clear_object_flags(WINDUP_CLEARED_OBJECT_FLAG, object);
    SetFlagResult movingFlag = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    return (uintptr_t)movingFlag.collisionData;
}

/* ai_attackStepWindupAnim3Hit8(r5 = battle object, r7 = attack vars) -> r1, r3 */
Next ai_attackStepWindupAnim3Hit8(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 kept_r4 = R4, kept_r6 = R6;
    R1 = ai_attackStepWindupAnim3Hit8_run(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y;
    R4 = kept_r4;
    R6 = kept_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_tickAttackWindup_80F87DA ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* keep_mask value of a result that leaves the caller's values as they were */
#define KEEP_ALL_REGISTERS 0xFFFFFFFF

/* AI attack tick.
 *
 * When StepInitialized is still unset (zero) this is the first tick of the
 * attack: lock in the default element, switch the object to animation 0 and
 * start the step timer from the attack duration. Otherwise count the step timer
 * down; once it expires (or was already 0), end the attack state.
 *
 * Until the attack ends, the result hands back unchanged_value and tells the
 * caller to keep everything else it held. */
ExitAttackResult tick_attack_windup_ai_tickAttackWindup_80F87DA(BattleObject *object, AIAttackVars *attack,
                                                                u32 unchanged_value) {
    /* the value handed back, no carry, keep all, no object flags, no AI data */
    ExitAttackResult still_attacking = {unchanged_value, 0, KEEP_ALL_REGISTERS, 0, 0};

    if (attack->StepInitialized == 0) {
        /* First tick: choose the attack element and initialise the timer. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attack->StepTimer = attack->AttackDuration;
        return still_attacking;
    }

    /* Later ticks: stay in this state while the decremented timer is still
     * positive. The test is signed, so a timer that was 0 has expired too. */
    s32 timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer > 0) {
        return still_attacking;
    }

    return exit_attack_state_object_exitAttackState(object);
}

Next ai_tickAttackWindup_80F87DA(void) {
    ExitAttackResult result =
        tick_attack_windup_ai_tickAttackWindup_80F87DA(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackDispatch_80F87FE ── */
/* the handlers of off_80F8810 (typed functions, called directly) */
void pick_and_reserve_panel(BattleObject *object, AIAttackVars *attack_vars);
CollisionPanelsResult attack_commitMoveStep(BattleObject *objectAddr, BattleObject *object, AIAttackVars *attackVars);
void finish_step_when_timer_expires(BattleObject *object, AIAttackVars *vars);
void ai_highlight_target_panels_body(BattleObject *battleObject, AIAttackVars *attackVars);
void ai_attack_launch(BattleObject *battleObj, AIAttackVars *attackVars);
void set_attack_step_if_scratch_clear(AIAttackVars *attack_vars);
ExitAttackResult attack_cooldown_tick(BattleObject *object, AIAttackVars *attackVars);
/* Selectors of off_80F8810 (a byte offset; the ROM words, in order: 0x080f882d, 0x080f8891, 0x080f88bd, 0x080f88db, 0x080f8915, 0x080f8963, 0x080f8973). */
enum {
    RUN_AI_ATTACK_PICK_AND_RESERVE_PANEL_80F882C = 0,
    RUN_AI_ATTACK_COMMIT_MOVE_STEP = 4,
    RUN_AI_ATTACK_TICK_MOVE_TIMER_AND_RESUME_80F88BC = 8,
    RUN_AI_ATTACK_HIGHLIGHT_TARGET_PANELS = 12,
    RUN_AI_ATTACK_LAUNCH = 16,
    RUN_AI_SET_ATTACK_STEP_IF_SCRATCH_CLEAR = 20,
    RUN_AI_ATTACK_COOLDOWN_TICK = 24,
};

/* Reads the attack step from the attack variables and dispatches to its handler.
 * The element byte is a raw byte offset into the handler table (not scaled by 4),
 * as the original does. */
static void ai_attack_dispatch_by_attack_step(AIAttackVars *attack_vars, BattleObject *object,
                                              AIAttackVars *attack_vars_2) {
    u8 hit_element = attack_vars->AttackStep;
    switch (hit_element) {
    case RUN_AI_ATTACK_PICK_AND_RESERVE_PANEL_80F882C:
        pick_and_reserve_panel(object, attack_vars_2);
        break;
    case RUN_AI_ATTACK_COMMIT_MOVE_STEP:
        attack_commitMoveStep(object, object, attack_vars_2);
        break;
    case RUN_AI_ATTACK_TICK_MOVE_TIMER_AND_RESUME_80F88BC:
        finish_step_when_timer_expires(object, attack_vars_2);
        break;
    case RUN_AI_ATTACK_HIGHLIGHT_TARGET_PANELS:
        ai_highlight_target_panels_body(object, attack_vars_2);
        break;
    case RUN_AI_ATTACK_LAUNCH:
        ai_attack_launch(object, attack_vars_2);
        break;
    case RUN_AI_SET_ATTACK_STEP_IF_SCRATCH_CLEAR:
        set_attack_step_if_scratch_clear(attack_vars_2);
        break;
    case RUN_AI_ATTACK_COOLDOWN_TICK:
        attack_cooldown_tick(object, attack_vars_2);
        break;
    default: /* out of domain: byte offset 28 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf715b500) */
        break;
    }
}

/* battle_aiAttackDispatch_80F87FE(r7 = attack vars) -> handler results (r1 r3 r5 r8 r9 r10 r11 r12), r7 preserved */
Next battle_aiAttackDispatch_80F87FE(void) {
    u32 attack_vars = R7; /* keep r7 so it can be restored after the handler runs */
    ai_attack_dispatch_by_attack_step(G(AIAttackVars, attack_vars), G(BattleObject, R5), G(AIAttackVars, R7));
    R7 = attack_vars; /* restore r7, as the original's pop {r7,pc} does */
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickAndReservePanel_80F882C ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Picks a panel for the object and reserves it. Returns false if the callback
 * found no panel (X == 0), in which case nothing is reserved. */
static bool choose_and_reserve_panel_aiAttack_pickAndReservePanel_80F882C(BattleObject *object,
                                                                          AIAttackVars *attack_vars) {
    /* Alliance selects an 8-byte entry of two words that the callback receives. */
    const Rec_byte_80F8880 *table_entry = &byte_80F8880[object->Alliance];
    AiPanelPosition panel =
        choose_ai_target_panel((uintptr_t)attack_vars->TargetObjectPtr, attack_vars->PanelChooseCallback,
                               table_entry->unk_00, table_entry->unk_04, object, attack_vars);

    if (panel.x == 0) {
        return false;
    }

    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    return true;
}

/* Starts a panel-picking move if the object can move and a panel is found;
 * otherwise marks the attack as failed and exits the attack state. */
void pick_and_reserve_panel(BattleObject *object, AIAttackVars *attack_vars) {
    if (object_can_move(object) && choose_and_reserve_panel_aiAttack_pickAndReservePanel_80F882C(object, attack_vars)) {
        BattleObject *target = attack_vars->TargetObjectPtr;

        attack_vars->AttackBoost2 = target->PanelX;
        object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

        object->CurAnim = CUR_ANIM_DESPAWN;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
        attack_vars->AttackSucceeded = 1;
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        return;
    }

    attack_vars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

/* aiAttack_pickAndReservePanel_80F882C(r5 = object, r7 = attack vars) */
Next aiAttack_pickAndReservePanel_80F882C(void) {
    pick_and_reserve_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackCommitMoveStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackCommitMoveStep(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackCommitMoveStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Count down an attack's step timer. While it is still running, do nothing.
 * When it reaches zero, commit the pending panel move: the object takes its
 * future panel as its current panel, reserves that panel, refreshes its
 * coordinates and collision panels, then re-arms the step timer and sets the
 * attack step. objectAddr is the same object as a guest address, which the
 * callees take; object is that object viewed as a struct. The wrappers leave
 * the callees' results in the guest registers, and the early return leaves
 * them unchanged. */
CollisionPanelsResult attack_commitMoveStep(BattleObject *objectAddr, BattleObject *object, AIAttackVars *attackVars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* the step timer is a u16 but the test is on the decremented value as a
     * full signed number, so a timer of 0 or 1 expires and larger values keep running */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return panels;
    }

    u8 futurePanelX = object->FuturePanelX;
    u8 futurePanelY = object->FuturePanelY;
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    object->PanelX = futurePanelX;
    object->PanelY = futurePanelY;

    call_object_removePanelReserve_ai_attackCommitMoveStep(futurePanelX, futurePanelY, (uintptr_t)objectAddr);
    call_object_setCoordinatesFromPanels_ai_attackCommitMoveStep(objectAddr);
    panels = update_collision_panels_object_updateCollisionPanels(objectAddr);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    /* the original stores AttackStep as a 16-bit halfword, so StepInitialized (the next byte) is cleared too */
    attackVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attackVars->StepInitialized = 0;

    return panels;
}

/* ai_attackCommitMoveStep(object, attack vars); no results */
Next ai_attackCommitMoveStep(void) {
    CollisionPanelsResult panels = attack_commitMoveStep(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickMoveTimerAndResume_80F88BC ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    /* ObjectFlags1 bits cleared when a move step ends (game meaning not identified yet). */
    STEP_END_CLEAR_FLAGS = 0x40,
    /* AttackStep value the attack takes on when a move step ends. */
    STEP_END_ATTACK_STEP = 12,
};

/* Count down the attack's step timer. When it runs out, update the battle object's flags (clear
 * STEP_END_CLEAR_FLAGS, set "currently moving") and set the AI attack's AttackStep to
 * STEP_END_ATTACK_STEP. */
void finish_step_when_timer_expires(BattleObject *object, AIAttackVars *vars) {
    s32 remaining = vars->StepTimer - 1;

    vars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    clear_object_flags(STEP_END_CLEAR_FLAGS, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* The original stores 16 bits at AttackStep, which also clears StepInitialized. */
    vars->AttackStep = STEP_END_ATTACK_STEP;
    vars->StepInitialized = 0;
}

/* aiAttack_tickMoveTimerAndResume_80F88BC: the battle object and the AI attack vars are
 * passed in; the result is the collision data address, or the entry value while the
 * timer runs. */
Next aiAttack_tickMoveTimerAndResume_80F88BC(void) {
    finish_step_when_timer_expires(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackHighlightTargetPanels ── */
/* ai_attackHighlightTargetPanels: the attack AI's highlight step.
 *
 * First call: arm the attack (element 4, step timer 60, charge cycles 0).
 * Later calls: advance the charge counter, flash the target panels while the
 * counter's bit 2 is clear, count the step timer down, and once it has run
 * out, arm the attack step (0x10).
 */

HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    ATTACK_STEP_TIMER_FRAMES = 60,
    ATTACK_STEP_ARMED_ai_attackHighlightTargetPanels = 0x10,
    TARGET_PANEL_ROW = 2,
    TARGET_PANEL_SHAPE = 4 /* panel offset list of the highlighted region */
};

void ai_highlight_target_panels_body(BattleObject *battleObject, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* First call: arm the attack and start the timers. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = ATTACK_STEP_TIMER_FRAMES;
        attackVars->ChargeCycles = 0;
        return;
    }

    /* Advance the 16-bit charge counter. */
    u16 chargeCycles = attackVars->ChargeCycles + 1;
    attackVars->ChargeCycles = chargeCycles;

    /* Flash the target panels when bit 2 of the counter is clear. */
    if (((chargeCycles >> 2) & 1) == 0) {
        /* AttackBoost2 is the column of the target panels. */
        highlight_panel_region(attackVars->AttackBoost2, TARGET_PANEL_ROW, TARGET_PANEL_SHAPE,
                               battleObject->AllianceAndDirectionFlip);
    }

    /* Count the step timer down. Once it is no longer positive
     * (signed), arm the attack step. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer <= 0) {
        /* The attack step is written as 16 bits, so the byte after
         * AttackStep (StepInitialized) is cleared as well. */
        attackVars->AttackStep = ATTACK_STEP_ARMED_ai_attackHighlightTargetPanels;
        attackVars->StepInitialized = 0;
    }
}

/* ai_attackHighlightTargetPanels: battle object, attack vars */
Next ai_attackHighlightTargetPanels(void) {
    ai_highlight_target_panels_body(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackLaunch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline void call_object_setCounterTime_ai_attackLaunch(u32 value, BattleObject *obj) {
    set_counter_time(value, obj, 0);
}

Type58SpawnResult spawn_type58_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                      BattleObject *parent, u32 damage, u32 *ownerSlot);
/* generated wrapper: battle_spawnType58Object calls its typed function spawn_type58_object directly (C values, no guest registers) */
static inline u32 call_battle_spawnType58Object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                                BattleObject *parent, u32 damage, u32 ownerSlot) {
    return spawn_type58_object(panelX, panelY, element, spawnArg3, spawnArg4, parent, damage, G(u32, ownerSlot)).panelY;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ATTACK_LAUNCH_ANIM = 0xC,          /* animation of the attacker while launching */
    ATTACK_LAUNCH_COUNTER_TIME = 0x12, /* counter time set at the launch */
    ATTACK_LAUNCH_SOUND_EFFECT = 0x109
};

/* ai_attackLaunch (080F8914): the attack's launch step.
 * On the first frame (StepInitialized == 0) it starts the attack, spawns the
 * attack object and plays the launch sound. On later frames it counts down
 * StepTimer and, once it reaches zero, sets AttackStep. */
void ai_attack_launch(BattleObject *battleObj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* First frame: start the attack. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = ATTACK_LAUNCH_ANIM;
        call_object_setCounterTime_ai_attackLaunch(ATTACK_LAUNCH_COUNTER_TIME, battleObj);

        u32 panelX = battleObj->PanelX;
        u32 panelY = battleObj->PanelY;
        u32 element = attackVars->HitElementFlags;
        u32 boost2 = attackVars->AttackBoost2;
        u32 difficultyTier = attackVars->AttackVariant;
        u32 damage = attackVars->DamageAndExtraDamage;
        u32 scratch = attackVars->ScratchVarWord;

        /* Difficulty tier in the low byte, second boost in the byte above it. */
        u32 packedBoost = difficultyTier | (boost2 << 8);
        u32 soundParam = call_battle_spawnType58Object(panelX, panelY, element, boost2 << 8, packedBoost, battleObj,
                                                       damage, scratch);

        /* Launch sound; its second argument is what the spawn hands back. */
        play_sound_effect(ATTACK_LAUNCH_SOUND_EFFECT, soundParam);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;
    } else {
        /* Later frames: count the step timer down; at zero, set the hit element. */
        s32 stepTimer = attackVars->StepTimer - 1;
        attackVars->StepTimer = stepTimer;
        if (stepTimer <= 0) {
            attackVars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
        }
    }
}

Next ai_attackLaunch(void) {
    u32 saved4 = R4, object = R5, saved6 = R6, vars = R7;
    ai_attack_launch(G(BattleObject, object), G(AIAttackVars, vars));
    R4 = saved4;
    R5 = object;
    R6 = saved6;
    R7 = vars;
    RETURN_TO_CALLER();
}

/* ── ai_setHitElementIfScratchClear ── */
/* AI attack setup: if the first scratch word of the attack is still zero,
 * put the attack on its hit step; otherwise leave it alone. */
void set_attack_step_if_scratch_clear(AIAttackVars *attack_vars) {
    u32 *scratch_ptr = attack_vars->ScratchWords;

    if (*scratch_ptr == 0) {
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
    }
}

/* ai_setHitElementIfScratchClear(AI attack vars) */
Next ai_setHitElementIfScratchClear(void) {
    set_attack_step_if_scratch_clear(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackCooldownTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Cooldown tick for the AI attack state. The first call (StepInitialized == 0) starts the cooldown: it sets the
 * element, switches the object to the charge-hold animation, and loads the attack duration into the step
 * timer. Later calls count the timer down, and when it reaches zero or below, they leave the attack state. */

ExitAttackResult attack_cooldown_tick(BattleObject *object, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* First tick: start the cooldown animation and timer. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_CHARGE_HOLD;
        attackVars->StepTimer = attackVars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    /* Count the timer down. The original's signed "> 0" test after the subtract
     * is true exactly when the old timer value was 2 or more. */
    u16 oldTimer = attackVars->StepTimer;
    attackVars->StepTimer = oldTimer - 1;
    if (oldTimer > 1) {
        return ATTACK_GOES_ON;
    }

    /* Timer expired: leave the attack state and pass its results back. */
    return exit_attack_state_object_exitAttackState(object);
}

Next ai_attackCooldownTick(void) {
    ExitAttackResult result = attack_cooldown_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackStep_80F8996 ── */
/* the handlers of off_80F89A8 (typed functions, called directly) */
void ai_attack_panel_move(BattleObject *object, AIAttackVars *ai_vars);
CollisionPanelsResult attack_step_land(BattleObject *object, AIAttackVars *vars);
void ai_attack_timer_step(BattleObject *object, AIAttackVars *vars);
void ai_attack_charge(BattleObject *object, AIAttackVars *vars, HighlightRegionLeftovers leftovers);
u32 ai_attack_step_sub_80F8A9C(BattleObject *object, AIAttackVars *attack, u32 previous_value);
ExitAttackResult ai_update_attack_hold_state(BattleObject *obj, AIAttackVars *vars);
/* AI attack-state dispatcher.
 *
 * The battle AI keeps its current attack state in a per-object variable block;
 * the byte at oAIAttackVars_HitElement selects one of six attack step handlers
 * from a jump table. This routine is a pure trampoline: it reads the selector,
 * loads the handler address, and tail-calls it with r0 = selector (and r1 =
 * the handler address, as the original leaves them). Everything callers see
 * afterwards — r1, r5, r8-r12 — is whatever the chosen handler leaves behind,
 * which the guest call below produces directly. */

/* Jump table indexed by the AttackStep byte (one handler per element/state). */

/* Selectors of off_80F89A8 (a byte offset; the ROM words, in order: 0x080f89c1, 0x080f8a1d, 0x080f8a49, 0x080f8a67, 0x080f8a9d, 0x080f8b21). */
enum {
    RUN_BATTLE_AI_ATTACK_PANEL_MOVE_80F89C0 = 0,
    RUN_AI_ATTACK_STEP_LAND = 4,
    RUN_AI_ATTACK_TIMER_STEP = 8,
    RUN_BATTLE_AI_CHARGE_ATTACK_TICK_80F8A66 = 12,
    RUN_AI_ATTACK_NEXT_STEP_80F8A9C = 16,
    RUN_AI_UPDATE_ATTACK_HOLD_STATE = 20,
};

/* Look up the handler for the current attack step and run it. */
static void dispatch_ai_attack_step(AIAttackVars *attackVars, BattleObject *object) {
    u32 element = attackVars->AttackStep;
    switch (element) {
    case RUN_BATTLE_AI_ATTACK_PANEL_MOVE_80F89C0:
        ai_attack_panel_move(object, attackVars);
        break;
    case RUN_AI_ATTACK_STEP_LAND:
        attack_step_land(object, attackVars);
        break;
    case RUN_AI_ATTACK_TIMER_STEP:
        ai_attack_timer_step(object, attackVars);
        break;
    case RUN_BATTLE_AI_CHARGE_ATTACK_TICK_80F8A66:
        ai_attack_charge(object, attackVars, (HighlightRegionLeftovers){.row_index_or_flip_mode = 0});
        break;
    case RUN_AI_ATTACK_NEXT_STEP_80F8A9C:
        ai_attack_step_sub_80F8A9C(object, attackVars, 0);
        break;
    case RUN_AI_UPDATE_ATTACK_HOLD_STATE:
        ai_update_attack_hold_state(object, attackVars);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf715b500) */
        break;
    }
}

/* ai_dispatchAttackStep_80F8996(r5 r6 r7 r10 lr; r7 = attack variable block) */
Next ai_dispatchAttackStep_80F8996(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    dispatch_ai_attack_step(G(AIAttackVars, R7), G(BattleObject, R5));
    R7 = saved_r7;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackPanelMove_80F89C0 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* AI attack: choose a target panel via the per-alliance callback and initiate the move,
 * or exit the attack state if the object cannot move / no valid panel was returned. */
void ai_attack_panel_move(BattleObject *object, AIAttackVars *ai_vars) {
    if (object_can_move(object)) {
        /* panel requirements of the object's alliance */
        const Rec_byte_80F8A0C *panel_filter = &byte_80F8A0C[object->Alliance];
        u32 required_flags = panel_filter->unk_00;
        u32 excluded_flags = panel_filter->unk_04;
        AiPanelPosition panel =
            choose_ai_target_panel(0, ai_vars->PanelChooseCallback, required_flags, excluded_flags, object, ai_vars);

        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

            object->CurAnim = CUR_ANIM_DESPAWN;
            ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
            ai_vars->AttackSucceeded = 1;
            ai_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
            return;
        }
    }

    /* Cannot move or no valid panel chosen: reset and exit */
    ai_vars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

/* battle_aiAttackPanelMove_80F89C0(r5=object, r7=AI attack vars) */
Next battle_aiAttackPanelMove_80F89C0(void) {
    u32 object = R5;
    ai_attack_panel_move(G(BattleObject, object), G(AIAttackVars, R7));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepLand ── */
/* ai_attackStepLand (0x080F8A1C), idiomatic port.
 *
 * The original 16-bit store at AttackStep writes AttackStep (low byte) and StepInitialized
 * (high byte). No 16-bit field exists at that offset, so it is written as two byte stores,
 * low byte first. The bytes written are identical to the original.
 */

enum {
    LANDING_ATTACK_STEP = 8 /* element value armed for the landing hit */
};

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* AI attack-step landing handler.
 *
 * Runs once per frame while an NPC is stepping toward the panel it plans to
 * attack from.  Counts the step timer down; while it is still positive there
 * is nothing else to do.  When it expires the object arrives: switch to the
 * landing animation, move onto the planned panel, refresh the panel
 * reservation and collision data, then restart the step timer and set the
 * element for the landing hit.
 *
 * object: the stepping battle object
 * vars:   the object's AI attack variable block
 */
CollisionPanelsResult attack_step_land(BattleObject *object, AIAttackVars *vars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 stepsLeft = vars->StepTimer - 1;
    vars->StepTimer = stepsLeft;

    if (stepsLeft > 0) { /* still stepping */
        return panels;
    }

    object->CurAnim = CUR_ANIM_ANIM_WAIT; /* landing animation */

    /* Arrive on the panel the AI planned to attack from. */
    u32 plannedPanelX = object->FuturePanelX;
    u32 plannedPanelY = object->FuturePanelY;
    object->PanelX = plannedPanelX;
    object->PanelY = plannedPanelY;

    remove_panel_reserve(plannedPanelX, plannedPanelY, (uintptr_t)object);
    set_coordinates_from_panels(object);
    panels = update_collision_panels_object_updateCollisionPanels(object);

    vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE; /* restart the step timer */

    /* Element of the landing hit, with no attack element. */
    vars->AttackStep = LANDING_ATTACK_STEP;
    vars->StepInitialized = 0;

    return panels;
}

/* ai_attackStepLand: adapter.
 * Reads the object and the AI attack vars, and keeps the caller's saved values and
 * return address across the calls. */
Next ai_attackStepLand(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = attack_step_land(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & ~panels.done_mask) | panels.delta_y, R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackTimerStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_attackTimerStep(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { AI_ATTACK_ACTIVE_FLAG = 0x40, AI_RESET_ATTACK_STEP = 0xC };

/* Count down the attack step and restore movement when it expires. */
void ai_attack_timer_step(BattleObject *object, AIAttackVars *vars) {
    /* Test the full countdown result so an initially zero timer also expires. */
    s32 remaining = vars->StepTimer - 1;
    vars->StepTimer = remaining;

    if (remaining > 0) {
        return;
    }

    call_object_clearFlag_ai_attackTimerStep(AI_ATTACK_ACTIVE_FLAG, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* Reset AttackStep and clear StepInitialized in one halfword store. */
    const u16 elements = AI_RESET_ATTACK_STEP;
    __builtin_memcpy(&vars->AttackStep, &elements, sizeof(elements));
}

Next ai_attackTimerStep(void) {
    ai_attack_timer_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiChargeAttackTick_80F8A66 ── */
HighlightRegionLeftovers battle_highlightFrontPanel_body(BattleObject *object);

/* Charge cycles whose bit is set skip the panel highlight (the highlight runs for
 * four cycles, then pauses for four). */
enum { CHARGE_CYCLE_SKIP_BIT = 1u << 2 };

/* AI attack charge handler (object = battle object, vars = AI attack vars). While the attack element
 * is unset, this starts the charge-up: picks the attack element, plays the charge animation, and arms
 * the step timer. Once charging, it counts charge cycles (highlighting the front panel on the cycles
 * with the skip bit clear) and counts down the step timer; when it runs out the attack step is set and
 * the attack fires. */
void ai_attack_charge(BattleObject *object, AIAttackVars *vars, HighlightRegionLeftovers leftovers) {
    if (vars->StepInitialized == 0) {
        /* First tick of the attack: set element, animation and timers. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_WAIT_TIMER;
        vars->StepTimer = AI_ATTACK_STEP_TIMER_CHARGE_FIRE;
        vars->ChargeCycles = 0;
        return;
    }

    /* Count this charge cycle; a cycle with the skip bit set leaves the panel alone. */
    u16 cycles = ++vars->ChargeCycles;
    if ((cycles & CHARGE_CYCLE_SKIP_BIT) == 0) {
        leftovers = battle_highlightFrontPanel_body(object);
    }

    /* Step the charge timer. It runs out when it was at 1 or already at 0. */
    bool timer_ran_out = vars->StepTimer <= 1;
    vars->StepTimer--;
    if (timer_ran_out) {
        /* The original stores 16 bits here: the low byte goes to AttackStep and
         * the high byte to the byte after it, StepInitialized. */
        vars->AttackStep = AI_ATTACK_STEP_MOVE & 0xFF;
        vars->StepInitialized = AI_ATTACK_STEP_MOVE >> 8;
    }
}

/* battle_aiChargeAttackTick_80F8A66(R5 = battle object, R7 = AI attack vars)
 * R1 and R3 come from battle_highlightFrontPanel when it runs, and are left as on entry otherwise. */
Next battle_aiChargeAttackTick_80F8A66(void) {
    ai_attack_charge(G(BattleObject, R5), G(AIAttackVars, R7),
                     (HighlightRegionLeftovers){.row_index_or_flip_mode = R3});
    RETURN_TO_CALLER();
}

/* ── ai_attackNextStep_80F8A9C ── */
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ObjectFlip read_object_flip(BattleObject *obj);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    STRIKE_REGION_PARAMS_ai_attackNextStep_80F8A9C = 0x0700FF11,
    STRIKE_REGION_COLORS_ai_attackNextStep_80F8A9C = 3,
    STRIKE_SPARK_Z = 0x10 << 16,
    STRIKE_SPARK_PARAMS = 0x33,
    SPARK_FLIP_SHIFT = 8,
    STRIKE_ANIMATION_ai_attackNextStep_80F8A9C = 0x10,
    STRIKE_COUNTER_TIME_ai_attackNextStep_80F8A9C = 0x0C,
    STRIKE_SOUND_ai_attackNextStep_80F8A9C = 0x10A,
    STRIKE_FRAMES = 0x1E,
    STRIKE_HIT_FRAME = 0x14, /* frames that are left when the strike hits */
    STEP_AFTER_STRIKE = 0x14
};

/* Hit the panel in front of the object and show a spark there. Returns what the spark's spawn leaves for the caller. */
static u32 hit_panel_in_front(BattleObject *object, AIAttackVars *attack) {
    u32 panel_x = object->PanelX + front_direction_of(object).facing_multiplier;
    spawn_collision_region_impl(panel_x, object->PanelY, attack->HitElementFlags, 0,
                                STRIKE_REGION_PARAMS_ai_attackNextStep_80F8A9C, object, attack->DamageAndExtraDamage,
                                STRIKE_REGION_COLORS_ai_attackNextStep_80F8A9C);
    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(panel_x, object->PanelY);
    u32 spark_params = STRIKE_SPARK_PARAMS + (read_object_flip(object).flipped << SPARK_FLIP_SHIFT);
    return spawn_effect_object_0_report(position.x, position.y, STRIKE_SPARK_Z, spark_params).list_head_or_slot_map;
}

/* One frame of a strike at the panel in front. Returns what the last call leaves for the caller, or previous_value. */
u32 ai_attack_step_sub_80F8A9C(BattleObject *object, AIAttackVars *attack, u32 previous_value) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = STRIKE_ANIMATION_ai_attackNextStep_80F8A9C;
        CounterResult counter = set_counter_time(STRIKE_COUNTER_TIME_ai_attackNextStep_80F8A9C, object, 0);
        play_sound_effect(STRIKE_SOUND_ai_attackNextStep_80F8A9C, 0);
        attack->StepTimer = STRIKE_FRAMES;
        return counter.actor_type_or_mask;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left == STRIKE_HIT_FRAME) {
        return hit_panel_in_front(object, attack);
    }
    if (frames_left <= 0) {
        attack->StepAndInitFlag = STEP_AFTER_STRIKE;
    }
    return previous_value;
}

/* ai_attackNextStep_80F8A9C(r5 = battle object, r7 = AI attack vars) -> r1 */
Next ai_attackNextStep_80F8A9C(void) {
    R1 = ai_attack_step_sub_80F8A9C(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_updateAttackHoldState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Advance one frame of an AI attack hold. If no attack is in progress (StepInitialized == 0), start one: mark
 * the attack as active, switch the object to its attack animation, and load the hold timer with the attack's
 * duration. Otherwise count the hold timer down; when it reaches zero, hand the object back to
 * object_exitAttackState. */
ExitAttackResult ai_update_attack_hold_state(BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        /* Begin the attack hold: state 4, attack animation, timer = duration. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_CHARGE_HOLD;
        vars->StepTimer = vars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    /* Hold in progress: tick the timer down (16-bit counter, 32-bit compare). */
    u32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if ((s32)timer > 0) {
        return ATTACK_GOES_ON; /* still holding */
    }

    /* Timer expired: leave the attack state and propagate its result. */
    return exit_attack_state_object_exitAttackState(obj);
}

Next ai_updateAttackHoldState(void) {
    ExitAttackResult result = ai_update_attack_hold_state(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementTick_80F8B44 ── */
/* the handlers of off_80F8B58 (typed functions, called directly) */
void attack_move_to_panel(BattleObject *object, AIAttackVars *attackVars);
CollisionPanelsResult ai_attack_advance_step(BattleObject *battle_object, AIAttackVars *attack_vars);
void tick_step_timer_then_start_moving(BattleObject *object, AIAttackVars *attack_vars);
void tick_attack_state_sub_80F8C22(AIAttackVars *attack);
void delayed_element_attack_tick(u32 spawnArg1, u32 spawnArg2, u32 spawnArg3, BattleObject *owner, AIAttackVars *vars);
void tick_panel_strike_windup(BattleObject *attacker, AIAttackVars *vars, u32 element);
void wind_attack_update(BattleObject *battleObj, AIAttackVars *attackVars);
/* Selectors of off_80F8B58 (a byte offset; the ROM words, in order: 0x080f8b75, 0x080f8bd9, 0x080f8c05, 0x080f8c23, 0x080f8c4d, 0x080f8c7b, 0x080f8ccb). */
enum {
    RUN_AI_ATTACK_MOVE_TO_PANEL = 0,
    RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_AFTER_TIMER_80F8BD8 = 4,
    RUN_AI_ATTACK_BEGIN_MOVE_AFTER_DELAY_TICK_80F8C04 = 8,
    RUN_AI_ATTACK_TRY_SET_STATE2_THEN_WAIT_80F8C22 = 12,
    RUN_AI_DELAYED_ELEMENT_ATTACK_TICK = 16,
    RUN_AI_ATTACK_TICK_PANEL_STRIKE_WINDUP_80F8C7A = 20,
    RUN_AI_WIND_ATTACK_UPDATE = 24,
};

/* Run the current attack step's per-frame attack handler.
 * AttackStep stores a byte offset into the handler table. */
static void dispatch_attack_step_sub_80F8B44(AIAttackVars *attack_vars, BattleObject *object, u32 spawnArg2,
                                             u32 spawnArg3) {
    u32 element = attack_vars->AttackStep;
    switch (element) {
    case RUN_AI_ATTACK_MOVE_TO_PANEL:
        attack_move_to_panel(object, attack_vars);
        break;
    case RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_AFTER_TIMER_80F8BD8:
        ai_attack_advance_step(object, attack_vars);
        break;
    case RUN_AI_ATTACK_BEGIN_MOVE_AFTER_DELAY_TICK_80F8C04:
        tick_step_timer_then_start_moving(object, attack_vars);
        break;
    case RUN_AI_ATTACK_TRY_SET_STATE2_THEN_WAIT_80F8C22:
        tick_attack_state_sub_80F8C22(attack_vars);
        break;
    case RUN_AI_DELAYED_ELEMENT_ATTACK_TICK:
        /* delayed_element_attack_tick takes the handler's address, which the original leaves in its register */
        delayed_element_attack_tick(off_80F8B58[RUN_AI_DELAYED_ELEMENT_ATTACK_TICK / sizeof(*off_80F8B58)], spawnArg2,
                                    spawnArg3, object, attack_vars);
        break;
    case RUN_AI_ATTACK_TICK_PANEL_STRIKE_WINDUP_80F8C7A:
        tick_panel_strike_windup(object, attack_vars, spawnArg3);
        break;
    case RUN_AI_WIND_ATTACK_UPDATE:
        wind_attack_update(object, attack_vars);
        break;
    default: /* out of domain: byte offset 28 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf715b500) */
        break;
    }
}

/* Preserve the attack variables register across the handler call. */
Next aiAttack_dispatchHitElementTick_80F8B44(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    u32 saved_r7 = R7;
    dispatch_attack_step_sub_80F8B44(G(AIAttackVars, R7), G(BattleObject, R5), R2, R3);
    R7 = saved_r7;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackMoveToPanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Call the attack's panel chooser through its code address. It returns the
 * chosen panel X (0 if there is none) and stores the panel Y in *panelY. */
static u32 choose_target_panel_ai_attackMoveToPanel(u32 chooser, u32 target, u32 requiredPanelFlags,
                                                    u32 forbiddenPanelFlags, u32 *panelY, BattleObject *object,
                                                    AIAttackVars *vars) {
    u32 panelX;
    AiPanelPosition panel =
        choose_ai_target_panel(target, chooser, requiredPanelFlags, forbiddenPanelFlags, object, vars);
    panelX = panel.x;
    *panelY = panel.y;
    return panelX;
}

/* Start an AI attacker's move to a new panel. If the object cannot move, or the
 * chooser finds no panel, leave the attack state instead. */
void attack_move_to_panel(BattleObject *object, AIAttackVars *attackVars) {
    if (object_can_move(object)) {
        /* Each alliance has a pair of panel flag masks: {required, forbidden}. */
        const Rec_byte_80F8BC8 *panelMasks = &byte_80F8BC8[object->Alliance];
        u32 requiredPanelFlags = panelMasks->unk_00;
        u32 forbiddenPanelFlags = panelMasks->unk_04;
        BattleObject *target = attackVars->TargetObjectPtr;
        u32 chooser = attackVars->PanelChooseCallback;
        u32 panelY;
        u32 panelX = choose_target_panel_ai_attackMoveToPanel(chooser, (uintptr_t)target, requiredPanelFlags,
                                                              forbiddenPanelFlags, &panelY, object, attackVars);

        if (panelX != 0) {
            object->FuturePanelX = panelX;
            object->FuturePanelY = panelY;
            reserve_panel(panelX, panelY, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

            /* Set up the movement animation and its timer. */
            object->CurAnim = CUR_ANIM_DESPAWN;
            attackVars->AiAttackParamWord = 0;
            attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
            attackVars->AttackSucceeded = 1;
            attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
            return;
        }
    }

    attackVars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

/* ai_attackMoveToPanel(r5 = battle object, r7 = AI attack vars). */
Next ai_attackMoveToPanel(void) {
    attack_move_to_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToFuturePanelAfterTimer_80F8BD8 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Count down the AI attack's step timer once per update. While time remains,
 * do nothing. When it runs out, snap the object onto its reserved panel,
 * refresh its collision panels, then restart the step timer and set the hit
 * element to the next step. */
CollisionPanelsResult ai_attack_advance_step(BattleObject *battle_object, AIAttackVars *attack_vars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 step_timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = step_timer;
    if (step_timer > 0) {
        return panels;
    }

    battle_object->CurAnim = CUR_ANIM_ANIM_WAIT;

    /* Move the object to the panel it was heading for. */
    u8 future_x = battle_object->FuturePanelX;
    u8 future_y = battle_object->FuturePanelY;
    battle_object->PanelX = future_x;
    battle_object->PanelY = future_y;

    remove_panel_reserve(future_x, future_y, (uintptr_t)battle_object);
    set_coordinates_from_panels(battle_object);
    panels = update_collision_panels_object_updateCollisionPanels(battle_object);

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    /* The original stored 16 bits at AttackStep, so the byte after it
     * (StepInitialized) is cleared as well. */
    attack_vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attack_vars->StepInitialized = 0;

    return panels;
}

/* aiAttack_moveToFuturePanelAfterTimer_80F8BD8(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_moveToFuturePanelAfterTimer_80F8BD8(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = ai_attack_advance_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_beginMoveAfterDelayTick_80F8C04 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { OBJECT_FLAG_CLEAR_ON_MOVE = 0x40 };

/* Start moving when the attack's delay expires. */
void tick_step_timer_then_start_moving(BattleObject *object, AIAttackVars *attack_vars) {
    s32 remaining = attack_vars->StepTimer - 1;

    /* Test the signed countdown before truncation to the stored halfword. */
    attack_vars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    clear_object_flags(OBJECT_FLAG_CLEAR_ON_MOVE, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* Advance the attack step and clear StepInitialized in one halfword write. */
    const u16 next_step = AI_ATTACK_STEP_INTRO;
    __builtin_memcpy(&attack_vars->AttackStep, &next_step, sizeof(next_step));
}

Next aiAttack_beginMoveAfterDelayTick_80F8C04(void) {
    tick_step_timer_then_start_moving(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_trySetState2ThenWait_80F8C22 ── */
u32 try_set_object_state2(BattleObject **object_ref);

/* Frames to wait after the target switch succeeds, before the next attack element runs. */
enum {
    WAIT_FRAMES_BEFORE_NEXT_ELEMENT = 0x10,
};

/* Per-frame attack state tick for an AI object. attack is the object's AI attack block. Element 0: try
 * to switch the object named by the scratch word to state 2. On success, arm the wait timer and switch
 * the element to ATTACK_ELEMENT_WAIT_NEXT. Otherwise: count the step timer down. When it reaches zero
 * or below, set the attack step to AI_ATTACK_STEP_MOVE. */
void tick_attack_state_sub_80F8C22(AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        /* The whole word starting at ScratchVar is the address of the object pointer. */
        BattleObject **objectRef = *(BattleObject ***)&attack->ScratchVar;
        u32 switched = try_set_object_state2(objectRef);
        if (switched != 0) {
            attack->StepTimer = WAIT_FRAMES_BEFORE_NEXT_ELEMENT;
            attack->StepInitialized = AI_STEP_INITIALIZED;
        }
        return;
    }

    s32 framesLeft = attack->StepTimer - 1;
    attack->StepTimer = framesLeft;
    if (framesLeft <= 0) {
        /* The original stores 16 bits at AttackStep: the low byte is the hit
         * element, the high byte (StepInitialized) is cleared. */
        attack->AttackStep = AI_ATTACK_STEP_MOVE;
        attack->StepInitialized = 0;
    }
}

Next aiAttack_trySetState2ThenWait_80F8C22(void) {
    tick_attack_state_sub_80F8C22(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_delayedElementAttackTick ── */
u32 spawn_linked_child_battleObject_spawnLinkedChildAtOwnerPos_80E40C2(u32 r1, u32 r2, u32 r3, u32 r4,
                                                                       BattleObject *owner, u16 *extra_vars_addr);

/* Delayed element attack AI step.
 * Armed state (StepInitialized == 0): flag the attack as pending, play the attack
 * animation, spawn the linked child at the owner's position, and start the delay timer.
 * Waiting state: count the timer down; once it runs out, arm the attack step. */

#define ELEMENT_ATTACK_ANIM  0x11 /* animation played when the attack starts */
#define ELEMENT_ATTACK_DELAY 0x1E /* frames to wait before the hit is armed */
#define ELEMENT_HIT_ARMED    0x14 /* AttackStep value that arms the hit */

void delayed_element_attack_tick(u32 spawnArg1, u32 spawnArg2, u32 spawnArg3, BattleObject *owner, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        owner->CurAnim = ELEMENT_ATTACK_ANIM;
        /* AiAttackParam is the slot handed to the spawn along with the owner. */
        spawn_linked_child_battleObject_spawnLinkedChildAtOwnerPos_80E40C2(spawnArg1, spawnArg2, spawnArg3, 0, owner,
                                                                           &vars->AiAttackParam);
        vars->StepTimer = ELEMENT_ATTACK_DELAY;
        return;
    }

    /* Count down. The timer has run out when it was 1 or less before this tick. */
    u16 timer_before = vars->StepTimer;
    vars->StepTimer = timer_before - 1;
    if (timer_before > 1) {
        return;
    }

    /* The original stores 16 bits here: the attack step goes in the first byte and
     * zero in the next byte (StepInitialized), so the attack is re-armed. */
    vars->AttackStep = ELEMENT_HIT_ARMED;
    vars->StepInitialized = 0;
}

Next ai_delayedElementAttackTick(void) {
    /* The spawn runs register code inside; the original keeps these registers. */
    u32 entry_r4 = R4, owner = R5, entry_r6 = R6;
    delayed_element_attack_tick(R1, R2, R3, G(BattleObject, owner), G(AIAttackVars, R7));
    R4 = entry_r4;
    R5 = owner;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickPanelStrikeWindup_80F8C7A ── */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
StrikeRowResult strike_panels_ahead(BattleObject *object, AIAttackVars *attack_vars, u32 element);

enum {
    WINDUP_ANIM_aiAttack_tickPanelStrikeWindup_80F8C7A = 0x12,      /* animation of the attacker during the windup */
    WINDUP_COUNTER_TIME_aiAttack_tickPanelStrikeWindup_80F8C7A = 8, /* counter window opened by the windup */
    WINDUP_SOUND = 0x10C,                                           /* sound played when the windup starts */
    WINDUP_FRAMES_aiAttack_tickPanelStrikeWindup_80F8C7A = 0x1E,
    TIMER_STRIKE_MARK = 0x14, /* timer value that shakes the screen and strikes */
    ATTACK_STEP_LATE = 0x18,  /* written once the timer has run out */
    SHAKE_STRENGTH = 2,
    SHAKE_FRAMES_aiAttack_tickPanelStrikeWindup_80F8C7A = 0x1E
};

/* aiAttack_tickPanelStrikeWindup_80F8C7A: AI attack step. The first call sets up the attack and plays its
 * sound, and later calls count the step timer down. At TIMER_STRIKE_MARK the screen shakes and the panels
 * ahead in the row are struck. Once the timer reaches 0 the attack step is set to ATTACK_STEP_LATE. */
void tick_panel_strike_windup(BattleObject *attacker, AIAttackVars *vars, u32 element) {
    if (vars->StepInitialized == 0) {
        /* First step: start the windup. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        attacker->CurAnim = WINDUP_ANIM_aiAttack_tickPanelStrikeWindup_80F8C7A;

        CounterResult counter =
            set_counter_time(WINDUP_COUNTER_TIME_aiAttack_tickPanelStrikeWindup_80F8C7A, attacker, element);
        play_sound_effect(WINDUP_SOUND, (uintptr_t)counter.ai_data);

        vars->StepTimer = WINDUP_FRAMES_aiAttack_tickPanelStrikeWindup_80F8C7A;

        BattleObject *attack_param = vars->AiAttackParamObject;
        if (attack_param != NULL) {
            attack_param->CurAction = 1;
        }
        return;
    }

    /* Later steps: count the timer down. A timer of 0 goes to -1 here. */
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;

    if (timer == TIMER_STRIKE_MARK) {
        camera_initShakeEffect(SHAKE_STRENGTH, SHAKE_FRAMES_aiAttack_tickPanelStrikeWindup_80F8C7A);
        strike_panels_ahead(attacker, vars, element);
    } else if (timer <= 0) {
        /* A halfword store over the attack step. */
        vars->StepAndInitFlag = ATTACK_STEP_LATE;
    }
}

Next aiAttack_tickPanelStrikeWindup_80F8C7A(void) {
    u32 object_addr = R5, saved_r4 = R4, saved_r6 = R6;
    tick_panel_strike_windup(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R4 = saved_r4;
    R5 = object_addr;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_windAttackUpdate ── */
/* Value written to the attached attack parameter when the wind attack arms. */
enum { ATTACK_PARAM_ARMED = 2 };

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_windAttackUpdate: 080F8CCA-080F8CF8 THUMB, bn6f asm31.s:148805
 *
 * Wind attack AI update. The first frame arms the attack: it sets the element
 * marker, switches the battle object to animation 7, loads the step timer, and
 * flags the attached AI attack parameter. Later frames count the timer down and
 * exit the attack state once it runs out. */
void wind_attack_update(BattleObject *battleObj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* First frame: start the wind attack */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_CHARGE_HOLD;
        attackVars->StepTimer = attackVars->AttackDuration;

        BattleObject *attackParam = attackVars->AiAttackParamObject;
        if (attackParam != NULL) {
            attackParam->CurAction = ATTACK_PARAM_ARMED;
        }
        return;
    }

    /* Later frames: count the timer down; exit the attack state when it runs out.
     * The test is on the signed result of (timer - 1), not on the stored value. */
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer <= 0) {
        exit_attack_state_object_exitAttackState(battleObj);
    }
}

Next ai_windAttackUpdate(void) {
    wind_attack_update(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_getRandomFilteredPanel_80F8CF8 ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
s32 scan_panels_filtered(u32 ignore_row, u32 wanted_set, u32 wanted_clear, u8 *panel_list);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);

/* Pick a random panel that passes the flags, at best outside the object's row. If none does, the object stays where
 * it is. */
ListedPanel pick_panel_preferring_other_row(u32 required, u32 forbidden, BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    u32 count = scan_panels_filtered(object->PanelY, required, forbidden, panels);
    if (count == 0) {
        count = get_other_panels_filtered(required, forbidden, object, panels);
    }
    if (count == 0) {
        return (ListedPanel){object->PanelX, object->PanelY};
    }
    PickedPanelWithValue pick = pick_listed_panel(panels, count);
    return (ListedPanel){pick.column, pick.row};
}

/* battle_getRandomFilteredPanel_80F8CF8(r2, r3 = panel flags, r5 = battle object) -> r0 = column, r1 = row */
Next battle_getRandomFilteredPanel_80F8CF8(void) {
    ListedPanel pick = pick_panel_preferring_other_row(R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomRow2PanelBehindObject_80F8D3E ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PositiveRngResult step_positive_rng(void);

enum {
    TARGET_ROW = 2,
    COLUMN_COUNT = 6,
    MIN_DISTANCE = 2,
    PACKED_ROW_SHIFT_battle_pickRandomRow2PanelBehindObject_80F8D3E = 4, /* a candidate is column | row << 4 */
    PACKED_COLUMN_MASK_battle_pickRandomRow2PanelBehindObject_80F8D3E = 7
};

typedef struct {
    u32 column;                    /* chosen column, or 0 if no panel qualified */
    u32 row;                       /* chosen row; if no panel qualified, what the last search step left behind */
    u32 quotient_or_checked_index; /* |random / candidate count| from the BIOS division, or the forbidden mask if it did not run */
} PanelPick_sub_80F8D3E;

/* Pick a random middle-row panel at least two columns behind `object`
 * (relative to the front direction of `self`) that has all of the
 * `required` panel flags and none of the `forbidden` ones. */
static PanelPick_sub_80F8D3E pick_random_back_panel(BattleObject *object, BattleObject *self, u32 required,
                                                    u32 forbidden) {
    u32 own_column = object->PanelX;
    u8 candidates[COLUMN_COUNT];
    u32 count = 0;
    u32 last_row_value = 0;
    u32 checked_index = forbidden;
    PanelPick_sub_80F8D3E pick;

    for (u32 column = 1; column <= COLUMN_COUNT; column++) {
        FrontDirection front = front_direction_of(self);
        last_row_value = front.direction_flip;

        s32 distance = front.facing_multiplier * (own_column - column);
        if (distance < MIN_DISTANCE) {
            continue;
        }

        last_row_value = TARGET_ROW;
        if (test_panel_with_checked_index(column, TARGET_ROW, required, forbidden, &checked_index).check.result != 0) {
            candidates[count] =
                column | (TARGET_ROW << PACKED_ROW_SHIFT_battle_pickRandomRow2PanelBehindObject_80F8D3E);
            count++;
        }
    }

    if (count == 0) {
        pick.column = 0;
        pick.row = last_row_value;
        pick.quotient_or_checked_index = checked_index;
        return pick;
    }

    PositiveRngResult random = step_positive_rng();
    BiosDivision division = bios_divide(random.value, count);
    u8 chosen = candidates[division.remainder];
    pick.column = chosen & PACKED_COLUMN_MASK_battle_pickRandomRow2PanelBehindObject_80F8D3E;
    pick.row = chosen >> PACKED_ROW_SHIFT_battle_pickRandomRow2PanelBehindObject_80F8D3E;
    pick.quotient_or_checked_index = division.magnitude;
    return pick;
}

/* battle_pickRandomRow2PanelBehindObject_80F8D3E(r0 = object, r2 = required flags, r3 = forbidden flags, r5 = self)
 *   -> r0 = column, r1 = row, r3 = quotient of the random index division if a panel was picked */
Next battle_pickRandomRow2PanelBehindObject_80F8D3E(void) {
    PanelPick_sub_80F8D3E pick = pick_random_back_panel(G(BattleObject, R0), G(BattleObject, R5), R2, R3);
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.quotient_or_checked_index;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelInFrontColumn ── */
PanelColumnScan scan_panel_column_with_object_get_panel_data_offset_address(u32 object, u8 *panel_id_list,
                                                                            u32 wanted_set, u32 wanted_clear,
                                                                            u32 *object_get_panel_data_offset_address,
                                                                            u32 *checked_index_value);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
/* Pick a random panel that passes the flags, from the column nearest to the far edge of the field (as the object
 * faces) that has one. Column 0: none has. */
static PickedPanelWithValue pick_panel_from_far_edge(u32 required, u32 forbidden, BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    s32 step = -front_direction_of(object).facing_multiplier;
    s32 column = object->Alliance == 0 ? PANEL_PICK_COLUMNS : 1;
    u32 lookup_address, checked_index;
    PanelColumnScan scan;
    do {
        scan = scan_panel_column_with_object_get_panel_data_offset_address(column, panels, required, forbidden,
                                                                           &lookup_address, &checked_index);
        if (scan.count != 0) {
            return pick_listed_panel(panels, scan.count);
        }
        column += step;
    } while (column >= 1 && column <= PANEL_PICK_COLUMNS);
    return (PickedPanelWithValue){0, scan.last_row_value, checked_index};
}

/* battle_pickRandomPanelInFrontColumn(r2, r3 = panel flags, r5 = battle object) -> r0 = column, r1 = row, r3 */
Next battle_pickRandomPanelInFrontColumn(void) {
    PickedPanelWithValue pick = pick_panel_from_far_edge(R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── sub_80F8DFE ── */
u32 get_panels_in_row_filtered(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out, u32 *second_result);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);

enum {
    PANEL_LIST_SIZE_sub_80F8DFE = 0x18, /* bytes of panel list the picker has room for */
    PANEL_COLUMN_MASK_sub_80F8DFE = 7,  /* a list entry holds the column in its low bits */
    PANEL_ROW_SHIFT_sub_80F8DFE = 4     /* and the row in its high nibble */
};

typedef struct {
    u32 column;
    u32 row;
    u32 quotient;
} PanelPick_sub_80F8DFE;

/* Picks a random panel that passes the filter: from the target's row, or, if that row has none,
 * from the whole field except the attacker's own panel. All results are about the chosen panel
 * and the random division that chose it. */
static PanelPick_sub_80F8DFE pick_random_panel_sub_80F8DFE(BattleObject *target, u32 required_flags,
                                                           u32 forbidden_flags, BattleObject *attacker) {
    PanelPick_sub_80F8DFE pick;
    u8 panel_list[PANEL_LIST_SIZE_sub_80F8DFE];
    u32 unused_second_result;

    u32 count =
        get_panels_in_row_filtered(target->PanelY, required_flags, forbidden_flags, panel_list, &unused_second_result);
    if (count == 0) {
        count = get_other_panels_filtered(required_flags, forbidden_flags, attacker, panel_list);
        if (count == 0) {
            /* Nothing to pick: the last two results are what the field scan left behind. */
            pick.column = 0;
            pick.row = 0;
            pick.quotient = forbidden_flags;
            return pick;
        }
    }

    u32 rng = step_positive_rng().value;

    /* The random value is non-negative and the count positive, so this matches the BIOS Div. */
    u8 panel = panel_list[rng % count];
    pick.column = panel & PANEL_COLUMN_MASK_sub_80F8DFE;
    pick.row = panel >> PANEL_ROW_SHIFT_sub_80F8DFE;
    pick.quotient = rng / count;
    return pick;
}

/* sub_80F8DFE(r0 = target, r2 = required flags, r3 = forbidden flags, r5 = attacker) -> r0, r1, r3; r6 and r7 are restored */
Next sub_80F8DFE(void) {
    u32 entry_r6 = R6, entry_r7 = R7; /* the original pops r6 and r7 back */
    PanelPick_sub_80F8DFE pick = pick_random_panel_sub_80F8DFE(G(BattleObject, R0), R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.quotient;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnPanelStrikeRowAhead_80F8E48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80F8E48(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_80F8E48(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

PanelStrikeResult spawn_type6a_panel_strike(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                            BattleObject *parent, u32 damage);

enum {
    STRIKE_MAX_STEPS = 6,
    STRIKE_DELAY_PER_STEP = 5, /* low byte of the strike parameter grows by this each step */
    STRIKE_PARAM_BYTE1 = 0x42,
    STRIKE_PARAM_BYTE2 = 5,
    STRIKE_PARAM_BYTE3 = 9
};

/* The spawn's fourth argument: only the top byte of the strike parameter. */
#define STRIKE_SPAWN_ARG3 ((u32)STRIKE_PARAM_BYTE3 << 24)

/* Packed strike parameter for a step (1..6): the per-step delay in the low byte,
 * then three fixed bytes. */
static u32 strike_param_word(u32 step) {
    return ((step - 1) * STRIKE_DELAY_PER_STEP) | (STRIKE_PARAM_BYTE1 << 8) | (STRIKE_PARAM_BYTE2 << 16) |
           STRIKE_SPAWN_ARG3;
}

/* Strike the panels in a line ahead of the object, out to six steps along its facing
 * direction. Each step's panel is struck if it is valid; the first invalid one ends the
 * line. */
StrikeRowResult strike_panels_ahead(BattleObject *object, AIAttackVars *attack_vars, u32 element) {
    StrikeRowResult result = {0, element};

    for (u32 step = 1; step <= STRIKE_MAX_STEPS; step++) {
        u32 front = call_object_getFrontDirection_sub_80F8E48(object);
        u32 panel_x = front * step + object->PanelX;
        u32 panel_y = object->PanelY;
        result.panel_value = panel_y;

        if (call_object_isValidPanel_sub_80F8E48(panel_x, panel_y) == 0) {
            break;
        }

        u32 hit_element = attack_vars->HitElementFlags;
        u32 damage = attack_vars->DamageAndExtraDamage;
        PanelStrikeResult strike = spawn_type6a_panel_strike(panel_x, panel_y, hit_element, STRIKE_SPAWN_ARG3,
                                                             strike_param_word(step), object, damage);
        result.panel_value = strike.resultPanelX;
        result.element = strike.resultElement;
    }
    return result;
}

/* r4, r5 and r6 are held across the call so they end as they were on entry. */
Next aiAttack_spawnPanelStrikeRowAhead_80F8E48(void) {
    u32 object_addr = R5, saved_r4 = R4, saved_r6 = R6;
    StrikeRowResult row = strike_panels_ahead(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R4 = saved_r4;
    R5 = object_addr;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_trySetState2 ── */
/* The state value this function writes into the object. */
enum { NEW_OBJECT_STATE = 2 };

/* Switch the object referenced by *object_ref to state 2, if there is an object
 * and it is not busy. Returns 1 if the state was set, 0 otherwise. */
u32 try_set_object_state2(BattleObject **object_ref) {
    BattleObject *object = *object_ref;

    if (object == NULL || object->CurAction != 0) {
        return 0;
    }

    object->Param4 = NEW_OBJECT_STATE;
    return 1;
}

Next object_trySetState2(void) {
    R0 = try_set_object_state2(G(BattleObject *, R0));
    RETURN_TO_CALLER();
}

/* ── battle_highlightFrontPanel ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

/* highlight argument that selects the front-tile highlight shape */
enum { FRONT_PANEL_HIGHLIGHT_ARG = 0x11 };

/* Highlight the panel one tile in front of a battle object.
 * The front panel is the object's panel position with X shifted by its facing step (+1 or -1).
 * Returns the values the region highlight leaves for the caller. */
HighlightRegionLeftovers battle_highlightFrontPanel_body(BattleObject *object) {
    u32 frontStep = front_direction_of(object).facing_multiplier;
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 flipFlags = object->AllianceAndDirectionFlip;

    return highlight_panel_region(frontStep + panelX, panelY, FRONT_PANEL_HIGHLIGHT_ARG, flipFlags);
}

Next battle_highlightFrontPanel(void) {
    battle_highlightFrontPanel_body(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
