/*
 * battle/enemies/eraseman_ai.c
 * The AI of EraseMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_runStateScriptHandler_80F5928 ── */
/* ai_runStateScriptHandler_80F5928: runs the AI script handler selected by the battle object's AI state. */

BossAttackChoice choose_boss_attack(BattleObject *battle, AIState *state, AIAttackVars *vars, u32 incomingDifficulty,
                                    u32 savedValue);
void reset_attack_if_not_moved(BattleObject *actor, AIState *aiState, AIAttackVars *attackVars, u32 *result);

/* AIData layout as this function uses it: the AI state lies in a gap of the header struct. */
typedef struct {
    u8 pad_00[oAIData_AIState];
    AIState State;
} AIDataStateView_ai_runStateScriptHandler_80F5928;

/* The AI state's script id is a byte offset into the two-entry handler table. */
enum { AI_SCRIPT_DECIDE_ATTACK = 0, AI_SCRIPT_RESET_IF_NOT_MOVED = 4 };

static void run_ai_state_script(BattleObject *battle_obj, u32 difficulty, u32 saved_value) {
    AIData *ai_data = battle_obj->AIDataPtr;
    AIState *ai_state = &((AIDataStateView_ai_runStateScriptHandler_80F5928 *)ai_data)->State;
    AIAttackVars *attack_vars = (AIAttackVars *)ai_data->AttackVars;
    u32 script_id = ai_state->ScriptId;

    switch (script_id) {
    case AI_SCRIPT_DECIDE_ATTACK:
        choose_boss_attack(battle_obj, ai_state, attack_vars, difficulty, saved_value);
        break;
    case AI_SCRIPT_RESET_IF_NOT_MOVED: {
        u32 result = script_id;
        reset_attack_if_not_moved(battle_obj, ai_state, attack_vars, &result);
        break;
    }
    default:
        /* out of domain: the table has only two handlers */
        break;
    }
}

/* ai_runStateScriptHandler_80F5928 (r5 = battle object) */
Next ai_runStateScriptHandler_80F5928(void) {
    run_ai_state_script(G(BattleObject, R5), R2, R4);
    RETURN_TO_CALLER();
}

/* ── ai_decideAttackPattern ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
PositiveRngResult step_positive_rng(void);
AIAttackVars *load_boss_attack_vars(u32 attack_index, BattleObject *battle_object);
u32 lookup_object_table_value_sub_80F5A8C(BattleObject *object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);
void init_boss_attack2_panel_target(AIAttackVars *aiVars, BattleObject *bossObj);
TableDelayPick pick_table_delay_value(BattleObject *object);
void start_attack4(u32 action, u32 object);

enum {
    BOSS_WAIT_TURN_ACTION = 9,         /* action used on a turn without an attack */
    BOSS_NORMAL_ATTACK_ACTION = 10,    /* action that starts the normal attack */
    BOSS_MIN_ATTACKS_BEFORE_SECOND = 3 /* plus a random 0 or 1 */
};

/* What the attack chooser hands back to its caller. */

/* Choose what the boss does this turn: wait and move, the normal attack,
 * or (after enough normal attacks) the second attack. */
BossAttackChoice choose_boss_attack(BattleObject *battle, AIState *state, AIAttackVars *vars, u32 incomingDifficulty,
                                    u32 savedValue) {
    BossAttackChoice choice;

    choice.savedValue = savedValue;
    choice.stateAddress = (uintptr_t)state;

    /* The per-difficulty table gives how many turns to wait before attacking. */
    AiTierResult limitTier = get_ai_difficulty_tier(battle, incomingDifficulty);
    u32 turnLimit = dword_80F59E4[limitTier.tier];

    if (state->TurnCounter < turnLimit) {
        /* Still waiting: count the turn and choose a random panel move. */
        state->TurnCounter++;

        AiTierResult moveTier = get_ai_difficulty_tier(battle, limitTier.difficulty);
        vars->AttackVariant = moveTier.tier;
        vars->PanelChooseCallback = A_ai_pickRandomFilteredPanelInFront + 1;

        TableDelayPick delayPick = pick_table_delay_value(battle);
        vars->AttackDuration = delayPick.delay;

        /* Target the opposing side's player object. */
        FindPlayerResult player = find_player_actor(battle->Alliance ^ 1);
        vars->TargetObjectPtr = player.actor;

        start_attack4(BOSS_WAIT_TURN_ACTION, (uintptr_t)battle);

        /* Starting the action leaves both returned values at zero. */
        return choice;
    }

    /* Turn limit reached: reset the turn counter and roll for the second attack. */
    state->TurnCounter = 0;

    PositiveRngResult rng = step_positive_rng();
    u32 threshold = (rng.value & 1) + BOSS_MIN_ATTACKS_BEFORE_SECOND;

    if (state->AttackCounter >= threshold) {
        /* Enough attacks used: reset the counter and start the second attack. */
        state->AttackCounter = 0;

        init_boss_attack2_panel_target(vars, battle);

        /* Starting the second attack leaves zero values and "equal" flags. */
        return choice;
    }

    /* Start a normal attack: count it, set up the attack, then target the player. */
    state->AttackCounter++;

    AiTierResult attackTier = get_ai_difficulty_tier(battle, rng.seed_shl1);
    vars->AttackVariant = attackTier.tier;
    vars->HitElementFlags = 0;

    load_boss_attack_vars(0, battle);

    vars->PanelChooseCallback = A_ai_pickTargetPanel_80F6154 + 1;
    vars->AttackDuration = lookup_object_table_value_sub_80F5A8C(battle);

    FindPlayerResult player = find_player_actor(battle->Alliance ^ 1);
    vars->TargetObjectPtr = player.actor;

    set_attack_zero(BOSS_NORMAL_ATTACK_ACTION, battle);
    state->ScriptId = AI_SCRIPT_WAIT;

    return choice;
}

/* Thin adapter: boss object, AI state and attack variables in; results and flags out. */
Next ai_decideAttackPattern(void) {
    BossAttackChoice choice = choose_boss_attack(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R2, R4);
    R4 = choice.savedValue;
    R6 = choice.stateAddress;
    RETURN_TO_CALLER();
}

/* ── ai_resetAttackIfNotMoved ── */
void init_boss_attack2_panel_target(AIAttackVars *aiVars, BattleObject *bossObj);

/* If the last attack did not succeed, restart it: clear the attack counter and
 * pick a new two-panel target. Either way, go back to script 0.
 * `result` receives the AttackSucceeded byte before the target picker runs, and
 * the picker may then leave its own value there. */
void reset_attack_if_not_moved(BattleObject *actor, AIState *aiState, AIAttackVars *attackVars, u32 *result) {
    *result = attackVars->AttackSucceeded;

    if (*result == 0) {
        aiState->AttackCounter = 0;
        init_boss_attack2_panel_target(attackVars, actor);
    }

    aiState->ScriptId = 0;
}

Next ai_resetAttackIfNotMoved(void) {
    AIState *aiState = G(AIState, R6);
    reset_attack_if_not_moved(G(BattleObject, R5), aiState, G(AIAttackVars, R7), &R0);
    R6 = (u32)(uintptr_t)aiState;
    RETURN_TO_CALLER();
}

/* ── ai_spawnChildWithTierAndParamPair1_80F59FE ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
VersionedParamPair pack_versioned_param_pair(u32 index, BattleObject *battle_object);
SpawnChildResult_sub_80E9A1C spawn_child_object_sub_80E9A1C(u32 firstValue, u32 x, u32 element, u32 z, u32 params,
                                                            BattleObject *parent, u32 damage);

/* Spawn a child object for the AI actor, using its difficulty tier and versioned parameter pair #1.
 * The packed parameters of the pair are passed both as the first value and as the damage word.
 * The forwarded argument is passed on unchanged. */
static SpawnChildResult_sub_80E9A1C spawn_child_with_tier_and_params(u32 forwarded_arg, BattleObject *actor) {
    u32 tier = get_ai_difficulty_tier(actor, 0).tier;

    VersionedParamPair pair = pack_versioned_param_pair(1, actor);

    return spawn_child_object_sub_80E9A1C(pair.params, pair.ai_data, 0, forwarded_arg, tier, actor, pair.params);
}

