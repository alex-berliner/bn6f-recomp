/*
 * battle/enemies/gregar_beast_ai.c
 * The AI of the navi GBeast: choice of attack, its values, and the first attacks.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchScriptStep ── */
void set_ai_script_for_difficulty(BattleObject *battle_object, AIState *ai_state, u32 incoming_difficulty);
void ai_take_turn(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
u32 sub_81069B4_typed(u32 a5, u32 a6, u32 a7);

/* The part of the AI data that holds the AI state; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x80];
    AIState State;
} AIDataScriptState;

/* Script ids are byte offsets into the handler table. */
enum {
    SCRIPT_LOAD_BY_DIFFICULTY = 0,
    SCRIPT_CHOOSE_BY_TURN_COUNTERS = 4,
    SCRIPT_CHOOSE_BY_TURN_AND_ATTACK_COUNTERS = 8
};

/* Run the script handler selected by the battle object's current AI script id. */
static void dispatch_script_step(BattleObject *battle_object, u32 incoming_difficulty) {
    AIData *ai_data = battle_object->AIDataPtr;
    AIState *ai_state = &((AIDataScriptState *)ai_data)->State;
    AIAttackVars *attack_vars = (AIAttackVars *)ai_data->AttackVars;

    switch (ai_state->ScriptId) {
    case SCRIPT_LOAD_BY_DIFFICULTY:
        set_ai_script_for_difficulty(battle_object, ai_state, incoming_difficulty);
        break;
    case SCRIPT_CHOOSE_BY_TURN_COUNTERS:
        ai_take_turn(battle_object, ai_state, attack_vars);
        break;
    case SCRIPT_CHOOSE_BY_TURN_AND_ATTACK_COUNTERS:
        sub_81069B4_typed((uintptr_t)battle_object, (uintptr_t)ai_state, (uintptr_t)attack_vars);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* ai_dispatchScriptStep (0x08106924): r5 = battle object */
Next ai_dispatchScriptStep(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 return_addr = LR;
    dispatch_script_step(G(BattleObject, R5), R2);
    R6 = saved_r6;
    R7 = saved_r7;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_loadScriptIdByDifficulty_810694C ── */

AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);

/* Pick the AI script that matches this enemy's difficulty tier and store it in its AI state. */
void set_ai_script_for_difficulty(BattleObject *battle_object, AIState *ai_state, u32 incoming_difficulty) {
    AiTierResult lookup = get_ai_difficulty_tier(battle_object, incoming_difficulty);
    /* Per-tier script id byte table. */
    u32 script_id = off_8106960[lookup.tier];

    ai_state->ScriptId = script_id;
}

Next ai_loadScriptIdByDifficulty_810694C(void) {
    set_ai_script_for_difficulty(G(BattleObject, R5), G(AIState, R6), R2);
    RETURN_TO_CALLER();
}

/* ── ai_chooseAttackByTurnCounters_8106964 ── */
u32 check_opponent_player_flag_set(BattleObject *battleObject);
PositiveRngResult step_positive_rng(void);

void ai_init_attack(BattleObject *object, AIAttackVars *attack_vars);
/* generated wrapper: ai_initAttack calls its typed function ai_init_attack directly (C values, no guest registers) */
static inline void call_ai_initAttack(BattleObject *object, AIAttackVars *attack_vars) {
    ai_init_attack(object, attack_vars);
}

void init_ai_attack_vars_and_start(BattleObject *battleObject, AIAttackVars *aiVars);
/* generated wrapper: aiAttack_initVarsAndStartAttack_8106C0E calls its typed function init_ai_attack_vars_and_start directly (C values, no guest registers) */
static inline void call_aiAttack_initVarsAndStartAttack_8106C0E(BattleObject *battleObject, AIAttackVars *aiVars) {
    init_ai_attack_vars_and_start(battleObject, aiVars);
}

void init_panel_target_attack(BattleObject *attackerObj, AIAttackVars *aiVars);
/* generated wrapper: aiAttack_initPanelTargetAttack_8106C34 calls its typed function init_panel_target_attack directly (C values, no guest registers) */
static inline void call_aiAttack_initPanelTargetAttack_8106C34(BattleObject *attackerObj, AIAttackVars *aiVars) {
    init_panel_target_attack(attackerObj, aiVars);
}

void setup_random_panel_attack(BattleObject *attacker, AIAttackVars *attackVars);
/* generated wrapper: aiAttack_setupRandomPanelAttack_8106BB8 calls its typed function setup_random_panel_attack directly (C values, no guest registers) */
static inline void call_aiAttack_setupRandomPanelAttack_8106BB8(BattleObject *attacker, AIAttackVars *attackVars) {
    setup_random_panel_attack(attacker, attackVars);
}

enum {
    RANDOM_PANEL_TURNS = 5,        /* turns spent on random panel attacks before the counter restarts */
    ATTACKS_BEFORE_FULL_SETUP = 3, /* rolled attacks made before the full attack setup */
    RNG_ATTACK_ROLL_MASK = 0xF,    /* the roll uses the low 4 bits of the RNG value */
    PANEL_TARGET_ROLL_LIMIT = 8    /* rolls below this pick the panel-target attack */
};

/* Opponent AI turn: pick the next action. Advances the turn and attack counters
 * stored in the AI state, and starts the action chosen for this turn. */
void ai_take_turn(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    /* Opponent flag set: play the panel-target attack. */
    if (check_opponent_player_flag_set(object) != 0) {
        call_aiAttack_initPanelTargetAttack_8106C34(object, attack_vars);
        return;
    }

    /* Turn counter below the limit: count the turn and set up a random panel attack. */
    if (ai_state->TurnCounter < RANDOM_PANEL_TURNS) {
        ai_state->TurnCounter++;
        call_aiAttack_setupRandomPanelAttack_8106BB8(object, attack_vars);
        return;
    }

    /* Turn counter reached the limit: restart it and advance the attack counter. */
    ai_state->TurnCounter = 0;
    if (ai_state->AttackCounter >= ATTACKS_BEFORE_FULL_SETUP) {
        /* Enough attacks made: reset the counter and run the full attack setup. */
        ai_state->AttackCounter = 0;
        call_aiAttack_initVarsAndStartAttack_8106C0E(object, attack_vars);
        return;
    }
    ai_state->AttackCounter++;

    /* Roll for either a panel-target attack or a regular attack. */
    u32 roll = step_positive_rng().value & RNG_ATTACK_ROLL_MASK;
    if (roll < PANEL_TARGET_ROLL_LIMIT) {
        call_aiAttack_initPanelTargetAttack_8106C34(object, attack_vars);
        return;
    }
    call_ai_initAttack(object, attack_vars);
}

/* ai_chooseAttackByTurnCounters_8106964: AI turn entry point. The values the original saves on entry
 * and restores on return come back unchanged. */
Next ai_chooseAttackByTurnCounters_8106964(void) {
    u32 entry_r4 = R4;
    AIState *entry_r6 = G(AIState, R6);
    u32 entry_lr = LR;
    ai_take_turn(G(BattleObject, R5), entry_r6, G(AIAttackVars, R7));
    R4 = entry_r4;
    R6 = (u32)(uintptr_t)entry_r6;
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_chooseByTurnAndAttackCounters_81069B4 ── */
/*
 * aiAttack_chooseByTurnAndAttackCounters_81069B4: Proposed name: ai_scriptTurnCycleToggleStep_81069B4. Advances the enemy AI turn counter and,
 * after five turns, counts attacks, flips a step flag, and rolls a random number to choose between attack and
 * fallback actions.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (081069B4-08106A22 THUMB, bn6f asm31.s:181434). Contract: inputs r5 r6 r7 r10 lr; outputs nz c v r0 r1 r2 r3
 * r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_81069B4_typed) */
static Next L_aiAttack_chooseByTurnAndAttackCounters_81069B4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r6 = R6, lr = LR;
L_081069B4:;
    /* 081069B4: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 081069B6: bl battle_checkOpponentPlayerFlagSet_8106A60 */
    {
        SYNC_SNAP(R4, R6) LR = (u32)0x81069BA | 1u;
        CALL_LEAF(battle_checkOpponentPlayerFlagSet_8106A60, 0x81069BA);
        SYNC_CHECK(0x81069BA, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x81069BA);
    }
    /* 081069BA: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_081069E8;
    }
    /* 081069BC: bne loc_81069E8 */
    /* 081069BE: ldrb r0, [r6,#oAIState_TurnCounter] */
    r0 = LD8(r6 + oAIState_TurnCounter);
    /* 081069C0: cmp r0, #5 */
    if ((s32)r0 >= (s32)5) {
        goto L_081069CC;
    }
    /* 081069C2: bge loc_81069CC */
    /* 081069C4: ldrb r1, [r6,#oAIState_TurnCounter] */
    r1 = LD8(r6 + oAIState_TurnCounter);
    /* 081069C6: add r1, #1 */
    r1 = r1 + 1;
    /* 081069C8: strb r1, [r6,#oAIState_TurnCounter] */
    ST8(r6 + oAIState_TurnCounter, r1);
    /* 081069CA: b loc_8106A10 */
    goto L_08106A10;
L_081069CC:;
    /* 081069CC: mov r0, #0 */
    r0 = 0;
    /* 081069CE: strb r0, [r6,#oAIState_TurnCounter] */
    ST8(r6 + oAIState_TurnCounter, r0);
    /* 081069D0: ldrb r0, [r6,#oAIState_AttackCounter] */
    r0 = LD8(r6 + oAIState_AttackCounter);
    /* 081069D2: cmp r0, #3 */
    if ((s32)r0 >= (s32)3) {
        goto L_081069EE;
    }
    /* 081069D4: bge loc_81069EE */
    /* 081069D6: ldrb r1, [r6,#oAIState_AttackCounter] */
    r1 = LD8(r6 + oAIState_AttackCounter);
    /* 081069D8: add r1, #1 */
    r1 = r1 + 1;
    /* 081069DA: strb r1, [r6,#oAIState_AttackCounter] */
    ST8(r6 + oAIState_AttackCounter, r1);
    /* 081069DC: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4, R6) LR = (u32)0x81069E0 | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x81069E0);
        SYNC_CHECK(0x81069E0, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x81069E0);
    }
    /* 081069E0: mov r1, #0xf */
    r1 = 0xF;
    /* 081069E2: and r0, r1 */
    r0 = r0 & r1;
    /* 081069E4: cmp r0, #0xf */
    if ((s32)r0 >= (s32)0xF) {
        goto L_08106A04;
    }
    /* 081069E6: bge loc_8106A04 */
L_081069E8:;
    /* 081069E8: bl aiAttack_initPanelTargetAttack_8106C34 */
    {
        SYNC_SNAP(R4, R6) LR = (u32)0x81069EC | 1u;
        CALL_LEAF(aiAttack_initPanelTargetAttack_8106C34, 0x81069EC);
        SYNC_CHECK(0x81069EC, R4, R6);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x81069EC);
    }
    /* 081069EC: b locret_8106A14 */
    goto L_08106A14;
L_081069EE:;
    /* 081069EE: mov r0, #0 */
    r0 = 0;
    /* 081069F0: strb r0, [r6,#oAIState_AttackCounter] */
    ST8(r6 + oAIState_AttackCounter, r0);
    /* 081069F2: ldrb r0, [r6,#oAIState_StepCounter] */
    r0 = LD8(r6 + oAIState_StepCounter);
    /* 081069F4: mov r1, #1 */
    r1 = 1;
    /* 081069F6: eor r1, r0 */
    r1 = r1 ^ r0;
    /* 081069F8: strb r1, [r6,#oAIState_StepCounter] */
    ST8(r6 + oAIState_StepCounter, r1);
    /* 081069FA: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08106A0A;
    }
    /* 081069FC: beq loc_8106A0A */
    /* 081069FE: bl aiAttack_initTimedPanelTargetAttack_8106CAC */
    {
        SYNC_SNAP(R4, R6) LR = (u32)0x8106A02 | 1u;
        CALL_LEAF(aiAttack_initTimedPanelTargetAttack_8106CAC, 0x8106A02);
        SYNC_CHECK(0x8106A02, R4, R6);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8106A02);
    }
    /* 08106A02: b locret_8106A14 */
    goto L_08106A14;
L_08106A04:;
    /* 08106A04: bl aiAttack_initVarsAndStartAttack_8106C0E */
    {
        SYNC_SNAP(R4, R6) LR = (u32)0x8106A08 | 1u;
        CALL_LEAF(aiAttack_initVarsAndStartAttack_8106C0E, 0x8106A08);
        SYNC_CHECK(0x8106A08, R4, R6);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8106A08);
    }
    /* 08106A08: b locret_8106A14 */
    goto L_08106A14;
L_08106A0A:;
    /* 08106A0A: bl ai_initAttack */
    {
        SYNC_SNAP(R4, R6) LR = (u32)0x8106A0E | 1u;
        CALL_LEAF(ai_initAttack, 0x8106A0E);
        SYNC_CHECK(0x8106A0E, R4, R6);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8106A0E);
    }
    /* 08106A0E: b locret_8106A14 */
    goto L_08106A14;
