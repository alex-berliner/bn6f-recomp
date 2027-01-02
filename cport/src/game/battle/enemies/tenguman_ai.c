/*
 * battle/enemies/tenguman_ai.c
 * The AI of TenguMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_tenguRunScriptStateStep_80F8FE0 ── */
/* the handlers of off_80F8FFC (typed functions, called directly) */
void tengu_choose_action(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars, const u8 *durationByTier);

/* Selectors of off_80F8FFC (a byte offset; the ROM words, in order: 0x080f9001). */
enum {
    RUN_AI_TENGU_CHOOSE_TURN_ACTION_80F9000 = 0,
};

/* Run the current AI script of a battle object. */
static void run_object_ai_script(BattleObject *object) {
    AIDataBlocks *blocks = (AIDataBlocks *)object->AIDataPtr;
    AIState *ai_state = &blocks->State;

    /* the script id is a byte offset into the handler table */
    u32 script_id = ai_state->ScriptId;

    switch (script_id) {
    case RUN_AI_TENGU_CHOOSE_TURN_ACTION_80F9000:
        tengu_choose_action(object, ai_state, &blocks->AttackVars, (u8 *)A_off_80F9128);
        break;
    default: /* out of domain: byte offset 4 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2305b550) */
        break;
    }
}

/* ai_tenguRunScriptStateStep_80F8FE0(r5 = battle object); the other outputs are whatever the script handler leaves */
Next ai_tenguRunScriptStateStep_80F8FE0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    run_object_ai_script(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_tenguChooseTurnAction_80F9000 ── */
/* ai_tenguChooseTurnAction_80F9000: AI turn chooser for the Tengu boss. Picks a panel attack, or
 * an attack/sweep/targeted action, based on the AI state counters and the boss's HP. */

PositiveRngResult step_positive_rng(void);
void init_tengu_attack(BattleObject *attacker, AIAttackVars *vars, const u8 *durationByTier, u32 incomingDifficulty,
                       u32 aiStateAddress);
AIAttackVars *setup_tengu_attack_vars(BattleObject *battleObject, AIAttackVars *aiVars);
AIAttackVars *ai_tengu_setup_attack_and_target(BattleObject *attacker, AIAttackVars *vars, u32 incomingDifficulty);
void tengu_start_panel_attack(BattleObject *battle_object, AIAttackVars *attack_vars, u32 seed_sign);

enum {
    /* panel attacks before the boss takes a full turn */
    PANEL_ATTACKS_HEALTHY = 5,
    PANEL_ATTACKS_WOUNDED = 3,
    /* full turns before the targeted attack */
    TURNS_BEFORE_TARGETED_HEALTHY = 7,
    TURNS_BEFORE_TARGETED_WOUNDED = 4,
    /* a counter advances when the low bits of the RNG roll are below the limit */
    COUNTER_ROLL_MASK = 0xF,
    COUNTER_ADVANCE_LIMIT = 0xE,
};

/* Returns `healthy` when MaxHP/2 <= HP, otherwise `wounded`. */
static s32 hp_threshold(BattleObject *battleObj, s32 healthy, s32 wounded) {
    s32 halfMaxHp = battleObj->MaxHP >> 1;
    s32 hp = battleObj->HP;
    if (halfMaxHp <= hp) {
        return healthy;
    }
    return wounded;
}

/* Start exactly one of the four Tengu attack routines. */
void tengu_choose_action(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars,
                         const u8 *durationByTier) {
    s32 panelAttackLimit = hp_threshold(battleObj, PANEL_ATTACKS_HEALTHY, PANEL_ATTACKS_WOUNDED);
    if (aiState->TurnCounter < panelAttackLimit) {
        /* Not a full turn yet: maybe bump the turn counter, then a panel attack. */
        PositiveRngResult rng = step_positive_rng();
        if ((rng.value & COUNTER_ROLL_MASK) < COUNTER_ADVANCE_LIMIT) {
            aiState->TurnCounter++;
        }
        tengu_start_panel_attack(battleObj, attackVars, rng.seed_sign);
        return;
    }

    /* A full turn: reset the turn counter and choose an attack. */
    aiState->TurnCounter = 0;
    s32 attackLimit = hp_threshold(battleObj, TURNS_BEFORE_TARGETED_HEALTHY, TURNS_BEFORE_TARGETED_WOUNDED);
    if (aiState->AttackCounter >= attackLimit) {
        /* Enough attacks made: reset and set up a targeted attack.
         * The difficulty argument is the boss's HP, as the original passes it. */
        aiState->AttackCounter = 0;
        ai_tengu_setup_attack_and_target(battleObj, attackVars, battleObj->HP);
        return;
    }

    aiState->AttackCounter++;
    if (aiState->StepCounter >= 1) {
        /* Step already taken: reset it and perform the sweep. */
        aiState->StepCounter = 0;
        setup_tengu_attack_vars(battleObj, attackVars);
        return;
    }

    /* Otherwise maybe advance the step counter, then start an attack. */
    PositiveRngResult rng = step_positive_rng();
    if ((rng.value & COUNTER_ROLL_MASK) < COUNTER_ADVANCE_LIMIT) {
        aiState->StepCounter++;
    }
    init_tengu_attack(battleObj, attackVars, durationByTier, rng.seed_shl1, (uintptr_t)aiState);
}

Next ai_tenguChooseTurnAction_80F9000(void) {
    /* Attack init can change these internally; the original preserves them. */
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, returnAddress = LR;
    tengu_choose_action(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), G(u8, A_off_80F9128));
    (R4 = savedR4, R6 = savedR6, R7 = savedR7, LR = returnAddress);
    RETURN_TO_CALLER();
}

/* ── battleObject_initCollisionAndStatusSlot_80F9088 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    SETUP_CLEARED_OBJECT_FLAG = 0x40, /* object flag removed before collision setup */
    SETUP_HIT_MODIFIER_BASE = 3,
    SETUP_SELF_TABLE_ARG = 0x10, /* selects the object's own collision type entry */
    SETUP_TARGET_TABLE_ARG = 2   /* selects the target collision type entry */
};

/* battleObject_initCollisionAndStatusSlot_80F9088 Clears a flag on the object, claims a status slot,
 * sets up its collision data and region, then copies the damage counter disabler into the collision
 * data: the low halfword goes to SelfDamage and the low byte to StaminaDamageCounterDisabler. The
 * overflow flag is the one of the status list claim's last compare. */
typedef struct {
    u32 high_half;
    bool carry;
    bool overflow;
} collision_setup_result;

/* collision_addr is set from the last update_collision_data call. */
static collision_setup_result setup_object_collision(BattleObject *battleObject, u32 *collision_addr) {
    collision_setup_result res;

    clear_object_flags(SETUP_CLEARED_OBJECT_FLAG, battleObject);
    AddStatusResult status = status_list_add(0, 0, battleObject);
    *collision_addr =
        refresh_collision_data(battleObject, SETUP_HIT_MODIFIER_BASE, SETUP_SELF_TABLE_ARG, SETUP_TARGET_TABLE_ARG)
            .self_damage.collision_addr;
    set_collision_region_object_setCollisionRegion(battleObject, 1);

    u32 disabler = battleObject->DamageAndStaminaDamageCounterDisabler;
    CollisionData *collisionData = battleObject->CollisionDataPtr;

    collisionData->SelfDamage = disabler & 0xFFFF;
    collisionData->StaminaDamageCounterDisabler = disabler & 0xFF;

    u32 compared = status.cmp_a;
    u32 against = status.cmp_b;

    res.high_half = disabler >> 16;
    res.carry = (disabler >> 15) & 1;
    res.overflow = (((compared ^ against) & (compared ^ (compared - against))) >> 31) != 0;
    return res;
}

