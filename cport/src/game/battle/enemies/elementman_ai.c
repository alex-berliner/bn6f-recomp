/*
 * battle/enemies/elementman_ai.c
 * The AI of ElementMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchScript ── */

/* the handlers of off_8100304 (typed functions, called directly) */
void boss_advance_turn(BattleObject *battleObj, Rec_boss_advance_turn_aiState *aiState, AIAttackVars *arg,
                       u32 *boss_attack);

/* Selectors of off_8100304 (a byte offset; the ROM words, in order: 0x08100309). */
enum {
    RUN_AI_BOSS_TURN_THINK = 0,
};

/* Run the AI script that the battle object's AI state currently selects. */
static void ai_dispatch_script(BattleObject *object, u32 boss_attack) {
    AIDataBlocks *blocks = (AIDataBlocks *)object->AIDataPtr;

    /* The script id is a byte offset into the table of script handlers. */
    u32 script_id = blocks->State.ScriptId;

    switch (script_id) {
    case RUN_AI_BOSS_TURN_THINK: {
        u32 boss_attack_out = boss_attack;
        boss_advance_turn(object, (Rec_boss_advance_turn_aiState *)&blocks->State, &blocks->AttackVars,
                          &boss_attack_out);
        break;
    }
    default: /* out of domain: byte offset 4 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf70fb550) */
        break;
    }
}

/* ai_dispatchScript(r5 = battle object); the script's own results are left in the registers. */
Next ai_dispatchScript(void) {
    u32 saved_r7 = R7, saved_r5 = R5;
    ai_dispatch_script(G(BattleObject, R5), R3);
    R7 = saved_r7;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_bossTurnThink ── */
void init_targeted_attack_state(AIAttackVars *attackVars, BattleObject *battleObject);
/* generated wrapper: ai_bossInitTargetedAttack_81005A6 calls its typed function init_targeted_attack_state directly (C values, no guest registers) */
static inline void call_ai_bossInitTargetedAttack_81005A6(BattleObject *battleObject, AIAttackVars *attackVars,
                                                          u32 *boss_attack) {
    init_targeted_attack_state(attackVars, battleObject);
    *boss_attack = (uintptr_t)attackVars;
}

void init_ai_attack_vars_sub_8100614(BattleObject *battle_object, AIAttackVars *ai_vars);
/* generated wrapper: ai_bossInitAttack2_8100614 calls its typed function init_ai_attack_vars_sub_8100614 directly (C values, no guest registers) */
static inline void call_sub_8100614(BattleObject *battle_object, AIAttackVars *ai_vars, u32 *boss_attack) {
    init_ai_attack_vars_sub_8100614(battle_object, ai_vars);
    *boss_attack = (uintptr_t)ai_vars;
}

void init_boss_attack(BattleObject *bossObject, AIAttackVars *attackVars);
/* generated wrapper: ai_bossAttackInit calls its typed function init_boss_attack directly (C values, no guest registers) */
static inline void call_ai_bossAttackInit(BattleObject *bossObject, AIAttackVars *attackVars, u32 *boss_attack) {
    init_boss_attack(bossObject, attackVars);
    *boss_attack = (uintptr_t)attackVars;
}

void setup_panel_choose(BattleObject *object, AIAttackVars *attack_vars);
/* generated wrapper: ai_attack10SetupPanelChoose calls its typed function setup_panel_choose directly (C values, no guest registers) */
static inline void call_ai_attack10SetupPanelChoose(BattleObject *object, AIAttackVars *attack_vars) {
    setup_panel_choose(object, attack_vars);
}

void start_panel_choose_attack(BattleObject *object, AIAttackVars *attackVars);
/* generated wrapper: aiAttack_setupPanelPickerAttack_810055C calls its typed function start_panel_choose_attack directly (C values, no guest registers) */
static inline void call_aiAttack_setupPanelPickerAttack_810055C(BattleObject *object, AIAttackVars *attackVars) {
    start_panel_choose_attack(object, attackVars);
}

AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
BossSlot4AttackInit init_boss_attack_slot4(BattleObject *owner, AIAttackVars *attack_vars);
BossInitAttack0Result init_boss_attack0(BattleObject *bossObj, AIAttackVars *attackVars);

enum {
    ATTACKS_PER_CYCLE_ai_bossTurnThink = 3, /* attacks made before the cycle starts over */
    SKIPPED_TURNS = 3,                      /* turns added to the counter to shorten the next wait */

    /* values of the boss's extra variable that select its special attack */
    BOSS_ATTACK_PANELS_SET_2 = 1,
    BOSS_ATTACK_TARGETED = 2,
    BOSS_ATTACK_TARGET_PLAYER = 3,
    BOSS_ATTACK_STEP_0 = 4
};

/* Advances the boss's turn counter and, once the per-difficulty turn limit is
 * reached, picks the next attack.
 * attack_slot and boss_attack receive what the started attack leaves for the caller:
 * the attack slot value and the address of the attack vars. */
static void advance_boss_turn(BattleObject *battleObj, Rec_boss_advance_turn_aiState *aiState, AIAttackVars *arg,
                              u32 incomingDifficulty, u32 *attack_slot, u32 *boss_attack) {
    /* Turn limit for this AI difficulty tier, from a small byte table */
    AiTierResult difficulty = get_ai_difficulty_tier(battleObj, incomingDifficulty);
    *attack_slot = (uintptr_t)battleObj->AIDataPtr->TargetObjectPtr;

    u32 turnLimit = dword_810039C[difficulty.tier];
    u32 turnCounter = aiState->TurnCounter;

    if (turnCounter < turnLimit) {
        /* Not enough turns yet: count this one and run the panel picker */
        aiState->TurnCounter = turnCounter + 1;
        call_aiAttack_setupPanelPickerAttack_810055C(battleObj, arg);
        return;
    }

    aiState->TurnCounter = 0;

    if (aiState->AttackCounter >= ATTACKS_PER_CYCLE_ai_bossTurnThink) {
        /* Full attack cycle done: reset the counters and start the next cycle */
        aiState->TurnCounter += SKIPPED_TURNS;
        aiState->AttackCounter = 0;
        aiState->StepCounter = 0;
        aiState->AggressionFlag = 0;
        call_ai_attack10SetupPanelChoose(battleObj, arg);
        return;
    }

    aiState->AttackCounter++;

    /* The step counter toggles every attack; the step decides the attack kind */
    u32 oldStep = aiState->StepCounter;
    aiState->StepCounter = 1 ^ oldStep;

    if (oldStep != 0) {
        /* Attack chosen by the boss's extra variable */
        switch (battleObj->ExtraWord60) {
        case BOSS_ATTACK_TARGETED:
            call_ai_bossInitTargetedAttack_81005A6(battleObj, arg, boss_attack);
            return;
        case BOSS_ATTACK_STEP_0: {
            BossInitAttack0Result started = init_boss_attack0(battleObj, arg);
            *attack_slot = started.attackSlotValue;
            *boss_attack = started.attackVarsAddr;
            return;
        }
        case BOSS_ATTACK_PANELS_SET_2:
            call_sub_8100614(battleObj, arg, boss_attack);
            return;
        case BOSS_ATTACK_TARGET_PLAYER:
            call_ai_bossAttackInit(battleObj, arg, boss_attack);
            return;
        default:
            break;
        }
    } else {
        /* Aggression flag toggles; a turn is skipped on the 0 -> 1 change */
        u32 aggression = aiState->AggressionFlag;
        aiState->AggressionFlag = 1 ^ aggression;
        if (aggression == 0) {
            aiState->TurnCounter += SKIPPED_TURNS;
        }
    }

    BossSlot4AttackInit started = init_boss_attack_slot4(battleObj, arg);
    *attack_slot = started.attackSlotValue;
    *boss_attack = started.attackVarsAddress;
}

/* One boss AI turn, for callers that only need the attack vars address.
 * boss_attack stays as it is when the started attack does not give one. */
void boss_advance_turn(BattleObject *battleObj, Rec_boss_advance_turn_aiState *aiState, AIAttackVars *arg,
                       u32 *boss_attack) {
    u32 attack_slot = 0;
    advance_boss_turn(battleObj, aiState, arg, 0, &attack_slot, boss_attack);
}

/* ai_bossTurnThink: r5 = battle object, r6 = AI state, r7 = attack vars */
Next ai_bossTurnThink(void) {
    u32 saved_r5 = R5;
    advance_boss_turn(G(BattleObject, R5), G(Rec_boss_advance_turn_aiState, R6), G(AIAttackVars, R7), R2, &R1, &R3);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── nullsub_81003A0 ── */
/*
 * nullsub_81003A0: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (081003A0-081003A4
 * THUMB, bn6f asm31.s:166904). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_81003A0_typed) */
static Next L_nullsub_81003A0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 081003A0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 081003A2: pop {pc} */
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
static void sub_81003A0_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_81003A0);
    LR = return_address;
}

/*
 * nullsub_81003A0() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_81003A0(void) {
    sub_81003A0_typed();
    return DONE;
}

/* ── emptyFunc_81003A4 ── */
/*
 * emptyFunc_81003A4: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (081003A4-081003A8
 * THUMB, bn6f asm31.s:166912). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_81003A4_typed) */
static Next L_emptyFunc_81003A4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 081003A4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 081003A6: pop {pc} */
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
static void sub_81003A4_typed(void) {
    u32 return_address = LR;
    run(L_emptyFunc_81003A4);
    LR = return_address;
}

/*
 * emptyFunc_81003A4() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next emptyFunc_81003A4(void) {
    sub_81003A4_typed();
    return DONE;
}

/* ── battleObject_noOpAiAction_81003A8 ── */
/* An empty routine: it does nothing and returns straight to its caller. */
void do_nothing_81003A8(void) {
}

/* battleObject_noOpAiAction_81003A8() */
Next battleObject_noOpAiAction_81003A8(void) {
    do_nothing_81003A8();
    RETURN_TO_CALLER();
}

/* ── object_resetState ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

enum {
    RESET_CLEARED_OBJECT_FLAGS = 0x40,
    RESET_HIT_MODIFIER_BASE_object_resetState = 3,
    RESET_SELF_COLLISION_TYPE_ARG = 1,
    RESET_TARGET_COLLISION_TYPE_ARG = 2,
    RESET_COLLISION_REGION_object_resetState = 1
};

/* AI data layout as this function uses it: the attack variables inside it. */
typedef struct {
    u8 pad_00[0xA0];
    AIAttackVars AttackVars;
} ResetStateAIData;

/* Reset one battle object's collision and panel-reservation state.
 * Returns what releasing the reserved panel leaves behind.
 * checked_index is set from the last remove_panel_reserve call. */
static RemovePanelReserveResult reset_object_state(BattleObject *object, u32 *checked_index) {
    u32 disablerWord;
    CollisionData *collisionData;
    AIAttackVars *aiAttackVars;

    clear_object_flags(RESET_CLEARED_OBJECT_FLAGS, object);
    status_list_add(0, 0, object);
    update_collision_data(object, RESET_HIT_MODIFIER_BASE_object_resetState, RESET_SELF_COLLISION_TYPE_ARG,
                          RESET_TARGET_COLLISION_TYPE_ARG);
    set_collision_region_object_setCollisionRegion(object, RESET_COLLISION_REGION_object_resetState);

    /* Copy the disabler counters into the collision data. The 16-bit
     * self-damage field takes the low halfword, and the 8-bit stamina
     * field takes the low byte. */
    disablerWord = object->DamageAndStaminaDamageCounterDisabler;
    collisionData = object->CollisionDataPtr;
    collisionData->SelfDamage = disablerWord;
    collisionData->StaminaDamageCounterDisabler = disablerWord;

    /* Release the panel reservation recorded in the AI attack variables. */
    aiAttackVars = &((ResetStateAIData *)object->AIDataPtr)->AttackVars;
    RemovePanelReserveOutcome reserve_outcome =
        release_panel_reservation(aiAttackVars->TargetPanelX, aiAttackVars->TargetPanelY, (uintptr_t)object);
    *checked_index = reserve_outcome.checkedIndex;
    return reserve_outcome.result;
}

/* object_resetState(r5 = battle object) */
Next object_resetState(void) {
    /* the original leaves the hit modifier argument in r3 unless a callee changes it */
    R3 = RESET_HIT_MODIFIER_BASE_object_resetState;
    RemovePanelReserveResult result = reset_object_state(G(BattleObject, R5), &R3);
    R1 = result.panel_flags_or_owner;
    RETURN_TO_CALLER();
}

/* ── ai_getTierValueWithFlagBonus_81003EA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_81003EA(BattleObject *object) {
    return object_read_flags(object);
}

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_81003EA(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Object flags that extend the value by BONUS_AMOUNT_sub_81003EA when either one is set. */
#define BONUS_OBJECT_FLAGS_sub_81003EA 0xA000
#define BONUS_AMOUNT_sub_81003EA       0x3C /* 60, one second if the value is a frame count */

/* Pick this object's tier byte from the table at dword_8100408 (via ai_getTableByteByDifficultyTier_800FE28),
 * adding the bonus if the object has either of the bonus flags. */
u32 get_flag_adjusted_value_sub_81003EA(BattleObject *object) {
    u32 tier_value = call_sub_800FE28_sub_81003EA(dword_8100408, object);

    if (call_object_getFlag_sub_81003EA(object) & BONUS_OBJECT_FLAGS_sub_81003EA) {
        tier_value += BONUS_AMOUNT_sub_81003EA;
    }

    return tier_value;
}

/* ai_getTierValueWithFlagBonus_81003EA(r5 = battle object) -> r0 */
Next ai_getTierValueWithFlagBonus_81003EA(void) {
    u32 object = R5;
    R0 = get_flag_adjusted_value_sub_81003EA(G(BattleObject, object));
    R5 = object; /* the object is passed through unchanged */
    RETURN_TO_CALLER();
}

/* ── ai_readDifficultyTierByteA_810040C ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The ROM table dword_810041C has one byte for each enemy AI difficulty tier, lowest first:
 * 10, 10, 10, 10. An AI version above the last tier reads the bytes after it. */

/* Look up tier byte A at the given object's AI difficulty tier. */
u32 sub_810040C_lookup(BattleObject *obj) {
    return read_ai_tier_byte(dword_810041C, obj);
}

