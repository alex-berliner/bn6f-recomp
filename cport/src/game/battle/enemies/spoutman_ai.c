/*
 * battle/enemies/spoutman_ai.c
 * The AI of SpoutMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiSpoutMan_runScriptById_80F7670 ── */
/* the handlers of off_80F768C (typed functions, called directly) */
void spoutman_ai_turn(AIState *aiState, BattleObject *spoutMan, AIAttackVars *attackVars);
/* Selectors of off_80F768C (a byte offset; the ROM words, in order: 0x080f7691). */
enum {
    RUN_AI_SPOUT_MAN_CHOOSE_TURN_ACTION_80F7690 = 0,
};

/* Looks up the current AI script for a battle object and runs its handler. */
static void run_ai_script_state(BattleObject *battle_obj) {
    AIDataBlocks *blocks = (AIDataBlocks *)battle_obj->AIDataPtr;
    u32 script_id = blocks->State.ScriptId;
    switch (script_id) {
    case RUN_AI_SPOUT_MAN_CHOOSE_TURN_ACTION_80F7690:
        spoutman_ai_turn(&blocks->State, battle_obj, &blocks->AttackVars);
        break;
    default: /* out of domain: byte offset 4 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7930b550) */
        break;
    }
}

/* aiSpoutMan_runScriptById_80F7670(r5 = battle object) -> nothing; the handler's results are left in registers */
Next aiSpoutMan_runScriptById_80F7670(void) {
    u32 saved_r5 = R5;
    run_ai_script_state(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── aiSpoutMan_chooseTurnAction_80F7690 ── */
u32 start_ai_attack_sub_80F7856(BattleObject *actor, AIAttackVars *aiVars);
u32 init_spout_man_attack(BattleObject *battle_obj, AIAttackVars *attack_vars);
PositiveRngResult step_positive_rng(void);
AlliancePanel check_alliance_panel_pair(BattleObject *object);
void init_ai_attack_vars_sub_80F78C4(u32 panelX, u32 panelY, BattleObject *battleObj, AIAttackVars *aiVars);
void spoutman_init_attack(BattleObject *object, AIAttackVars *attackVars);

enum {
    TURNS_PER_ATTACK = 4,                                /* turn count at which the attack step is taken */
    ROLL_MASK_aiSpoutMan_chooseTurnAction_80F7690 = 0xF, /* each random roll is 0..15 */
    COUNT_TURN_ROLL_LIMIT = 12,                          /* a roll below this counts the turn */
    INIT_ATTACK_ROLL_LIMIT = 8                           /* a roll below this picks spoutman_init_attack */
};

/* Continue an attack in progress: if the alliance panel pair check passes,
 * run the follow-up step at that panel and clear the attack-in-progress counter. */
static void spoutman_continue_attack(AIState *aiState, BattleObject *spoutMan, AIAttackVars *attackVars) {
    AlliancePanel panel = check_alliance_panel_pair(spoutMan);
    if (panel.x == 0) {
        return;
    }
    init_ai_attack_vars_sub_80F78C4(panel.x, panel.y, spoutMan, attackVars);
    aiState->AttackCounter = 0;
}

/* One AI turn for the Spout Man. Once the turn counter has reached its quota,
 * an attack starts or continues. Before that, a random roll may advance the
 * turn counter, then a second roll picks the next action. */
void spoutman_ai_turn(AIState *aiState, BattleObject *spoutMan, AIAttackVars *attackVars) {
    if (aiState->TurnCounter >= TURNS_PER_ATTACK) {
        /* Quota reached: reset it and start a new attack, or continue the current one. */
        aiState->TurnCounter = 0;
        if (aiState->AttackCounter == 0) {
            init_spout_man_attack(spoutMan, attackVars);
            aiState->AttackCounter = 1;
        } else {
            spoutman_continue_attack(aiState, spoutMan, attackVars);
        }
        return;
    }

    /* Before the quota: roll, and advance the turn counter on a low roll. */
    if ((step_positive_rng().value & ROLL_MASK_aiSpoutMan_chooseTurnAction_80F7690) < COUNT_TURN_ROLL_LIMIT) {
        aiState->TurnCounter++;
    }

    /* Second roll picks the action. */
    if ((step_positive_rng().value & ROLL_MASK_aiSpoutMan_chooseTurnAction_80F7690) < INIT_ATTACK_ROLL_LIMIT) {
        spoutman_init_attack(spoutMan, attackVars);
    } else {
        start_ai_attack_sub_80F7856(spoutMan, attackVars);
    }
}

/* aiSpoutMan_chooseTurnAction_80F7690: r5 (the Spout Man), r6 (AIState), r7 (attack vars) in. */
Next aiSpoutMan_chooseTurnAction_80F7690(void) {
    u32 saved_r5 = R5;
    spoutman_ai_turn(G(AIState, R6), G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_abortAttack ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

enum {
    ATTACK_OBJECT_FLAG_ai_abortAttack = 0x40, /* ObjectFlags1 bit cleared when the attack is cancelled */
    IDLE_HIT_MODIFIER_BASE = 3,               /* hit modifier stored by the collision refresh */
    IDLE_SELF_COLLISION_TYPE = 1,             /* table argument for the object's own collision type */
    IDLE_TARGET_COLLISION_TYPE = 2,           /* table argument for the collision type it can hit */
    IDLE_COLLISION_REGION_ai_abortAttack = 1
};

/* AI data, layout as this function uses it: the attack variables of the prepared attack. */
typedef struct {
    u8 pad_00[0xA0];
    AIAttackVars AttackVars;
} AbortAttackAIData;

/* ai_abortAttack: 080F76F4-080F7732 THUMB, bn6f asm31.s:142610.
 * Cancels the battle object's pending attack: clears its attack flag, resets its
 * collision setup, copies its damage-counter disabler into the collision data, and
 * releases the reservation on the target panel.
 * Returns what the panel release reports: the panel's flags, or the object holding the reserve.
 * checked_index is set from the last remove_panel_reserve call. */
static u32 abort_attack(BattleObject *obj, u32 *checked_index) {
    CollisionData *collisionData;
    AIAttackVars *attackVars;
    RemovePanelReserveResult released;
    u32 disabler;

    clear_object_flags(ATTACK_OBJECT_FLAG_ai_abortAttack, obj);
    claim_status_slot(0, 0, obj);
    update_collision_data(obj, IDLE_HIT_MODIFIER_BASE, IDLE_SELF_COLLISION_TYPE, IDLE_TARGET_COLLISION_TYPE);
    set_collision_region_object_setCollisionRegion(obj, IDLE_COLLISION_REGION_ai_abortAttack);

    /* Copy the disabler into the collision data: 16 bits to SelfDamage, low 8 bits to the counter disabler. */
    disabler = obj->DamageAndStaminaDamageCounterDisabler;
    collisionData = obj->CollisionDataPtr;
    collisionData->SelfDamage = disabler;
    collisionData->StaminaDamageCounterDisabler = disabler;

    /* Release the reservation on the target panel. */
    attackVars = &((AbortAttackAIData *)obj->AIDataPtr)->AttackVars;
    RemovePanelReserveOutcome reserve_outcome =
        release_panel_reservation(attackVars->TargetPanelX, attackVars->TargetPanelY, (uintptr_t)obj);
    *checked_index = reserve_outcome.checkedIndex;
    released = reserve_outcome.result;
    return released.panel_flags_or_owner;
}

/* ai_abortAttack(battle object) */
Next ai_abortAttack(void) {
    R3 = IDLE_HIT_MODIFIER_BASE; /* the original holds it here going into the collision refresh */
    R1 = abort_attack(G(BattleObject, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── ai_spoutmanGetTierByte_80F7732 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F7732(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* ai_spoutmanGetTierByte_80F7732: look up one byte of the AI difficulty tier table for the given index.
 * The callee reads the fixed configuration block at dword_80F7740 and the index is passed
 * through untouched. (The block's words 0x1212181E are configuration data consumed by the callee.) */
u32 sub_80F7732_run(BattleObject *tier_index) {
    return call_sub_800FE28_sub_80F7732(dword_80F7740, tier_index);
}

Next ai_spoutmanGetTierByte_80F7732(void) {
    R0 = sub_80F7732_run(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── getFlaggedSubId ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_getFlaggedSubId(BattleObject *object) {
    return object_read_flags(object);
}

u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* getFlaggedSubId: 080F7744-080F7768 THUMB, bn6f asm31.s:142659
 * Returns the sub id of the object's slot, shifted by one sub-id block when the object's
 * flag word has the flagged-object bits set.
 * read_ai_tier_byte picks the base sub id for the object's AI difficulty tier.
 * object_read_flags returns the first object-flag word from the object's collision data. */

#define FLAGGED_OBJECT_FLAG_MASK 0xA000u

/* The first block of sub ids holds 0x3C entries; flagged objects use the block after it */
enum { FIRST_BLOCK_SUB_IDS = 0x3C };

/* The object is passed through unchanged, so the adapter can leave it in its register */

FlaggedSubIdResult get_flagged_sub_id(BattleObject *object) {
    /* The tier is not limited to the four bytes of the table's first word, so the table
     * is read in place in ROM: higher tiers read the bytes that follow it. */
    u32 sub_id = read_ai_tier_byte(dword_80F7764, object);
    u32 flags = call_object_getFlag_getFlaggedSubId(object);

    /* Flagged objects use the second block of sub ids */
    if (flags & FLAGGED_OBJECT_FLAG_MASK) {
        sub_id += FIRST_BLOCK_SUB_IDS;
    }
    return (FlaggedSubIdResult){sub_id, (uintptr_t)object};
}

/* getFlaggedSubId(the object) -> the sub id */
Next getFlaggedSubId(void) {
    FlaggedSubIdResult result = get_flagged_sub_id(G(BattleObject, R5));
    R0 = result.sub_id;
    R5 = result.object;
    RETURN_TO_CALLER();
}

/* ── ai_findObjectWithFlagVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_findObjectWithFlagVariant(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_findObjectWithFlagVariant(BattleObject *object) {
    return object_read_flags(object);
}

/* ai_findObjectWithFlagVariant: 080F7768-080F778C THUMB, bn6f asm31.s:142684 */
/* Looks up a value for the object via ai_getTableByteByDifficultyTier_800FE28 (using the table at dword_80F7788).
 * If the object's flag word has any of the 0xA000 bits set, returns that value
 * plus 0x3C; otherwise returns it unchanged.
 * Also reports which object had its flags read. */

#define VARIANT_FLAG_MASK     0xA000u
#define FLAGGED_VARIANT_BONUS 0x3Cu

u32 find_object_with_flag_variant(BattleObject *owner, u32 *flag_owner) {
    u32 found = call_sub_800FE28_ai_findObjectWithFlagVariant(dword_80F7788, owner);
    u32 flags = call_object_getFlag_ai_findObjectWithFlagVariant(owner);

    *flag_owner = (uintptr_t)owner;
    if (flags & VARIANT_FLAG_MASK) {
        found += FLAGGED_VARIANT_BONUS;
    }
    return found;
}

/* ai_findObjectWithFlagVariant(r5 = owner) -> r0 */
Next ai_findObjectWithFlagVariant(void) {
    u32 flag_owner;
    R0 = find_object_with_flag_variant(G(BattleObject, R5), &flag_owner);
    R5 = flag_owner;
    RETURN_TO_CALLER();
}

/* ── ai_getSpoutManAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getSpoutManAttackParams(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Attack parameters for the SpoutMan AI: two lookups by AI difficulty tier,
 * each through ai_getTableByteByDifficultyTier_800FE28 for the same battle object. */

/* Byte offset of the second attack parameter's per-tier values in byte_80F77A8. */
enum { SPOUTMAN_SECOND_ATTACK_OFFSET = 4 };

SpoutManAttackParams get_spoutman_attack_params(BattleObject *tier_source) {
    SpoutManAttackParams params;

    /* First parameter: per-tier values at the start of the table. */
    params.first = call_sub_800FE28_ai_getSpoutManAttackParams(byte_80F77A8, tier_source);
    /* Second parameter: per-tier values that follow them. */
    params.second =
        call_sub_800FE28_ai_getSpoutManAttackParams(&byte_80F77A8[SPOUTMAN_SECOND_ATTACK_OFFSET], tier_source);

    return params;
}

/* ai_getSpoutManAttackParams: inputs r5; outputs r0 r1 */
Next ai_getSpoutManAttackParams(void) {
    SpoutManAttackParams params = get_spoutman_attack_params(G(BattleObject, R5));
    R0 = params.first;
    R1 = params.second;
    RETURN_TO_CALLER();
}

/* ── battle_getChargeAttackDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_getChargeAttackDuration(BattleObject *object) {
    return object_read_flags(object);
}

u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* Charge-attack duration: the base duration is picked from a table by the enemy AI
 * difficulty tier. The bonus is added when the object's flags have any bit of
 * CHARGE_BONUS_FLAG_MASK set. */
enum {
    CHARGE_BONUS_FLAG_MASK = 0xA000,
    CHARGE_BONUS_DURATION = 60 /* frames added to the charge duration */
};

/* The ROM table dword_80F77D0 has one byte for each enemy AI difficulty tier, lowest first:
 * 30, 24, 20, 16. An AI version above the last tier reads the bytes after it. */

/* The duration, and the object reference, which the original leaves unchanged across the flag read. */

ChargeAttackDuration charge_attack_duration(BattleObject *object) {
    ChargeAttackDuration result;
    result.duration = read_ai_tier_byte(dword_80F77D0, object);
    result.object = (uintptr_t)object;
    if (call_object_getFlag_battle_getChargeAttackDuration(object) & CHARGE_BONUS_FLAG_MASK) {
        result.duration += CHARGE_BONUS_DURATION;
    }
    return result;
}

/* battle_getChargeAttackDuration(r5 = object) -> r0 = duration */
Next battle_getChargeAttackDuration(void) {
    ChargeAttackDuration charge = charge_attack_duration(G(BattleObject, R5));
    R0 = charge.duration;
    R5 = charge.object;
    RETURN_TO_CALLER();
}

/* ── ai_getTierByte2Or3_80F77D4 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The ROM table dword_80F77E4 has one byte for each enemy AI difficulty tier, lowest first:
 * 2, 3, 3, 3. An AI version above the last tier reads the bytes after it. */

/* Returns this function's table byte for the AI difficulty tier of the object
 * identified by tier_index. */
u32 sub_80F77D4_impl(BattleObject *tier_index) {
    return read_ai_tier_byte(dword_80F77E4, tier_index);
}

Next ai_getTierByte2Or3_80F77D4(void) {
    R0 = sub_80F77D4_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_checkAlliancePanelPair ── */
/* object_checkPanelParameters: 1 if the panel has all of the wanted_set flags and none of wanted_clear */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* Panel (x, y) pairs to try, two per alliance */
#define PANELS_PER_ALLIANCE 2

/* Check the object's alliance's two candidate panels, in order, against the
 * panel parameters. Returns the first panel that passes, or the second panel
 * if neither does. */
AlliancePanel check_alliance_panel_pair(BattleObject *object) {
    AlliancePanel panel;
    u32 i;

    for (i = 0; i < PANELS_PER_ALLIANCE; i++) {
        u32 alliance = object->Alliance;
        u32 entry = alliance * PANELS_PER_ALLIANCE + i;

        panel.x = byte_80F7828[entry].unk_00;
        panel.y = byte_80F7828[entry].unk_01;

        /* the two parameter words: required and forbidden panel flags */
        u32 required = dword_80F781C;
        u32 forbidden = dword_80F7820;

        if (check_panel_flags(panel.x, panel.y, required, forbidden).result != 0) {
            break;
        }
    }
    return panel;
}

/* battle_checkAlliancePanelPair(r5 = battle object) -> r0 = panel X, r1 = panel Y
 * (r3 is left as the last panel check returned it) */
Next battle_checkAlliancePanelPair(void) {
    AlliancePanel panel = check_alliance_panel_pair(G(BattleObject, R5));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── ai_spoutmanInitAttack ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 sub_80F7732_run(BattleObject *tier_index);
FindPlayerResult find_player_actor(u32 alliance);
void start_attack4(u32 action, u32 object);

enum {
    SPOUTMAN_ATTACK_ACTION_ai_spoutmanInitAttack = 9, /* action started for this attack */
};

/* ai_spoutmanInitAttack: 080F7830-080F7856 THUMB, bn6f asm31.s:142815
 * Sets up the Spoutman attack: stores the AI difficulty tier, the panel-choice
 * callback, and the attack duration, then targets the opposing player object and
 * starts the attack action on this object. */
void spoutman_init_attack(BattleObject *object, AIAttackVars *attackVars) {
    /* Store the AI difficulty tier as a byte */
    attackVars->AttackVariant = get_ai_difficulty_tier(object, 0).tier;

    /* Panel-choice callback is object_pickRandomAdjacentPanel + 1 (Thumb bit) */
    attackVars->PanelChooseCallback = A_object_pickRandomAdjacentPanel + 1;

    /* Attack duration for this difficulty tier, stored as a halfword */
    attackVars->AttackDuration = sub_80F7732_run(object);

    /* Target the player object on the opposing side */
    attackVars->TargetObjectPtr = find_player_actor(object->Alliance ^ 1).actor;

    start_attack4(SPOUTMAN_ATTACK_ACTION_ai_spoutmanInitAttack, (uintptr_t)object);
}

/* ai_spoutmanInitAttack: r5 = object, r7 = AI attack vars, lr = return address. */
Next ai_spoutmanInitAttack(void) {
    u32 object = R5;
    spoutman_init_attack(G(BattleObject, object), G(AIAttackVars, R7));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_spoutmanStartAttack10_80F7856 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_ai_damage_pair(u32 index, BattleObject *battle_object);
FlaggedSubIdResult get_flagged_sub_id(BattleObject *object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    SPOUTMAN_DAMAGE_TABLE_ROW = 0, /* row of the damage parameter tables for this attack */
    SPOUTMAN_ATTACK_ACTION = 10    /* action state that runs this attack */
};

/* Start the AI attack for a battle object. Stores the AI difficulty tier and
 * init flag, sets up the damage pair, looks up the attack duration for the
 * flagged sub-id, targets the opposing side's player, installs the panel-choose
 * callback, and switches to the attack action. */
static u32 start_spoutman_attack(BattleObject *actor, AIAttackVars *aiVars) {
    u32 start;
    u32 opposingAlliance;

    aiVars->AttackVariant = get_ai_difficulty_tier(actor, 0).tier;
    aiVars->HitElementFlags = AI_ATTACK_INIT_BEAST_POWER_SETUP;

    store_ai_damage_pair(SPOUTMAN_DAMAGE_TABLE_ROW, actor);

    aiVars->AttackDuration = get_flagged_sub_id(actor).sub_id;

    /* Target the player on the opposite alliance. */
    opposingAlliance = actor->Alliance ^ 1;
    aiVars->TargetObjectPtr = find_player_actor(opposingAlliance).actor;

    aiVars->PanelChooseCallback = A_battle_pickRandomPanelTwoOrThreeColumnsBack_80F81C0 + 1;

    start = set_attack_zero(SPOUTMAN_ATTACK_ACTION, actor);
    return start;
}

u32 start_ai_attack_sub_80F7856(BattleObject *actor, AIAttackVars *aiVars) {
    return start_spoutman_attack(actor, aiVars);
}

/* ai_spoutmanStartAttack10_80F7856: r5 = battle object, r7 = AI attack vars. */
Next ai_spoutmanStartAttack10_80F7856(void) {
    u32 start = start_spoutman_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_initSpoutManAttack ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 find_object_with_flag_variant(BattleObject *owner, u32 *flag_owner);
SpoutManAttackParams get_spoutman_attack_params(BattleObject *tier_index);
AIAttackVars *store_ai_damage_pair(u32 index, BattleObject *battle_object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

/* ai_initSpoutManAttack: 080F7886-080F78C4 THUMB */

enum {
    SPOUT_MAN_HIT_ELEMENT_FLAGS = 2,
    SPOUT_MAN_DAMAGE_TABLE_INDEX = 1,
    SPOUT_MAN_ATTACK_ACTION = 0xB,
    /* the cleared attack slot value that starting the attack leaves behind */
    CLEARED_ATTACK_SLOT = 0
};

/* Sets up the Spout Man attack for an AI object: reads its difficulty and
 * attack parameters, targets a player on the opposing side, and starts the
 * attack. Returns what storing the damage pair returned. */
static AIAttackVars *set_up_spout_man_attack(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    SpoutManAttackParams params;
    AIAttackVars *damage_vars;
    u32 flag_owner;

    /* AI difficulty tier and the attack's hit element. */
    attack_vars->AttackVariant = get_ai_difficulty_tier(battle_obj, 0).tier;
    attack_vars->HitElementFlags = SPOUT_MAN_HIT_ELEMENT_FLAGS;

    /* Attack duration and the two per-attack parameters. */
    attack_vars->AttackDuration = find_object_with_flag_variant(battle_obj, &flag_owner);
    params = get_spoutman_attack_params(battle_obj);
    attack_vars->AttackBoost2 = params.first;
    attack_vars->TimerOrCycles = params.second;

    /* Damage, looked up in the AI parameter tables. */
    damage_vars = store_ai_damage_pair(SPOUT_MAN_DAMAGE_TABLE_INDEX, battle_obj);

    /* Target the player on the opposing side. */
    attack_vars->TargetObjectPtr = find_player_actor(battle_obj->Alliance ^ 1).actor;

    /* Panel-choose callback (Thumb address, bit 0 set). The scratch variable
     * points at the object's extra word. */
    attack_vars->PanelChooseCallback = A_battle_pickPanel_80F8256 + 1;
    attack_vars->ScratchVarWord = (uintptr_t)&battle_obj->ExtraWord60;

    set_attack_zero(SPOUT_MAN_ATTACK_ACTION, battle_obj);

    return damage_vars;
}

u32 init_spout_man_attack(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    set_up_spout_man_attack(battle_obj, attack_vars);
    return CLEARED_ATTACK_SLOT;
}

/* Thin adapter: r5 = battle object, r7 = AI attack variables. */
Next ai_initSpoutManAttack(void) {
    AIAttackVars *damage_vars = set_up_spout_man_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_startAttack0CAtPanel_80F78C4 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_ai_damage_pair(u32 index, BattleObject *battle_object);
ChargeAttackDuration charge_attack_duration(BattleObject *object);
u32 sub_80F77D4_impl(BattleObject *tier_index);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    DAMAGE_PAIR_TABLE_ROW = 2, /* damage parameter row used by this attack */
    PANEL_ATTACK_ACTION = 0x0C /* action started once the attack variables are filled */
};

/* Fill the AI attack variables of a battle object (target panel, difficulty tier, init flag,
 * damage, charge duration and boost, opposing player) and start the attack action.
 * Returns what the damage pair setup returned. */
static AIAttackVars *start_attack_at_panel(u32 panelX, u32 panelY, BattleObject *battleObj, AIAttackVars *aiVars) {
    aiVars->TargetPanelX = panelX;
    aiVars->TargetPanelY = panelY;

    /* no earlier difficulty value is needed here */
    aiVars->AttackVariant = get_ai_difficulty_tier(battleObj, 0).tier;

    aiVars->HitElementFlags = AI_ATTACK_INIT_BEAST_POWER_SETUP;
    AIAttackVars *damageVars = store_ai_damage_pair(DAMAGE_PAIR_TABLE_ROW, battleObj);

    aiVars->AttackDuration = charge_attack_duration(battleObj).duration;
    /* halfword store: also writes the byte after AttackBoost2 */
    *(u16 *)&aiVars->AttackBoost2 = sub_80F77D4_impl(battleObj);

    /* target the opposing side's player: flip the alliance bit */
    aiVars->TargetObjectPtr = find_player_actor(battleObj->Alliance ^ 1).actor;

    set_attack_zero(PANEL_ATTACK_ACTION, battleObj);
    return damageVars;
}

void init_ai_attack_vars_sub_80F78C4(u32 panelX, u32 panelY, BattleObject *battleObj, AIAttackVars *aiVars) {
    start_attack_at_panel(panelX, panelY, battleObj, aiVars);
}

/* aiAttack_startAttack0CAtPanel_80F78C4(r0 = panel X, r1 = panel Y, r5 = battle object, r7 = AI vars) */
Next aiAttack_startAttack0CAtPanel_80F78C4(void) {
    AIAttackVars *damageVars = start_attack_at_panel(R0, R1, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_storeDamagePairFromTable_80F78FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_sub_80F78FA(u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { DAMAGE_TABLE_ENTRY_SIZE = 8 };

/* Look up the attack's damage and extra damage for the current AI version. */
AIAttackVars *store_ai_damage_pair(u32 index, BattleObject *battle_object) {
    u32 offset = index * DAMAGE_TABLE_ENTRY_SIZE;
    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_sub_80F78FA(A_byte_80F7934 + offset, battle_object);
    u32 extra_damage = call_battle_aiGetVersionedTableEntry_800FE12_sub_80F78FA(A_byte_80F7958 + offset, battle_object);

    /* AttackVars is stored as a byte array in AIData. */
    AIAttackVars *attack_vars = (AIAttackVars *)battle_object->AIDataPtr->AttackVars;
    attack_vars->DamageAndExtraDamage = damage | (extra_damage << 16);
    return attack_vars;
}

/* aiAttack_storeDamagePairFromTable_80F78FA(r0 = table index, r5 = battle object) -> r3 = attack vars pointer */
Next aiAttack_storeDamagePairFromTable_80F78FA(void) {
    R3 = (uintptr_t)store_ai_damage_pair(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiGetVersionedPair ── */
/*
 * battle_aiGetVersionedPair: Looks up two AI parameter halfwords via battle_aiGetVersionedTableEntry_800FE12
 * from one of three 8-byte table groups selected by r0 (0-2), and returns the second halfword packed into the
 * high 16 bits of r0 alongside the first.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F7970-080F79F0 THUMB, bn6f asm31.s:147866). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_aiGetVersionedPair_typed) */
static Next L_battle_aiGetVersionedPair(void) {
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
    /* 080F7970: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080F7972: mov r4, r0 */
    r4 = r0;
    /* 080F7974: ldr r1, off_80F7998 // =byte_80F79A4 */
    r1 = A_byte_80F79A4;
    /* 080F7976: mov r2, #8 */
    r2 = 8;
    /* 080F7978: mul r0, r2 */
    r0 = r0 * r2;
    /* 080F797A: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080F797C: bl battle_aiGetVersionedTableEntry_800FE12 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6) LR = (u32)0x80F7980 | 1u;
        CALL_LEAF(battle_aiGetVersionedTableEntry_800FE12, 0x80F7980);
        SYNC_CHECK(0x80F7980, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80F7980);
    }
    /* 080F7980: mov r6, r0 */
    r6 = r0;
    /* 080F7982: mov r0, r4 */
    r0 = r4;
    /* 080F7984: ldr r1, off_80F79BC // =byte_80F79C8 */
    r1 = A_byte_80F79C8;
    /* 080F7986: mov r2, #8 */
    r2 = 8;
    /* 080F7988: mul r0, r2 */
    r0 = r0 * r2;
    /* 080F798A: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080F798C: bl battle_aiGetVersionedTableEntry_800FE12 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6) LR = (u32)0x80F7990 | 1u;
        CALL_LEAF(battle_aiGetVersionedTableEntry_800FE12, 0x80F7990);
        SYNC_CHECK(0x80F7990, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80F7990);
    }
    /* 080F7990: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 080F7992: orr r0, r6 */
    r0 = r0 | r6;
    /* 080F7994: pop {r4,r6,pc} */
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
static void battle_aiGetVersionedPair_typed(u32 table_set_index, u32 a5) {
    R0 = table_set_index;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_aiGetVersionedPair);
    LR = return_address;
}

/*
 * battle_aiGetVersionedPair(r0 = table_set_index, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_aiGetVersionedPair(void) {
    battle_aiGetVersionedPair_typed(R0, R5);
    return DONE;
}

/* ── ai_attackStepDispatch_80F79F0 ── */
/* the handlers of off_80F7A04 (typed functions, called directly) */
void choose_attack_panel_ai_attackStepChoosePanel(BattleObject *object, AIAttackVars *attack);
CollisionPanelsResult advance_to_future_panel(BattleObject *object, AIAttackVars *attackVars);
ExitAttackResult ai_attack_step_sub_80F7A98(BattleObject *object, AIAttackVars *attackVars, u32 objectData);
/* AI attack step dispatcher (0x080F79F0).
 *
 * The AI attack vars hold a AttackStep byte that selects one of three
 * attack-step handlers through the table at off_80F7A04. The handler is
 * called with the selector as its argument, and its results stay in the
 * guest registers for the caller to read. */

/* Selectors of off_80F7A04 (a byte offset; the ROM words, in order: 0x080f7a11, 0x080f7a6d, 0x080f7a99). */
enum {
    RUN_AI_ATTACK_STEP_CHOOSE_PANEL = 0,
    RUN_AI_ATTACK_STEP_ADVANCE_FUTURE8 = 4,
    RUN_AI_ATTACK_TICK_WIND_UP_AND_ACTIVE_PHASE_80F7A98 = 8,
};

/* Read the attack selector from the AI vars and run the matching handler. */
static void run_ai_attack_sub_80F79F0(AIAttackVars *vars, BattleObject *object) {
    u32 selector = vars->AttackStep;
    /* The handler table at off_80F7A04 has no typed definition */
    switch (selector) {
    case RUN_AI_ATTACK_STEP_CHOOSE_PANEL:
        choose_attack_panel_ai_attackStepChoosePanel(object, vars);
        break;
    case RUN_AI_ATTACK_STEP_ADVANCE_FUTURE8:
        advance_to_future_panel(object, vars);
        break;
    case RUN_AI_ATTACK_TICK_WIND_UP_AND_ACTIVE_PHASE_80F7A98:
        ai_attack_step_sub_80F7A98(object, vars, 0);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf716b500) */
        break;
    }
}

/* ai_attackStepDispatch_80F79F0(r7 = AI attack vars; r5 = battle object).
 * The handler's results are already in the guest registers when it returns,
 * so the adapter reads only the vars pointer and writes nothing itself. */
Next ai_attackStepDispatch_80F79F0(void) {
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    run_ai_attack_sub_80F79F0(G(AIAttackVars, R7), G(BattleObject, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepChoosePanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Reserve the panel that the attack's panel chooser picks and start moving there; without one, the attack ends. */
void choose_attack_panel_ai_attackStepChoosePanel(BattleObject *object, AIAttackVars *attack) {
    if (object_can_move(object)) {
        const Rec_byte_80F7A5C *panelFlags = &byte_80F7A5C[object->Alliance];
        AiPanelPosition panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback,
                                                       panelFlags->unk_00, panelFlags->unk_04, object, attack);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object->CurAnim = CUR_ANIM_DESPAWN;
            attack->StepTimer = AI_ATTACK_STEP_TIMER_WINDUP_STEP;
            attack->StepAndInitFlag = AI_ATTACK_STEP_START;
            return;
        }
    }
    /* The object cannot move or no panel fits: leave the attack state. */
    attack->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

Next ai_attackStepChoosePanel(void) {
    choose_attack_panel_ai_attackStepChoosePanel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepAdvanceFuture8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackStepAdvanceFuture8(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackStepAdvanceFuture8(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

CollisionPanelsResult advance_to_future_panel(BattleObject *object, AIAttackVars *attackVars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0) {
        return panels;
    }

    /* Move onto the reserved panel and update the object's position. */
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 panelX = object->FuturePanelX;
    u8 panelY = object->FuturePanelY;
    object->PanelX = panelX;
    object->PanelY = panelY;

    call_object_removePanelReserve_ai_attackStepAdvanceFuture8(panelX, panelY, (uintptr_t)object);
    call_object_setCoordinatesFromPanels_ai_attackStepAdvanceFuture8(object);
    panels = update_collision_panels_object_updateCollisionPanels(object);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_PHASE_CHANGE;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    return panels;
}

Next ai_attackStepAdvanceFuture8(void) {
    CollisionPanelsResult panels = advance_to_future_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickWindUpAndActivePhase_80F7A98 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Flag 0x40 of the object's ObjectFlags1, cleared when the wind-up ends. */
enum { OBJECT_FLAG1_WINDUP_END_CLEAR = 0x40 };

/* Keep mask of an attack tick that leaves the caller's data words in place. */
#define KEEP_CALLER_DATA 0xFFFFFFFF

/* Advance one AI attack by a frame. Attack element 0 is the wind-up phase: when
 * its timer runs out, the object stops its current animation, clears the
 * wind-up flag, starts moving, and the attack moves to the default element with
 * the attack's full duration loaded. Any other element is the active phase: when
 * its timer runs out, the attack is exited.
 * The result has the form of an attack exit's result: without an exit, it keeps
 * the incoming object data word (the collision data address once the wind-up
 * ends) and leaves the caller's AI data word in place. */
ExitAttackResult ai_attack_step_sub_80F7A98(BattleObject *object, AIAttackVars *attackVars, u32 objectData) {
    ExitAttackResult unchanged = {objectData, 0, KEEP_CALLER_DATA, 0, 0};

    if (attackVars->StepInitialized == 0) {
        /* Wind-up phase */
        s32 timer = attackVars->StepTimer - 1;
        attackVars->StepTimer = timer;
        if (timer > 0) {
            return unchanged;
        }

        object->CurAnim = 0;
        clear_object_flags(OBJECT_FLAG1_WINDUP_END_CLEAR, object);
        SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

        attackVars->StepTimer = attackVars->AttackDuration;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;

        ExitAttackResult started = {(uintptr_t)moving.collisionData, 0, KEEP_CALLER_DATA, 0, 0};
        return started;
    } else {
        /* Active phase */
        s32 timer = attackVars->StepTimer - 1;
        attackVars->StepTimer = timer;
        if (timer > 0) {
            return unchanged;
        }

        return exit_attack_state_object_exitAttackState(object);
    }
}

Next aiAttack_tickWindUpAndActivePhase_80F7A98(void) {
    ExitAttackResult result = ai_attack_step_sub_80F7A98(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackState_80F7AD2 ── */
/* the handlers of off_80F7AE4 (typed functions, called directly) */
void attack_panel_step(BattleObject *obj, AIAttackVars *ai);
CollisionPanelsResult attack_step_tick(BattleObject *object, AIAttackVars *attack);
void finish_attack_step(BattleObject *object, AIAttackVars *attackVars, u32 collisionData);
void tick_attack_element(AIAttackVars *attack_vars);
void panel_attack_step_ai_panelAttackStep(u32 attackParam, BattleObject *object, AIAttackVars *vars);
ExitAttackResult tick_attack_element_timer(BattleObject *object, AIAttackVars *attackVars, u32 exit_scratch,
                                           u32 ai_data);
/* AI attack dispatcher (ai_dispatchAttackState_80F7AD2). The AttackStep byte of the AI attack vars is
 * used directly as a BYTE offset into the handler table at off_80F7AE4 (the stored values are
 * pre-multiplied by 4), selecting one of six attack handlers. The handler receives the selector and
 * its own address, with everything else as the dispatcher got it. The attack vars pointer is preserved
 * across the handler, even if the handler changes it. The handler's other results pass straight
 * through to the caller. */

/* Selectors of off_80F7AE4 (a byte offset; the ROM words, in order: 0x080f7afd, 0x080f7b71, 0x080f7b9d, 0x080f7bbf, 0x080f7bdf, 0x080f7c3b). */
enum {
    RUN_AI_ATTACK_PICK_FUTURE_PANEL_AND_START_MOVE_80F7AFC = 0,
    RUN_AI_ATTACK_STEP_TICK_AND_MOVE_TO_FUTURE_PANEL_80F7B70 = 4,
    RUN_AI_ATTACK_END_STEP = 8,
    RUN_AI_ATTACK_STEP_SETUP_TICK_80F7BBE = 12,
    RUN_AI_PANEL_ATTACK_STEP = 16,
    RUN_AI_TICK_ATTACK_STEP_TIMER = 20,
};

static void dispatch_ai_attack_sub_80F7AD2(AIAttackVars *vars, BattleObject *obj, AIAttackVars *ai, u32 attackParam) {
    u32 selector = vars->AttackStep;
    /* Table of handler addresses, the selector is a byte offset */

    switch (selector) {
    case RUN_AI_ATTACK_PICK_FUTURE_PANEL_AND_START_MOVE_80F7AFC:
        attack_panel_step(obj, ai);
        break;
    case RUN_AI_ATTACK_STEP_TICK_AND_MOVE_TO_FUTURE_PANEL_80F7B70:
        attack_step_tick(obj, ai);
        break;
    case RUN_AI_ATTACK_END_STEP:
        finish_attack_step(obj, ai, 0);
        break;
    case RUN_AI_ATTACK_STEP_SETUP_TICK_80F7BBE:
        tick_attack_element(ai);
        break;
    case RUN_AI_PANEL_ATTACK_STEP:
        panel_attack_step_ai_panelAttackStep(attackParam, obj, ai);
        break;
    case RUN_AI_TICK_ATTACK_STEP_TIMER:
        tick_attack_element_timer(obj, ai, 0, attackParam);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf716b500) */
        break;
    }
}

Next ai_dispatchAttackState_80F7AD2(void) {
    u32 vars = R7, saved_r4 = R4;

    dispatch_ai_attack_sub_80F7AD2(G(AIAttackVars, vars), G(BattleObject, R5), G(AIAttackVars, R7), R3);

    R7 = vars; /* pop {r7}: r7 is preserved across the dispatched handler */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickFuturePanelAndStartMove_80F7AFC ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Give up the attack: clear the success mark and leave the attack state. */
static void leave_attack(BattleObject *obj, AIAttackVars *ai) {
    ai->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

/* Pick the panel for the AI attack and, if it is not the current one, reserve it and start moving there.
 * The attack is given up when the object cannot move or no panel is found. */
void attack_panel_step(BattleObject *obj, AIAttackVars *ai) {
    if (!object_can_move(obj)) {
        leave_attack(obj, ai);
        return;
    }

    /* Panel flag requirements and exclusions for the object's alliance. */
    const Rec_byte_80F7B60 *panel_flags = &byte_80F7B60[obj->Alliance];
    AiPanelPosition choice = choose_ai_target_panel((uintptr_t)ai->TargetObjectPtr, ai->PanelChooseCallback,
                                                    panel_flags->unk_00, panel_flags->unk_04, obj, ai);
    u32 target_x = choice.x;
    u32 target_y = choice.y;

    if (target_x == 0) {
        leave_attack(obj, ai);
        return;
    }

    if (target_x == obj->PanelX && target_y == obj->PanelY) {
        /* Already on the chosen panel: no move needed. */
        ai->AttackSucceeded = 1;
        ai->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        return;
    }

    /* Reserve the new panel and start the move animation. */
    obj->FuturePanelX = target_x;
    obj->FuturePanelY = target_y;
    reserve_panel(target_x, target_y, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    obj->CurAnim = CUR_ANIM_DESPAWN;
    ai->StepTimer = AI_ATTACK_STEP_TIMER_WINDUP_STEP;
    ai->AttackSucceeded = 1;
    ai->StepAndInitFlag = AI_ATTACK_STEP_START;
}

Next aiAttack_pickFuturePanelAndStartMove_80F7AFC(void) {
    attack_panel_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepTickAndMoveToFuturePanel_80F7B70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_80F7B70(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80F7B70(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Tick the attack's step timer. While time remains, nothing else happens.
 * When the timer runs out, the object moves onto its reserved panel, plays
 * animation 3, refreshes its collision panels, and re-arms the timer and the
 * attack step (both to 8). */
CollisionPanelsResult attack_step_tick(BattleObject *object, AIAttackVars *attack) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* The timer is a 16-bit counter. The store keeps the low 16 bits, and the
     * expiry test is "result > 0" on the 32-bit difference. */
    s32 timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer > 0) {
        return panels;
    }

    /* Timer expired: switch to animation 3 and commit the future panel. */
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u32 panelX = object->FuturePanelX;
    u32 panelY = object->FuturePanelY;
    object->PanelX = panelX;
    object->PanelY = panelY;

    /* Release the panel reservation, snap the object to its panels,
     * then refresh the collision panels. */
    call_object_removePanelReserve_sub_80F7B70(panelX, panelY, (uintptr_t)object);
    call_object_setCoordinatesFromPanels_sub_80F7B70(object);
    panels = update_collision_panels_object_updateCollisionPanels(object);

    /* Re-arm the timer and the attack step. The attack step is a 16-bit write
     * at offset 0, which covers AttackStep (low byte) and StepInitialized (high
     * byte); write those two bytes in the same order. */
    attack->StepTimer = AI_ATTACK_STEP_TIMER_PHASE_CHANGE;
    attack->AttackStep = AI_ATTACK_STEP_NEXT_STEP & 0xFF;
    attack->StepInitialized = AI_ATTACK_STEP_NEXT_STEP >> 8;

    return panels;
}

/* aiAttack_stepTickAndMoveToFuturePanel_80F7B70(r5 = object, r7 = attack vars) -> r1, r3 as entered or as the callees leave them */
Next aiAttack_stepTickAndMoveToFuturePanel_80F7B70(void) {
    u32 object = R5;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = attack_step_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y, R4 = caller_r4;
    R5 = object;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackEndStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_attackEndStep(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackEndStep(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum { ATTACK_END_CLEAR_MASK = 0x40 };

void finish_attack_step(BattleObject *object, AIAttackVars *attackVars, u32 collisionData) {
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    /* Restore the idle animation and movement flags. */
    object->CurAnim = 0;
    call_object_clearFlag_ai_attackEndStep(ATTACK_END_CLEAR_MASK, object);
    collisionData = call_object_setFlag1_ai_attackEndStep(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
}

Next ai_attackEndStep(void) {
    finish_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_elementSetupTick_80F7BBE ── */
/* Advances the attack's element setup. If no element is set yet, choose element 4
 * and arm the step timer to 30. Otherwise count the timer down. Once the timer
 * is no longer positive (signed, so a timer already at 0 also fires), set the
 * attack step to 0x10. */
void tick_attack_element(AIAttackVars *attack_vars) {
    u8 element = attack_vars->StepInitialized;
    if (element == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        return;
    }

    /* The subtraction is 32-bit, so the timer is compared as a signed value. */
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    /* The original stores the step value as one 16-bit halfword at AttackStep:
     * the low byte goes to AttackStep and the high byte to StepInitialized. */
    attack_vars->AttackStep = AI_ATTACK_STEP_MOVE;
    attack_vars->StepInitialized = AI_ATTACK_STEP_MOVE >> 8;
}

/* aiAttack_elementSetupTick_80F7BBE(r7 = attack vars) -> nothing; r0 and the flags are clobbered. */
Next aiAttack_elementSetupTick_80F7BBE(void) {
    tick_attack_element(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_panelAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline void call_object_setCounterTime_ai_panelAttackStep(u32 value, BattleObject *obj) {
    set_counter_time(value, obj, 0);
}

BattleObject *spawn_attack_object_with_source(u32 panelX, u32 panelY, u32 element, u32 spawnParam3, u32 spawnParam4,
                                              u32 damageDisabler, BattleObject *sourceObj);

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_ai_panelAttackStep(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ai_panelAttackStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    PANEL_ATTACK_COUNTER_FRAMES = 12,   /* counter window opened by the windup */
    PANEL_ATTACK_RELEASE_EFFECT = 0x2A, /* effect shown at the attacker on release */
    PANEL_ATTACK_RELEASE_SOUND = 0x12D  /* sound played on release */
};

void panel_attack_step_ai_panelAttackStep(u32 attackParam, BattleObject *object, AIAttackVars *vars) {
    /* Start the windup and open the counter window. */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_DASH;
        call_object_setCounterTime_ai_panelAttackStep(PANEL_ATTACK_COUNTER_FRAMES, object);
        vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        return;
    }

    s32 framesLeft = vars->StepTimer - 1;
    vars->StepTimer = framesLeft;
    if (framesLeft > 0) {
        return;
    }

    /* Release the attack on the object's current panel. */
    object->CurAnim = CUR_ANIM_PANEL_WAIT;
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 element = vars->HitElementFlags;
    u32 tier = vars->AttackVariant;
    u32 damage = vars->DamageAndExtraDamage;
    spawn_attack_object_with_source(panelX, panelY, element, attackParam, tier, damage, object);

    /* Match the attack effect to the object's facing direction. */
    u32 flip = call_object_getFlip_ai_panelAttackStep(object);
    u32 effectParams = PANEL_ATTACK_RELEASE_EFFECT | (flip << 8);
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    spawn_effect_object_0(x, y, 0, effectParams);
    call_PlaySoundEffect_ai_panelAttackStep(PANEL_ATTACK_RELEASE_SOUND, y);

    vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
}

Next ai_panelAttackStep(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR6 = R6;
    panel_attack_step_ai_panelAttackStep(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_tickAttackElementTimer ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* One tick of an element-typed attack. The returned values are the incoming ones
 * while the attack runs, otherwise what ending the attack leaves behind. */
ExitAttackResult tick_attack_element_timer(BattleObject *object, AIAttackVars *attackVars, u32 exit_scratch,
                                           u32 ai_data) {
    /* Positional: scratch value first, AI data last; nothing from an exit in between. */
    ExitAttackResult result = {exit_scratch, 0, 0, 0, ai_data};

    if (attackVars->StepInitialized == 0) {
        /* Start the attack and load its full duration. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackDuration;
        return result;
    }

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return result;
    }

    /* Reset the animation when the attack expires. */
    object->CurAnim = 0;
    result = exit_attack_state_object_exitAttackState(object);
    result.ai_data = (ai_data & result.keep_mask) | result.ai_data;
    return result;
}

Next ai_tickAttackElementTimer(void) {
    ExitAttackResult result = tick_attack_element_timer(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackElement ── */
/* the handlers of off_80F7C70 (typed functions, called directly) */
void ai_choose_attack_panel(BattleObject *object, AIAttackVars *vars);
CollisionPanelsResult battle_commitPanelStep_impl(BattleObject *obj, AIAttackVars *attack);
void tick_attack_step_timer_sub_80F7D1C(BattleObject *battle_object, AIAttackVars *ai_vars);
void step_charge_attack(BattleObject *attacker, AIAttackVars *attack, u32 spawnZ);
attack_step_out advance_attack_step_sub_80F7DBA(BattleObject *obj, AIAttackVars *ai, u32 spawn_link, u32 spawn_element);
void charge_element_attack_step(AIAttackVars *attackVars);
void update_timed_attack(BattleObject *object, AIAttackVars *attack);
/* Selectors of off_80F7C70 (a byte offset; the ROM words, in order: 0x080f7c8d, 0x080f7cf1, 0x080f7d1d, 0x080f7d35, 0x080f7dbb, 0x080f7e31, 0x080f7e69). */
enum {
    RUN_AI_CHOOSE_ATTACK_PANEL = 0,
    RUN_BATTLE_COMMIT_PANEL_STEP = 4,
    RUN_AI_ATTACK_STEP_TIMER_END_STEP_80F7D1C = 8,
    RUN_AI_STEP_CHARGE_ATTACK = 12,
    RUN_AI_ATTACK_START_OR_TICK_STEP_PHASE_80F7DBA = 16,
    RUN_AI_CHARGE_ELEMENT_ATTACK_STEP = 20,
    RUN_AI_UPDATE_TIMED_ATTACK = 24,
};

static void dispatch_attack_step_ai_dispatchAttackElement(AIAttackVars *attackVars, BattleObject *object,
                                                          AIAttackVars *vars, u32 spawnZ) {
    /* AttackStep is a byte offset into the attack handler table. */
    u8 elementOffset = attackVars->AttackStep;

    switch (elementOffset) {
    case RUN_AI_CHOOSE_ATTACK_PANEL:
        ai_choose_attack_panel(object, vars);
        break;
    case RUN_BATTLE_COMMIT_PANEL_STEP:
        battle_commitPanelStep_impl(object, vars);
        break;
    case RUN_AI_ATTACK_STEP_TIMER_END_STEP_80F7D1C:
        tick_attack_step_timer_sub_80F7D1C(object, vars);
        break;
    case RUN_AI_STEP_CHARGE_ATTACK:
        step_charge_attack(object, vars, spawnZ);
        break;
    case RUN_AI_ATTACK_START_OR_TICK_STEP_PHASE_80F7DBA:
        advance_attack_step_sub_80F7DBA(object, vars, 0, spawnZ);
        break;
    case RUN_AI_CHARGE_ELEMENT_ATTACK_STEP:
        charge_element_attack_step(vars);
        break;
    case RUN_AI_UPDATE_TIMED_ATTACK:
        update_timed_attack(object, vars);
        break;
    default: /* out of domain: byte offset 28 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf716b500) */
        break;
    }
}

Next ai_dispatchAttackElement(void) {
    u32 attackVars = R7;
    dispatch_attack_step_ai_dispatchAttackElement(G(AIAttackVars, attackVars), G(BattleObject, R5), G(AIAttackVars, R7),
                                                  R3);
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── ai_chooseAttackPanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    FALLBACK_WAIT_FRAMES = 30, /* wait when no attack panel can be taken */
};

/* Cut the attack short: wait a while, then move on after a one-frame step. */
static void start_fallback_wait(AIAttackVars *vars) {
    vars->AttackDuration = FALLBACK_WAIT_FRAMES;
    vars->StepTimer = 1;
    vars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
}

/* AI attack step: pick a panel to attack from and start moving there.
 *
 * If the object can move, ask the AI's panel chooser for a panel. On success,
 * store it as the object's future panel, reserve it, set CANNOT_SLIDE and
 * start the step animation.
 *
 * If the object can't move, or the chooser declines, fall back to a short
 * wait. */
void ai_choose_attack_panel(BattleObject *object, AIAttackVars *vars) {
    if (!object_can_move(object)) {
        start_fallback_wait(vars);
        return;
    }

    /* The chooser's panel flag filters depend on the object's alliance. */
    const Rec_byte_80F7CE0 *filter = &byte_80F7CE0[object->Alliance];
    u32 required_flags = filter->unk_00;
    u32 excluded_flags = filter->unk_04;

    /* A returned column of 0 means the chooser declines. */
    AiPanelPosition panel = choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback,
                                                   required_flags, excluded_flags, object, vars);
    if (panel.x == 0) {
        start_fallback_wait(vars);
        return;
    }

    /* Claim the chosen panel and lock the object against sliding. */
    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    /* Begin the step animation and advance the attack to its start step. */
    object->CurAnim = CUR_ANIM_DESPAWN;
    vars->StepTimer = AI_ATTACK_STEP_TIMER_WINDUP_STEP;
    vars->AttackSucceeded = 1;
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* 0x080F7C8C: AI attack step for the current battle object and its attack variables. */
Next ai_chooseAttackPanel(void) {
    ai_choose_attack_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_commitPanelStep ── */
/* object_removePanelReserve returns a status that this part does not use. */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

void set_coordinates_from_panels(BattleObject *battleObject);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* battle_commitPanelStep (080F7CF0): when the panel-step timer runs out, commit the
 * object's future panel as its current panel, release its reservation, update its
 * coordinates and collision panels, then restart the timer and set the attack step. */
enum { PANEL_STEP_HOLD_FRAMES = 8, PANEL_STEP_ATTACK_STEP = 8 };

CollisionPanelsResult battle_commitPanelStep_impl(BattleObject *obj, AIAttackVars *attack) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* Count the step timer down; keep waiting while it is still positive. */
    s32 timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer > 0) {
        return panels;
    }

    /* Timer expired: move the object onto its future panel. */
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    u32 future_x = obj->FuturePanelX;
    u32 future_y = obj->FuturePanelY;
    obj->PanelX = future_x;
    obj->PanelY = future_y;

    remove_panel_reserve(future_x, future_y, (uintptr_t)obj);
    set_coordinates_from_panels(obj);
    panels = update_collision_panels_object_updateCollisionPanels(obj);

    /* Restart the step timer and set the attack step, clearing the attack element
     * that follows it. */
    attack->StepTimer = PANEL_STEP_HOLD_FRAMES;
    attack->AttackStep = PANEL_STEP_ATTACK_STEP;
    attack->StepInitialized = 0;

    return panels;
}

/* battle_commitPanelStep: inputs r5 r7 lr; outputs r1 r3, as the collision panel update leaves them */
Next battle_commitPanelStep(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = battle_commitPanelStep_impl(G(BattleObject, R5), G(AIAttackVars, R7));
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepTimerEndStep_80F7D1C ── */
/* Count down the attack's step timer. When the new value is not positive, end the
 * current step: stop the object's animation, restart the sub-step sequence, and set
 * the attack step to 0xC. The original writes the step id as one 16-bit value over
 * AttackStep (byte 0x00) and StepInitialized (byte 0x01), low byte first; the header
 * types AttackStep as u8, so both bytes are written here in the same order. */
void tick_attack_step_timer_sub_80F7D1C(BattleObject *battle_object, AIAttackVars *ai_vars) {
    s32 remaining_ticks = ai_vars->StepTimer - 1;
    u16 intro_step = AI_ATTACK_STEP_INTRO;

    ai_vars->StepTimer = remaining_ticks;
    if (remaining_ticks > 0) {
        return;
    }
    battle_object->CurAnim = 0;
    ai_vars->SubStepIndex = 0;
    ai_vars->AttackStep = intro_step & 0xFF;
    ai_vars->StepInitialized = intro_step >> 8;
}

/* aiAttack_stepTimerEndStep_80F7D1C(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_stepTimerEndStep_80F7D1C(void) {
    tick_attack_step_timer_sub_80F7D1C(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_stepChargeAttack ── */
u32 ai_attack_target_value(BattleObject *battleObject, AIAttackVars *attackVars);
PanelChildSpawn spawn_panel_child(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                  BattleObject *linkedObj, u32 *childSlot);
void highlight_attack_panels(BattleObject *object, AIAttackVars *attackVars);

enum {
    CHARGE_BASE_FRAMES = 0x24, /* step timer start, before the attack's own duration is added */
    CHARGE_END_FRAMES = 0x1B,  /* step timer value at which the charge ends */
    CHARGE_FLASH_BIT = 4       /* bit of the charge cycle count: panels flash while it is clear */
};

/* Enemy AI charge attack step: the first frame picks a target and starts the countdown,
 * later frames count it down while flashing the attack panels. */
void step_charge_attack(BattleObject *attacker, AIAttackVars *attack, u32 spawnZ) {
    if (attack->StepInitialized == 0) {
        /* Pick the target and start the charge countdown. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        u32 target = ai_attack_target_value(attacker, attack);
        attack->TargetPanelX = target;

        u32 duration = attack->TimerOrCycles;
        attack->StepTimer = CHARGE_BASE_FRAMES + duration;
        attack->ChargeCycles = 0;

        if (attack->SubStepIndex != 0) {
            return;
        }

        /* Create the linked panel object on the first substep. */
        u32 panelX = attacker->PanelX;
        u32 panelY = attacker->PanelY;
        u32 variant = attack->AttackVariant;
        u32 *childSlot = attack->ScratchWords;
        spawn_panel_child(panelX, panelY, target, spawnZ, variant, attacker, childSlot);
        attacker->CurAnim = CUR_ANIM_WAIT_TIMER;
        return;
    }

    /* Flash the attack panels in alternating four-frame intervals. */
    u32 timer = attack->StepTimer;
    if (timer >= CHARGE_END_FRAMES && timer <= CHARGE_END_FRAMES + attack->TimerOrCycles) {
        u32 cycles = attack->ChargeCycles + 1;
        attack->ChargeCycles = cycles;
        if ((cycles & CHARGE_FLASH_BIT) == 0) {
            highlight_attack_panels(attacker, attack);
        }
    }

    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;

    u32 chargeStart = CHARGE_END_FRAMES + attack->TimerOrCycles;
    if (remaining == chargeStart) {
        attacker->CurAnim = CUR_ANIM_COUNTDOWN;
    } else if (remaining == CHARGE_END_FRAMES) {
        /* Signal the linked object when the charge ends. */
        Rec_step_charge_attack_object *linkedObject = *(Rec_step_charge_attack_object **)attack->ScratchWords;
        if (linkedObject != NULL) {
            linkedObject->unk_0B = 1;
        }
    } else if (remaining <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    }
}

Next ai_stepChargeAttack(void) {
    u32 attack = R7;
    step_charge_attack(G(BattleObject, R5), G(AIAttackVars, attack), R3);
    R7 = attack;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startOrTickStepPhase_80F7DBA ── */
enum {
    ATTACK_COUNTER_TIME_aiAttack_startOrTickStepPhase_80F7DBA = 0x12, /* counter time set when the attack starts */
    ATTACK_START_SOUND_aiAttack_startOrTickStepPhase_80F7DBA = 0x189  /* sound effect played when the attack starts */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline u32 call_object_setCounterTime_sub_80F7DBA(u32 value, BattleObject *obj) {
    CounterResult result = set_counter_time(value, obj, 0);
    return (uintptr_t)result.ai_data;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80F7DBA(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

LinkedPanelSpawnOutcome spawn_linked_object_on_panel(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                     u32 spawn_params, BattleObject *source, u32 counter_disabler);
typedef struct {
    u32 x_or_link_flag;
    u32 element_or_alliance;
    u32 value;
} call_sub_80C6EE0_result;
/* generated wrapper: battle_spawnLinkedObjectOnPanel_80C6EE0 calls its typed function spawn_linked_object_on_panel directly (C values, no guest registers) */
static inline call_sub_80C6EE0_result call_sub_80C6EE0(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                       u32 spawn_params, BattleObject *source, u32 counter_disabler) {
    LinkedPanelSpawnOutcome result =
        spawn_linked_object_on_panel(panel_x, panel_y, element, spawn_z, spawn_params, source, counter_disabler);
    return (call_sub_80C6EE0_result){result.x_or_link_flag, result.element_or_alliance, (u32)(uintptr_t)result.source};
}

/* aiAttack_startOrTickStepPhase_80F7DBA: AI attack step. Runs one of two phases for the current attack:
 *   - StepInitialized == 0: start the attack (set the animation and counter time, play
 *     the sound, arm the step timer and spawn the linked object with the packed step
 *     parameters).
 *   - otherwise: count down the step timer; when it runs out, switch the animation,
 *     use up one boost and pick the next attack step from the boosts left.
 * The spawn results are only produced on the start path, so the count-down path
 * returns the values passed in unchanged. */

/* First phase: begin the attack. */
static attack_step_out start_attack_sub_80F7DBA(BattleObject *obj, AIAttackVars *ai) {
    ai->StepInitialized = AI_STEP_INITIALIZED;
    obj->CurAnim = CUR_ANIM_COLUMN_ATTACK;

    u32 sound_param =
        call_object_setCounterTime_sub_80F7DBA(ATTACK_COUNTER_TIME_aiAttack_startOrTickStepPhase_80F7DBA, obj);
    call_PlaySoundEffect_sub_80F7DBA(ATTACK_START_SOUND_aiAttack_startOrTickStepPhase_80F7DBA, sound_param);

    ai->SubStepIndex++;

    /* Step timer comes from a per-difficulty table, indexed by the difficulty tier. */
    u32 tier = ai->AttackVariant;
    u32 timer = dword_80F7E2C[tier];
    ai->StepTimer = timer;

    /* Pack tier, timer and target panel column into one argument word. */
    u32 target_panel_x_shifted = ai->TargetPanelX << 16;
    u32 packed = tier | (timer << 8) | target_panel_x_shifted;

    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 element = ai->HitElementFlags;
    u32 damage = ai->DamageAndExtraDamage;

    call_sub_80C6EE0_result placed =
        call_sub_80C6EE0(panel_x, panel_y, element, target_panel_x_shifted, packed, obj, damage);

    attack_step_out out = {placed.x_or_link_flag, placed.element_or_alliance};
    return out;
}

/* Later phase: count the step timer down; when it expires, advance the attack. */
static attack_step_out count_down_attack(BattleObject *obj, AIAttackVars *ai, u32 spawn_link, u32 spawn_element) {
    attack_step_out out = {spawn_link, spawn_element};

    s32 remaining = ai->StepTimer - 1;
    ai->StepTimer = remaining;
    if (remaining > 0) {
        return out;
    }

    obj->CurAnim = CUR_ANIM_COUNTDOWN;

    u32 boost = ai->AttackBoost2 - 1;
    ai->AttackBoost2 = boost;
    if (boost == 0) {
        ai->StepAndInitFlag = AI_ATTACK_STEP_HIT;
    } else {
        ai->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    }

    return out;
}

attack_step_out advance_attack_step_sub_80F7DBA(BattleObject *obj, AIAttackVars *ai, u32 spawn_link,
                                                u32 spawn_element) {
    if (ai->StepInitialized == 0) {
        return start_attack_sub_80F7DBA(obj, ai);
    }
    return count_down_attack(obj, ai, spawn_link, spawn_element);
}

Next aiAttack_startOrTickStepPhase_80F7DBA(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    attack_step_out out = advance_attack_step_sub_80F7DBA(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_chargeElementAttackStep ── */
/* The word the attack's scratch variable points to; layout as this function uses it. */

/* Wind-up step of an enemy attack: the first call starts the charge, later calls
 * count it down and move the attack on once it expires. */
void charge_element_attack_step(AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* Start charging for the duration set by the AI difficulty tier. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        u8 tier = attackVars->AttackVariant;
        attackVars->StepTimer = dword_80F7E64[tier];

        BattleObject **slot = attackVars->ScratchObjects;
        BattleObject *linkedObject = (*slot);
        if (linkedObject != NULL) {
            linkedObject->PhaseInitialized = 1; /* mark the linked object's phase as initialized */
        }
        return;
    }

    /* Advance to the next attack step when the charge expires. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }
}

Next ai_chargeElementAttackStep(void) {
    charge_element_attack_step(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_updateTimedAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_updateTimedAttack(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_updateTimedAttack(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    ATTACK_START_CLEARED_FLAGS_ai_updateTimedAttack = 0x40, /* object flag bit dropped when the attack starts */
    LINKED_OBJECT_ATTACK_STARTED = 2                        /* signal written to the linked object */
};

/* The slot the attack's scratch word points at; layout as this function uses it. */

/* Start the timed attack on the first run, then count its timer down and leave the attack state when it expires. */
void update_timed_attack(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        /* Start the attack and mark the object as moving. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        call_object_clearFlag_ai_updateTimedAttack(ATTACK_START_CLEARED_FLAGS_ai_updateTimedAttack, object);
        call_object_setFlag1_ai_updateTimedAttack(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

        object->CurAnim = 0;
        attack->StepTimer = attack->AttackDuration;

        /* Signal the linked object if it still exists. */
        BattleObject **link = attack->ScratchObjects;
        BattleObject *linkedObject = (*link);
        if (linkedObject != NULL) {
            linkedObject->PhaseInitialized = LINKED_OBJECT_ATTACK_STARTED;
        }
        return;
    }

    /* End the attack when the countdown reaches or passes zero. */
    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining <= 0) {
        exit_attack_state_object_exitAttackState(object);
    }
}

Next ai_updateTimedAttack(void) {
    update_timed_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchStep_80F7EA6 ── */
void tick_select_panel(BattleObject *obj, AIAttackVars *attack, u32 highlight_result_y);
void try_claim_target_panel(BattleObject *object, AIAttackVars *attack);
CollisionPanelsResult advance_attack_step_sub_80F7F7C(BattleObject *obj, AIAttackVars *attack_vars,
                                                      u32 previous_collision_address);
void update_attack_step_timer_sub_80F7FA2(AIAttackVars *attack_vars);
void ai_attack_tick_battle_aiAttackFormationTick_80F7FC2(BattleObject *battle_obj, AIAttackVars *vars);
void ai_attack_step_sub_80F8014(BattleObject *battleObj, AIAttackVars *attackVars);
u32 ai_attack_step_sub_80F803E(BattleObject *obj, AIAttackVars *ai_vars, u32 unchanged_value,
                               CollisionPanelsResult *panels);
ExitAttackResult ai_attack_step_sub_80F8094(BattleObject *obj, AIAttackVars *vars);

/* AttackStep values (byte offsets into the handler table) */
enum {
    FORMATION_ATTACK_SELECT = 0,
    FORMATION_ATTACK_CLAIM = 4,
    FORMATION_ATTACK_SNAP = 8,
    FORMATION_ATTACK_TIMER = 0xC,
    FORMATION_ATTACK_TICK = 0x10,
    FORMATION_ATTACK_HIT = 0x14,
    FORMATION_ATTACK_MOVE = 0x18,
    FORMATION_ATTACK_DURATION = 0x1C
};

/* Runs the current step of an attack in formation. */
static void dispatch_formation_attack_step(BattleObject *object, AIAttackVars *vars) {
    switch (vars->AttackStep) {
    case FORMATION_ATTACK_SELECT:
        tick_select_panel(object, vars, 0);
        break;
    case FORMATION_ATTACK_CLAIM:
        try_claim_target_panel(object, vars);
        break;
    case FORMATION_ATTACK_SNAP:
        advance_attack_step_sub_80F7F7C(object, vars, 0);
        break;
    case FORMATION_ATTACK_TIMER:
        update_attack_step_timer_sub_80F7FA2(vars);
        break;
    case FORMATION_ATTACK_TICK:
        ai_attack_tick_battle_aiAttackFormationTick_80F7FC2(object, vars);
        break;
    case FORMATION_ATTACK_HIT:
        ai_attack_step_sub_80F8014(object, vars);
        break;
    case FORMATION_ATTACK_MOVE: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        ai_attack_step_sub_80F803E(object, vars, 0, &panels);
        break;
    }
    case FORMATION_ATTACK_DURATION:
        ai_attack_step_sub_80F8094(object, vars);
        break;
    default: /* past the handler table */
        break;
    }
}

/* ai_attackDispatchStep_80F7EA6(r5 = battle object), r7 = AI attack vars */
Next ai_attackDispatchStep_80F7EA6(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    dispatch_formation_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_selectPanelTick_80F7ED8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_sub_80F7ED8(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

enum { SELECT_PANEL_BLINK_BIT = 0x4, SELECT_PANEL_MOVE_FRAMES_LEFT = 30 };

/* Advance the AI panel-selection highlight sequence by one frame. */
void tick_select_panel(BattleObject *obj, AIAttackVars *attack, u32 highlight_result_y) {
    if (attack->StepInitialized == 0) {
        /* Start the selection sequence. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_STEP_BACK;
        attack->StepTimer = AI_ATTACK_STEP_TIMER_SELECT_PANEL;
        attack->ChargeCycles = 0;
        return;
    }

    /* Alternate four frames of highlighting with four frames off. */
    u16 cycles = ++attack->ChargeCycles;
    if ((cycles & SELECT_PANEL_BLINK_BIT) == 0) {
        u8 panel_x = attack->TargetPanelX;
        u8 panel_y = attack->TargetPanelY;
        highlight_result_y = call_object_highlightPanel_sub_80F7ED8(panel_x, panel_y);
    }

    /* Begin moving before the selection timer expires. */
    u32 timer = attack->StepTimer - 1;
    attack->StepTimer = timer;

    if (timer == SELECT_PANEL_MOVE_FRAMES_LEFT) {
        obj->CurAnim = CUR_ANIM_PANEL_MOVE;
    } else if ((s32)timer <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
}

Next aiAttack_selectPanelTick_80F7ED8(void) {
    tick_select_panel(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackTryClaimTargetPanel ── */
enum { FALLBACK_ATTACK_DURATION = 30 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool object_can_move(BattleObject *object);
typedef struct {
    u32 value;
    bool z;
} call_object_canMove_result_ai_attackTryClaimTargetPanel;
/* generated wrapper: object_canMove calls its typed function object_can_move directly (C values, no guest registers) */
static inline call_object_canMove_result_ai_attackTryClaimTargetPanel call_object_canMove_ai_attackTryClaimTargetPanel(
    BattleObject *object) {
    bool result = object_can_move(object);
    return (call_object_canMove_result_ai_attackTryClaimTargetPanel){0x5040, result == 0};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_ai_attackTryClaimTargetPanel(u32 panel_x, u32 panel_y,
                                                                         ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackTryClaimTargetPanel(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

/* Reserve both panels and prevent sliding while the attack moves. */
void try_claim_target_panel(BattleObject *object, AIAttackVars *attack) {
    call_object_canMove_result_ai_attackTryClaimTargetPanel movement =
        call_object_canMove_ai_attackTryClaimTargetPanel(object);

    if (!movement.z) {
        u32 targetX = attack->TargetPanelX;
        u32 targetY = attack->TargetPanelY;
        u32 required = dword_80F7F74;
        u32 forbidden = dword_80F7F78;

        if (check_panel_flags(targetX, targetY, required, forbidden).result) {
            call_object_reservePanel_ai_attackTryClaimTargetPanel(targetX, targetY, (ObjectHeader *)object);

            /* Keep the current panel reserved as the return position. */
            u32 currentX = object->PanelX;
            u32 currentY = object->PanelY;
            object->FuturePanelX = currentX;
            object->FuturePanelY = currentY;
            call_object_reservePanel_ai_attackTryClaimTargetPanel(currentX, currentY, (ObjectHeader *)object);

            call_object_setFlag1_ai_attackTryClaimTargetPanel(OBJECT_FLAGS_CANNOT_SLIDE, object);
            attack->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
            attack->AttackSucceeded = 1;
            attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
            return;
        }
    }

    /* Fall back to the stationary attack when movement fails. */
    attack->AttackDuration = FALLBACK_ATTACK_DURATION;
    attack->StepTimer = 1;
    attack->StepAndInitFlag = AI_ATTACK_STEP_PANEL_MOVE;
}

Next ai_attackTryClaimTargetPanel(void) {
    try_claim_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickStepSnapToPanel_80F7F7C ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

/* Typed interface of object_setCoordinatesFromPanels: recomputes the object's
 * pixel position from its panel grid coordinates. */
void set_coordinates_from_panels(BattleObject *battleObject);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum {
    ATTACK_STEP_COUNTER_TIME = 0x18, /* counter time re-armed when the attack step ends */
    SNAP_ATTACK_STEP = 0x0C          /* attack step set once the object is on the target panel */
};

/* Counts down the attack's step timer and does nothing more while it is still
 * above 0 after the decrement. When it runs out, re-arms the counter, snaps the
 * object onto the target panel, refreshes its collision panels and sets the hit
 * element. */
CollisionPanelsResult advance_attack_step_sub_80F7F7C(BattleObject *obj, AIAttackVars *attack_vars,
                                                      u32 previous_collision_address) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* The timer is decremented in 32 bits and the step continues while the
     * result is still above 0, so it ends when the stored timer was 1 or less. */
    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    if (remaining > 0) {
        return panels;
    }

    set_counter_time(ATTACK_STEP_COUNTER_TIME, obj, previous_collision_address);

    u8 target_x = attack_vars->TargetPanelX;
    u8 target_y = attack_vars->TargetPanelY;
    obj->PanelX = target_x;
    obj->PanelY = target_y;

    set_coordinates_from_panels(obj);
    panels = update_collision_panels_object_updateCollisionPanels(obj);

    /* The original stored a 16-bit value across AttackStep (low byte) and
     * StepInitialized (high byte), in that order. */
    attack_vars->AttackStep = SNAP_ATTACK_STEP;
    attack_vars->StepInitialized = 0;

    return panels;
}

/* aiAttack_tickStepSnapToPanel_80F7F7C(r5 = object, r7 = attack variables) */
Next aiAttack_tickStepSnapToPanel_80F7F7C(void) {
    u32 return_addr = LR, object = R5, caller_r4 = R4, caller_r6 = R6;
    CollisionPanelsResult panels = advance_attack_step_sub_80F7F7C(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R1 = (R1 & ~panels.done_mask) | panels.delta_y, R3 = (R3 & ~panels.done_mask) | panels.old_y;
    R4 = caller_r4;
    R5 = object;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startOrTickAttackTimer_80F7FA2 ── */
/* Counts down the attack step timer. When the timer is zero, starts the
 * attack step: sets the element to 4 and the timer to 20. Otherwise it
 * ticks the timer down, and once the timer runs out it sets the hit
 * element to 0x10. */
void update_attack_step_timer_sub_80F7FA2(AIAttackVars *attack_vars) {
    u8 element = attack_vars->StepInitialized;

    if (element == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        return;
    }

    u16 timer = attack_vars->StepTimer;
    u16 remaining = timer - 1;
    attack_vars->StepTimer = remaining;

    /* Still counting: more than one tick left. A zero timer wraps to 0xFFFF
     * in the store above and counts as run out, as before. */
    if (timer > 1) {
        return;
    }

    /* The original stores a 16-bit value at AttackStep, which also clears the
     * StepInitialized byte after it. Written as two byte stores in the same order. */
    attack_vars->AttackStep = AI_ATTACK_STEP_MOVE;
    attack_vars->StepInitialized = 0;
}

/* aiAttack_startOrTickAttackTimer_80F7FA2(r7 = attack vars) */
Next aiAttack_startOrTickAttackTimer_80F7FA2(void) {
    update_attack_step_timer_sub_80F7FA2(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackFormationTick_80F7FC2 ── */
void spawn_linked_object_sub_80C92CC(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                     BattleObject *parent, u32 damage);

enum {
    /* each attack boost level adds this many base durations to the step timer */
    BASE_DURATIONS_PER_BOOST = 4
};

/* One tick of the AI attack formation timer.
 * First call (StepInitialized == 0): marks the attack as set up, spawns the linked formation child
 * object with the tier and boost parameters, and computes the step timer.
 * Later calls: counts the timer down; when it expires, moves the attack on to its hit phase. */
void ai_attack_tick_battle_aiAttackFormationTick_80F7FC2(BattleObject *battle_obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;

        /* Gather formation parameters. */
        u32 panel_x = battle_obj->PanelX;
        u32 panel_y = battle_obj->PanelY;
        u32 hit_element_flags = vars->HitElementFlags;
        u32 tier = vars->AttackVariant;
        u32 base_duration = dword_80F8010[tier];
        u32 boost = vars->AttackBoost2;

        /* The child gets the boost on its own, and packed with the tier and base duration. */
        u32 boost_param = boost << 8;
        u32 formation_params = tier | (base_duration << 16) | boost_param;

        spawn_linked_object_sub_80C92CC(panel_x, panel_y, hit_element_flags, boost_param, formation_params, battle_obj,
                                        vars->DamageAndExtraDamage);

        /* Step timer = base duration * (1 + 4 * boost); the tier and boost are read again. */
        u32 timer_base = dword_80F8010[vars->AttackVariant];
        u32 timer = BASE_DURATIONS_PER_BOOST * timer_base * vars->AttackBoost2 + timer_base;

        vars->StepTimer = timer;

        return;
    }

    /* Count the step timer down; the expiry test is signed, so a timer of 0 also expires. */
    s32 remaining = vars->StepTimer - 1;
    vars->StepTimer = remaining;

    if (remaining <= 0) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    }
}

Next battle_aiAttackFormationTick_80F7FC2(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    ai_attack_tick_battle_aiAttackFormationTick_80F7FC2(G(BattleObject, object), G(AIAttackVars, R7));
    R4 = saved_r4, R6 = saved_r6;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runTimedHitStep_80F8014 ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Per-frame step of the AI attack state machine. battleObj: the battle object. attackVars: the AI
 * attack variables. First call (StepInitialized == 0): set the element to the default, switch the object
 * to the despawn anim, block sliding, and start the windup step timer. Later calls: count the timer
 * down. When it reaches zero (or goes below), set the hit step values. */
void ai_attack_step_sub_80F8014(BattleObject *battleObj, AIAttackVars *attackVars) {
    s32 remaining;

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_DESPAWN;
        object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battleObj);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WINDUP_STEP;
        return;
    }

    /* The timer is a u16. The signed test is on the 32-bit result, so a timer at 0
     * becomes -1 and triggers the hit. */
    remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    /* The hit step halfword covers AttackStep (low byte) and StepInitialized (high byte),
     * so both bytes are written here, in order. */
    attackVars->AttackStep = AI_ATTACK_STEP_HIT & 0xFF;
    attackVars->StepInitialized = AI_ATTACK_STEP_HIT >> 8;
}

/* Adapter: reads the battle object and the AI attack variables from the guest registers,
 * runs one step, and returns. */
Next aiAttack_runTimedHitStep_80F8014(void) {
    ai_attack_step_sub_80F8014(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiStepPanelMove_80F803E ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    MOVE_START_CLEARED_FLAG = 0x40 /* collision flag dropped as the panel move begins */
};

/* AI attack step handler for a battle object.
 * On first entry (StepInitialized == 0) it starts a panel move: mark the element
 * as active, switch animation, release the panel reservation at the old
 * coords, commit the future panel as the current one, release the reservation
 * there, recompute screen position and collision, then toggle flags and seed
 * the step timer.
 * On later entries it ticks the step timer down and, once it expires, advances
 * to the next step.
 * Returns the collision data from the last flag clear when the move starts,
 * else unchanged_value as passed in. */
u32 ai_attack_step_sub_80F803E(BattleObject *obj, AIAttackVars *ai_vars, u32 unchanged_value,
                               CollisionPanelsResult *panels) {
    if (ai_vars->StepInitialized != 0) {
        /* Tick down the per-step cooldown */
        s32 timer = ai_vars->StepTimer - 1;
        ai_vars->StepTimer = timer;
        if (timer <= 0) {
            /* Cooldown expired: advance to hit-state element */
            ai_vars->StepAndInitFlag = AI_ATTACK_STEP_PANEL_MOVE;
        }
        return unchanged_value;
    }

    /* First entry: begin the panel move */
    ai_vars->StepInitialized = AI_STEP_INITIALIZED;
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;

    /* Release reservation at the current panel */
    remove_panel_reserve(obj->PanelX, obj->PanelY, (uintptr_t)obj);

    /* Commit future-panel coords and release reservation at the new panel */
    obj->PanelX = obj->FuturePanelX;
    obj->PanelY = obj->FuturePanelY;

    remove_panel_reserve(obj->PanelX, obj->PanelY, (uintptr_t)obj);

    /* Recompute screen-space position and collision data */
    set_coordinates_from_panels(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);

    /* Clear movement-pending flag, set "currently moving", clear another flag */
    clear_object_flags(MOVE_START_CLEARED_FLAG, obj);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    u32 collision_data = clear_object_flags(1u << 0x16, obj).collision_data;

    /* Seed the step timer for subsequent ticks */
    ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_PHASE_CHANGE;
    return collision_data;
}

Next battle_aiStepPanelMove_80F803E(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = ai_attack_step_sub_80F803E(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_countDurationAndExit_80F8094 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* AI attack-step timer. On the first step (StepInitialized == 0), latch element 4,
 * clear the animation, and load the attack's duration into the step timer.
 * Otherwise count the timer down, and once it runs out, leave the attack state. */
ExitAttackResult ai_attack_step_sub_80F8094(BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;
        vars->StepTimer = vars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    /* Signed compare: the timer is a 16-bit value that may go to -1 when it is 0. */
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer > 0) {
        return ATTACK_GOES_ON;
    }

    return exit_attack_state_object_exitAttackState(obj);
}

Next aiAttack_countDurationAndExit_80F8094(void) {
    ExitAttackResult result = ai_attack_step_sub_80F8094(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── object_pickRandomAdjacentPanel ── */
/* The four panels adjacent to the object are tried, and each can end up in a candidate list. */
enum {
    NEIGHBOUR_COUNT_object_pickRandomAdjacentPanel = 4,
    PANEL_ROW_SHIFT_object_pickRandomAdjacentPanel = 4, /* a candidate is packed as row << 4 | column */
    PANEL_COLUMN_MASK_object_pickRandomAdjacentPanel = 7
};

PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PositiveRngResult step_positive_rng(void);

typedef struct {
    u32 column;
    u32 row;
    u32 quotient_or_panel_index; /* quotient of the random draw, or the last checked panel index if nothing was drawn */
} PickedPanel_object_pickRandomAdjacentPanel;

/* Split a packed candidate back into its column and row. */
static PickedPanel_object_pickRandomAdjacentPanel unpack_candidate(u32 candidate, u32 quotient) {
    return (PickedPanel_object_pickRandomAdjacentPanel){candidate & PANEL_COLUMN_MASK_object_pickRandomAdjacentPanel,
                                                        candidate >> PANEL_ROW_SHIFT_object_pickRandomAdjacentPanel,
                                                        quotient};
}

/* Pick one of the four panels adjacent to the battle object obj.
 * Each neighbour is tested against the wanted-set / wanted-clear panel flags;
 * valid ones are packed into one of two lists: same row as the target's row,
 * or a different row.
 * A random entry is drawn from the off-row list first, falling back to the
 * same-row list; with no candidates at all the column is 0 and the row is
 * the last one tested. */
static PickedPanel_object_pickRandomAdjacentPanel pick_random_adjacent_panel(BattleObject *target, u32 wanted_set,
                                                                             u32 wanted_clear, BattleObject *obj) {
    u8 off_row_list[NEIGHBOUR_COUNT_object_pickRandomAdjacentPanel];
    u8 same_row_list[NEIGHBOUR_COUNT_object_pickRandomAdjacentPanel];
    u32 off_row_count = 0;
    u32 same_row_count = 0;
    u32 last_row = 0; /* last adjacent row tested */
    u32 checked_index = wanted_clear;

    /* (delta-x, delta-y) pairs in up / down / left / right order */
    const Rec_byte_80F81B8 *neighbour_offsets = &byte_80F81B8;

    for (u32 dir = 0; dir < NEIGHBOUR_COUNT_object_pickRandomAdjacentPanel; dir++) {
        u32 column = obj->PanelX + neighbour_offsets[dir].unk_00;
        last_row = obj->PanelY + neighbour_offsets[dir].unk_01;

        checked_index = wanted_clear;
        PanelTest test = test_panel_with_checked_index(column, last_row, wanted_set, wanted_clear, &checked_index);
        if (test.check.result == 0) {
            continue; /* panel does not match */
        }

        u32 target_row = target->PanelY;
        u32 candidate = column | (last_row << PANEL_ROW_SHIFT_object_pickRandomAdjacentPanel);

        if (last_row == target_row) {
            same_row_list[same_row_count] = candidate;
            same_row_count++;
        } else {
            off_row_list[off_row_count] = candidate;
            off_row_count++;
        }
    }

    if (off_row_count != 0) {
        BiosDivision draw = bios_divide(step_positive_rng().value, off_row_count);
        return unpack_candidate(off_row_list[draw.remainder], draw.magnitude);
    } else if (same_row_count != 0) {
        BiosDivision draw = bios_divide(step_positive_rng().value, same_row_count);
        return unpack_candidate(same_row_list[draw.remainder], draw.magnitude);
    }

    return (PickedPanel_object_pickRandomAdjacentPanel){0, last_row, checked_index};
}

/* object_pickRandomAdjacentPanel(r0 = target battle object,
 *                                r2 r3 = panel flags wanted set / clear, r5 = battle object)
 *                            -> r0 = panel column, r1 = panel row,
 *                               r3 = draw quotient or last checked panel index */
Next object_pickRandomAdjacentPanel(void) {
    PickedPanel_object_pickRandomAdjacentPanel panel =
        pick_random_adjacent_panel(G(BattleObject, R0), R2, R3, G(BattleObject, R5));
    R0 = panel.column;
    R1 = panel.row;
    R3 = panel.quotient_or_panel_index;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelTwoOrThreeColumnsBack_80F81C0 ── */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);

enum {
    NEAREST_COLUMNS_BACK = 2,
    FARTHEST_COLUMNS_BACK = 3,
    PANEL_X_MASK_battle_pickRandomPanelTwoOrThreeColumnsBack_80F81C0 =
        7 /* a list entry packs x in the low nibble, y in the high nibble */
};

typedef struct {
    u32 x;
    u32 y;
    u32 quotient_or_forbidden; /* quotient of the random draw, or the forbidden mask if there is no panel */
} PanelPick_sub_80F81C0;

/* Pick a random panel behind the object: the candidates are two and three columns back from the
 * enemy direction, in the object's row. If neither passes the panel check, pick from all other
 * panels that pass the filter. Returns (0, 0) if there is no panel at all. */
static PanelPick_sub_80F81C0 pick_random_panel_sub_80F81C0(BattleObject *origin, u32 required, u32 forbidden,
                                                           BattleObject *attacker, u8 *panel_list) {
    u32 panel_x = origin->PanelX;
    u32 panel_y = origin->PanelY;
    u32 count = 0;
    PanelPick_sub_80F81C0 pick;

    for (u32 distance = NEAREST_COLUMNS_BACK; distance <= FARTHEST_COLUMNS_BACK; distance++) {
        u32 direction = get_alliance_direction_object_getEnemyDirection(attacker).direction;
        u32 candidate_x = panel_x - direction * distance;
        u32 checked_index = forbidden;
        PanelTest test = test_panel_with_checked_index(candidate_x, panel_y, required, forbidden, &checked_index);

        if (test.check.result != 0) {
            panel_list[count] = candidate_x | (panel_y << 4);
            count++;
        }
    }

    if (count == 0) {
        count = get_other_panels_filtered(required, forbidden, attacker, panel_list);
        if (count == 0) {
            pick.x = 0;
            pick.y = 0;
            pick.quotient_or_forbidden = forbidden;
            return pick;
        }
    }

    BiosDivision draw = bios_divide(step_positive_rng().value, count);
    u32 panel = panel_list[draw.remainder];

    pick.x = panel & PANEL_X_MASK_battle_pickRandomPanelTwoOrThreeColumnsBack_80F81C0;
    pick.y = panel >> 4;
    pick.quotient_or_forbidden = draw.magnitude;
    return pick;
}

/* battle_pickRandomPanelTwoOrThreeColumnsBack_80F81C0(r0 = object, r2 = required flags, r3 = forbidden flags, r5) -> r0 = x, r1 = y */
Next battle_pickRandomPanelTwoOrThreeColumnsBack_80F81C0(void) {
    /* register form: the panel list is a byte buffer in this function's stack frame (0x10 bytes
     * into the 0x28 below the 0x10 of pushed registers), and its guest address is passed to a
     * callee. */
    u32 saved_r4 = R4, saved_r7 = R7;
    SP -= 0x38;
    PanelPick_sub_80F81C0 pick =
        pick_random_panel_sub_80F81C0(G(BattleObject, R0), R2, R3, G(BattleObject, R5), G(u8, SP + 0x10));
    SP += 0x38;
    R0 = pick.x;
    R1 = pick.y;
    R3 = pick.quotient_or_forbidden;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pickPanel_80F8256 ── */
PanelColumnScan scan_panel_column_with_object_get_panel_data_offset_address(u32 object, u8 *panel_id_list,
                                                                            u32 wanted_set, u32 wanted_clear,
                                                                            u32 *object_get_panel_data_offset_address,
                                                                            u32 *checked_index_value);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);

/* Choose the object's home panel, in the middle row of its side, if it passes the flags, or else a random panel of the
 * same column. Column 0: none passes. */
static PickedPanelWithValue pick_home_panel(u32 required, u32 forbidden, BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    PanelDelta home = home_panels[object->Alliance];
    u32 checked_index = 0;
    if (test_panel_with_checked_index(home.column, home.row, required, forbidden, &checked_index).check.result != 0) {
        return (PickedPanelWithValue){home.column, home.row, checked_index};
    }
    u32 lookup_address;
    PanelColumnScan scan = scan_panel_column_with_object_get_panel_data_offset_address(
        home.column, panels, required, forbidden, &lookup_address, &checked_index);
    if (scan.count == 0) {
        return (PickedPanelWithValue){0, scan.last_row_value, checked_index};
    }
    return pick_listed_panel(panels, scan.count);
}

/* battle_pickPanel_80F8256(r2, r3 = panel flags, r5 = battle object) -> r0 = column, r1 = row, r3 */
Next battle_pickPanel_80F8256(void) {
    PickedPanelWithValue pick = pick_home_panel(R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── ai_highlightAttackPanels ── */
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);
FrontDirection front_direction_of(BattleObject *obj);
highlight_result highlight_panel(u32 panel, u32 arg1);

enum {
    TARGET_COLUMN_SHAPE = 4, /* panel region shape highlighted at the target column */
    PATH_DISTANCE_END = 6    /* the path covers at most the five panels ahead */
};

/* Highlight the target column and the panels leading to it. */
void highlight_attack_panels(BattleObject *object, AIAttackVars *attackVars) {
    u32 targetX = attackVars->TargetPanelX;
    u32 panelY = object->PanelY;
    u16 allianceAndFlip = object->AllianceAndDirectionFlip;

    /* Highlight the attack region at the target column. */
    highlight_panel_region(targetX, panelY, TARGET_COLUMN_SHAPE, allianceAndFlip);

    /* Highlight up to five panels ahead, stopping before the target. */
    u32 direction = front_direction_of(object).facing_multiplier;
    for (u32 distance = 1; distance < PATH_DISTANCE_END; ++distance) {
        u32 panelX = object->PanelX + distance * direction;
        if (panelX == attackVars->TargetPanelX) {
            break;
        }

        highlight_panel(panelX, object->PanelY);
    }
}

Next ai_highlightAttackPanels(void) {
    highlight_attack_panels(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickTargetPanelValue_80F82E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80F82E2(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum { LEFTMOST_PANEL_X = 1, RIGHTMOST_PANEL_X = 6 };

/* Aim at the target's column if it is ahead, otherwise use the far edge
 * of the battlefield for the attacker's alliance. */
u32 ai_attack_target_value(BattleObject *battleObject, AIAttackVars *attackVars) {
    u32 frontDirection = call_object_getFrontDirection_sub_80F82E2(battleObject);
    BattleObject *targetObject = attackVars->TargetObjectPtr;
    u32 targetPanel = targetObject->PanelX;
    u32 offset = battleObject->PanelX + frontDirection - targetPanel;
    s32 facingOffset = frontDirection * offset;

    if (facingOffset <= 0) {
        return targetPanel;
    }
    if (battleObject->Alliance == 0) {
        return RIGHTMOST_PANEL_X;
    }
    return LEFTMOST_PANEL_X;
}

/* aiAttack_pickTargetPanelValue_80F82E2(r5 = battle object, r7 = AI attack vars) -> r0, r2 */
Next aiAttack_pickTargetPanelValue_80F82E2(void) {
    R0 = ai_attack_target_value(G(BattleObject, R5), G(AIAttackVars, R7));
    R2 = R0;
    RETURN_TO_CALLER();
}