L_08106A10:;
    /* 08106A10: bl aiAttack_setupRandomPanelAttack_8106BB8 */
    {
        SYNC_SNAP(R4, R6) LR = (u32)0x8106A14 | 1u;
        CALL_LEAF(aiAttack_setupRandomPanelAttack_8106BB8, 0x8106A14);
        SYNC_CHECK(0x8106A14, R4, R6);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8106A14);
    }
L_08106A14:;
    /* 08106A14: pop {r4,r6,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
u32 sub_81069B4_typed(u32 a5, u32 a6, u32 a7) {
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_chooseByTurnAndAttackCounters_81069B4);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_chooseByTurnAndAttackCounters_81069B4(r5 = a5, r6 = a6, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6
 * r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next aiAttack_chooseByTurnAndAttackCounters_81069B4(void) {
    R0 = sub_81069B4_typed(R5, R6, R7);
    return DONE;
}

/* ── sub_8106A22 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

enum {
    SETUP_CLEARED_OBJECT_FLAG_sub_8106A22 = 0x40,
    SETUP_HIT_MODIFIER_BASE_sub_8106A22 = 3,
    SETUP_SELF_COLLISION_TYPE_ARG = 1,
    SETUP_TARGET_COLLISION_TYPE_ARG = 2,
    SETUP_COLLISION_REGION_sub_8106A22 = 1
};

typedef struct {
    u32 panelFlagsOrOwner; /* from releasing the panel reservation */
    u32 checkedIndex;      /* the hit modifier given to the collision data */
} ObjectCollisionSetup;

/* sub_8106A22 (08106A22): clear the object's flag, claim a status slot, set up its
 * collision data, and release its reservation on the panel its AI attack targets. */
static ObjectCollisionSetup setup_object_collision_sub_8106A22(BattleObject *battleObject) {
    clear_object_flags(SETUP_CLEARED_OBJECT_FLAG_sub_8106A22, battleObject);
    claim_status_slot(0, 0, battleObject);
    update_collision_data(battleObject, SETUP_HIT_MODIFIER_BASE_sub_8106A22, SETUP_SELF_COLLISION_TYPE_ARG,
                          SETUP_TARGET_COLLISION_TYPE_ARG);
    set_collision_region_object_setCollisionRegion(battleObject, SETUP_COLLISION_REGION_sub_8106A22);

    /* Copy the low 16 bits of the damage/stamina disabler into the collision data:
     * a halfword for self damage, and its low byte for the stamina disabler. */
    u16 disablerLow = battleObject->DamageAndStaminaDamageCounterDisabler & 0xFFFF;
    CollisionData *collision = battleObject->CollisionDataPtr;
    collision->SelfDamage = disablerLow;
    collision->StaminaDamageCounterDisabler = disablerLow;

    /* Release the reservation on the panel targeted by the AI's attack variables. */
    AIAttackVars *attackVars = (AIAttackVars *)battleObject->AIDataPtr->AttackVars;
    u8 panelX = attackVars->TargetPanelX;
    u8 panelY = attackVars->TargetPanelY;
    RemovePanelReserveOutcome released = release_panel_reservation(panelX, panelY, (uintptr_t)battleObject);

    return (ObjectCollisionSetup){released.result.panel_flags_or_owner, released.checkedIndex};
}

/* Entry point: r5 = battle object. */
Next sub_8106A22(void) {
    ObjectCollisionSetup setup = setup_object_collision_sub_8106A22(G(BattleObject, R5));
    R1 = setup.panelFlagsOrOwner;
    R3 = setup.checkedIndex;
    RETURN_TO_CALLER();
}

/* ── battle_checkOpponentPlayerFlagSet_8106A60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_battle_checkOpponentPlayerFlagSet_8106A60(u32 alliance) {
    return find_player_actor(alliance).actor;
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_checkOpponentPlayerFlagSet_8106A60(BattleObject *object) {
    return object_read_flags(object);
}

/* Opponent-side flag bit checked on the found player object's flags word. */
#define OPPONENT_FLAG_BIT 0x800u

/* Returns 1 if the flag bit is set on the opponent player object for this battle object's alliance,
 * else 0. */
u32 check_opponent_player_flag_set(BattleObject *battleObject) {
    u32 opponentAlliance = battleObject->Alliance ^ 1;
    BattleObject *opponentPlayer = call_battle_findPlayer_battle_checkOpponentPlayerFlagSet_8106A60(opponentAlliance);
    u32 playerFlags = call_object_getFlag_battle_checkOpponentPlayerFlagSet_8106A60(opponentPlayer);

    if ((playerFlags & OPPONENT_FLAG_BIT) != 0) {
        return 1;
    }
    return 0;
}