/* ai_spawnChildWithTierAndParamPair1_80F59FE(forwarded argument, AI actor); the saved registers are preserved. */
Next ai_spawnChildWithTierAndParamPair1_80F59FE(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    SpawnChildResult_sub_80E9A1C spawned = spawn_child_with_tier_and_params(R3, G(BattleObject, R5));
    R3 = spawned.r3;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_endAttack ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

enum {
    ATTACKING_OBJECT_FLAG = 0x40,
    END_ATTACK_HIT_MODIFIER_BASE = 3,
    END_ATTACK_SELF_TABLE_ARG = 1,
    END_ATTACK_TARGET_TABLE_ARG = 2,
    AI_ATTACK_VARS_OFFSET_battle_endAttack = 0xA0
};

/* AI data layout as this function uses it: only the attack variables. */
typedef struct {
    u8 pad_00[AI_ATTACK_VARS_OFFSET_battle_endAttack];
    AIAttackVars attackVars;
} EndAttackAIData;

/* battle_endAttack (080F5A1A): clear the attack flag, claim the status slot, set up
 * collision for the attacking object, and release its target panel reservation.
 * The result of the panel release is the result of this function.
 * checked_index is set from the last remove_panel_reserve call. */
static RemovePanelReserveResult battle_endAttack_body(BattleObject *object, u32 *checked_index) {
    clear_object_flags(ATTACKING_OBJECT_FLAG, object);
    status_list_add(0, 0, object);
    update_collision_data(object, END_ATTACK_HIT_MODIFIER_BASE, END_ATTACK_SELF_TABLE_ARG, END_ATTACK_TARGET_TABLE_ARG);
    set_collision_region_object_setCollisionRegion(object, 1);

    /* Copy the damage-counter disabler into the collision data:
     * a 16-bit self-damage field and an 8-bit stamina disabler field. */
    u32 disabler = object->DamageAndStaminaDamageCounterDisabler;
    CollisionData *collisionData = object->CollisionDataPtr;
    collisionData->SelfDamage = disabler;
    collisionData->StaminaDamageCounterDisabler = disabler;

    /* Release the panel reserved for the attack's target. */
    AIAttackVars *attackVars = &((EndAttackAIData *)object->AIDataPtr)->attackVars;
    u8 targetPanelX = attackVars->TargetPanelX;
    u8 targetPanelY = attackVars->TargetPanelY;
    RemovePanelReserveOutcome reserve_outcome =
        release_panel_reservation(targetPanelX, targetPanelY, (uintptr_t)object);
    *checked_index = reserve_outcome.checkedIndex;
    return reserve_outcome.result;
}

/* battle_endAttack(r5 = object) -> returns as the original does */
Next battle_endAttack(void) {
    R3 = END_ATTACK_HIT_MODIFIER_BASE; /* left over from the collision update */
    RemovePanelReserveResult result = battle_endAttack_body(G(BattleObject, R5), &R3);
    R1 = result.panel_flags_or_owner;
    RETURN_TO_CALLER();
}

/* ── battle_pickTableDelay ── */
PositiveRngResult step_positive_rng(void);

u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_pickTableDelay(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_pickTableDelay(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* Table of delay values at byte_80F5A84: two entries of one byte per AI
 * difficulty tier. A coin flip from the RNG picks one of the two entries. */
#define DELAY_TABLE      byte_80F5A84
#define DELAY_ENTRY_SIZE 4u /* bytes per table entry (one word) */
#define DELAY_FLAG_MASK  0xA000u
#define DELAY_FLAG_BONUS 0x1Eu /* 30 */

/* Returns a delay for the given object: a table entry, plus 30 if the object
 * has any of the flags in DELAY_FLAG_MASK set. */
TableDelayPick pick_table_delay_value(BattleObject *object) {
    PositiveRngResult rng = step_positive_rng();
    u32 coin = rng.value & 1u;
    u8 *entry = &DELAY_TABLE[coin * DELAY_ENTRY_SIZE];

    u32 delay = call_sub_800FE28_battle_pickTableDelay(entry, object);

    if (call_object_getFlag_battle_pickTableDelay(object) & DELAY_FLAG_MASK) {
        delay += DELAY_FLAG_BONUS;
    }

    return (TableDelayPick){delay, rng.seed_sign};
}

/* battle_pickTableDelay(object) -> delay, previous seed's top bit */
Next battle_pickTableDelay(void) {
    TableDelayPick pick = pick_table_delay_value(G(BattleObject, R5));
    R0 = pick.delay;
    RETURN_TO_CALLER();
}

/* ── ai_getDifficultyTierValue60to30_80F5A8C ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The ROM table dword_80F5A9C has one byte for each enemy AI difficulty tier, lowest first:
 * 60, 50, 40, 30. An AI version above the last tier reads the bytes after it. */

/* Look up the turn limit for this object's AI difficulty tier. */
u32 lookup_object_table_value_sub_80F5A8C(BattleObject *object) {
    return read_ai_tier_byte(dword_80F5A9C, object);
}

/* ai_getDifficultyTierValue60to30_80F5A8C(object) -> boss turn limit for the current difficulty */
Next ai_getDifficultyTierValue60to30_80F5A8C(void) {
    R0 = lookup_object_table_value_sub_80F5A8C(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_initBossAttack2PanelTarget ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *load_boss_attack_vars(u32 attack_index, BattleObject *battle_object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    PANEL_TARGET_HIT_ELEMENT_FLAGS = 3,
    PANEL_TARGET_DAMAGE_INDEX_ai_initBossAttack2PanelTarget = 2,
    PANEL_TARGET_ATTACK_STATE = 0xB
};

/* Set up the boss's panel-target attack against the opposing player. */
static void prepare_boss_panel_target(AIAttackVars *aiVars, BattleObject *bossObj, u32 incomingDifficulty) {
    AiTierResult difficulty = get_ai_difficulty_tier(bossObj, incomingDifficulty);
    aiVars->AttackVariant = difficulty.tier;
    aiVars->HitElementFlags = PANEL_TARGET_HIT_ELEMENT_FLAGS;

    /* Load the damage pair for this attack. */
    load_boss_attack_vars(PANEL_TARGET_DAMAGE_INDEX_ai_initBossAttack2PanelTarget, bossObj);

    /* Install the panel-selection callbacks as Thumb addresses. */
    aiVars->PanelChooseCallback = A_ai_findFirstPanelTowardEnemy_80F61B6 + 1;
    aiVars->ScratchVarWord = A_object_checkPanelOppositeFacing + 1;

    /* Use the boss's extra variables as the attack parameters. */
    aiVars->AiAttackParamWord = (uintptr_t)bossObj->ExtraVars;

    u32 opposingAlliance = bossObj->Alliance ^ 1;
    FindPlayerResult target = find_player_actor(opposingAlliance);
    aiVars->TargetObjectPtr = target.actor;

    set_attack_zero(PANEL_TARGET_ATTACK_STATE, bossObj);
}

void init_boss_attack2_panel_target(AIAttackVars *aiVars, BattleObject *bossObj) {
    prepare_boss_panel_target(aiVars, bossObj, 0);
}

Next ai_initBossAttack2PanelTarget(void) {
    prepare_boss_panel_target(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── ai_loadBossAttackDamagePair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_ai_loadBossAttackDamagePair(
    u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { BOSS_ATTACK_TABLE_ENTRY_SIZE = 8 };

/* Load the boss attack's version-specific damage and extra damage. */
AIAttackVars *load_boss_attack_vars(u32 attack_index, BattleObject *battle_object) {
    u32 table_offset = attack_index * BOSS_ATTACK_TABLE_ENTRY_SIZE;
    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_ai_loadBossAttackDamagePair(A_byte_80F5B34 + table_offset,
                                                                                          battle_object);
    u32 extra_damage = call_battle_aiGetVersionedTableEntry_800FE12_ai_loadBossAttackDamagePair(
        A_byte_80F5B58 + table_offset, battle_object);

    /* AttackVars is a byte array containing the attack variables. */
    AIAttackVars *attack_vars = (AIAttackVars *)battle_object->AIDataPtr->AttackVars;
    attack_vars->DamageAndExtraDamage = damage | (extra_damage << 16);
    return attack_vars;
}

/* ai_loadBossAttackDamagePair(r0 = attack index, r5 = battle object) -> r3 */
Next ai_loadBossAttackDamagePair(void) {
    R3 = (uintptr_t)load_boss_attack_vars(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getVersionedParamPair ── */
/* Size in bytes of one entry in the AI version tables. */
#define VERSIONED_TABLE_ENTRY_HALFWORDS 4

TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);

/* The packed parameter pair, plus the AI data pointer the second lookup hands back. */

/* Each table entry is VERSIONED_TABLE_ENTRY_HALFWORDS halfwords, one of which is
 * picked according to the battle object's AI version. The index selects one entry in
 * the first table and one in the second. Returns the first table's value in the low
 * halfword and the second table's value in the high halfword. */
VersionedParamPair pack_versioned_param_pair(u32 index, BattleObject *battle_object) {
    TableEntryResult first;
    TableEntryResult second;

    first = lookup_versioned_table_entry(&byte_80F5B34[index * VERSIONED_TABLE_ENTRY_HALFWORDS], battle_object);
    second = lookup_versioned_table_entry(&byte_80F5B58[index * VERSIONED_TABLE_ENTRY_HALFWORDS], battle_object);
    return (VersionedParamPair){(second.table_entry << 16) | first.table_entry, second.ai_data_address};
}

/* ai_getVersionedParamPair(index, battle object) -> packed pair, AI data pointer */
Next ai_getVersionedParamPair(void) {
    VersionedParamPair result = pack_versioned_param_pair(R0, G(BattleObject, R5));
    R0 = result.params;
    R1 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchMoveAttackStep_80F5B84 ── */
/* the handlers of jt_80F5B98 (typed functions, called directly) */
void attack_dash_to_target(BattleObject *obj, AIAttackVars *ai);
AttackStepArriveResult attack_step_arrive_typed(BattleObject *obj, AIAttackVars *attackVars,
                                                CollisionPanelsResult *panels);
ExitAttackResult pause_then_attack_step(BattleObject *obj, AIAttackVars *attackVars, u32 data);
/* Selectors of jt_80F5B98 (a byte offset; the ROM words, in order: 0x080f5ba5, 0x080f5c01, 0x080f5c2d). */
enum {
    RUN_AI_ATTACK_DASH_TO_TARGET = 0,
    RUN_AI_ATTACK_STEP_ARRIVE = 4,
    RUN_AI_ATTACK_STEP_PAUSE_THEN_ATTACK = 8,
};

/* Run the current step of the "dash to target, then attack" sequence:
 * dash to the target, arrive, then pause and attack. */
static void run_dash_attack_step(AIAttackVars *attackVars, BattleObject *obj, AIAttackVars *ai) {
    /* The disassembly names this offset AttackStep; here the byte is a jump-table offset
     * (0, 4 or 8) that selects the step. */
    u32 stepOffset = attackVars->AttackStep;

    switch (stepOffset) {
    case RUN_AI_ATTACK_DASH_TO_TARGET:
        attack_dash_to_target(obj, ai);
        break;
    case RUN_AI_ATTACK_STEP_ARRIVE: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        attack_step_arrive_typed(obj, ai, &panels);
        break;
    }
    case RUN_AI_ATTACK_STEP_PAUSE_THEN_ATTACK:
        pause_then_attack_step(obj, ai, 0);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf718b500) */
        break;
    }
}

/* ai_dispatchMoveAttackStep_80F5B84(r7 = AI attack vars) -> registers and flags as left by the step handler */
Next ai_dispatchMoveAttackStep_80F5B84(void) {
    u32 attackVars = R7;
    run_dash_attack_step(G(AIAttackVars, attackVars), G(BattleObject, R5), G(AIAttackVars, R7));
    R7 = attackVars; /* the original saves and restores r7 around the step */
    RETURN_TO_CALLER();
}

/* ── ai_attackDashToTarget ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackDashToTarget (080F5BA4): if the object can move and the AI's panel
 * callback picks a panel, reserve that panel and start the dash. Otherwise clear
 * the attack's success flag and leave the attack state. */

/* Fail path: mark the attack as not succeeded, then exit the attack state. */
static void end_failed_dash(BattleObject *obj, AIAttackVars *ai) {
    ai->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

void attack_dash_to_target(BattleObject *obj, AIAttackVars *ai) {
    if (!object_can_move(obj)) {
        end_failed_dash(obj, ai);
        return;
    }

    /* Panel flag filter for this object's alliance: required, then excluded. */
    const Rec_byte_80F5BF0 *filter = &byte_80F5BF0[obj->Alliance];
    u32 requiredFlags = filter->unk_00;
    u32 excludedFlags = filter->unk_04;

    AiPanelPosition panel = choose_ai_target_panel((uintptr_t)ai->TargetObjectPtr, ai->PanelChooseCallback,
                                                   requiredFlags, excludedFlags, obj, ai);
    if (panel.x == 0) {
        end_failed_dash(obj, ai);
        return;
    }

    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);

    /* Start the dash: no sliding while it plays. */
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    obj->CurAnim = CUR_ANIM_DESPAWN;
    ai->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    ai->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* Thin adapter: r5 = object, r7 = AI attack vars. */
Next ai_attackDashToTarget(void) {
    attack_dash_to_target(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepArrive ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackStepArrive(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* ai_attackStepArrive: 080F5C00-080F5C2C THUMB, bn6f asm31.s:142103
 *
 * Counts down the attack step timer. While the timer is still above zero
 * after decrementing, the step is still in progress and nothing else happens.
 * When it runs out, the attacker moves onto its future panel, updates its
 * collision panels, and starts the next step with a short pause timer and
 * the next-step attack step.
 */

AttackStepArriveResult attack_step_arrive_typed(BattleObject *obj, AIAttackVars *attackVars,
                                                CollisionPanelsResult *panels) {
    AttackStepArriveResult result;

    /* Count down the step timer. The signed result decides whether the step is still running. */
    s32 timerAfter = attackVars->StepTimer - 1;
    attackVars->StepTimer = timerAfter;

    if (timerAfter > 0) {
        /* Step still in progress. */
        result.value = timerAfter;
        result.waiting = true;
        return result;
    }

    /* Timer expired: the attacker moves onto its future panel. */
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 futurePanelX = obj->FuturePanelX;
    u8 futurePanelY = obj->FuturePanelY;
    obj->PanelX = futurePanelX;
    obj->PanelY = futurePanelY;

    remove_panel_reserve(futurePanelX, futurePanelY, (uintptr_t)obj);
    call_object_setCoordinatesFromPanels_ai_attackStepArrive(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);

    /* Start the next step: short pause timer, then the next-step attack step.
     * The attack step is written together with the attack element, which is cleared. */
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attackVars->StepInitialized = 0;

    result.value = AI_ATTACK_STEP_NEXT_STEP;
    result.waiting = false;
    return result;
}

/* ai_attackStepArrive(battle object, attack vars) */
Next ai_attackStepArrive(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 caller_r4 = R4, caller_r6 = R6;
    AttackStepArriveResult res = attack_step_arrive_typed(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R0 = res.value, R4 = caller_r4, R6 = caller_r6;
    SET_FLAGS_NZ(res.value);
    /* While waiting, the countdown sets carry and clears overflow; otherwise both stay as the calls left them. */
    cpu.c = res.waiting || (panels.step_size >= 2);
    cpu.v = !res.waiting && OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── ai_attackStepPauseThenAttack ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    /* ObjectFlags1 bits cleared when the pause ends (meaning not yet known). */
    PAUSE_END_CLEARED_FLAGS = 0x40
};

/* Count the step timer down by one frame and return the time left. */
static s32 tick_step_timer_ai_attackStepPauseThenAttack(AIAttackVars *attackVars) {
    s32 remaining = attackVars->StepTimer - 1;

    attackVars->StepTimer = remaining;
    return remaining;
}

/* Pause, then start moving and hold the attack for its duration before exiting the attack state. */
ExitAttackResult pause_then_attack_step(BattleObject *obj, AIAttackVars *attackVars, u32 data) {
    bool attacking = attackVars->StepInitialized != 0;
    s32 remaining = tick_step_timer_ai_attackStepPauseThenAttack(attackVars);
    ExitAttackResult result;

    if (remaining > 0) {
        result = (ExitAttackResult){data, 1};
        return result;
    }

    if (!attacking) {
        /* Pause is over: switch to the attack phase. */
        obj->CurAnim = 0;
        clear_object_flags(PAUSE_END_CLEARED_FLAGS, obj);
        SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
        attackVars->StepTimer = attackVars->AttackDuration;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;

        result = (ExitAttackResult){(uintptr_t)moving.collisionData, 0};
        return result;
    }

    /* Attack is over: leave the attack state. */
    result = exit_attack_state_object_exitAttackState(obj);
    return result;
}

Next ai_attackStepPauseThenAttack(void) {
    ExitAttackResult result = pause_then_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchIllusionStateStep_80F5C66 ── */
/* the handlers of off_80F5C78 (typed functions, called directly) */
void ai_moveOntoTargetPanelStep_body(BattleObject *battleObject, AIAttackVars *attackVars);
CommitPanelMoveResult commit_panel_move(BattleObject *object, AIAttackVars *attack, CollisionPanelsResult *panels);
void attack_step_timer_tick_ai_attackStepTimerExpire(BattleObject *object, AIAttackVars *attackVars);
u32 charge_attack_countdown(u32 previous_collision_address, BattleObject *obj, AIAttackVars *attack_vars);
SpawnEffectStepResult attack_spawn_effect_step(u32 soundParam, BattleObject *object, AIAttackVars *attackVars);
void attack_step_wait_then_exit(BattleObject *object, AIAttackVars *attack);
/* ai_dispatchIllusionStateStep_80F5C66: 080F5C66-080F5C90 THUMB, bn6f asm31.s:142165 Runs the illusion attack's current state
 * step, selected by the attack step byte of the AI attack vars. The handler table at A_off_80F5C78 is
 * indexed by that byte, unscaled, as the original does. The handler's result is returned, and its
 * second result is left as the handler leaves it. The attack vars pointer is preserved across the
 * call. */

/* Selectors of off_80F5C78 (a byte offset; the ROM words, in order: 0x080f5c91, 0x080f5cf1, 0x080f5d1d, 0x080f5d3f, 0x080f5d75, 0x080f5daf). */
enum {
    RUN_AI_MOVE_ONTO_TARGET_PANEL_STEP = 0,
    RUN_AI_ATTACK_ILLUSION_COMMIT_PANEL_MOVE_80F5CF0 = 4,
    RUN_AI_ATTACK_STEP_TIMER_EXPIRE = 8,
    RUN_AI_CHARGE_ATTACK_COUNTDOWN = 12,
    RUN_AI_ATTACK_SPAWN_EFFECT_STEP = 16,
    RUN_AI_ATTACK_STEP_DURATION_SEED_EXIT = 20,
};

static void run_attack_step_for_element(const AIAttackVars *attack_vars, BattleObject *battleObject,
                                        AIAttackVars *attackVars) {
    u32 hit_element = attack_vars->AttackStep;
    switch (hit_element) {
    case RUN_AI_MOVE_ONTO_TARGET_PANEL_STEP:
        ai_moveOntoTargetPanelStep_body(battleObject, attackVars);
        break;
    case RUN_AI_ATTACK_ILLUSION_COMMIT_PANEL_MOVE_80F5CF0: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        commit_panel_move(battleObject, attackVars, &panels);
        break;
    }
    case RUN_AI_ATTACK_STEP_TIMER_EXPIRE:
        attack_step_timer_tick_ai_attackStepTimerExpire(battleObject, attackVars);
        break;
    case RUN_AI_CHARGE_ATTACK_COUNTDOWN:
        charge_attack_countdown(0, battleObject, attackVars);
        break;
    case RUN_AI_ATTACK_SPAWN_EFFECT_STEP:
        attack_spawn_effect_step(0, battleObject, attackVars);
        break;
    case RUN_AI_ATTACK_STEP_DURATION_SEED_EXIT:
        attack_step_wait_then_exit(battleObject, attackVars);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf718b500) */
        break;
    }
}

Next ai_dispatchIllusionStateStep_80F5C66(void) {
    u32 attack_vars = R7, saved_r4 = R4;
    run_attack_step_for_element(G(AIAttackVars, attack_vars), G(BattleObject, R5), G(AIAttackVars, R7));
    R7 = attack_vars;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_moveOntoTargetPanelStep ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* AI attack step: tries to move the battle object onto the panel the AI's panel-choice callback
 * picks. On success it reserves that panel and starts the move animation. If the object cannot
 * move or no panel is picked, the attack is marked unsuccessful and the attack state is left. */
void ai_moveOntoTargetPanelStep_body(BattleObject *battleObject, AIAttackVars *attackVars) {
    if (object_can_move(battleObject)) {
        /* Each alliance has its own pair of panel-flag parameters for the callback. */
        const Rec_byte_80F5CE0 *panelParams = &byte_80F5CE0[battleObject->Alliance];
        AiPanelPosition panel =
            choose_ai_target_panel((uintptr_t)attackVars->TargetObjectPtr, attackVars->PanelChooseCallback,
                                   panelParams->unk_00, panelParams->unk_04, battleObject, attackVars);

        if (panel.x != 0) {
            /* Remember the chosen panel, reserve it and start moving. */
            battleObject->FuturePanelX = panel.x;
            battleObject->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)battleObject);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battleObject);
            battleObject->CurAnim = CUR_ANIM_DESPAWN;
            attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
            attackVars->AttackSucceeded = 1;
            attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
            return;
        }
    }

    attackVars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(battleObject);
}

Next ai_moveOntoTargetPanelStep(void) {
    ai_moveOntoTargetPanelStep_body(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_illusionCommitPanelMove_80F5CF0 ── */
enum {
    ILLUSION_ATTACK_STEP = 8, /* attack step the attack gets once it stands on the new panel */
};

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_aiAttack_illusionCommitPanelMove_80F5CF0(u32 gridX, u32 gridY,
                                                                                           u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttack_illusionCommitPanelMove_80F5CF0(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

/* Count down the attack's step timer. When it runs out, commit the illusion
 * to its future panel, refresh the collision panels, and restart the timer. */
CommitPanelMoveResult commit_panel_move(BattleObject *object, AIAttackVars *attack, CollisionPanelsResult *panels) {
    s32 timeLeft = attack->StepTimer - 1;

    attack->StepTimer = timeLeft;
    if (timeLeft > 0) {
        return (CommitPanelMoveResult){timeLeft, true};
    }

    /* Timer expired: move onto the future panel. */
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 futureX = object->FuturePanelX;
    u8 futureY = object->FuturePanelY;
    object->PanelX = futureX;
    object->PanelY = futureY;

    call_object_removePanelReserve_aiAttack_illusionCommitPanelMove_80F5CF0(futureX, futureY, (uintptr_t)object);
    call_object_setCoordinatesFromPanels_aiAttack_illusionCommitPanelMove_80F5CF0(object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);

    /* Restart the timer and set the attack step. The original stores 16 bits at
     * AttackStep, so the StepInitialized byte after it is cleared as well. */
    attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack->AttackStep = ILLUSION_ATTACK_STEP;
    attack->StepInitialized = 0;

    return (CommitPanelMoveResult){ILLUSION_ATTACK_STEP, false};
}

/* aiAttack_illusionCommitPanelMove_80F5CF0: battle object and attack vars in, result and flags out */
Next aiAttack_illusionCommitPanelMove_80F5CF0(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 caller_r4 = R4; /* the collision update changes it; this function keeps it */
    CommitPanelMoveResult res = commit_panel_move(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R0 = res.value, R4 = caller_r4;
    SET_FLAGS_NZ(res.value);
    /* While counting down C is set and V clear; after the move both stay as the callees left them. */
    cpu.c = (panels.step_size >= 2) | res.countingDown;
    cpu.v = OVERFLOW_FLAG() & !res.countingDown;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTimerExpire ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Values used by the attack step timer. */
enum {
    ATTACK_OBJECT_FLAG_ai_attackStepTimerExpire = 0x40, /* object flag of the attack, cleared on expiry */
};

/* Count the current attack step's timer down by one frame. When it runs out, reset the object's
 * animation, swap its object flags (clear the attack flag, mark it as currently moving) and write the
 * intro step to the attack's attack step. */
void attack_step_timer_tick_ai_attackStepTimerExpire(BattleObject *object, AIAttackVars *attackVars) {
    u32 timer = attackVars->StepTimer;
    u32 remaining = timer - 1;

    attackVars->StepTimer = remaining;

    if ((s32)remaining > 0) {
        /* Still running: flags are those of `timer - 1`. */
        return;
    }

    object->CurAnim = 0;
    clear_object_flags(ATTACK_OBJECT_FLAG_ai_attackStepTimerExpire, object);
    object_set_flag1(1 << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* The intro step as a halfword: low byte to AttackStep, high byte to StepInitialized. */
    attackVars->AttackStep = AI_ATTACK_STEP_INTRO & 0xFF;
    attackVars->StepInitialized = (AI_ATTACK_STEP_INTRO >> 8) & 0xFF;
}

Next ai_attackStepTimerExpire(void) {
    attack_step_timer_tick_ai_attackStepTimerExpire(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chargeAttackCountdown ── */
/* ai_chargeAttackCountdown (080F5D3E-080F5D74, bn6f)
 *
 * AI charge attack: the first call starts the charge and loads a countdown scaled
 * by difficulty; later calls count it down.
 */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    CHARGE_WAIT_COUNTER_TIME = 0x28,  /* counter time set for the charge wait */
    CHARGE_EXPIRED_ATTACK_STEP = 0x10 /* attack step set once the countdown runs out */
};

u32 charge_attack_countdown(u32 previous_collision_address, BattleObject *obj, AIAttackVars *attack_vars) {
    u32 result;

    if (attack_vars->StepInitialized == 0) {
        /* Start the charge: set the charge element and animation,
         * set the counter time, then load the first step timer. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_DASH;
        set_counter_time(CHARGE_WAIT_COUNTER_TIME, obj, previous_collision_address);

        u8 step_timer = dword_80F5D70[attack_vars->AttackVariant];
        attack_vars->StepTimer = step_timer;

        result = step_timer;
    } else {
        /* Count the step timer down until it runs out. */
        u16 timer = attack_vars->StepTimer;
        u16 next_timer = timer - 1;
        attack_vars->StepTimer = next_timer;

        if (timer > 1) {
            result = next_timer;
        } else {
            /* Set the attack step and clear the step-initialized flag after it. */
            attack_vars->AttackStep = CHARGE_EXPIRED_ATTACK_STEP;
            attack_vars->StepInitialized = 0;
            result = CHARGE_EXPIRED_ATTACK_STEP;
        }

        /* Negative, zero and overflow are clear; carry is set unless the timer was already 0. */
    }

    return result;
}

Next ai_chargeAttackCountdown(void) {
    u32 res = charge_attack_countdown(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnEffectStep ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void spawn_front_collision_region_sub_80F622A(BattleObject *object, AIAttackVars *attack);
BattleObject *spawn_effect_in_front_of_self(BattleObject *object);

enum {
    /* Phase of this attack step, kept in the attack element byte. */
    SPAWN_STEP_INIT = 0,

    SPAWN_STEP_ANIM = 0x14,     /* wind-up animation */
    SPAWN_STEP_SOUND = 0xC7,    /* wind-up sound effect */
    SPAWN_STEP_DURATION = 0xA,  /* frames */
    SPAWN_STEP_EFFECT_TIME = 5, /* timer value at which the effect appears */
    SPAWN_STEP_EXPIRED = 0x14   /* written to the attack step when the timer runs out */
};

/* First frame: start the animation, sound and timer. After that, count the timer
 * down, spawn the collision region and effect in front of the object partway
 * through, and mark the attack vars once the timer has run out.
 * No caller reads the returned value. */
SpawnEffectStepResult attack_spawn_effect_step(u32 soundParam, BattleObject *object, AIAttackVars *attackVars) {
    const SpawnEffectStepResult no_result = {0};
    s32 timer;

    if (attackVars->StepInitialized == SPAWN_STEP_INIT) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = SPAWN_STEP_ANIM;
        play_sound_effect(SPAWN_STEP_SOUND, soundParam);
        attackVars->StepTimer = SPAWN_STEP_DURATION;
        return no_result;
    }

    timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    if (timer == SPAWN_STEP_EFFECT_TIME) {
        spawn_front_collision_region_sub_80F622A(object, attackVars);
        spawn_effect_in_front_of_self(object);
    } else if (timer <= 0) {
        /* The original stores the attack step as 16 bits, which also clears the step-initialized flag. */
        attackVars->AttackStep = SPAWN_STEP_EXPIRED;
        attackVars->StepInitialized = SPAWN_STEP_INIT;
    }

    return no_result;
}

Next ai_attackSpawnEffectStep(void) {
    u32 saved_r4 = R4;
    u32 object_addr = R5;
    attack_spawn_effect_step(R2, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepDurationSeedExit ── */
/* Last step of an attack: the object keeps its animation and waits for the duration of the attack. Then it leaves the attack state, idle. */
void attack_step_wait_then_exit(BattleObject *object, AIAttackVars *attack) {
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

/* ai_attackStepDurationSeedExit(r5 = battle object, r7 = attack vars) */
Next ai_attackStepDurationSeedExit(void) {
    attack_step_wait_then_exit(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchElementStep_80F5DD2 ── */
/* the handlers of off_80F5DE4 (typed functions, called directly) */
void choose_and_reserve_move_panel_aiAttack_chooseAndReserveMovePanel_80F5E18(BattleObject *battleObject,
                                                                              AIAttackVars *attackVars);
StepTimerResult_sub_80F5E70 step_attack_timer_aiAttack_waitThenMoveToFuturePanel_80F5E70(BattleObject *object,
                                                                                         AIAttackVars *attack_vars,
                                                                                         CollisionPanelsResult *panels);
void tick_attack_recovery_sub_80F5E9C(BattleObject *object, AIAttackVars *attackVars);
WoodStepResult wood_element_step(AIAttackVars *vars, bool carry, bool overflow);
void update_ai_attack_state(u32 sound_param, u32 spawn_arg, BattleObject *object, AIAttackVars *attack_vars);
void update_windup_then_move(BattleObject *object, AIAttackVars *attack_vars);
CommitResult commit_move_to_target_panel(BattleObject *object, AIAttackVars *ai, CollisionPanelsResult *panels);
StepTimerTick tick_attack_step_timer_sub_80F5FC0(BattleObject *object, AIAttackVars *attackVars);
ElementTimerResult update_attack_element_timer(AIAttackVars *attackVars, bool carry, bool overflow);
AttackLineExit panel_line_attack_step(BattleObject *actor, AIAttackVars *attack, u32 second, u32 effect_arg, u32 fourth,
                                      u32 entry_scratch_a, u32 entry_scratch_b);
WindupResult update_attack_windup(BattleObject *object, AIAttackVars *attackVars, bool carry, bool overflow);
MoveIntoPanelResult move_into_panel_step(BattleObject *object, AIAttackVars *vars, u32 collision_data,
                                         u32 collision_flags, CollisionPanelsResult *panels);
void attack_null_update(BattleObject *object, AIAttackVars *attack);
/* Selectors of off_80F5DE4 (a byte offset; the ROM words, in order: 0x080f5e19, 0x080f5e71, 0x080f5e9d, 0x080f5ebf, 0x080f5edf, 0x080f5f27, 0x080f5f99, 0x080f5fc1, 0x080f5fd5, 0x080f5ff5, 0x080f602f, 0x080f6053, 0x080f60a1). */
enum {
    RUN_AI_ATTACK_CHOOSE_AND_RESERVE_MOVE_PANEL_80F5E18 = 0,
    RUN_AI_ATTACK_WAIT_THEN_MOVE_TO_FUTURE_PANEL_80F5E70 = 4,
    RUN_AI_ATTACK_END_STEP_AND_SET_MOVING_AFTER_TIMER_80F5E9C = 8,
    RUN_AI_ATTACK_WOOD_ELEMENT_STEP = 12,
    RUN_AI_ATTACK_START_THEN_SET_NEXT_STEP_80F5EDE = 16,
    RUN_AI_ATTACK_WAIT_THEN_PICK_AND_RESERVE_PANEL_80F5F26 = 20,
    RUN_AI_ATTACK_COMMIT_MOVE_TO_TARGET_PANEL_80F5F98 = 24,
    RUN_AI_ATTACK_TICK_STEP_TIMER_AND_EXPIRE_80F5FC0 = 28,
    RUN_AI_ATTACK_COUNTDOWN_THEN_SET_ATTACK_STEP_80F5FD4 = 32,
    RUN_AI_PANEL_LINE_ATTACK_STEP = 36,
    RUN_AI_ATTACK_TICK_WINDUP_TIMER_80F602E = 40,
    RUN_AI_ATTACK_STEP_MOVE_INTO_PANEL = 44,
    RUN_AI_ATTACK_NULL_TICK = 48,
};

/* Run the current step of an AI attack. The byte in the AttackStep field is
 * used as a byte offset (0, 4, 8, ...) into the table of step handlers. */
static void run_attack_step_sub_80F5DD2(AIAttackVars *attack_vars, BattleObject *battleObject, AIAttackVars *attackVars,
                                        u32 spawn_arg) {
    u32 step_offset = attack_vars->AttackStep;

    switch (step_offset) {
    case RUN_AI_ATTACK_CHOOSE_AND_RESERVE_MOVE_PANEL_80F5E18:
        choose_and_reserve_move_panel_aiAttack_chooseAndReserveMovePanel_80F5E18(battleObject, attackVars);
        break;
    case RUN_AI_ATTACK_WAIT_THEN_MOVE_TO_FUTURE_PANEL_80F5E70: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        step_attack_timer_aiAttack_waitThenMoveToFuturePanel_80F5E70(battleObject, attackVars, &panels);
        break;
    }
    case RUN_AI_ATTACK_END_STEP_AND_SET_MOVING_AFTER_TIMER_80F5E9C:
        tick_attack_recovery_sub_80F5E9C(battleObject, attackVars);
        break;
    case RUN_AI_ATTACK_WOOD_ELEMENT_STEP:
        wood_element_step(attackVars, false, false);
        break;
    case RUN_AI_ATTACK_START_THEN_SET_NEXT_STEP_80F5EDE:
        update_ai_attack_state(0, spawn_arg, battleObject, attackVars);
        break;
    case RUN_AI_ATTACK_WAIT_THEN_PICK_AND_RESERVE_PANEL_80F5F26:
        update_windup_then_move(battleObject, attackVars);
        break;
    case RUN_AI_ATTACK_COMMIT_MOVE_TO_TARGET_PANEL_80F5F98: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        commit_move_to_target_panel(battleObject, attackVars, &panels);
        break;
    }
    case RUN_AI_ATTACK_TICK_STEP_TIMER_AND_EXPIRE_80F5FC0:
        tick_attack_step_timer_sub_80F5FC0(battleObject, attackVars);
        break;
    case RUN_AI_ATTACK_COUNTDOWN_THEN_SET_ATTACK_STEP_80F5FD4:
        update_attack_element_timer(attackVars, false, false);
        break;
    case RUN_AI_PANEL_LINE_ATTACK_STEP:
        panel_line_attack_step(battleObject, attackVars, 0, 0, spawn_arg, 0, 0);
        break;
    case RUN_AI_ATTACK_TICK_WINDUP_TIMER_80F602E:
        update_attack_windup(battleObject, attackVars, false, false);
        break;
    case RUN_AI_ATTACK_STEP_MOVE_INTO_PANEL: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        move_into_panel_step(battleObject, attackVars, 0, 0, &panels);
        break;
    }
    case RUN_AI_ATTACK_NULL_TICK:
        attack_null_update(battleObject, attackVars);
        break;
    default: /* out of domain: byte offset 52 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf718b500) */
        break;
    }
}

/* aiAttack_dispatchElementStep_80F5DD2(r7 = AI attack vars). Registers and flags are left as the step
 * handler leaves them, except r7, which is preserved. */
Next aiAttack_dispatchElementStep_80F5DD2(void) {
    u32 attack_vars = R7;
    run_attack_step_sub_80F5DD2(G(AIAttackVars, attack_vars), G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_chooseAndReserveMovePanel_80F5E18 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Clears the attack's success mark and leaves the attack state. */
static void abandon_move_attack(BattleObject *battleObject, AIAttackVars *attackVars) {
    attackVars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(battleObject);
}

/* One step of the attack AI: choose a panel to move to, reserve it and start
 * the move, or leave the attack state when the object cannot move or no panel
 * is chosen. */
void choose_and_reserve_move_panel_aiAttack_chooseAndReserveMovePanel_80F5E18(BattleObject *battleObject,
                                                                              AIAttackVars *attackVars) {
    if (!object_can_move(battleObject)) {
        abandon_move_attack(battleObject, attackVars);
        return;
    }

    /* Each alliance has its own pair of panel flag words for the chooser. */
    const Rec_byte_80F5E60 *panelFilter = &byte_80F5E60[battleObject->Alliance];
    AiPanelPosition panel = choose_ai_target_panel(0, attackVars->PanelChooseCallback, panelFilter->unk_00,
                                                   panelFilter->unk_04, battleObject, attackVars);

    /* A panel X of 0 means no panel was chosen. */
    if (panel.x == 0) {
        abandon_move_attack(battleObject, attackVars);
        return;
    }

    battleObject->FuturePanelX = panel.x;
    battleObject->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)battleObject);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battleObject);

    battleObject->CurAnim = CUR_ANIM_DESPAWN;
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

Next aiAttack_chooseAndReserveMovePanel_80F5E18(void) {
    choose_and_reserve_move_panel_aiAttack_chooseAndReserveMovePanel_80F5E18(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitThenMoveToFuturePanel_80F5E70 ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* AI attack step: counts down the step timer. When the timer runs out, moves
 * the object onto its future panel, releases that panel's reservation, updates
 * its coordinates and collision, and re-arms the timer for the next step. */
StepTimerResult_sub_80F5E70 step_attack_timer_aiAttack_waitThenMoveToFuturePanel_80F5E70(
    BattleObject *object, AIAttackVars *attack_vars, CollisionPanelsResult *panels) {
    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;

    if (remaining > 0) {
        return (StepTimerResult_sub_80F5E70){remaining, true};
    }

    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 future_x = object->FuturePanelX;
    u8 future_y = object->FuturePanelY;
    object->PanelX = future_x;
    object->PanelY = future_y;

    remove_panel_reserve(future_x, future_y, (uintptr_t)object);
    set_coordinates_from_panels(object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack_vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attack_vars->StepInitialized = 0;
    return (StepTimerResult_sub_80F5E70){AI_ATTACK_STEP_NEXT_STEP, false};
}

Next aiAttack_waitThenMoveToFuturePanel_80F5E70(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 caller_r4 = R4, caller_r6 = R6, return_addr = LR;
    StepTimerResult_sub_80F5E70 res =
        step_attack_timer_aiAttack_waitThenMoveToFuturePanel_80F5E70(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R0 = res.value, R4 = caller_r4, R6 = caller_r6, LR = return_addr;
    SET_FLAGS_NZ(res.value);
    /* While waiting, C and V are those of timer - 1 (no borrow, no overflow);
     * otherwise they stay as the collision update left them. */
    cpu.c = res.timer_running || (panels.step_size >= 2);
    cpu.v = !res.timer_running && OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── aiAttack_endStepAndSetMovingAfterTimer_80F5E9C ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* AttackStep value written when the recovery ends. Named locally because the shared
 * AI_ATTACK_STEP_* names describe attack phases, not the value this recovery step leaves behind. */
enum { AI_ATTACK_RECOVERY_END_ATTACK_STEP = 0xC };

/* Count down the attack's step timer. While still waiting, the collision data address and object flags
 * are handed back unchanged. */
void tick_attack_recovery_sub_80F5E9C(BattleObject *object, AIAttackVars *attackVars) {
    u32 oldTimer = attackVars->StepTimer;
    s32 remainingTime = oldTimer - 1;
    u32 hitElement = AI_ATTACK_RECOVERY_END_ATTACK_STEP;

    attackVars->StepTimer = remainingTime;
    if (remainingTime > 0) {
        /* Still waiting: flags are those of the decrement. */
        return;
    }

    object->CurAnim = 0;
    clear_object_flags(1u << 6, object); /* ObjectFlags1 bit 6 */
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    attackVars->AttackStep = hitElement;
    attackVars->StepInitialized = 0; /* high byte of the original 16-bit store */
}

Next aiAttack_endStepAndSetMovingAfterTimer_80F5E9C(void) {
    tick_attack_recovery_sub_80F5E9C(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_woodElementStep ── */

/* Left-hand operands of a compare that overflows, with and without carry. */
#define OVERFLOW_LHS_CARRY    0x80000000u
#define OVERFLOW_LHS_NO_CARRY 0x7FFFFFFFu

/* Right-hand operand of a compare that overflows without carry (minus one). */
#define OVERFLOW_RHS_NO_CARRY 0xFFFFFFFFu

/* Attack step written once the wood step's timer has run out. */
#define WOOD_STEP_ATTACK_STEP 0x10

void operands_for_carry_overflow(bool carry, bool overflow, WoodStepResult *result) {
    if (overflow) {
        result->cmp_lhs = carry ? OVERFLOW_LHS_CARRY : OVERFLOW_LHS_NO_CARRY;
        result->cmp_rhs = carry ? 1u : OVERFLOW_RHS_NO_CARRY;
    } else {
        result->cmp_lhs = 0;
        result->cmp_rhs = carry ? 0u : 1u;
    }
}

/* Wood element step of an AI attack: the first call picks attack element 4 and
 * starts a 30-frame timer. Later calls count the timer down, and once it expires
 * set the attack step to 0x10. */
WoodStepResult wood_element_step(AIAttackVars *vars, bool carry, bool overflow) {
    WoodStepResult result;

    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        result.value = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        /* nothing here changes carry or overflow */
        operands_for_carry_overflow(carry, overflow, &result);
        return result;
    }

    u32 timer = vars->StepTimer;
    u32 remaining = timer - 1;
    vars->StepTimer = remaining;

    /* carry and overflow come from the countdown subtraction */
    result.cmp_lhs = timer;
    result.cmp_rhs = 1;
    result.value = remaining;

    if (timer <= 1) {
        result.value = WOOD_STEP_ATTACK_STEP;
        /* halfword store: sets the attack step and clears the step-initialized flag after it */
        *(u16 *)&vars->AttackStep = result.value;
    }
    return result;
}

Next aiAttack_woodElementStep(void) {
    WoodStepResult result = wood_element_step(G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── aiAttack_startThenSetNextStep_80F5EDE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80F5EDE(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

SpawnAttackResult_sub_80D16D6 start_attack_from_side_panel(u32 spawn_arg, BattleObject *object,
                                                           AIAttackVars *attack_vars);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    ATTACK_START_SOUND_aiAttack_startThenSetNextStep_80F5EDE = 0x10E,
    LONG_OFFSET_ATTACK_STEP = 2, /* attack step that takes the longer offset */
    NORMAL_NEXT_STEP_OFFSET = 0x14,
    LONG_NEXT_STEP_OFFSET = 0x20
};

/* AI attack step: starts the attack on first entry, leaves the attack state if
 * there are no attack params, waits while they are not ready, and otherwise
 * takes the step indices from them and sets the next step offset. */
void update_ai_attack_state(u32 sound_param, u32 spawn_arg, BattleObject *object, AIAttackVars *attack_vars) {
    BattleObject **param_slot;
    BattleObject *params;
    u8 sub_step;
    u8 attack_step_aiAttack_startThenSetNextStep_80F5EDE;

    /* Attack not started yet: start it, play the sound, attack from the side panel. */
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_STEP_BACK;
        call_PlaySoundEffect_sub_80F5EDE(ATTACK_START_SOUND_aiAttack_startThenSetNextStep_80F5EDE, sound_param);
        start_attack_from_side_panel(spawn_arg, object, attack_vars);
    }

    param_slot = attack_vars->AiAttackParamObjects;
    params = *param_slot;

    /* No attack params: leave the attack state. */
    if (params == NULL) {
        exit_attack_state_object_exitAttackState(object);
        return;
    }

    /* Params not ready yet: nothing to update. */
    if (params->Param2 == 0) {
        return;
    }

    /* Copy the sub-step and attack-step indices from the params. */
    sub_step = params->PanelX;
    attack_step_aiAttack_startThenSetNextStep_80F5EDE = params->PanelY;
    attack_vars->SubStepIndex = sub_step;
    attack_vars->AttackStepIndex = attack_step_aiAttack_startThenSetNextStep_80F5EDE;

    if (attack_step_aiAttack_startThenSetNextStep_80F5EDE == LONG_OFFSET_ATTACK_STEP) {
        attack_vars->StepAndInitFlag = LONG_NEXT_STEP_OFFSET;
    } else {
        attack_vars->StepAndInitFlag = NORMAL_NEXT_STEP_OFFSET;
    }
}

Next aiAttack_startThenSetNextStep_80F5EDE(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    update_ai_attack_state(R2, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitThenPickAndReservePanel_80F5F26 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Attack state: wait out the start-up delay, then pick a target panel, reserve it and the
 * current panel, and start moving. Exits the attack if the object can't move or there is no
 * target. */
void update_windup_then_move(BattleObject *object, AIAttackVars *attack_vars) {
    s32 timer;

    /* First frame: StepInitialized doubles as the "delay started" marker. */
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        return;
    }

    timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    if (object_can_move(object)) {
        AiPanelPosition target = choose_ai_target_panel(attack_vars->SubStepIndex, attack_vars->ScratchVarWord,
                                                        dword_80F5F90, dword_80F5F94, object, attack_vars);
        if (target.x != 0) {
            u32 panel_x, panel_y;

            attack_vars->TargetPanelX = target.x;
            attack_vars->TargetPanelY = target.y;
            reserve_panel(target.x, target.y, (ObjectHeader *)object);

            /* Also hold the panel being left. */
            panel_x = object->PanelX;
            panel_y = object->PanelY;
            object->FuturePanelX = panel_x;
            object->FuturePanelY = panel_y;
            reserve_panel(panel_x, panel_y, (ObjectHeader *)object);

            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object->CurAnim = CUR_ANIM_DESPAWN;
            attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
            attack_vars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
            return;
        }
    }

    /* Can't move or nowhere to go: give up on the attack. */
    attack_vars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

/* aiAttack_waitThenPickAndReservePanel_80F5F26(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_waitThenPickAndReservePanel_80F5F26(void) {
    update_windup_then_move(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_commitMoveToTargetPanel_80F5F98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttack_commitMoveToTargetPanel_80F5F98(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* What the typed part hands to the adapter. */

enum {
    COMMIT_ANIM = 3,          /* animation set when the move is committed */
    COMMIT_STEP_TIMER = 3,    /* step timer restarted after the move */
    COMMIT_ATTACK_STEP = 0x1C /* attack step started after the move */
};

/* Counts down the step timer. When it runs out, moves the object onto the target
 * panel and starts the attack step. */
CommitResult commit_move_to_target_panel(BattleObject *object, AIAttackVars *ai, CollisionPanelsResult *panels) {
    s32 remaining = ai->StepTimer - 1;
    ai->StepTimer = remaining;

    if (remaining > 0) {
        return (CommitResult){.value = remaining, .waiting = true};
    }

    /* Time is up: commit the move to the target panel. */
    object->CurAnim = COMMIT_ANIM;

    u8 target_x = ai->TargetPanelX;
    u8 target_y = ai->TargetPanelY;
    object->PanelX = target_x;
    object->PanelY = target_y;

    call_object_setCoordinatesFromPanels_aiAttack_commitMoveToTargetPanel_80F5F98(object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);

    ai->StepTimer = COMMIT_STEP_TIMER;
    /* The attack step is a 16-bit store: its high byte is the StepInitialized byte, which is 0. */
    ai->AttackStep = COMMIT_ATTACK_STEP;
    ai->StepInitialized = 0;

    return (CommitResult){.value = COMMIT_ATTACK_STEP, .waiting = false};
}

/* aiAttack_commitMoveToTargetPanel_80F5F98(r5 = object, r7 = AI vars) -> r0; sets nz c v */
Next aiAttack_commitMoveToTargetPanel_80F5F98(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 saved_r4 = R4, saved_r6 = R6, return_addr = LR;
    CommitResult res = commit_move_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R4 = saved_r4, R6 = saved_r6, LR = return_addr, R0 = res.value;
    /* Waiting: timer - 1 leaves C set and V clear. Otherwise both stay as the callees left them. */
    cpu.c = res.waiting || (panels.step_size >= 2);
    cpu.v = !res.waiting && OVERFLOW_FLAG();
    SET_FLAGS_NZ(res.value);
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickStepTimerAndExpire_80F5FC0 ── */
/* Animation the object switches to once the step timer runs out, and the value
 * stored in the attack's AttackStep field at the same moment. */
enum { EXPIRED_ANIM = 0, EXPIRED_ATTACK_STEP = 0x24 };

/* Count down the attack's step timer. When it runs out, reset the object's
 * animation and set the attack's AttackStep field. */
StepTimerTick tick_attack_step_timer_sub_80F5FC0(BattleObject *object, AIAttackVars *attackVars) {
    StepTimerTick tick;

    tick.previousTimer = attackVars->StepTimer;
    tick.value = tick.previousTimer - 1;
    attackVars->StepTimer = tick.value;

    if ((s32)tick.value <= 0) {
        object->CurAnim = EXPIRED_ANIM;
        tick.value = EXPIRED_ATTACK_STEP;
        /* The original stores this as one 16-bit write. The header types the
         * field at 0x00 as a byte, so write the low byte to AttackStep and the
         * high byte (0 for this value) to the next byte, StepInitialized. */
        attackVars->AttackStep = tick.value;
        attackVars->StepInitialized = tick.value >> 8;
    }
    return tick;
}

Next aiAttack_tickStepTimerAndExpire_80F5FC0(void) {
    StepTimerTick tick = tick_attack_step_timer_sub_80F5FC0(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_countdownThenSetHitElement_80F5FD4 ── */
enum {
    ELEMENT_DURATION = 0x14, /* frames counted down before the attack step is set */
    ATTACK_STEP_ON_EXPIRY = 0x24
};

#define S32_LOWEST_BITS                                          0x80000000u
#define S32_HIGHEST_BITS                                         0x7FFFFFFFu
#define ALL_BITS_SET_aiAttack_countdownThenSetHitElement_80F5FD4 0xFFFFFFFFu

static void keep_carry_overflow_sub_80F5FD4(ElementTimerResult *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmpLhs = carry ? S32_LOWEST_BITS : S32_HIGHEST_BITS;
        result->cmpRhs = carry ? 1u : ALL_BITS_SET_aiAttack_countdownThenSetHitElement_80F5FD4;
    } else {
        result->cmpLhs = 0;
        result->cmpRhs = carry ? 0u : 1u;
    }
}

/* First frame: set the attack element and start its timer.
 * Later frames: count the timer down, and once it runs out set the attack step. */
ElementTimerResult update_attack_element_timer(AIAttackVars *attackVars, bool carry, bool overflow) {
    ElementTimerResult result;

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = ELEMENT_DURATION;
        result.value = ELEMENT_DURATION;
        keep_carry_overflow_sub_80F5FD4(&result, carry, overflow);
        return result;
    }

    u32 timer = attackVars->StepTimer;
    s32 remaining = timer - 1;
    attackVars->StepTimer = remaining;

    result.cmpLhs = timer;
    result.cmpRhs = 1;
    result.value = remaining;

    if (remaining <= 0) {
        attackVars->StepAndInitFlag = ATTACK_STEP_ON_EXPIRY;
        result.value = ATTACK_STEP_ON_EXPIRY;
    }
    return result;
}

Next aiAttack_countdownThenSetHitElement_80F5FD4(void) {
    ElementTimerResult result = update_attack_element_timer(G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── ai_panelLineAttackStep ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
AttackLineExit attack_spawn_panel_line(BattleObject *battle_object, AIAttackVars *attack_vars, u32 entry_scratch_a,
                                       u32 entry_scratch_b);

/* Sound effect cue that starts the panel line attack. */
#define SOUND_PANEL_LINE_ATTACK 0xBA
/* Attack step index whose row takes the second attack step (the original compares against it). */
#define PANEL_LINE_ROW_STEP 2
/* Attack steps queued when the step timer expires. */
#define ATTACK_STEP_PANEL_LINE_ROW_STEP   0x30
#define ATTACK_STEP_PANEL_LINE_OTHER_STEP 0x28

/* One frame of the panel line attack step. The first call starts the attack; later calls count the
 * step timer down and queue the attack step when it expires. The values not produced by this step
 * are handed back unchanged in the result. */
AttackLineExit panel_line_attack_step(BattleObject *actor, AIAttackVars *attack, u32 second, u32 effect_arg, u32 fourth,
                                      u32 entry_scratch_a, u32 entry_scratch_b) {
    if (attack->StepInitialized == 0) {
        /* Start the attack: switch to the panel-line element, play the cue, spawn the line. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        actor->CurAnim = CUR_ANIM_PANEL_MOVE;
        attack->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
        play_sound_effect(SOUND_PANEL_LINE_ATTACK, effect_arg);
        /* The spawn's results and flags are the ones this step leaves behind. */
        return attack_spawn_panel_line(actor, attack, entry_scratch_a, entry_scratch_b);
    }

    AttackLineExit step = {
        .second = second,
        .third = effect_arg,
        .fourth = fourth,
        .entry_scratch_a = entry_scratch_a,
        .entry_scratch_b = entry_scratch_b,
    };

    /* Count the step timer down. While it is still above zero, the step waits. */
    u32 step_timer = attack->StepTimer;
    u32 remaining = step_timer - 1;
    attack->StepTimer = remaining;
    if ((s32)remaining > 0) {
        step.first = remaining;
        /* Flags of the countdown subtraction. */
        step.carry_lhs = step_timer;
        step.carry_rhs = -1;
        step.sign_zero_source = remaining;
        return step;
    }

    /* Timer expired: pick the attack step for this step. */
    u8 step_index = attack->AttackStepIndex;
    u32 hit_element;
    if (step_index == PANEL_LINE_ROW_STEP) {
        hit_element = ATTACK_STEP_PANEL_LINE_ROW_STEP;
    } else {
        hit_element = ATTACK_STEP_PANEL_LINE_OTHER_STEP;
    }
    /* The original stores AttackStep as 16 bits, which also zeroes the byte after it (StepInitialized). */
    attack->AttackStep = hit_element;
    attack->StepInitialized = 0;

    step.first = hit_element;
    /* C and V come from the step index compare, N and Z from the chosen attack step. */
    step.carry_lhs = step_index;
    step.carry_rhs = -PANEL_LINE_ROW_STEP;
    step.sign_zero_source = hit_element;
    return step;
}

/* ai_panelLineAttackStep (080F5FF4): thin adapter over the typed step. */
Next ai_panelLineAttackStep(void) {
    u32 saved_scratch_a = R4, saved_scratch_b = R6;
    AttackLineExit step =
        panel_line_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2, R3, saved_scratch_a, saved_scratch_b);
    R0 = step.first, R1 = step.second, R2 = step.third, R3 = step.fourth;
    R4 = saved_scratch_a, R6 = saved_scratch_b;
    SET_FLAGS_ADD(step.carry_lhs, step.carry_rhs);
    SET_FLAGS_NZ(step.sign_zero_source);
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickWindupTimer_80F602E ── */
/* Value written to the attack's first halfword (AttackStep slot) once the wind-up ends. */
#define WINDUP_DONE_VALUE 0x2C

/* Bit patterns of a signed 32-bit number's sign bit and largest positive value. */
#define S32_SIGN_BIT_U32 0x80000000u
#define S32_MAX_U32      0x7FFFFFFFu
/* All bits set: the unsigned bit pattern of -1. */
#define U32_ALL_ONES 0xFFFFFFFFu

enum {
    WINDUP_ANIM = 4, /* user's animation during the wind-up */
    WINDUP_FRAMES = 3,
};

static WindupResult keep_carry_overflow_sub_80F602E(u32 value, bool carry, bool overflow) {
    WindupResult result;

    result.value = value;
    if (overflow) {
        result.cmpLhs = carry ? S32_SIGN_BIT_U32 : S32_MAX_U32;
        result.cmpRhs = carry ? 1u : U32_ALL_ONES;
    } else {
        result.cmpLhs = 0;
        result.cmpRhs = carry ? 0u : 1u;
    }
    return result;
}

/* Attack wind-up step: on the first frame, start the animation and a short timer. Afterwards count the
 * timer down and, when it runs out, write WINDUP_DONE_VALUE. */
WindupResult update_attack_windup(BattleObject *object, AIAttackVars *attackVars, bool carry, bool overflow) {
    WindupResult result;
    u32 oldTimer;
    s32 timer;

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = WINDUP_ANIM;
        attackVars->StepTimer = WINDUP_FRAMES;
        return keep_carry_overflow_sub_80F602E(WINDUP_FRAMES, carry, overflow);
    }

    oldTimer = attackVars->StepTimer;
    timer = (s32)oldTimer - 1;
    attackVars->StepTimer = timer;

    result.value = timer;
    result.cmpLhs = oldTimer;
    result.cmpRhs = 1;

    if (timer <= 0) {
        /* The original stores the done value as one halfword over AttackStep and
         * StepInitialized, which clears the StepInitialized byte. Write both bytes in the same order. */
        attackVars->AttackStep = WINDUP_DONE_VALUE;
        attackVars->StepInitialized = 0;
        result.value = WINDUP_DONE_VALUE;
    }
    return result;
}

Next aiAttack_tickWindupTimer_80F602E(void) {
    WindupResult result = update_attack_windup(G(BattleObject, R5), G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── ai_attackStepMoveIntoPanel ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    /* frames the step waits after moving the object onto its new panel */
    MOVE_INTO_PANEL_FRAMES = 3,
    /* object flag bit cleared when the object arrives on the panel */
    MOVE_INTO_PANEL_CLEARED_FLAG = 0x40,
    /* attack step value stored once the wait is over */
    ATTACK_STEP_CHARGED = 0x30
};

/* Attack step: on the first frame, move the object from its current panel to its
 * future panel. Afterwards, count down the step timer and, once it runs out,
 * mark the attack's attack step as charged. */
MoveIntoPanelResult move_into_panel_step(BattleObject *object, AIAttackVars *vars, u32 collision_data,
                                         u32 collision_flags, CollisionPanelsResult *panels) {
    MoveIntoPanelResult result;
    result.collision_data = collision_data;
    result.collision_flags = collision_flags;

    /* the StepInitialized byte is zero until the move has been made */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;

        /* release the reservation on the panel being left */
        remove_panel_reserve(object->PanelX, object->PanelY, (uintptr_t)object);

        /* the future panel becomes the current one, and its reservation is released too */
        u32 panel_x = object->FuturePanelX;
        u32 panel_y = object->FuturePanelY;
        object->PanelX = panel_x;
        object->PanelY = panel_y;
        remove_panel_reserve(panel_x, panel_y, (uintptr_t)object);

        set_coordinates_from_panels(object);
        *panels = update_collision_panels_object_updateCollisionPanels(object);
        clear_object_flags(MOVE_INTO_PANEL_CLEARED_FLAG, object);
        SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
        result.collision_data = (uintptr_t)moving.collisionData;
        result.collision_flags = moving.flags;

        vars->StepTimer = MOVE_INTO_PANEL_FRAMES;
        result.value = MOVE_INTO_PANEL_FRAMES;
        result.carry = false;
        result.moved = true;
    } else {
        u32 timer = vars->StepTimer;
        u32 remaining = timer - 1;
        vars->StepTimer = remaining;
        result.value = remaining;

        /* the subtraction borrows only from an empty timer and cannot overflow */
        result.carry = timer != 0;
        result.moved = false;

        if ((s32)remaining <= 0) {
            vars->StepAndInitFlag = ATTACK_STEP_CHARGED;
            result.value = ATTACK_STEP_CHARGED;
        }
    }
    return result;
}

/* ai_attackStepMoveIntoPanel(r5 = battle object, r7 = attack vars) -> r0, r1, r2, flags */
Next ai_attackStepMoveIntoPanel(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR, caller_r4 = R4, caller_r6 = R6;
    MoveIntoPanelResult result = move_into_panel_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2, &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R0 = result.value, R1 = result.collision_data,
    R2 = result.collision_flags;
    SET_FLAGS_NZ(result.value);
    cpu.c = result.carry, cpu.v = result.moved & OVERFLOW_FLAG();
    R4 = caller_r4, R6 = caller_r6, LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackNullTick ── */
enum { NULL_ATTACK_FRAMES = 0x1E };

/* Last step of an attack: the object goes back to its idle animation and waits for a fixed time. Then it leaves the attack state. */
void attack_null_update(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attack->StepTimer = NULL_ATTACK_FRAMES;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        exit_attack_state_object_exitAttackState(object);
    }
}

/* ai_attackNullTick(r5 = battle object, r7 = attack vars) */
Next ai_attackNullTick(void) {
    attack_null_update(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomFilteredPanelInFront ── */
u32 object_read_flags(BattleObject *object_addr);
PanelScan scan_panels_in_front(BattleObject *object);
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);

/* ai_pickRandomFilteredPanelInFront (080F60C4).
 * Picks a random panel that passes the attribute filters from the columns in front of the
 * battle object, falling back to every other panel of the field when none qualify. */

enum {
    NO_FRONT_SCAN_OBJECT_FLAGS = 0xA000, /* with either flag, go straight to the whole field */
    PLAYER_SIDE_START_COLUMN = 1,
    ENEMY_SIDE_START_COLUMN = 6,
    PANEL_LIST_CAPACITY_ai_pickRandomFilteredPanelInFront = 0x18,
    PACKED_PANEL_COLUMN_MASK_ai_pickRandomFilteredPanelInFront = 7, /* low bits of a packed panel byte */
    PACKED_PANEL_ROW_SHIFT = 4                                      /* high nibble of a packed panel byte */
};

typedef struct {
    u32 column;                     /* picked panel column, or 0 when nothing qualifies */
    u32 row;                        /* picked panel row, or 0 when nothing qualifies */
    u32 leftover_flags_or_seed;     /* required flags, or the RNG's shifted old seed after a pick */
    u32 leftover_flags_or_quotient; /* forbidden flags, or the random roll's quotient after a pick */
    bool carry;
    bool overflow;
} PanelPick_ai_pickRandomFilteredPanelInFront;

static PanelPick_ai_pickRandomFilteredPanelInFront pick_random_filtered_panel_ai_pickRandomFilteredPanelInFront(
    u32 required_flags, u32 forbidden_flags, BattleObject *object) {
    u8 panel_list[PANEL_LIST_CAPACITY_ai_pickRandomFilteredPanelInFront];
    u32 count = 0; /* panels collected so far */

    /* Unless the object's flags rule it out, collect from the columns in front of it */
    if ((object_read_flags(object) & NO_FRONT_SCAN_OBJECT_FLAGS) == 0) {
        u32 scan_column = scan_panels_in_front(object).column;
        u32 target_column = scan_column - get_alliance_direction_object_getEnemyDirection(object).direction;

        /* Walk from the column picked by the alliance up to the target column */
        u32 column = (object->Alliance != 0) ? ENEMY_SIDE_START_COLUMN : PLAYER_SIDE_START_COLUMN;
        while (column != target_column) {
            count += scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(column, object->PanelY, required_flags,
                                                                                 forbidden_flags, panel_list + count);
            column += get_alliance_direction_object_getEnemyDirection(object).direction;
        }

        /* Nothing found along the walk: check the target column itself */
        if (count == 0) {
            count = scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(
                target_column, object->PanelY, required_flags, forbidden_flags, panel_list);
        }
    }

    /* Still nothing: fall back to every panel except the current one */
    if (count == 0) {
        count = get_other_panels_filtered(required_flags, forbidden_flags, object, panel_list);
        if (count == 0) {
            PanelPick_ai_pickRandomFilteredPanelInFront none = {0, 0, required_flags, forbidden_flags, false, false};
            return none;
        }
    }

    /* Random index into the collected list. The roll is non-negative and the count positive,
     * so unsigned division matches the BIOS Div call. */
    {
        PositiveRngResult rng = step_positive_rng();
        u32 quotient = rng.value / count;
        u32 packed_panel = panel_list[rng.value % count];
        u32 sum = rng.flag_lhs + rng.flag_rhs;
        PanelPick_ai_pickRandomFilteredPanelInFront picked;

        picked.column = packed_panel & PACKED_PANEL_COLUMN_MASK_ai_pickRandomFilteredPanelInFront;
        picked.row = packed_panel >> PACKED_PANEL_ROW_SHIFT;
        picked.leftover_flags_or_seed = rng.seed_shl1;
        picked.leftover_flags_or_quotient = quotient;
        picked.carry = false;
        /* overflow as the RNG step's addition left it */
        picked.overflow = ((~(rng.flag_lhs ^ rng.flag_rhs) & (rng.flag_lhs ^ sum)) >> 31) != 0;
        return picked;
    }
}

Next ai_pickRandomFilteredPanelInFront(void) {
    PanelPick_ai_pickRandomFilteredPanelInFront pick =
        pick_random_filtered_panel_ai_pickRandomFilteredPanelInFront(R2, R3, G(BattleObject, R5));
    R0 = pick.column, R1 = pick.row;
    R2 = pick.leftover_flags_or_seed, R3 = pick.leftover_flags_or_quotient;
    SET_FLAGS_NZ(R0);
    cpu.c = pick.carry;
    cpu.v = pick.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_pickTargetPanel_80F6154 ── */
u32 object_read_flags(BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);

enum {
    OBJECT_FLAGS_RANDOM_PICK = 0xA000,                 /* object flags that select the random-pick path */
    TARGET_COLUMN_DISTANCE = 2,                        /* columns between the reference object and the checked panel */
    PANEL_LIST_SIZE_ai_pickTargetPanel_80F6154 = 0x28, /* room for the candidate panel list */
    PANEL_ENTRY_COLUMN_MASK_ai_pickTargetPanel_80F6154 = 7, /* list entry: column in the low 3 bits */
    PANEL_ENTRY_ROW_SHIFT_ai_pickTargetPanel_80F6154 = 4    /* list entry: row in the high nibble */
};

typedef struct {
    u32 column;
    u32 row;
} PanelPick_sub_80F6154;

/* Chooses a target panel for an object.
 * Without the random-pick flags, the panel in the reference object's row, 2 columns from it against
 * the object's front direction, is checked; the column is 0 if it fails the filter.
 * With them, a random panel matching the filter (other than the object's own) is picked.
 * checked_index_or_quotient is written only with the random-pick flags: the forbidden mask if there is no
 * candidate, else the magnitude of the random roll's quotient. */
static PanelPick_sub_80F6154 pick_panel_target_sub_80F6154(BattleObject *reference, BattleObject *object, u32 required,
                                                           u32 forbidden, u32 *checked_index_or_quotient) {
    PanelPick_sub_80F6154 pick;

    if ((object_read_flags(object) & OBJECT_FLAGS_RANDOM_PICK) == 0) {
        u32 facing = front_direction_of(object).facing_multiplier;
        u32 column = reference->PanelX - facing * TARGET_COLUMN_DISTANCE;
        u32 row = reference->PanelY;
        PanelTest test = test_panel_with_checked_index(column, row, required, forbidden, checked_index_or_quotient);

        pick.column = test.check.result != 0 ? column : 0;
        pick.row = row;
        return pick;
    }

    _Alignas(u32) u8 list[PANEL_LIST_SIZE_ai_pickTargetPanel_80F6154];
    u32 count = get_other_panels_filtered(required, forbidden, object, list);

    if (count == 0) {
        *checked_index_or_quotient = forbidden;
        pick.column = 0;
        pick.row = 0;
        return pick;
    }

    u32 roll = step_positive_rng().value;
    BiosDivision division = bios_divide(roll, count);
    u32 entry = list[division.remainder];

    pick.column = entry & PANEL_ENTRY_COLUMN_MASK_ai_pickTargetPanel_80F6154;
    pick.row = entry >> PANEL_ENTRY_ROW_SHIFT_ai_pickTargetPanel_80F6154;
    *checked_index_or_quotient = division.magnitude;
    return pick;
}

/* ai_pickTargetPanel_80F6154(r0 = reference object, r2 = required, r3 = forbidden, r5 = object) -> r0, r1, r3 */
Next ai_pickTargetPanel_80F6154(void) {
    u32 saved_r7 = R7;
    PanelPick_sub_80F6154 pick = pick_panel_target_sub_80F6154(G(BattleObject, R0), G(BattleObject, R5), R2, R3, &R3);
    R0 = pick.column, R1 = pick.row;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_findFirstPanelTowardEnemy_80F61B6 ── */
/* Where the search for a panel toward the enemy starts. */
enum {
    PLAYER_SIDE_START_COLUMN_ai_findFirstPanelTowardEnemy_80F61B6 =
        1, /* start column when the object is on the player side */
    ENEMY_SIDE_START_COLUMN_ai_findFirstPanelTowardEnemy_80F61B6 = 6, /* start column for every other alliance */
    SEARCHED_ROW = 2,                                                 /* the only row that is walked */
};

PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_sub_80F61B6(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

/* Walk the row from the object's own side toward its enemy and find the first panel
 * that has the required flags and none of the forbidden ones.
 * The result's panelX is that column, or 0 when no panel is found. */
static PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_for_object(BattleObject *object,
                                                                                       u32 required_flags,
                                                                                       u32 forbidden_flags) {
    u32 start_column = (object->Alliance == 0) ? PLAYER_SIDE_START_COLUMN_ai_findFirstPanelTowardEnemy_80F61B6
                                               : ENEMY_SIDE_START_COLUMN_ai_findFirstPanelTowardEnemy_80F61B6;
    u32 facing_step = call_object_getEnemyDirection_sub_80F61B6(object);

    return find_first_panel_in_direction(start_column, SEARCHED_ROW, required_flags, forbidden_flags, facing_step);
}

/* ai_findFirstPanelTowardEnemy_80F61B6(r2 = required panel flags, r3 = forbidden panel flags, r5 = battle object)
 * -> r0 = column found or 0, r1 = row searched.
 * The original pushes and pops r4 and r6, so both are restored to their entry values. */
Next ai_findFirstPanelTowardEnemy_80F61B6(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    PanelSearch_object_getFirstPanelInDirectionFiltered search =
        find_first_panel_for_object(G(BattleObject, R5), R2, R3);
    R0 = search.panelX;
    R1 = search.panelY;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_checkPanelOppositeFacing ── */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* The check always looks at the middle row of the 3-row battlefield. */
#define OPPOSITE_FACING_CHECK_ROW 2

typedef struct {
    u32 column;      /* the checked column, or 0 if the panel failed the check */
    u32 checkResult; /* 1 if the panel passed, else 0 */
} OppositePanelCheck;

/* Step one column from `column` against the direction toward the enemy, and test the middle-row panel
 * there against the required/forbidden panel flags.
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
static OppositePanelCheck check_panel_opposite_facing(u32 column, u32 requiredFlags, u32 forbiddenFlags,
                                                      BattleObject *object, u32 *checked_index) {
    u32 enemyDirection = get_alliance_direction_object_getEnemyDirection(object).direction;
    u32 targetColumn = column - enemyDirection;
    PanelCheckResult_object_checkPanelParameters panel =
        test_panel_with_checked_index(targetColumn, OPPOSITE_FACING_CHECK_ROW, requiredFlags, forbiddenFlags,
                                      checked_index)
            .check;
    OppositePanelCheck check;

    check.checkResult = panel.result;
    if (check.checkResult != 0) {
        check.column = targetColumn;
    } else {
        check.column = 0;
    }
    return check;
}

/* object_checkPanelOppositeFacing(column, required flags, forbidden flags, battle object)
 *     -> column or 0, and the row (always the middle row) */
Next object_checkPanelOppositeFacing(void) {
    OppositePanelCheck check = check_panel_opposite_facing(R0, R2, R3, G(BattleObject, R5), &R3);
    R0 = check.column;
    R1 = OPPOSITE_FACING_CHECK_ROW;
    RETURN_TO_CALLER();
}

/* ── battle_getValidPanelBehindObject_80F6206 ── */
/*
 * battle_getValidPanelBehindObject_80F6206: Proposed name: battle_getValidPanelBehindObject_80F6206. Returns
 * the column of the panel two steps opposite the object's facing direction if that panel is valid, otherwise 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080F6206-080F622A
 * THUMB, bn6f asm31.s:144750). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_getValidPanelBehindObject_80F6206_typed) */
static Next L_battle_getValidPanelBehindObject_80F6206(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R6 = r6;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080F6206: push {r6,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, lr);
    }
    /* 080F6208: mov r6, r0 */
    r6 = r0;
    /* 080F620A: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R6) LR = (u32)0x80F620E | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80F620E, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80F620E);
    }
    /* 080F620E: neg r0, r0 */
    r0 = 0 - r0;
    /* 080F6210: mov r1, #2 */
    r1 = 2;
    /* 080F6212: mul r0, r1 */
    r0 = r0 * r1;
    /* 080F6214: ldrb r1, [r6,#0x12] */
    r1 = LD8(r6 + 0x12);
    /* 080F6216: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080F6218: ldrb r1, [r6,#0x13] */
    r1 = LD8(r6 + 0x13);
    /* 080F621A: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 080F621C: bl object_isCurrentPanelValid */
    {
        SYNC_SNAP(R6) LR = (u32)0x80F6220 | 1u;
        CALL_LEAF(object_isCurrentPanelValid, 0x80F6220);
        SYNC_CHECK(0x80F6220, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80F6220);
    }
    /* 080F6220: tst r0, r0 */
    nz = r0 & r0;
    /* 080F6222: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080F6224: bne locret_80F6228 */
    if (COND_NE) {
        goto L_080F6228;
    }
    /* 080F6226: mov r0, #0 */
    r0 = 0;
L_080F6228:;
    /* 080F6228: pop {r6,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_getValidPanelBehindObject_80F6206_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_getValidPanelBehindObject_80F6206);
    LR = return_address;
}

/*
 * battle_getValidPanelBehindObject_80F6206(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next battle_getValidPanelBehindObject_80F6206(void) {
    battle_getValidPanelBehindObject_80F6206_typed(R0, R5);
    return DONE;
}

/* ── aiAttack_spawnCollisionRegionTwoPanelsAhead_80F622A ── */
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    REGION_PANELS_AHEAD = 2,              /* distance in front of the object, in panels */
    REGION_COLOR_BYTES_FRONT = 0x705FF04, /* color bytes stored in the region's extra vars */
    REGION_SPAWN_KIND = 3,                /* second value the region spawner takes besides the damage word */
};

/* Spawn a collision region on the object's row, two panels ahead of it.
 * Returns the object, which stays the current one after the spawn. */
void spawn_front_collision_region_sub_80F622A(BattleObject *object, AIAttackVars *attack) {
    u32 facing = front_direction_of(object).facing_multiplier;
    u32 column = facing * REGION_PANELS_AHEAD + object->PanelX;
    u32 row = object->PanelY;
    u32 element = attack->HitElementFlags;

    spawn_collision_region_impl(column, row, element, 0, REGION_COLOR_BYTES_FRONT, object, attack->DamageAndExtraDamage,
                                REGION_SPAWN_KIND);
}

/* aiAttack_spawnCollisionRegionTwoPanelsAhead_80F622A(r5 = object, r7 = attack vars) */
Next aiAttack_spawnCollisionRegionTwoPanelsAhead_80F622A(void) {
    spawn_front_collision_region_sub_80F622A(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectInFrontOfSelf ── */
/* Constants for the effect spawn, named by their role in this function. */
enum {
    PANELS_IN_FRONT = 2,                                        /* the effect appears two panels ahead of the object */
    EFFECT_HEIGHT_battle_spawnEffectInFrontOfSelf = 0x18 << 16, /* Z position of the effect, 16.16 fixed point */
    EFFECT_PARAMS_BASE = 0x64,                                  /* base value of the effect's parameter word */
};

ObjectFlip read_object_flip(BattleObject *obj);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Spawn an effect on the panel PANELS_IN_FRONT panels ahead of `object`.
 * The effect's parameter word encodes the object's flip state.
 * Returns the spawned effect object. */
BattleObject *spawn_effect_in_front_of_self(BattleObject *object) {
    u32 flipped = read_object_flip(object).flipped;
    u32 effect_params = (flipped << 8) + EFFECT_PARAMS_BASE;

    u32 facing = front_direction_of(object).facing_multiplier;
    u32 panel_x = facing * PANELS_IN_FRONT + object->PanelX;
    u32 panel_y = object->PanelY;

    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(panel_x, panel_y);

    return spawn_effect_object_0(pos.x, pos.y, EFFECT_HEIGHT_battle_spawnEffectInFrontOfSelf, effect_params);
}

/* battle_spawnEffectInFrontOfSelf: the object's address comes in on entry. */
Next battle_spawnEffectInFrontOfSelf(void) {
    u32 saved_r4 = R4;
    u32 object_addr = R5;
    BattleObject *effect = spawn_effect_in_front_of_self(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchAllianceParams_80F62EC ── */
SpawnAttackResult_sub_80D16D6 spawn_type3_object_67(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                    BattleObject *parent, u32 *owner_slot_addr);

/* Launch type-3 object 0x67 from the home panel of the attacker's side, using the AI's current
 * attack settings. Each alliance has a (column, row) entry: alliance 0 -> (1, 1), alliance 1 -> (6, 1).
 * `spawn_arg` is passed through untouched; the result is what the spawn returns. */
SpawnAttackResult_sub_80D16D6 start_attack_from_side_panel(u32 spawn_arg, BattleObject *object,
                                                           AIAttackVars *attack_vars) {
    u32 panel_x = dword_80F630C[object->Alliance].unk_00;
    u32 panel_y = dword_80F630C[object->Alliance].unk_01;
    u32 element = attack_vars->HitElementFlags;
    u32 attack_variant = attack_vars->AttackVariant;
    u32 *attack_param = attack_vars->AiAttackParams;

    return spawn_type3_object_67(panel_x, panel_y, element, spawn_arg, attack_variant, object, attack_param);
}

/* aiAttack_dispatchAllianceParams_80F62EC(r3 = passed through, r5 = battle object, r7 = AI attack vars) */
Next aiAttack_dispatchAllianceParams_80F62EC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6; /* preserved across the spawn */
    SpawnAttackResult_sub_80D16D6 result = start_attack_from_side_panel(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnPanelLine ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackSpawnPanelLine(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 is_valid;
    bool carry;
    bool overflow;
} call_object_isValidPanel_result_ai_attackSpawnPanelLine;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_ai_attackSpawnPanelLine call_object_isValidPanel_ai_attackSpawnPanelLine(
    u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_ai_attackSpawnPanelLine){
        result.valid, (u32)result.compared >= (u32)result.limit,
        ((((u32)result.compared ^ (u32)result.limit) &
          ((u32)result.compared ^ ((u32)result.compared - (u32)result.limit))) >>
         31) != 0};
}

PanelAttackEffect spawn_panel_attack_effect(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                            BattleObject *parent, u32 damage);
typedef struct {
    u32 first;
    u32 second;
    u32 third;
    u32 fourth;
} call_ai_spawnPanelAttackEffect_result;
/* generated wrapper: ai_spawnPanelAttackEffect calls its typed function spawn_panel_attack_effect directly (C values, no guest registers) */
static inline call_ai_spawnPanelAttackEffect_result call_ai_spawnPanelAttackEffect(u32 panelX, u32 panelY, u32 element,
                                                                                   u32 spawnArg3, u32 spawnArg4,
                                                                                   BattleObject *parent, u32 damage) {
    PanelAttackEffect result = spawn_panel_attack_effect(panelX, panelY, element, spawnArg3, spawnArg4, parent, damage);
    return (call_ai_spawnPanelAttackEffect_result){result.object, result.r1, result.r2, result.r3};
}

/* ai_attackSpawnPanelLine (0x080F6310): starting from the attacker's panel, walk up to
 * five panels out along the attack line, spawning an attack effect on each valid panel.
 * The walk stops at the first invalid panel. */

/* Panels walked along the attack line, counted from one step out. */
#define ATTACK_LINE_PANELS 5
/* ADDS operands: two sign-bit values carry out and overflow; two half-sign values overflow only;
 * an all-ones value with one carries out without overflow. */
#define ADDS_SIGN_OPERAND      0x80000000u
#define ADDS_HALF_SIGN_OPERAND 0x40000000u
#define ADDS_ALL_ONES_OPERAND  0xFFFFFFFFu

/* What the adapter writes back: the result words left by the last call, the entry values
 * of the two preserved words (restored on exit), and the operands that set the flags. */

/* Pick ADDS operands whose carry-out and signed overflow match the requested pair.
 * The sum itself is not used: SET_FLAGS_NZ overrides N and Z afterwards. */
static void operands_for_carry_overflow_ai_attackSpawnPanelLine(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (carry) {
        *lhs = overflow ? ADDS_SIGN_OPERAND : ADDS_ALL_ONES_OPERAND;
        *rhs = overflow ? ADDS_SIGN_OPERAND : 1u;
    } else {
        *lhs = overflow ? ADDS_HALF_SIGN_OPERAND : 0u;
        *rhs = *lhs;
    }
}

AttackLineExit attack_spawn_panel_line(BattleObject *battle_object, AIAttackVars *attack_vars, u32 entry_scratch_a,
                                       u32 entry_scratch_b) {
    AttackLineExit result = {0};
    u32 distance;

    result.entry_scratch_a = entry_scratch_a;
    result.entry_scratch_b = entry_scratch_b;

    for (distance = 1; distance <= ATTACK_LINE_PANELS; distance++) {
        /* Panel at this distance: facing direction scaled by the distance, plus the row step
         * for the current attack step. */
        u32 facing = call_object_getFrontDirection_ai_attackSpawnPanelLine(battle_object);
        u32 panel_x = facing * distance + battle_object->PanelX;
        u32 step_index_minus_1 = attack_vars->AttackStepIndex - 1;
        u32 row_step = dword_80F6360[step_index_minus_1];
        u32 step_offset = row_step * distance;
        u32 panel_y = battle_object->PanelY + step_offset;

        call_object_isValidPanel_result_ai_attackSpawnPanelLine valid =
            call_object_isValidPanel_ai_attackSpawnPanelLine(panel_x, panel_y);

        if (valid.is_valid == 0) {
            /* An invalid panel ends the walk. The zero result gives Z=1, N=0; C and V are
             * what the validity check left. The step offset and zero are left in the result
             * words, as the original leaves them. */
            result.first = panel_x;
            result.second = panel_y;
            result.third = step_offset;
            result.fourth = 0;
            operands_for_carry_overflow_ai_attackSpawnPanelLine(valid.carry, valid.overflow, &result.carry_lhs,
                                                                &result.carry_rhs);
            result.sign_zero_source = 0;
            return result;
        }

        /* Valid panel: spawn the effect. The attack vars are read again here, as the
         * original does after the validity check. */
        {
            u32 init_flag = attack_vars->HitElementFlags;
            u32 step_index_minus_1_again = attack_vars->AttackStepIndex - 1;
            u32 timer_shifted = attack_vars->StepTimer << 8;
            /* One 32-bit read covers Damage (low half) and ExtraDamage (high half). */
            u32 damage = attack_vars->Damage | (attack_vars->ExtraDamage << 16);
            call_ai_spawnPanelAttackEffect_result spawn =
                call_ai_spawnPanelAttackEffect(panel_x, panel_y, init_flag, timer_shifted,
                                               step_index_minus_1_again | timer_shifted, battle_object, damage);

            result.first = spawn.first;
            result.second = spawn.second;
            result.third = spawn.third;
            result.fourth = spawn.fourth;
        }
    }

    /* All panels done: the final compare of 6 with 5 leaves C=1, V=0, N=0, Z=0. */
    operands_for_carry_overflow_ai_attackSpawnPanelLine(true, false, &result.carry_lhs, &result.carry_rhs);
    result.sign_zero_source = 1;
    return result;
}

Next ai_attackSpawnPanelLine(void) {
    AttackLineExit exit_state = attack_spawn_panel_line(G(BattleObject, R5), G(AIAttackVars, R7), R4, R6);
    R0 = exit_state.first, R1 = exit_state.second, R2 = exit_state.third, R3 = exit_state.fourth;
    R4 = exit_state.entry_scratch_a, R6 = exit_state.entry_scratch_b;
    SET_FLAGS_ADD(exit_state.carry_lhs, exit_state.carry_rhs);
    SET_FLAGS_NZ(exit_state.sign_zero_source);
    RETURN_TO_CALLER();
}