/* Thin adapter. */
Next battleObject_initCollisionAndStatusSlot_80F9088(void) {
    collision_setup_result res = setup_object_collision(G(BattleObject, R5), &R3);
    R1 = res.high_half;
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_tenguPickAnimationIndex_80F90BA ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F90BA(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80F90BA(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

PositiveRngResult step_positive_rng(void);

enum {
    TABLE_OFFSET_ROLL = 0,      /* tier table used when the countdown is not running */
    TABLE_OFFSET_COUNTDOWN = 4, /* tier table used when the countdown is positive */
    ROLL_MASK = 0xF,            /* random roll is 0..15 */
    ROLL_COUNTDOWN_MAX = 8,     /* rolls up to this increment the countdown */
    BOOSTED_OBJECT_FLAGS = 0xA000,
    BOOSTED_ANIMATION_BONUS = 0x1E
};

/* Chooses the object's animation index. ExtraWord64 is a countdown: while it is
 * positive it is reset to 0 and the second tier table is used. Otherwise a random
 * roll (0..15) is taken, and if it is 8 or less the countdown is incremented. The
 * index is the difficulty tier's byte of the table at byte_80F90FC, plus 0x1E
 * while any of the object's 0xA000 flag bits are set. */
TenguAnimationPick pick_object_animation(BattleObject *battle_object, u32 seed_sign) {
    TenguAnimationPick pick;
    u32 table_offset = TABLE_OFFSET_ROLL;
    pick.seed_sign = seed_sign;

    if ((s32)battle_object->ExtraWord64 > 0) {
        battle_object->ExtraWord64 = 0;
        table_offset = TABLE_OFFSET_COUNTDOWN;
    } else {
        PositiveRngResult rng = step_positive_rng();
        pick.seed_sign = rng.seed_sign;
        if ((rng.value & ROLL_MASK) <= ROLL_COUNTDOWN_MAX) {
            battle_object->ExtraWord64++;
        }
    }

    pick.animation = call_sub_800FE28_sub_80F90BA(&byte_80F90FC[table_offset], battle_object);
    if (call_object_getFlag_sub_80F90BA(battle_object) & BOOSTED_OBJECT_FLAGS) {
        pick.animation += BOOSTED_ANIMATION_BONUS;
    }
    return pick;
}

Next ai_tenguPickAnimationIndex_80F90BA(void) {
    TenguAnimationPick pick = pick_object_animation(G(BattleObject, R5), R3);
    R0 = pick.animation;
    RETURN_TO_CALLER();
}

/* ── ai_tenguGetInitAttackByteByTier_80F9104 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F9104(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Read the attack difficulty byte for tier_index: run ai_getTableByteByDifficultyTier_800FE28 with this routine's
 * 4-byte parameter table (bytes 0x18, 0x12, 0x12, 0x0C) and return its byte result. */
u32 read_attack_difficulty_byte(BattleObject *tier_index) {
    return call_sub_800FE28_sub_80F9104(dword_80F9114, tier_index);
}

/* ai_tenguGetInitAttackByteByTier_80F9104(tier index in the R5 register) -> r0 */
Next ai_tenguGetInitAttackByteByTier_80F9104(void) {
    R0 = read_attack_difficulty_byte(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_tenguRollAttackDuration ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* Look up the duration of TenguMan's Tengu Roll attack for this battle object:
 * the table entry for the enemy AI's difficulty tier. */
u32 tengu_roll_attack_duration(const u8 *duration_by_tier, BattleObject *battle_object) {
    return read_ai_tier_byte(duration_by_tier, battle_object);
}

/* ai_tenguRollAttackDuration(battle object) -> attack duration */
Next ai_tenguRollAttackDuration(void) {
    R0 = tengu_roll_attack_duration(G(u8, A_off_80F9128), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_tenguRollAttackBoost ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_tenguRollAttackBoost(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Tengu Roll attack boost: let ai_getTableByteByDifficultyTier_800FE28 work out the boost for this attacker
 * from Tengu Roll's 4-byte table (0x1E, 0x1A, 0x16, 0x12). */
u32 tengu_roll_attack_boost(BattleObject *battle_object) {
    return call_sub_800FE28_ai_tenguRollAttackBoost(dword_80F913C, battle_object);
}

/* ai_tenguRollAttackBoost(battle object) -> attack boost */
Next ai_tenguRollAttackBoost(void) {
    R0 = tengu_roll_attack_boost(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_tenguGetSetupAttackByteByTier_80F9140 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* tier_byte: the table byte ai_getTableByteByDifficultyTier_800FE28 returns; extra_output: its second output, not used here */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F9140(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Run ai_getTableByteByDifficultyTier_800FE28 for the object using this routine's 4-byte parameter table
 * (bytes 0x14, 0x10, 0x10, 0x0C), and return its result. */
u32 lookup_with_table_80F9150(BattleObject *object) {
    return call_sub_800FE28_sub_80F9140(dword_80F9150, object);
}

/* ai_tenguGetSetupAttackByteByTier_80F9140(r5 = object) -> r0 */
Next ai_tenguGetSetupAttackByteByTier_80F9140(void) {
    R0 = lookup_with_table_80F9150(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_tenguStartPanelAttack ── */
TenguAnimationPick pick_object_animation(BattleObject *battle_object, u32 seed_sign);

void start_attack4(u32 action, u32 object);
/* generated wrapper: object_setAttack4 calls its typed function start_attack4 directly (C values, no guest registers) */
static inline void call_object_setAttack4_ai_tenguStartPanelAttack(u32 action, u32 object) {
    start_attack4(action, object);
}

enum { TENGU_ACTION_PANEL_ATTACK = 9 };

/* Tengu's panel attack setup: pick the routine that chooses the target panels, set the attack's
 * duration and switch the object to the panel attack action. */
void tengu_start_panel_attack(BattleObject *battle_object, AIAttackVars *attack_vars, u32 seed_sign) {
    attack_vars->PanelChooseCallback = A_ai_tenguPickRandomPanelPreferOtherRow_80F993A + 1;

    /* the value picked by this routine is used as the attack's duration */
    TenguAnimationPick duration = pick_object_animation(battle_object, seed_sign);
    attack_vars->AttackDuration = duration.animation;

    call_object_setAttack4_ai_tenguStartPanelAttack(TENGU_ACTION_PANEL_ATTACK, (uintptr_t)battle_object);
}

Next ai_tenguStartPanelAttack(void) {
    tengu_start_panel_attack(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── ai_tenguInitAttack ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *tenguLoadAttackDamage(u32 slot, BattleObject *battleObj);
u32 tengu_roll_attack_duration(const u8 *duration_by_tier, BattleObject *battle_object);
u32 read_attack_difficulty_byte(BattleObject *tier_index);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);
void dispatch_tengu_attack_step(BattleObject *object, AIAttackVars *vars, u32 sound_param);

enum {
    TENGU_DAMAGE_SLOT = 0,                        /* damage table entry loaded when the attack starts */
    TENGU_ATTACK_ACTION_ai_tenguInitAttack = 0x0A /* action state TenguMan enters to attack */
};

/* ai_tenguInitAttack: Tengu's setup when it starts an attack. Stores the AI difficulty
 * tier, clears the init flag, loads the damage, rolls attack duration and boost, sets the
 * panel-choose callback, finds the opposing player, and dispatches the attack. */
void init_tengu_attack(BattleObject *attacker, AIAttackVars *vars, const u8 *durationByTier, u32 incomingDifficulty,
                       u32 aiStateAddress) {
    /* AI difficulty tier for this battle object */
    AiTierResult difficulty = get_ai_difficulty_tier(attacker, incomingDifficulty);
    vars->AttackVariant = difficulty.tier;
    vars->HitElementFlags = 0;

    tenguLoadAttackDamage(TENGU_DAMAGE_SLOT, attacker);

    vars->AttackDuration = tengu_roll_attack_duration(durationByTier, attacker);
    /* the boost is written as a halfword */
    *(u16 *)&vars->AttackBoost2 = read_attack_difficulty_byte(attacker);

    vars->PanelChooseCallback = A_battle_findPanelRowOppositeSide + 1;

    /* Target the player on the opposing side */
    FindPlayerResult player = find_player_actor(attacker->Alliance ^ 1);
    vars->TargetObjectPtr = player.actor;

    set_attack_zero(TENGU_ATTACK_ACTION_ai_tenguInitAttack, attacker);

    dispatch_tengu_attack_step(attacker, vars, difficulty.difficulty);
}

/* ai_tenguInitAttack: r5 = battle object, r7 = AI attack vars (preserved) */
Next ai_tenguInitAttack(void) {
    u32 attackVars = R7;
    u32 returnAddress = LR;
    init_tengu_attack(G(BattleObject, R5), G(AIAttackVars, attackVars), G(u8, A_off_80F9128), R2, R6);
    R7 = attackVars;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── ai_tenguRollAttackVariant_80F91A2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 tengu_roll_attack_boost(BattleObject *battle_object);
/* generated wrapper: ai_tenguRollAttackBoost calls its typed function tengu_roll_attack_boost directly (C values, no guest registers) */
static inline u32 call_ai_tenguRollAttackBoost(BattleObject *battle_object) {
    return tengu_roll_attack_boost(battle_object);
}

PositiveRngResult step_positive_rng(void);
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *tenguLoadAttackDamage(u32 slot, BattleObject *battleObj);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    ATTACK_ROLL_MASK_ai_tenguRollAttackVariant_80F91A2 = 3, /* the roll is 0..3 */
    HIGHER_TIER_ROLL_BONUS = 4,                             /* added to the roll above difficulty tier 0 */
    TENGU_ATTACK_ACTION = 0xB                               /* action state the chosen attack starts in */
};

/* Sets up TenguMan's AI attack state for the next attack.
 * Returns the pointer that loading the attack damage gives back. */
AIAttackVars *setup_tengu_attack_vars(BattleObject *battleObject, AIAttackVars *aiVars) {
    PositiveRngResult rng = step_positive_rng();

    /* Pick a 0..3 roll that differs from the previous one. */
    u32 roll = rng.value & ATTACK_ROLL_MASK_ai_tenguRollAttackVariant_80F91A2;
    if (roll == battleObject->ExtraWord60) {
        roll = (roll + 1) & ATTACK_ROLL_MASK_ai_tenguRollAttackVariant_80F91A2;
    }
    battleObject->ExtraWord60 = roll;

    /* The roll is raised on a higher difficulty tier. */
    u32 timerOrCycles = roll;
    AiTierResult bonusTier = get_ai_difficulty_tier(battleObject, rng.seed_shl1);
    if (bonusTier.tier != 0) {
        timerOrCycles += HIGHER_TIER_ROLL_BONUS;
    }
    aiVars->TimerOrCycles = timerOrCycles;

    aiVars->AttackVariant = get_ai_difficulty_tier(battleObject, bonusTier.difficulty).tier;
    aiVars->HitElementFlags = AI_ATTACK_INIT_BEAST_SCALED_SETUP;

    AIAttackVars *damageVars = tenguLoadAttackDamage(1, battleObject);
    aiVars->AttackBoost2 = call_ai_tenguRollAttackBoost(battleObject);

    /* Panel choose callback: ai_tenguPickRandomBackPanelOffTargetRow_80F9992 + 1 (Thumb bit). */
    aiVars->PanelChooseCallback = (A_ai_tenguPickRandomBackPanelOffTargetRow_80F9992 + 1);

    /* Target the opposing side's player object. */
    aiVars->TargetObjectPtr = find_player_actor(battleObject->Alliance ^ 1).actor;

    set_attack_zero(TENGU_ATTACK_ACTION, battleObject);
    return damageVars;
}

/* ai_tenguRollAttackVariant_80F91A2: thin adapter. r10 is not passed on. */
Next ai_tenguRollAttackVariant_80F91A2(void) {
    AIAttackVars *damageVars = setup_tengu_attack_vars(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_tenguSetupAttackAndTarget_80F91F6 ── */
u32 lookup_with_table_80F9150(BattleObject *object);
/* generated wrapper: ai_tenguGetSetupAttackByteByTier_80F9140 calls its typed function lookup_with_table_80F9150 directly (C values, no guest registers) */
static inline u32 call_sub_80F9140(BattleObject *object) {
    return lookup_with_table_80F9150(object);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_ai_tenguSetupAttackAndTarget_80F91F6(u32 alliance) {
    return find_player_actor(alliance).actor;
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_ai_tenguSetupAttackAndTarget_80F91F6(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *tenguLoadAttackDamage(u32 slot, BattleObject *battleObj);

enum {
    TENGU_SETUP_DAMAGE_SLOT = 2,    /* attack damage slot loaded for this attack */
    TENGU_SETUP_ATTACK_ACTION = 0xC /* action state the attacker is put into */
};

/* Sets up the AI attack state for the Tengu attacker: stores the AI difficulty
 * tier, clears the hit element flags, loads the attack damage, stores the attack
 * duration, targets the opposing side's player object, and starts the attack
 * action. Returns what the attack damage load left for the caller. */
AIAttackVars *ai_tengu_setup_attack_and_target(BattleObject *attacker, AIAttackVars *vars, u32 incomingDifficulty) {
    AiTierResult difficulty = get_ai_difficulty_tier(attacker, incomingDifficulty);
    vars->AttackVariant = difficulty.tier;
    vars->HitElementFlags = 0;

    AIAttackVars *damageVars = tenguLoadAttackDamage(TENGU_SETUP_DAMAGE_SLOT, attacker);

    u16 attackDuration = call_sub_80F9140(attacker);
    vars->AttackDuration = attackDuration;

    /* Target the player on the opposite alliance */
    u8 alliance = attacker->Alliance;
    BattleObject *targetObject = call_battle_findPlayer_ai_tenguSetupAttackAndTarget_80F91F6(alliance ^ 1);
    vars->TargetObjectPtr = targetObject;

    call_object_setAttack0_ai_tenguSetupAttackAndTarget_80F91F6(TENGU_SETUP_ATTACK_ACTION, attacker);
    return damageVars;
}

/* ai_tenguSetupAttackAndTarget_80F91F6: r5 = attacker, r7 = AI attack vars */
Next ai_tenguSetupAttackAndTarget_80F91F6(void) {
    AIAttackVars *damageVars = ai_tengu_setup_attack_and_target(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── ai_tenguLoadAttackDamage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_ai_tenguLoadAttackDamage(u32 table,
                                                                                        BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum {
    DAMAGE_TABLE_BYTES_PER_SLOT = 8 /* each attack slot has one row of this size in both tables */
};

/* Packs two 16-bit damage values for the Tengu attack. The low half comes from the
 * table entry for this slot, the high half from the second table's entry for the same slot. */
static u32 tenguAttackDamageWord(u32 slot, BattleObject *battleObj) {
    u32 lowHalf = call_battle_aiGetVersionedTableEntry_800FE12_ai_tenguLoadAttackDamage(
        slot * DAMAGE_TABLE_BYTES_PER_SLOT + A_byte_80F9284, battleObj);
    u32 highHalf = call_battle_aiGetVersionedTableEntry_800FE12_ai_tenguLoadAttackDamage(
        slot * DAMAGE_TABLE_BYTES_PER_SLOT + A_byte_80F92A8, battleObj);
    return lowHalf | (highHalf << 16);
}

/* Stores the packed damage word into the battle object's AI attack variables.
 * Returns those variables. */
AIAttackVars *tenguLoadAttackDamage(u32 slot, BattleObject *battleObj) {
    u32 packedDamage = tenguAttackDamageWord(slot, battleObj);
    AIAttackVars *attackVars = (AIAttackVars *)battleObj->AIDataPtr->AttackVars;
    attackVars->DamageAndExtraDamage = packedDamage;
    return attackVars;
}

/* ai_tenguLoadAttackDamage(r0 = slot, r5 = battle object) -> r3 = attack vars address.
 * r6 is not written: the original restores it from the stack before returning. */
Next ai_tenguLoadAttackDamage(void) {
    R3 = (uintptr_t)tenguLoadAttackDamage(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_runCurrentStepHandler_80F92D0 ── */
/* the handlers of off_80F92E4 (typed functions, called directly) */
void choose_panel_attack_step(BattleObject *battle, AIAttackVars *attack);
u32 commit_move_to_reserved_panel(BattleObject *obj, AIAttackVars *ai, u32 passthrough, CollisionPanelsResult *panels);
ExitAttackResult idle_for_attack_duration_then_exit(BattleObject *object, AIAttackVars *attack_vars);
/* Selectors of off_80F92E4 (a byte offset; the ROM words, in order: 0x080f92f1, 0x080f9359, 0x080f939f). */
enum {
    RUN_AI_ATTACK_CHOOSE_AND_RESERVE_PANEL_STEP_80F92F0 = 0,
    RUN_AI_ATTACK_COMMIT_MOVE_TO_RESERVED_PANEL_80F9358 = 4,
    RUN_AI_ATTACK_STEP_DURATION_IDLE_EXIT = 8,
};

/* Run the current step of this attack. The byte AttackStep of the attack vars is
 * used as the step: a byte offset (0, 4, 8) into the handler table
 * (aiAttack_chooseAndReservePanelStep_80F92F0, aiAttack_commitMoveToReservedPanel_80F9358, ai_attackStepDurationIdleExit).
 * vars is the attack vars as a struct pointer; attack_vars is the same
 * guest address, kept so it can be handed back to the caller afterwards. */
static void run_attack_step_sub_80F92D0(AIAttackVars *vars, u32 attack_vars, BattleObject *battle) {
    u32 step = vars->AttackStep;

    switch (step) {
    case RUN_AI_ATTACK_CHOOSE_AND_RESERVE_PANEL_STEP_80F92F0:
        choose_panel_attack_step(battle, vars);
        break;
    case RUN_AI_ATTACK_COMMIT_MOVE_TO_RESERVED_PANEL_80F9358: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        commit_move_to_reserved_panel(battle, vars, 0, &panels);
        break;
    }
    case RUN_AI_ATTACK_STEP_DURATION_IDLE_EXIT:
        idle_for_attack_duration_then_exit(battle, vars);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* aiAttack_runCurrentStepHandler_80F92D0(r7 = AI attack vars); r5 and r6 pass through to the step handler */
Next aiAttack_runCurrentStepHandler_80F92D0(void) {
    run_attack_step_sub_80F92D0(G(AIAttackVars, R7), R7, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_chooseAndReservePanelStep_80F92F0 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    BLOCKED_ATTACK_DURATION_FRAMES = 0x50 /* attack duration set when the object cannot move */
};

/* Per-frame step of a battle object's panel-choosing attack.
 * Returns nothing; the result is written to the battle object and attack vars. */
void choose_panel_attack_step(BattleObject *battle, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        /* Attack already started: count the step timer down; at zero, go back to the start step. */
        s32 timer = attack->StepTimer - 1;
        attack->StepTimer = timer;
        if (timer <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_START;
        }
        return;
    }

    attack->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(battle)) {
        /* Object cannot move: set the attack duration and go on to the next step. */
        attack->AttackDuration = BLOCKED_ATTACK_DURATION_FRAMES;
        attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return;
    }

    /* Ask the AI callback for a destination panel, reserve it, and start the move. */
    u32 alliance = battle->Alliance;
    const Rec_byte_80F9348 *entry = &byte_80F9348[alliance];
    AiPanelPosition panel =
        choose_ai_target_panel(0, attack->PanelChooseCallback, entry->unk_00, entry->unk_04, battle, attack);
    battle->FuturePanelX = panel.x;
    battle->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)battle);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battle);
    battle->CurAnim = CUR_ANIM_DESPAWN;
    attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
}

/* aiAttack_chooseAndReservePanelStep_80F92F0: r5 = battle object, r7 = AI attack vars */
Next aiAttack_chooseAndReservePanelStep_80F92F0(void) {
    choose_panel_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_commitMoveToReservedPanel_80F9358 ── */
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    COMMIT_MOVE_CLEARED_FLAGS = 0x40 /* object flag bits dropped when the move is committed */
};

/* aiAttack_commitMoveToReservedPanel_80F9358 (080F9358-080F939E).
 * First call: claim the reserved panel, move the object onto it, and
 * start the step timer. Later calls: count the timer down and
 * flag a attack step once it runs out.
 * The first call returns the address of the object's collision data;
 * later calls return the passed-in value unchanged. */
u32 commit_move_to_reserved_panel(BattleObject *obj, AIAttackVars *ai, u32 passthrough, CollisionPanelsResult *panels) {
    if (ai->StepInitialized == 0) {
        /* Mark the attack as committed and start the move animation. */
        ai->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;

        /* Snap the current panel to the destination panel. */
        u8 future_x = obj->FuturePanelX;
        u8 future_y = obj->FuturePanelY;
        obj->PanelX = future_x;
        obj->PanelY = future_y;

        remove_panel_reserve(future_x, future_y, (uintptr_t)obj);
        set_coordinates_from_panels(obj);
        *panels = update_collision_panels_object_updateCollisionPanels(obj);
        clear_object_flags(COMMIT_MOVE_CLEARED_FLAGS, obj);
        u32 collision_data = (uintptr_t)object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj).collisionData;

        ai->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
        return collision_data;
    }

    /* Count the timer down; when it reaches zero, flag the attack step. */
    s32 timer = ai->StepTimer - 1;
    ai->StepTimer = timer;
    if (timer <= 0) {
        ai->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
    return passthrough;
}

/* aiAttack_commitMoveToReservedPanel_80F9358: r5 = object, r7 = AI attack vars -> r1 (r3 as the callees leave it) */
Next aiAttack_commitMoveToReservedPanel_80F9358(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = commit_move_to_reserved_panel(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepDurationIdleExit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    IDLE_STEP_ANIM = 0,
};

/* Attack step: stand idle for AttackDuration frames, then leave the attack state. */
ExitAttackResult idle_for_attack_duration_then_exit(BattleObject *object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        /* kept in the StepInitialized byte once the idle has begun */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = IDLE_STEP_ANIM;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    s32 frames_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = frames_left;
    if (frames_left <= 0) {
        return exit_attack_state_object_exitAttackState(object);
    }

    return ATTACK_GOES_ON;
}

Next ai_attackStepDurationIdleExit(void) {
    ExitAttackResult result = idle_for_attack_duration_then_exit(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_tenguDispatchAttack ── */
void pick_panel_near_target_and_reserve(BattleObject *battleObj, AIAttackVars *attackVars);
u32 advance_attack_state(BattleObject *battleObject, AIAttackVars *attackVars, u32 collisionData,
                         CollisionPanelsResult *panels);
void ai_attackChargePhase_body(BattleObject *battleObject, AIAttackVars *aiVars);
void forward_attack_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 soundParam, u32 *counterMask,
                         u32 *collisionAddress);
ExitAttackResult hold_then_exit_attack(BattleObject *obj, AIAttackVars *attack);

/* AttackStep values (byte offsets into the handler table) */
enum {
    TENGU_ATTACK_PICK = 0,
    TENGU_ATTACK_MOVE = 4,
    TENGU_ATTACK_CHARGE = 8,
    TENGU_ATTACK_LINE = 0xC,
    TENGU_ATTACK_HOLD = 0x10
};

/* Runs the current step of the attack of a Tengu. */
void dispatch_tengu_attack_step(BattleObject *object, AIAttackVars *vars, u32 sound_param) {
    switch (vars->AttackStep) {
    case TENGU_ATTACK_PICK:
        pick_panel_near_target_and_reserve(object, vars);
        break;
    case TENGU_ATTACK_MOVE: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        advance_attack_state(object, vars, 0, &panels);
        break;
    }
    case TENGU_ATTACK_CHARGE:
        ai_attackChargePhase_body(object, vars);
        break;
    case TENGU_ATTACK_LINE: {
        u32 left_mask = 0, left_collision = 0;
        forward_attack_step(object, vars, sound_param, &left_mask, &left_collision);
        break;
    }
    case TENGU_ATTACK_HOLD:
        hold_then_exit_attack(object, vars);
        break;
    default: /* past the handler table */
        break;
    }
}

/* ai_tenguDispatchAttack(r5 = battle object), r7 = AI attack vars */
Next ai_tenguDispatchAttack(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    dispatch_tengu_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickPanelNearTargetAndReserve_80F93E8 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Pick a panel near the target, reserve it, and start the move.
 * If the object cannot move or no panel is found, end the attack state.
 * While the step-initialized flag is already set, only count the step timer down. */
void pick_panel_near_target_and_reserve(BattleObject *battleObj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized != 0) {
        /* Count down the step timer; when it runs out, store the next step value. */
        s32 stepTimer = attackVars->StepTimer - 1;
        attackVars->StepTimer = stepTimer;
        if (stepTimer > 0) {
            return;
        }
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
        return;
    }

    attackVars->StepInitialized = AI_STEP_INITIALIZED;

    if (object_can_move(battleObj)) {
        /* Ask the attack's chooser for a panel, using this alliance's table entry. */
        const Rec_byte_80F944C *tableEntry = &byte_80F944C[battleObj->Alliance];
        AiPanelPosition panel =
            choose_ai_target_panel((uintptr_t)attackVars->TargetObjectPtr, attackVars->PanelChooseCallback,
                                   tableEntry->unk_00, tableEntry->unk_04, battleObj, attackVars);

        if (panel.x != 0) {
            /* Panel found: remember it, reserve it, and start the move. */
            battleObj->FuturePanelX = panel.x;
            battleObj->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)battleObj);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battleObj);
            battleObj->CurAnim = CUR_ANIM_DESPAWN;
            attackVars->AttackSucceeded = 1;
            attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
            return;
        }
    }

    /* No move possible: leave the attack state. */
    attackVars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(battleObj);
}

/* aiAttack_pickPanelNearTargetAndReserve_80F93E8(r5 = battle object, r7 = attack vars) */
Next aiAttack_pickPanelNearTargetAndReserve_80F93E8(void) {
    pick_panel_near_target_and_reserve(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_tenguMoveToFuturePanelStep_80F945C ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    OBJECT_FLAG_CLEARED_ON_MOVE_sub_80F945C = 0x40 /* object flag dropped when the move starts */
};

/* Attack step for the AI attack state.
 * On the first call (StepInitialized == 0), set the attack element, move the
 * object onto its future panel, and start the wait timer. On later calls,
 * count the timer down and, when it runs out, set AttackStep to the next step. */

/* First step: commit the attack and move the object to its future panel.
 * Returns the collision data handed back by setting the moving flag. */
static u32 start_attack_move(BattleObject *battleObject, AIAttackVars *attackVars, CollisionPanelsResult *panels) {
    attackVars->StepInitialized = AI_STEP_INITIALIZED;
    battleObject->CurAnim = CUR_ANIM_ANIM_WAIT;

    u8 futureX = battleObject->FuturePanelX;
    u8 futureY = battleObject->FuturePanelY;
    battleObject->PanelX = futureX;
    battleObject->PanelY = futureY;

    remove_panel_reserve(futureX, futureY, (uintptr_t)battleObject);
    set_coordinates_from_panels(battleObject);
    *panels = update_collision_panels_object_updateCollisionPanels(battleObject);
    clear_object_flags(OBJECT_FLAG_CLEARED_ON_MOVE_sub_80F945C, battleObject);
    SetFlagResult movingFlag = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battleObject);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    return (uintptr_t)movingFlag.collisionData;
}

/* Later steps: count the timer down. Once it is no longer positive, move on
 * to the next step (stored at the AttackStep offset). */
static void count_down_and_hit(AIAttackVars *attackVars) {
    /* The comparison uses the signed result of (timer - 1) before truncation. */
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0) {
        return;
    }
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
}

/* Returns the moving flag's collision data on the first step, else the value
 * passed in, unchanged. */
u32 advance_attack_state(BattleObject *battleObject, AIAttackVars *attackVars, u32 collisionData,
                         CollisionPanelsResult *panels) {
    if (attackVars->StepInitialized == 0) {
        return start_attack_move(battleObject, attackVars, panels);
    }
    count_down_and_hit(attackVars);
    return collisionData;
}

/* Entry point: r5 = battle object, r7 = AI attack vars.
 * r1 is written back from the typed result. r3 is left as the callees leave it
 * on the first-step path and is unchanged on the countdown path. */
Next ai_tenguMoveToFuturePanelStep_80F945C(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = advance_attack_state(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargePhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void highlight_panels_ahead(BattleObject *obj);
/* generated wrapper: aiAttack_highlightPanelsInFront_80F99FC calls its typed function highlight_panels_ahead directly (C values, no guest registers) */
static inline void call_aiAttack_highlightPanelsInFront_80F99FC(BattleObject *r5) {
    highlight_panels_ahead(r5);
}

/* ai_attackChargePhase: 080F94A2-080F94D8 THUMB, bn6f asm31.s:149834
 * Charge-up step of an AI attack. The first call (attack element 0) starts the
 * charge. Later calls count charge cycles, refresh the panel highlight on the
 * first four cycles of every eight, and tick the step timer. When the timer runs
 * out, the attack step is set to 0xC. */

/* Bit 2 of the charge cycle count: the panel highlight is refreshed while it is clear. */
enum { CHARGE_CYCLE_HIGHLIGHT_MASK = 4 };

void ai_attackChargePhase_body(BattleObject *battleObject, AIAttackVars *aiVars) {
    u8 attackStep = aiVars->StepInitialized;
    u16 chargeCycles;
    u16 stepTimer;

    if (attackStep == 0) {
        /* Start the charge: switch to charge phase 4, play the charge animation,
         * load the step timer from the attack's boost value, reset the cycle count. */
        aiVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = CUR_ANIM_COLUMN_ATTACK;
        aiVars->StepTimer = aiVars->AttackBoost2;
        aiVars->ChargeCycles = 0;
        return;
    }

    /* Count this charge cycle. */
    chargeCycles = aiVars->ChargeCycles + 1;
    aiVars->ChargeCycles = chargeCycles;

    /* Refresh the panel highlight while the highlight bit of the cycle count is clear. */
    if ((chargeCycles & CHARGE_CYCLE_HIGHLIGHT_MASK) == 0) {
        call_aiAttack_highlightPanelsInFront_80F99FC(battleObject);
    }

    /* Tick the step timer down. Once it goes to zero or below, set the attack step. */
    stepTimer = aiVars->StepTimer;
    aiVars->StepTimer = stepTimer - 1;
    if (stepTimer - 1 > 0) {
        return;
    }

    /* The original is one 16-bit store: the low byte goes to AttackStep and the
     * high byte to StepInitialized, which follows it in the struct. */
    aiVars->AttackStep = AI_ATTACK_STEP_INTRO;
    aiVars->StepInitialized = AI_ATTACK_STEP_INTRO >> 8;
}

/* ai_attackChargePhase: the battle object and the AI attack vars come from the caller.
 * The highlight helper's results are left as it leaves them (or unchanged). */
Next ai_attackChargePhase(void) {
    ai_attackChargePhase_body(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_tenguWindupForwardLineAttack_80F94D8 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void highlight_panels_ahead(BattleObject *obj);
void spawn_forward_collision_line(BattleObject *attacker_address, BattleObject *attacker, AIAttackVars *attack_vars);

enum {
    WINDUP_ANIMATION_ai_tenguWindupForwardLineAttack_80F94D8 = 0x16,
    WINDUP_SOUND_EFFECT = 0xFB,
    WINDUP_COUNTER_TIME_ai_tenguWindupForwardLineAttack_80F94D8 = 6,
    SPAWN_LINE_TIMER = 0x11, /* step timer value at which the collision line appears */
    EXPIRED_ATTACK_STEP_ai_tenguWindupForwardLineAttack_80F94D8 =
        0x10 /* attack step stored once the timer has run out */
};

/* Forward attack state machine. The first call arms the attack, sets the wind-up
 * animation, plays the sound and sets the counter time. Later calls highlight the
 * panels ahead, count the step timer down, spawn the collision line partway through,
 * and arm the attack step once the timer has run out.
 * counterMask and collisionAddress receive what setting the counter time produced;
 * later frames leave them to the called routines. */
void forward_attack_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 soundParam, u32 *counterMask,
                         u32 *collisionAddress) {
    if (attackVars->StepInitialized == 0) {
        /* First frame: start the attack. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = WINDUP_ANIMATION_ai_tenguWindupForwardLineAttack_80F94D8;
        play_sound_effect(WINDUP_SOUND_EFFECT, soundParam);
        CounterResult counter =
            set_counter_time(WINDUP_COUNTER_TIME_ai_tenguWindupForwardLineAttack_80F94D8, battleObj, *collisionAddress);
        *counterMask = counter.actor_type_or_mask;
        *collisionAddress = counter.collision_address;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        return;
    }

    /* Later frames: highlight, then count the step timer down. */
    highlight_panels_ahead(battleObj);
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    if (timer == SPAWN_LINE_TIMER) {
        spawn_forward_collision_line(battleObj, battleObj, attackVars);
        return;
    }
    if (timer > 0) {
        return;
    }

    /* Timer ran out: arm the attack step. The halfword store also clears the step-initialized flag. */
    attackVars->StepAndInitFlag = EXPIRED_ATTACK_STEP_ai_tenguWindupForwardLineAttack_80F94D8;
}

/* ai_tenguWindupForwardLineAttack_80F94D8(r2, r5 = battle object, r7 = attack vars) -> r1, r3 */
Next ai_tenguWindupForwardLineAttack_80F94D8(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    forward_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, &R1, &R3);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_tenguIdleAttackDurationThenExit_80F9518 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Hold the current attack for its duration, then leave the attack state.
 * StepInitialized doubles as the "already set up" marker: 0 means first frame. */
ExitAttackResult hold_then_exit_attack(BattleObject *obj, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        /* first frame: reset the animation and start the countdown */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;
        attack->StepTimer = attack->AttackDuration;
        return ATTACK_GOES_ON;
    }

    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        return exit_attack_state_object_exitAttackState(obj);
    }

    return ATTACK_GOES_ON;
}

Next ai_tenguIdleAttackDurationThenExit_80F9518(void) {
    ExitAttackResult result = hold_then_exit_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_runHitElementStateStep_80F953C ── */
/* the handlers of off_80F9550 (typed functions, called directly) */
void strike_step_ai_stepStrike(BattleObject *obj, AIAttackVars *atk, u32 exit_arg);
void commit_future_panel_and_wait(BattleObject *battle_object, AIAttackVars *ai_vars, u32 collision_address,
                                  CollisionPanelsResult *panels);
void wood_attack_strike_step(BattleObject *battleObj, AIAttackVars *attackVars);
ExitAttackResult set_attack_step_and_delay(BattleObject *battle_object, AIAttackVars *attack_vars);
/* Selectors of off_80F9550 (a byte offset; the ROM words, in order: 0x080f9561, 0x080f95d5, 0x080f961b, 0x080f96a1). */
enum {
    RUN_AI_STEP_STRIKE = 0,
    RUN_AI_ATTACK_COMMIT_FUTURE_PANEL_AND_WAIT_80F95D4 = 4,
    RUN_AI_WOOD_ATTACK_STRIKE_STEP = 8,
    RUN_AI_SET_ATTACK_STEP_AND_DELAY = 12,
};

/* Dispatch the current attack step. The AttackStep byte is used here as a
 * byte offset into the step table:
 *   0  ai_stepStrike
 *   4  aiAttack_commitFuturePanelAndWait_80F95D4
 *   8  ai_woodAttackStrikeStep
 *   12 ai_setAttackElementAndDelay */
static void run_attack_step_sub_80F953C(AIAttackVars *attack_vars, BattleObject *obj, AIAttackVars *atk, u32 exit_arg) {
    u32 step = attack_vars->AttackStep;

    /* Table of step handler addresses, indexed by byte offset */
    switch (step) {
    case RUN_AI_STEP_STRIKE:
        strike_step_ai_stepStrike(obj, atk, exit_arg);
        break;
    case RUN_AI_ATTACK_COMMIT_FUTURE_PANEL_AND_WAIT_80F95D4: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        commit_future_panel_and_wait(obj, atk, 0, &panels);
        break;
    }
    case RUN_AI_WOOD_ATTACK_STRIKE_STEP:
        wood_attack_strike_step(obj, atk);
        break;
    case RUN_AI_SET_ATTACK_STEP_AND_DELAY:
        set_attack_step_and_delay(obj, atk);
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* aiAttack_runHitElementStateStep_80F953C(r7 = AI attack vars); the other inputs pass through to the step handler.
 * The attack vars pointer is restored afterwards, whatever the handler does with it. */
Next aiAttack_runHitElementStateStep_80F953C(void) {
    u32 attack_vars = R7, saved_r4 = R4;

    run_attack_step_sub_80F953C(G(AIAttackVars, attack_vars), G(BattleObject, R5), G(AIAttackVars, R7), R6);
    R7 = attack_vars;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_stepStrike ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Count the strike timer down. When it runs out, the attack step becomes 4. */
static void count_down_strike_timer(AIAttackVars *atk) {
    s32 timer = atk->StepTimer - 1;
    atk->StepTimer = timer;
    if (timer > 0) {
        return;
    }
    atk->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* Give up this strike: mark it as not successful and leave the attack state. */
static void abandon_strike(BattleObject *obj, AIAttackVars *atk) {
    atk->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

/* One step of a strike: on the first step, pick and reserve a panel; later steps count down.
 * exit_arg is not needed by the step itself; it is part of the interface the callers use. */
void strike_step_ai_stepStrike(BattleObject *obj, AIAttackVars *atk, u32 exit_arg) {
    if (atk->StepInitialized != 0) {
        count_down_strike_timer(atk);
        return;
    }
    atk->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(obj)) {
        abandon_strike(obj, atk);
        return;
    }

    /* Per-alliance entry: two flag words handed to the panel chooser, 8 bytes per entry. */
    Rec_byte_80F95C4 *table = byte_80F95C4;
    Rec_byte_80F95C4 *entry = &table[obj->Alliance];
    AiPanelPosition panel = choose_ai_target_panel((uintptr_t)atk->TargetObjectPtr, atk->PanelChooseCallback,
                                                   entry->unk_00, entry->unk_04, obj, atk);
    /* Column 0 means the chooser found no panel. */
    if (panel.x == 0) {
        abandon_strike(obj, atk);
        return;
    }

    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    obj->CurAnim = CUR_ANIM_DESPAWN;
    atk->AttackSucceeded = 1;
    atk->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
}

/* ai_stepStrike: r5 = object, r7 = attack vars, r6 passed through */
Next ai_stepStrike(void) {
    strike_step_ai_stepStrike(G(BattleObject, R5), G(AIAttackVars, R7), R6);
    RETURN_TO_CALLER();
}

/* ── aiAttack_commitFuturePanelAndWait_80F95D4 ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    /* object flag bit dropped when the object commits to its future panel */
    OBJECT_FLAG_CLEARED_ON_PANEL_COMMIT = 0x40
};

/* Attack AI step. On the first call, commit the future panel as the current panel, start the attack
 * animation, and reserve/update the panels. Later calls count the step timer down; when it runs out,
 * set the attack step, which selects the next step. */
void commit_future_panel_and_wait(BattleObject *battle_object, AIAttackVars *ai_vars, u32 collision_address,
                                  CollisionPanelsResult *panels) {
    u32 attack_step = ai_vars->StepInitialized;

    if (attack_step != 0) {
        /* Already committed: count the step timer down. */
        s32 timer = ai_vars->StepTimer - 1;
        ai_vars->StepTimer = timer;
        if (timer <= 0) {
            ai_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        }
        return;
    }

    /* First call: commit the attack and move the object onto the future panel. */
    ai_vars->StepInitialized = AI_STEP_INITIALIZED;
    battle_object->CurAnim = CUR_ANIM_ANIM_WAIT;
    {
        u32 future_x = battle_object->FuturePanelX;
        u32 future_y = battle_object->FuturePanelY;
        battle_object->PanelX = future_x;
        battle_object->PanelY = future_y;
        remove_panel_reserve(future_x, future_y, (uintptr_t)battle_object);
    }
    set_coordinates_from_panels(battle_object);
    *panels = update_collision_panels_object_updateCollisionPanels(battle_object);
    clear_object_flags(OBJECT_FLAG_CLEARED_ON_PANEL_COMMIT, battle_object);
    collision_address =
        (uintptr_t)object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battle_object).collisionData;
    ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
}

Next aiAttack_commitFuturePanelAndWait_80F95D4(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 saved_r4 = R4, saved_r6 = R6, return_addr = LR;
    commit_future_panel_and_wait(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels);
    R4 = saved_r4;
    R6 = saved_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_woodAttackStrikeStep ── */
u32 spawn_strike_panel_pattern(u32 pattern, BattleObject *attacker, AIAttackVars *attackVars, u32 previousRow);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ObjectFlip read_object_flip(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    SHORT_STRIKE_HALF_SPAN = 0x18,                     /* half the strike travel span, in pixels */
    LONG_STRIKE_HALF_SPAN = 0x28,                      /* the same for the longer strike patterns */
    STRIKE_COUNTER_TIME_ai_woodAttackStrikeStep = 0xC, /* counter window opened as the strike lands */
    WOOD_STRIKE_SOUND = 0xB8,
    WOOD_STRIKE_EFFECT = 0x41,       /* effect parameter word without the facing byte */
    WOOD_STRIKE_EFFECT_HEIGHT = 0x20 /* effect height above the panel, in pixels */
};

/* ai_woodAttackStrikeStep (080F961A): wood attack strike state machine.
 * Element 0 starts the strike: set up the timer and sub-step, then spawn the
 * strike panel pattern. Otherwise count the timer down, and when it runs out,
 * play the strike effect at the target panel. */

/* First frame: arm the strike and spawn its panel pattern. */
static void begin_wood_strike(BattleObject *battleObj, AIAttackVars *attackVars) {
    attackVars->StepInitialized = AI_STEP_INITIALIZED;
    battleObj->CurAnim = CUR_ANIM_WAIT_TIMER;
    attackVars->StepTimer = attackVars->AttackBoost2;

    u32 halfSpan;
    if (attackVars->TimerOrCycles < AI_ATTACK_TIMER_DEFAULT) {
        halfSpan = SHORT_STRIKE_HALF_SPAN;
    } else {
        halfSpan = LONG_STRIKE_HALF_SPAN;
    }

    /* Sub-step index = full span in 16.16 / table[difficulty tier] */
    u32 difficultyTier = attackVars->AttackVariant;
    u32 divisor = byte_80F9690[difficultyTier];
    u32 span = (halfSpan << 16) << 1;
    BiosDivision division = bios_divide(span, divisor);
    attackVars->SubStepIndex = division.quotient;

    /* The division's remainder is what the pattern spawner receives as the previous row. */
    spawn_strike_panel_pattern(attackVars->TimerOrCycles, battleObj, attackVars, division.remainder);
}

/* Later frames: count down, then fire the strike effect when the timer expires. */
static void run_wood_strike(BattleObject *battleObj, AIAttackVars *attackVars) {
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    /* The previous collision address only affects a result that is not used here. */
    CounterResult counter = set_counter_time(STRIKE_COUNTER_TIME_ai_woodAttackStrikeStep, battleObj, 0);
    battleObj->CurAnim = CUR_ANIM_COUNTDOWN;
    play_sound_effect(WOOD_STRIKE_SOUND, (uintptr_t)counter.ai_data);

    /* The effect's second byte carries the object's facing. */
    u32 flip = read_object_flip(battleObj).flipped;
    u32 effectParams = (flip << 8) + WOOD_STRIKE_EFFECT;

    u32 panelX = battleObj->PanelX;
    u32 panelY = battleObj->PanelY;
    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(panelX, panelY);
    spawn_effect_object_0(pos.x, pos.y, WOOD_STRIKE_EFFECT_HEIGHT << 16, effectParams);

    /* Halfword store at AttackStep: it also clears StepInitialized. */
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
}

void wood_attack_strike_step(BattleObject *battleObj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        begin_wood_strike(battleObj, attackVars);
    } else {
        run_wood_strike(battleObj, attackVars);
    }
}

/* Entry: r5 = battle object, r7 = AI attack vars.
 * The callees run register code inside, so keep the caller's r4 to r6. */
Next ai_woodAttackStrikeStep(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    u32 savedR6 = R6;
    wood_attack_strike_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_setAttackElementAndDelay ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Element given to the attack on its first frame. */
/* Base length of the delay in frames; the sub-step index is added to it. */
#define ATTACK_DELAY_BASE 0x78

/* On the first call, set the attack element and start the delay timer. */
ExitAttackResult set_attack_step_and_delay(BattleObject *battle_object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;

        u32 delay = attack_vars->SubStepIndex + ATTACK_DELAY_BASE;
        attack_vars->StepTimer = delay;
        return ATTACK_GOES_ON;
    }

    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;

    /* A timer that was already 0 also counts as expired. */
    if (timer <= 0) {
        return exit_attack_state_object_exitAttackState(battle_object);
    }

    return ATTACK_GOES_ON;
}

Next ai_setAttackElementAndDelay(void) {
    ExitAttackResult result = set_attack_step_and_delay(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_runStepFromTable_80F96C2 ── */
/* the handlers of off_80F96D4 (typed functions, called directly) */
void ai_attack_windup_countdown_tick(BattleObject *object, AIAttackVars *attack_vars, u32 collision_address);
void ai_reserve_target_panel_step(BattleObject *battle_object, AIAttackVars *attack_vars);
AttackStep_sub_80F975A attack_step_sub_80F975A(BattleObject *battle_object, AIAttackVars *attack_vars,
                                               u32 *release_status, HighlightRegionLeftovers leftovers);
AttackTickResult_aiAttack_launchAndMoveTick_80F97C0 ai_attack_launch_and_move_tick(BattleObject *object,
                                                                                   AIAttackVars *vars, u32 entry_r4);
void panel_move_step(BattleObject *object, AIAttackVars *attackVars);
ExitAttackResult end_object_attack(BattleObject *battle_object);
/* AI attack step dispatch: runs the panel movement step that matches the
 * attack's current attack step state, through the jump table at A_off_80F96D4.
 * Each table entry is a Thumb address (bit 0 set), and the byte is used as an
 * unscaled offset into the table, as the original does. Whatever the step
 * handler leaves in its results and flags is passed on to the caller. */

/* Selectors of off_80F96D4 (a byte offset; the ROM words, in order: 0x080f96ed, 0x080f9717, 0x080f975b, 0x080f97c1, 0x080f98c1, 0x080f9933). */
enum {
    RUN_AI_ATTACK_WINDUP_COUNTDOWN_TICK_80F96EC = 0,
    RUN_AI_ATTACK_RESERVE_TARGET_PANEL_STEP_80F9716 = 4,
    RUN_AI_ATTACK_MOVE_TO_TARGET_PANEL_AND_FLASH_PATTERN_80F975A = 8,
    RUN_AI_ATTACK_LAUNCH_AND_MOVE_TICK_80F97C0 = 12,
    RUN_AI_PANEL_MOVE_STEP = 16,
    RUN_AI_ATTACK_END_CURRENT_ATTACK_80F9932 = 20,
};

/* Look up the handler for this attack's attack step and run it. */
static void run_attack_step_sub_80F96C2(AIAttackVars *attackVars, BattleObject *object) {
    u32 hitElement = attackVars->AttackStep;
    switch (hitElement) {
    case RUN_AI_ATTACK_WINDUP_COUNTDOWN_TICK_80F96EC:
        ai_attack_windup_countdown_tick(object, attackVars, 0);
        break;
    case RUN_AI_ATTACK_RESERVE_TARGET_PANEL_STEP_80F9716:
        ai_reserve_target_panel_step(object, attackVars);
        break;
    case RUN_AI_ATTACK_MOVE_TO_TARGET_PANEL_AND_FLASH_PATTERN_80F975A: {
        u32 release_status = 0;
        attack_step_sub_80F975A(object, attackVars, &release_status, (HighlightRegionLeftovers){0, 0});
        break;
    }
    case RUN_AI_ATTACK_LAUNCH_AND_MOVE_TICK_80F97C0:
        ai_attack_launch_and_move_tick(object, attackVars, 0);
        break;
    case RUN_AI_PANEL_MOVE_STEP:
        panel_move_step(object, attackVars);
        break;
    case RUN_AI_ATTACK_END_CURRENT_ATTACK_80F9932:
        end_object_attack(object);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

Next aiAttack_runStepFromTable_80F96C2(void) {
    u32 saved_r4 = R4;
    run_attack_step_sub_80F96C2(G(AIAttackVars, R7), G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupCountdownTick_80F96EC ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    WINDUP_COUNTER_TIME_aiAttack_windupCountdownTick_80F96EC =
        6,                 /* counter time given to the object when the wind-up starts */
    ATTACK_STEP_MARKED = 4 /* attack step set when the attack timer has run out */
};

/* AI attack wind-up tick. On the first tick, start the wind-up animation and
 * counter time and load the attack duration into the step timer. On later
 * ticks, count the timer down and mark the attack step when it runs out. */
void ai_attack_windup_countdown_tick(BattleObject *object, AIAttackVars *attack_vars, u32 collision_address) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_STEP_BACK; /* wind-up pose: the object steps back before the attack */

        set_counter_time(WINDUP_COUNTER_TIME_aiAttack_windupCountdownTick_80F96EC, object, collision_address);

        u16 duration = attack_vars->AttackDuration;
        attack_vars->StepTimer = duration;

        /* The flags are those of the last compare made while setting the counter time. */
        return;
    }

    u16 before = attack_vars->StepTimer;
    s32 remaining = before - 1;
    attack_vars->StepTimer = remaining;

    if (remaining > 0) {
    } else {
        attack_vars->AttackStep = ATTACK_STEP_MARKED;
        /* The original stores AttackStep as a halfword, which also clears
         * StepInitialized (the byte after it). */
        attack_vars->StepInitialized = 0;
    }

    /* The final flags are never negative, zero or overflowed here. Carry is clear
     * only if the timer was already zero, so the countdown borrowed. */
}

Next aiAttack_windupCountdownTick_80F96EC(void) {
    ai_attack_windup_countdown_tick(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_reserveTargetPanelStep_80F9716 ── */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
BattlePositionResult select_battle_position(BattleObject *target, u32 usePositionTable, BattleObject *battleObject);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* aiAttack_reserveTargetPanelStep_80F9716: 080F9716-080F975A THUMB, bn6f asm31.s:150193
 *
 * First call (StepInitialized == 0): claim the attack, reserve our panel, pick the
 * target panel, and start the 3-step timer. Later calls: count the timer down;
 * when it runs out, set AttackStep to 8. */

void ai_reserve_target_panel_step(BattleObject *battle_object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        /* First step: claim the attack and reserve our panel. */
        u32 panel_x;
        u32 panel_y;
        BattlePositionResult target_panel;

        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_object->CurAnim = CUR_ANIM_DESPAWN;
        panel_x = battle_object->PanelX;
        panel_y = battle_object->PanelY;
        battle_object->FuturePanelX = panel_x;
        battle_object->FuturePanelY = panel_y;
        reserve_panel(panel_x, panel_y, (ObjectHeader *)battle_object);

        /* Pick the target panel and store it. */
        target_panel = select_battle_position(attack_vars->TargetObjectPtr, attack_vars->AttackVariant, battle_object);
        attack_vars->TargetPanelX = target_panel.x;
        attack_vars->TargetPanelY = target_panel.y;
        attack_vars->AttackBoost2 = target_panel.index;

        object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battle_object);

        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
        /* Picking the panel leaves carry and overflow clear, as comparing 0 with 1 does. */
    } else {
        /* Later steps: count the timer down; at zero, set the attack step. */
        u32 old_timer = attack_vars->StepTimer;
        s32 new_timer = old_timer - 1;

        attack_vars->StepTimer = new_timer;
        if (new_timer > 0) {
        } else {
            attack_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        }
    }
}

Next aiAttack_reserveTargetPanelStep_80F9716(void) {
    ai_reserve_target_panel_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToTargetPanelAndFlashPattern_80F975A ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);
HighlightRegionLeftovers highlight_pattern_panels(u32 pattern, BattleObject *object);

/* aiAttack_moveToTargetPanelAndFlashPattern_80F975A: one step of the AI attack that moves to the target panel and then flashes a panel pattern. */

enum {
    /* Assumed terminator of the highlight pattern lists, which the highlight loop leaves as its result. */
    PANEL_PATTERN_END = 0x7F,
    /* The pattern is highlighted in alternating windows of 4 ticks. */
    CHARGE_WINDOW_SHIFT = 3,
    CHARGE_WINDOW_PHASE_SHIFT = 2
};

/* What one step leaves for its caller. */

/* First step: move to the target panel, hide from collisions and start the step timer. */
static AttackStep_sub_80F975A start_attack_sub_80F975A(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                       u32 *release_status) {
    AttackStep_sub_80F975A step;
    u32 target_x;
    u32 target_y;
    u32 slot;
    u32 remaining;

    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    target_x = attack_vars->TargetPanelX;
    target_y = attack_vars->TargetPanelY;
    battle_object->PanelX = target_x;
    battle_object->PanelY = target_y;

    set_coordinates_from_panels(battle_object);
    update_collision_panels_object_updateCollisionPanels(battle_object);
    battle_object->CurAnim = dword_80F97BC[attack_vars->AttackBoost2];
    battle_object->Z16 = BATTLE_OBJ_Z16_INACTIVE;
    set_sprite_no_shadow((ObjectHeader *)battle_object);
    clear_collision_region_object_clearCollisionRegion(battle_object);
    release_matching_slot((uintptr_t)battle_object, &slot, &remaining);
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
    attack_vars->ChargeCycles = 0;

    *release_status = 1;
    step.value = 0;
    step.flag_value = 0;
    step.carry = true;
    step.leftovers = (HighlightRegionLeftovers){slot, remaining};
    return step;
}

/* Later steps: count down the step timer, flashing the pattern panels while it runs. */
static AttackStep_sub_80F975A charge_step_sub_80F975A(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                      HighlightRegionLeftovers leftovers) {
    AttackStep_sub_80F975A step;
    u16 old_timer = attack_vars->StepTimer;

    step.leftovers = leftovers;
    attack_vars->StepTimer = old_timer - 1;

    if (old_timer <= 1) {
        /* Timer ran out: move on to the next attack step. */
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        step.value = AI_ATTACK_STEP_INTRO;
        step.flag_value = AI_ATTACK_STEP_INTRO;
        step.carry = old_timer != 0;
        return step;
    }

    {
        u32 charge = attack_vars->ChargeCycles + 1;
        u32 window = charge >> CHARGE_WINDOW_SHIFT;
        bool dark_window = ((charge >> CHARGE_WINDOW_PHASE_SHIFT) & 1) != 0;

        attack_vars->ChargeCycles = charge;
        step.carry = true;

        if (dark_window) {
            step.value = window;
            step.flag_value = window;
            return step;
        }

        step.leftovers = highlight_pattern_panels(attack_vars->AttackBoost2, battle_object);
        step.value = PANEL_PATTERN_END;
        step.flag_value = 0;
        return step;
    }
}

/* The first call starts the attack; once the step-initialized flag is set, later calls keep charging. */
AttackStep_sub_80F975A attack_step_sub_80F975A(BattleObject *battle_object, AIAttackVars *attack_vars,
                                               u32 *release_status, HighlightRegionLeftovers leftovers) {
    if (attack_vars->StepInitialized == 0) {
        return start_attack_sub_80F975A(battle_object, attack_vars, release_status);
    }
    return charge_step_sub_80F975A(battle_object, attack_vars, leftovers);
}

/* aiAttack_moveToTargetPanelAndFlashPattern_80F975A(r5 = battle object, r7 = attack vars) -> r0-r3, flags */
Next aiAttack_moveToTargetPanelAndFlashPattern_80F975A(void) {
    u32 caller_r4 = R4, caller_r6 = R6, return_addr = LR;
    AttackStep_sub_80F975A step =
        attack_step_sub_80F975A(G(BattleObject, R5), G(AIAttackVars, R7), &R1, (HighlightRegionLeftovers){R2, R3});
    R0 = step.value, R2 = step.leftovers.row_or_lookup_address, R3 = step.leftovers.row_index_or_flip_mode;
    SET_FLAGS_CMP(step.carry, 1);
    SET_FLAGS_NZ(step.flag_value);
    R4 = caller_r4, R6 = caller_r6, LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_launchAndMoveTick_80F97C0 ── */
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void spawn_object_illusion_spawn_illusionObject(u32 variant, BattleObject *object);

/* Attack state values and tuning constants. */
enum {
    SELF_COLLISION_TYPE = 0x35,
    TARGET_COLLISION_TYPE = 2,
    HIT_MODIFIER_BASE_aiAttack_launchAndMoveTick_80F97C0 = 3,
    COLLISION_REGION_ATTACK = 4,
    SOUND_ATTACK_LAUNCH = 0x13C,
    ATTACK_STEP_TIMED_OUT = 0x10 /* next attack step */
};
#define LAUNCH_DIVIDEND_SCALE 0x280000u /* 0x28 << 16 */

/* First tick: arm the collision data, launch the attack, and set its velocity and step timer. */
static AttackTickResult_aiAttack_launchAndMoveTick_80F97C0 attack_launch(BattleObject *object, AIAttackVars *vars) {
    AttackTickResult_aiAttack_launchAndMoveTick_80F97C0 result = {0};
    u32 damage;
    CollisionData *collision;
    u32 direction, tier_offset, speed_x, speed_y;
    u32 boost, numerator;

    vars->StepInitialized = AI_STEP_INITIALIZED;
    refresh_collision_data(object, HIT_MODIFIER_BASE_aiAttack_launchAndMoveTick_80F97C0, SELF_COLLISION_TYPE,
                           TARGET_COLLISION_TYPE);

    damage = vars->DamageAndExtraDamage;
    collision = object->CollisionDataPtr;
    collision->SelfDamage = damage & 0xFFFF;
    collision->StaminaDamageCounterDisabler = (damage >> 16) & 0xFF;
    set_collision_region_object_setCollisionRegion(object, COLLISION_REGION_ATTACK);
    object->Z16 = 0;
    set_sprite_shadow_flags((ObjectHeader *)object);
    play_sound_effect(SOUND_ATTACK_LAUNCH, (uintptr_t)collision);

    direction = front_direction_of(object).facing_multiplier;

    /* Speed comes from the difficulty tier's table entry: two 32-bit words. */
    tier_offset = vars->AttackVariant << 3;
    speed_x = byte_80F9884[tier_offset / sizeof(*byte_80F9884)];
    speed_y = byte_80F9884[tier_offset / sizeof(*byte_80F9884) + 1];
    object->XVelocity = speed_x * direction;

    boost = vars->AttackBoost2;
    object->YVelocity = speed_y * dword_80F98A8[boost];

    numerator = LAUNCH_DIVIDEND_SCALE * dword_80F98B0[boost];
    vars->StepTimer = bios_divide(numerator, speed_x).quotient;

    /* No carry or overflow at the end of this path. */
    result.cmp_lhs = 0;
    result.cmp_rhs = 1;
    /* N and Z come from the horizontal speed. */
    result.result_flags = speed_x;
    return result;
}

/* Later ticks: move one step, check for a new panel, and count down the step timer. */
static AttackTickResult_aiAttack_launchAndMoveTick_80F97C0 attack_fly(BattleObject *object, AIAttackVars *vars) {
    AttackTickResult_aiAttack_launchAndMoveTick_80F97C0 result = {0};
    u32 collision_flags, alliance_mask, old_panel_x, old_step;
    u32 row_magnitude = 0;
    s32 step_left;

    /* A hit on the other side takes the attack out of its collision region. */
    collision_flags = object->CollisionDataPtr->FlagsFromCollision;
    alliance_mask = launch_alliance_masks[object->Alliance];
    if ((collision_flags & alliance_mask) != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    /* Both positions advance as whole 32-bit words. */
    *(u32 *)&object->X += object->XVelocity;
    *(u32 *)&object->YFraction += object->YVelocity;

    old_panel_x = object->PanelX;
    update_object_panels_with_row_magnitude(object, &row_magnitude);
    update_collision_panels_object_updateCollisionPanels(object);

    /* Moved to a new panel. */
    if (object->PanelX != old_panel_x) {
        set_collision_region_object_setCollisionRegion(object, COLLISION_REGION_ATTACK);
        spawn_object_illusion_spawn_illusionObject(object->CurAnim, object);
    }

    /* Count down the step timer; at zero or below, the attack times out. */
    old_step = vars->StepTimer;
    step_left = old_step - 1;
    vars->StepTimer = step_left;
    if (step_left > 0) {
        result.result_flags = step_left;
    } else {
        vars->StepAndInitFlag = ATTACK_STEP_TIMED_OUT;
        result.result_flags = ATTACK_STEP_TIMED_OUT;
    }

    /* C and V come from counting down the timer. */
    result.cmp_lhs = old_step;
    result.cmp_rhs = 1;
    return result;
}

AttackTickResult_aiAttack_launchAndMoveTick_80F97C0 ai_attack_launch_and_move_tick(BattleObject *object,
                                                                                   AIAttackVars *vars, u32 saved_word) {
    if (vars->StepInitialized == 0) {
        return attack_launch(object, vars);
    }
    return attack_fly(object, vars);
}

/* aiAttack_launchAndMoveTick_80F97C0: r5 = battle object, r7 = AI attack vars.
 * Sets the flags; r4 and r5 are kept. */
Next aiAttack_launchAndMoveTick_80F97C0(void) {
    u32 object_address = R5;
    AttackTickResult_aiAttack_launchAndMoveTick_80F97C0 result =
        ai_attack_launch_and_move_tick(G(BattleObject, R5), G(AIAttackVars, R7), R4);
    R5 = object_address;
    SET_FLAGS_CMP(result.cmp_lhs, result.cmp_rhs);
    SET_FLAGS_NZ(result.result_flags);
    RETURN_TO_CALLER();
}

/* ── ai_panelMoveStep ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);

enum {
    PANEL_MOVE_CLEARED_OBJECT_FLAGS = 0x40, /* object flag dropped when the move is committed */
    PANEL_MOVE_HIT_MODIFIER_BASE = 3,
    PANEL_MOVE_SELF_COLLISION_ARG = 0x10, /* picks the object's own collision type */
    PANEL_MOVE_TARGET_COLLISION_ARG = 2   /* picks the collision type it can hit */
};

/* First call: move the object onto its reserved panel and set up its collision.
 * Later calls: count the step timer down and advance the attack when it expires. */
void panel_move_step(BattleObject *object, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized != 0) {
        /* Advance to the next attack step when the timer expires. */
        if (attackVars->StepTimer-- <= 1) {
            attackVars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
        }
        return;
    }

    attackVars->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_ANIM_WAIT;

    /* Move onto the reserved panel and release its reservation. */
    u8 panelX = object->FuturePanelX;
    u8 panelY = object->FuturePanelY;
    object->PanelX = panelX;
    object->PanelY = panelY;
    set_coordinates_from_panels(object);
    remove_panel_reserve(panelX, panelY, (uintptr_t)object);
    update_collision_panels_object_updateCollisionPanels(object);

    clear_object_flags(PANEL_MOVE_CLEARED_OBJECT_FLAGS, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    update_collision_data(object, PANEL_MOVE_HIT_MODIFIER_BASE, PANEL_MOVE_SELF_COLLISION_ARG,
                          PANEL_MOVE_TARGET_COLLISION_ARG);
    set_collision_region_object_setCollisionRegion(object, 1);

    /* Both collision fields use the low part of the damage word. */
    u16 damage = object->DamageAndStaminaDamageCounterDisabler;
    CollisionData *collision = object->CollisionDataPtr;
    collision->SelfDamage = damage;
    collision->StaminaDamageCounterDisabler = damage;

    claim_status_slot(0, 0, object);
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
}

Next ai_panelMoveStep(void) {
    panel_move_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_endCurrentAttack_80F9932 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* End the battle object's current attack: a plain forwarder to object_exitAttackState,
 * handing back what that reports. */
ExitAttackResult end_object_attack(BattleObject *battle_object) {
    return exit_attack_state_object_exitAttackState(battle_object);
}

Next aiAttack_endCurrentAttack_80F9932(void) {
    ExitAttackResult result = end_object_attack(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_tenguPickRandomPanelPreferOtherRow_80F993A ── */
ListedPanel pick_panel_preferring_other_row(u32 required, u32 forbidden, BattleObject *object);
/* ai_tenguPickRandomPanelPreferOtherRow_80F993A(r2, r3 = panel flags, r5 = battle object) -> r0 = column, r1 = row */
Next ai_tenguPickRandomPanelPreferOtherRow_80F993A(void) {
    ListedPanel pick = pick_panel_preferring_other_row(R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    RETURN_TO_CALLER();
}

/* ── battle_findPanelRowOppositeSide ── */
PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);

typedef struct {
    u32 found_row; /* 0 if no row qualifies */
    u32 start_row; /* panel row the search started from */
} OppositeSideRowSearch;

/* Find the closest row, searching from the other side of the arena, that has a panel
 * passing the flag filters. The search starts from the panel row of `row_source`
 * and uses the alliance of `object`. */
static OppositeSideRowSearch find_panel_row_opposite_side(BattleObject *row_source, BattleObject *object,
                                                          u32 required_panel_flags, u32 forbidden_panel_flags,
                                                          u32 caller_value) {
    u32 start_row = row_source->PanelY;
    u32 alliance = object->Alliance;
    PanelSearchWithCompare found = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(
        alliance, start_row, required_panel_flags, forbidden_panel_flags, caller_value, object);

    return (OppositeSideRowSearch){found.search.position, start_row};
}

/* battle_findPanelRowOppositeSide(r0 = row source object, r2 = required panel flags,
 * r3 = forbidden panel flags, r5 = battle object) -> r0 = row, r1 = starting row */
Next battle_findPanelRowOppositeSide(void) {
    u32 required_flags = R2, forbidden_flags = R3, caller_value = R4, object = R5;
    OppositeSideRowSearch result = find_panel_row_opposite_side(G(BattleObject, R0), G(BattleObject, object),
                                                                required_flags, forbidden_flags, caller_value);
    R0 = result.found_row;
    R1 = result.start_row, R2 = required_flags, R3 = forbidden_flags, R4 = caller_value, R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_tenguPickRandomBackPanelOffTargetRow_80F9992 ── */
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);

/* Pick a random panel of the object's back column that passes the flags, outside the target's row. Column 0: none. */
static PickedPanelWithValue pick_back_column_panel(BattleObject *target, u32 required, u32 forbidden,
                                                   BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    u32 back_column = object->Alliance == 0 ? 1 : PANEL_PICK_COLUMNS;
    u32 count = scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(back_column, target->PanelY, required,
                                                                            forbidden, panels);
    if (count == 0) {
        return (PickedPanelWithValue){0, PANEL_PICK_ROWS + 1, forbidden};
    }
    return pick_listed_panel(panels, count);
}

/* ai_tenguPickRandomBackPanelOffTargetRow_80F9992(r0 = target, r2, r3 = panel flags, r5 = battle object)
 * -> r0 = column, r1 = row, r3 */
Next ai_tenguPickRandomBackPanelOffTargetRow_80F9992(void) {
    PickedPanelWithValue pick = pick_back_column_panel(G(BattleObject, R0), R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── ai_spawnForwardCollisionLine ── */
/* Battle-object type of a collision region, and the element and damage-disabler
 * setup the original passes when it spawns one. */
static const u32 FORWARD_LINE_PANELS = 3; /* panels ahead of the attacker that get a region */
static const u32 COLLISION_REGION_OBJECT_TYPE_ai_spawnForwardCollisionLine =
    3;                                                /* battle object type of a collision region */
static const u32 COLLISION_REGION_FLAGS = 0x0400FF01; /* element and damage-disabler setup of a region */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_spawnForwardCollisionLine(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* The last four returned values are not used by this part. */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline void call_object_spawnCollisionRegion_ai_spawnForwardCollisionLine(u32 panel_x, u32 panel_y, u32 element,
                                                                                 u32 spawn_z, u32 spawn_params,
                                                                                 BattleObject *template_obj, u32 damage,
                                                                                 u32 region_colors) {
    spawn_collision_region_impl(panel_x, panel_y, element, spawn_z, spawn_params, template_obj, damage, region_colors);
}

/* Spawn a collision region on each of the panels ahead of the attacker. */
void spawn_forward_collision_line(BattleObject *attacker_address, BattleObject *attacker, AIAttackVars *attack_vars) {
    for (u32 distance = 1; distance <= FORWARD_LINE_PANELS; ++distance) {
        u32 front_direction = call_object_getFrontDirection_ai_spawnForwardCollisionLine(attacker_address);
        u32 panel_x = attacker->PanelX + front_direction * distance;
        u32 panel_y = attacker->PanelY;
        u32 init_flag = attack_vars->HitElementFlags;
        /* Damage and ExtraDamage are read as one 32-bit word */
        u32 damage = attack_vars->Damage | (attack_vars->ExtraDamage << 16);

        call_object_spawnCollisionRegion_ai_spawnForwardCollisionLine(
            panel_x, panel_y, init_flag, 0, COLLISION_REGION_FLAGS, attacker_address, damage,
            COLLISION_REGION_OBJECT_TYPE_ai_spawnForwardCollisionLine);
    }
}

Next ai_spawnForwardCollisionLine(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    spawn_forward_collision_line(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_highlightPanelsInFront_80F99FC ── */
FrontDirection front_direction_of(BattleObject *obj);
highlight_result highlight_panel(u32 panel, u32 arg1);

#define HIGHLIGHT_RANGE 3

/* Highlight the three panels in front of a battle object, along its row. */
static void highlight_row_ahead(BattleObject *obj) {
    for (u32 distance = 1; distance <= HIGHLIGHT_RANGE; distance++) {
        /* front direction is the X step the object is facing */
        u32 direction = front_direction_of(obj).facing_multiplier;
        u32 panelX = obj->PanelX + direction * distance;
        u32 panelY = obj->PanelY;

        highlight_panel(panelX, panelY);
    }
}

/* The same highlight for callers that need no result; obj is the object to
 * read, so its guest address is not used. */
void highlight_panels_ahead(BattleObject *obj) {
    highlight_row_ahead(obj);
}

Next aiAttack_highlightPanelsInFront_80F99FC(void) {
    highlight_row_ahead(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_spawnStrikePanelPattern ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_spawnStrikePanelPattern(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 get_strike_column_depth(BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

StrikeChildSpawn spawn_strike_child(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                    BattleObject *parent, u32 damage);
/* generated wrapper: ai_spawnStrikeAttackChild_80CCFAC calls its typed function spawn_strike_child directly (C values, no guest registers) */
static inline u32 call_ai_spawnStrikeAttackChild_80CCFAC(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                         u32 spawn_params, BattleObject *parent, u32 damage) {
    return spawn_strike_child(panel_x, panel_y, element, spawn_z, spawn_params, parent, damage).panel_x_or_flag;
}

enum {
    STRIKE_PATTERN_COUNT = 8,
    PANELS_PER_PATTERN = 3,
    MIRRORED_COLUMN_SUM_ai_spawnStrikePanelPattern =
        7 /* a column and its mirror image on the other side add up to this */
};

/* Each pattern contains three (column, row, strike type) entries. */
u32 spawn_strike_panel_pattern(u32 pattern, BattleObject *attacker, AIAttackVars *attackVars, u32 previousRow) {
    if (pattern >= STRIKE_PATTERN_COUNT) {
        return previousRow;
    }

    const Rec_byte_80F9A94 *entries = &byte_80F9A94[pattern * PANELS_PER_PATTERN];
    u32 direction = call_object_getFrontDirection_ai_spawnStrikePanelPattern(attacker);
    u32 depth = get_strike_column_depth(attacker);
    u32 columnOffset = (0u - direction) * depth;
    u32 row = previousRow;

    for (u32 i = 0; i < PANELS_PER_PATTERN; ++i) {
        const Rec_byte_80F9A94 *entry = &entries[i];
        u32 column = entry->unk_00;
        row = entry->unk_01;
        u32 strikeType = entry->unk_02;

        /* Mirror the pattern for the opposing side, then adjust its depth. */
        if (attacker->Alliance == 0) {
            column = MIRRORED_COLUMN_SUM_ai_spawnStrikePanelPattern - column;
        }
        column += columnOffset;

        u32 wantedClear = dword_80F9AE4;
        u32 checkedIndex = wantedClear;
        PanelTest panel = test_panel_with_checked_index(column, row, dword_80F9AE0, wantedClear, &checkedIndex);
        if (!panel.check.result) {
            continue;
        }

        /* Pack the strike type and attack settings into the child's parameters. */
        u32 params = attackVars->AttackVariant | (strikeType << 8) | (attackVars->AttackBoost2 << 16) |
                     (attackVars->SubStepIndex << 24);
        u32 damage = attackVars->DamageAndExtraDamage;
        u32 initFlag = attackVars->HitElementFlags;

        row = call_ai_spawnStrikeAttackChild_80CCFAC(column, row, initFlag, checkedIndex, params, attacker, damage);
    }

    return row;
}

Next ai_spawnStrikePanelPattern(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    spawn_strike_panel_pattern(R0, G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_getStrikeColumnDepth ── */
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);

enum {
    STRIKE_FIRST_COLUMN = 1,
    STRIKE_LAST_COLUMN = 6,
    STRIKE_LIMIT_COLUMN_ENEMY = 3, /* the column up to which the strike counts, by alliance */
    STRIKE_LIMIT_COLUMN_PLAYER = 4,
    STRIKE_PANEL_LIST_SIZE = 0x18
};

/* How many columns a strike reaches: from the own end of the field, find the first column with a panel that stops it,
 * and count from there to the limit column. Never negative. */
u32 get_strike_column_depth(BattleObject *object) {
    u8 panels[STRIKE_PANEL_LIST_SIZE];
    s32 direction = front_direction_of(object).facing_multiplier;
    const u32 *filter = &strike_stop_filters[object->Alliance * 2];
    s32 column = object->Alliance == 0 ? STRIKE_FIRST_COLUMN : STRIKE_LAST_COLUMN;
    while (scan_panel_column(column, panels, filter[0], filter[1]).count == 0) {
        column += direction;
        if (column < STRIKE_FIRST_COLUMN || column >= STRIKE_LAST_COLUMN) {
            break;
        }
    }
    s32 limit = object->Alliance == 0 ? STRIKE_LIMIT_COLUMN_PLAYER : STRIKE_LIMIT_COLUMN_ENEMY;
    s32 depth = (limit - column) * direction;
    return depth > 0 ? depth : 0;
}

/* ai_getStrikeColumnDepth(r5 = battle object) -> r0 */
Next ai_getStrikeColumnDepth(void) {
    R0 = get_strike_column_depth(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickPositionForTargetPanel_80F9B4C ── */
/* Battle AI: pick the panel position an attack should aim at. The position table
 * has 7 (x, y, index) records; the last record's index is the fallback. */
enum {
    POSITION_TABLE_ENTRIES = 7, /* records in byte_80F9BB8 searched for a panel match */
    MIRROR_X_MAX = 7,           /* x is mirrored across the 8-column grid: x -> 7 - x */
    SPECIAL_PANEL_ROW = 3,      /* the row that selects the special position */
    SPECIAL_POSITION_INDEX = 3, /* position entry used for the special row */
    POSITION_PAIR_BYTES = 2     /* bytes per (x, y) pair in byte_80F9BD4 */
};

BattlePositionResult select_battle_position(BattleObject *target, u32 usePositionTable, BattleObject *battleObject) {
    u32 targetX = target->PanelX;
    u32 targetY = target->PanelY;
    bool mirrored = battleObject->Alliance != 0;
    u32 index = 0;

    if (!usePositionTable) {
        /* Fixed position: the special index only on the special row. */
        if (targetY == SPECIAL_PANEL_ROW) {
            index = SPECIAL_POSITION_INDEX;
        }
    } else {
        /* The last record also supplies the fallback for unmatched panels. */
        for (u32 i = 0; i < POSITION_TABLE_ENTRIES; i++) {
            u32 x = byte_80F9BB8[i].unk_00;
            u32 y = byte_80F9BB8[i].unk_01;
            index = byte_80F9BB8[i].unk_02;

            if (mirrored) {
                x = MIRROR_X_MAX - x;
            }

            if (x == targetX && y == targetY) {
                break;
            }
        }
    }

    /* Address of the chosen (x, y) pair, returned to the caller. */
    u32 entry = A_byte_80F9BD4 + index * POSITION_PAIR_BYTES;
    u32 x = byte_80F9BD4[index].unk_00;
    u32 y = byte_80F9BD4[index].unk_01;

    if (mirrored) {
        x = MIRROR_X_MAX - x;
    }

    return (BattlePositionResult){x, y, index, entry};
}

Next aiAttack_pickPositionForTargetPanel_80F9B4C(void) {
    BattlePositionResult result = select_battle_position(G(BattleObject, R0), R1, G(BattleObject, R5));
    R0 = result.x;
    R1 = result.y;
    R2 = result.index;
    RETURN_TO_CALLER();
}

/* ── battle_highlightPatternPanels ── */
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    MIRROR_COLUMN_SUM = 7, /* a panel column and its mirror on the other side add up to this */
};

/* Highlight a fixed pattern of panels for the object's attack. */
HighlightRegionLeftovers highlight_pattern_panels(u32 pattern, BattleObject *object) {
    const Rec_byte_80F9C0C *origin = &byte_80F9C0C[pattern];
    u32 x = origin->unk_00;
    u32 y = origin->unk_01;
    u32 alliance = object->Alliance;

    /* Mirror the pattern origin for the opposing alliance. */
    if (alliance != 0) {
        x = MIRROR_COLUMN_SUM - x;
    }

    u32 shape = byte_80F9C18[pattern];
    u32 directionFlip = object->DirectionFlip;
    u32 flipArgs = (directionFlip << 8) | object->Alliance;

    return highlight_panel_region(x, y, shape, flipArgs);
}

Next battle_highlightPatternPanels(void) {
    HighlightRegionLeftovers leftovers = highlight_pattern_panels(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawn_illusionObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_spawn_illusionObject(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

illusion_spawn_result spawn_illusion_object(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 extra0,
                                            u32 extra1);

enum {
    ILLUSION_BASE_PARAMS = 0x808,   /* fixed part of the illusion's parameter word */
    ILLUSION_EXTRA_VAR = 0x8318,    /* first extra var stored in the illusion */
    ILLUSION_FLAG_WORD = 0x0101000F /* second extra var: the illusion's flag word */
};

/* Spawn an illusion at the object's position, matching its facing direction. */
void spawn_object_illusion_spawn_illusionObject(u32 variant, BattleObject *object) {
    u32 flip = call_object_getFlip_spawn_illusionObject(object);
    u32 appearance = ((variant << 16) | (flip << 24)) + ILLUSION_BASE_PARAMS;
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    spawn_illusion_object(x, y, z, appearance, object, ILLUSION_EXTRA_VAR, ILLUSION_FLAG_WORD);
}

Next spawn_illusionObject(void) {
    u32 saved_r5 = R5;
    spawn_object_illusion_spawn_illusionObject(R0, G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}