/* battle_checkOpponentPlayerFlagSet_8106A60: battle object -> 0/1, battle object address unchanged */
Next battle_checkOpponentPlayerFlagSet_8106A60(void) {
    BattleObject *battleObjectAddr = G(BattleObject, R5);
    R0 = check_opponent_player_flag_set(battleObjectAddr);
    R5 = (u32)(uintptr_t)battleObjectAddr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_getFlagBoostedTierValue_8106A84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8106A84(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_8106A84(BattleObject *object) {
    return object_read_flags(object);
}

/* Object flag bits that raise the looked-up value */
#define BOOST_OBJECT_FLAGS 0xA000
#define BOOST_AMOUNT       0x10

/* Let ai_getTableByteByDifficultyTier_800FE28 pick this object's value from the table at dword_8106AA4
 * (0x10 in every entry), and add 0x10 if the object has any of the 0xA000
 * flags set. The object is passed unchanged through both calls. */
u32 get_flag_boosted_value(BattleObject *object) {
    u32 value = call_sub_800FE28_sub_8106A84(dword_8106AA4, object);

    if (call_object_getFlag_sub_8106A84(object) & BOOST_OBJECT_FLAGS) {
        value += BOOST_AMOUNT;
    }

    return value;
}

/* aiAttack_getFlagBoostedTierValue_8106A84(object = battle object) -> result value; the object is left as it was */
Next aiAttack_getFlagBoostedTierValue_8106A84(void) {
    u32 object = R5;
    R0 = get_flag_boosted_value(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_getTierByte_8106AA8 ── */
/*
 * aiAttack_getTierByte_8106AA8: Proposed name: ai_readDifficultyTierAltByte_8106AA8. Looks up a difficulty tier byte from a
 * second fixed table, using the same reader as the other tier lookups.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106AA8-08106ABC THUMB, bn6f asm31.s:181573). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8106AA8_typed) */
static Next L_aiAttack_getTierByte_8106AA8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08106AA8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08106AAA: ldr r0, off_8106AB4 // =off_8106AB8 */
    r0 = A_off_8106AB8;
    /* 08106AAC: bl ai_getTableByteByDifficultyTier_800FE28 */
    {
        R0 = r0;
        LR = (u32)0x8106AB0 | 1u;
        CALL_LEAF(ai_getTableByteByDifficultyTier_800FE28, 0x8106AB0);
        lr = LR;
        RET_ASSERT(0x8106AB0);
    }
    /* 08106AB0: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_8106AA8_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_aiAttack_getTierByte_8106AA8);
    LR = return_address;
}

/*
 * aiAttack_getTierByte_8106AA8(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_getTierByte_8106AA8(void) {
    sub_8106AA8_typed(R5);
    return DONE;
}

/* ── aiAttack_getTierByte_8106ABC ── */
/*
 * aiAttack_getTierByte_8106ABC: Proposed name: ai_lookupDifficultyTierByteA_8106ABC. Looks up one tier value from a fixed byte
 * table of difficulty settings and returns it to the AI caller
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106ABC-08106AD0 THUMB, bn6f asm31.s:181588). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8106ABC_typed) */
static Next L_aiAttack_getTierByte_8106ABC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08106ABC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08106ABE: ldr r0, off_8106AC8 // =off_8106ACC */
    r0 = A_off_8106ACC;
    /* 08106AC0: bl ai_getTableByteByDifficultyTier_800FE28 */
    {
        R0 = r0;
        LR = (u32)0x8106AC4 | 1u;
        CALL_LEAF(ai_getTableByteByDifficultyTier_800FE28, 0x8106AC4);
        lr = LR;
        RET_ASSERT(0x8106AC4);
    }
    /* 08106AC4: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_8106ABC_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_aiAttack_getTierByte_8106ABC);
    LR = return_address;
}

/*
 * aiAttack_getTierByte_8106ABC(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_getTierByte_8106ABC(void) {
    sub_8106ABC_typed(R5);
    return DONE;
}

/* ── aiAttack_getTierByte_8106AD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8106AD0(u8 *valuesByTier, u32 tier_source) {
    return read_ai_tier_byte(valuesByTier, G(BattleObject, tier_source));
}

/* Look up the tier value for the object through this routine's 4-byte table
 * (bytes 0x14, 0x14, 0x10, 0x10) via ai_getTableByteByDifficultyTier_800FE28. */
u32 lookup_object_table_value_sub_8106AD0(u32 object) {
    return call_sub_800FE28_sub_8106AD0(dword_8106AE0, object);
}

/* aiAttack_getTierByte_8106AD0(object) -> tier value */
Next aiAttack_getTierByte_8106AD0(void) {
    R0 = lookup_object_table_value_sub_8106AD0(R5);
    RETURN_TO_CALLER();
}

/* ── battle_getAiAttackBoost2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_getAiAttackBoost2(u8 *valuesByTier, u32 tier_source) {
    return read_ai_tier_byte(valuesByTier, G(BattleObject, tier_source));
}

/* Second AI attack boost for the battle object: ai_getTableByteByDifficultyTier_800FE28 derives it from the
 * object and this function's boost table (byte_8106AF4: 0x14, 0x14, 0x10, 0x10). */
u32 get_ai_attack_boost2(u32 battle_object) {
    return call_sub_800FE28_battle_getAiAttackBoost2(byte_8106AF4, battle_object);
}

/* battle_getAiAttackBoost2(battle object) -> attack boost */
Next battle_getAiAttackBoost2(void) {
    R0 = get_ai_attack_boost2(R5);
    RETURN_TO_CALLER();
}

/* ── ai_getTierByte60To30_8106AF8 ── */
/*
 * ai_getTierByte60To30_8106AF8: Proposed name: ai_lookupDifficultyTierWordC_8106AF8. Looks up one tier value from a fixed word
 * table of difficulty settings, one of several such table readers
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08106AF8-08106B0C
 * THUMB, bn6f asm31.s:181634). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8106AF8_typed) */
static Next L_ai_getTierByte60To30_8106AF8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08106AF8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08106AFA: ldr r0, off_8106B04 // =dword_8106B08 */
    r0 = A_dword_8106B08;
    /* 08106AFC: bl ai_getTableByteByDifficultyTier_800FE28 */
    {
        R0 = r0;
        LR = (u32)0x8106B00 | 1u;
        CALL_LEAF(ai_getTableByteByDifficultyTier_800FE28, 0x8106B00);
        lr = LR;
        RET_ASSERT(0x8106B00);
    }
    /* 08106B00: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_8106AF8_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_ai_getTierByte60To30_8106AF8);
    LR = return_address;
}

/*
 * ai_getTierByte60To30_8106AF8(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_getTierByte60To30_8106AF8(void) {
    sub_8106AF8_typed(R5);
    return DONE;
}

/* ── ai_getDifficultyTierSingleByte_8106B0C ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* Return the byte of this routine's 4-byte tier table (14 14 10 10 in hex)
 * that matches the enemy AI difficulty tier of the object. */
u32 lookup_difficulty_tier(const u8 *valuesByTier, BattleObject *object) {
    return read_ai_tier_byte(valuesByTier, object);
}

/* ai_getDifficultyTierSingleByte_8106B0C(r5 = object) -> r0 */
Next ai_getDifficultyTierSingleByte_8106B0C(void) {
    R0 = lookup_difficulty_tier(G(u8, A_dword_8106B1C), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierBytePair_8106B20 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The byte table holds one row per value, each with one entry per AI difficulty tier. */
enum { AI_TIER_COUNT = 4 };

/* Looks up both rows of a two-row table at the enemy AI difficulty tier of tier_source:
 * first_tier comes from the first row, second_tier from the second. */
BytePair_sub_8106B20 read_byte_pair(const u8 *tier_table, BattleObject *tier_source) {
    BytePair_sub_8106B20 pair;

    pair.first_tier = read_ai_tier_byte(tier_table, tier_source);
    pair.second_tier = read_ai_tier_byte(tier_table + AI_TIER_COUNT, tier_source);
    return pair;
}

/* ai_getTierBytePair_8106B20(r5 = object whose AI tier is used) -> r0, r1 */
Next ai_getTierBytePair_8106B20(void) {
    BytePair_sub_8106B20 pair = read_byte_pair(G(u8, A_byte_8106B3C), G(BattleObject, R5));

    R0 = pair.first_tier;
    R1 = pair.second_tier;
    RETURN_TO_CALLER();
}

/* ── ai_getAttackDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getAttackDuration(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Look up how long this AI's attack lasts. ai_getTableByteByDifficultyTier_800FE28 picks the value for the
 * battle object from the table list at off_8106B54 (a single entry, byte_8080C0C). */
u32 get_attack_duration(BattleObject *battle_object) {
    u32 lookup = call_sub_800FE28_ai_getAttackDuration(off_8106B54, battle_object);
    return lookup;
}

/* ai_getAttackDuration(r5 = battle object) -> r0 = attack duration */
Next ai_getAttackDuration(void) {
    R0 = get_attack_duration(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getAttackInitTierPair_8106B58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8106B58(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Two results from ai_getTableByteByDifficultyTier_800FE28, one for each of the two per-tier byte lists
 * in the table at byte_8106B74 (starting at entry 0 and entry 4). */

/* Byte offset from the first tier entry to the second one in the table. */
enum { SECOND_TIER_ENTRY_OFFSET = 4 };

PairResult query_table_pair(BattleObject *tier_source) {
    PairResult result;
    /* each lookup returns the byte for the AI's difficulty tier */
    result.first = call_sub_800FE28_sub_8106B58(byte_8106B74, tier_source);
    result.second = call_sub_800FE28_sub_8106B58(&byte_8106B74[SECOND_TIER_ENTRY_OFFSET], tier_source);
    return result;
}

/* ai_getAttackInitTierPair_8106B58(r5 = tier source) -> r0 = first lookup, r1 = second lookup */
Next ai_getAttackInitTierPair_8106B58(void) {
    PairResult pair = query_table_pair(G(BattleObject, R5));
    R0 = pair.first;
    R1 = pair.second;
    RETURN_TO_CALLER();
}

/* ── ai_getTierByte30_8106B7C ── */
/*
 * ai_getTierByte30_8106B7C: Proposed name: ai_lookupDifficultyTierParamA_8106B7C. Returns one AI tuning byte from a fixed
 * four-entry table, chosen by the enemy's difficulty tier.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106B7C-08106B90 THUMB, bn6f asm31.s:181721). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8106B7C_typed) */
static Next L_ai_getTierByte30_8106B7C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08106B7C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08106B7E: ldr r0, off_8106B88 // =dword_8106B8C */
    r0 = A_dword_8106B8C;
    /* 08106B80: bl ai_getTableByteByDifficultyTier_800FE28 */
    {
        R0 = r0;
        LR = (u32)0x8106B84 | 1u;
        CALL_LEAF(ai_getTableByteByDifficultyTier_800FE28, 0x8106B84);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8106B84);
    }
    /* 08106B84: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8106B7C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_ai_getTierByte30_8106B7C);
    LR = return_address;
    return R0;
}

/*
 * ai_getTierByte30_8106B7C(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_getTierByte30_8106B7C(void) {
    R0 = sub_8106B7C_typed(R5);
    return DONE;
}

/* ── aiAttack_rollAttackBoost2 ── */
/*
 * aiAttack_rollAttackBoost2: Rolls the AI attack init's AttackBoost2 value via the shared random/table helper
 * and returns it
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106B90-08106BA4 THUMB, bn6f asm31.s:181737). Contract: inputs r5 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_rollAttackBoost2_typed) */
static Next L_aiAttack_rollAttackBoost2(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08106B90: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08106B92: ldr r0, off_8106B9C // =dword_8106BA0 */
    r0 = A_dword_8106BA0;
    /* 08106B94: bl ai_getTableByteByDifficultyTier_800FE28 */
    {
        R0 = r0;
        LR = (u32)0x8106B98 | 1u;
        CALL_LEAF(ai_getTableByteByDifficultyTier_800FE28, 0x8106B98);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8106B98);
    }
    /* 08106B98: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_rollAttackBoost2_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_aiAttack_rollAttackBoost2);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_rollAttackBoost2(r5 = a5) -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_rollAttackBoost2(void) {
    R0 = aiAttack_rollAttackBoost2_typed(R5);
    return DONE;
}

/* ── aiAttack_getTierByte80_8106BA4 ── */
/*
 * aiAttack_getTierByte80_8106BA4: Proposed name: ai_lookupDifficultyTierParamB_8106BA4. Returns one AI tuning byte from a fixed
 * four-entry table, chosen by the enemy's difficulty tier.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106BA4-08106BB8 THUMB, bn6f asm31.s:181752). Contract: inputs r5 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8106BA4_typed) */
static Next L_aiAttack_getTierByte80_8106BA4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08106BA4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08106BA6: ldr r0, off_8106BB0 // =byte_8106BB4 */
    r0 = A_byte_8106BB4;
    /* 08106BA8: bl ai_getTableByteByDifficultyTier_800FE28 */
    {
        R0 = r0;
        LR = (u32)0x8106BAC | 1u;
        CALL_LEAF(ai_getTableByteByDifficultyTier_800FE28, 0x8106BAC);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8106BAC);
    }
    /* 08106BAC: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8106BA4_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_aiAttack_getTierByte80_8106BA4);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_getTierByte80_8106BA4(r5 = a5) -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_getTierByte80_8106BA4(void) {
    R0 = sub_8106BA4_typed(R5);
    return DONE;
}

/* ── aiAttack_setupRandomPanelAttack_8106BB8 ── */
u32 get_flag_boosted_value(BattleObject *object);
FindPlayerResult find_player_actor(u32 alliance);
void start_attack4(u32 action, u32 object);

enum { RANDOM_PANEL_ATTACK_ACTION_aiAttack_setupRandomPanelAttack_8106BB8 = 9 };

/* Set up a random-panel attack for an AI object: store the panel-chooser
 * callback, the attack duration (from the flag-boosted tier value), and the
 * opposing player object, then start the attack on the object. */
void setup_random_panel_attack(BattleObject *attacker, AIAttackVars *attackVars) {
    /* Callback is the address of object_pickRandomPanelPosFiltered + 1 */
    attackVars->PanelChooseCallback = A_object_pickRandomPanelPosFiltered + 1;

    attackVars->AttackDuration = get_flag_boosted_value(attacker);

    /* Target the player on the opposite side (alliance XOR 1) */
    u32 opposingSide = attacker->Alliance ^ 1;
    FindPlayerResult player = find_player_actor(opposingSide);
    attackVars->TargetObjectPtr = player.actor;

    start_attack4(RANDOM_PANEL_ATTACK_ACTION_aiAttack_setupRandomPanelAttack_8106BB8, (uintptr_t)attacker);
}

/* aiAttack_setupRandomPanelAttack_8106BB8: r5 = battle object, r7 = AI attack vars */
Next aiAttack_setupRandomPanelAttack_8106BB8(void) {
    u32 object = R5;
    setup_random_panel_attack(G(BattleObject, object), G(AIAttackVars, R7));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_initVarsAndStartAttack_8106C0E ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_attack_damage_sub_8106CEA(u32 index, BattleObject *battle_obj);
u32 lookup_object_table_value_sub_8106AD0(u32 object);
u32 get_ai_attack_boost2(u32 battle_object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    INITIAL_HIT_ELEMENT_FLAGS = 3,
    AI_ATTACK_ACTION_STATE = 0xB, /* action state the battle object is put into */
};

/* Fill in the battle object's AI attack variables (difficulty tier, hit flags,
 * damage, duration, attack boost), then start its attack action. */
static void start_ai_attack(BattleObject *battleObject, AIAttackVars *aiVars) {
    u32 objectAddress = (uintptr_t)battleObject;

    /* the incoming difficulty is only passed through, and nothing here uses it */
    aiVars->AttackVariant = get_ai_difficulty_tier(battleObject, 0).tier;
    aiVars->HitElementFlags = INITIAL_HIT_ELEMENT_FLAGS;

    store_attack_damage_sub_8106CEA(1, battleObject);

    aiVars->AttackDuration = lookup_object_table_value_sub_8106AD0(objectAddress);
    aiVars->AttackBoost2 = get_ai_attack_boost2(objectAddress);

    set_attack_zero(AI_ATTACK_ACTION_STATE, battleObject);
}

/* Set up this battle object's AI attack variables and start its attack. */
void init_ai_attack_vars_and_start(BattleObject *battleObject, AIAttackVars *aiVars) {
    start_ai_attack(battleObject, aiVars);
}

/* aiAttack_initVarsAndStartAttack_8106C0E: r5 = battle object, r7 = AI attack vars. */
Next aiAttack_initVarsAndStartAttack_8106C0E(void) {
    start_ai_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_initPanelTargetAttack_8106C34 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_attack_damage_sub_8106CEA(u32 index, BattleObject *battle_obj);
u32 lookup_difficulty_tier(const u8 *valuesByTier, BattleObject *object);
BytePair_sub_8106B20 read_byte_pair(const u8 *tier_table, BattleObject *tier_source);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    PANEL_TARGET_DAMAGE_INDEX = 2,   /* entry of the per-version attack damage tables */
    PANEL_TARGET_ATTACK_ACTION = 0xC /* action state the object enters to run this attack */
};

/* Sets the AI difficulty tier, clears the hit element flags, stores the damage,
 * configures the panel-choose callback, duration, boost and timer, then targets
 * the opposing side's player and enters the attack action. */
static void start_panel_target_attack(BattleObject *attackerObj, AIAttackVars *aiVars) {
    /* the incoming difficulty value is not used by this attack */
    aiVars->AttackVariant = get_ai_difficulty_tier(attackerObj, 0).tier;
    aiVars->HitElementFlags = 0;

    store_attack_damage_sub_8106CEA(PANEL_TARGET_DAMAGE_INDEX, attackerObj);

    aiVars->PanelChooseCallback = A_object_getRearPanelIfFlagsMatch + 1;

    /* the per-tier ROM tables have no declaration in the headers */
    aiVars->AttackDuration = lookup_difficulty_tier(dword_8106B1C, attackerObj);

    BytePair_sub_8106B20 boostAndTimer = read_byte_pair(byte_8106B3C, attackerObj);
    aiVars->AttackBoost2 = boostAndTimer.first_tier;
    aiVars->TimerOrCycles = boostAndTimer.second_tier;

    /* Target the player on the opposing side (alliance is 0 or 1). */
    aiVars->TargetObjectPtr = find_player_actor(attackerObj->Alliance ^ 1).actor;

    set_attack_zero(PANEL_TARGET_ATTACK_ACTION, attackerObj);
}

void init_panel_target_attack(BattleObject *attackerObj, AIAttackVars *aiVars) {
    start_panel_target_attack(attackerObj, aiVars);
}

/* aiAttack_initPanelTargetAttack_8106C34: r5 = battle object, r7 = AI attack vars */
Next aiAttack_initPanelTargetAttack_8106C34(void) {
    start_panel_target_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_initAttack ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_attack_damage_sub_8106CEA(u32 index, BattleObject *battle_obj);
u32 aiAttack_packDamageForVersion(u32 attackIndex, BattleObject *battleObject);
u32 get_attack_duration(BattleObject *battle_object);
PairResult query_table_pair(BattleObject *tier_source);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    STORED_DAMAGE_INDEX = 3,                /* damage table entry set up in the object's attack data */
    SCRATCH_DAMAGE_INDEX = 4,               /* damage table entry kept in the scratch word */
    INIT_ATTACK_ACTION_ai_initAttack = 0xD, /* action the object enters to perform the attack */
};

/* What the attack setup hands back to its caller. */

/* Set up the AI attack variables of an enemy and start its attack action. */
static void init_attack_vars_ai_initAttack(BattleObject *object, AIAttackVars *attack_vars, u32 incoming_difficulty) {
    /* Difficulty tier, then clear the hit element flags */
    AiTierResult difficulty = get_ai_difficulty_tier(object, incoming_difficulty);
    attack_vars->AttackVariant = difficulty.tier;
    attack_vars->HitElementFlags = 0;

    store_attack_damage_sub_8106CEA(STORED_DAMAGE_INDEX, object);

    /* Packed damage and the panel-choose callback (Thumb address) */
    attack_vars->ScratchVarWord = aiAttack_packDamageForVersion(SCRATCH_DAMAGE_INDEX, object);
    attack_vars->PanelChooseCallback = A_object_getRearPanelIfFlagsMatch + 1;

    attack_vars->AttackDuration = get_attack_duration(object);

    /* Boost and timer/cycle values for this difficulty */
    PairResult tier_pair = query_table_pair(object);
    attack_vars->AttackBoost2 = tier_pair.first;
    attack_vars->TimerOrCycles = tier_pair.second;

    /* Target the player on the opposing alliance */
    FindPlayerResult target = find_player_actor(object->Alliance ^ 1);
    attack_vars->TargetObjectPtr = target.actor;

    set_attack_zero(INIT_ATTACK_ACTION_ai_initAttack, object);
}

/* ai_initAttack: set up the AI attack state for battle object `object` in `attack_vars`. */
void ai_init_attack(BattleObject *object, AIAttackVars *attack_vars) {
    init_attack_vars_ai_initAttack(object, attack_vars, 0);
}

Next ai_initAttack(void) {
    init_attack_vars_ai_initAttack(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initTimedPanelTargetAttack_8106CAC ── */
/*
 * aiAttack_initTimedPanelTargetAttack_8106CAC: Proposed name: aiAttack_initTimedPanelTargetAttack_8106CAC. Sets
 * up a timed AI attack with a panel choose callback (ai_checkClosestRowPanelValid_8107994), a timer, and the opposing player as target,
 * then starts attack state 0xe.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106CAC-08106CEA THUMB, bn6f asm31.s:181888). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r5
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_initTimedPanelTargetAttack_8106CAC_typed) */
static Next L_aiAttack_initTimedPanelTargetAttack_8106CAC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r7 = R7, lr = LR;
    /* 08106CAC: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 08106CAE: bl battle_getAiDifficultyTier_800FE36 */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8106CB2 | 1u;
        CALL_LEAF(battle_getAiDifficultyTier_800FE36, 0x8106CB2);
        SYNC_CHECK(0x8106CB2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8106CB2);
    }
    /* 08106CB2: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
    /* 08106CB4: mov r0, #1 */
    r0 = 1;
    /* 08106CB6: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08106CB8: mov r0, #5 */
    r0 = 5;
    /* 08106CBA: bl aiAttack_setDamageFromVersionTables_8106CEA */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8106CBE | 1u;
        CALL_LEAF(aiAttack_setDamageFromVersionTables_8106CEA, 0x8106CBE);
        SYNC_CHECK(0x8106CBE, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x8106CBE);
    }
    /* 08106CBE: ldr r0, off_8106DE8 // =ai_checkClosestRowPanelValid_8107994+1 */
    r0 = (A_ai_checkClosestRowPanelValid_8107994 + 1);
    /* 08106CC0: str r0, [r7,#oAIAttackVars_PanelChooseCallback] */
    ST32(r7 + oAIAttackVars_PanelChooseCallback, r0);
    /* 08106CC2: bl ai_getTierByte30_8106B7C */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8106CC6 | 1u;
        CALL_LEAF(ai_getTierByte30_8106B7C, 0x8106CC6);
        SYNC_CHECK(0x8106CC6, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8106CC6);
    }
    /* 08106CC6: strh r0, [r7,#oAIAttackVars_AttackDuration] */
    ST16(r7 + oAIAttackVars_AttackDuration, r0);
    /* 08106CC8: bl aiAttack_rollAttackBoost2 */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8106CCC | 1u;
        CALL_LEAF(aiAttack_rollAttackBoost2, 0x8106CCC);
        SYNC_CHECK(0x8106CCC, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8106CCC);
    }
    /* 08106CCC: strb r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST8(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08106CCE: bl aiAttack_getTierByte80_8106BA4 */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8106CD2 | 1u;
        CALL_LEAF(aiAttack_getTierByte80_8106BA4, 0x8106CD2);
        SYNC_CHECK(0x8106CD2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8106CD2);
    }
    /* 08106CD2: strb r0, [r7,#oAIAttackVars_TimerOrCycles] */
    ST8(r7 + oAIAttackVars_TimerOrCycles, r0);
    /* 08106CD4: mov r0, #0xe */
    r0 = 0xE;
    /* 08106CD6: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 08106CD8: mov r1, #1 */
    r1 = 1;
    /* 08106CDA: eor r0, r1 */
    r0 = r0 ^ r1;
    /* 08106CDC: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8106CE0 | 1u;
        CALL_LEAF(battle_findPlayer, 0x8106CE0);
        SYNC_CHECK(0x8106CE0, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8106CE0);
    }
    /* 08106CE0: str r0, [r7,#oAIAttackVars_TargetObjectPtr] */
    ST32(r7 + oAIAttackVars_TargetObjectPtr, r0);
    /* 08106CE2: mov r0, #0xe */
    r0 = 0xE;
    /* 08106CE4: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8106CE8 | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x8106CE8, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8106CE8);
    }
    /* 08106CE8: pop {r4,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_initTimedPanelTargetAttack_8106CAC_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_initTimedPanelTargetAttack_8106CAC);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_initTimedPanelTargetAttack_8106CAC(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz
 * c v r1 r2 r3 r5 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_initTimedPanelTargetAttack_8106CAC(void) {
    R0 = aiAttack_initTimedPanelTargetAttack_8106CAC_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_setDamageFromVersionTables_8106CEA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_sub_8106CEA(u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { AI_DAMAGE_TABLE_ROW_BYTES = 8 };

/* Pack the version-specific base damage and extra damage for this attack. */
AIAttackVars *store_attack_damage_sub_8106CEA(u32 index, BattleObject *battle_obj) {
    u32 row_offset = index * AI_DAMAGE_TABLE_ROW_BYTES;
    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_sub_8106CEA(A_byte_8106D58 + row_offset, battle_obj);
    u32 extra_damage =
        call_battle_aiGetVersionedTableEntry_800FE12_sub_8106CEA(A_byte_8106DA0 + row_offset, battle_obj);

    AIAttackVars *attack_vars = (AIAttackVars *)battle_obj->AIDataPtr->AttackVars;
    attack_vars->DamageAndExtraDamage = damage | (extra_damage << 16);
    return attack_vars;
}

/* aiAttack_setDamageFromVersionTables_8106CEA(r0 = attack index, r5 = battle object) -> r3 */
Next aiAttack_setDamageFromVersionTables_8106CEA(void) {
    R3 = (uintptr_t)store_attack_damage_sub_8106CEA(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_getPackedDamageForVersion_8106D18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_aiAttack_getPackedDamageForVersion_8106D18(
    u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { ATTACK_DAMAGE_ROW_BYTES = 8 };

/* Pack both damage values for the attack and the battle object's AI version. */
u32 aiAttack_packDamageForVersion(u32 attackIndex, BattleObject *battleObject) {
    u32 rowOffset = attackIndex * ATTACK_DAMAGE_ROW_BYTES;

    u32 low = call_battle_aiGetVersionedTableEntry_800FE12_aiAttack_getPackedDamageForVersion_8106D18(
        A_byte_8106D58 + rowOffset, battleObject);
    u32 high = call_battle_aiGetVersionedTableEntry_800FE12_aiAttack_getPackedDamageForVersion_8106D18(
        A_byte_8106DA0 + rowOffset, battleObject);

    return (high << 16) | low;
}

/* aiAttack_getPackedDamageForVersion_8106D18(r0 = attack index, r5 = battle object) -> r0 */
Next aiAttack_getPackedDamageForVersion_8106D18(void) {
    R0 = aiAttack_packDamageForVersion(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchByHitElement3 ── */
/* the handlers of off_8106E00 (typed functions, called directly) */
void attack_step_sub_8106E0C(BattleObject *obj, AIAttackVars *vars);
AttackStepResult_ai_attackCommitStep attack_commit_step(BattleObject *obj, AIAttackVars *attackVars,
                                                        CollisionPanelsResult *panels);
void step_attack_timer_aiAttack_stepTimerTickOrEndAttack_8106E94(BattleObject *object, AIAttackVars *attack);
/* Selectors of off_8106E00 (a byte offset; the ROM words, in order: 0x08106e0d, 0x08106e69, 0x08106e95). */
enum {
    RUN_AI_ATTACK_TRY_RESERVE_FUTURE_PANEL_STEP_8106E0C = 0,
    RUN_AI_ATTACK_COMMIT_STEP = 4,
    RUN_AI_ATTACK_STEP_TIMER_TICK_OR_END_ATTACK_8106E94 = 8,
};

static void dispatch_by_attack_step_ai_attackDispatchByHitElement3(AIAttackVars *attack_vars, BattleObject *obj,
                                                                   AIAttackVars *vars) {
    u32 element_offset = attack_vars->AttackStep;
    /* ROM handler table; entries: aiAttack_tryReserveFuturePanelStep_8106E0C, ai_attackCommitStep,
     * aiAttack_stepTimerTickOrEndAttack_8106E94 */

    switch (element_offset) {
    case RUN_AI_ATTACK_TRY_RESERVE_FUTURE_PANEL_STEP_8106E0C:
        attack_step_sub_8106E0C(obj, vars);
        break;
    case RUN_AI_ATTACK_COMMIT_STEP: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        attack_commit_step(obj, vars, &panels);
        break;
    }
    case RUN_AI_ATTACK_STEP_TIMER_TICK_OR_END_ATTACK_8106E94:
        step_attack_timer_aiAttack_stepTimerTickOrEndAttack_8106E94(obj, vars);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf707b500) */
        break;
    }
}

/* ai_attackDispatchByHitElement3(AI attack vars pointer in the seventh saved register)
 * That register is kept across the handler call. */
Next ai_attackDispatchByHitElement3(void) {
    u32 attack_vars = R7;
    dispatch_by_attack_step_ai_attackDispatchByHitElement3(G(AIAttackVars, attack_vars), G(BattleObject, R5),
                                                           G(AIAttackVars, R7));
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tryReserveFuturePanelStep_8106E0C ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Gives up on the step: marks the attack as not succeeded and leaves the attack state. */
static void leave_attack_state_sub_8106E0C(BattleObject *obj, AIAttackVars *vars) {
    vars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

/* Attack step for an object that chooses a panel: if it can move and the chooser finds a panel,
 * reserve it as the future panel and start the move; else leave the attack state. */
void attack_step_sub_8106E0C(BattleObject *obj, AIAttackVars *vars) {
    Rec_byte_8106E58 *panel_filter;
    AiPanelPosition panel;

    if (!object_can_move(obj)) {
        leave_attack_state_sub_8106E0C(obj, vars);
        return;
    }

    /* Per-alliance pair of words handed to the panel chooser. */
    panel_filter = &byte_8106E58[obj->Alliance];
    panel = choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback, panel_filter->unk_00,
                                   panel_filter->unk_04, obj, vars);
    if (panel.x == 0) {
        leave_attack_state_sub_8106E0C(obj, vars);
        return;
    }

    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    obj->CurAnim = CUR_ANIM_DESPAWN;
    vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* aiAttack_tryReserveFuturePanelStep_8106E0C(r5 = object, r7 = attack vars) */
Next aiAttack_tryReserveFuturePanelStep_8106E0C(void) {
    attack_step_sub_8106E0C(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackCommitStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackCommitStep(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackCommitStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* ai_attackCommitStep (08106E68): when the attack step timer runs out, commit the
 * queued panel move: copy the future panel to the current panel, release the
 * reservation, update the sprite position and collision panels, then arm the
 * next step timer and set the attack step. */

AttackStepResult_ai_attackCommitStep attack_commit_step(BattleObject *obj, AIAttackVars *attackVars,
                                                        CollisionPanelsResult *panels) {
    AttackStepResult_ai_attackCommitStep result;
    s32 timerLeft = attackVars->StepTimer - 1;

    attackVars->StepTimer = timerLeft;

    if (timerLeft > 0) {
        result.value = timerLeft;
        result.timerRunning = true;
        return result;
    }

    /* Timer expired: commit the move. */
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 futureX = obj->FuturePanelX;
    u8 futureY = obj->FuturePanelY;
    obj->PanelX = futureX;
    obj->PanelY = futureY;
    call_object_removePanelReserve_ai_attackCommitStep(futureX, futureY, (uintptr_t)obj);
    call_object_setCoordinatesFromPanels_ai_attackCommitStep(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attackVars->StepInitialized = 0;
    result.value = AI_ATTACK_STEP_NEXT_STEP;
    result.timerRunning = false;
    return result;
}

/* ai_attackCommitStep(r5 = battle object, r7 = attack vars) -> r0, flags */
Next ai_attackCommitStep(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 heldR4 = R4, heldR6 = R6, returnAddr = LR;
    AttackStepResult_ai_attackCommitStep res = attack_commit_step(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R0 = res.value;
    SET_FLAGS_NZ(res.value);
    /* a running timer compares as C set, V clear; a commit keeps what the collision update left */
    cpu.c = (panels.step_size >= 2) | res.timerRunning, cpu.v = OVERFLOW_FLAG() & !res.timerRunning;
    R4 = heldR4, R6 = heldR6, LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepTimerTickOrEndAttack_8106E94 ── */

/* aiAttack_stepTimerTickOrEndAttack_8106E94. Counts down the attack step timer. When it runs out, the
 * first phase (StepInitialized == 0) stops the anim, clears one object flag, sets the moving flag, and
 * starts the next phase. Any later phase ends the attack. C is set while the timer runs, clear after a
 * phase change, and the attack-end routine's carry when the attack ends. V is always clear. */

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Constants of the step timer. */
enum {
    ATTACK_TIMER_PHASE_END_FLAG = 0x40, /* object flag cleared when the first phase ends */
};

void step_attack_timer_aiAttack_stepTimerTickOrEndAttack_8106E94(BattleObject *object, AIAttackVars *attack) {
    u8 phase = attack->StepInitialized;
    s32 timer_left = attack->StepTimer - 1;

    attack->StepTimer = timer_left;

    if (timer_left > 0) {
        /* Still counting: everything the caller had is kept. */
        return;
    }

    if (phase == 0) {
        /* First phase finished: stop the anim, set the moving flag, and start
         * the next phase with the full duration. */
        object->CurAnim = 0;
        clear_object_flags(ATTACK_TIMER_PHASE_END_FLAG, object);
        object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
        attack->StepTimer = attack->AttackDuration;
        attack->StepInitialized = AI_STEP_INITIALIZED; /* phase after the first one; also returned on the change */

        return;
    }

    /* Later phase finished: the attack ends. */
    exit_attack_state_object_exitAttackState(object);
}

Next aiAttack_stepTimerTickOrEndAttack_8106E94(void) {
    step_attack_timer_aiAttack_stepTimerTickOrEndAttack_8106E94(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_runHitElementStepHandler_8106ECE ── */
/*
 * aiAttack_runHitElementStepHandler_8106ECE: Proposed name: aiAttack_runHitElementStepHandler_8106ECE. Reads
 * the current AttackStep byte and calls the matching step handler from a table of seven handler addresses. The
 * element value is used directly as a byte offset into the table, so valid values are multiples of 4.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106ECE-08106EFC THUMB, bn6f asm31.s:182150). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_runHitElementStepHandler_8106ECE_typed) */
static Next L_aiAttack_runHitElementStepHandler_8106ECE(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R7 = r7;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR;
L_08106ECE:;
    /* 08106ECE: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 08106ED0: ldr r1, off_8106EDC // =off_8106EE0 */
    r1 = A_off_8106EE0;
    /* 08106ED2: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 08106ED4: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 08106ED6: mov lr, pc */
    lr = 0x8106EDA;
    /* 08106ED8: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r7 = R7;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x8106EDA, 0)) {
            RET_MISMATCH(0x8106EDA);
        }
    }
    /* 08106EDA: pop {r7,pc} */
    {
        u32 a = SP;
        r7 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 aiAttack_runHitElementStepHandler_8106ECE_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                                                           u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c,
                                                           u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_aiAttack_runHitElementStepHandler_8106ECE);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_runHitElementStepHandler_8106ECE(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_runHitElementStepHandler_8106ECE(void) {
    R0 =
        aiAttack_runHitElementStepHandler_8106ECE_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── ai_attackStepTargetPanelStay ── */
/*
 * ai_attackStepTargetPanelStay: AI attack-state step: asks a panel-choose callback for a target panel, reserves
 * it, keeps the enemy in place with anim 4, or bails out of the attack if blocked/no target panel.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106EFC-08106F5C THUMB, bn6f asm31.s:182175). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackStepTargetPanelStay_typed) */
static Next L_ai_attackStepTargetPanelStay(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08106EFC:;
    /* 08106EFC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08106EFE: bl object_canMove */
    {
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x8106F02 | 1u;
        CALL_LEAF(object_canMove, 0x8106F02);
        SYNC_CHECK(0x8106F02, R2, R3, R5, R7);
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8106F02);
    }
    /* 08106F02: beq loc_8106F46 */
    if (COND_EQ) {
        goto L_08106F46;
    }
    /* 08106F04: ldr r1, off_8106F50 // =dword_8106F54 */
    r1 = A_dword_8106F54;
    /* 08106F06: ldr r2, [r1] */
    r2 = LD32(r1);
    /* 08106F08: ldr r3, [r1,#0x4] // (dword_8106F58 - 0x8106f54) */
    r3 = LD32(r1 + (A_dword_8106F58 - 0x8106F54));
    /* 08106F0A: ldr r0, [r7,#oAIAttackVars_TargetObjectPtr] */
    r0 = LD32(r7 + oAIAttackVars_TargetObjectPtr);
    /* 08106F0C: ldr r1, [r7,#oAIAttackVars_PanelChooseCallback] */
    r1 = LD32(r7 + oAIAttackVars_PanelChooseCallback);
    /* 08106F0E: mov lr, pc */
    lr = 0x8106F12;
    /* 08106F10: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        r5 = R5;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x8106F12, 0)) {
            RET_MISMATCH(0x8106F12);
        }
    }
    /* 08106F12: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08106F46;
    }
    /* 08106F14: beq loc_8106F46 */
    /* 08106F16: strb r0, [r7,#oAIAttackVars_TargetPanelX] */
    ST8(r7 + oAIAttackVars_TargetPanelX, r0);
    /* 08106F18: strb r1, [r7,#oAIAttackVars_TargetPanelY] */
    ST8(r7 + oAIAttackVars_TargetPanelY, r1);
    /* 08106F1A: bl object_reservePanel */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x8106F1E | 1u;
        CALL_LEAF(object_reservePanel, 0x8106F1E);
        SYNC_CHECK(0x8106F1E, R5, R7);
        lr = LR;
        RET_ASSERT(0x8106F1E);
    }
    /* 08106F1E: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 08106F20: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 08106F22: strb r0, [r5,#oBattleObject_FuturePanelX] */
    ST8(r5 + oBattleObject_FuturePanelX, r0);
    /* 08106F24: strb r1, [r5,#oBattleObject_FuturePanelY] */
    ST8(r5 + oBattleObject_FuturePanelY, r1);
    /* 08106F26: bl object_reservePanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5, R7) LR = (u32)0x8106F2A | 1u;
        CALL_LEAF(object_reservePanel, 0x8106F2A);
        SYNC_CHECK(0x8106F2A, R5, R7);
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8106F2A);
    }
    /* 08106F2A: mov r0, #OBJECT_FLAGS_CANNOT_SLIDE */
    r0 = OBJECT_FLAGS_CANNOT_SLIDE;
    /* 08106F2C: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R5, R7) LR = (u32)0x8106F30 | 1u;
        CALL_LEAF(object_setFlag1, 0x8106F30);
        SYNC_CHECK(0x8106F30, R3, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x8106F30);
    }
    /* 08106F30: mov r0, #4 */
    r0 = 4;
    /* 08106F32: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 08106F34: mov r0, #0 */
    r0 = 0;
    /* 08106F36: str r0, [r7,#oAIAttackVars_ScratchVar] */
    ST32(r7 + oAIAttackVars_ScratchVar, r0);
    /* 08106F38: mov r0, #3 */
    r0 = 3;
    /* 08106F3A: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08106F3C: mov r0, #1 */
    r0 = 1;
    /* 08106F3E: strb r0, [r7,#oAIAttackVars_AttackSucceeded] */
    ST8(r7 + oAIAttackVars_AttackSucceeded, r0);
    /* 08106F40: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 08106F42: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
    /* 08106F44: b locret_8106F4E */
    goto L_08106F4E;
L_08106F46:;
    /* 08106F46: mov r0, #0 */
    r0 = 0;
    /* 08106F48: strb r0, [r7,#oAIAttackVars_AttackSucceeded] */
    ST8(r7 + oAIAttackVars_AttackSucceeded, r0);
    /* 08106F4A: bl object_exitAttackState */
    {
        R0 = r0;
        R1 = r1;
        cpu.nz = nz;
        SYNC_SNAP(R5) LR = (u32)0x8106F4E | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x8106F4E, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x8106F4E, 0)) {
            RET_MISMATCH(0x8106F4E);
        }
    }
L_08106F4E:;
    /* 08106F4E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_attackStepTargetPanelStay_typed(u32 a4, u32 battle_object, u32 a6, u32 ai_attack_vars, u32 a8, u32 a9,
                                              u32 a11, u32 a12) {
    R4 = a4;
    R5 = battle_object;
    R6 = a6;
    R7 = ai_attack_vars;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_ai_attackStepTargetPanelStay);
    LR = return_address;
    return R0;
}

/*
 * ai_attackStepTargetPanelStay(r4 = a4, r5 = battle_object, r6 = a6, r7 = ai_attack_vars, r8 = a8, r9 = a9, r11
 * = a11, r12 = a12) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next ai_attackStepTargetPanelStay(void) {
    R0 = ai_attackStepTargetPanelStay_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── ai_attackStepAdvanceTarget3 ── */
/*
 * ai_attackStepAdvanceTarget3: Tick for an AI attack's step movement: on timer expiry it teleports the attacker
 * to its target panel and marks the hit as element 8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106F5C-08106F84 THUMB, bn6f asm31.s:182229). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r6
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackStepAdvanceTarget3_typed) */
static Next L_ai_attackStepAdvanceTarget3(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08106F5C:;
    /* 08106F5C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08106F5E: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 08106F60: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08106F62: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08106F64: bgt locret_8106F82 */
    if (COND_GT) {
        goto L_08106F82;
    }
    /* 08106F66: mov r0, #3 */
    r0 = 3;
    /* 08106F68: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 08106F6A: ldrb r0, [r7,#oAIAttackVars_TargetPanelX] */
    r0 = LD8(r7 + oAIAttackVars_TargetPanelX);
    /* 08106F6C: ldrb r1, [r7,#oAIAttackVars_TargetPanelY] */
    r1 = LD8(r7 + oAIAttackVars_TargetPanelY);
    /* 08106F6E: strb r0, [r5,#oBattleObject_PanelX] */
    ST8(r5 + oBattleObject_PanelX, r0);
    /* 08106F70: strb r1, [r5,#oBattleObject_PanelY] */
    ST8(r5 + oBattleObject_PanelY, r1);
    /* 08106F72: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x8106F76 | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x8106F76);
        SYNC_CHECK(0x8106F76, R5, R7);
        lr = LR;
        RET_ASSERT(0x8106F76);
    }
    /* 08106F76: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x8106F7A | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x8106F7A);
        SYNC_CHECK(0x8106F7A, R5, R7);
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8106F7A);
    }
    /* 08106F7A: mov r0, #3 */
    r0 = 3;
    /* 08106F7C: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08106F7E: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 08106F80: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_08106F82:;
    /* 08106F82: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_attackStepAdvanceTarget3_typed(u32 battle_object, u32 a7) {
    R5 = battle_object;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_attackStepAdvanceTarget3);
    LR = return_address;
    return R0;
}

/*
 * ai_attackStepAdvanceTarget3(r5 = battle_object, r7 = a7) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next ai_attackStepAdvanceTarget3(void) {
    R0 = ai_attackStepAdvanceTarget3_typed(R5, R7);
    return DONE;
}

/* ── ai_stepTimerFinish ── */
/*
 * ai_stepTimerFinish: AI attack step tick: counts down the step timer and, on expiry, resets the animation,
 * sets the object as currently moving, and sets hit element 0xC.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106F84-08106FA6 THUMB, bn6f asm31.s:182256). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_stepTimerFinish_typed) */
static Next L_ai_stepTimerFinish(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08106F84:;
    /* 08106F84: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08106F86: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 08106F88: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08106F8A: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08106F8C: bgt locret_8106FA4 */
    if (COND_GT) {
        goto L_08106FA4;
    }
    /* 08106F8E: mov r0, #0 */
    r0 = 0;
    /* 08106F90: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 08106F92: mov r0, #0x40 */
    r0 = 0x40;
    /* 08106F94: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x8106F98 | 1u;
        CALL_LEAF(object_clearFlag, 0x8106F98);
        SYNC_CHECK(0x8106F98, R5, R7);
        lr = LR;
        RET_ASSERT(0x8106F98);
    }
    /* 08106F98: mov r0, #1 */
    r0 = 1;
    /* 08106F9A: lsl r0, r0, #OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT */
    {
        u32 t = (r0 << 19);
        c = ((r0 >> 13) & 1);
        r0 = t;
    }
    /* 08106F9C: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x8106FA0 | 1u;
        CALL_LEAF(object_setFlag1, 0x8106FA0);
        SYNC_CHECK(0x8106FA0, R5, R7);
        lr = LR;
        RET_ASSERT(0x8106FA0);
    }
    /* 08106FA0: mov r0, #0xc */
    r0 = 0xC;
    nz = r0;
    /* 08106FA2: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_08106FA4:;
    /* 08106FA4: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_stepTimerFinish_typed(u32 battle_object, u32 ai_attack_vars) {
    R5 = battle_object;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_stepTimerFinish);
    LR = return_address;
    return R0;
}

/*
 * ai_stepTimerFinish(r5 = battle_object, r7 = ai_attack_vars) -> r0. The other results its contract lists (nz c
 * v r1 r2 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next ai_stepTimerFinish(void) {
    R0 = ai_stepTimerFinish_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_chargeFlashPanelThenAdvance_8106FA6 ── */
/*
 * aiAttack_chargeFlashPanelThenAdvance_8106FA6: Proposed name: aiAttack_chargeFlashPanelThenAdvance_8106FA6.
 * Runs a charge-up phase. The first call sets phase 4, loads StepTimer from AttackBoost2 and clears
 * ChargeCycles. Later calls increment ChargeCycles and highlight a panel region in front of the attacker on
 * some cycles. When the timer expires it sets AttackStep to 0x10.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106FA6-08106FE6 THUMB, bn6f asm31.s:182278). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_chargeFlashPanelThenAdvance_8106FA6_typed) */
static Next L_aiAttack_chargeFlashPanelThenAdvance_8106FA6(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08106FA6:;
    /* 08106FA6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08106FA8: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 08106FAA: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_08106FBC;
    }
    /* 08106FAC: bne loc_8106FBC */
    /* 08106FAE: mov r0, #4 */
    r0 = 4;
    /* 08106FB0: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 08106FB2: ldrb r0, [r7,#oAIAttackVars_AttackBoost2] */
    r0 = LD8(r7 + oAIAttackVars_AttackBoost2);
    /* 08106FB4: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08106FB6: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 08106FB8: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 08106FBA: b locret_8106FE4 */
    goto L_08106FE4;
L_08106FBC:;
    /* 08106FBC: ldrh r0, [r7,#oAIAttackVars_ChargeCycles] */
    r0 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 08106FBE: add r0, #1 */
    r0 = r0 + 1;
    /* 08106FC0: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 08106FC2: lsr r0, r0, #3 */
    {
        u32 t = (r0 >> 3);
        c = ((r0 >> 2) & 1);
        r0 = t;
    }
    /* 08106FC4: bcs loc_8106FD8 */
    if (COND_CS) {
        goto L_08106FD8;
    }
    /* 08106FC6: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x8106FCA | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x8106FCA, R2, R3, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8106FCA);
    }
    /* 08106FCA: ldrb r1, [r5,#oBattleObject_PanelX] */
    r1 = LD8(r5 + oBattleObject_PanelX);
    /* 08106FCC: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08106FCE: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 08106FD0: mov r2, #4 */
    r2 = 4;
    /* 08106FD2: ldrh r3, [r5,#oBattleObject_AllianceAndDirectionFlip] */
    r3 = LD16(r5 + oBattleObject_AllianceAndDirectionFlip);
    /* 08106FD4: bl object_highlightPanelRegion */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R5, R7) LR = (u32)0x8106FD8 | 1u;
        CALL_LEAF(object_highlightPanelRegion, 0x8106FD8);
        SYNC_CHECK(0x8106FD8, R5, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8106FD8);
    }
L_08106FD8:;
    /* 08106FD8: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 08106FDA: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08106FDC: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08106FDE: bgt locret_8106FE4 */
    if (COND_GT) {
        goto L_08106FE4;
    }
    /* 08106FE0: mov r0, #0x10 */
    r0 = 0x10;
    nz = r0;
    /* 08106FE2: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_08106FE4:;
    /* 08106FE4: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_chargeFlashPanelThenAdvance_8106FA6_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_chargeFlashPanelThenAdvance_8106FA6);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_chargeFlashPanelThenAdvance_8106FA6(r5 = a5, r7 = a7) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_chargeFlashPanelThenAdvance_8106FA6(void) {
    R0 = aiAttack_chargeFlashPanelThenAdvance_8106FA6_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_spawnFrontStrikeThenArmHit_8106FE6 ── */
/*
 * aiAttack_spawnFrontStrikeThenArmHit_8106FE6: Proposed name: aiAttack_spawnFrontStrikeThenArmHit_8106FE6. On
 * its first step, sets the attack element and animation, starts a timer, plays a sound, spawns a front panel
 * strike region and a type-5 attack object, and stores that object. Later steps count the timer down and then
 * arm hit element 0x14.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08106FE6-08107030 THUMB, bn6f asm31.s:182317). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_spawnFrontStrikeThenArmHit_8106FE6_typed) */
static Next L_aiAttack_spawnFrontStrikeThenArmHit_8106FE6(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08106FE6:;
    /* 08106FE6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08106FE8: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 08106FEA: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_08107022;
    }
    /* 08106FEC: bne loc_8107022 */
    /* 08106FEE: mov r0, #4 */
    r0 = 4;
    /* 08106FF0: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 08106FF2: mov r0, #5 */
    r0 = 5;
    /* 08106FF4: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 08106FF6: mov r0, #0xa */
    r0 = 0xA;
    /* 08106FF8: bl object_setCounterTime */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8106FFC | 1u;
        CALL_LEAF(object_setCounterTime, 0x8106FFC);
        SYNC_CHECK(0x8106FFC, R4, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8106FFC);
    }
    /* 08106FFC: mov r0, #0xb0 */
    r0 = 0xB0;
    /* 08106FFE: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x8107002 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x8107002);
        SYNC_CHECK(0x8107002, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x8107002);
    }
    /* 08107002: mov r0, #0x15 */
    r0 = 0x15;
    /* 08107004: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08107006: bl ai_spawnFrontPanelAttackRegion */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x810700A | 1u;
        CALL_LEAF(ai_spawnFrontPanelAttackRegion, 0x810700A);
        SYNC_CHECK(0x810700A, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x810700A);
    }
    /* 0810700A: push {r4,r7} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
    }
    /* 0810700C: mov r4, #0x19 */
    r4 = 0x19;
    /* 0810700E: mov r3, #0xb */
    r3 = 0xB;
    /* 08107010: lsl r3, r3, #8 */
    r3 = (r3 << 8);
    /* 08107012: orr r4, r3 */
    r4 = r4 | r3;
    /* 08107014: mov r7, #0x4c */
    r7 = 0x4C;
    /* 08107016: add r7, r7, r5 */
    r7 = r7 + r5;
    /* 08107018: bl spawn_t1_0x5_tempAttackObject_80B8E30 */
    {
        R3 = r3;
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x810701C | 1u;
        CALL_LEAF(spawn_t1_0x5_tempAttackObject_80B8E30, 0x810701C);
        SYNC_CHECK(0x810701C, R5);
        r0 = R0;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x810701C);
    }
    /* 0810701C: pop {r4,r7} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r7 = LD32(a + 4);
        SP = a + 8;
    }
    /* 0810701E: str r0, [r7,#oAIAttackVars_ScratchVar] */
    ST32(r7 + oAIAttackVars_ScratchVar, r0);
    /* 08107020: b locret_810702E */
    goto L_0810702E;
L_08107022:;
    /* 08107022: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 08107024: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08107026: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08107028: bgt locret_810702E */
    if (COND_GT) {
        goto L_0810702E;
    }
    /* 0810702A: mov r0, #0x14 */
    r0 = 0x14;
    nz = r0;
    /* 0810702C: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_0810702E:;
    /* 0810702E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_spawnFrontStrikeThenArmHit_8106FE6_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_spawnFrontStrikeThenArmHit_8106FE6);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_spawnFrontStrikeThenArmHit_8106FE6(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz
 * c v r1 r2 r3 r4 r5 r6 r7 r10 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_spawnFrontStrikeThenArmHit_8106FE6(void) {
    R0 = aiAttack_spawnFrontStrikeThenArmHit_8106FE6_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_waitDurationStep_8107030 ── */
/*
 * aiAttack_waitDurationStep_8107030: Proposed name: aiAttack_runDurationStepTimer_8107030. Runs one duration-based step of an element
 * attack: on first entry it loads the step timer from the attack duration, and when the timer runs out it
 * advances the hit element to 0x18.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08107030-08107050 THUMB, bn6f asm31.s:182358). Contract: inputs r7 lr; outputs nz c v r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8107030_typed) */
static Next L_aiAttack_waitDurationStep_8107030(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08107030:;
    /* 08107030: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08107032: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 08107034: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_08107042;
    }
    /* 08107036: bne loc_8107042 */
    /* 08107038: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 0810703A: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 0810703C: ldrh r0, [r7,#oAIAttackVars_AttackDuration] */
    r0 = LD16(r7 + oAIAttackVars_AttackDuration);
    /* 0810703E: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08107040: b locret_810704E */
    goto L_0810704E;
L_08107042:;
    /* 08107042: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 08107044: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08107046: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08107048: bgt locret_810704E */
    if (COND_GT) {
        goto L_0810704E;
    }
    /* 0810704A: mov r0, #0x18 */
    r0 = 0x18;
    nz = r0;
    /* 0810704C: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_0810704E:;
    /* 0810704E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8107030_typed(u32 a7) {
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_waitDurationStep_8107030);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_waitDurationStep_8107030(r7 = a7) -> r0. The other results its contract lists (nz c v) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_waitDurationStep_8107030(void) {
    R0 = sub_8107030_typed(R7);
    return DONE;
}

/* ── aiAttack_moveToFuturePanelStep_8107050 ── */
/*
 * aiAttack_moveToFuturePanelStep_8107050: Proposed name: aiAttack_moveToFuturePanelThenExit_8107050. On its first step, releases the
 * current panel, moves the object onto its future panel, updates its position and collision, and marks it as
 * moving. Later steps wait out a short timer, then end the attack.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08107050-081070A8 THUMB, bn6f asm31.s:182382). Contract: inputs r5 r6 r7 lr; outputs nz c v r0 r1 r2 r3 r4
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8107050_typed) */
static Next L_aiAttack_moveToFuturePanelStep_8107050(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08107050:;
    /* 08107050: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08107052: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 08107054: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0810709A;
    }
    /* 08107056: bne loc_810709A */
    /* 08107058: mov r0, #4 */
    r0 = 4;
    /* 0810705A: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 0810705C: mov r0, #3 */
    r0 = 3;
    /* 0810705E: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 08107060: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 08107062: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 08107064: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5, R7) LR = (u32)0x8107068 | 1u;
        CALL_LEAF(object_removePanelReserve, 0x8107068);
        SYNC_CHECK(0x8107068, R5, R7);
        lr = LR;
        RET_ASSERT(0x8107068);
    }
    /* 08107068: ldrb r0, [r5,#oBattleObject_FuturePanelX] */
    r0 = LD8(r5 + oBattleObject_FuturePanelX);
    /* 0810706A: ldrb r1, [r5,#oBattleObject_FuturePanelY] */
    r1 = LD8(r5 + oBattleObject_FuturePanelY);
    /* 0810706C: strb r0, [r5,#oBattleObject_PanelX] */
    ST8(r5 + oBattleObject_PanelX, r0);
    /* 0810706E: strb r1, [r5,#oBattleObject_PanelY] */
    ST8(r5 + oBattleObject_PanelY, r1);
    /* 08107070: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5, R7) LR = (u32)0x8107074 | 1u;
        CALL_LEAF(object_removePanelReserve, 0x8107074);
        SYNC_CHECK(0x8107074, R5, R7);
        lr = LR;
        RET_ASSERT(0x8107074);
    }
    /* 08107074: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x8107078 | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x8107078);
        SYNC_CHECK(0x8107078, R5, R7);
        lr = LR;
        RET_ASSERT(0x8107078);
    }
    /* 08107078: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x810707C | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x810707C);
        SYNC_CHECK(0x810707C, R5, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x810707C);
    }
    /* 0810707C: mov r0, #0x40 */
    r0 = 0x40;
    /* 0810707E: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x8107082 | 1u;
        CALL_LEAF(object_clearFlag, 0x8107082);
        SYNC_CHECK(0x8107082, R5, R7);
        lr = LR;
        RET_ASSERT(0x8107082);
    }
    /* 08107082: mov r0, #1 */
    r0 = 1;
    /* 08107084: lsl r0, r0, #OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT */
    {
        u32 t = (r0 << 19);
        c = ((r0 >> 13) & 1);
        r0 = t;
    }
    /* 08107086: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x810708A | 1u;
        CALL_LEAF(object_setFlag1, 0x810708A);
        SYNC_CHECK(0x810708A, R5, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x810708A);
    }
    /* 0810708A: mov r0, #0xd */
    r0 = 0xD;
    /* 0810708C: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 0810708E: ldr r0, [r7,#oAIAttackVars_ScratchVar] */
    r0 = LD32(r7 + oAIAttackVars_ScratchVar);
    /* 08107090: tst r0, r0 */
    nz = r0 & r0;
    /* 08107092: beq locret_81070A6 */
    if (COND_EQ) {
        goto L_081070A6;
    }
    /* 08107094: bl battle_resetObjectPhaseCounter_80B8E58 */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x8107098 | 1u;
        CALL_LEAF(battle_resetObjectPhaseCounter_80B8E58, 0x8107098);
        SYNC_CHECK(0x8107098, R5, R7);
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x8107098);
    }
    /* 08107098: b locret_81070A6 */
    goto L_081070A6;
L_0810709A:;
    /* 0810709A: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 0810709C: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 0810709E: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 081070A0: bgt locret_81070A6 */
    if (COND_GT) {
        goto L_081070A6;
    }
    /* 081070A2: bl object_exitAttackState */
    {
        R0 = r0;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R5) LR = (u32)0x81070A6 | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x81070A6, R5);
        r0 = R0;
        r1 = R1;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x81070A6, 0)) {
            RET_MISMATCH(0x81070A6);
        }
    }
L_081070A6:;
    /* 081070A6: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8107050_typed(u32 a5, u32 a6, u32 a7) {
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_moveToFuturePanelStep_8107050);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_moveToFuturePanelStep_8107050(r5 = a5, r6 = a6, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r6 r7
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next aiAttack_moveToFuturePanelStep_8107050(void) {
    R0 = sub_8107050_typed(R5, R6, R7);
    return DONE;
}

/* ── ai_dispatchAttackOnHitEffect ── */
AttackStepResult_ai_attackStepDelayedHit attack_step_delayed_hit(AIAttackVars *attack_vars, bool carry_in,
                                                                 bool overflow_in);
AttackStepResult_sub_81070EC attack_step_sub_81070EC(u32 spawn_r1, u32 spawn_r2, BattleObject *obj,
                                                     AIAttackVars *attack);
void attack_arm_then_exit_step(BattleObject *object, AIAttackVars *attack);

/* Byte offsets into the on-hit effect handler table, as AttackStep holds them. */
enum { HIT_EFFECT_DELAYED_HIT = 0, HIT_EFFECT_THUNDER_STRIKE = 4, HIT_EFFECT_ARM_THEN_EXIT = 8 };

typedef struct {
    u32 value;   /* what the handler returned */
    u32 flag_nz; /* value that decides the N/Z flags */
    bool carry;
    bool overflow;
} AIAttackOnHitResult;

/* Apply the on-hit effect of the current AI attack, chosen by its attack step.
 * handler_address receives the table entry before the handler runs, so a handler that
 * does not overwrite it leaves it for the caller. ai_context is handed to the handlers;
 * only the arm-then-exit step may leave it changed. */
static AIAttackOnHitResult dispatch_attack_on_hit_effect(AIAttackVars *attack_vars, BattleObject *obj, u32 spawn_arg,
                                                         u32 *ai_context, u32 *handler_address, bool carry_in,
                                                         bool overflow_in) {
    u32 element = attack_vars->AttackStep;
    u32 handler = off_81070BC[element / sizeof(*off_81070BC)]; /* ROM table of on-hit effect handler pointers */
    AIAttackOnHitResult result = {element, element, carry_in, overflow_in};

    *handler_address = handler;

    switch (element) {
    case HIT_EFFECT_DELAYED_HIT: {
        AttackStepResult_ai_attackStepDelayedHit step = attack_step_delayed_hit(attack_vars, carry_in, overflow_in);

        result.value = step.value;
        result.flag_nz = step.flag_nz;
        result.carry = step.carry;
        result.overflow = step.overflow;
        break;
    }
    case HIT_EFFECT_THUNDER_STRIKE: {
        u32 kept_context = *ai_context;
        AttackStepResult_sub_81070EC step = attack_step_sub_81070EC(handler, spawn_arg, obj, attack_vars);
        u32 lhs = step.cmp_lhs;
        u32 rhs = step.cmp_rhs;

        *ai_context = kept_context;
        result.value = step.result;
        result.flag_nz = step.result;
        result.carry = lhs >= rhs;
        result.overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;
        break;
    }
    case HIT_EFFECT_ARM_THEN_EXIT:
        attack_arm_then_exit_step(obj, attack_vars);
        result.flag_nz = result.value;
        break;
    default: /* no handler past the end of the table */
        break;
    }
    return result;
}

/* ai_dispatchAttackOnHitEffect(r5 = battle object, r7 = AI attack vars); r1 gets the handler's
 * address unless the handler overwrites it. */
Next ai_dispatchAttackOnHitEffect(void) {
    u32 kept_r4 = R4, attack_vars = R7;
    AIAttackOnHitResult result = dispatch_attack_on_hit_effect(G(AIAttackVars, R7), G(BattleObject, R5), R2, &R6, &R1,
                                                               CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.value;
    SET_FLAGS_NZ(result.flag_nz);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    R4 = kept_r4, R7 = attack_vars; /* the original restores r7 after the handler */
    RETURN_TO_CALLER();
}

/* ── ai_attackStepDelayedHit ── */
/* ai_attackStepDelayedHit: 081070C8-081070EC THUMB, bn6f asm31.s:180449. Advances an attack's delayed-
 * hit step. Element 0 (not started): set the element to the default, clear the scratch var, and load
 * the step timer from AttackBoost2. The result is the boost. Otherwise: count the step timer down.
 * When it reaches zero or below, set the attack step. The result is the new timer, or the attack step
 * once the hit fires. The start path does no countdown, so C/V stay as the caller left them. */

AttackStepResult_ai_attackStepDelayedHit attack_step_delayed_hit(AIAttackVars *attack_vars, bool carry_in,
                                                                 bool overflow_in) {
    AttackStepResult_ai_attackStepDelayedHit res;
    u32 element = attack_vars->StepInitialized;

    if (element == 0) {
        /* Not started: enter the delayed state and arm the step timer. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->ScratchVarWord = 0;
        u32 boost = attack_vars->AttackBoost2;
        attack_vars->StepTimer = boost;

        res.value = boost;
        res.flag_nz = 0; /* from clearing the scratch var */
        res.carry = carry_in;
        res.overflow = overflow_in;
        return res;
    }

    /* Running: count the step timer down. */
    u32 timer = attack_vars->StepTimer;
    u32 remaining = timer - 1;
    attack_vars->StepTimer = remaining;

    res.carry = timer >= 1;
    res.overflow = (((timer ^ 1) & (timer ^ remaining)) >> 31) != 0;

    if ((s32)remaining > 0) {
        res.value = remaining;
        res.flag_nz = remaining;
        return res;
    }

    /* Timer expired: fire the hit. */
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    res.value = AI_ATTACK_STEP_START;
    res.flag_nz = AI_ATTACK_STEP_START;
    return res;
}

Next ai_attackStepDelayedHit(void) {
    AttackStepResult_ai_attackStepDelayedHit res =
        attack_step_delayed_hit(G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_attackThunderStrikeStep_81070EC ── */
enum {
    THUNDER_TEMP_ATTACK_Z = 0xB00,
    THUNDER_TEMP_ATTACK_PARAMS = 0xB06,
    THUNDER_COUNTER_FRAMES = 0x18,
    THUNDER_OBJECT_SPAWN_ARG3 = 0xA0000,
    THUNDER_OBJECT_SPAWN_ARG4 = 0x100300,
    STEP_TIMER_EXPIRED_RESULT = 8
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
/* generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 calls its typed function spawn_temp_attack directly (C values, no guest registers) */
static inline u32 call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_81070EC(u32 orig_r0, u32 x, u32 y, u32 z, u32 params,
                                                                         BattleObject *related_obj, u32 result_addr) {
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 result =
        spawn_temp_attack(x, y, z, params, related_obj, G(u32, result_addr), orig_r0);
    return (u32)(uintptr_t)result.object;
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline void call_object_setCounterTime_sub_81070EC(u32 value, BattleObject *obj) {
    set_counter_time(value, obj, 0);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_81070EC(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

ThunderSpawnResult spawn_thunder_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                        BattleObject *parent, u32 damage, BattleObject *relatedObject);
typedef struct {
    bool c;
    bool v;
} call_spawnThunderObjectMaybe_80c954c_result_sub_81070EC;
/* generated wrapper: spawnThunderObjectMaybe_80c954c calls its typed function spawn_thunder_object directly (C values, no guest registers) */
static inline call_spawnThunderObjectMaybe_80c954c_result_sub_81070EC call_spawnThunderObjectMaybe_80c954c_sub_81070EC(
    u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent, u32 damage,
    u32 relatedObject) {
    spawn_thunder_object(panelX, panelY, element, spawnArg3, spawnArg4, parent, damage, G(BattleObject, relatedObject));
    return (call_spawnThunderObjectMaybe_80c954c_result_sub_81070EC){false, false};
}

/* Return the result with a pair of compare operands that reproduces the given C and V flags. */
static AttackStepResult_sub_81070EC result_with_cv_sub_81070EC(u32 result, bool c, bool v) {
    AttackStepResult_sub_81070EC out;
    out.result = result;
    if (c && v) {
        out.cmp_lhs = INT32_MIN; /* most negative - 1: C set, V set */
        out.cmp_rhs = 1;
    } else if (c) {
        out.cmp_lhs = 1; /* 1 - 0: C set, V clear */
        out.cmp_rhs = 0;
    } else if (v) {
        out.cmp_lhs = INT32_MAX; /* most positive - (-1): C clear, V set */
        out.cmp_rhs = -1;
    } else {
        out.cmp_lhs = 0; /* 0 - 1: C clear, V clear */
        out.cmp_rhs = 1;
    }
    return out;
}

/* One frame of the thunder attack step of a battle object, driven by its AI attack vars. */
AttackStepResult_sub_81070EC attack_step_sub_81070EC(u32 spawn_x, u32 spawn_y, BattleObject *obj,
                                                     AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        /* First frame: switch to the attack animation, spawn the attack object and the thunder. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_DIM_ATTACK;

        /* The first argument is the animation number the spawn is entered with. */
        u32 attack_obj = call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_81070EC(
            CUR_ANIM_DIM_ATTACK, spawn_x, spawn_y, THUNDER_TEMP_ATTACK_Z, THUNDER_TEMP_ATTACK_PARAMS, obj,
            (uintptr_t)&obj->RelatedObject1Ptr);
        attack->ScratchVarWord = attack_obj;

        call_object_setCounterTime_sub_81070EC(THUNDER_COUNTER_FRAMES, obj);

        /* The thunder lands on the panel in front of the object. */
        u32 column = call_object_getFrontDirection_sub_81070EC(obj) + obj->PanelX;
        u32 row = obj->PanelY;
        u32 element_flags = attack->HitElementFlags;
        u32 damage = attack->DamageAndExtraDamage;
        call_spawnThunderObjectMaybe_80c954c_result_sub_81070EC thunder =
            call_spawnThunderObjectMaybe_80c954c_sub_81070EC(column, row, element_flags, THUNDER_OBJECT_SPAWN_ARG3,
                                                             THUNDER_OBJECT_SPAWN_ARG4, obj, damage, 0);

        attack->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        return result_with_cv_sub_81070EC(AI_ATTACK_STEP_TIMER_WAIT_STANDARD, thunder.c, thunder.v);
    }

    /* Later frames: count the step timer down. When it runs out, move on to the next step. */
    u32 timer = attack->StepTimer;
    u32 next_timer = timer - 1;
    attack->StepTimer = next_timer;

    AttackStepResult_sub_81070EC out;
    if ((s32)next_timer > 0) {
        out.result = next_timer;
    } else {
        attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        out.result = STEP_TIMER_EXPIRED_RESULT;
    }
    out.cmp_lhs = timer;
    out.cmp_rhs = 1;
    return out;
}

/* r4, r6 and r7 are preserved. */
Next ai_attackThunderStrikeStep_81070EC(void) {
    /* The generated wrappers overwrite r4, r6 and r7 with their arguments, so save the entry values. */
    u32 keep_r4 = R4, keep_r6 = R6, keep_r7 = R7;
    AttackStepResult_sub_81070EC step = attack_step_sub_81070EC(R1, R2, G(BattleObject, R5), G(AIAttackVars, R7));
    /* Restore the preserved registers, as the original's pop does. */
    R4 = keep_r4, R6 = keep_r6, R7 = keep_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackArmThenExitStep_8107156 ── */
void reset_battle_object_phase(BattleObject *battle_object);
/* Last step of an attack: let the object the attack made run out, wait for the duration of the attack, and leave the
 * attack state. */
void attack_arm_then_exit_step(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attack->StepTimer = attack->AttackDuration;
        reset_battle_object_phase(attack->ScratchObject);
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        exit_attack_state_object_exitAttackState(object);
    }
}

/* ai_attackArmThenExitStep_8107156(r5 = battle object, r7 = attack vars) */
Next ai_attackArmThenExitStep_8107156(void) {
    attack_arm_then_exit_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}