/* ai_readDifficultyTierByteA_810040C(object) -> difficulty tier byte */
Next ai_readDifficultyTierByteA_810040C(void) {
    R0 = sub_810040C_lookup(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierValueWithFlagBonus_8100420 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8100420(u32 valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(G(u8, valuesByTier), tier_source);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_8100420(BattleObject *object) {
    return object_read_flags(object);
}

/* Object flags that select the tier-bonus variant of the looked-up value. */
#define SUB_8100420_FLAG_MASK 0xA000
/* Bonus added to the tier value when either flag is set (a value, not a struct offset). */
#define FLAG_TIER_BONUS 0x3C

/* What the lookup produces: the adjusted tier value, and the object the
 * caller passed in (the lookup leaves the object unchanged). */

/* Look up this object's tier byte from the parameter word at dword_8100440 (via ai_getTableByteByDifficultyTier_800FE28),
 * adding FLAG_TIER_BONUS if the object has either of the 0xA000 flags set. */
lookup_result_sub_8100420 lookup_flag_adjusted_value(BattleObject *object) {
    lookup_result_sub_8100420 result;
    u32 tier_byte = call_sub_800FE28_sub_8100420(A_dword_8100440, object);

    if (call_object_getFlag_sub_8100420(object) & SUB_8100420_FLAG_MASK) {
        tier_byte += FLAG_TIER_BONUS;
    }

    result.adjusted_value = tier_byte;
    result.object = (uintptr_t)object;
    return result;
}

/* ai_getTierValueWithFlagBonus_8100420(battle object) -> tier value; the object is handed back unchanged */
Next ai_getTierValueWithFlagBonus_8100420(void) {
    lookup_result_sub_8100420 result = lookup_flag_adjusted_value(G(BattleObject, R5));
    R0 = result.adjusted_value;
    R5 = result.object;
    RETURN_TO_CALLER();
}

/* ── ai_getLowHpTierByte_8100444 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

enum { AI_DIFFICULTY_TIER_COUNT = 4 };

/* The ROM table byte_8100464 has one byte for each enemy AI difficulty tier, lowest first:
 * 4, 4, 5, 6 for a healthy object, then 6, 6, 8, 10 for one below half of its HP.
 * An AI version above the last tier reads the bytes after it. */

/* Picks the object's value for its AI difficulty tier, from the low-HP row
 * when HP is strictly below half of max HP. */
u32 hp_threshold_action(BattleObject *battle_object) {
    u32 half_max_hp = battle_object->MaxHP >> 1;
    bool is_low_hp = half_max_hp > battle_object->HP;

    return read_ai_tier_byte(byte_8100464 + (is_low_hp ? AI_DIFFICULTY_TIER_COUNT : 0), battle_object);
}

Next ai_getLowHpTierByte_8100444(void) {
    R0 = hp_threshold_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_readBossInitTierByte_810046C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_810046C(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* ai_readBossInitTierByte_810046C: looks up the boss attack tier byte for tier_index in the
 * fixed table at A_dword_810047C. The callee's lookup_scratch result and flags are clobbers
 * for this function, so they are not returned. */
u32 read_boss_init_tier_byte(BattleObject *tier_index) {
    return call_sub_800FE28_sub_810046C(dword_810047C, tier_index);
}

/* ai_readBossInitTierByte_810046C: tier index in, tier byte out */
Next ai_readBossInitTierByte_810046C(void) {
    R0 = read_boss_init_tier_byte(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_readAttackDurationByFlag_8100480 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
u32 object_read_flags(BattleObject *object_addr);

/* Object flag bits that add the attack duration bonus. */
static const u32 DURATION_BONUS_FLAG_MASK = 0xA000;
/* Frames added to the attack duration when the bonus flags are set. */
static const u32 ATTACK_DURATION_BONUS_FRAMES = 0x3C;
/* The ROM table dword_81004A0 has one byte for each enemy AI difficulty tier, lowest first:
 * 40, 36, 32, 28. An AI version above the last tier reads the bytes after it. */

/* Attack duration for the object's AI difficulty tier, plus the bonus frames when the
 * object's flags have the bonus bits set. Otherwise the table duration is returned unchanged. */
u32 read_attack_duration_by_flag(BattleObject *object) {
    u32 duration = read_ai_tier_byte(dword_81004A0, object);
    u32 flags = object_read_flags(object);

    if ((flags & DURATION_BONUS_FLAG_MASK) != 0) {
        duration += ATTACK_DURATION_BONUS_FRAMES;
    }
    return duration;
}

/* ai_readAttackDurationByFlag_8100480(r5 = object) -> r0 */
Next ai_readAttackDurationByFlag_8100480(void) {
    R0 = read_attack_duration_by_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierBytePair_81004A4 ── */
/* Offset of the second table from the first, in bytes: one byte per AI difficulty tier. */
enum { TIER_PAIR_SECOND_OFFSET = 4 };

u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* Two bytes picked by the object's AI difficulty tier, one from each of two
 * adjacent per-tier tables. */
EntryPair read_table_entry_pair(const u8 *tier_tables, BattleObject *tier_source) {
    EntryPair pair;
    pair.first = read_ai_tier_byte(tier_tables, tier_source);
    pair.second = read_ai_tier_byte(tier_tables + TIER_PAIR_SECOND_OFFSET, tier_source);
    return pair;
}

/* ai_getTierBytePair_81004A4(r5 = object whose AI tier is used) -> r0 = first entry, r1 = second entry */
Next ai_getTierBytePair_81004A4(void) {
    EntryPair pair = read_table_entry_pair(G(u8, A_byte_81004C0), G(BattleObject, R5));
    R0 = pair.first;
    R1 = pair.second;
    RETURN_TO_CALLER();
}

/* ── battle_aiComputeAttackDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_aiComputeAttackDuration(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_aiComputeAttackDuration(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* battle_aiComputeAttackDuration: 081004C8-081004EC THUMB, bn6f asm31.s:165208 */

#define ATTACK_DURATION_BASE_TABLE dword_81004E8 /* table value passed to ai_getTableByteByDifficultyTier_800FE28 */
#define ATTACK_DURATION_FLAG_MASK  0xA000u       /* object flag bits that add a penalty */
#define ATTACK_DURATION_PENALTY    0x3C          /* added when a flag bit is set */

/* Attack duration for the object: the table-driven base value,
 * plus ATTACK_DURATION_PENALTY if any masked object flag is set. */
u32 compute_attack_duration(BattleObject *object) {
    u32 duration = call_sub_800FE28_battle_aiComputeAttackDuration(ATTACK_DURATION_BASE_TABLE, object);
    if (call_object_getFlag_battle_aiComputeAttackDuration(object) & ATTACK_DURATION_FLAG_MASK) {
        duration += ATTACK_DURATION_PENALTY;
    }
    return duration;
}

/* battle_aiComputeAttackDuration(object) -> duration */
Next battle_aiComputeAttackDuration(void) {
    R0 = compute_attack_duration(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_readBossAttackTierValue_81004EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_81004EC(u32 valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(G(u8, valuesByTier), tier_source);
}

/* Run ai_getTableByteByDifficultyTier_800FE28 for the object with this routine's 4-entry byte table
 * (all entries 0x0A), and return its tier value. */
u32 sub_800FE28_with_table_81004FC(BattleObject *object) {
    return call_sub_800FE28_sub_81004EC(A_dword_81004FC, object);
}

/* ai_readBossAttackTierValue_81004EC(object) -> difficulty tier value */
Next ai_readBossAttackTierValue_81004EC(void) {
    R0 = sub_800FE28_with_table_81004FC(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getBossAttackDelay ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_getBossAttackDelay(BattleObject *object) {
    return object_read_flags(object);
}

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getBossAttackDelay(u32 valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(G(u8, valuesByTier), tier_source);
}

/* Object flags that lengthen a boss's attack delay (either bit is enough). */
#define SLOWED_ATTACK_FLAGS 0xA000
/* Extra frames of delay added when one of those flags is set. */
#define SLOWED_ATTACK_EXTRA_DELAY 0x3C

/* How long a boss waits before its next attack.
 * ai_getTableByteByDifficultyTier_800FE28 picks the base delay for this boss from a 4-entry byte table
 * (0x28, 0x24, 0x20, 0x1C). 60 frames are added if the object has either of
 * the SLOWED_ATTACK_FLAGS. */
u32 get_boss_attack_delay(BattleObject *object) {
    u32 delay = call_sub_800FE28_ai_getBossAttackDelay(A_dword_8100520, object);

    if (call_object_getFlag_ai_getBossAttackDelay(object) & SLOWED_ATTACK_FLAGS) {
        delay += SLOWED_ATTACK_EXTRA_DELAY;
    }

    return delay;
}

/* ai_getBossAttackDelay(battle object) -> delay in frames; the object is left unchanged */
Next ai_getBossAttackDelay(void) {
    u32 object = R5;
    R0 = get_boss_attack_delay(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_aiGetAttackBoostValue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_aiGetAttackBoostValue(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Look up the AI's attack boost value for the battle object, using this
 * routine's table of four entries (all 10) at dword_8100534. */
u32 ai_get_attack_boost_value(BattleObject *battle_object) {
    return call_sub_800FE28_battle_aiGetAttackBoostValue(dword_8100534, battle_object);
}

/* battle_aiGetAttackBoostValue(r5 = battle object) -> r0 = boost value */
Next battle_aiGetAttackBoostValue(void) {
    R0 = ai_get_attack_boost_value(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_readTierValueWithFlagBonus_8100538 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_readTierValueWithFlagBonus_8100538(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_readTierValueWithFlagBonus_8100538(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* ai_readTierValueWithFlagBonus_8100538 (08100538-0810055C THUMB, bn6f asm31.s:165287)
 *
 * Reads a tier value from the AI difficulty tier table, using the object passed in as context.
 * Adds 0x3C to the tier when any of the object's flag bits in 0xA000 are set.
 * Returns the tier value.
 */

#define TIER_BONUS_FLAG_MASK 0xA000u /* flag bits that grant the tier bonus */
#define TIER_BONUS_AMOUNT    0x3Cu   /* added to the tier when a flag bit is set */

u32 read_tier_value_with_flag_bonus(BattleObject *object_addr) {
    /* Base tier: look up the difficulty tier table entry for this object. */
    u32 tier = call_sub_800FE28_ai_readTierValueWithFlagBonus_8100538(byte_8100558, object_addr);

    /* Bonus when any bit of the mask is set in the object's flag word. */
    if ((call_object_getFlag_ai_readTierValueWithFlagBonus_8100538(object_addr) & TIER_BONUS_FLAG_MASK) != 0) {
        tier += TIER_BONUS_AMOUNT;
    }

    return tier;
}

/* ai_readTierValueWithFlagBonus_8100538: r5 -> r0. Preserves r4, clobbers nz c v r1 r2 lr. */
Next ai_readTierValueWithFlagBonus_8100538(void) {
    R0 = read_tier_value_with_flag_bonus(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_setupPanelPickerAttack_810055C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_flag_adjusted_value_sub_81003EA(BattleObject *object);
/* generated wrapper: ai_getTierValueWithFlagBonus_81003EA calls its typed function get_flag_adjusted_value_sub_81003EA directly (C values, no guest registers) */
static inline u32 call_sub_81003EA(BattleObject *object) {
    return get_flag_adjusted_value_sub_81003EA(object);
}

void start_attack4(u32 action, u32 object);
/* generated wrapper: object_setAttack4 calls its typed function start_attack4 directly (C values, no guest registers) */
static inline void call_object_setAttack4_aiAttack_setupPanelPickerAttack_810055C(u32 action, u32 object) {
    start_attack4(action, object);
}

enum {
    PANEL_CHOOSE_ATTACK_ACTION_aiAttack_setupPanelPickerAttack_810055C = 9, /* attack action started by this setup */
};

/* Start an AI attack: install its panel-choosing callback, set how long it lasts,
 * then switch the object to the panel-choosing attack action. */
void start_panel_choose_attack(BattleObject *object, AIAttackVars *attackVars) {
    attackVars->PanelChooseCallback = A_aiAttack_pickRandomPanelTarget_8100F5C + 1; /* Thumb pointer */
    attackVars->AttackDuration = call_sub_81003EA(object);
    call_object_setAttack4_aiAttack_setupPanelPickerAttack_810055C(
        PANEL_CHOOSE_ATTACK_ACTION_aiAttack_setupPanelPickerAttack_810055C, (uintptr_t)object);
}

/* aiAttack_setupPanelPickerAttack_810055C(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_setupPanelPickerAttack_810055C(void) {
    start_panel_choose_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (u32)(uintptr_t)G(BattleObject, R5)->AIDataPtr->TargetObjectPtr;
    RETURN_TO_CALLER();
}

/* ── ai_attack10SetupPanelChoose ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_ai_attack10SetupPanelChoose(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

/* Offset within the battle object whose address is stored as the panel-choose callback value. */
#define PANEL_CHOOSE_DATA_OFFSET 0x60

/* Attack number started by this setup step. */
#define ATTACK_PANEL_CHOOSE 0xA

/* Record the object's panel-choose pointer in its attack variables, then switch
 * the object to attack 0xA. The result registers and flags are those left by
 * object_setAttack0. */
void setup_panel_choose(BattleObject *object, AIAttackVars *attack_vars) {
    attack_vars->PanelChooseCallback = (uintptr_t)object + PANEL_CHOOSE_DATA_OFFSET;
    call_object_setAttack0_ai_attack10SetupPanelChoose(ATTACK_PANEL_CHOOSE, object);
}

/* ai_attack10SetupPanelChoose(r5 = battle object, r7 = AI attack vars) */
Next ai_attack10SetupPanelChoose(void) {
    setup_panel_choose(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (u32)(uintptr_t)G(BattleObject, R5)->AIDataPtr->TargetObjectPtr;
    RETURN_TO_CALLER();
}

/* ── ai_bossInitAttackVarsSlot4_8100580 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AttackPairLoad load_versioned_attack_pair(u32 attackIndex, BattleObject *battleObj);
u32 read_tier_value_with_flag_bonus(BattleObject *object_addr);
u32 ai_get_attack_boost_value(BattleObject *battle_object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    BOSS_SLOT4_HIT_ELEMENT_FLAGS = 0x20,
    BOSS_SLOT4_ATTACK_PAIR = 4,    /* attack index of the versioned AI table pair */
    BOSS_SLOT4_ACTION = 0xF,       /* action state the boss enters to attack */
    BOSS_ATTACK_VARS_OFFSET = 0xA0 /* position of the attack vars inside the AI data */
};

/* What the initialisation leaves behind for the adapter. */

/* Initialise the boss attack variables for slot 4: store the AI difficulty tier and
 * the hit element flags, load the versioned attack pair, then store the attack duration
 * and attack boost, and finally start the attack action. */
BossSlot4AttackInit init_boss_attack_slot4(BattleObject *owner, AIAttackVars *attack_vars) {
    AttackPairLoad attack_pair;

    attack_vars->AttackVariant = get_ai_difficulty_tier(owner, 0).tier;
    attack_vars->HitElementFlags = BOSS_SLOT4_HIT_ELEMENT_FLAGS;

    attack_pair = load_versioned_attack_pair(BOSS_SLOT4_ATTACK_PAIR, owner);

    attack_vars->AttackDuration = read_tier_value_with_flag_bonus(owner);
    attack_vars->AttackBoost2 = ai_get_attack_boost_value(owner);

    set_attack_zero(BOSS_SLOT4_ACTION, owner);
    /* setting the action this way uses attack slot value 0 */
    return (BossSlot4AttackInit){0, attack_pair.aiDataPtr + BOSS_ATTACK_VARS_OFFSET};
}

/* Thin adapter. */
Next ai_bossInitAttackVarsSlot4_8100580(void) {
    BossSlot4AttackInit result = init_boss_attack_slot4(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.attackSlotValue;
    R3 = result.attackVarsAddress;
    RETURN_TO_CALLER();
}

/* ── ai_bossInitTargetedAttack_81005A6 ── */
lookup_result_sub_8100420 lookup_flag_adjusted_value(BattleObject *object);
/* generated wrapper: ai_getTierValueWithFlagBonus_8100420 calls its typed function lookup_flag_adjusted_value directly (C values, no guest registers) */
static inline u32 call_sub_8100420(BattleObject *object) {
    return lookup_flag_adjusted_value(object).adjusted_value;
}

u32 hp_threshold_action(BattleObject *battle_object);
/* generated wrapper: ai_getLowHpTierByte_8100444 calls its typed function hp_threshold_action directly (C values, no guest registers) */
static inline u32 call_sub_8100444(BattleObject *battle_object) {
    return hp_threshold_action(battle_object);
}

u32 sub_810040C_lookup(BattleObject *obj);
/* generated wrapper: ai_readDifficultyTierByteA_810040C calls its typed function sub_810040C_lookup directly (C values, no guest registers) */
static inline u32 call_sub_810040C(BattleObject *obj) {
    return sub_810040C_lookup(obj);
}

AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AttackPairLoad load_versioned_attack_pair(u32 attackIndex, BattleObject *battleObj);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    TARGETED_ATTACK_ACTION = 0x0B /* action state the boss enters for this attack */
};

/* ai_bossInitTargetedAttack_81005A6: boss AI setup for a targeted attack.
 * Caches the difficulty tier, sets the init flag, loads the versioned attack pair,
 * stores the attack duration, boost and timer, then points the attack at the
 * opposing side's player object and starts the targeted attack action on the boss.
 * attackVars: the boss's AI attack-vars block. battleObject: the boss object. */
void init_targeted_attack_state(AIAttackVars *attackVars, BattleObject *battleObject) {
    u32 difficultyTier = get_ai_difficulty_tier(battleObject, 0).tier;
    attackVars->AttackVariant = difficultyTier;
    attackVars->HitElementFlags = 1;

    load_versioned_attack_pair(0, battleObject);

    attackVars->AttackDuration = call_sub_8100420(battleObject);
    attackVars->AttackBoost2 = call_sub_8100444(battleObject);
    attackVars->TimerOrCycles = call_sub_810040C(battleObject);

    /* Target the player on the opposing side: the alliance flag is inverted. */
    u32 oppositeAlliance = battleObject->Alliance ^ 1;
    attackVars->TargetObjectPtr = find_player_actor(oppositeAlliance).actor;

    set_attack_zero(TARGETED_ATTACK_ACTION, battleObject);
}

/* ai_bossInitTargetedAttack_81005A6 (r5 = battle object, r7 = AI attack vars) */
Next ai_bossInitTargetedAttack_81005A6(void) {
    R3 = R7; /* the attack-pair load leaves the attack-vars address here */
    init_targeted_attack_state(G(AIAttackVars, R7), G(BattleObject, R5));
    R1 = (u32)(uintptr_t)G(BattleObject, R5)->AIDataPtr->TargetObjectPtr;
    RETURN_TO_CALLER();
}

/* ── ai_bossInitAttack0 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AttackPairLoad load_versioned_attack_pair(u32 attackIndex, BattleObject *battleObj);
u32 read_attack_duration_by_flag(BattleObject *object);
u32 read_boss_init_tier_byte(BattleObject *tier_index);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    BOSS_ATTACK_PAIR_INDEX = 1,                     /* versioned attack pair loaded for this attack */
    ATTACK_VARS_INITIALIZED = 2,                    /* stored in the attack vars' element flags */
    BOSS_ATTACK0_ACTION = 0xC,                      /* action state the boss enters for attack 0 */
    AI_ATTACK_VARS_OFFSET_ai_bossInitAttack0 = 0xA0 /* position of the attack vars inside the AI data */
};

/* ai_bossInitAttack0 (0x081005DE): fills in the boss's attack-0 AI state
 * (difficulty tier, init flag, duration, boost, panel callback, target),
 * then starts attack 0 on the boss object. */
BossInitAttack0Result init_boss_attack0(BattleObject *bossObj, AIAttackVars *attackVars) {
    BossInitAttack0Result result;
    AttackPairLoad attackPair;
    FindPlayerResult target;

    /* Store the AI difficulty tier and mark the attack vars as initialized. */
    attackVars->AttackVariant = get_ai_difficulty_tier(bossObj, 0).tier;
    attackVars->HitElementFlags = ATTACK_VARS_INITIALIZED;

    /* Load the attack pair, then read this attack's duration and boost. */
    attackPair = load_versioned_attack_pair(BOSS_ATTACK_PAIR_INDEX, bossObj);
    attackVars->AttackDuration = read_attack_duration_by_flag(bossObj);
    attackVars->AttackBoost2 = read_boss_init_tier_byte(bossObj);

    /* Panel-choose callback, with the Thumb bit set. */
    attackVars->PanelChooseCallback = A_aiAttack_pickPanelNearTarget_8100F8A + 1;

    /* Target the first player on the opposing alliance. */
    target = find_player_actor(bossObj->Alliance ^ 1);
    attackVars->TargetObjectPtr = target.actor;

    set_attack_zero(BOSS_ATTACK0_ACTION, bossObj);

    result.attackSlotValue = 0;
    result.attackVarsAddr = attackPair.aiDataPtr + AI_ATTACK_VARS_OFFSET_ai_bossInitAttack0;
    return result;
}

/* ai_bossInitAttack0: thin adapter for the original entry point. */
Next ai_bossInitAttack0(void) {
    BossInitAttack0Result result = init_boss_attack0(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.attackSlotValue;
    R3 = result.attackVarsAddr;
    RETURN_TO_CALLER();
}

/* ── ai_bossInitAttack2_8100614 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AttackPairLoad load_versioned_attack_pair(u32 attackIndex, BattleObject *battleObj);
u32 compute_attack_duration(BattleObject *object);
EntryPair read_table_entry_pair(const u8 *tier_tables, BattleObject *tier_source);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    BOSS_ATTACK_PAIR_INDEX_ai_bossInitAttack2_8100614 = 2, /* which versioned damage pair this attack loads */
    BOSS_ATTACK_ACTION_ai_bossInitAttack2_8100614 = 0xD    /* action state that runs the attack */
};

/* Values the attack setup leaves behind besides its memory writes. */
typedef struct {
    u32 attack_slot;
    u32 attack_vars_address;
} BossAttackSetup;

/* Initialise the AI attack variables of one battle object and put it into its attack action. */
static BossAttackSetup start_boss_attack(BattleObject *battle_object, AIAttackVars *ai_vars) {
    /* Difficulty tier picks the attack variant; no incoming difficulty value is needed for it */
    ai_vars->AttackVariant = get_ai_difficulty_tier(battle_object, 0).tier;
    ai_vars->HitElementFlags = AI_ATTACK_INIT_AI_SETUP;

    /* Load the damage pair and register the panel-choose callback */
    load_versioned_attack_pair(BOSS_ATTACK_PAIR_INDEX_ai_bossInitAttack2_8100614, battle_object);
    ai_vars->PanelChooseCallback = A_aiAttack_pickReservedColumnPanel_810102A + 1;

    ai_vars->AttackDuration = compute_attack_duration(battle_object);

    /* Attack boost and timer/cycle count, by difficulty tier */
    EntryPair tier_values = read_table_entry_pair(byte_81004C0, battle_object);
    ai_vars->AttackBoost2 = tier_values.first;
    ai_vars->TimerOrCycles = tier_values.second;

    /* Target the player on the opposite alliance */
    ai_vars->TargetObjectPtr = find_player_actor(battle_object->Alliance ^ 1).actor;

    set_attack_zero(BOSS_ATTACK_ACTION_ai_bossInitAttack2_8100614, battle_object);

    /* The attack state change leaves its attack slot value, 0, behind */
    return (BossAttackSetup){0, (uintptr_t)&battle_object->AIDataPtr->AttackVars};
}

/* ai_bossInitAttack2_8100614 (0x08100614): initialise the AI attack variables for one battle object. */
void init_ai_attack_vars_sub_8100614(BattleObject *battle_object, AIAttackVars *ai_vars) {
    start_boss_attack(battle_object, ai_vars);
}

/* ai_bossInitAttack2_8100614: r5 = battle object, r7 = AI attack-vars block. */
Next ai_bossInitAttack2_8100614(void) {
    BossAttackSetup setup = start_boss_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = setup.attack_slot;
    R3 = setup.attack_vars_address;
    RETURN_TO_CALLER();
}

/* ── ai_bossAttackInit ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AttackPairLoad load_versioned_attack_pair(u32 attackIndex, BattleObject *battleObj);
u32 get_boss_attack_delay(BattleObject *object);
u32 sub_800FE28_with_table_81004FC(BattleObject *object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    BOSS_HIT_ELEMENT_FLAGS = 3,                   /* written to the attack vars when the attack is set up */
    BOSS_ATTACK_PAIR_INDEX_ai_bossAttackInit = 3, /* which versioned attack pair the boss loads */
    BOSS_ATTACK_ACTION = 0xE                      /* action the boss enters to run the attack */
};

/* Sets up a boss's attack vars (difficulty, damage pair, timing, boost, target)
 * and puts the boss into its attack action. */
void init_boss_attack(BattleObject *bossObject, AIAttackVars *attackVars) {
    /* Difficulty tier decides how the attack runs. The incoming difficulty value
     * is not used by this function, so none is supplied. */
    AiTierResult difficulty = get_ai_difficulty_tier(bossObject, 0);
    attackVars->AttackVariant = difficulty.tier;

    attackVars->HitElementFlags = BOSS_HIT_ELEMENT_FLAGS;

    /* The callee stores the damage pair in the boss's attack vars. */
    load_versioned_attack_pair(BOSS_ATTACK_PAIR_INDEX_ai_bossAttackInit, bossObject);

    attackVars->AttackDuration = get_boss_attack_delay(bossObject);
    attackVars->AttackBoost2 = sub_800FE28_with_table_81004FC(bossObject);

    /* Target the opposing side's player. */
    attackVars->TargetObjectPtr = find_player_actor(bossObject->Alliance ^ 1).actor;

    set_attack_zero(BOSS_ATTACK_ACTION, bossObject);
}

/* sub_0810064C: r5 = boss BattleObject, r7 = attack vars -> r1, r3 */
Next ai_bossAttackInit(void) {
    R3 = R7; /* left behind by the attack pair load: the attack vars address */
    init_boss_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (u32)(uintptr_t)G(BattleObject, R5)->AIDataPtr->TargetObjectPtr;
    RETURN_TO_CALLER();
}

/* ── battle_aiLoadVersionedAttackPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadVersionedAttackPair(
    u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum {
    ATTACK_TABLE_ROW_SIZE = 8, /* bytes per attack index in each versioned table */
};

/* Results of loading the versioned attack pair. */

/* Looks up the two table entries for attackIndex, packs them into the damage
 * word, and stores it in the battle object's AI attack vars. */
AttackPairLoad load_versioned_attack_pair(u32 attackIndex, BattleObject *battleObj) {
    AttackPairLoad out;
    u32 firstEntry = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadVersionedAttackPair(
        attackIndex * ATTACK_TABLE_ROW_SIZE + A_byte_81006E8, battleObj);
    u32 secondEntry = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadVersionedAttackPair(
        attackIndex * ATTACK_TABLE_ROW_SIZE + A_byte_8100724, battleObj);
    AIAttackVars *attackVars;

    out.highShifted = secondEntry << 16;
    out.packedDamage = firstEntry | out.highShifted;
    out.aiDataPtr = (uintptr_t)battleObj->AIDataPtr;

    /* one word write: Damage and the extra damage halfword that follows it */
    attackVars = (AIAttackVars *)&battleObj->AIDataPtr->AttackVars;
    *(u32 *)&attackVars->Damage = out.packedDamage;
    return out;
}

/* battle_aiLoadVersionedAttackPair(r0 = attack index, r5 = battle object) */
Next battle_aiLoadVersionedAttackPair(void) {
    AttackPairLoad load = load_versioned_attack_pair(R0, G(BattleObject, R5));
    R3 = load.aiDataPtr + oAIData_AttackVars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStepByHitElement_810075C ── */
/* the handlers of off_8100770 (typed functions, called directly) */
void step_attack(BattleObject *obj, AIAttackVars *ai);
u32 attack_move_step_sub_81007E4(Rec_attack_move_step_sub_81007E4_attackVars *attackVars, BattleObject *battleObj,
                                 u32 previousValue, CollisionPanelsResult *panels);
ExitAttackResult step_attack_update(BattleObject *obj, AIAttackVars *vars);
/* Selectors of off_8100770 (a byte offset; the ROM words, in order: 0x0810077d, 0x081007e5, 0x0810082b). */
enum {
    RUN_AI_ATTACK_BEGIN_MOVE_TO_FUTURE_PANEL_810077C = 0,
    RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_STEP_81007E4 = 4,
    RUN_AI_STEP_ATTACK_UPDATE = 8,
};

/* Run the current step of this attack: aiAttack_beginMoveToFuturePanel_810077C, aiAttack_moveToFuturePanelStep_81007E4 or
 * ai_stepAttackUpdate, selected by the attack step byte of the attack variables
 * (it holds a word offset into the handler table).
 * The guest address of the attack variables is passed along because the handler
 * call needs it as a plain address. */
static void run_attack_step_sub_810075C(AIAttackVars *attackVars, u32 attackVarsAddr, BattleObject *obj) {
    u32 tableOffset = attackVars->AttackStep;
    /* Handler jump table at A_off_8100770 */

    switch (tableOffset) {
    case RUN_AI_ATTACK_BEGIN_MOVE_TO_FUTURE_PANEL_810077C:
        step_attack(obj, attackVars);
        break;
    case RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_STEP_81007E4: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        attack_move_step_sub_81007E4((Rec_attack_move_step_sub_81007E4_attackVars *)attackVars, obj, 0, &panels);
        break;
    }
    case RUN_AI_STEP_ATTACK_UPDATE:
        step_attack_update(obj, attackVars);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* aiAttack_dispatchStepByHitElement_810075C(r5 = battle object, r6, r7 = attack variables);
 * the output registers are whatever the selected handler leaves in them. */
Next aiAttack_dispatchStepByHitElement_810075C(void) {
    run_attack_step_sub_810075C(G(AIAttackVars, R7), R7, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_beginMoveToFuturePanel_810077C ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { BLOCKED_ATTACK_DURATION_FRAMES_aiAttack_beginMoveToFuturePanel_810077C = 60 };

/* One frame of the attack's AI state: on the first frame, pick and reserve the
 * panel to move to, then count down the step timer. */
void step_attack(BattleObject *obj, AIAttackVars *ai) {
    if (ai->StepInitialized == 0) {
        ai->StepInitialized = AI_STEP_INITIALIZED;

        if (!object_can_move(obj)) {
            /* Blocked: set the attack duration and go on to the next step. */
            ai->AttackDuration = BLOCKED_ATTACK_DURATION_FRAMES_aiAttack_beginMoveToFuturePanel_810077C;
            ai->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
            return;
        }

        /* Pick the target panel for this object's alliance. */
        u32 alliance = obj->Alliance;
        const Rec_byte_81007D4 *entry = &byte_81007D4[alliance];
        AiPanelPosition panel =
            choose_ai_target_panel(0, ai->PanelChooseCallback, entry->unk_00, entry->unk_04, obj, ai);
        obj->FuturePanelX = panel.x;
        obj->FuturePanelY = panel.y;

        /* Reserve the panel, stop the object from sliding, and start its move animation. */
        reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);
        object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
        obj->CurAnim = CUR_ANIM_DESPAWN;
        ai->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
    }

    /* Count down the step timer. While it stays positive, keep waiting;
     * when it runs out, go back to the start step value. */
    s32 timer = ai->StepTimer - 1;
    ai->StepTimer = timer;
    if (timer > 0) {
        return;
    }
    ai->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* aiAttack_beginMoveToFuturePanel_810077C: r5 = battle object, r7 = attack variables. */
Next aiAttack_beginMoveToFuturePanel_810077C(void) {
    step_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToFuturePanelStep_81007E4 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    OBJECT_FLAG_CLEARED_ON_MOVE_sub_81007E4 = 0x40 /* object flag dropped when the move begins */
};

/* Start of the attack move (StepInitialized was 0): mark the attack as begun, move the
 * object to its reserved panel, refresh its position and collision, set the moving flags,
 * and give the step a 2-tick countdown.
 * Returns the address of the object's collision data. */
static u32 start_attack_move_sub_81007E4(Rec_attack_move_step_sub_81007E4_attackVars *attackVars,
                                         BattleObject *battleObj, CollisionPanelsResult *panels) {
    attackVars->StepInitialized = AI_STEP_INITIALIZED;
    battleObj->CurAnim = CUR_ANIM_ANIM_WAIT;

    u8 futurePanelX = battleObj->FuturePanelX;
    u8 futurePanelY = battleObj->FuturePanelY;
    battleObj->PanelX = futurePanelX;
    battleObj->PanelY = futurePanelY;

    remove_panel_reserve(futurePanelX, futurePanelY, (uintptr_t)battleObj);
    set_coordinates_from_panels(battleObj);
    *panels = update_collision_panels_object_updateCollisionPanels(battleObj);
    clear_object_flags(OBJECT_FLAG_CLEARED_ON_MOVE_sub_81007E4, battleObj);
    SetFlagResult movingFlag = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battleObj);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
    return (uintptr_t)movingFlag.collisionData;
}

/* Attack already started: count the step timer down. When it reaches zero,
 * set the attack step to 8. The comparison uses the signed result before it is
 * narrowed into the timer. */
static void count_down_attack_step_sub_81007E4(Rec_attack_move_step_sub_81007E4_attackVars *attackVars) {
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    if (timer <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
}

/* One step of the attack state machine for battle object battleObj with AI attack vars attackVars.
 * Returns the collision data address when the move starts, else previousValue unchanged. */
u32 attack_move_step_sub_81007E4(Rec_attack_move_step_sub_81007E4_attackVars *attackVars, BattleObject *battleObj,
                                 u32 previousValue, CollisionPanelsResult *panels) {
    if (attackVars->StepInitialized == 0) {
        return start_attack_move_sub_81007E4(attackVars, battleObj, panels);
    }

    count_down_attack_step_sub_81007E4(attackVars);
    return previousValue;
}

/* aiAttack_moveToFuturePanelStep_81007E4(r5 = battle object, r7 = AI attack vars) -> r1 r3 (left by callees) */
Next aiAttack_moveToFuturePanelStep_81007E4(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = attack_move_step_sub_81007E4(G(Rec_attack_move_step_sub_81007E4_attackVars, R7), G(BattleObject, R5), R1,
                                      &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_stepAttackUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Marker kept in the StepInitialized byte once the step has been set up. */

ExitAttackResult step_attack_update(BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        /* first frame: set up the pose and start the countdown */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;
        vars->StepTimer = vars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    s32 frames_left = vars->StepTimer - 1;
    vars->StepTimer = frames_left;
    if (frames_left <= 0) {
        return exit_attack_state_object_exitAttackState(obj);
    }

    return ATTACK_GOES_ON;
}

Next ai_stepAttackUpdate(void) {
    ExitAttackResult result = step_attack_update(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementHandler_810084E ── */
void attack_charge_elem4(BattleObject *battleObj, AIAttackVars *attackVars);
void attack_step_windup_step(BattleObject *battleObject, u32 battleObjectAddr, AIAttackVars *attackVars);
AttackCycleRegs attack_cycle_element(BattleObject *battleObj, AIAttackVars *attackVars, u32 unchangedPalette,
                                     u32 unchangedSprite);
void wait_then_exit_attack_sub_8100920(BattleObject *obj, AIAttackVars *attack, ExitAttackResult *outcome);

/* AttackStep is a byte offset into the handler table. */
enum {
    STEP_CHARGE_aiAttack_dispatchHitElementHandler_810084E = 0,
    STEP_ELEMENT_WINDUP = 4,
    STEP_CYCLE_ELEMENT = 8,
    STEP_HOLD_THEN_EXIT = 12
};

/* Initial keep mask of the exit step's result: every bit is kept. */
#define KEEP_ALL_BITS_aiAttack_dispatchHitElementHandler_810084E 0xFFFFFFFF

/* Run the charge-attack step selected by the attack's attack step. */
static void run_element_attack_step(BattleObject *battle_object, u32 battle_object_addr, AIAttackVars *attack_vars,
                                    u32 unchanged_sprite) {
    u32 step_offset = attack_vars->AttackStep;
    u32 handler_address = off_8100860[step_offset / sizeof(*off_8100860)]; /* element handler table */

    switch (step_offset) {
    case STEP_CHARGE_aiAttack_dispatchHitElementHandler_810084E:
        attack_charge_elem4(battle_object, attack_vars);
        break;
    case STEP_ELEMENT_WINDUP:
        attack_step_windup_step(battle_object, battle_object_addr, attack_vars);
        break;
    case STEP_CYCLE_ELEMENT:
        attack_cycle_element(battle_object, attack_vars, handler_address, unchanged_sprite);
        break;
    case STEP_HOLD_THEN_EXIT: {
        ExitAttackResult outcome = {.ai_or_collision_data = handler_address,
                                    .keep_mask = KEEP_ALL_BITS_aiAttack_dispatchHitElementHandler_810084E,
                                    .ai_data = 0};
        wait_then_exit_attack_sub_8100920(battle_object, attack_vars, &outcome);
        break;
    }
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* aiAttack_dispatchHitElementHandler_810084E(r5 = BattleObject, r7 = AIAttackVars) */
Next aiAttack_dispatchHitElementHandler_810084E(void) {
    u32 attack_vars_addr = R7, saved_r4 = R4;
    run_element_attack_step(G(BattleObject, R5), R5, G(AIAttackVars, attack_vars_addr), R3);
    R7 = attack_vars_addr; /* r7 survives the handler (push/pop in the original) */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeElem4 ── */
/* ai_attackChargeElem4 (bn6f 0x08100870): charge step of an attack.
 * First call: set the attack element to 4, play the attack-start anim on the
 * battle object and start a 19-frame step timer. Later calls: count the timer
 * down, and when it reaches zero or below, tag the attack step with 4. */

/* Frames the charge step waits before it tags the hit. */
enum { CHARGE_STEP_FRAMES = 0x13 };

/* Attack step written when the timer runs out. AI_ATTACK_STEP_START does not
 * apply here: it is the first step of an attack, not the hit tag at expiry. */
enum { CHARGE_ATTACK_STEP_ai_attackChargeElem4 = 0x4 };

void attack_charge_elem4(BattleObject *battleObj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_ATTACK_START;
        attackVars->StepTimer = CHARGE_STEP_FRAMES;
        return;
    }

    /* The original branches on the signed result of (timer - 1), so keep the
     * decremented value at full width and store only its low 16 bits. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining <= 0) {
        /* The original stored a halfword at AttackStep, which also writes 0 to
         * the next byte (StepInitialized). Both byte stores are kept, in order. */
        attackVars->AttackStep = CHARGE_ATTACK_STEP_ai_attackChargeElem4;
        attackVars->StepInitialized = 0;
    }
}

/* ai_attackChargeElem4 takes r5 = battle object, r7 = attack vars; no outputs or flags. */
Next ai_attackChargeElem4(void) {
    attack_charge_elem4(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackElementWindupStep ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void spawn_effect_at_object_panel_battle_spawnEffectAtObjectPanel(BattleObject *object);

/* ai_attackElementWindupStep (08100894): windup phase of an attack element.
 * First step: switch the attack to element 4, set the object's animation to 6,
 * spawn the panel effect and start a 0x14-step timer.
 * Later steps: count the timer down; when it runs out, set AttackStep to 8. */
void attack_step_windup_step(BattleObject *battleObject, u32 battleObjectAddr, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;

        spawn_effect_at_object_panel_battle_spawnEffectAtObjectPanel(battleObject);
        /* The sound needs no extra parameter here. */
        play_sound_effect(SOUND_LOG_IN_77, 0);

        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        return;
    }

    /* Signed result: a timer already at zero also counts as expired. */
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    /* Timer expired: the attack step becomes 8. The store is 16 bits wide,
     * so it also covers the attack element byte that follows. */
    *(u16 *)&attackVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
}

/* ai_attackElementWindupStep(r5 = battle object, r7 = attack vars) */
Next ai_attackElementWindupStep(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    attack_step_windup_step(G(BattleObject, R5), R5, G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_attackCycleElement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);
typedef struct {
    u32 palette;
    u32 sprite;
} call_sprite_forceWhitePalette_result_ai_attackCycleElement;
/* generated wrapper: sprite_forceWhitePalette calls its typed function force_white_palette_sprite_forceWhitePalette directly (C values, no guest registers) */
static inline call_sprite_forceWhitePalette_result_ai_attackCycleElement
call_sprite_forceWhitePalette_ai_attackCycleElement(ObjectHeader *object) {
    FinalPaletteResult result = force_white_palette_sprite_forceWhitePalette(object);
    return (call_sprite_forceWhitePalette_result_ai_attackCycleElement){result.palette, (u32)(uintptr_t)result.sprite};
}

u32 battle_object_set_element(BattleObject *object, u32 element);
/* generated wrapper: battleObject_setElement_8019F8C calls its typed function battle_object_set_element directly (C values, no guest registers) */
static inline void call_battleObject_setElement_8019F8C(u32 element, BattleObject *object) {
    battle_object_set_element(object, element);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline u32 call_sprite_setPalette(u32 palette, ObjectHeader *header) {
    u32 result = set_sprite_palette(palette, header);
    return result + (u32)(uintptr_t)header;
}

enum {
    ELEMENT_CYCLE_LENGTH = 5 /* number of steps in the element cycle */
};

/* ai_attackCycleElement: flashes the enemy white while a step timer runs and,
 * each time it expires, moves to the next element of the cycle and applies that
 * element and its palette. Also hands back the palette and sprite values left
 * by the last call made; with no call they are the ones passed in. */
AttackCycleRegs attack_cycle_element(BattleObject *battleObj, AIAttackVars *attackVars, u32 unchangedPalette,
                                     u32 unchangedSprite) {
    if (attackVars->StepInitialized == 0) {
        /* First frame: arm the cycle with the intro countdown. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        return (AttackCycleRegs){unchangedPalette, unchangedSprite};
    }

    /* Flash the object white and tick the countdown. */
    call_sprite_forceWhitePalette_result_ai_attackCycleElement white =
        call_sprite_forceWhitePalette_ai_attackCycleElement(((ObjectHeader *)battleObj));

    s32 timerLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = timerLeft;
    if (timerLeft > 0) {
        return (AttackCycleRegs){white.palette, white.sprite};
    }

    /* Countdown finished: advance the cycle counter, wrapping around;
     * the remainder is the new index. */
    u32 *cycleIndex = attackVars->PanelChooseWords;
    s32 nextIndex = *cycleIndex + 1;
    u32 index = nextIndex % ELEMENT_CYCLE_LENGTH;
    *cycleIndex = index;

    /* Apply the element and its palette for this index. */
    call_battleObject_setElement_8019F8C(byte_810090C[index], battleObj);
    u32 spriteAfterPalette = call_sprite_setPalette(off_8100918[*cycleIndex], ((ObjectHeader *)battleObj));

    attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    /* On this path the palette table's address is left in place of the palette. */
    return (AttackCycleRegs){A_off_8100918, spriteAfterPalette};
}

/* ai_attackCycleElement (0x081008C2): r5 = battle object, r7 = AI attack vars */
Next ai_attackCycleElement(void) {
    AttackCycleRegs out = attack_cycle_element(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_holdThenExitAttackStep_8100920 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* The attack's element byte is reused as the "wait already started" marker. */
enum { WAIT_FRAMES = 10 };

/* First call: switch the object to animation 0 and start a short wait.
 * Later calls: count the wait down, then leave the attack state.
 * `outcome` receives what leaving the attack state produced; it is left as the
 * caller set it up while the wait is still running. */
void wait_then_exit_attack_sub_8100920(BattleObject *obj, AIAttackVars *attack, ExitAttackResult *outcome) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;
        attack->StepTimer = WAIT_FRAMES;
        return;
    }

    s32 time_left = attack->StepTimer - 1;
    attack->StepTimer = time_left;
    if (time_left <= 0) {
        *outcome = exit_attack_state_object_exitAttackState(obj);
    }
}

/* aiAttack_holdThenExitAttackStep_8100920(object, attack vars) */
Next aiAttack_holdThenExitAttackStep_8100920(void) {
    ExitAttackResult outcome = {.ai_or_collision_data = R1, .keep_mask = 0xFFFFFFFF, .ai_data = 0};
    wait_then_exit_attack_sub_8100920(G(BattleObject, R5), G(AIAttackVars, R7), &outcome);
    RETURN_TO_CALLER();
}

/* ── ai_callAttackElementHandler ── */
AttackWindupResult_ai_attackWindupStep attack_windup_step(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                          u32 actor_type_or_mask, u32 collision_address);
u32 ai_attack_target_tick(AIAttackVars *attackVars, BattleObject *panelCheckArg, u32 r1In);
void attack_boosted_target_panel(u32 attack_param, BattleObject *obj, AIAttackVars *attack_vars);
ExitAttackResult wait_then_exit_attack_sub_8100A08(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                   u32 held_value);

/* AttackStep values: byte offsets into the handler table off_8100958. */
enum {
    ELEMENT_STEP_WINDUP = 0,
    ELEMENT_STEP_FLASH_TARGET_PANEL = 4,
    ELEMENT_STEP_BOOSTED_TARGET_PANEL = 8,
    ELEMENT_STEP_WAIT_THEN_EXIT = 12
};

/* Run the attack step that matches the attack's attack step. The handler's
 * table entry is also passed on to the steps that take a second value. */
static void run_attack_element_handler(BattleObject *battle_object, AIAttackVars *attack_vars, u32 attack_param) {
    u32 element = attack_vars->AttackStep;
    u32 handler_address = off_8100958[element / sizeof(*off_8100958)];

    switch (element) {
    case ELEMENT_STEP_WINDUP:
        attack_windup_step(battle_object, attack_vars, handler_address, attack_param);
        break;
    case ELEMENT_STEP_FLASH_TARGET_PANEL:
        ai_attack_target_tick(attack_vars, battle_object, handler_address);
        break;
    case ELEMENT_STEP_BOOSTED_TARGET_PANEL:
        attack_boosted_target_panel(attack_param, battle_object, attack_vars);
        break;
    case ELEMENT_STEP_WAIT_THEN_EXIT:
        wait_then_exit_attack_sub_8100A08(battle_object, attack_vars, handler_address);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* ai_callAttackElementHandler(r3 = attack parameter, r5 = battle object, r7 = AI attack vars) */
Next ai_callAttackElementHandler(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    run_attack_element_handler(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackWindupStep ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    WINDUP_COUNTER_TIME_ai_attackWindupStep = 0x12, /* counter time written to the object's collision data */
    ATTACK_WINDUP_TIMER_START = 0x13,               /* frames the wind-up timer runs before the strike */
};

/* Attack windup step. First frame: switch to the attack animation, start the
 * windup timer, and set the counter time. Later frames: count the timer
 * down; when it runs out, switch to the hit animation and arm the attack step.
 * The two result values are those left by setting the counter time; on later
 * frames they are handed back unchanged. */
AttackWindupResult_ai_attackWindupStep attack_windup_step(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                          u32 actor_type_or_mask, u32 collision_address) {
    AttackWindupResult_ai_attackWindupStep result = {actor_type_or_mask, collision_address};

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_object->CurAnim = CUR_ANIM_ATTACK_START;
        CounterResult counter =
            set_counter_time(WINDUP_COUNTER_TIME_ai_attackWindupStep, battle_object, collision_address);
        attack_vars->StepTimer = ATTACK_WINDUP_TIMER_START;
        result.actor_type_or_mask = counter.actor_type_or_mask;
        result.collision_address = counter.collision_address;
        return result;
    }

    /* The original's flags come from a 32-bit subtract, so compare the
     * unwrapped value rather than the stored halfword. */
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return result;
    }

    battle_object->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;
    /* The original's single 16-bit store covers AttackStep (low byte)
     * and StepInitialized (high byte), written in that order. */
    attack_vars->AttackStep = AI_ATTACK_STEP_START;
    attack_vars->StepInitialized = AI_ATTACK_STEP_START >> 8;
    return result;
}

Next ai_attackWindupStep(void) {
    AttackWindupResult_ai_attackWindupStep result =
        attack_windup_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_flashTargetPanelStep_8100996 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline u32 call_object_isCurrentPanelValid_sub_8100996(BattleObject *battleObject) {
    return check_current_panel(battleObject).resultX;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_sub_8100996(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

/* aiAttack_flashTargetPanelStep_8100996: one tick of the AI attack's target-selection step. attackVars
 * is the AI attack vars block (r7). panelCheckArg (r5) is passed through to
 * object_isCurrentPanelValid. */
u32 ai_attack_target_tick(AIAttackVars *attackVars, BattleObject *panelCheckArg, u32 r1In) {
    if (attackVars->StepInitialized == 0) {
        /* Attack start: lock in the target object's panel and check that it is valid. */
        BattleObject *targetObject;
        u8 panelX, panelY;

        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        targetObject = attackVars->TargetObjectPtr;
        panelX = targetObject->PanelX;
        panelY = targetObject->PanelY;

        if (call_object_isCurrentPanelValid_sub_8100996(panelCheckArg) == 0) {
            /* Panel is not valid: fail the attack with attack step 0xC. */
            attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
            return panelY;
        }

        attackVars->TargetPanelX = panelX;
        attackVars->TargetPanelY = panelY;
        attackVars->StepTimer = attackVars->TimerOrCycles;
        attackVars->ChargeCycles = 0;
        return panelY;
    }

    /* Charging: count one cycle, and highlight the target panel on every cycle
     * where bit 2 of the count is clear (the original's lsr #3 carry test). */
    {
        u32 chargeCycles = attackVars->ChargeCycles + 1;
        u32 r1Out = r1In;
        s32 stepTimer;

        attackVars->ChargeCycles = chargeCycles;

        if (((chargeCycles >> 2) & 1) == 0) {
            u32 highlight = call_object_highlightPanel_sub_8100996(attackVars->TargetPanelX, attackVars->TargetPanelY);
            r1Out = highlight;
        }

        /* Count down the step timer; when it runs out, move on to attack step 8. */
        stepTimer = attackVars->StepTimer - 1;
        attackVars->StepTimer = stepTimer;
        if (stepTimer <= 0) {
            attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        }
        return r1Out;
    }
}

Next aiAttack_flashTargetPanelStep_8100996(void) {
    ai_attack_target_tick(G(AIAttackVars, R7), G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackBoostedTargetPanel ── */
void attack_target_panel(u32 spawn_arg, BattleObject *owner, AIAttackVars *attack_vars);

/* Attack step used while boosted attacks remain, and for the last one (or none left). */
enum {
    BOOSTED_ATTACK_STEP = 0x4,
    FINAL_ATTACK_STEP = 0xC,
};

/* Set the attack animation, target a panel, then use up one attack boost.
 * The remaining boost count picks the attack step of the attack. */
void attack_boosted_target_panel(u32 attack_param, BattleObject *obj, AIAttackVars *attack_vars) {
    obj->CurAnim = CUR_ANIM_CHARGE_HOLD;

    attack_target_panel(attack_param, obj, attack_vars);

    /* signed: a count that was already 0 goes to -1 and counts as used up */
    s32 boosts_left = attack_vars->AttackBoost2 - 1;
    attack_vars->AttackBoost2 = boosts_left;

    /* The attack step is one 16-bit store in the original, low byte first, so it also
     * clears StepInitialized (the byte after AttackStep). */
    attack_vars->AttackStep = (boosts_left > 0) ? BOOSTED_ATTACK_STEP : FINAL_ATTACK_STEP;
    attack_vars->StepInitialized = 0;
}

/* ai_attackBoostedTargetPanel(r3, r5 = battle object, r7 = attack vars);
 * r1 and r3 are left as the targeting routine leaves them */
Next ai_attackBoostedTargetPanel(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    attack_boosted_target_panel(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitDurationThenExit_8100A08 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Attack state: wait for the attack's duration, then reset the animation and leave
 * the attack state. StepInitialized doubles as the "timer has been started" marker. */
/* Result mask that leaves all of the caller's values in place. */
#define KEEP_ALL_CALLER_VALUES 0xFFFFFFFF

/* While still waiting, the result keeps the caller's values; once the time is up, it is
 * what leaving the attack state returns. */
ExitAttackResult wait_then_exit_attack_sub_8100A08(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                   u32 held_value) {
    /* Held value unchanged, carry clear, keep everything else, add nothing. */
    ExitAttackResult still_waiting = {held_value, 0, KEEP_ALL_CALLER_VALUES, 0, 0};

    if (attack_vars->StepInitialized == 0) {
        /* First frame: start the countdown from the attack's duration. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return still_waiting;
    }

    s32 time_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = time_left;
    if (time_left > 0) {
        return still_waiting;
    }

    battle_object->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(battle_object);
}

/* aiAttack_waitDurationThenExit_8100A08(r5 = battle object, r7 = attack vars). */
Next aiAttack_waitDurationThenExit_8100A08(void) {
    ExitAttackResult result = wait_then_exit_attack_sub_8100A08(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_runHitElementStepHandler_8100A2C ── */
/* the handlers of off_8100A40 (typed functions, called directly) */
void ai_attack_step_move_to_target(BattleObject *obj, u32 exitR6, AIAttackVars *vars);
CollisionPanelsResult attack_stepTeleportToTarget(BattleObject *battleObjectAddr, BattleObject *battleObject,
                                                  AIAttackVars *attackVars);
void ai_attack_step_sub_8100B04(BattleObject *battle_object, AIAttackVars *ai_vars);
u32 charge_front_panel_region(BattleObject *obj, AIAttackVars *vars, u32 flipArgsLeft);
void aiAttack_twoPanelsAheadStep(BattleObject *object, AIAttackVars *attackVars);
void advance_attack_step_sub_8100BA6(AIAttackVars *attack_vars);
MoveStepResult_aiAttack_moveToFuturePanelStep_8100BC6 move_to_future_panel_step(BattleObject *obj,
                                                                                AIAttackVars *ai_vars, u32 caller_data,
                                                                                u32 caller_flags,
                                                                                CollisionPanelsResult *panels);
/* Selectors of off_8100A40 (a byte offset; the ROM words, in order: 0x08100a5d, 0x08100acd, 0x08100b05, 0x08100b2d, 0x08100b73, 0x08100ba7, 0x08100bc7). */
enum {
    RUN_AI_ATTACK_STEP_MOVE_TO_TARGET = 0,
    RUN_AI_ATTACK_STEP_TELEPORT_TO_TARGET = 4,
    RUN_AI_ATTACK_ANIM5_THEN6_STEP_8100B04 = 8,
    RUN_AI_CHARGE_FRONT_PANEL_REGION = 12,
    RUN_AI_ATTACK_HIT_TWO_PANELS_AHEAD_STEP_8100B72 = 16,
    RUN_AI_ATTACK_WAIT_ATTACK_DURATION_STEP_8100BA6 = 20,
    RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_STEP_8100BC6 = 24,
};

/* Run one frame of the attack's current step (move or teleport to the target,
 * charge the front panels, hit two panels ahead, and so on). The attack vars
 * byte at oAIAttackVars_HitElement is a byte offset into the handler table. */
static void run_attack_step_aiAttack_runHitElementStepHandler_8100A2C(AIAttackVars *attack_vars, BattleObject *obj,
                                                                      u32 exitR6, AIAttackVars *vars) {
    u32 step_offset = attack_vars->AttackStep;

    switch (step_offset) {
    case RUN_AI_ATTACK_STEP_MOVE_TO_TARGET:
        ai_attack_step_move_to_target(obj, exitR6, vars);
        break;
    case RUN_AI_ATTACK_STEP_TELEPORT_TO_TARGET:
        attack_stepTeleportToTarget(obj, obj, vars);
        break;
    case RUN_AI_ATTACK_ANIM5_THEN6_STEP_8100B04:
        ai_attack_step_sub_8100B04(obj, vars);
        break;
    case RUN_AI_CHARGE_FRONT_PANEL_REGION:
        charge_front_panel_region(obj, vars, 0);
        break;
    case RUN_AI_ATTACK_HIT_TWO_PANELS_AHEAD_STEP_8100B72:
        aiAttack_twoPanelsAheadStep(obj, vars);
        break;
    case RUN_AI_ATTACK_WAIT_ATTACK_DURATION_STEP_8100BA6:
        advance_attack_step_sub_8100BA6(vars);
        break;
    case RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_STEP_8100BC6: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        move_to_future_panel_step(obj, vars, 0, 0, &panels);
        break;
    }
    default: /* out of domain: byte offset 28 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* aiAttack_runHitElementStepHandler_8100A2C(r7 = AI attack vars)
 * r7 is kept across the step, as the original's push/pop does. */
Next aiAttack_runHitElementStepHandler_8100A2C(void) {
    u32 attack_vars = R7;
    run_attack_step_aiAttack_runHitElementStepHandler_8100A2C(G(AIAttackVars, attack_vars), G(BattleObject, R5), R6,
                                                              G(AIAttackVars, R7));
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepMoveToTarget ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackStepMoveToTarget: 08100A5C-08100ACC THUMB, bn6f asm31.s:166029 */

/* Give up the move: mark the attack as failed and leave the attack state. */
static void exit_attack_state_ai_attackStepMoveToTarget(BattleObject *obj, AIAttackVars *vars) {
    vars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

/* Attack already started: count the step timer down; when it runs out, mark the attack step. */
static void count_down_step_timer_ai_attackStepMoveToTarget(AIAttackVars *vars) {
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* First call: pick a destination, reserve it and the current panel, and start the move. */
void ai_attack_step_move_to_target(BattleObject *obj, u32 exitR6, AIAttackVars *vars) {
    if (vars->StepInitialized != 0) {
        count_down_step_timer_ai_attackStepMoveToTarget(vars);
        return;
    }

    vars->StepInitialized = AI_STEP_INITIALIZED;
    if (!object_can_move(obj)) {
        exit_attack_state_ai_attackStepMoveToTarget(obj, vars);
        return;
    }

    /* The data table holds the required and the excluded panel flags: 0x10 and 0xF880080. */
    const u32 *panelFlags = dword_8100AC4;
    AiPanelPosition target = choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback,
                                                    *panelFlags, panelFlags[1], obj, vars);
    if (target.x == 0) {
        exit_attack_state_ai_attackStepMoveToTarget(obj, vars);
        return;
    }

    vars->TargetPanelX = target.x;
    vars->TargetPanelY = target.y;
    reserve_panel(target.x, target.y, (ObjectHeader *)obj);

    /* Record the object's current panel as its future panel, then reserve it too. */
    u32 currentX = obj->PanelX;
    u32 currentY = obj->PanelY;
    obj->FuturePanelX = currentX;
    obj->FuturePanelY = currentY;
    reserve_panel(currentX, currentY, (ObjectHeader *)obj);

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    obj->CurAnim = CUR_ANIM_DESPAWN;
    vars->AttackSucceeded = 1;
    vars->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
}

/* ai_attackStepMoveToTarget(r5 = object, r6 = exit argument, r7 = attack vars) */
Next ai_attackStepMoveToTarget(void) {
    ai_attack_step_move_to_target(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTeleportToTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackStepTeleportToTarget(BattleObject *battleObjectAddr) {
    set_coordinates_from_panels(battleObjectAddr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* ai_attackStepTeleportToTarget (08100ACC): one step of the teleport attack.
 * First step: claim the attack element, play anim 3, move the object to the
 * target panel, and start a 2-frame timer.
 * Later steps: count the timer down. When it reaches zero or below, return the
 * object to idle (anim 0) and set AttackStep to 8.
 * battleObjectAddr is the guest address the generated wrappers need; the
 * battleObject and attackVars pointers are the same objects for field access. */
CollisionPanelsResult attack_stepTeleportToTarget(BattleObject *battleObjectAddr, BattleObject *battleObject,
                                                  AIAttackVars *attackVars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = CUR_ANIM_ANIM_WAIT;
        battleObject->PanelX = attackVars->TargetPanelX;
        battleObject->PanelY = attackVars->TargetPanelY;
        call_object_setCoordinatesFromPanels_ai_attackStepTeleportToTarget(battleObjectAddr);
        panels = update_collision_panels_object_updateCollisionPanels(battleObjectAddr);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
        return panels;
    }

    /* Count down. The step ends when the timer was 1 or already 0. */
    u16 timerBeforeStep = attackVars->StepTimer;
    attackVars->StepTimer = timerBeforeStep - 1;
    if (timerBeforeStep > 1) {
        return panels;
    }

    battleObject->CurAnim = 0;
    /* The original writes the step as one 16-bit store over AttackStep (low byte)
     * and StepInitialized (high byte), in that order on little-endian hardware. */
    attackVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP & 0xFF;
    attackVars->StepInitialized = AI_ATTACK_STEP_NEXT_STEP >> 8;

    return panels;
}

/* Thin adapter. The guest addresses are kept for the calls, and the pointers
 * give field access. The collision-panel update leaves its own results behind,
 * so the adapter writes no outputs. */
Next ai_attackStepTeleportToTarget(void) {
    CollisionPanelsResult panels =
        attack_stepTeleportToTarget(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_anim5Then6Step_8100B04 ── */
enum {
    ATTACK_STEP_FRAMES_sub_8100B04 = 0x13, /* length of the first attack animation step */
};

/* Attack-state step. The first call sets up the attack: the default element, the
 * attack start animation and the step timer. Later calls count the timer down.
 * When it runs out, the attack switches to the next animation and arms the hit
 * element. */
void ai_attack_step_sub_8100B04(BattleObject *battle_object, AIAttackVars *ai_vars) {
    if (ai_vars->StepInitialized == 0) {
        ai_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_object->CurAnim = CUR_ANIM_ATTACK_START;
        ai_vars->StepTimer = ATTACK_STEP_FRAMES_sub_8100B04;
        return;
    }

    /* Signed compare, so a timer that is already zero also counts as run out. */
    s32 remaining = ai_vars->StepTimer - 1;
    ai_vars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    battle_object->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;
    /* One halfword store covering both the attack step and the attack element. */
    ai_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
}

/* aiAttack_anim5Then6Step_8100B04(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_anim5Then6Step_8100B04(void) {
    ai_attack_step_sub_8100B04(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chargeFrontPanelRegion ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    CHARGE_HIGHLIGHT_OFF_BIT_ai_chargeFrontPanelRegion =
        4, /* bit of ChargeCycles: the highlight is skipped while it is set */
    CHARGE_HIGHLIGHT_SHAPE_ai_chargeFrontPanelRegion = 4 /* panel shape highlighted in front of the object */
};

/* ai_chargeFrontPanelRegion: while charging, blink the highlight of the panel region
 * in front of the object (on for 4 cycles, off for 4) and count down the step timer.
 * When the timer runs out, store AI_ATTACK_STEP_MOVE at the start of the attack vars.
 *
 * The first call (StepInitialized == 0) starts the charge: it sets StepInitialized,
 * copies AttackBoost2 into StepTimer, and clears ChargeCycles.
 *
 * Returns what the highlight left of its flip arguments, or the value passed in
 * if no highlight ran. */
u32 charge_front_panel_region(BattleObject *obj, AIAttackVars *vars, u32 flipArgsLeft) {
    if (vars->StepInitialized == 0) {
        /* Start the charge. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = vars->AttackBoost2;
        vars->ChargeCycles = 0;
        return flipArgsLeft;
    }

    if ((++vars->ChargeCycles & CHARGE_HIGHLIGHT_OFF_BIT_ai_chargeFrontPanelRegion) == 0) {
        u32 frontDirection = front_direction_of(obj).facing_multiplier;
        u32 panelX = obj->PanelX;
        u32 panelY = obj->PanelY;
        u32 flip = obj->DirectionFlip;
        u32 alliance = obj->Alliance;
        u32 flipArgs = (flip << 8) | alliance;

        flipArgsLeft = highlight_panel_region(frontDirection + panelX, panelY,
                                              CHARGE_HIGHLIGHT_SHAPE_ai_chargeFrontPanelRegion, flipArgs)
                           .row_index_or_flip_mode;
    }

    /* Count down the step timer; move on once it is no longer positive (signed). */
    s32 stepTimer = vars->StepTimer - 1;
    vars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return flipArgsLeft;
    }
    vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    return flipArgsLeft;
}

Next ai_chargeFrontPanelRegion(void) {
    charge_front_panel_region(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_hitTwoPanelsAheadStep_8100B72 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline void call_object_setCounterTime_aiAttack_hitTwoPanelsAheadStep_8100B72(u32 value, BattleObject *obj) {
    set_counter_time(value, obj, 0);
}

TwoPanelsAheadResult ai_attackTwoPanelsAhead(BattleObject *attacker, AIAttackVars *attackVars, u32 panelYOrHeaderFlags,
                                             u32 elementOrAlliance);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_aiAttack_hitTwoPanelsAheadStep_8100B72(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Two-panels-ahead attack step. Values from the original disassembly. */
#define AI_TWO_PANEL_COUNTER_TIME     0x12 /* counter time passed to object_setCounterTime */
#define AI_TWO_PANEL_ANIM             7    /* battle object animation for the strike */
#define AI_TWO_PANEL_SOUND            0x99 /* sound effect id */
#define AI_TWO_PANEL_STEP_TIMER_START 0x1E /* frames before the hit step runs */
#define AI_TWO_PANEL_ATTACK_STEP      0x14 /* attack step set when the timer runs out */

/* Runs one step of the attack. On the first step (attack element still 0) it starts the
 * attack: sets the element and animation, sets the counter time, strikes the two panels
 * ahead of the target, plays the sound and arms the step timer. On later steps it counts
 * the timer down and, once it has run out, sets the attack step. */
void aiAttack_twoPanelsAheadStep(BattleObject *object, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized != 0) {
        /* Count the timer down. The branch fires only while the new value is > 0 (signed). */
        s32 timerLeft = attackVars->StepTimer - 1;
        attackVars->StepTimer = timerLeft;
        if (timerLeft <= 0) {
            /* The original writes a halfword here, so the attack element byte
             * (the byte after the attack step) is cleared as well. */
            attackVars->AttackStep = AI_TWO_PANEL_ATTACK_STEP;
            attackVars->StepInitialized = 0;
        }
        return;
    }

    /* First step: start the attack. */
    attackVars->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = AI_TWO_PANEL_ANIM;
    call_object_setCounterTime_aiAttack_hitTwoPanelsAheadStep_8100B72(AI_TWO_PANEL_COUNTER_TIME, object);

    /* This step has no panel or element values of its own to hand to the strike.
     * The sound effect takes the strike's panel/flags result as its second argument. */
    TwoPanelsAheadResult strike = ai_attackTwoPanelsAhead(object, attackVars, 0, 0);
    call_PlaySoundEffect_aiAttack_hitTwoPanelsAheadStep_8100B72(AI_TWO_PANEL_SOUND, strike.panel_y_or_header_flags);

    attackVars->StepTimer = AI_TWO_PANEL_STEP_TIMER_START;
}

/* aiAttack_hitTwoPanelsAheadStep_8100B72: 08100B72-08100BA6 THUMB, bn6f asm31.s:166197
 * Takes the battle object and the AI attack vars from the caller. No result is computed here. */
Next aiAttack_hitTwoPanelsAheadStep_8100B72(void) {
    aiAttack_twoPanelsAheadStep(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitAttackDurationStep_8100BA6 ── */
/* aiAttack_waitAttackDurationStep_8100BA6 (08100BA6-08100BC6): advances the attack step timer for the AI attack
 * vars block. If no element is set yet, it sets the element to the neutral default and
 * loads the step timer from the attack duration. Otherwise it counts the timer down, and
 * when it reaches zero or below it sets the attack step to the hit step. */
void advance_attack_step_sub_8100BA6(AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return;
    }

    /* The decrement is a 32-bit subtract of the zero-extended timer, so the test
     * is on the signed result before it is truncated back to 16 bits. */
    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    if (remaining <= 0) {
        *(u16 *)&attack_vars->AttackStep = AI_ATTACK_STEP_HIT; /* halfword store: also clears the next byte */
    }
}

/* aiAttack_waitAttackDurationStep_8100BA6: inputs r7 (attack vars), lr; no outputs */
Next aiAttack_waitAttackDurationStep_8100BA6(void) {
    advance_attack_step_sub_8100BA6(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToFuturePanelStep_8100BC6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_aiAttack_moveToFuturePanelStep_8100BC6(u32 gridX, u32 gridY,
                                                                                         u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttack_moveToFuturePanelStep_8100BC6(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
typedef struct {
    u32 collision_data;
    u32 flags;
} call_object_clearFlag_result_aiAttack_moveToFuturePanelStep_8100BC6;
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline call_object_clearFlag_result_aiAttack_moveToFuturePanelStep_8100BC6
call_object_clearFlag_aiAttack_moveToFuturePanelStep_8100BC6(u32 clear_mask, BattleObject *object) {
    ObjectFlagsResult result = clear_object_flags(clear_mask, object);
    return (call_object_clearFlag_result_aiAttack_moveToFuturePanelStep_8100BC6){result.collision_data, result.flags};
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_aiAttack_moveToFuturePanelStep_8100BC6(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
typedef struct {
    u32 data;
    u32 carry;
    u32 keep_mask;
    u32 object_flags;
    u32 ai_data;
} call_object_exitAttackState_result_aiAttack_moveToFuturePanelStep_8100BC6;
/* generated wrapper: object_exitAttackState calls its typed function exit_attack_state_object_exitAttackState directly (C values, no guest registers) */
static inline call_object_exitAttackState_result_aiAttack_moveToFuturePanelStep_8100BC6
call_object_exitAttackState_aiAttack_moveToFuturePanelStep_8100BC6(BattleObject *battle_object) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState(battle_object);
    return (call_object_exitAttackState_result_aiAttack_moveToFuturePanelStep_8100BC6){
        result.ai_or_collision_data, result.carry, result.keep_mask, result.object_flags, result.ai_data};
}

#define KEEP_ALL_BITS 0xFFFFFFFF

enum {
    MOVE_STEP_ANIM = 3,
    MOVE_STEP_FRAMES_aiAttack_moveToFuturePanelStep_8100BC6 = 12,
    FLAG_CLEARED_BEFORE_MOVE = 0x40,    /* object flag dropped before the object is marked as moving */
    FLAG_CLEARED_AFTER_MOVE_BIT = 0x16, /* object flag dropped once it is marked as moving */
};

/* What one step leaves for its caller. */

/* Move the object onto its future panel, then wait 12 frames before leaving the attack.
 * The caller's data and flags are returned unchanged while waiting. */
MoveStepResult_aiAttack_moveToFuturePanelStep_8100BC6 move_to_future_panel_step(BattleObject *obj,
                                                                                AIAttackVars *ai_vars, u32 caller_data,
                                                                                u32 caller_flags,
                                                                                CollisionPanelsResult *panels) {
    if (ai_vars->StepInitialized == 0) {
        ai_vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = MOVE_STEP_ANIM;

        /* release the reservation on the panel being left */
        call_object_removePanelReserve_aiAttack_moveToFuturePanelStep_8100BC6(obj->PanelX, obj->PanelY, (uintptr_t)obj);

        /* step onto the future panel and release its reservation too */
        u32 x = obj->FuturePanelX;
        u32 y = obj->FuturePanelY;
        obj->PanelX = x;
        obj->PanelY = y;
        call_object_removePanelReserve_aiAttack_moveToFuturePanelStep_8100BC6(x, y, (uintptr_t)obj);

        call_object_setCoordinatesFromPanels_aiAttack_moveToFuturePanelStep_8100BC6(obj);
        *panels = update_collision_panels_object_updateCollisionPanels(obj);

        call_object_clearFlag_aiAttack_moveToFuturePanelStep_8100BC6(FLAG_CLEARED_BEFORE_MOVE, obj);
        call_object_setFlag1_aiAttack_moveToFuturePanelStep_8100BC6(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
        call_object_clearFlag_result_aiAttack_moveToFuturePanelStep_8100BC6 cleared =
            call_object_clearFlag_aiAttack_moveToFuturePanelStep_8100BC6(1u << FLAG_CLEARED_AFTER_MOVE_BIT, obj);

        ai_vars->StepTimer = MOVE_STEP_FRAMES_aiAttack_moveToFuturePanelStep_8100BC6;

        return (MoveStepResult_aiAttack_moveToFuturePanelStep_8100BC6){
            .value = MOVE_STEP_FRAMES_aiAttack_moveToFuturePanelStep_8100BC6,
            .data = cleared.collision_data,
            .flags = cleared.flags,
            .keep_mask = KEEP_ALL_BITS,
            .ai_data = 0,
            .carry = false,
            .keeps_overflow = true,
        };
    }

    u32 remaining = ai_vars->StepTimer - 1;
    ai_vars->StepTimer = remaining;

    if ((s32)remaining > 0) {
        /* still waiting: the countdown did not borrow */
        return (MoveStepResult_aiAttack_moveToFuturePanelStep_8100BC6){
            .value = remaining,
            .data = caller_data,
            .flags = caller_flags,
            .keep_mask = KEEP_ALL_BITS,
            .ai_data = 0,
            .carry = true,
            .keeps_overflow = false,
        };
    }

    /* timer expired: leave the attack */
    call_object_exitAttackState_result_aiAttack_moveToFuturePanelStep_8100BC6 exit_state =
        call_object_exitAttackState_aiAttack_moveToFuturePanelStep_8100BC6(obj);
    return (MoveStepResult_aiAttack_moveToFuturePanelStep_8100BC6){
        .value = 0,
        .data = exit_state.data,
        .flags = (caller_flags & exit_state.keep_mask) | exit_state.object_flags,
        .keep_mask = exit_state.keep_mask,
        .ai_data = exit_state.ai_data,
        .carry = exit_state.carry != 0,
        .keeps_overflow = false,
    };
}

/* aiAttack_moveToFuturePanelStep_8100BC6(r5 = object, r7 = attack vars) -> r0, r1, r2, r3, flags */
Next aiAttack_moveToFuturePanelStep_8100BC6(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 caller_r4 = R4, caller_r6 = R6, return_addr = LR;
    MoveStepResult_aiAttack_moveToFuturePanelStep_8100BC6 result =
        move_to_future_panel_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2, &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R0 = result.value, R1 = result.data, R2 = result.flags,
    R3 = (R3 & result.keep_mask) | result.ai_data, R4 = caller_r4, R6 = caller_r6, LR = return_addr;
    SET_FLAGS_NZ(result.value);
    cpu.c = result.carry;
    cpu.v = OVERFLOW_FLAG() & result.keeps_overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementState_8100C1C ── */
/* the handlers of off_8100C30 (typed functions, called directly) */
void attack_move_to_panel_step(BattleObject *obj, AIAttackVars *vars);
u32 attack_advance_step(BattleObject *object, AIAttackVars *attack, u32 collision_address,
                        CollisionPanelsResult *panels);
void ai_attack_wind_up_update(BattleObject *battleObject, AIAttackVars *attackVars, u32 collision_address);
void battle_sweep_target_panel_step(AIAttackVars *vars, BattleObject *object, u32 *panel_row);
void step_targeted_panel_attack(BattleObject *battle_object, AIAttackVars *attack_vars, u32 *panel_row);
ExitAttackResult wait_attack_duration_sub_8100DB2(BattleObject *object, u32 unchanged_value, AIAttackVars *attack_vars);
/* Attack-step table in bn6f: indexed by the attack's attack step.
 * The original adds the element byte directly as a byte offset, so the same is done here. */

/* Selectors of off_8100C30 (a byte offset; the ROM words, in order: 0x08100c49, 0x08100cb9, 0x08100cff, 0x08100d2d, 0x08100d6b, 0x08100db3). */
enum {
    RUN_AI_ATTACK_MOVE_TO_PANEL_STEP = 0,
    RUN_AI_ATTACK_ADVANCE_STEP = 4,
    RUN_AI_ATTACK_WIND_UP_UPDATE = 8,
    RUN_AI_BATTLESWEEP_TARGET_PANEL_STEP = 12,
    RUN_AI_STEP_TARGETED_PANEL_ATTACK = 16,
    RUN_AI_ATTACK_WAIT_DURATION_THEN_EXIT_8100DB2 = 20,
};

/* Run the attack-step routine that matches this AI's attack step. */
static void run_attack_step_sub_8100C1C(AIAttackVars *attack_vars, BattleObject *obj) {
    u32 hit_element = attack_vars->AttackStep;
    switch (hit_element) {
    case RUN_AI_ATTACK_MOVE_TO_PANEL_STEP:
        attack_move_to_panel_step(obj, attack_vars);
        break;
    case RUN_AI_ATTACK_ADVANCE_STEP: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        attack_advance_step(obj, attack_vars, 0, &panels);
        break;
    }
    case RUN_AI_ATTACK_WIND_UP_UPDATE:
        ai_attack_wind_up_update(obj, attack_vars, 0);
        break;
    case RUN_AI_BATTLESWEEP_TARGET_PANEL_STEP: {
        u32 left_r1 = 0;
        battle_sweep_target_panel_step(attack_vars, obj, &left_r1);
        break;
    }
    case RUN_AI_STEP_TARGETED_PANEL_ATTACK: {
        u32 left_r1 = 0;
        step_targeted_panel_attack(obj, attack_vars, &left_r1);
        break;
    }
    case RUN_AI_ATTACK_WAIT_DURATION_THEN_EXIT_8100DB2:
        wait_attack_duration_sub_8100DB2(obj, 0, attack_vars);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* aiAttack_dispatchHitElementState_8100C1C(r7 = AI attack vars); r0, r1 and flags are clobbered and the
 * callee's results in r1, r3, r5, r8-r12 are left as the callee set them. */
Next aiAttack_dispatchHitElementState_8100C1C(void) {
    run_attack_step_sub_8100C1C(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_attackMoveToPanelStep ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Frames the object waits after moving before the step is finished. */
#define MOVE_STEP_FRAMES 2
/* Value of oAIAttackVars_AttackElement while the post-move wait is running. */
/* Value written to the halfword at oAIAttackVars_HitElement once the wait is over. */
#define MOVE_STEP_DONE 4

typedef struct {
    u32 x, y;
} ChosenPanel;

/* Call the attack's panel-choosing routine with this alliance's panel filters.
 * It returns the chosen panel, with x == 0 if there is none. */
static ChosenPanel call_panel_choose_callback_ai_attackMoveToPanelStep(u32 callback, u32 required_flags,
                                                                       u32 forbidden_flags, BattleObject *object,
                                                                       AIAttackVars *vars) {
    AiPanelPosition panel = choose_ai_target_panel(0, callback, required_flags, forbidden_flags, object, vars);
    return (ChosenPanel){panel.x, panel.y};
}

/* Give up on moving: record that no move happened and leave the attack state. */
static void abort_move(BattleObject *obj, AIAttackVars *vars) {
    vars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

/* Attack step that moves the object to a panel chosen by the attack's callback,
 * then waits a couple of frames before advancing. */
void attack_move_to_panel_step(BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized != 0) {
        /* already moved: count down the wait */
        s32 frames_left = vars->StepTimer - 1;
        vars->StepTimer = frames_left;
        if (frames_left <= 0) {
            vars->StepAndInitFlag = MOVE_STEP_DONE;
        }
        return;
    }

    vars->StepInitialized = AI_STEP_INITIALIZED;
    if (!object_can_move(obj)) {
        abort_move(obj, vars);
        return;
    }

    /* one pair of panel filter words per alliance */
    const Rec_byte_8100CA8 *filter = &byte_8100CA8[obj->Alliance];
    u32 required_flags = filter->unk_00;
    u32 forbidden_flags = filter->unk_04;
    ChosenPanel panel = call_panel_choose_callback_ai_attackMoveToPanelStep(vars->PanelChooseCallback, required_flags,
                                                                            forbidden_flags, obj, vars);
    if (panel.x == 0) {
        abort_move(obj, vars);
        return;
    }

    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    obj->CurAnim = CUR_ANIM_DESPAWN;
    vars->AttackSucceeded = 1;
    vars->StepTimer = MOVE_STEP_FRAMES;
}

/* ai_attackMoveToPanelStep(r5 = battle object, r7 = AI attack vars) */
Next ai_attackMoveToPanelStep(void) {
    attack_move_to_panel_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackAdvanceStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackAdvanceStep(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackAdvanceStep(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_attackAdvanceStep(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackAdvanceStep(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum { OBJECT_FLAG_CLEARED_ON_MOVE_START = 0x40 };

/* ai_attackAdvanceStep (0x08100CB8): one step of an attack AI.
 * The first step starts the attack: move the object onto its future panel,
 * switch to the attack animation, and start the step timer. Later steps count
 * the timer down and, when it runs out, set AttackStep.
 * Returns the address of the object's collision data when the move starts,
 * else the incoming value unchanged. */
u32 attack_advance_step(BattleObject *object, AIAttackVars *attack, u32 collision_address,
                        CollisionPanelsResult *panels) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;

        u32 futureX = object->FuturePanelX;
        u32 futureY = object->FuturePanelY;
        object->PanelX = futureX;
        object->PanelY = futureY;

        call_object_removePanelReserve_ai_attackAdvanceStep(futureX, futureY, (uintptr_t)object);
        call_object_setCoordinatesFromPanels_ai_attackAdvanceStep(object);
        *panels = update_collision_panels_object_updateCollisionPanels(object);
        call_object_clearFlag_ai_attackAdvanceStep(OBJECT_FLAG_CLEARED_ON_MOVE_START, object);
        collision_address =
            call_object_setFlag1_ai_attackAdvanceStep(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

        attack->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
    } else {
        /* Count the timer down; at zero or below, set the attack step.
         * (This is a halfword store at oAIAttackVars_HitElement.) */
        s32 timer = attack->StepTimer - 1;
        attack->StepTimer = timer;
        if (timer <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        }
    }

    return collision_address;
}

/* ai_attackAdvanceStep(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next ai_attackAdvanceStep(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = attack_advance_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackWindUpUpdate ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

/* Wind-up phase of an AI attack: start the wind-up animation on the first frame,
 * then count down the step timer and release the attack when it runs out. */
enum {
    ANIM_ATTACK_WIND_UP = 5,
    ANIM_ATTACK_RELEASE = 6,
    WIND_UP_COUNTER_TIME = 0x12, /* counter time set on the battle object */
    WIND_UP_STEP_FRAMES = 0x13,  /* initial value of the step timer */
    ATTACK_STEP_ON_RELEASE = 0xC
};

/* What setting the counter time leaves for the caller; unchanged on later frames. */

void ai_attack_wind_up_update(BattleObject *battleObject, AIAttackVars *attackVars, u32 collision_address) {
    if (attackVars->StepInitialized == 0) {
        /* First frame of the attack: start the wind-up and its timers. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = ANIM_ATTACK_WIND_UP;
        set_counter_time(WIND_UP_COUNTER_TIME, battleObject, collision_address);
        attackVars->StepTimer = WIND_UP_STEP_FRAMES;
    } else {
        /* Count the wind-up down; when it reaches zero, release the attack. */
        s32 timer = attackVars->StepTimer - 1;
        attackVars->StepTimer = timer;
        if (timer <= 0) {
            battleObject->CurAnim = ANIM_ATTACK_RELEASE;
            attackVars->StepAndInitFlag = ATTACK_STEP_ON_RELEASE;
        }
    }
}

/* ai_attackWindUpUpdate: r5 = battle object, r7 = AI attack vars. */
Next ai_attackWindUpUpdate(void) {
    ai_attack_wind_up_update(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── ai_battlesweepTargetPanelStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* panel_col and panel_row: the panel column and row found one step in front of the object. */
FrontPanel find_front_panel(BattleObject *object, BattleObject *objectAddress);
typedef struct {
    u32 panel_col;
    u32 panel_row;
} call_aiAttack_checkFrontTargetPanel_8101190_result;
/* generated wrapper: aiAttack_checkFrontTargetPanel_8101190 calls its typed function find_front_panel directly (C values, no guest registers) */
static inline call_aiAttack_checkFrontTargetPanel_8101190_result call_aiAttack_checkFrontTargetPanel_8101190(
    BattleObject *r5) {
    FrontPanel result = find_front_panel(r5, r5);
    return (call_aiAttack_checkFrontTargetPanel_8101190_result){result.x, result.y};
}

void spawn_ai_move_attack_object(u32 target_x, u32 target_y, BattleObject *owner, AIAttackVars *attack_vars);

/* Store the attack step at AttackStep. The original does one halfword store there,
 * which also writes the high byte into StepInitialized; both bytes are written here
 * in the same order. */
static void store_attack_step(AIAttackVars *vars, u16 step) {
    vars->AttackStep = step & 0xFF;
    vars->StepInitialized = step >> 8;
}

/* ai_battlesweepTargetPanelStep: 08100D2C-08100D6A THUMB, bn6f asm31.s:166451
 *
 * The first call (StepInitialized == 0) picks the front target panel and starts
 * the sweep. Later calls count down the step timer and, when it runs out,
 * spawn the attack object on the chosen panel.
 *
 * panel_row receives the target panel's row; it is left unchanged while the
 * timer is still running. */
void battle_sweep_target_panel_step(AIAttackVars *vars, BattleObject *object, u32 *panel_row) {
    if (vars->StepInitialized == 0) {
        /* First call: mark the element, then look for a front target panel. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        call_aiAttack_checkFrontTargetPanel_8101190_result front = call_aiAttack_checkFrontTargetPanel_8101190(object);

        if (front.panel_col != 0) {
            /* Found a panel: aim at it and set the step timer from AttackBoost2. */
            vars->TargetPanelX = front.panel_col;
            vars->TargetPanelY = front.panel_row;
            vars->StepTimer = vars->AttackBoost2;
        } else {
            /* No panel found. */
            store_attack_step(vars, AI_ATTACK_STEP_COUNTDOWN);
        }
        *panel_row = front.panel_row;
        return;
    }

    /* Later calls: count the step timer down. */
    s32 remaining = vars->StepTimer - 1;
    vars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    /* Timer expired: spawn the attack object on the chosen panel. */
    vars->SubStepIndex = 0;
    u32 target_x = vars->TargetPanelX;
    /* Set before the spawn, so that whatever the spawn leaves here is kept. */
    *panel_row = vars->TargetPanelY;
    spawn_ai_move_attack_object(target_x, *panel_row, object, vars);
    store_attack_step(vars, AI_ATTACK_STEP_MOVE);
}

/* Thin adapter: r7 = attack vars, r5 = battle object, r1 = panel row (in/out). */
Next ai_battlesweepTargetPanelStep(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    battle_sweep_target_panel_step(G(AIAttackVars, R7), G(BattleObject, R5), &R1);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_stepTargetedPanelAttack ── */
/* ai_stepTargetedPanelAttack (08100D6A): targeted-panel AI attack step.
 * Picks a target panel first, then fires the attack object at it each time the
 * step timer runs out, five times in all. If no panel is found, or the five
 * shots are done, the attack ends by setting AttackStep to 0x14. */

PanelCell find_target_panel_sub_81011B2(BattleObject *object, AIAttackVars *attackVars);
void spawn_ai_move_attack_object(u32 target_x, u32 target_y, BattleObject *owner, AIAttackVars *attack_vars);

enum {
    ATTACK_PHASE_CHOOSE_PANEL = 0, /* StepInitialized before a panel is chosen */
    BATTLE_ANIM_TARGETING = 7,     /* CurAnim while the attack targets */
    ATTACK_END_ATTACK_STEP = 0x14, /* AttackStep value that ends the attack */
    ATTACK_SHOT_COUNT = 5
};

/* One halfword store: AttackStep gets the end value and StepInitialized is cleared. */
static void end_attack_ai_stepTargetedPanelAttack(AIAttackVars *attack_vars) {
    attack_vars->StepAndInitFlag = ATTACK_END_ATTACK_STEP;
}

/* First step: pick the target panel, then start the shot timer.
 * panel_row receives the row from the panel search. */
static void choose_target_panel_ai_stepTargetedPanelAttack(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                           u32 *panel_row) {
    PanelCell found;

    attack_vars->StepInitialized = AI_STEP_INITIALIZED; /* StepInitialized while firing at the panel */
    battle_object->CurAnim = BATTLE_ANIM_TARGETING;

    found = find_target_panel_sub_81011B2(battle_object, attack_vars);
    *panel_row = found.row;
    if (found.column == 0) { /* no panel found: end the attack */
        end_attack_ai_stepTargetedPanelAttack(attack_vars);
        return;
    }

    attack_vars->TargetPanelX = found.column;
    attack_vars->TargetPanelY = found.row;
    attack_vars->StepTimer = attack_vars->TimerOrCycles;
}

/* Later steps: count down the timer, and fire one shot when it runs out.
 * panel_row is left alone while waiting; when firing it holds the target row
 * going into the spawn, which may replace it. */
static void fire_at_target(BattleObject *battle_object, AIAttackVars *attack_vars, u32 *panel_row) {
    /* the timer is loaded unsigned and the result compared as signed */
    s32 timer_left = attack_vars->StepTimer - 1;
    u32 shots_fired;

    attack_vars->StepTimer = timer_left;
    if (timer_left > 0) { /* still waiting for the next shot */
        return;
    }

    *panel_row = attack_vars->TargetPanelY;
    spawn_ai_move_attack_object(attack_vars->TargetPanelX, *panel_row, battle_object, attack_vars);

    shots_fired = (u32)attack_vars->SubStepIndex + 1;
    attack_vars->SubStepIndex = shots_fired;
    if (shots_fired >= ATTACK_SHOT_COUNT) { /* all shots fired */
        end_attack_ai_stepTargetedPanelAttack(attack_vars);
        return;
    }

    attack_vars->StepInitialized = ATTACK_PHASE_CHOOSE_PANEL;
}

void step_targeted_panel_attack(BattleObject *battle_object, AIAttackVars *attack_vars, u32 *panel_row) {
    if (attack_vars->StepInitialized == ATTACK_PHASE_CHOOSE_PANEL) {
        choose_target_panel_ai_stepTargetedPanelAttack(battle_object, attack_vars, panel_row);
    } else {
        fire_at_target(battle_object, attack_vars, panel_row);
    }
}

/* r5 = battle object, r7 = attack vars. The panel row goes out in r1; r3 is
 * left as the calls leave it. */
Next ai_stepTargetedPanelAttack(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    step_targeted_panel_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitDurationThenExit_8100DB2 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* keep mask of an ExitAttackResult that leaves the caller's values as they were */
#define KEEP_ALL_aiAttack_waitDurationThenExit_8100DB2 0xFFFFFFFF

/* Attack state that waits for the attack's duration, then leaves the attack state.
 * The first call only starts the timer. Later calls count it down, and when it
 * runs out the object's animation is reset to 0 and the attack ends.
 * Returns what ending the attack leaves behind; while still waiting, the result
 * keeps the caller's values as they were. */
ExitAttackResult wait_attack_duration_sub_8100DB2(BattleObject *object, u32 unchanged_value,
                                                  AIAttackVars *attack_vars) {
    /* passed-in scratch value, no carry, everything kept, nothing added */
    ExitAttackResult still_waiting = {unchanged_value, 0, KEEP_ALL_aiAttack_waitDurationThenExit_8100DB2, 0, 0};

    if (attack_vars->StepInitialized == 0) {
        /* the StepInitialized byte doubles as the "timer started" marker here */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return still_waiting;
    }

    s32 time_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = time_left;
    if (time_left > 0) {
        return still_waiting;
    }

    object->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(object);
}

Next aiAttack_waitDurationThenExit_8100DB2(void) {
    ExitAttackResult result = wait_attack_duration_sub_8100DB2(G(BattleObject, R5), R1, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStepByHitElement_8100DD6 ── */
WoodStrikeCounterLeftovers begin_wood_strike_attack(BattleObject *battleObject, AIAttackVars *attackVars,
                                                    u32 actor_type_or_mask, u32 collision_address);
AttackFirstFrontPanelResult ai_attack_step_sub_8100E26(AIAttackVars *attack_vars, BattleObject *battle_object,
                                                       AttackFirstFrontPanelResult unchanged);
void update_timed_attack_step(BattleObject *object, AIAttackVars *attack_vars);
ExitAttackResult update_attack_step_ai_updateAttackStep(BattleObject *object, AIAttackVars *attackVars);

/* Byte offsets into the wood strike step handler table. */
enum { STEP_BEGIN = 0, STEP_FIRST_FRONT_PANEL = 4, STEP_ANIM_COUNTDOWN = 8, STEP_HOLD = 0xC };

/* Wood strike attack: run the handler for the attack's current step.
 * The step byte is a byte offset into the table of handlers (begin, two middle steps, update).
 * The disassembly labels this field AttackStep. */
static void run_wood_strike_step(BattleObject *object, AIAttackVars *attack_vars, u32 collision_address) {
    u32 step = attack_vars->AttackStep;

    switch (step) {
    case STEP_BEGIN:
        /* the wind-up step also receives its own table entry */
        begin_wood_strike_attack(object, attack_vars, off_8100DE8[step / sizeof(*off_8100DE8)], collision_address);
        break;
    case STEP_FIRST_FRONT_PANEL: {
        AttackFirstFrontPanelResult unchanged = {0};

        ai_attack_step_sub_8100E26(attack_vars, object, unchanged);
        break;
    }
    case STEP_ANIM_COUNTDOWN:
        update_timed_attack_step(object, attack_vars);
        break;
    case STEP_HOLD:
        update_attack_step_ai_updateAttackStep(object, attack_vars);
        break;
    default:
        break; /* past the table: out of domain */
    }
}

Next aiAttack_dispatchStepByHitElement_8100DD6(void) {
    u32 object = R5;
    u32 attack_vars = R7;
    run_wood_strike_step(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R5 = object;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── ai_beginWoodStrikeAttack ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    WOOD_STRIKE_COUNTER_TIME = 0x12, /* counter time set when the charge begins */
    WOOD_STRIKE_CHARGE_FRAMES = 0x13 /* step timer for the charge animation */
};

/* The values left over from setting the counter time, which the function hands back to its caller. */

/* Wood Strike AI: the first call arms the attack (element 4, animation 5, counter time).
 * Later calls count StepTimer down. At zero, the animation switches to 6 and AttackStep is set to 4.
 * The leftover values only change on the first call, when the counter time is set. */
WoodStrikeCounterLeftovers begin_wood_strike_attack(BattleObject *battleObject, AIAttackVars *attackVars,
                                                    u32 actor_type_or_mask, u32 collision_address) {
    WoodStrikeCounterLeftovers leftovers = {actor_type_or_mask, collision_address};

    if (attackVars->StepInitialized == 0) {
        /* First frame: arm the attack and start the counter. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = CUR_ANIM_ATTACK_START;
        CounterResult counter = set_counter_time(WOOD_STRIKE_COUNTER_TIME, battleObject, collision_address);
        attackVars->StepTimer = WOOD_STRIKE_CHARGE_FRAMES;
        leftovers.actor_type_or_mask = counter.actor_type_or_mask;
        leftovers.collision_address = counter.collision_address;
        return leftovers;
    }

    /* Later frames: tick the step timer down. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return leftovers;
    }

    /* Timer expired: switch animation and set the attack step. */
    battleObject->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
    return leftovers;
}

/* ai_beginWoodStrikeAttack: r5 = battle object, r7 = AI attack vars. */
Next ai_beginWoodStrikeAttack(void) {
    WoodStrikeCounterLeftovers leftovers = begin_wood_strike_attack(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_firstFrontPanelStep_8100E26 ── */
AttackFirstFrontPanelResult attack_first_front_panel(BattleObject *object, AIAttackVars *attackVars);

/* Stores a 16-bit step value over AttackStep (low byte) and StepInitialized (high byte). */
static void set_hit_step(AIAttackVars *attack_vars, u16 step) {
    attack_vars->AttackStep = step;
    attack_vars->StepInitialized = step >> 8;
}

/* One step of the AI attack state machine. The result carries the panel search's
 * outputs; on later steps it is the unchanged set of values passed in. */
AttackFirstFrontPanelResult ai_attack_step_sub_8100E26(AIAttackVars *attack_vars, BattleObject *battle_object,
                                                       AttackFirstFrontPanelResult unchanged) {
    if (attack_vars->StepInitialized == 0) {
        /* First step: select the front-panel element and try it. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        AttackFirstFrontPanelResult search = attack_first_front_panel(battle_object, attack_vars);
        if (search.panel_x != 0) {
            /* Attack started: arm the step timer from AttackBoost2. */
            attack_vars->StepTimer = attack_vars->AttackBoost2;
        } else {
            set_hit_step(attack_vars, AI_ATTACK_STEP_INTRO);
        }
        return search;
    }

    /* Later steps: count the step timer down. The test uses the signed result,
     * so a timer already at 0 (result -1) does not count as > 0. */
    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    if (remaining > 0) {
        return unchanged;
    }

    /* Timer expired: advance to the next step. */
    set_hit_step(attack_vars, AI_ATTACK_STEP_NEXT_STEP);
    return unchanged;
}

/* aiAttack_firstFrontPanelStep_8100E26(r5, r7) -> r5: thin adapter. */
Next aiAttack_firstFrontPanelStep_8100E26(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    AttackFirstFrontPanelResult entry = {0};
    AttackFirstFrontPanelResult res = ai_attack_step_sub_8100E26(G(AIAttackVars, R7), G(BattleObject, R5), entry);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_playAnimThenCountdownStep_8100E54 ── */
/* Timed-attack step tuning. */
enum {
    /* frames before the attack step ends */
    TIMED_ATTACK_FRAMES = 16,
    /* animation played while the timed attack runs */
    ATTACK_ANIM_FIXED = 7,
    /* AttackStep value written when the timer runs out */
    TIMEOUT_ATTACK_STEP = 0xC,
};

/* Two-phase attack step. The StepInitialized byte of the attack vars serves here
 * as the "already started" marker.
 * - First call: mark as started, set animation 7 and start a 16-frame timer.
 * - Later calls: count the timer down; once it runs out, write 0xC to the
 *   halfword at oAIAttackVars_HitElement. */
void update_timed_attack_step(BattleObject *object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = ATTACK_ANIM_FIXED;
        attack_vars->StepTimer = TIMED_ATTACK_FRAMES;
        return;
    }

    s32 time_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = time_left;
    if (time_left <= 0) {
        /* The original is one 16-bit store at AttackStep. Its high byte is
         * StepInitialized, so that byte is cleared as well. */
        attack_vars->AttackStep = TIMEOUT_ATTACK_STEP;
        attack_vars->StepInitialized = 0;
    }
}

/* aiAttack_playAnimThenCountdownStep_8100E54(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_playAnimThenCountdownStep_8100E54(void) {
    update_timed_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_updateAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Run an attack that just waits out its duration: the first call arms the step timer, later calls count it
 * down, and when it runs out the object's animation is reset and the attack state is exited. The StepInitialized
 * byte of the attack vars serves as the "timer started" marker here. The two output values are only changed by
 * object_exitAttackState, on the frame the attack ends. */
ExitAttackResult update_attack_step_ai_updateAttackStep(BattleObject *object, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    s32 timeLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = timeLeft;
    if (timeLeft > 0) {
        return ATTACK_GOES_ON;
    }

    object->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(object);
}

Next ai_updateAttackStep(void) {
    ExitAttackResult result = update_attack_step_ai_updateAttackStep(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementPhase_8100E9C ── */
AttackWindupTickResult_8100EC0 update_attack_step_sub_8100EC0(BattleObject *obj, AIAttackVars *vars,
                                                              u32 actor_type_or_mask, u32 collision_address);
void charge_tick(AIAttackVars *attackVars);
void attack_step_sub_8100F0E(BattleObject *object, AIAttackVars *attack);
ExitAttackResult wait_then_exit_attack_sub_8100F38(BattleObject *obj, AIAttackVars *attackVars, u32 incomingScratch);

/* Byte offsets into the step handler table. */
enum {
    STEP_WINDUP = 0,
    STEP_CHARGE_aiAttack_dispatchHitElementPhase_8100E9C = 4,
    STEP_SPAWN_aiAttack_dispatchHitElementPhase_8100E9C = 8,
    STEP_DURATION_aiAttack_dispatchHitElementPhase_8100E9C = 12
};

/* The step handler table's words: each handler's code address with the Thumb bit set. */
enum { WINDUP_HANDLER_ADDRESS = 0x08100EC1, DURATION_HANDLER_ADDRESS = 0x08100F39 };

/* Run the current step of this AI attack. The attack step byte at the start of
 * the attack variables selects the step. Some steps are also handed their own
 * code address and values that were live when the dispatcher was entered. */
static void run_attack_step_sub_8100E9C(BattleObject *obj, AIAttackVars *attack_vars, u32 incoming_collision_address) {
    switch (attack_vars->AttackStep) {
    case STEP_WINDUP:
        update_attack_step_sub_8100EC0(obj, attack_vars, WINDUP_HANDLER_ADDRESS, incoming_collision_address);
        break;
    case STEP_CHARGE_aiAttack_dispatchHitElementPhase_8100E9C:
        charge_tick(attack_vars);
        break;
    case STEP_SPAWN_aiAttack_dispatchHitElementPhase_8100E9C:
        attack_step_sub_8100F0E(obj, attack_vars);
        break;
    case STEP_DURATION_aiAttack_dispatchHitElementPhase_8100E9C:
        wait_then_exit_attack_sub_8100F38(obj, attack_vars, DURATION_HANDLER_ADDRESS);
        break;
    default:
        break; /* past the end of the table: never happens */
    }
}

/* aiAttack_dispatchHitElementPhase_8100E9C(r5 = battle object, r6, r7 = attack variables, r10 = toolkit);
 * the output registers are whatever the step handler leaves in them. */
Next aiAttack_dispatchHitElementPhase_8100E9C(void) {
    u32 attack_vars_address = R7;
    run_attack_step_sub_8100E9C(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R7 = attack_vars_address;
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupCountdownTick_8100EC0 ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    WINDUP_COUNTER_TIME_sub_8100EC0 = 0x12, /* counter time given to the object when the windup starts */
    WINDUP_STEP_TIMER = 0x13,               /* frames the windup timer counts down before the hit */
};

/* What the counter-time setup leaves for the caller of the windup tick. */

/* Attack-step state machine for one battle object.
 * obj: battle object, vars: its AI attack variables.
 * Stage 0 (no element yet): set the element, play anim 5, start the counter time.
 * Later stages: count the step timer down; when it runs out, switch to anim 6 and
 * set the attack step. Only the first stage changes the two returned values; later
 * stages hand back the ones passed in. */
AttackWindupTickResult_8100EC0 update_attack_step_sub_8100EC0(BattleObject *obj, AIAttackVars *vars,
                                                              u32 actor_type_or_mask, u32 collision_address) {
    AttackWindupTickResult_8100EC0 result = {actor_type_or_mask, collision_address};

    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_ATTACK_START;
        CounterResult counter = set_counter_time(WINDUP_COUNTER_TIME_sub_8100EC0, obj, collision_address);
        vars->StepTimer = WINDUP_STEP_TIMER;
        result.actor_type_or_mask = counter.actor_type_or_mask;
        result.collision_address = counter.collision_address;
        return result;
    }

    /* 16-bit timer, decremented as a signed 32-bit value (the original tests for > 0). */
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer > 0) {
        return result;
    }
    obj->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;
    /* the original stores 16 bits here: AttackStep, then the byte after it (StepInitialized) */
    vars->AttackStep = AI_ATTACK_STEP_START;
    vars->StepInitialized = AI_ATTACK_STEP_START >> 8;
    return result;
}

Next aiAttack_windupCountdownTick_8100EC0(void) {
    AttackWindupTickResult_8100EC0 result =
        update_attack_step_sub_8100EC0(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeTick ── */
/* Charge-up step of an AI attack.
 * The first tick marks the charge as started (StepInitialized = 4) and loads the step timer
 * from AttackBoost2. Later ticks count the timer down, and once it runs out they write 8
 * to AttackStep. */
void charge_tick(AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackBoost2;
        return;
    }

    s32 timeLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = timeLeft;
    if (timeLeft <= 0) {
        /* The original stores a halfword at AttackStep, which spans AttackStep (low byte)
         * and StepInitialized (high byte). Write both bytes in the same order. */
        attackVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
        attackVars->StepInitialized = AI_ATTACK_STEP_NEXT_STEP >> 8;
    }
}

/* ai_attackChargeTick(r7 = AI attack vars) */
Next ai_attackChargeTick(void) {
    charge_tick(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_call810112CThenWaitStep_8100F0E ── */
void spawn_element_on_random_panel(u32 damage, BattleObject *object, AIAttackVars *attack);

/* Attack step: on the first tick, spawn an element panel attack and hold the charge pose. Then wait for the step
 * timer and start the next step. */
void attack_step_sub_8100F0E(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        spawn_element_on_random_panel(attack->DamageAndExtraDamage, object, attack);
        object->CurAnim = CUR_ANIM_CHARGE_HOLD;
        attack->StepTimer = AI_ATTACK_STEP_TIMER_VELOCITY_STEP;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }
}

/* aiAttack_call810112CThenWaitStep_8100F0E(r5 = battle object, r7 = attack vars) */
Next aiAttack_call810112CThenWaitStep_8100F0E(void) {
    attack_step_sub_8100F0E(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_runDurationTimerThenExit_8100F38 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* A keep mask with every bit set: the caller's value stays as it was. */
#define KEEP_ALL_BITS 0xFFFFFFFF

/* Wait out the attack's duration, then reset the animation and leave the attack state.
 * StepInitialized doubles as the "timer already started" marker here (0 = first call).
 * While still waiting, the result leaves the caller's values as they were
 * (incomingScratch is handed back, and nothing is masked off). */
ExitAttackResult wait_then_exit_attack_sub_8100F38(BattleObject *obj, AIAttackVars *attackVars, u32 incomingScratch) {
    ExitAttackResult unchanged = {incomingScratch, 0, KEEP_ALL_BITS, 0, 0};

    if (attackVars->StepInitialized == 0) {
        /* First call: mark as started and arm the timer. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackDuration;
        return unchanged;
    }

    s32 timeLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = timeLeft;
    if (timeLeft > 0) {
        return unchanged;
    }

    obj->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(obj);
}

/* aiAttack_runDurationTimerThenExit_8100F38: the battle object and attack vars arrive as guest addresses. */
Next aiAttack_runDurationTimerThenExit_8100F38(void) {
    ExitAttackResult result = wait_then_exit_attack_sub_8100F38(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickRandomPanelTarget_8100F5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
s32 scan_panels_filtered(u32 ignore_row, u32 param_a, u32 param_b, u8 *panel_list);
/* generated wrapper: object_getPanelsIgnoreColumnFiltered calls its typed function scan_panels_filtered directly (C values, no guest registers) */
static inline u32 call_object_getPanelsIgnoreColumnFiltered_sub_8100F5C(u32 ignore_row, u32 param_a, u32 param_b,
                                                                        u8 *panel_list) {
    return scan_panels_filtered(ignore_row, param_a, param_b, panel_list);
}

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_sub_8100F5C(void) {
    return step_positive_rng().value;
}

/* Panel chosen by aiAttack_pickRandomPanelTarget_8100F5C. */
typedef struct {
    u32 panel_x;
    u32 panel_y;
} PanelPick_sub_8100F5C;

/* A candidate list entry is packed as (column | row << 4). */
enum { PANEL_ENTRY_COLUMN_MASK_sub_8100F5C = 7, PANEL_ENTRY_ROW_SHIFT_sub_8100F5C = 4 };

/* Picks a random panel among those passing the panel filters. The panel query
 * fills the candidate list (at guest address list_address, viewed by
 * candidates) and returns its length. With no candidates, the object's own
 * panel is returned. */
static PanelPick_sub_8100F5C pick_random_panel_sub_8100F5C(const BattleObject *obj, u32 required_flags,
                                                           u32 forbidden_flags, u8 *list_address,
                                                           const u8 *candidates) {
    PanelPick_sub_8100F5C pick;
    u32 count = call_object_getPanelsIgnoreColumnFiltered_sub_8100F5C(obj->PanelY, required_flags, forbidden_flags,
                                                                      list_address);

    if (count == 0) {
        pick.panel_x = obj->PanelX;
        pick.panel_y = obj->PanelY;
        return pick;
    }

    /* Signed Div: the remainder is the random index into the list. */
    u32 random = call_GetPositiveSignedRNG_sub_8100F5C();
    u32 index = (s32)random % (s32)count;
    u32 entry = candidates[index];

    pick.panel_x = entry & PANEL_ENTRY_COLUMN_MASK_sub_8100F5C;
    pick.panel_y = entry >> PANEL_ENTRY_ROW_SHIFT_sub_8100F5C;
    return pick;
}

/* aiAttack_pickRandomPanelTarget_8100F5C: r5 = battle object, r2/r3 passed through to the panel query.
 * Returns r0 and r1. r5 and r7 are left as on entry (the original pops r7). */
Next aiAttack_pickRandomPanelTarget_8100F5C(void) {
    /* Entry value of r7; the callee wrapper overwrites r7 with the buffer address. */
    u32 saved_r7 = R7;
    /* register form: the callee fills a 0x18-byte stack buffer whose guest address is passed on */
    SP -= 0x18;
    PanelPick_sub_8100F5C pick = pick_random_panel_sub_8100F5C(G(BattleObject, R5), R2, R3, G(u8, SP), G(u8, SP));
    SP += 0x18;
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickPanelNearTarget_8100F8A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_8100F8A(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

PositiveRngResult step_positive_rng(void);

RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_8100F8A(u32 gridX, u32 gridY, u32 reserver, u32 *checked_index) {
    *checked_index = release_panel_reservation(gridX, gridY, reserver).checkedIndex;
}

enum {
    MAX_CANDIDATES = 2, /* the panels above and below the centre one */
    PACKED_X_MASK = 7,  /* column bits of a packed candidate */
    PACKED_Y_SHIFT = 4  /* row position in a packed candidate */
};

/* The chosen panel (0 as column if none is valid). */
typedef struct {
    u32 x;
    u32 y;
} PanelPick_sub_8100F8A;

/* Packs a candidate panel into one byte: column in the low nibble, row in the high nibble.
 * Only the low 8 bits are kept. */
static u8 pack_candidate(u32 x, u32 y) {
    return x | (y << PACKED_Y_SHIFT);
}

/* Chooses a panel next to the target: the target's panel, with the column shifted against
 * the actor's front direction. If that centre panel passes the check it is used directly;
 * otherwise the valid panels above and below are collected and one is picked at random.
 * The actor's panel reserve is then cleared.
 * checked_index is set from the last remove_panel_reserve call. */
static PanelPick_sub_8100F8A pick_panel_sub_8100F8A(BattleObject *target, BattleObject *actor, u32 reserver,
                                                    u32 wanted_set, u32 wanted_clear, u32 *checked_index) {
    PanelPick_sub_8100F8A pick;
    u8 candidates[MAX_CANDIDATES];
    u32 count = 0;
    u32 x = target->PanelX;
    u32 y = target->PanelY;

    x -= call_object_getFrontDirection_sub_8100F8A(actor);

    if (check_panel_flags(x, y, wanted_set, wanted_clear).result != 0) {
        pick.x = x;
        pick.y = y;
    } else {
        if (check_panel_flags(x, y - 1, wanted_set, wanted_clear).result != 0) {
            candidates[count++] = pack_candidate(x, y - 1);
        }

        if (check_panel_flags(x, y + 1, wanted_set, wanted_clear).result != 0) {
            candidates[count++] = pack_candidate(x, y + 1);
        }

        if (count == 0) {
            pick.x = 0;
            pick.y = y + 1; /* the row is left at the last one checked */
        } else {
            u8 packed = candidates[step_positive_rng().value % count];
            pick.x = packed & PACKED_X_MASK;
            pick.y = packed >> PACKED_Y_SHIFT;
        }
    }

    /* Clear the reserve the actor holds on its own panel. */
    call_object_removePanelReserve_sub_8100F8A(actor->PanelX, actor->PanelY, reserver, checked_index);
    return pick;
}

Next aiAttack_pickPanelNearTarget_8100F8A(void) {
    PanelPick_sub_8100F8A pick = pick_panel_sub_8100F8A(G(BattleObject, R0), G(BattleObject, R5), R5, R2, R3, &R3);
    R0 = pick.x;
    R1 = pick.y;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickReservedColumnPanel_810102A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_sub_810102A(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);
PositiveRngResult step_positive_rng(void);

RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_810102A(u32 gridX, u32 gridY, u32 reserver, u32 *checked_index) {
    *checked_index = release_panel_reservation(gridX, gridY, reserver).checkedIndex;
}

/* aiAttack_pickReservedColumnPanel_810102A: reserve the object's panel, pick a panel from its column scan
 * (or fall back to its own panel), then release the reservation. */

enum {
    HOME_SIDE_SCAN_COLUMN = 1,     /* column scanned when the object's alliance is 0 */
    OPPOSING_SIDE_SCAN_COLUMN = 6, /* column scanned for the opposing side */
    PANEL_LIST_SIZE = 8,           /* room for the column scan's panel IDs */
    PANEL_ID_X_MASK = 7,           /* panel ID: column in the low bits */
    PANEL_ID_Y_SHIFT = 4           /* panel ID: row in the high nibble */
};

typedef struct {
    u32 panel_x;
    u32 panel_y;
} PanelPick_sub_810102A;

/* Column the object scans, by side. */
static u32 reservation_column(BattleObject *obj) {
    return obj->Alliance != 0 ? OPPOSING_SIDE_SCAN_COLUMN : HOME_SIDE_SCAN_COLUMN;
}

/* checked_index is set from the last remove_panel_reserve call. */
static PanelPick_sub_810102A reserve_pick_release(BattleObject *obj, u32 wanted_set, u32 wanted_clear,
                                                  u32 *checked_index) {
    PanelPick_sub_810102A pick;
    u8 panel_ids[PANEL_LIST_SIZE];
    u32 candidates;

    call_object_reservePanel_sub_810102A(obj->PanelX, obj->PanelY, (ObjectHeader *)obj);

    candidates = scan_panel_column(reservation_column(obj), panel_ids, wanted_set, wanted_clear).count;

    if (candidates != 0) {
        /* Choose a random list entry (signed remainder of the roll). */
        s32 roll = step_positive_rng().value;
        u32 index = roll % (s32)candidates;
        u32 panel_id = panel_ids[index];

        pick.panel_x = panel_id & PANEL_ID_X_MASK;
        pick.panel_y = panel_id >> PANEL_ID_Y_SHIFT;
    } else {
        /* No candidates: keep our panel X only if it is in the scanned column. */
        u32 column = reservation_column(obj);
        u32 own_x = obj->PanelX;

        pick.panel_x = (own_x == column) ? own_x : 0;
        pick.panel_y = obj->PanelY;
    }

    call_object_removePanelReserve_sub_810102A(obj->PanelX, obj->PanelY, (uintptr_t)obj, checked_index);

    return pick;
}

/* aiAttack_pickReservedColumnPanel_810102A(r2 = wanted flags, r3 = unwanted flags, r5 = object) -> r0, r1. */
Next aiAttack_pickReservedColumnPanel_810102A(void) {
    PanelPick_sub_810102A pick = reserve_pick_release(G(BattleObject, R5), R2, R3, &R3);
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    RETURN_TO_CALLER();
}

/* ── ai_attackTargetPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 leftover_a, leftover_b, leftover_c, leftover_d,
        leftover_e; /* values the spawn routine leaves behind; unused here */
} call_battle_spawnObject8dAtPanelWithDamage_result;
SpawnObject8dResult spawn_object_8d(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *owner, u32 damage);
/* generated wrapper: battle_spawnObject8dAtPanelWithDamage calls its typed function spawn_object_8d directly (C values, no guest registers) */
static inline void call_battle_spawnObject8dAtPanelWithDamage(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                              u32 spawnParams, BattleObject *owner, u32 damage) {
    spawn_object_8d(panelX, panelY, element, spawnZ, spawnParams, owner, damage);
}

/* Spawn the attack's damaging object (type 8d) on the AI's target panel.
 * The spawn argument is passed through untouched; owner is the attacking object.
 * The spawn routine's leftover values are not used. */
void attack_target_panel(u32 spawn_arg, BattleObject *owner, AIAttackVars *attack_vars) {
    u32 panel_x = attack_vars->TargetPanelX;
    u32 panel_y = attack_vars->TargetPanelY;
    u32 init_flag = attack_vars->HitElementFlags;
    /* 32-bit read covering Damage (low half) and ExtraDamage (high half) */
    u32 damage = attack_vars->Damage | (attack_vars->ExtraDamage << 16);

    call_battle_spawnObject8dAtPanelWithDamage(panel_x, panel_y, init_flag, spawn_arg, 0, owner, damage);
}

/* ai_attackTargetPanel(spawn argument, attacking object, AI attack vars) */
Next ai_attackTargetPanel(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    attack_target_panel(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackTwoPanelsAheadOfTarget ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelBreakEffectRegs spawn_panel_break_effect(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                              BattleObject *parent, u32 damage);

/* ai_attackTwoPanelsAheadOfTarget: for each of the three rows around the
 * target's front panel, break the panel if it is valid and spawn the break
 * effect with the attack's element, variant and damage. */

/* Rows checked: the row above the target, the target's row and the one below. */
#define PANEL_ROWS_CHECKED 3

/* Flags passed to the panel-break effect spawner. */
#define PANEL_BREAK_SPAWN_FLAGS (0x1E << 8)

static PanelBreakEffectRegs spawn_panel_break_with_damage(u32 panelX, u32 panelY, u32 element, u32 variantAndFlags,
                                                          BattleObject *parent, u32 damage) {
    PanelBreakEffectRegs spawn;

    spawn = spawn_panel_break_effect(panelX, panelY, element, PANEL_BREAK_SPAWN_FLAGS, variantAndFlags, parent, damage);
    return spawn;
}

/* panelRow: the last row checked, or what the last effect spawn hands back;
 * panel_y_or_header_flags, element_or_alliance: values left by the effect spawner, unchanged
 * from entry if nothing was spawned */

TwoPanelsAheadResult ai_attackTwoPanelsAhead(BattleObject *attacker, AIAttackVars *attackVars, u32 panelYOrHeaderFlags,
                                             u32 elementOrAlliance) {
    TwoPanelsAheadResult result = {0, panelYOrHeaderFlags, elementOrAlliance};
    u32 rowOffset;

    for (rowOffset = 0; rowOffset < PANEL_ROWS_CHECKED; rowOffset++) {
        u32 frontDirection = front_direction_of(attacker).facing_multiplier;
        u32 panelCol = frontDirection + attackVars->TargetPanelX;
        u32 panelRow = attackVars->TargetPanelY - 1 + rowOffset;

        result.panelRow = panelRow;
        if (panel_on_grid(panelCol, panelRow).valid == 0) {
            continue;
        }

        {
            u32 element = attackVars->HitElementFlags;
            u32 variant = attackVars->AttackVariant;
            /* 32-bit damage: Damage is the low halfword, ExtraDamage the high one */
            u32 damage = attackVars->Damage | (attackVars->ExtraDamage << 16);
            PanelBreakEffectRegs spawn = spawn_panel_break_with_damage(
                panelCol, panelRow, element, variant | PANEL_BREAK_SPAWN_FLAGS, attacker, damage);
            result.panelRow = spawn.panel_x_or_flag;
            result.panel_y_or_header_flags = spawn.panel_y_or_header_flags;
            result.element_or_alliance = spawn.element_or_alliance;
            attacker = spawn.parent;
        }
    }

    return result;
}

Next ai_attackTwoPanelsAheadOfTarget(void) {
    TwoPanelsAheadResult result = ai_attackTwoPanelsAhead(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    R2 = result.panel_y_or_header_flags;
    RETURN_TO_CALLER();
}

/* ── ai_attackFirstFrontPanel ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX);
u32 spawn_object_with_copied_props(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                   BattleObject *parent, u32 damage, u32 extra_vars);

/* Column where the panel search starts, by the object's alliance. */
enum { SEARCH_START_COLUMN_ALLIANCE_0 = 1, SEARCH_START_COLUMN_OTHER_ALLIANCE = 6 };

/* Find the first panel, walking in the object's facing direction, that matches
 * the alliance's panel filter. If one is found, spawn the attack object there
 * using the attack variables.
 * Returns, in order: the column found (0 if none); the panel row, or the spawn
 * result after a spawn; the forbidden panel flags, or the hit element flags
 * after a spawn; the object; the attack variables. */
AttackFirstFrontPanelResult attack_first_front_panel(BattleObject *object, AIAttackVars *attackVars) {
    u32 alliance = object->Alliance;
    u32 startColumn = (alliance != 0) ? SEARCH_START_COLUMN_OTHER_ALLIANCE : SEARCH_START_COLUMN_ALLIANCE_0;
    u32 columnStep = front_direction_of(object).facing_multiplier;

    /* Each alliance has a pair of required and forbidden panel flags. */
    const Rec_byte_810111C *filter = &byte_810111C[alliance];
    PanelSearch_object_getFirstPanelInDirectionFiltered search =
        find_first_panel_in_direction(startColumn, object->PanelY, filter->unk_00, filter->unk_04, columnStep);

    if (search.panelX != 0) {
        /* A panel was found: spawn the attack object on it. */
        u32 element = attackVars->HitElementFlags;
        u32 attackBoost2 = attackVars->AttackBoost2;
        u32 damage = attackVars->DamageAndExtraDamage;
        BattleObject *targetObject = attackVars->TargetObjectPtr;

        spawn_object_with_copied_props(search.panelX, search.panelY, element, search.forbiddenFlags, attackBoost2,
                                       object, damage, (uintptr_t)targetObject);
    }
    return (AttackFirstFrontPanelResult){search.panelX};
}

/* ai_attackFirstFrontPanel(r5 = object, r7 = attack vars) -> r0 r6 are saved and restored (the original pushes
 * and pops them). */
Next ai_attackFirstFrontPanel(void) {
    u32 savedR4 = R4, savedR6 = R6;
    AttackFirstFrontPanelResult res = attack_first_front_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    /* Write the results, then restore the preserved registers. */
    R0 = res.panel_x, R4 = savedR4, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── sub_810112C ── */
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
u32 spawn_element_panel(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                        u32 damage);

enum { SPAWN_ELEMENT_EXCLUDED_ROW = 2, SPAWN_ELEMENT_ID = 0x20 };

/* Spawn an element panel attack on a random free panel of the object's back column, outside the middle row. The
 * object's own panel is reserved for the time of the scan, so that it is not picked. */
void spawn_element_on_random_panel(u32 damage, BattleObject *object, AIAttackVars *attack) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    const PanelParamPair *flags = back_column_spawn_filter;

    reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);
    u32 back_column = object->Alliance == 0 ? 1 : PANEL_PICK_COLUMNS;
    u32 count = scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(back_column, SPAWN_ELEMENT_EXCLUDED_ROW,
                                                                            flags->param, flags->args, panels);
    if (count != 0) {
        PickedPanelWithValue pick = pick_listed_panel(panels, count);
        spawn_element_panel(pick.column, pick.row, SPAWN_ELEMENT_ID, pick.last_value, attack->AttackVariant, object,
                            damage);
    }
    release_panel_reservation(object->PanelX, object->PanelY, (uintptr_t)object);
}

/* sub_810112C(r0 = damage, r5 = battle object, r7 = attack vars) */
Next sub_810112C(void) {
    spawn_element_on_random_panel(R0, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_checkFrontTargetPanel_8101190 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* The panel one step ahead of an object. x is 0 if that panel fails the check. */

/* Find the panel directly in front of the object and test it against the
 * panel parameter masks stored at dword_81011FC / dword_8101200.
 * objectAddress is the same object, for the game calls. */
FrontPanel find_front_panel(BattleObject *object, BattleObject *objectAddress) {
    FrontPanel panel;
    u32 direction = front_direction_of(objectAddress).facing_multiplier;

    panel.x = direction + object->PanelX;
    panel.y = object->PanelY;

    u32 requiredFlags = dword_81011FC;  /* ROM constant, required panel flags */
    u32 forbiddenFlags = dword_8101200; /* ROM constant, forbidden panel flags */

    if (check_panel_flags(panel.x, panel.y, requiredFlags, forbiddenFlags).result == 0) {
        panel.x = 0;
    }

    return panel;
}

/* aiAttack_checkFrontTargetPanel_8101190(object) -> front panel X (0 if rejected), panel Y. */
Next aiAttack_checkFrontTargetPanel_8101190(void) {
    FrontPanel panel = find_front_panel(G(BattleObject, R5), G(BattleObject, R5));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── aiAttack_getNextTrackingPanel_81011B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_81011B2(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* Rows on which the target object's row is tracked. */
enum { FIRST_TRACKED_ROW = 1, LAST_TRACKED_ROW = 3 };

/* Panel the attack aims at: the target panel column moved one step forward, and the target
 * panel row nudged one step toward the target object's row when that object stands on a
 * tracked row. The column is zeroed when the panel check fails; the row is returned as
 * computed either way. */
PanelCell find_target_panel_sub_81011B2(BattleObject *object, AIAttackVars *attackVars) {
    u32 frontDirection = call_object_getFrontDirection_sub_81011B2(object);
    u32 column = frontDirection + attackVars->TargetPanelX;
    u32 row = attackVars->TargetPanelY;

    /* Nudge the row toward the target object's row, but only for tracked rows. */
    BattleObject *targetObject = attackVars->TargetObjectPtr;
    u32 targetRow = targetObject->PanelY;
    if (targetRow >= FIRST_TRACKED_ROW && targetRow <= LAST_TRACKED_ROW) {
        if (targetRow > row) {
            row = row + 1;
        } else if (targetRow < row) {
            row = row - 1;
        }
    }

    /* Panel check parameters come from a constant table in ROM. */
    u32 wantedSet = dword_81011FC;
    u32 wantedClear = dword_8101200;
    if (check_panel_flags(column, row, wantedSet, wantedClear).result == 0) {
        column = 0;
    }

    {
        PanelCell cell;
        cell.column = column;
        cell.row = row;
        return cell;
    }
}

/* aiAttack_getNextTrackingPanel_81011B2(r5 = object, r7 = attack vars) -> r0 = column (0 if the check failed), r1 = row */
Next aiAttack_getNextTrackingPanel_81011B2(void) {
    PanelCell panel = find_target_panel_sub_81011B2(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = panel.column;
    R1 = panel.row;
    RETURN_TO_CALLER();
}

/* ── battleSpawnAIMoveAttackObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct PanelElementSpawnRegs spawn_panel_element_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3,
                                                        u32 spawnArg4, BattleObject *parent, u32 damage);
/* generated wrapper: spawnObjectWithPanelElement calls its typed function spawn_panel_element_object directly (C values, no guest registers) */
static inline void call_spawnObjectWithPanelElement(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                                    BattleObject *parent, u32 damage) {
    spawn_panel_element_object(panelX, panelY, element, spawnArg3, spawnArg4, parent, damage);
}

/* Spawn the attack object for an AI move attack at the chosen panel coordinates,
 * taking its settings from the attacker's AI attack variables. `owner` is the
 * spawning object. */
void spawn_ai_move_attack_object(u32 target_x, u32 target_y, BattleObject *owner, AIAttackVars *attack_vars) {
    u32 init_flag = attack_vars->HitElementFlags;
    u32 difficulty_tier = attack_vars->AttackVariant;
    u32 timer_bits = attack_vars->TimerOrCycles << 8;
    /* Damage is read as one 32-bit value: the low half-word is Damage,
     * the high half-word is ExtraDamage. */
    u32 damage = attack_vars->Damage | (attack_vars->ExtraDamage << 16);

    /* Object parameters: difficulty tier in byte 0, timer/cycle count in byte 1. */
    u32 params = difficulty_tier | timer_bits;

    call_spawnObjectWithPanelElement(target_x, target_y, init_flag, timer_bits, params, owner, damage);
}

/* battleSpawnAIMoveAttackObject(target panel x, target panel y, owner object, AI attack vars)
 * The spawner's leftover results stay in place; the saved registers are restored. */
Next battleSpawnAIMoveAttackObject(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    spawn_ai_move_attack_object(R0, R1, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectAtObjectPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_EFFECT_VARIANT = 3,        /* low byte of the effect's spawn parameters */
    PANEL_EFFECT_HEIGHT = 0x20 << 16 /* 32 pixels above the panel, 16.16 fixed point */
};

/* battle_spawnEffectAtObjectPanel (0x08101218): spawn an effect object on the
 * panel the given battle object stands on. The spawn parameters are the object's
 * flip state shifted up one byte, plus the effect variant. */
void spawn_effect_at_object_panel_battle_spawnEffectAtObjectPanel(BattleObject *object) {
    u32 flip = read_object_flip(object).flipped;
    u32 effect_params = (flip << 8) + PANEL_EFFECT_VARIANT;

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(panel_x, panel_y);

    spawn_effect_object_0(pos.x, pos.y, PANEL_EFFECT_HEIGHT, effect_params);
}

/* The caller's r4 and r5 are kept across the spawn call. */
Next battle_spawnEffectAtObjectPanel(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    spawn_effect_at_object_panel_battle_spawnEffectAtObjectPanel(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}
