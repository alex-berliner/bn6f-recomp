/*
 * battle/enemies/circusman_ai.c
 * The AI of CircusMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchScriptStateStep_80FE8C4 ── */
/* CircusMan AI step handler, implemented in its own part. */
void circus_man_advance_attack(BattleObject *battleObj_addr, AIState *aiState, AIAttackVars *r7Arg);

/* Offsets of the script jump table, in bytes. */
enum { STEP_ADVANCE_ATTACK = 0 };

/* AI data block of a battle object, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x80];
    u8 State[0x20]; /* holds the AIState */
    u8 ScriptData;  /* start of the AI script's own data */
} DispatchAiData;

/* Find the battle object's AI state and run the handler its script ID selects. */
static void run_ai_script_sub_80FE8C4(BattleObject *battle_obj) {
    DispatchAiData *ai_data = (DispatchAiData *)battle_obj->AIDataPtr;
    AIState *ai_state = (AIState *)ai_data->State;

    switch (ai_state->ScriptId) {
    case STEP_ADVANCE_ATTACK:
        circus_man_advance_attack(battle_obj, ai_state, (AIAttackVars *)&ai_data->ScriptData);
        break;
    default: /* past the end of the table: not a valid script ID */
        break;
    }
}

Next ai_dispatchScriptStateStep_80FE8C4(void) {
    u32 saved_r6 = R6, saved_r7 = R7, saved_r5 = R5;
    DispatchAiData *ai_data = (DispatchAiData *)G(BattleObject, R5)->AIDataPtr;
    /* The handler's inner code expects the script ID, its own address, the AI state and the script data. */
    R0 = STEP_ADVANCE_ATTACK, R1 = off_80FE8E0[0];
    R6 = (uintptr_t)ai_data->State, R7 = (uintptr_t)&ai_data->ScriptData;
    run_ai_script_sub_80FE8C4(G(BattleObject, R5));
    R6 = saved_r6, R7 = saved_r7;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── aiCircusMan_advanceAttackSequence_80FE8E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_sub_80FE8E4(void) {
    return step_positive_rng().value;
}

u32 init_ai_attack_vars_sub_80FEB64(BattleObject *object, AIAttackVars *vars);

void init_circus_man_attack(BattleObject *object, AIAttackVars *attack_vars, u32 incoming_difficulty);

u32 init_attack_state(BattleObject *battleObj, AIAttackVars *attackVars, u32 incomingDifficulty);

enum {
    ATTACKS_PER_SEQUENCE = 5,                                      /* attack counter value that ends the sequence */
    RNG_ROLL_MASK_aiCircusMan_advanceAttackSequence_80FE8E4 = 0xF, /* each roll is 0..15 */
    ATTACK_COUNT_ROLL_LIMIT = 14,                                  /* rolls below this count up the attack counter */
    STEP_COUNT_ROLL_LIMIT = 8                                      /* rolls below this count up the step counter */
};

/* Flip bit 0 of a 32-bit ExtraVars word. */
static void toggle_flag_bit0(u32 *addr) {
    *addr = *addr ^ 1;
}

/* Advance CircusMan's attack sequence and start the next attack routine.
 * The attack variables block is passed on to whichever routine is started. */
void circus_man_advance_attack(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars) {
    u32 attackCounter = aiState->AttackCounter;

    if (attackCounter >= ATTACKS_PER_SEQUENCE) {
        /* Attack sequence finished: reset it and start the next attack. */
        aiState->AttackCounter = 0;
        toggle_flag_bit0(&battleObj->ExtraWord70);
        init_attack_state(battleObj, attackVars, 0);
        return;
    }

    /* Roll for whether this attack counts toward the sequence. */
    u32 roll = call_GetPositiveSignedRNG_sub_80FE8E4();
    if ((roll & RNG_ROLL_MASK_aiCircusMan_advanceAttackSequence_80FE8E4) < ATTACK_COUNT_ROLL_LIMIT) {
        aiState->AttackCounter = aiState->AttackCounter + 1;
    }

    if (aiState->StepCounter >= 1) {
        /* A step is pending: reset it and run the step routine. */
        aiState->StepCounter = 0;
        toggle_flag_bit0(&battleObj->ExtraWord6c);
        init_ai_attack_vars_sub_80FEB64(battleObj, attackVars);
        return;
    }

    /* No step pending: roll again for whether to count up the step counter. */
    roll = call_GetPositiveSignedRNG_sub_80FE8E4();
    if ((roll & RNG_ROLL_MASK_aiCircusMan_advanceAttackSequence_80FE8E4) < STEP_COUNT_ROLL_LIMIT) {
        aiState->StepCounter = aiState->StepCounter + 1;
    }

    toggle_flag_bit0(&battleObj->ExtraWord68);
    init_circus_man_attack(battleObj, attackVars, 0);
}

/* aiCircusMan_advanceAttackSequence_80FE8E4: r5 = battle object, r6 = AI state, r7 = attack variables. */
Next aiCircusMan_advanceAttackSequence_80FE8E4(void) {
    u32 saved_r5 = R5;
    circus_man_advance_attack(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_endRelatedAnimsThenContinue_80FE950 ── */
void battle_end_related_object_anims(BattleObject *obj);
collision_setup_result_sub_80FE958 refresh_object_collision(BattleObject *object, u32 *collision_addr);

/* End the animations of the objects tied to this one, then claim its status slot and refresh its collision data.
 * battleObject_endRelatedAnimsThenContinue_80FE950(r5 = battle object) -> r1, r3 */
Next battleObject_endRelatedAnimsThenContinue_80FE950(void) {
    battle_end_related_object_anims(G(BattleObject, R5));
    R1 = refresh_object_collision(G(BattleObject, R5), &R3).disabler_high;
    RETURN_TO_CALLER();
}

/* ── battle_claimStatusSlotAndSetCollision_80FE958 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    SETUP_CLEARED_OBJECT_FLAG_battle_claimStatusSlotAndSetCollision_80FE958 =
        0x40,                        /* ObjectFlags1 bit dropped before the setup */
    SETUP_SELF_COLLISION_TYPE = 1,   /* collision type table argument for the object itself */
    SETUP_TARGET_COLLISION_TYPE = 2, /* collision type table argument for its targets */
    SETUP_HIT_MODIFIER_BASE_battle_claimStatusSlotAndSetCollision_80FE958 = 3,
    SETUP_COLLISION_REGION = 1
};

/* Shared body of battle_claimStatusSlotAndSetCollision_80FE958 and loc_80FE95A. For the battle object:
 * clears flag 0x40, claims its status-list slot, refreshes its collision data
 * and collision region, then copies the damage-counter disabler into the
 * collision record: the low halfword becomes SelfDamage and the low byte
 * becomes StaminaDamageCounterDisabler. */
/* collision_addr is set from the last update_collision_data call. */
collision_setup_result_sub_80FE958 refresh_object_collision(BattleObject *object, u32 *collision_addr) {
    collision_setup_result_sub_80FE958 out;
    u32 disabler;
    CollisionData *collision;

    clear_object_flags(SETUP_CLEARED_OBJECT_FLAG_battle_claimStatusSlotAndSetCollision_80FE958, object);
    claim_status_slot(0, 0, object);
    *collision_addr =
        refresh_collision_data(object, SETUP_HIT_MODIFIER_BASE_battle_claimStatusSlotAndSetCollision_80FE958,
                               SETUP_SELF_COLLISION_TYPE, SETUP_TARGET_COLLISION_TYPE)
            .self_damage.collision_addr;
    set_collision_region_object_setCollisionRegion(object, SETUP_COLLISION_REGION);

    disabler = object->DamageAndStaminaDamageCounterDisabler;
    collision = object->CollisionDataPtr;
    collision->SelfDamage = disabler & 0xFFFF;
    collision->StaminaDamageCounterDisabler = disabler & 0xFF;

    out.self_damage = disabler & 0xFFFF;
    out.disabler_high = disabler >> 16;
    out.collision = collision;
    return out;
}

/* battle_claimStatusSlotAndSetCollision_80FE958: the head is only the push {lr} frame, which
 * RETURN_TO_CALLER covers. */
Next battle_claimStatusSlotAndSetCollision_80FE958(void) {
    collision_setup_result_sub_80FE958 res = refresh_object_collision(G(BattleObject, R5), &R3);
    R1 = res.disabler_high;
    RETURN_TO_CALLER();
}

/* loc_80FE95A: entered after the caller's push {lr}, so the adapter pops that frame. */
Next loc_80FE95A(void) {
    collision_setup_result_sub_80FE958 res = refresh_object_collision(G(BattleObject, R5), &R3);
    R0 = res.self_damage;
    R1 = res.disabler_high;
    R2 = (uintptr_t)res.collision;
    SET_FLAGS_NZ(res.disabler_high);
    RETURN_POP_FRAME(0);
}

/* ── ai_getTierByteAddWord64Times32_80FE98A ── */
/*
 * ai_getTierByteAddWord64Times32_80FE98A: Proposed name: ai_scaleByDifficultyTier_80FE98A. Computes a difficulty scaled value by reading
 * two tier table entries and combining them with a per-object field at offset 0x64.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080FE98A-080FE9B0
 * THUMB, bn6f asm31.s:163292). Contract: inputs r5 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80FE98A_typed) */
static Next L_ai_getTierByteAddWord64Times32_80FE98A(void) {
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR;
    /* 080FE98A: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080FE98C: ldr r0, off_80FE9A4 // =byte_80FE9A8 */
    r0 = A_byte_80FE9A8;
    /* 080FE98E: bl ai_getTableByteByDifficultyTier_800FE28 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x80FE992 | 1u;
        CALL_LEAF(ai_getTableByteByDifficultyTier_800FE28, 0x80FE992);
        SYNC_CHECK(0x80FE992, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FE992);
    }
    /* 080FE992: mov r4, r0 */
    r4 = r0;
    /* 080FE994: ldr r0, off_80FE9A4 // =byte_80FE9A8 */
    r0 = A_byte_80FE9A8;
    /* 080FE996: add r0, #4 */
    r0 = r0 + 4;
    /* 080FE998: bl ai_getTableByteByDifficultyTier_800FE28 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x80FE99C | 1u;
        CALL_LEAF(ai_getTableByteByDifficultyTier_800FE28, 0x80FE99C);
        SYNC_CHECK(0x80FE99C, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FE99C);
    }
    /* 080FE99C: ldr r1, [r5,#0x64] */
    r1 = LD32(r5 + 0x64);
    /* 080FE99E: mul r0, r1 */
    r0 = r0 * r1;
    /* 080FE9A0: add r0, r0, r4 */
    r0 = r0 + r4;
    /* 080FE9A2: pop {r4,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80FE98A_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_ai_getTierByteAddWord64Times32_80FE98A);
    LR = return_address;
    return R0;
}

/*
 * ai_getTierByteAddWord64Times32_80FE98A(r5 = a5) -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_getTierByteAddWord64Times32_80FE98A(void) {
    R0 = sub_80FE98A_typed(R5);
    return DONE;
}

/* ── ai_circusManPickAttackOffset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

#define CIRCUSMAN_AI_TIER_COUNT      4
#define CIRCUSMAN_EXTRA_ATTACK_DELTA 0x3C
#define CIRCUSMAN_FLAG_MASK          0xA000

/* Picks the attack offset for CircusMan's AI from a base and a step byte chosen by difficulty tier. */
u32 circusman_pick_attack_offset(BattleObject *object) {
    /* The table holds one base byte per tier, followed by one step byte per tier. */
    u8 *table = byte_80FE9DC;
    u32 base = call_sub_800FE28(table, object);
    u32 step = call_sub_800FE28(&table[CIRCUSMAN_AI_TIER_COUNT], object);
    u32 offset = base + step * object->ExtraWord68;

    /* Either state flag selects the alternate attack group. */
    if (call_object_getFlag(object) & CIRCUSMAN_FLAG_MASK) {
        offset += CIRCUSMAN_EXTRA_ATTACK_DELTA;
    }

    return offset;
}

/* ai_circusManPickAttackOffset(r5 = battle object) -> r0 */
Next ai_circusManPickAttackOffset(void) {
    R0 = circusman_pick_attack_offset(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getCircusManAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getCircusManAttackParams(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* The table holds one row per attack parameter, with one byte per AI difficulty tier. */
enum { CIRCUS_MAN_AI_TIER_COUNT = 4 };

/* Look up CircusMan's two attack parameters by AI difficulty tier. */
CircusManAttackParams get_circus_man_attack_params(BattleObject *battleObject) {
    CircusManAttackParams params;
    params.first = call_sub_800FE28_ai_getCircusManAttackParams(byte_80FEA00, battleObject);
    params.second = call_sub_800FE28_ai_getCircusManAttackParams(&byte_80FEA00[CIRCUS_MAN_AI_TIER_COUNT], battleObject);
    return params;
}

Next ai_getCircusManAttackParams(void) {
    CircusManAttackParams params = get_circus_man_attack_params(G(BattleObject, R5));
    R0 = params.first;
    R1 = params.second;
    RETURN_TO_CALLER();
}

/* ── aiCircusMan_getTierValueWithFlagBonus_80FEA08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FEA08(u8 *valuesByTier, u32 tier_source) {
    return read_ai_tier_byte(valuesByTier, G(BattleObject, tier_source));
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80FEA08(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

enum { CIRCUSMAN_AI_TIER_COUNT_sub_80FEA08 = 4, CIRCUSMAN_BONUS_FLAG_MASK = 0xA000, CIRCUSMAN_FLAG_BONUS = 60 };

/* The base values and per-count increments occupy consecutive tier tables. */
static u32 circusman_tier_value(BattleObject *obj, u32 *object_addr) {
    u32 tier_source = (uintptr_t)obj;
    u32 base = call_sub_800FE28_sub_80FEA08(byte_80FEA34, tier_source);
    u32 increment = call_sub_800FE28_sub_80FEA08(&byte_80FEA34[CIRCUSMAN_AI_TIER_COUNT_sub_80FEA08], tier_source);
    u32 total = base + increment * obj->ExtraWord6c;

    if (call_object_getFlag_sub_80FEA08(obj) & CIRCUSMAN_BONUS_FLAG_MASK) {
        total += CIRCUSMAN_FLAG_BONUS;
    }

    *object_addr = tier_source;
    return total;
}

u32 sub_80FEA08_compute(BattleObject *obj) {
    u32 object_addr;
    return circusman_tier_value(obj, &object_addr);
}

/* aiCircusMan_getTierValueWithFlagBonus_80FEA08(r5 = battle object) -> r0 = tier value, r5 = battle object */
Next aiCircusMan_getTierValueWithFlagBonus_80FEA08(void) {
    u32 object_addr;
    R0 = circusman_tier_value(G(BattleObject, R5), &object_addr);
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── ai_circusManReadDifficultyTriple_80FEA3C ── */
enum {
    TIER_ROW_SIZE = 4,    /* bytes between two rows of the table, one byte per difficulty tier */
    TIER_TRIPLE_COUNT = 3 /* number of rows fetched together */
};

u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* Three related values live as consecutive rows of a small per-tier table.
 * Fetches this AI's difficulty-tier entry from rows 0, 1 and 2, in order. */
TierTriple fetch_table_triple(const u8 *tierTable, BattleObject *tierSource) {
    TierTriple triple;
    for (u32 row = 0; row < TIER_TRIPLE_COUNT; row++) {
        triple.values[row] = read_ai_tier_byte(&tierTable[row * TIER_ROW_SIZE], tierSource);
    }
    return triple;
}

/* ai_circusManReadDifficultyTriple_80FEA3C: tier source (the AI's object) -> three values returned in the output registers */
Next ai_circusManReadDifficultyTriple_80FEA3C(void) {
    TierTriple triple = fetch_table_triple(G(u8, A_byte_80FEA68), G(BattleObject, R5));
    R0 = triple.values[0];
    R1 = triple.values[1];
    R2 = triple.values[2];
    RETURN_TO_CALLER();
}

/* ── ai_circusmanCalcAttackParam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_circusmanCalcAttackParam(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_circusmanCalcAttackParam(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

#define ATTACK_PARAM_TABLE     byte_80FEAA0
#define ATTACK_TIERS_PER_TABLE 4
#define ATTACK_BONUS_FLAG_MASK 0xA000u
#define ATTACK_BONUS_AMOUNT    60u

/* CircusMan's base value and multiplier each have a difficulty-tier table. */
u32 circusman_attack_param(BattleObject *object) {
    u32 base = call_sub_800FE28_ai_circusmanCalcAttackParam(ATTACK_PARAM_TABLE, object);
    /* The multiplier table follows the base table. */
    u32 multiplier = call_sub_800FE28_ai_circusmanCalcAttackParam(&ATTACK_PARAM_TABLE[ATTACK_TIERS_PER_TABLE], object);
    u32 total = base + multiplier * object->ExtraWord68;

    /* Either matching collision flag grants the flat bonus. */
    if (call_object_getFlag_ai_circusmanCalcAttackParam(object) & ATTACK_BONUS_FLAG_MASK) {
        total += ATTACK_BONUS_AMOUNT;
    }

    return total;
}

/* ai_circusmanCalcAttackParam: r5 = object -> r0 = attack parameter */
Next ai_circusmanCalcAttackParam(void) {
    R0 = circusman_attack_param(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierByteAllSixes_80FEAA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* ai_getTableByteByDifficultyTier_800FE28 result: the tier table byte, and a second result this part ignores */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FEAA8(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Run ai_getTableByteByDifficultyTier_800FE28 for the object with this function's constant table
 * (dword_80FEAB8: four bytes, all 6) and return its result. */
u32 lookup_with_all_sixes_table(BattleObject *obj) {
    return call_sub_800FE28_sub_80FEAA8(dword_80FEAB8, obj);
}

/* ai_getTierByteAllSixes_80FEAA8(r5 = object) -> r0 */
Next ai_getTierByteAllSixes_80FEAA8(void) {
    R0 = lookup_with_all_sixes_table(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getAttackInterval ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);

/* Frames an AI waits between attacks: a halfword table indexed by the AI difficulty tier
 * (the table holds 180, 240, 300, 360). obj is the address of the AI's battle object. */
u32 get_attack_interval(BattleObject *obj) {
    /* The incoming difficulty is only carried through to a result that is not used here. */
    u32 difficultyTier = get_ai_difficulty_tier(obj, 0).tier;
    return byte_80FEAD0[difficultyTier];
}

/* ai_getAttackInterval(r5 = battle object) -> r0 = attack interval */
Next ai_getAttackInterval(void) {
    R0 = get_attack_interval(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_circusmanGetAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_circusmanGetAttackParams(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* The two attack parameters CircusMan's AI picks from its tables. */

/* Each of CircusMan's two attack tables has this many entries. */
enum { CIRCUSMAN_ATTACK_TABLE_ENTRIES = 4 };

/* Look up both of CircusMan's attack parameters. byte_80FEAF4 holds two
 * 4-entry tables back to back; ai_getTableByteByDifficultyTier_800FE28 picks the entry that applies to
 * the battle object at `obj` from each one. */
CircusmanAttackParams circusman_get_attack_params(BattleObject *obj) {
    CircusmanAttackParams params;

    params.first = call_sub_800FE28_ai_circusmanGetAttackParams(byte_80FEAF4, obj);
    params.second = call_sub_800FE28_ai_circusmanGetAttackParams(&byte_80FEAF4[CIRCUSMAN_ATTACK_TABLE_ENTRIES], obj);
    return params;
}

/* ai_circusmanGetAttackParams(r5 = battle object) -> r0, r1 */
Next ai_circusmanGetAttackParams(void) {
    CircusmanAttackParams params = circusman_get_attack_params(G(BattleObject, R5));
    R0 = params.first;
    R1 = params.second;
    RETURN_TO_CALLER();
}

/* ── aiCircusMan_unusedStartAttack9_80FEAFC ── */
/*
 * aiCircusMan_unusedStartAttack9_80FEAFC: Proposed name: aiAttack_beginAttackOnOpponent_80FEAFC. Starts an AI attack aimed at the opposing
 * player, choosing the target panel with the CircusMan picker and setting the attack action to 9.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080FEAFC-080FEB20
 * THUMB, bn6f asm31.s:163516). Contract: inputs r5 r7 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80FEAFC_typed) */
static Next L_aiCircusMan_unusedStartAttack9_80FEAFC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR;
    /* 080FEAFC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080FEAFE: ldr r0, off_80FEC84 // =sub_80FF528+1 */
    r0 = (A_sub_80FF528 + 1);
    /* 080FEB00: str r0, [r7,#0x28] */
    ST32(r7 + 0x28, r0);
    /* 080FEB02: bl ai_getTierByteAddWord64Times32_80FE98A */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80FEB06 | 1u;
        CALL_LEAF(ai_getTierByteAddWord64Times32_80FE98A, 0x80FEB06);
        SYNC_CHECK(0x80FEB06, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FEB06);
    }
    /* 080FEB06: strh r0, [r7,#0x18] */
    ST16(r7 + 0x18, r0);
    /* 080FEB08: ldr r0, [r5,#0x64] */
    r0 = LD32(r5 + 0x64);
    /* 080FEB0A: strb r0, [r7,#0xc] */
    ST8(r7 + 0xC, r0);
    /* 080FEB0C: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 080FEB0E: mov r1, #1 */
    r1 = 1;
    /* 080FEB10: eor r0, r1 */
    r0 = r0 ^ r1;
    /* 080FEB12: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80FEB16 | 1u;
        CALL_LEAF(battle_findPlayer, 0x80FEB16);
        SYNC_CHECK(0x80FEB16, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FEB16);
    }
    /* 080FEB16: str r0, [r7,#0x2c] */
    ST32(r7 + 0x2C, r0);
    /* 080FEB18: mov r0, #9 */
    r0 = 9;
    /* 080FEB1A: bl object_setAttack4 */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80FEB1E | 1u;
        CALL_DIRECT(object_setAttack4);
        SYNC_CHECK(0x80FEB1E, R5, R7);
        lr = LR;
        RET_ASSERT(0x80FEB1E);
    }
    /* 080FEB1E: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_80FEAFC_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiCircusMan_unusedStartAttack9_80FEAFC);
    LR = return_address;
}

/*
 * aiCircusMan_unusedStartAttack9_80FEAFC(r5 = a5, r7 = a7) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiCircusMan_unusedStartAttack9_80FEAFC(void) {
    sub_80FEAFC_typed(R5, R7);
    return DONE;
}

/* ── ai_circusManAttackInit ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
void ai_circusManLoadAttackParams_typed(u32 attackId, BattleObject *battleObject);
u32 circusman_pick_attack_offset(BattleObject *object);
CircusManAttackParams get_circus_man_attack_params(BattleObject *battleObject);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    CIRCUSMAN_ATTACK_ACTION = 10 /* action state entered to run the attack */
};

/* Set up CircusMan's AI attack state for the battle object `object`: difficulty
 * tier, panel-choose callback, attack parameters and timing, and the opposing
 * player as target; then enter the attack action. */
void init_circus_man_attack(BattleObject *object, AIAttackVars *attack_vars, u32 incoming_difficulty) {
    attack_vars->AttackVariant = get_ai_difficulty_tier(object, incoming_difficulty).tier;
    attack_vars->HitElementFlags = 0;
    /* Thumb address of the panel-choose callback */
    attack_vars->PanelChooseCallback = A_ai_circusManPickRandomColumnPanel_80FF614 + 1;

    ai_circusManLoadAttackParams_typed(0, object);
    attack_vars->AttackDuration = circusman_pick_attack_offset(object);

    CircusManAttackParams attack_params = get_circus_man_attack_params(object);
    attack_vars->AttackBoost2 = attack_params.first;
    attack_vars->TimerOrCycles = attack_params.second;

    /* Addresses of two work words inside the battle object */
    attack_vars->ScratchVarWord = (uintptr_t)&object->ExtraWord74;
    attack_vars->AiAttackParamWord = (uintptr_t)&object->ExtraWord78;

    /* Target the opposing side: flip the alliance bit */
    attack_vars->TargetObjectPtr = find_player_actor(object->Alliance ^ 1).actor;

    set_attack_zero(CIRCUSMAN_ATTACK_ACTION, object);
}

Next ai_circusManAttackInit(void) {
    u32 object = R5;
    init_circus_man_attack(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    /* entering the attack action leaves zero here (the cleared attack slot value) */
    /* the original ends with the attack vars address here */
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiCircusMan_setupStepAttackVars_80FEB64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
/* generated wrapper: battle_getAiDifficultyTier_800FE36 calls its typed function get_ai_difficulty_tier directly (C values, no guest registers) */
static inline u32 call_battle_getAiDifficultyTier_800FE36_aiCircusMan_setupStepAttackVars_80FEB64(
    BattleObject *battleObject) {
    return get_ai_difficulty_tier(battleObject, 0).tier;
}

u32 circ_load_attack_params(u32 attackId, BattleObject *battleObject);
/* generated wrapper: ai_circusManLoadAttackParams calls its typed function circ_load_attack_params directly (C values, no guest registers) */
static inline u32 call_ai_circusManLoadAttackParams_aiCircusMan_setupStepAttackVars_80FEB64(
    u32 attackId, BattleObject *battleObject) {
    return circ_load_attack_params(attackId, battleObject);
}

u32 sub_80FEA08_compute(BattleObject *obj);
/* generated wrapper: aiCircusMan_getTierValueWithFlagBonus_80FEA08 calls its typed function sub_80FEA08_compute directly (C values, no guest registers) */
static inline u32 call_sub_80FEA08(BattleObject *obj) {
    return sub_80FEA08_compute(obj);
}

TierTriple fetch_table_triple(const u8 *tierTable, BattleObject *tierSource);
PlayerSearch search_player_actor(u32 alliance, u32 version);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    TIER_BOOST = 0, /* places in a tier's row of circusManTierTriples */
    TIER_TIMER = 1,
    TIER_SUB_STEP = 2,
    CIRCUSMAN_SETUP_ATTACK_ID = 1,      /* attack whose parameters are loaded at setup */
    CIRCUSMAN_ATTACK_ACTION_STATE = 0xB /* action state the object enters to attack */
};

/* Sets up the AI attack variables for a battle object: difficulty tier, the panel-choose callback,
 * attack duration and boost values, the timer and sub-step, and the target object on the opposing
 * side. */
u32 init_ai_attack_vars_sub_80FEB64(BattleObject *object, AIAttackVars *vars) {
    u8 difficulty_tier = call_battle_getAiDifficultyTier_800FE36_aiCircusMan_setupStepAttackVars_80FEB64(object);
    vars->AttackVariant = difficulty_tier;
    vars->HitElementFlags = 0;
    vars->PanelChooseCallback = A_ai_circusManPickRandomColumnPanel_80FF614 + 1;

    u32 attack_params =
        call_ai_circusManLoadAttackParams_aiCircusMan_setupStepAttackVars_80FEB64(CIRCUSMAN_SETUP_ATTACK_ID, object);

    vars->AttackDuration = call_sub_80FEA08(object);

    /* ROM table of per-tier values: boost, timer and sub-step. */
    TierTriple tier_values = fetch_table_triple(circusManTierTriples, object);
    vars->AttackBoost2 = tier_values.values[TIER_BOOST];
    vars->TimerOrCycles = tier_values.values[TIER_TIMER];
    vars->SubStepIndex = tier_values.values[TIER_SUB_STEP];

    /* Target the player on the opposing side. */
    u8 alliance = object->Alliance;
    u32 opposing_alliance = alliance ^ 1;
    PlayerSearch search = search_player_actor(opposing_alliance, tier_values.values[TIER_SUB_STEP]);
    vars->TargetObjectPtr = search.found.actor;

    set_attack_zero(CIRCUSMAN_ATTACK_ACTION_STATE, object);

    return attack_params;
}

/* aiCircusMan_setupStepAttackVars_80FEB64: r5 = battle object, r7 = AI attack vars. */
Next aiCircusMan_setupStepAttackVars_80FEB64(void) {
    init_ai_attack_vars_sub_80FEB64(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_circusmanInitAttackState ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 circ_load_attack_params(u32 attackId, BattleObject *battleObject);
u32 circusman_attack_param(BattleObject *object);
u32 lookup_with_all_sixes_table(BattleObject *obj);
u32 get_attack_interval(BattleObject *obj);
CircusmanAttackParams circusman_get_attack_params(BattleObject *obj);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    INIT_ATTACK_PARAMS_ID = 2,    /* which CircusMan attack's damage and attack id to load */
    ATTACK_SEQUENCE_ACTION = 0xC, /* action the object enters once the attack is set up */
};

/* ai_circusmanInitAttackState: 080FEB9E-080FEBE4 THUMB, bn6f asm31.s:161717
 * Fills the attack-state fields of the AI vars block for one circus-man battle object,
 * targets the opposing player and starts the attack action.
 * Returns the value left by loading the attack parameters. */
u32 init_attack_state(BattleObject *battleObj, AIAttackVars *attackVars, u32 incomingDifficulty) {
    u32 loadResult;
    u32 opposingAlliance;
    CircusmanAttackParams timing;

    /* Difficulty tier and a cleared init flag */
    attackVars->AttackVariant = get_ai_difficulty_tier(battleObj, incomingDifficulty).tier;
    attackVars->HitElementFlags = 0;

    loadResult = circ_load_attack_params(INIT_ATTACK_PARAMS_ID, battleObj);

    /* Attack duration, boost and interval */
    attackVars->AttackDuration = circusman_attack_param(battleObj);
    attackVars->AttackBoost2 = lookup_with_all_sixes_table(battleObj);
    attackVars->ScratchVarWord = get_attack_interval(battleObj);

    /* Timer/cycle count and sub-step index */
    timing = circusman_get_attack_params(battleObj);
    attackVars->TimerOrCycles = timing.first;
    attackVars->SubStepIndex = timing.second;

    /* Pointer to this object's attack param block */
    attackVars->AiAttackParamWord = (uintptr_t)&battleObj->ExtraWord7c;

    /* Target is the first player on the opposing side (alliance flipped) */
    opposingAlliance = battleObj->Alliance ^ 1;
    attackVars->TargetObjectPtr = find_player_actor(opposingAlliance).actor;

    set_attack_zero(ATTACK_SEQUENCE_ACTION, battleObj);

    return loadResult;
}

Next ai_circusmanInitAttackState(void) {
    u32 incomingDifficulty = R2;
    init_attack_state(G(BattleObject, R5), G(AIAttackVars, R7), incomingDifficulty);
    RETURN_TO_CALLER();
}

/* ── ai_circusManLoadAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12(u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

/* CircusMan AI: read the version-dependent damage and extra-damage values for a
 * custom attack, pack them as one 32-bit pair and store them into this object's
 * AI attack variables. */

enum {
    ATTACK_TABLE_ENTRY_SIZE = 8 /* bytes per attack in the damage tables */
};

/* The attack's value in the given table for this object's AI version. */
static u32 circ_attack_value(u32 attackId, u32 baseTable, BattleObject *battleObject) {
    return call_battle_aiGetVersionedTableEntry_800FE12(attackId * ATTACK_TABLE_ENTRY_SIZE + baseTable, battleObject);
}

/* This object's AI attack variables. */
static AIAttackVars *circ_attack_vars(BattleObject *battleObject) {
    return (AIAttackVars *)battleObject->AIDataPtr->AttackVars;
}

/* Damage goes in the low halfword, extra damage in the high halfword. */
void ai_circusManLoadAttackParams_typed(u32 attackId, BattleObject *battleObject) {
    u32 damage = circ_attack_value(attackId, A_byte_80FEC44, battleObject);
    u32 extraDamage = circ_attack_value(attackId, A_byte_80FEC68, battleObject);

    circ_attack_vars(battleObject)->DamageAndExtraDamage = damage | (extraDamage << 16);
}

/* Loads the attack's parameters and returns the address of the AI attack variables. */
u32 circ_load_attack_params(u32 attackId, BattleObject *battleObject) {
    ai_circusManLoadAttackParams_typed(attackId, battleObject);
    return (uintptr_t)circ_attack_vars(battleObject);
}

Next ai_circusManLoadAttackParams(void) {
    circ_load_attack_params(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_attackRunCurrentHitStep_80FEC90 ── */
/*
 * ai_attackRunCurrentHitStep_80FEC90: Proposed name: ai_attackRunCurrentHitStep_80FEC90. Runs the AI attack
 * step handler that matches the current hit element. It loads the hit element byte from the attack vars,
 * indexes a four-entry table of step functions, and calls the chosen one.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080FEC90-080FECB4 THUMB, bn6f asm31.s:163711). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackRunCurrentHitStep_80FEC90_typed) */
static Next L_ai_attackRunCurrentHitStep_80FEC90(void) {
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
L_080FEC90:;
    /* 080FEC90: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 080FEC92: ldr r1, off_80FECA0 // =off_80FECA4 */
    r1 = A_off_80FECA4;
    /* 080FEC94: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 080FEC96: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080FEC98: mov lr, pc */
    lr = 0x80FEC9C;
    /* 080FEC9A: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80FEC9C, 0)) {
            RET_MISMATCH(0x80FEC9C);
        }
    }
    /* 080FEC9C: pop {r7,pc} */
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
static u32 ai_attackRunCurrentHitStep_80FEC90_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9,
                                                    u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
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
    run(L_ai_attackRunCurrentHitStep_80FEC90);
    LR = return_address;
    return R0;
}

/*
 * ai_attackRunCurrentHitStep_80FEC90(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9,
 * r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_attackRunCurrentHitStep_80FEC90(void) {
    R0 = ai_attackRunCurrentHitStep_80FEC90_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── ai_attackPanelApproach ── */
/*
 * ai_attackPanelApproach: AI attack step: pick a target panel via a callback, reserve it, set anim 4 and
 * CANNOT_SLIDE flag, lift off the current panel, then on StepTimer expiry transition to AttackStep=4; aborts
 * (AttackDuration=0x3C, AttackStep=0xC) if unmovable or panel pick fails.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080FECB4-080FED28 THUMB, bn6f asm31.s:163735). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackPanelApproach_typed) */
static Next L_ai_attackPanelApproach(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        LR = lr;                                                                                                       \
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
L_080FECB4:;
    /* 080FECB4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080FECB6: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080FECB8: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080FECFA;
    }
    /* 080FECBA: bne loc_80FECFA */
    /* 080FECBC: mov r0, #4 */
    r0 = 4;
    /* 080FECBE: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 080FECC0: bl object_canMove */
    {
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x80FECC4 | 1u;
        CALL_LEAF(object_canMove, 0x80FECC4);
        SYNC_CHECK(0x80FECC4, R2, R3, R5, R7);
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80FECC4);
    }
    /* 080FECC4: beq loc_80FED08 */
    if (COND_EQ) {
        goto L_080FED08;
    }
    /* 080FECC6: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080FECC8: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 080FECCA: ldr r1, off_80FED14 // =byte_80FED18 */
    r1 = A_byte_80FED18;
    /* 080FECCC: add r0, r0, r1 */
    r0 = ADDS(r0, r1);
    nz = r0;
    /* 080FECCE: ldr r2, [r0] */
    r2 = LD32(r0);
    /* 080FECD0: ldr r3, [r0,#4] */
    r3 = LD32(r0 + 4);
    /* 080FECD2: ldr r0, [r7,#oAIAttackVars_TargetObjectPtr] */
    r0 = LD32(r7 + oAIAttackVars_TargetObjectPtr);
    /* 080FECD4: ldr r1, [r7,#oAIAttackVars_PanelChooseCallback] */
    r1 = LD32(r7 + oAIAttackVars_PanelChooseCallback);
    /* 080FECD6: mov lr, pc */
    lr = 0x80FECDA;
    /* 080FECD8: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        LR = lr;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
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
        if (__builtin_expect(cpu.ret != (u32)0x80FECDA, 0)) {
            RET_MISMATCH(0x80FECDA);
        }
    }
    /* 080FECDA: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080FED08;
    }
    /* 080FECDC: beq loc_80FED08 */
    /* 080FECDE: strb r0, [r5,#oBattleObject_FuturePanelX] */
    ST8(r5 + oBattleObject_FuturePanelX, r0);
    /* 080FECE0: strb r1, [r5,#oBattleObject_FuturePanelY] */
    ST8(r5 + oBattleObject_FuturePanelY, r1);
    /* 080FECE2: bl object_reservePanel */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80FECE6 | 1u;
        CALL_LEAF(object_reservePanel, 0x80FECE6);
        SYNC_CHECK(0x80FECE6, R5, R7);
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80FECE6);
    }
    /* 080FECE6: mov r0, #4 */
    r0 = 4;
    /* 080FECE8: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080FECEA: mov r0, #OBJECT_FLAGS_CANNOT_SLIDE */
    r0 = OBJECT_FLAGS_CANNOT_SLIDE;
    /* 080FECEC: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R5, R7) LR = (u32)0x80FECF0 | 1u;
        CALL_LEAF(object_setFlag1, 0x80FECF0);
        SYNC_CHECK(0x80FECF0, R3, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80FECF0);
    }
    /* 080FECF0: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x80FECF4 | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80FECF4);
        SYNC_CHECK(0x80FECF4, R2, R3, R5, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80FECF4);
    }
    /* 080FECF4: mov r0, #5 */
    r0 = 5;
    nz = r0;
    /* 080FECF6: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080FECF8: b locret_80FED10 */
    goto L_080FED10;
L_080FECFA:;
    /* 080FECFA: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080FECFC: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080FECFE: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080FED00: bgt locret_80FED10 */
    if (COND_GT) {
        goto L_080FED10;
    }
    /* 080FED02: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080FED04: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
    /* 080FED06: b locret_80FED10 */
    goto L_080FED10;
L_080FED08:;
    /* 080FED08: mov r0, #0x3c */
    r0 = 0x3C;
    /* 080FED0A: strh r0, [r7,#oAIAttackVars_AttackDuration] */
    ST16(r7 + oAIAttackVars_AttackDuration, r0);
    /* 080FED0C: mov r0, #0xc */
    r0 = 0xC;
    nz = r0;
    /* 080FED0E: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080FED10:;
    /* 080FED10: pop {pc} */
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
static u32 ai_attackPanelApproach_typed(u32 a4, u32 battle_object, u32 a6, u32 aiattackvars, u32 a8, u32 a9, u32 a11,
                                        u32 a12) {
    R4 = a4;
    R5 = battle_object;
    R6 = a6;
    R7 = aiattackvars;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_ai_attackPanelApproach);
    LR = return_address;
    return R0;
}

/*
 * ai_attackPanelApproach(r4 = a4, r5 = battle_object, r6 = a6, r7 = aiattackvars, r8 = a8, r9 = a9, r11 = a11,
 * r12 = a12) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next ai_attackPanelApproach(void) {
    R0 = ai_attackPanelApproach_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── ai_attackLeapToPanelStep ── */
/*
 * ai_attackLeapToPanelStep: AI attack step that launches the battle object in an arcing jump toward its future
 * target panel and commits the landing when the timer expires.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080FED28-080FEDCC THUMB, bn6f asm31.s:163795). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackLeapToPanelStep_typed) */
static Next L_ai_attackLeapToPanelStep(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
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
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
L_080FED28:;
    /* 080FED28: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080FED2A: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080FED2C: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080FED5E;
    }
    /* 080FED2E: bne loc_80FED5E */
    /* 080FED30: mov r0, #4 */
    r0 = 4;
    /* 080FED32: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 080FED34: ldrb r0, [r7,#oAIAttackVars_AttackBoost2] */
    r0 = LD8(r7 + oAIAttackVars_AttackBoost2);
    /* 080FED36: ldr r1, off_80FEDC0 // =dword_80FEDC4 */
    r1 = A_dword_80FEDC4;
    /* 080FED38: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 080FED3A: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080FED3C: ldrb r0, [r5,#oBattleObject_FuturePanelX] */
    r0 = LD8(r5 + oBattleObject_FuturePanelX);
    /* 080FED3E: ldrb r1, [r5,#oBattleObject_FuturePanelY] */
    r1 = LD8(r5 + oBattleObject_FuturePanelY);
    /* 080FED40: bl object_getCoordinatesForPanels // (int a1, int a2) -> (int n1, int n2) */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80FED44 | 1u;
        CALL_LEAF(object_getCoordinatesForPanels, 0x80FED44);
        SYNC_CHECK(0x80FED44, R3, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80FED44);
    }
    /* 080FED44: mov r2, r1 */
    r2 = r1;
    /* 080FED46: mov r1, r0 */
    r1 = r0;
    /* 080FED48: mov r3, #0 */
    r3 = 0;
    /* 080FED4A: mov r0, #0x34 */
    r0 = 0x34;
    /* 080FED4C: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080FED4E: ldrh r4, [r7,#oAIAttackVars_StepTimer] */
    r4 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080FED50: ldr r6, dword_80FEDC8 // =0xffff6000 */
    r6 = 0xFFFF6000;
    /* 080FED52: bl math_getThrowSpeeds */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R5, R7) LR = (u32)0x80FED56 | 1u;
        CALL_LEAF(math_getThrowSpeeds, 0x80FED56);
        SYNC_CHECK(0x80FED56, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80FED56);
    }
    /* 080FED56: str r0, [r5,#oBattleObject_XVelocity] */
    ST32(r5 + oBattleObject_XVelocity, r0);
    /* 080FED58: str r1, [r5,#oBattleObject_YVelocity] */
    ST32(r5 + oBattleObject_YVelocity, r1);
    /* 080FED5A: str r2, [r5,#oBattleObject_ZVelocity] */
    ST32(r5 + oBattleObject_ZVelocity, r2);
    /* 080FED5C: b locret_80FEDBC */
    goto L_080FEDBC;
L_080FED5E:;
    /* 080FED5E: ldr r1, [r5,#oBattleObject_XVelocity] */
    r1 = LD32(r5 + oBattleObject_XVelocity);
    /* 080FED60: ldr r0, [r5,#oBattleObject_X] */
    r0 = LD32(r5 + oBattleObject_X);
    /* 080FED62: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080FED64: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080FED66: ldr r1, [r5,#oBattleObject_YVelocity] */
    r1 = LD32(r5 + oBattleObject_YVelocity);
    /* 080FED68: ldr r0, [r5,#oBattleObject_YFraction] */
    r0 = LD32(r5 + oBattleObject_YFraction);
    /* 080FED6A: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080FED6C: str r0, [r5,#oBattleObject_YFraction] */
    ST32(r5 + oBattleObject_YFraction, r0);
    /* 080FED6E: ldr r1, [r5,#oBattleObject_ZVelocity] */
    r1 = LD32(r5 + oBattleObject_ZVelocity);
    /* 080FED70: ldr r0, [r5,#oBattleObject_Z] */
    r0 = LD32(r5 + oBattleObject_Z);
    /* 080FED72: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080FED74: str r0, [r5,#oBattleObject_Z] */
    ST32(r5 + oBattleObject_Z, r0);
    /* 080FED76: ldr r0, dword_80FEDC8 // =0xffff6000 */
    r0 = 0xFFFF6000;
    /* 080FED78: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080FED7A: str r1, [r5,#oBattleObject_ZVelocity] */
    ST32(r5 + oBattleObject_ZVelocity, r1);
    /* 080FED7C: bl object_setPanelsFromCoordinates */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80FED80 | 1u;
        CALL_LEAF(object_setPanelsFromCoordinates, 0x80FED80);
        SYNC_CHECK(0x80FED80, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80FED80);
    }
    /* 080FED80: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80FED84 | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80FED84);
        SYNC_CHECK(0x80FED84, R4, R5, R6, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80FED84);
    }
    /* 080FED84: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080FED86: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080FED88: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080FED8A: bge locret_80FEDBC */
    if (COND_GE) {
        goto L_080FEDBC;
    }
    /* 080FED8C: ldrb r0, [r5,#oBattleObject_FuturePanelX] */
    r0 = LD8(r5 + oBattleObject_FuturePanelX);
    /* 080FED8E: ldrb r1, [r5,#oBattleObject_FuturePanelY] */
    r1 = LD8(r5 + oBattleObject_FuturePanelY);
    /* 080FED90: strb r0, [r5,#oBattleObject_PanelX] */
    ST8(r5 + oBattleObject_PanelX, r0);
    /* 080FED92: strb r1, [r5,#oBattleObject_PanelY] */
    ST8(r5 + oBattleObject_PanelY, r1);
    /* 080FED94: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80FED98 | 1u;
        CALL_LEAF(object_removePanelReserve, 0x80FED98);
        SYNC_CHECK(0x80FED98, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80FED98);
    }
    /* 080FED98: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80FED9C | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80FED9C);
        SYNC_CHECK(0x80FED9C, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80FED9C);
    }
    /* 080FED9C: mov r0, #0 */
    r0 = 0;
    /* 080FED9E: strh r0, [r5,#oBattleObject_Z16] */
    ST16(r5 + oBattleObject_Z16, r0);
    /* 080FEDA0: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80FEDA4 | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80FEDA4);
        SYNC_CHECK(0x80FEDA4, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80FEDA4);
    }
    /* 080FEDA4: mov r0, #0x40 */
    r0 = 0x40;
    /* 080FEDA6: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80FEDAA | 1u;
        CALL_LEAF(object_clearFlag, 0x80FEDAA);
        SYNC_CHECK(0x80FEDAA, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80FEDAA);
    }
    /* 080FEDAA: mov r0, #1 */
    r0 = 1;
    /* 080FEDAC: lsl r0, r0, #OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT */
    {
        u32 t = (r0 << 19);
        c = ((r0 >> 13) & 1);
        r0 = t;
    }
    /* 080FEDAE: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80FEDB2 | 1u;
        CALL_LEAF(object_setFlag1, 0x80FEDB2);
        SYNC_CHECK(0x80FEDB2, R3, R4, R5, R6, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80FEDB2);
    }
    /* 080FEDB2: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 080FEDB4: bl object_setCollisionRegion */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80FEDB8 | 1u;
        CALL_LEAF(object_setCollisionRegion, 0x80FEDB8);
        SYNC_CHECK(0x80FEDB8, R2, R3, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80FEDB8);
    }
    /* 080FEDB8: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 080FEDBA: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080FEDBC:;
    /* 080FEDBC: pop {r4,r6,pc} */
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
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_attackLeapToPanelStep_typed(u32 battle_object, u32 ai_attack_vars) {
    R5 = battle_object;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_attackLeapToPanelStep);
    LR = return_address;
    return R0;
}

/*
 * ai_attackLeapToPanelStep(r5 = battle_object, r7 = ai_attack_vars) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next ai_attackLeapToPanelStep(void) {
    R0 = ai_attackLeapToPanelStep_typed(R5, R7);
    return DONE;
}

/* ── ai_windupPoseThenHitStep_80FEDCC ── */
/*
 * ai_windupPoseThenHitStep_80FEDCC: Per-frame update of an AI attack's wind-up: starts the attack pose and counts down
 * until the attack resolves.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080FEDCC-080FEDF0 THUMB, bn6f asm31.s:163876). Contract: inputs r5 r7 lr; outputs nz c v r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackWindupUpdate_typed) */
static Next L_ai_windupPoseThenHitStep_80FEDCC(void) {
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
L_080FEDCC:;
    /* 080FEDCC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080FEDCE: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080FEDD0: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080FEDE2;
    }
    /* 080FEDD2: bne loc_80FEDE2 */
    /* 080FEDD4: mov r0, #4 */
    r0 = 4;
    /* 080FEDD6: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 080FEDD8: mov r0, #5 */
    r0 = 5;
    /* 080FEDDA: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080FEDDC: mov r0, #0x11 */
    r0 = 0x11;
    nz = r0;
    /* 080FEDDE: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080FEDE0: b locret_80FEDEE */
    goto L_080FEDEE;
L_080FEDE2:;
    /* 080FEDE2: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080FEDE4: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080FEDE6: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080FEDE8: bgt locret_80FEDEE */
    if (COND_GT) {
        goto L_080FEDEE;
    }
    /* 080FEDEA: mov r0, #0xc */
    r0 = 0xC;
    nz = r0;
    /* 080FEDEC: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080FEDEE:;
    /* 080FEDEE: pop {pc} */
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
static u32 ai_attackWindupUpdate_typed(u32 battle_object, u32 a7) {
    R5 = battle_object;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_windupPoseThenHitStep_80FEDCC);
    LR = return_address;
    return R0;
}

/*
 * ai_windupPoseThenHitStep_80FEDCC(r5 = battle_object, r7 = a7) -> r0. The other results its contract lists (nz c v) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next ai_windupPoseThenHitStep_80FEDCC(void) {
    R0 = ai_attackWindupUpdate_typed(R5, R7);
    return DONE;
}

/* ── ai_attackStateTick ── */
/*
 * ai_attackStateTick: Initializes and counts down an AI attack's step timer, then leaves the attack state when
 * it expires
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080FEDF0-080FEE14 THUMB, bn6f asm31.s:163904). Contract: inputs r5 r6 r7 lr; outputs nz c v r0 r1 r2 r3 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackStateTick_typed) */
static Next L_ai_attackStateTick(void) {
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
L_080FEDF0:;
    /* 080FEDF0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080FEDF2: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080FEDF4: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080FEE06;
    }
    /* 080FEDF6: bne loc_80FEE06 */
    /* 080FEDF8: mov r0, #4 */
    r0 = 4;
    /* 080FEDFA: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 080FEDFC: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080FEDFE: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080FEE00: ldrh r0, [r7,#oAIAttackVars_AttackDuration] */
    r0 = LD16(r7 + oAIAttackVars_AttackDuration);
    /* 080FEE02: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080FEE04: b locret_80FEE12 */
    goto L_080FEE12;
L_080FEE06:;
    /* 080FEE06: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080FEE08: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080FEE0A: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080FEE0C: bgt locret_80FEE12 */
    if (COND_GT) {
        goto L_080FEE12;
    }
    /* 080FEE0E: bl object_exitAttackState */
    {
        R0 = r0;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R5) LR = (u32)0x80FEE12 | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x80FEE12, R5);
        r0 = R0;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80FEE12, 0)) {
            RET_MISMATCH(0x80FEE12);
        }
    }
L_080FEE12:;
    /* 080FEE12: pop {pc} */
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
static u32 ai_attackStateTick_typed(u32 battle_object, u32 a6, u32 a7) {
    R5 = battle_object;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_attackStateTick);
    LR = return_address;
    return R0;
}

/*
 * ai_attackStateTick(r5 = battle_object, r6 = a6, r7 = a7) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next ai_attackStateTick(void) {
    R0 = ai_attackStateTick_typed(R5, R6, R7);
    return DONE;
}

/* ── battle_aiAttackStepDispatch_80FEE14 ── */
/* the handlers of off_80FEE28 (typed functions, called directly) */
void sub_80FEE44_step(BattleObject *obj, AIAttackVars *ai);
CollisionPanelsResult throw_arcing_move_update(BattleObject *battle_object, AIAttackVars *attack_vars, u32 *value_out);
void reset_attack_step_state(AIAttackVars *vars);
void ai_attack_step_sub_80FEF60(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 leftover);
void ai_attack_step_target_ready(BattleObject *obj, AIAttackVars *vars);
void ai_attack_windup_tick_sub_80FEFFA(BattleObject *object, AIAttackVars *vars);
ExitAttackResult attack_step_wait_cur_anim0(BattleObject *object, AIAttackVars *attackVars, u32 heldValue);
/* AI attack-step dispatcher: r7 points to the attacker's AIAttackVars.
 * The AttackStep byte indexes the 7-entry jump table at off_80FEE28
 * (entries are addressed by byte offset, not scaled).  The selected
 * handler is tail-called with r0 = AttackStep and r1 = its own code
 * address; the handler's live-out registers (r1, r5, r8–r12) become
 * this function's outputs for its caller. */

/* Selectors of off_80FEE28 (a byte offset; the ROM words, in order: 0x080fee45, 0x080feeb9, 0x080fef51, 0x080fef61, 0x080fefa5, 0x080feffb, 0x080ff01f). */
enum {
    RUN_AI_ATTACK_STEP_CHOOSE_MOVE_PANEL_80FEE44 = 0,
    RUN_BATTLE_OBJECT_THROW_ARCING_MOVE_UPDATE_80FEEB8 = 4,
    RUN_BATTLE_RESET_AIATTACK_STEP_STATE_80FEF50 = 8,
    RUN_BATTLE_AI_ATTACK_STEP_80FEF60 = 12,
    RUN_AI_ATTACK_STEP_TARGET_READY_80FEFA4 = 16,
    RUN_BATTLE_AI_ATTACK_WINDUP_TICK_80FEFFA = 20,
    RUN_AI_ATTACK_STEP_WAIT_CUR_ANIM0 = 24,
};

static void update_battle_aiAttackStepDispatch_80FEE14(AIAttackVars *attackVars, BattleObject *obj) {
    u32 element = attackVars->AttackStep;
    switch (element) {
    case RUN_AI_ATTACK_STEP_CHOOSE_MOVE_PANEL_80FEE44:
        sub_80FEE44_step(obj, attackVars);
        break;
    case RUN_BATTLE_OBJECT_THROW_ARCING_MOVE_UPDATE_80FEEB8: {
        u32 value_out = 0;
        throw_arcing_move_update(obj, attackVars, &value_out);
        break;
    }
    case RUN_BATTLE_RESET_AIATTACK_STEP_STATE_80FEF50:
        reset_attack_step_state(attackVars);
        break;
    case RUN_BATTLE_AI_ATTACK_STEP_80FEF60:
        ai_attack_step_sub_80FEF60(obj, attackVars, 0);
        break;
    case RUN_AI_ATTACK_STEP_TARGET_READY_80FEFA4:
        ai_attack_step_target_ready(obj, attackVars);
        break;
    case RUN_BATTLE_AI_ATTACK_WINDUP_TICK_80FEFFA:
        ai_attack_windup_tick_sub_80FEFFA(obj, attackVars);
        break;
    case RUN_AI_ATTACK_STEP_WAIT_CUR_ANIM0:
        attack_step_wait_cur_anim0(obj, attackVars, 0);
        break;
    default: /* out of domain: byte offset 28 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

Next battle_aiAttackStepDispatch_80FEE14(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    update_battle_aiAttackStepDispatch_80FEE14(G(AIAttackVars, R7), G(BattleObject, R5));
    R7 = saved_r7;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttackStepChooseMovePanel_80FEE44 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* AI attack step handler for the acting object. On the first run of the step the
 * object is marked as started and mobility is checked: a mobile object asks the
 * AI callback which panel to move to, reserves it and starts the move animation;
 * an immobile one (or one with no panel chosen) falls back to a stationary
 * attack. On later runs the step timer counts down and the next attack step is
 * set once it reaches zero. */

enum {
    MOVE_ANIM_aiAttackStepChooseMovePanel_80FEE44 = 4, /* animation played while moving */
    ATTACK_STEP_AFTER_MOVE = 4,                        /* attack step entered when the move timer runs out */
    ATTACK_STEP_STATIONARY = 0x18,                     /* attack step of the stationary fallback */
    STATIONARY_ATTACK_FRAMES = 0x3C,
    MOVE_STEP_FRAMES_aiAttackStepChooseMovePanel_80FEE44 = 5
};

/* Stationary attack fallback: fixed duration and attack step. */
static void stationary_attack(AIAttackVars *ai) {
    ai->AttackDuration = STATIONARY_ATTACK_FRAMES;
    ai->StepAndInitFlag = ATTACK_STEP_STATIONARY;
}

void sub_80FEE44_step(BattleObject *obj, AIAttackVars *ai) {
    /* Move already started: tick the timer, go on when it runs out. */
    if (ai->StepInitialized != 0) {
        s32 timer = ai->StepTimer - 1;
        ai->StepTimer = timer;
        if (timer <= 0) {
            ai->StepAndInitFlag = ATTACK_STEP_AFTER_MOVE;
        }
        return;
    }

    /* New move: remember it has started, then check if we can move. */
    ai->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(obj)) {
        stationary_attack(ai);
        return;
    }

    /* Ask the AI which panel to move to; the panel flag filters come from a
     * small per-alliance table. */
    const Rec_byte_80FEEA8 *filter = &byte_80FEEA8[obj->Alliance];
    AiPanelPosition panel = choose_ai_target_panel((uintptr_t)ai->TargetObjectPtr, ai->PanelChooseCallback,
                                                   filter->unk_00, filter->unk_04, obj, ai);

    if (panel.x == 0) { /* no panel chosen */
        stationary_attack(ai);
        return;
    }

    /* Commit the chosen panel and start the move. */
    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);

    obj->CurAnim = MOVE_ANIM_aiAttackStepChooseMovePanel_80FEE44;
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    clear_collision_region_object_clearCollisionRegion(obj);

    ai->StepTimer = MOVE_STEP_FRAMES_aiAttackStepChooseMovePanel_80FEE44;
}

Next aiAttackStepChooseMovePanel_80FEE44(void) {
    sub_80FEE44_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_throwArcingMoveUpdate_80FEEB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8
call_object_getCoordinatesForPanels_battleObject_throwArcingMoveUpdate_80FEEB8(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8){result.x, result.y};
}

ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battleObject_throwArcingMoveUpdate_80FEEB8(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battleObject_throwArcingMoveUpdate_80FEEB8(u32 gridX, u32 gridY,
                                                                                             u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_throwArcingMoveUpdate_80FEEB8(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battleObject_throwArcingMoveUpdate_80FEEB8(u32 clear_mask,
                                                                                    BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_battleObject_throwArcingMoveUpdate_80FEEB8(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_battleObject_throwArcingMoveUpdate_80FEEB8(u32 region,
                                                                                            BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

#define THROW_GRAVITY_battleObject_throwArcingMoveUpdate_80FEEB8 0xFFFF6000u /* added to Z velocity each frame */

enum {
    THROW_TARGET_Z = 0,                   /* the throw ends at ground height */
    OBJECT_FLAG_CLEARED_ON_LANDING = 0x40 /* ObjectFlags1 bit dropped when the throw ends */
};

/* One frame of an arcing throw. The first frame (StepInitialized == 0) aims the throw
 * and sets its velocities. Later frames integrate position and velocity, count down
 * the step timer, and finish the throw when the timer runs out.
 * value_out is written only on the paths that produce a value for it. */
CollisionPanelsResult throw_arcing_move_update(BattleObject *battle_object, AIAttackVars *attack_vars, u32 *value_out) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    if (attack_vars->StepInitialized == 0) {
        /* First frame: start the throw with the standard flight time. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;

        u32 future_x = battle_object->FuturePanelX;
        u32 future_y = battle_object->FuturePanelY;
        call_object_getCoordinatesForPanels_result_battleObject_throwArcingMoveUpdate_80FEEB8 target =
            call_object_getCoordinatesForPanels_battleObject_throwArcingMoveUpdate_80FEEB8(future_x, future_y);

        ThrowSpeeds speeds = get_throw_speeds((Rec_get_throw_speeds_start_ptr *)&battle_object->XCoord, target.x,
                                              target.y, THROW_TARGET_Z, attack_vars->StepTimer,
                                              THROW_GRAVITY_battleObject_throwArcingMoveUpdate_80FEEB8);

        battle_object->XVelocity = speeds.x;
        battle_object->YVelocity = speeds.y;
        battle_object->ZVelocity = speeds.z;

        *value_out = speeds.y;
        return panels;
    }

    /* Mid-flight: move the object by its velocity and apply gravity to Z velocity. */
    u32 x_velocity = battle_object->XVelocity;
    battle_object->XCoord = battle_object->XCoord + x_velocity;

    u32 y_velocity = battle_object->YVelocity;
    battle_object->YCoord = battle_object->YCoord + y_velocity;

    u32 z_velocity = battle_object->ZVelocity;
    battle_object->ZCoord = battle_object->ZCoord + z_velocity;
    battle_object->ZVelocity = z_velocity + THROW_GRAVITY_battleObject_throwArcingMoveUpdate_80FEEB8;

    call_object_setPanelsFromCoordinates_battleObject_throwArcingMoveUpdate_80FEEB8(battle_object);
    panels = update_collision_panels_object_updateCollisionPanels(battle_object);
    *value_out = panels.delta_y;

    /* Count the step timer down; the throw goes on while it stays non-negative. */
    s32 step_timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = step_timer;
    if (step_timer >= 0) {
        return panels;
    }

    /* Timer expired: land on the target panel and finish the throw. */
    u32 future_x = battle_object->FuturePanelX;
    u32 future_y = battle_object->FuturePanelY;
    battle_object->PanelX = future_x;
    battle_object->PanelY = future_y;

    call_object_removePanelReserve_battleObject_throwArcingMoveUpdate_80FEEB8(future_x, future_y,
                                                                              (uintptr_t)battle_object);
    call_object_setCoordinatesFromPanels_battleObject_throwArcingMoveUpdate_80FEEB8(battle_object);
    battle_object->Z16 = 0;

    panels = update_collision_panels_object_updateCollisionPanels(battle_object);

    call_object_clearFlag_battleObject_throwArcingMoveUpdate_80FEEB8(OBJECT_FLAG_CLEARED_ON_LANDING, battle_object);
    call_object_setFlag1_battleObject_throwArcingMoveUpdate_80FEEB8(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT,
                                                                    battle_object);
    *value_out = call_object_setCollisionRegion_battleObject_throwArcingMoveUpdate_80FEEB8(1, battle_object);

    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    return panels;
}

/* r4, r5, r6 and the return address are held across the call, as callees may change them. */
Next battleObject_throwArcingMoveUpdate_80FEEB8(void) {
    u32 caller_r4 = R4, object = R5, caller_r6 = R6, return_addr = LR;
    CollisionPanelsResult panels = throw_arcing_move_update(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R4 = caller_r4;
    R5 = object;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_resetAIAttackStepState_80FEF50 ── */
/* Reset an AI attack's per-step state: no sub-step, no panel param flags,
 * and the attack step back to its default (no element, 0xC). */

void reset_attack_step_state(AIAttackVars *vars) {
    vars->SubStepIndex = 0;
    vars->PanelParamFlags2 = 0;
    /* The original stores this as a 16-bit value over AttackStep and
     * StepInitialized (little-endian), so write both bytes in that order. */
    vars->AttackStep = AI_ATTACK_STEP_INTRO;
    vars->StepInitialized = AI_ATTACK_STEP_INTRO >> 8;
}

/* battle_resetAIAttackStepState_80FEF50(r7 = AIAttackVars pointer) */
Next battle_resetAIAttackStepState_80FEF50(void) {
    reset_attack_step_state(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStep_80FEF60 ── */
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    CHARGE_HIGHLIGHT_OFF_BIT_battle_aiAttackStep_80FEF60 =
        4,                     /* panels are highlighted while this bit of the charge counter is clear */
    ATTACK_HIGHLIGHT_ROW = 2,  /* panel row the highlighted region is centred on */
    ATTACK_HIGHLIGHT_SHAPE = 4 /* panel shape list used for the attack warning */
};

/* AI attack step handler: manages charge cycles, panel highlighting, and the per-attack timer. */
void ai_attack_step_sub_80FEF60(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 leftover) {
    if (attack_vars->StepInitialized == 0) {
        /* First cycle: initialize attack state, pick element and animation */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_obj->CurAnim = CUR_ANIM_CHARGE_HOLD;
        attack_vars->StepTimer = attack_vars->AttackBoost2;
        attack_vars->ChargeCycles = 0;

        BattleObject *target = attack_vars->TargetObjectPtr;
        attack_vars->AttackStepIndex = target->PanelX;
        return;
    }

    /* Subsequent cycles: advance charge counter and blink the panel highlight */
    if ((++attack_vars->ChargeCycles & CHARGE_HIGHLIGHT_OFF_BIT_battle_aiAttackStep_80FEF60) == 0) {
        HighlightRegionLeftovers highlight =
            highlight_panel_region(attack_vars->AttackStepIndex, ATTACK_HIGHLIGHT_ROW, ATTACK_HIGHLIGHT_SHAPE,
                                   battle_obj->AllianceAndDirectionFlip);
        leftover = highlight.row_index_or_flip_mode;
    }

    /* Decrement step timer; on expiry (signed <= 0) set the attack step */
    s32 new_timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = new_timer;
    if (new_timer <= 0) {
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    }
}

Next battle_aiAttackStep_80FEF60(void) {
    ai_attack_step_sub_80FEF60(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepTargetReady_80FEFA4 ── */
void run_attack_steps(AIAttackVars *vars, BattleObject *parent);

/* AI attack sub-step handler: checks whether the target is ready,
 * advances the sub-step counter, and selects a attack step. */
void ai_attack_step_target_ready(BattleObject *obj, AIAttackVars *vars) {
    /* First invocation: initialize attack element, set animation, delegate to the attack runner */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_READY;
        run_attack_steps(vars, obj);
        return;
    }

    /* Check scratch target: "ready" when its byte is non-zero */

    BattleObject *scratch = *vars->ScratchObjects;
    if (scratch != NULL && scratch->Param3 != 0) {
        vars->PanelParamFlags2 = 1;
        return;
    }

    /* Check AI attack param target */

    BattleObject *param = *vars->AiAttackParamObjects;
    if (param != NULL) {
        if (param->Param3 != 0) {
            vars->PanelParamFlags2 = 1;
        }
        return;
    }

    /* No param target: advance the sub-step and choose the attack step */
    u32 substep = vars->SubStepIndex + 1;
    vars->SubStepIndex = substep;

    /* Intro while still cycling and not flagged; countdown once done or already flagged */
    if (substep >= vars->TimerOrCycles || vars->PanelParamFlags2 != 0) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    } else {
        vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }
}

/* aiAttack_stepTargetReady_80FEFA4(r5, r7) -> r5 (unchanged) */
Next aiAttack_stepTargetReady_80FEFA4(void) {
    u32 object = R5, vars = R7, saved_r4 = R4, saved_r6 = R6;
    ai_attack_step_target_ready(G(BattleObject, object), G(AIAttackVars, vars));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = vars;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackWindupTick_80FEFFA ── */
/* Battle steps the attack wind-up lasts before the strike lands. */
#define ATTACK_WINDUP_STEPS 0x17

/* AI attack wind-up tick for one battle object.
 * If no attack element has been chosen yet, start the attack: element,
 * charge animation, and the step timer. Otherwise count the step timer
 * down; once it runs out, record the attack step. */
void ai_attack_windup_tick_sub_80FEFFA(BattleObject *object, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        /* Begin the wind-up: choose element, play the charge animation, start the timer. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_WINDUP;
        vars->StepTimer = ATTACK_WINDUP_STEPS;
    } else {
        u16 steps_left = vars->StepTimer;
        vars->StepTimer = steps_left - 1;
        if (steps_left <= 1) { /* timer expired: it was 1, or already 0 */
            /* The 16-bit attack step spans AttackStep (low byte) and StepInitialized (high byte). */
            vars->AttackStep = AI_ATTACK_STEP_HIT & 0xFF;
            vars->StepInitialized = AI_ATTACK_STEP_HIT >> 8;
        }
    }
}

/* battle_aiAttackWindupTick_80FEFFA(battle object, AI attack vars) -> nothing */
Next battle_aiAttackWindupTick_80FEFFA(void) {
    ai_attack_windup_tick_sub_80FEFFA(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWaitCurAnim0 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* keep_mask value that leaves the caller's values as they are */
#define KEEP_ALL_BITS 0xFFFFFFFF

/* Frames-on-animation-0 attack step: the first call selects animation 0 and loads the
 * step timer with the attack duration. Later calls count the timer down and leave the
 * attack state once it runs out.
 * Returns what the exit call reports; while the attack goes on, the result keeps the
 * caller's scratch value and AI data pointer as they were. */
ExitAttackResult attack_step_wait_cur_anim0(BattleObject *object, AIAttackVars *attackVars, u32 heldValue) {
    /* first value is handed back, then: no carry, keep everything, add nothing */
    ExitAttackResult stillAttacking = {heldValue, 0, KEEP_ALL_BITS, 0, 0};

    /* the StepInitialized byte doubles as this step's "initialized" marker */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attackVars->StepTimer = attackVars->AttackDuration;
        return stillAttacking;
    }

    s32 timeLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = timeLeft;
    if (timeLeft <= 0) {
        return exit_attack_state_object_exitAttackState(object);
    }

    return stillAttacking;
}

/* Adapter for the AI attack-state handler: the battle object and attack vars are read
 * from the incoming arguments, and the two outputs are written from the step's result. */
Next ai_attackStepWaitCurAnim0(void) {
    ExitAttackResult result = attack_step_wait_cur_anim0(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackHandler_80FF042 ── */
/* the handlers of off_80FF054 (typed functions, called directly) */
void ai_attack_step_sub_80FF068(BattleObject *object, AIAttackVars *vars);
CollisionPanelsResult battle_object_move_along_throw(BattleObject *obj, AIAttackVars *attack, u32 *result_word,
                                                     u32 *target_z_word);
void ai_charge_attack_step(u32 previous_collision_address, BattleObject *object, AIAttackVars *ai);
void ai_charge_step(u32 spawn_z, BattleObject *obj, AIAttackVars *vars);
ExitAttackResult run_attack_timer(BattleObject *battle_object, AIAttackVars *attack_vars);
/* AI attack dispatcher (ai_dispatchAttackHandler_80FF042).
 *
 * Reads the AttackStep byte from the AI attack block and uses it directly as
 * a byte offset into the handler table at off_80FF054 (valid element values
 * are already multiples of 4 in memory):
 *
 *   0x00 -> battle_aiAttackStepWalk_80FF068
 *   0x04 -> battleObject_moveAlongThrow_80FF0DC
 *   0x08 -> ai_attackChargeHandler
 *   0x0C -> sub_80FF1A2
 *   0x10 -> ai_runAttackTimer
 *
 * It enters the handler with the element and the table entry in the first two
 * argument registers, and when the handler returns, this function returns
 * straight back to its own caller. The handler's register state is what the
 * callers of this function see as its outputs, so it must stay live in the
 * guest register file untouched.
 */

/* Selectors of off_80FF054 (a byte offset; the ROM words, in order: 0x080ff069, 0x080ff0dd, 0x080ff175, 0x080ff1a3, 0x080ff221). */
enum {
    RUN_BATTLE_AI_ATTACK_STEP_WALK_80FF068 = 0,
    RUN_BATTLE_OBJECT_MOVE_ALONG_THROW_80FF0DC = 4,
    RUN_AI_ATTACK_CHARGE_HANDLER = 8,
    RUN_AI_CHARGED_PANEL_ATTACK = 12,
    RUN_AI_RUN_ATTACK_TIMER = 16,
};

static void run_attack_state_handler(AIAttackVars *attackVars, u32 handlerArg, BattleObject *object) {
    u32 element = attackVars->AttackStep;

    switch (element) {
    case RUN_BATTLE_AI_ATTACK_STEP_WALK_80FF068:
        ai_attack_step_sub_80FF068(object, attackVars);
        break;
    case RUN_BATTLE_OBJECT_MOVE_ALONG_THROW_80FF0DC: {
        u32 result_word = 0;
        u32 target_z_word = handlerArg;
        battle_object_move_along_throw(object, attackVars, &result_word, &target_z_word);
        break;
    }
    case RUN_AI_ATTACK_CHARGE_HANDLER:
        ai_charge_attack_step(handlerArg, object, attackVars);
        break;
    case RUN_AI_CHARGED_PANEL_ATTACK:
        ai_charge_step(handlerArg, object, attackVars);
        break;
    case RUN_AI_RUN_ATTACK_TIMER:
        run_attack_timer(object, attackVars);
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* ai_dispatchAttackHandler_80FF042(AI attack vars in r7, r3 passes through) ->
 * handler results left in the register file */
Next ai_dispatchAttackHandler_80FF042(void) {
    u32 saved_r5 = R5;
    /* The attack vars pointer comes back as it was: the original pushes and pops it
     * around the handler it calls through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    run_attack_state_handler(G(AIAttackVars, R7), R3, G(BattleObject, R5));
    R7 = saved_r7;
    R5 = saved_r5; /* a handler may work on another object; the caller goes on with its own */
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStepWalk_80FF068 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* AI attack step handler. First frame (StepInitialized == 0): mark the attack as walking, check that
 * the object can move, then ask the AI's panel-choose callback (given two context words from a
 * per-alliance table) which panel to step to, and start the walk. If the object cannot move or the
 * callback finds no panel, the attack is cancelled. Later frames (StepInitialized != 0): count
 * StepTimer down; when it expires, set the value that triggers the hit. */

enum {
    WALK_ANIM = 4,                 /* CurAnim while walking */
    STEP_TIMER_WALK = 5,           /* StepTimer set when the walk starts */
    HIT_ELEM_STEP_EXPIRED = 4,     /* stored when the step timer runs out */
    ATTACK_DURATION_CANCEL = 0x3C, /* AttackDuration of a cancelled attack */
    HIT_ELEM_CANCELLED = 0x10      /* stored when the attack is cancelled */
};

/* Cancel the attack: long duration and the default attack step. */
static void cancel_attack(AIAttackVars *vars) {
    vars->AttackDuration = ATTACK_DURATION_CANCEL;
    vars->StepAndInitFlag = HIT_ELEM_CANCELLED;
}

void ai_attack_step_sub_80FF068(BattleObject *object, AIAttackVars *vars) {
    /* Attack already under way: run the step countdown. */
    if (vars->StepInitialized != 0) {
        s32 timer = vars->StepTimer - 1;
        vars->StepTimer = timer;
        if (timer > 0) {
            return;
        }
        /* Timer expired: trigger the hit. */
        vars->StepAndInitFlag = HIT_ELEM_STEP_EXPIRED;
        return;
    }

    /* First frame: flag the attack as walking and check movement. */
    vars->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(object)) {
        cancel_attack(vars);
        return;
    }

    /* Ask the callback which panel to walk to; the per-alliance table
     * supplies two words of context for it. */
    const Rec_byte_80FF0CC *panel_flags = &byte_80FF0CC[object->Alliance];
    BattleObject *target = vars->TargetObjectPtr;

    AiPanelPosition panel = choose_ai_target_panel((uintptr_t)target, vars->PanelChooseCallback, panel_flags->unk_00,
                                                   panel_flags->unk_04, object, vars);
    u32 chosen_x = panel.x;
    u32 chosen_y = panel.y;
    if (chosen_x == 0) { /* no panel chosen: cancel */
        cancel_attack(vars);
        return;
    }

    /* Commit the chosen panel and start the walk. */
    object->FuturePanelX = chosen_x;
    object->FuturePanelY = chosen_y;
    reserve_panel(chosen_x, chosen_y, (ObjectHeader *)object);

    object->CurAnim = WALK_ANIM;
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    clear_collision_region_object_clearCollisionRegion(object);
    vars->StepTimer = STEP_TIMER_WALK;
}

Next battle_aiAttackStepWalk_80FF068(void) {
    ai_attack_step_sub_80FF068(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_moveAlongThrow_80FF0DC ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

/* Throw arc for a battle object. On the first frame (StepInitialized == 0) the
 * attack computes launch velocities toward the target panel and arms the
 * flight timer. Later frames integrate position under gravity, and when the
 * timer runs out the object lands on its target panel. */

enum {
    THROW_FLIGHT_FRAMES = 0x1E, /* StepTimer value at launch */
    THROW_TARGET_HEIGHT = 0,    /* the throw aims at floor level */
    THROW_FLAG_CLEAR = 0x40,    /* object flag cleared on landing */
    THROW_LANDED_HIT = 8,       /* AttackStep set on landing */
    THROW_COLLISION_REGION = 1  /* collision region restored on landing */
};
#define THROW_GRAVITY 0xFFFF6000u /* added to ZVelocity each frame */

/* First frame: aim at the target panel and set the launch velocities.
 * Leaves the target height and the Y launch speed for the caller. */
static void start_throw(BattleObject *obj, AIAttackVars *attack, u32 *result_word, u32 *target_z_word) {
    attack->StepInitialized = AI_STEP_INITIALIZED;
    attack->StepTimer = THROW_FLIGHT_FRAMES;

    u8 panel_x = obj->FuturePanelX;
    u8 panel_y = obj->FuturePanelY;
    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(panel_x, panel_y);

    u32 flight_frames = attack->StepTimer;
    *target_z_word = THROW_TARGET_HEIGHT;
    /* the object's X/Y/Z coordinates are the start of the throw */
    ThrowSpeeds speeds = get_throw_speeds((Rec_get_throw_speeds_start_ptr *)&obj->XCoord, target.x, target.y,
                                          THROW_TARGET_HEIGHT, flight_frames, THROW_GRAVITY);
    obj->XVelocity = speeds.x;
    obj->YVelocity = speeds.y;
    obj->ZVelocity = speeds.z;
    *result_word = speeds.y;
}

/* One flight step: move by the velocities, then apply gravity to Z velocity. */
static void integrate_throw_step(BattleObject *obj) {
    obj->XCoord = obj->XCoord + obj->XVelocity;
    obj->YCoord = obj->YCoord + obj->YVelocity;

    u32 z_velocity = obj->ZVelocity;
    obj->ZCoord = obj->ZCoord + z_velocity;
    obj->ZVelocity = z_velocity + THROW_GRAVITY;
}

/* Flight frames after launch. The timer counts down; the object lands when it
 * goes below zero. The timer is stored as 16 bits, so 0 wraps to 0xFFFF.
 * On landing, leaves the collision data address for the caller. */
static CollisionPanelsResult advance_throw(BattleObject *obj, AIAttackVars *attack, u32 *result_word) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    integrate_throw_step(obj);
    set_panels_from_object(obj);
    panels = update_collision_panels_object_updateCollisionPanels(obj);
    *result_word = panels.delta_y;

    s32 timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer >= 0) {
        return panels;
    }

    /* Timer expired: land on the target panel. */
    u8 panel_x = obj->FuturePanelX;
    u8 panel_y = obj->FuturePanelY;
    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    remove_panel_reserve(panel_x, panel_y, (uintptr_t)obj);
    set_coordinates_from_panels(obj);
    obj->Z16 = 0;
    panels = update_collision_panels_object_updateCollisionPanels(obj);
    clear_object_flags(THROW_FLAG_CLEAR, obj);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    *result_word = set_collision_region_object_setCollisionRegion(obj, THROW_COLLISION_REGION);
    attack->StepAndInitFlag = THROW_LANDED_HIT;

    return panels;
}

CollisionPanelsResult battle_object_move_along_throw(BattleObject *obj, AIAttackVars *attack, u32 *result_word,
                                                     u32 *target_z_word) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    if (attack->StepInitialized == 0) {
        start_throw(obj, attack, result_word, target_z_word);
    } else {
        panels = advance_throw(obj, attack, result_word);
    }

    return panels;
}

/* battleObject_moveAlongThrow_80FF0DC: r5 = battle object, r7 = AI attack vars.
 * Outputs r1 and r3 are written by the typed function only on the paths that
 * give them a value; otherwise they keep what the callees leave. r5 is
 * unchanged. r4 and r6 are preserved by the original's push/pop. */
Next battleObject_moveAlongThrow_80FF0DC(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    CollisionPanelsResult panels = battle_object_move_along_throw(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R3 = (R3 & ~panels.done_mask) | panels.old_y;
    /* register form: restores preserved r4/r6 in case register code inside a callee changes them */
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeHandler ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

/* Charge-up phase of an enemy attack. While the step-initialized flag is unset (0),
 * the charge starts: the default attack element is picked, the charge animation
 * plays and the step timer is armed from the attack boost. While charging, the
 * step timer counts down. When it runs out, the step index is reset, the object
 * is given a counter time, and the attack step is set to the intro step.
 * The actor type/mask and collision address come from setting the counter time
 * when the charge is released; otherwise they are passed through unchanged. */
enum { CHARGE_RELEASE_COUNTER_DELAY_FRAMES = 0x12 };

void ai_charge_attack_step(u32 previous_collision_address, BattleObject *object, AIAttackVars *ai) {
    if (ai->StepInitialized == 0) {
        /* Not charging yet: begin the charge. */
        ai->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_DELAY;
        ai->StepTimer = ai->AttackBoost2;
        return;
    }

    /* Charging: tick the step timer down. The count is signed and wider than the
     * timer, so a timer already at 0 becomes negative and counts as expired. */
    s32 remaining = ai->StepTimer - 1;
    ai->StepTimer = remaining;
    if (remaining > 0) {
        return; /* still counting */
    }

    /* Timer expired: charge released. */
    ai->AttackStepIndex = 0;
    set_counter_time(CHARGE_RELEASE_COUNTER_DELAY_FRAMES, object, previous_collision_address);
    /* The original halfword store covers AttackStep (low byte) and StepInitialized (high byte). */
    ai->AttackStep = AI_ATTACK_STEP_INTRO & 0xFF;
    ai->StepInitialized = AI_ATTACK_STEP_INTRO >> 8;
}

Next ai_attackChargeHandler(void) {
    ai_charge_attack_step(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chargedPanelAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ForwardPanelResult find_forward_usable_attack_panel(BattleObject *self);
typedef struct {
    u32 panel_x;
    u32 panel_y;
    BattleObject *self;
} call_battle_findForwardUsableAttackPanel_result;
/* generated wrapper: battle_findForwardUsableAttackPanel calls its typed function find_forward_usable_attack_panel directly (C values, no guest registers) */
static inline call_battle_findForwardUsableAttackPanel_result call_battle_findForwardUsableAttackPanel(
    BattleObject *self) {
    ForwardPanelResult result = find_forward_usable_attack_panel(self);
    return (call_battle_findForwardUsableAttackPanel_result){result.panel_x, result.panel_y, result.self};
}

void battle_end_related_object_anims(BattleObject *obj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
LinkedSpawnResult_spawnType5ELinkedToObject forward_attack_update(u32 panel_x, u32 panel_y, u32 spawn_extra,
                                                                  BattleObject *owner, AIAttackVars *attack_vars);
sub_80D04DA_result run_attack_from_vars(u32 panel_x, u32 panel_y, u32 spawn_z, BattleObject *attacker,
                                        AIAttackVars *vars);

enum {
    CHARGE_START_SOUND_ai_chargedPanelAttack = 0xBF, /* sound effect played as the charge begins */
    CHARGE_EXTRA_TICKS = 0xC                         /* added to the base time to get the full charge time */
};

/* Charged panel attack, one AI tick.
 *
 * spawn_z - passed through to the attack helpers
 * obj     - the attacking battle object
 * vars    - AI attack state
 *
 * When StepInitialized is 0 the attack starts: the element is marked as
 * charging, a usable panel ahead of the object is picked, the charge pose is
 * started, related object animations are stopped, the charge sound plays, and
 * StepTimer/ChargeCycles are both set to the full charge time.
 *
 * While charging, the step timer counts down.  Hitting ChargeCycles -
 * AttackBoost2 boosts the target panel; hitting ChargeCycles - TimerOrCycles
 * fires the attack.  If the timer reaches 0 without either milestone, the
 * attack step index advances; once it reaches SubStepIndex the attack is
 * finished off, otherwise StepInitialized is cleared so the next tick charges
 * again. */
void ai_charge_step(u32 spawn_z, BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        /* ---- begin a new charge ---- */
        vars->StepInitialized = AI_STEP_INITIALIZED;

        call_battle_findForwardUsableAttackPanel_result panel = call_battle_findForwardUsableAttackPanel(obj);
        obj = panel.self;

        if (panel.panel_x == 0) {
            /* Nothing usable ahead: flag a plain hit instead. */
            vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
            return;
        }

        vars->TargetPanelX = panel.panel_x;
        vars->TargetPanelY = panel.panel_y;

        /* Charge pose on the object, and stop related object animations. */
        obj->CurAnim = CUR_ANIM_WAIT;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

        battle_end_related_object_anims(obj);

        /* The sound parameter is not set up by this attack. */
        play_sound_effect(CHARGE_START_SOUND_ai_chargedPanelAttack, 0);

        /* Both the step timer and the charge cycle counter get the full
         * charge time. */
        u32 charge_time = vars->TimerOrCycles + CHARGE_EXTRA_TICKS;
        vars->StepTimer = charge_time;
        vars->ChargeCycles = charge_time;
        return;
    }

    /* ---- charge in progress: count the step timer down ---- */
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;

    /* Milestone 1: boost the target panel. */
    s32 boost_time = vars->ChargeCycles - vars->AttackBoost2;
    if (timer == boost_time) {
        forward_attack_update(vars->TargetPanelX, vars->TargetPanelY, spawn_z, obj, vars);
        return;
    }

    /* Milestone 2: charge complete, fire the attack on the target panel. */
    s32 fire_time = vars->ChargeCycles - vars->TimerOrCycles;
    if (timer == fire_time) {
        run_attack_from_vars(vars->TargetPanelX, vars->TargetPanelY, spawn_z, obj, vars);
        return;
    }

    /* Timer still counting down - nothing else happens this tick. */
    if (timer > 0) {
        return;
    }

    /* Timer ran out: move on to the next attack step. */
    s32 step = vars->AttackStepIndex + 1;
    vars->AttackStepIndex = step;

    if (step >= vars->SubStepIndex) {
        /* All sub-steps done: flag a plain hit and finish. */
        vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    } else {
        /* More sub-steps queued: clear the element so the next tick
         * starts a fresh charge. */
        vars->StepInitialized = 0;
    }
}

Next ai_chargedPanelAttack(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    ai_charge_step(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_runAttackTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_runAttackTimer: advance the attack state machine by one frame.
 * Element 0 means the attack has just started: enter the attack step and
 * load the step timer from the attack's duration. Otherwise count the timer
 * down, and when it runs out, leave the attack state. The output values are
 * only changed by object_exitAttackState, as in the original. */
ExitAttackResult run_attack_timer(BattleObject *battle_object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_object->CurAnim = CUR_ANIM_DELAY;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    /* The subtraction cannot overflow, so the original's bgt is exactly "timer > 0". */
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return ATTACK_GOES_ON;
    }

    battle_object->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(battle_object);
}

Next ai_runAttackTimer(void) {
    ExitAttackResult result = run_attack_timer(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_runCurrentStep_80FF248 ── */
u32 attack_charge_update(BattleObject *obj, AIAttackVars *attackVars, u32 previousDetail, u32 *collisionAddress);
BurrowStepResult_ai_attackBurrowStep attack_burrow_step(BattleObject *objAddr, BattleObject *obj, AIAttackVars *ai,
                                                        u32 callerFirst, u32 callerSecond);
DiveStepResult ai_attack_step_dive_to_panel(BattleObject *battle_object, AIAttackVars *attack_vars,
                                            ObjectSprite *sprite);
AttackPanelCheck queue_attack_effect_and_check_panel(BattleObject *battleObj, AIAttackVars *attackVars);
u32 ai_attack_tick_sub_80FF3C4(AIAttackVars *obj, u32 r1_in);
AttackWindupResult attack_windup_tick_ai_attackWindupTick(BattleObject *object, AIAttackVars *attack_vars, bool carry,
                                                          bool overflow);
u32 advance_attack_step_sub_80FF42E(BattleObject *obj, AIAttackVars *vars, u32 incoming_value);
highlight_result update_charge_attack_sub_80FF46A(AIAttackVars *obj, u32 passedValue);
AttackStepResult_sub_80FF4A0 attack_step_sub_80FF4A0(BattleObject *obj, AIAttackVars *attack);
AttackStepResult_ai_attackStepUpdate update_attack_step_ai_attackStepUpdate(BattleObject *obj, AIAttackVars *attack,
                                                                            bool carry, bool overflow, u32 *leftover,
                                                                            u32 *objectFlags, u32 *aiData);

/* Byte offsets of the step handlers in the handler table (step number * 4). */
enum {
    STEP_CHARGE_aiAttack_runCurrentStep_80FF248 = 0x0,
    STEP_BURROW_aiAttack_runCurrentStep_80FF248 = 0x4,
    STEP_DIVE_TO_PANEL = 0x8,
    STEP_QUEUE_EFFECT = 0xC,
    STEP_RETARGET_PANEL = 0x10,
    STEP_WINDUP_aiAttack_runCurrentStep_80FF248 = 0x14,
    STEP_JUMP_ARC = 0x18,
    STEP_BLINK_TARGET_PANEL = 0x1C,
    STEP_MOVE_TO_FUTURE_PANEL = 0x20,
    STEP_ATTACK_UPDATE = 0x24
};

/* Run the current step of an attack (charge, burrow, dive to panel, windup, ...).
 * The first byte of the attack variables is the step's byte offset into the
 * handler table. The remaining arguments are values that some step handlers
 * take over from the caller. */
static void run_attack_step_sub_80FF248(BattleObject *obj, AIAttackVars *attack_vars, ObjectSprite *sprite,
                                        u32 passed_flags, u32 passed_detail, bool carry, bool overflow) {
    u32 step_offset = attack_vars->AttackStep;
    u32 handler_address = off_80FF25C[step_offset / sizeof(*off_80FF25C)];

    switch (step_offset) {
    case STEP_CHARGE_aiAttack_runCurrentStep_80FF248: {
        u32 collision_address = passed_detail;

        attack_charge_update(obj, attack_vars, handler_address, &collision_address);
        break;
    }
    case STEP_BURROW_aiAttack_runCurrentStep_80FF248:
        attack_burrow_step(obj, obj, attack_vars, handler_address, passed_detail);
        break;
    case STEP_DIVE_TO_PANEL:
        ai_attack_step_dive_to_panel(obj, attack_vars, sprite);
        break;
    case STEP_QUEUE_EFFECT:
        queue_attack_effect_and_check_panel(obj, attack_vars);
        break;
    case STEP_RETARGET_PANEL:
        ai_attack_tick_sub_80FF3C4(attack_vars, handler_address);
        break;
    case STEP_WINDUP_aiAttack_runCurrentStep_80FF248:
        attack_windup_tick_ai_attackWindupTick(obj, attack_vars, carry, overflow);
        break;
    case STEP_JUMP_ARC:
        advance_attack_step_sub_80FF42E(obj, attack_vars, handler_address);
        break;
    case STEP_BLINK_TARGET_PANEL:
        update_charge_attack_sub_80FF46A(attack_vars, handler_address);
        break;
    case STEP_MOVE_TO_FUTURE_PANEL:
        attack_step_sub_80FF4A0(obj, attack_vars);
        break;
    case STEP_ATTACK_UPDATE: {
        u32 leftover = handler_address;
        u32 object_flags = passed_flags;
        u32 ai_data = passed_detail;

        update_attack_step_ai_attackStepUpdate(obj, attack_vars, carry, overflow, &leftover, &object_flags, &ai_data);
        break;
    }
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
}

/* aiAttack_runCurrentStep_80FF248(r5 = battle object, r7 = attack variables)
 * The battle object and attack variables registers are kept across the step. */
Next aiAttack_runCurrentStep_80FF248(void) {
    u32 object = R5, attack_vars = R7;
    run_attack_step_sub_80FF248(G(BattleObject, object), G(AIAttackVars, attack_vars), G(ObjectSprite, R3), R2, R3,
                                CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_ai_attackChargeUpdate(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_ai_attackChargeUpdate(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

enum {
    CHARGE_ANIM_ai_attackChargeUpdate = 0xC,       /* animation of the attacker while charging */
    CHARGE_COUNTER_TIME_ai_attackChargeUpdate = 6, /* counter time set when the charge starts */
    TARGET_FLASH_OFF_BIT = 4, /* the target is not highlighted while this bit of the cycle count is set */
    ATTACK_STEP_ABORT = 0x24  /* attack step when the target is off the grid */
};

/* AI attack charge phase: locks in the target's panel and starts the charge,
 * then flashes that panel until the step timer expires and the hit fires.
 * collisionAddress is updated only when the counter time is set.
 * Returns the target row, counter time detail or highlight result, by path;
 * previousDetail when the path produces none. */
u32 attack_charge_update(BattleObject *obj, AIAttackVars *attackVars, u32 previousDetail, u32 *collisionAddress) {
    if (attackVars->StepInitialized == 0) {
        /* First frame: lock in the target panel and start the charge. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;

        BattleObject *targetObj = attackVars->TargetObjectPtr;
        u32 panelX = targetObj->PanelX;
        u32 panelY = targetObj->PanelY;

        if (call_object_isValidPanel_ai_attackChargeUpdate(panelX, panelY) == 0) {
            /* Invalid panel: abort. */
            attackVars->StepAndInitFlag = ATTACK_STEP_ABORT;
            return panelY;
        }

        attackVars->TargetPanelX = panelX;
        attackVars->TargetPanelY = panelY;
        obj->CurAnim = CHARGE_ANIM_ai_attackChargeUpdate;

        CounterResult counter = set_counter_time(CHARGE_COUNTER_TIME_ai_attackChargeUpdate, obj, *collisionAddress);
        *collisionAddress = counter.collision_address;

        attackVars->StepTimer = attackVars->AttackBoost2;
        attackVars->AttackStepIndex = 0;
        attackVars->ChargeCycles = 0;
        return counter.actor_type_or_mask;
    }

    /* Charging: count a cycle, then flash the target panel. */
    u32 cycles = attackVars->ChargeCycles + 1;
    attackVars->ChargeCycles = cycles;

    u32 detail = previousDetail;
    if ((cycles & TARGET_FLASH_OFF_BIT) == 0) {
        u32 panelX = attackVars->TargetPanelX;
        u32 panelY = attackVars->TargetPanelY;
        detail = call_object_highlightPanel_ai_attackChargeUpdate(panelX, panelY);
    }

    /* Count down the step timer. Once it is no longer positive, the hit fires. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
    return detail;
}

/* Thin adapter: the second argument register goes in and comes back out; the
 * fourth is updated in place, so paths that do not set it leave it alone. */
Next ai_attackChargeUpdate(void) {
    attack_charge_update(G(BattleObject, R5), G(AIAttackVars, R7), R1, &R3);
    RETURN_TO_CALLER();
}

/* ── ai_attackBurrowStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_ai_attackBurrowStep(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_ai_attackBurrowStep(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);
/* generated wrapper: battle_statusListReleaseSlot_801DD34 calls its typed function release_matching_slot directly (C values, no guest registers) */
static inline u32 call_battle_statusListReleaseSlot_801DD34_ai_attackBurrowStep(u32 target) {
    u32 slot;
    u32 remaining;
    release_matching_slot(target, &slot, &remaining);
    return remaining;
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackBurrowStep(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

/* Burrow attack AI, one step per frame.
 * StepInitialized == 0: the burrow has not started. Begin it: reserve the panel under
 * the object, play the burrow animation, clear its collision region, release its
 * status slot, block sliding, and start the step timer.
 * Otherwise: count the timer down and, when it runs out, set the attack step.
 * Returns the two output values: from the callees on the start path, the caller's
 * values unchanged on the countdown path. */

#define BURROW_ANIM             0xD  /* CurAnim while burrowing */
#define BURROW_STEP_FRAMES      0x13 /* StepTimer set when burrowing begins */
#define BURROW_ATTACK_STEP_DONE 8    /* AttackStep set when the timer expires */

BurrowStepResult_ai_attackBurrowStep attack_burrow_step(BattleObject *objAddr, BattleObject *obj, AIAttackVars *ai,
                                                        u32 callerFirst, u32 callerSecond) {
    BurrowStepResult_ai_attackBurrowStep out;
    out.first = callerFirst;
    out.second = callerSecond;

    if (ai->StepInitialized == 0) {
        /* Start the burrow. */
        u32 panelX = obj->PanelX;
        u32 panelY = obj->PanelY;
        u32 releaseResult;
        u32 objectFlags;

        ai->StepInitialized = AI_STEP_INITIALIZED;
        obj->FuturePanelX = panelX;
        obj->FuturePanelY = panelY;
        call_object_reservePanel_ai_attackBurrowStep(panelX, panelY, ((ObjectHeader *)objAddr));
        obj->CurAnim = BURROW_ANIM;
        call_object_clearCollisionRegion_ai_attackBurrowStep(objAddr);
        releaseResult = call_battle_statusListReleaseSlot_801DD34_ai_attackBurrowStep((uintptr_t)objAddr);
        objectFlags = call_object_setFlag1_ai_attackBurrowStep(OBJECT_FLAGS_CANNOT_SLIDE, objAddr);
        ai->StepTimer = BURROW_STEP_FRAMES;

        out.first = objectFlags;
        out.second = releaseResult;
    } else {
        /* Count the step timer down. It has run out when it was 1 or already 0. */
        u16 timerBefore = ai->StepTimer;
        ai->StepTimer = timerBefore - 1;
        if (timerBefore <= 1) {
            /* The original stores the attack step as one halfword: AttackStep gets the
             * low byte (8) and the byte after it, StepInitialized, gets the high byte (0). */
            ai->AttackStep = BURROW_ATTACK_STEP_DONE;
            ai->StepInitialized = 0;
        }
    }
    return out;
}

/* ai_attackBurrowStep: battle object and AI attack vars in, the two output values out */
Next ai_attackBurrowStep(void) {
    BurrowStepResult_ai_attackBurrowStep out =
        attack_burrow_step(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttackStepDiveToPanel ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

enum {
    DIVE_START_HEIGHT = 0x780000, /* height above the target panel when the dive begins */
    DIVE_Z_VELOCITY = 0xC0000     /* height lost on each frame of the dive */
};

/* aiAttackStepDiveToPanel: one frame of the dive-to-panel attack step. */

/* First frame: pick the target panel, snap the object onto it, and launch the dive. */
static DiveStepResult start_dive_to_panel(BattleObject *battle_object, AIAttackVars *attack_vars) {
    SpriteNoShadowResult no_shadow;
    DiveStepResult result;

    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    battle_object->CurAnim = CUR_ANIM_DIM_ATTACK;
    battle_object->PanelX = attack_vars->TargetPanelX;
    battle_object->PanelY = attack_vars->TargetPanelY;
    set_coordinates_from_panels(battle_object);
    update_collision_panels_object_updateCollisionPanels(battle_object);
    battle_object->ZCoord = DIVE_START_HEIGHT;
    no_shadow = set_sprite_no_shadow((ObjectHeader *)battle_object);
    battle_object->ZVelocity = DIVE_Z_VELOCITY;
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;

    result.value = no_shadow.resultFlag;
    result.sprite = no_shadow.sprite;
    return result;
}

/* Later frames: fall by one Z velocity step; when the timer runs out, land and set the attack step. */
static DiveStepResult continue_dive(BattleObject *battle_object, AIAttackVars *attack_vars, ObjectSprite *sprite) {
    u32 velocity = battle_object->ZVelocity;
    DiveStepResult result = {velocity, sprite};
    s32 timer;

    battle_object->ZCoord = battle_object->ZCoord - velocity;

    timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer <= 0) {
        battle_object->ZCoord = 0;
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }
    return result;
}

DiveStepResult ai_attack_step_dive_to_panel(BattleObject *battle_object, AIAttackVars *attack_vars,
                                            ObjectSprite *sprite) {
    if (attack_vars->StepInitialized == 0) {
        return start_dive_to_panel(battle_object, attack_vars);
    }
    return continue_dive(battle_object, attack_vars, sprite);
}

Next aiAttackStepDiveToPanel(void) {
    u32 caller_r4 = R4, caller_r6 = R6, return_addr = LR;
    DiveStepResult step = ai_attack_step_dive_to_panel(G(BattleObject, R5), G(AIAttackVars, R7), G(ObjectSprite, R3));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_queueEffectAndPickHitStep_80FF378 ── */
u32 spawn_child_object_8b(u32 extraVar0, u32 x, u32 y, u32 z, u32 spawnParam, BattleObject *parent, u32 damage,
                          u32 chipId);
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);

enum {
    SPAWN_CHIP_ID = 0x183,          /* stored in the spawned object's chip ID word */
    HIT_ELEMENT_SAME_PANEL = 0x14,  /* target stands on the attacker's panel */
    HIT_ELEMENT_OTHER_PANEL = 0x10, /* target stands elsewhere */
};

/* Panel Y coordinates of the target and of the attacker. */

/* Spawn the attack's child object and queue its effect request, then check whether the
 * target shares the attacker's panel. On the same panel, the attack step advances to 1 and
 * the hit element becomes 0x14; otherwise the hit element becomes 0x10. */
AttackPanelCheck queue_attack_effect_and_check_panel(BattleObject *battleObj, AIAttackVars *attackVars) {
    AttackPanelCheck result;

    BattleObject *targetObj = attackVars->TargetObjectPtr;
    u32 scratch = attackVars->ScratchVarWord;
    u32 initFlag = attackVars->HitElementFlags;
    u32 difficultyBits = attackVars->AttackVariant << 16;
    u32 panelXYAndDifficulty = battleObj->PanelXY | difficultyBits;
    u32 damage = attackVars->DamageAndExtraDamage;

    u32 spawned = spawn_child_object_8b((uintptr_t)targetObj, scratch, initFlag, difficultyBits, panelXYAndDifficulty,
                                        battleObj, damage, SPAWN_CHIP_ID);
    queue_effect_with_head(battleObj->Alliance, 1, spawned, (uintptr_t)battleObj);

    /* Reload the target pointer and panel coordinates after the calls. */
    targetObj = attackVars->TargetObjectPtr;
    u32 targetX = targetObj->PanelX;
    u32 targetY = targetObj->PanelY;
    u32 ownX = battleObj->PanelX;
    u32 ownY = battleObj->PanelY;

    result.targetPanelY = targetY;
    result.ownPanelY = ownY;

    if (targetX == ownX && targetY == ownY) {
        attackVars->AttackStepIndex = 1;
        attackVars->StepAndInitFlag = HIT_ELEMENT_SAME_PANEL;
    } else {
        attackVars->StepAndInitFlag = HIT_ELEMENT_OTHER_PANEL;
    }
    return result;
}

/* The calls can change r4 to r7, so their entry values are put back. */
Next aiAttack_queueEffectAndPickHitStep_80FF378(void) {
    u32 object = R5, attackVars = R7;
    u32 savedR4 = R4, savedR6 = R6;
    AttackPanelCheck check = queue_attack_effect_and_check_panel(G(BattleObject, object), G(AIAttackVars, attackVars));
    R4 = savedR4, R5 = object;
    R6 = savedR6, R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_retargetPanelStep_80FF3C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_80FF3C4(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

/* AI attack state tick for the object in r7. */
u32 ai_attack_tick_sub_80FF3C4(AIAttackVars *obj, u32 r1_in) {
    u32 r1_out = r1_in;

    if (obj->StepInitialized == 0) {
        /* First tick: enter the attack and start its step timer. */
        obj->StepInitialized = AI_STEP_INITIALIZED;
        obj->StepTimer = obj->SubStepIndex;
        return r1_out;
    }

    /* Count down the step timer; wait while it is still positive. */
    s32 timer = obj->StepTimer - 1;
    obj->StepTimer = timer;
    if (timer > 0) {
        return r1_out;
    }

    /* Step timer expired: spend one cycle. */
    s32 cyclesLeft = obj->TimerOrCycles - 1;
    obj->TimerOrCycles = cyclesLeft;

    if (cyclesLeft == 0) {
        obj->AttackStepIndex = 1;
    } else {
        /* Target panel coordinates live in the target object at +0x12 (X) and +0x13 (Y). */
        BattleObject *target = obj->TargetObjectPtr;
        u32 panelX = target->PanelX;
        u32 panelY = target->PanelY;
        r1_out = panelY;

        if (call_object_isValidPanel_sub_80FF3C4(panelX, panelY) != 0) {
            obj->TargetPanelX = panelX;
            obj->TargetPanelY = panelY;
        } else {
            obj->AttackStepIndex = 1;
        }
    }

    obj->StepAndInitFlag = AI_ATTACK_STEP_HIT;
    return r1_out;
}

Next aiAttack_retargetPanelStep_80FF3C4(void) {
    ai_attack_tick_sub_80FF3C4(G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackWindupTick ── */
enum {
    ATTACK_WINDUP_ANIM = 0x11,
    ATTACK_WINDUP_FRAMES = 7,
    ATTACK_WINDUP_DONE = 0x18 /* written to AttackStep when the timer runs out */
};

/* Result of one wind-up tick: the value handed back to the caller and the
 * carry and overflow conditions the caller can branch on. */

/* One frame of an AI attack's wind-up. The first tick starts the wind-up animation
 * and its timer; later ticks count the timer down and, once it expires, arm AttackStep.
 * The first tick leaves carry and overflow as the caller had them; later ticks set
 * them from the countdown. */
AttackWindupResult attack_windup_tick_ai_attackWindupTick(BattleObject *object, AIAttackVars *attack_vars, bool carry,
                                                          bool overflow) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = ATTACK_WINDUP_ANIM;
        attack_vars->StepTimer = ATTACK_WINDUP_FRAMES;
        return (AttackWindupResult){ATTACK_WINDUP_FRAMES, carry, overflow};
    }

    u32 timer = attack_vars->StepTimer;
    u32 remaining = timer - 1;
    attack_vars->StepTimer = remaining;
    /* Borrow only from an empty timer; a 16-bit timer minus one never overflows. */
    bool no_borrow = timer >= 1;
    if ((s32)remaining > 0) {
        return (AttackWindupResult){remaining, no_borrow, false};
    }

    /* The original stores AttackStep as one 16-bit write, so the byte after it
     * (StepInitialized) is cleared too. */
    attack_vars->AttackStep = ATTACK_WINDUP_DONE;
    attack_vars->StepInitialized = 0;
    return (AttackWindupResult){ATTACK_WINDUP_DONE, no_borrow, false};
}

Next ai_attackWindupTick(void) {
    AttackWindupResult r =
        attack_windup_tick_ai_attackWindupTick(G(BattleObject, R5), G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_jumpArcAndLandTick_80FF42E ── */
/* Advance the attack's jump arc for one frame: launch on the first call, then
 * rise/fall until the step timer runs out and pick the landing step.
 *
 * obj:            the attacking BattleObject
 * vars:           the AI attack state
 * incoming_value: the caller's value, returned unchanged on the launch frame
 *
 * Returns ZVelocity on the per-frame path, incoming_value on the launch path.
 */
u32 advance_attack_step_sub_80FF42E(BattleObject *obj, AIAttackVars *vars, u32 incoming_value) {
    enum {
        /* length of the jump; not an intro wait, so it has its own name */
        JUMP_DURATION_FRAMES = 10,
        /* upward fixed-point velocity at take-off */
        JUMP_LAUNCH_Z_VELOCITY = 0xC0000,
        /* step entered on landing when the attack step index is nonzero;
         * the shared step names do not cover this value */
        AI_ATTACK_STEP_LAND_INDEXED = 0x20
    };
    s32 timer;
    u32 z_velocity;

    if (vars->StepInitialized == 0) {
        /* First frame: mark the attack as active, start the jump
         * animation, and give the object an upward velocity. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_PANEL_MOVE;
        obj->ZVelocity = JUMP_LAUNCH_Z_VELOCITY;
        vars->StepTimer = JUMP_DURATION_FRAMES;
        return incoming_value;
    }

    /* Later frames: move by the vertical velocity (the whole 32-bit height
     * word), then count the step timer down. */
    z_velocity = obj->ZVelocity;
    *(u32 *)&obj->Z += z_velocity;

    timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer > 0) {
        return z_velocity;
    }

    /* Timer has run out: pick the landing step. The halfword store covers
     * AttackStep and also clears StepInitialized. */
    if (vars->AttackStepIndex != 0) {
        *(u16 *)&vars->AttackStep = AI_ATTACK_STEP_LAND_INDEXED;
    } else {
        *(u16 *)&vars->AttackStep = AI_ATTACK_STEP_PANEL_MOVE;
    }

    return z_velocity;
}

Next aiAttack_jumpArcAndLandTick_80FF42E(void) {
    advance_attack_step_sub_80FF42E(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_blinkTargetPanelThenStep8_80FF46A ── */
/* Panel-highlight cadence: the highlight runs while bit 2 of the charge count is clear,
 * i.e. during the first half of each 8-cycle pulse. */
#define CHARGE_PULSE_HALF_MASK 0x4

highlight_result highlight_panel(u32 panel, u32 arg1);

/* Charge-attack step for the AI attack object: blink the target panel while the step timer
 * runs down. Returns the highlight call's result when it runs, otherwise a result that
 * carries the passed-in second value. */
highlight_result update_charge_attack_sub_80FF46A(AIAttackVars *obj, u32 passedValue) {
    highlight_result highlight = {passedValue, 0};

    /* First step of an attack: switch to the charge element and reset the timers. */
    if (obj->StepInitialized == 0) {
        obj->StepInitialized = AI_STEP_INITIALIZED;
        obj->StepTimer = obj->AttackBoost2;
        obj->ChargeCycles = 0;
        return highlight;
    }

    /* Count one charge cycle. The panel highlight runs during the first half of each 8-cycle pulse. */
    obj->ChargeCycles++;
    if ((obj->ChargeCycles & CHARGE_PULSE_HALF_MASK) == 0) {
        highlight = highlight_panel(obj->TargetPanelX, obj->TargetPanelY);
    }

    /* Count down the step timer; when it reaches zero or below, arm the attack step. */
    s32 timer = obj->StepTimer - 1;
    obj->StepTimer = timer;
    if (timer <= 0) {
        /* The step constant covers two bytes: low byte to AttackStep, high byte to StepInitialized. */
        obj->AttackStep = AI_ATTACK_STEP_NEXT_STEP & 0xFF;
        obj->StepInitialized = AI_ATTACK_STEP_NEXT_STEP >> 8;
    }

    return highlight;
}

Next aiAttack_blinkTargetPanelThenStep8_80FF46A(void) {
    update_charge_attack_sub_80FF46A(G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToFuturePanelThenWait_80FF4A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_80FF4A0(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80FF4A0(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_80FF4A0(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_sub_80FF4A0(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_80FF4A0(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_80FF4A0(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_80FF4A0(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);
typedef struct {
    bool c;
    bool v;
} call_battle_statusListClaimSlot_801DC7C_result_sub_80FF4A0;
/* generated wrapper: battle_statusListClaimSlot_801DC7C calls its typed function claim_status_slot directly (C values, no guest registers) */
static inline call_battle_statusListClaimSlot_801DC7C_result_sub_80FF4A0
call_battle_statusListClaimSlot_801DC7C_sub_80FF4A0(u32 param0, u32 param1, BattleObject *object) {
    StatusSlotClaim result = claim_status_slot(param0, param1, object);
    return (call_battle_statusListClaimSlot_801DC7C_result_sub_80FF4A0){
        (u32)result.status.cmp_a >= (u32)result.status.cmp_b,
        ((((u32)result.status.cmp_a ^ (u32)result.status.cmp_b) &
          ((u32)result.status.cmp_a ^ ((u32)result.status.cmp_a - (u32)result.status.cmp_b))) >>
         31) != 0};
}

enum {
    FLAGS_CLEARED_ON_ARRIVAL_aiAttack_moveToFuturePanelThenWait_80FF4A0 =
        0x40,                       /* object flag cleared once the object is on its new panel */
    SECOND_CLEARED_FLAG_BIT = 0x16, /* object flag cleared after the moving flag is set */
    ATTACK_STEP_AFTER_WAIT_aiAttack_moveToFuturePanelThenWait_80FF4A0 =
        0x24 /* attack step entered when the wait timer runs out */
};

/* aiAttack_moveToFuturePanelThenWait_80FF4A0: 080FF4A0-080FF504 THUMB, bn6f asm31.s:163031
 * Attack-step handler. On the first pass, start the attack: move the object to its future panel,
 * set its animation, collision and status slot, and arm the step timer. On later passes, count
 * the step timer down and move on to the next attack step when it is no longer above 1.
 * No caller reads the result. */
AttackStepResult_sub_80FF4A0 attack_step_sub_80FF4A0(BattleObject *obj, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        /* Mark the element, set the animation and move the object onto its future panel. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_DASH;
        u32 panel_x = obj->FuturePanelX;
        u32 panel_y = obj->FuturePanelY;
        obj->PanelX = panel_x;
        obj->PanelY = panel_y;

        call_object_removePanelReserve_sub_80FF4A0(panel_x, panel_y, (uintptr_t)obj);
        call_object_setCoordinatesFromPanels_sub_80FF4A0(obj);
        call_object_updateCollisionPanels_sub_80FF4A0(obj);
        obj->ZCoord = 0;
        call_sprite_hasShadow_sub_80FF4A0((ObjectHeader *)obj);
        call_object_clearFlag_sub_80FF4A0(FLAGS_CLEARED_ON_ARRIVAL_aiAttack_moveToFuturePanelThenWait_80FF4A0, obj);
        call_object_setFlag1_sub_80FF4A0(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
        call_object_clearFlag_sub_80FF4A0(1u << SECOND_CLEARED_FLAG_BIT, obj);
        call_object_setCollisionRegion_sub_80FF4A0(1, obj);
        call_battle_statusListClaimSlot_801DC7C_sub_80FF4A0(0, 0, obj);

        attack->StepTimer = AI_ATTACK_STEP_TIMER_VELOCITY_STEP;
    } else {
        /* Count the step timer down. */
        u32 timer = attack->StepTimer;
        attack->StepTimer = timer - 1;

        if (timer < AI_ATTACK_STEP_TIMER_START_STEP) {
            /* Timer expired: go to the next attack step. */
            attack->StepAndInitFlag = ATTACK_STEP_AFTER_WAIT_aiAttack_moveToFuturePanelThenWait_80FF4A0;
        }
    }
    return (AttackStepResult_sub_80FF4A0){0};
}

/* Thin adapter: battle object and its AI attack vars. */
Next aiAttack_moveToFuturePanelThenWait_80FF4A0(void) {
    attack_step_sub_80FF4A0(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepUpdate ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* One frame of a timed attack step.
 * First frame: mark the step as started, switch to animation 0 and load the step
 * timer with the attack's duration (C/V stay as they were).
 * Later frames: count the timer down, and leave the attack state once it expires.
 * Only on expiry are leftover, objectFlags and aiData updated. */
AttackStepResult_ai_attackStepUpdate update_attack_step_ai_attackStepUpdate(BattleObject *obj, AIAttackVars *attack,
                                                                            bool carry, bool overflow, u32 *leftover,
                                                                            u32 *objectFlags, u32 *aiData) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;

        u16 duration = attack->AttackDuration;
        attack->StepTimer = duration;
        return (AttackStepResult_ai_attackStepUpdate){duration, 0, carry, overflow};
    }

    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;

    if (remaining > 0) {
        /* The timer is 16-bit, so this decrement neither borrows nor overflows. */
        return (AttackStepResult_ai_attackStepUpdate){remaining, remaining, true, false};
    }

    /* Time is up. */
    ExitAttackResult exitState = exit_attack_state_object_exitAttackState(obj);
    *leftover = exitState.ai_or_collision_data;
    *objectFlags = (*objectFlags & exitState.keep_mask) | exitState.object_flags;
    *aiData = (*aiData & exitState.keep_mask) | exitState.ai_data;
    return (AttackStepResult_ai_attackStepUpdate){0, 0, exitState.carry != 0, false};
}

Next ai_attackStepUpdate(void) {
    AttackStepResult_ai_attackStepUpdate result = update_attack_step_ai_attackStepUpdate(
        G(BattleObject, R5), G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG(), &R1, &R2, &R3);

    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── sub_80FF528 ── */
/*
 * sub_80FF528: CircusMan panel picker: GetPositiveSignedRNG % count (svc 6) over the candidates.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080FF528-080FF614 THUMB, bn6f asm31.s:164997). Contract: inputs r0 r2 r3 r5 lr; outputs nz c v r0 r1 r2 r3
 * r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80FF528_typed) */
static Next L_sub_80FF528(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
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
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
L_080FF528:;
    /* 080FF528: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080FF52A: sub sp, sp, #0x24 */
    SP = SP - 0x24;
    /* 080FF52C: str r0, [sp] */
    ST32(SP, r0);
    /* 080FF52E: str r2, [sp,#4] */
    ST32(SP + 4, r2);
    /* 080FF530: str r3, [sp,#8] */
    ST32(SP + 8, r3);
    /* 080FF532: mov r4, #0 */
    r4 = 0;
L_080FF534:;
    /* 080FF534: ldr r2, off_80FF600 // =byte_80FF604 */
    r2 = A_byte_80FF604;
    /* 080FF536: mov r1, r4 */
    r1 = r4;
    /* 080FF538: lsl r1, r1, #1 */
    r1 = (r1 << 1);
    /* 080FF53A: add r2, r2, r1 */
    r2 = r2 + r1;
    /* 080FF53C: mov r1, #0 */
    r1 = 0;
    /* 080FF53E: ldrsb r0, [r2,r1] */
    r0 = LDS8(r2 + r1);
    /* 080FF540: mov r1, #0x1 // (byte_80FF605 - 0x80ff604) */
    r1 = (A_byte_80FF605 - 0x80FF604);
    /* 080FF542: ldrsb r1, [r2,r1] */
    r1 = LDS8(r2 + r1);
    /* 080FF544: ldrb r2, [r5,#0x12] */
    r2 = LD8(r5 + 0x12);
    /* 080FF546: ldrb r3, [r5,#0x13] */
    r3 = LD8(r5 + 0x13);
    /* 080FF548: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 080FF54A: add r1, r1, r3 */
    r1 = r1 + r3;
    /* 080FF54C: bl object_reservePanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80FF550 | 1u;
        CALL_LEAF(object_reservePanel, 0x80FF550);
        SYNC_CHECK(0x80FF550, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80FF550);
    }
    /* 080FF550: add r4, #1 */
    r4 = r4 + 1;
    /* 080FF552: cmp r4, #8 */
    if ((s32)r4 < (s32)8) {
        goto L_080FF534;
    }
    /* 080FF554: blt loc_80FF534 */
    /* 080FF556: ldr r2, [sp,#4] */
    r2 = LD32(SP + 4);
    /* 080FF558: ldr r3, [sp,#8] */
    r3 = LD32(SP + 8);
    /* 080FF55A: add r7, sp, #0xc */
    r7 = SP + 0xC;
    /* 080FF55C: bl object_getPanelsExceptCurrentFiltered */
    {
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5, R6) LR = (u32)0x80FF560 | 1u;
        CALL_LEAF(object_getPanelsExceptCurrentFiltered, 0x80FF560);
        SYNC_CHECK(0x80FF560, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FF560);
    }
    /* 080FF560: mov r6, r0 */
    r6 = r0;
    /* 080FF562: mov r4, #0 */
    r4 = 0;
L_080FF564:;
    /* 080FF564: ldr r2, off_80FF600 // =byte_80FF604 */
    r2 = A_byte_80FF604;
    /* 080FF566: mov r1, r4 */
    r1 = r4;
    /* 080FF568: lsl r1, r1, #1 */
    r1 = (r1 << 1);
    /* 080FF56A: add r2, r2, r1 */
    r2 = r2 + r1;
    /* 080FF56C: mov r1, #0 */
    r1 = 0;
    /* 080FF56E: ldrsb r0, [r2,r1] */
    r0 = LDS8(r2 + r1);
    /* 080FF570: mov r1, #0x1 // (byte_80FF605 - 0x80ff604) */
    r1 = (A_byte_80FF605 - 0x80FF604);
    /* 080FF572: ldrsb r1, [r2,r1] */
    r1 = LDS8(r2 + r1);
    /* 080FF574: ldrb r2, [r5,#0x12] */
    r2 = LD8(r5 + 0x12);
    /* 080FF576: ldrb r3, [r5,#0x13] */
    r3 = LD8(r5 + 0x13);
    /* 080FF578: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 080FF57A: add r1, r1, r3 */
    r1 = r1 + r3;
    /* 080FF57C: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80FF580 | 1u;
        CALL_LEAF(object_removePanelReserve, 0x80FF580);
        SYNC_CHECK(0x80FF580, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80FF580);
    }
    /* 080FF580: add r4, #1 */
    r4 = r4 + 1;
    /* 080FF582: cmp r4, #4 */
    if ((s32)r4 < (s32)4) {
        goto L_080FF564;
    }
    /* 080FF584: blt loc_80FF564 */
    /* 080FF586: tst r6, r6 */
    if ((r6 & r6) != 0) {
        goto L_080FF596;
    }
    /* 080FF588: bne loc_80FF596 */
    /* 080FF58A: ldr r2, [sp,#4] */
    r2 = LD32(SP + 4);
    /* 080FF58C: ldr r3, [sp,#8] */
    r3 = LD32(SP + 8);
    /* 080FF58E: add r7, sp, #0xc */
    r7 = SP + 0xC;
    /* 080FF590: bl object_getPanelsExceptCurrentFiltered */
    {
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80FF594 | 1u;
        CALL_LEAF(object_getPanelsExceptCurrentFiltered, 0x80FF594);
        SYNC_CHECK(0x80FF594, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FF594);
    }
    /* 080FF594: mov r6, r0 */
    r6 = r0;
L_080FF596:;
    /* 080FF596: mov r4, #4 */
    r4 = 4;
L_080FF598:;
    /* 080FF598: ldr r2, off_80FF600 // =byte_80FF604 */
    r2 = A_byte_80FF604;
    /* 080FF59A: mov r1, r4 */
    r1 = r4;
    /* 080FF59C: lsl r1, r1, #1 */
    r1 = (r1 << 1);
    /* 080FF59E: add r2, r2, r1 */
    r2 = r2 + r1;
    /* 080FF5A0: mov r1, #0 */
    r1 = 0;
    /* 080FF5A2: ldrsb r0, [r2,r1] */
    r0 = LDS8(r2 + r1);
    /* 080FF5A4: mov r1, #0x1 // (byte_80FF60D - 0x80ff60c) */
    r1 = (A_byte_80FF60D - 0x80FF60C);
    /* 080FF5A6: ldrsb r1, [r2,r1] */
    r1 = LDS8(r2 + r1);
    /* 080FF5A8: ldrb r2, [r5,#0x12] */
    r2 = LD8(r5 + 0x12);
    /* 080FF5AA: ldrb r3, [r5,#0x13] */
    r3 = LD8(r5 + 0x13);
    /* 080FF5AC: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 080FF5AE: add r1, r1, r3 */
    r1 = r1 + r3;
    /* 080FF5B0: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80FF5B4 | 1u;
        CALL_LEAF(object_removePanelReserve, 0x80FF5B4);
        SYNC_CHECK(0x80FF5B4, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80FF5B4);
    }
    /* 080FF5B4: add r4, #1 */
    r4 = r4 + 1;
    /* 080FF5B6: cmp r4, #8 */
    if ((s32)r4 < (s32)8) {
        goto L_080FF598;
    }
    /* 080FF5B8: blt loc_80FF598 */
    /* 080FF5BA: tst r6, r6 */
    if ((r6 & r6) != 0) {
        goto L_080FF5E2;
    }
    /* 080FF5BC: bne loc_80FF5E2 */
    /* 080FF5BE: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 080FF5C0: ldrb r0, [r0,#0x13] */
    r0 = LD8(r0 + 0x13);
    /* 080FF5C2: ldr r2, [sp,#4] */
    r2 = LD32(SP + 4);
    /* 080FF5C4: ldr r3, [sp,#8] */
    r3 = LD32(SP + 8);
    /* 080FF5C6: add r7, sp, #0xc */
    r7 = SP + 0xC;
    /* 080FF5C8: bl object_getPanelsIgnoreColumnFiltered */
    {
        R0 = r0;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80FF5CC | 1u;
        CALL_LEAF(object_getPanelsIgnoreColumnFiltered, 0x80FF5CC);
        SYNC_CHECK(0x80FF5CC, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80FF5CC);
    }
    /* 080FF5CC: mov r6, r0 */
    r6 = r0;
    /* 080FF5CE: tst r6, r6 */
    if ((r6 & r6) != 0) {
        goto L_080FF5E2;
    }
    /* 080FF5D0: bne loc_80FF5E2 */
    /* 080FF5D2: ldr r2, [sp,#4] */
    r2 = LD32(SP + 4);
    /* 080FF5D4: ldr r3, [sp,#8] */
    r3 = LD32(SP + 8);
    /* 080FF5D6: add r7, sp, #0xc */
    r7 = SP + 0xC;
    /* 080FF5D8: bl object_getPanelsExceptCurrentFiltered */
    {
        R2 = r2;
        R3 = r3;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R4, R5) LR = (u32)0x80FF5DC | 1u;
        CALL_LEAF(object_getPanelsExceptCurrentFiltered, 0x80FF5DC);
        SYNC_CHECK(0x80FF5DC, R4, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80FF5DC);
    }
    /* 080FF5DC: mov r6, r0 */
    r6 = ADDS(r0, 0);
    /* 080FF5DE: tst r6, r6 */
    if ((r6 & r6) == 0) {
        goto L_080FF5F6;
    }
    /* 080FF5E0: beq loc_80FF5F6 */
L_080FF5E2:;
    /* 080FF5E2: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80FF5E6 | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x80FF5E6);
        SYNC_CHECK(0x80FF5E6, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80FF5E6);
    }
    /* 080FF5E6: mov r1, r6 */
    r1 = ADDS(r6, 0);
    /* 080FF5E8: svc 6 */
    SWI(6);
    /* 080FF5EA: add r0, sp, #0xc */
    r0 = SP + 0xC;
    /* 080FF5EC: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 080FF5EE: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 080FF5F0: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 080FF5F2: lsr r0, r0, #0x1d */
    {
        u32 t = (r0 >> 29);
        c = ((r0 >> 28) & 1);
        r0 = t;
    }
    nz = r0;
    /* 080FF5F4: b loc_80FF5FA */
    goto L_080FF5FA;
L_080FF5F6:;
    /* 080FF5F6: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080FF5F8: b loc_80FF5FA */
    goto L_080FF5FA;
L_080FF5FA:;
    /* 080FF5FA: add sp, sp, #0x24 */
    SP = SP + 0x24;
    /* 080FF5FC: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r2, r3, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80FF528_typed(u32 a0, u32 a2, u32 a3, u32 a5) {
    R0 = a0;
    R2 = a2;
    R3 = a3;
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_80FF528);
    LR = return_address;
    return R0;
}

/*
 * sub_80FF528(r0 = a0, r2 = a2, r3 = a3, r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80FF528(void) {
    R0 = sub_80FF528_typed(R0, R2, R3, R5);
    return DONE;
}

/* ── ai_circusManPickRandomColumnPanel_80FF614 ── */
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
PanelColumnScan scan_panel_column_with_object_get_panel_data_offset_address(u32 object, u8 *panel_id_list,
                                                                            u32 wanted_set, u32 wanted_clear,
                                                                            u32 *object_get_panel_data_offset_address,
                                                                            u32 *checked_index_value);
PositiveRngResult step_positive_rng(void);

/* ai_circusManPickRandomColumnPanel_80FF614: picks at random one panel passing the panel filters in the
 * column chosen by the battle object's alliance, preferring rows other than the object's own. */

enum {
    PANEL_LIST_BYTES_ai_circusManPickRandomColumnPanel_80FF614 = 0x18, /* room for the list of passing panels */
    PANEL_COLUMN_MASK_ai_circusManPickRandomColumnPanel_80FF614 =
        0x7 /* packed panel: column in the low bits, row in the high nibble */
};

typedef struct {
    u32 column;             /* 0 if no panel was found */
    u32 row;                /* the second query's last row value if no panel was found */
    u32 quotient_magnitude; /* |RNG / count|, or what the second query left if no panel was found */
} PanelPick_ai_circusManPickRandomColumnPanel_80FF614;

/* Picks a random entry from a list of `count` packed panels (index is RNG % count). */
static PanelPick_ai_circusManPickRandomColumnPanel_80FF614 pick_random_list_entry(const u8 *list, u32 count) {
    PanelPick_ai_circusManPickRandomColumnPanel_80FF614 pick;
    s32 number = step_positive_rng().value;
    BiosDivision division = bios_divide(number, count);
    u32 packed = list[division.remainder];

    pick.column = packed & PANEL_COLUMN_MASK_ai_circusManPickRandomColumnPanel_80FF614;
    pick.row = packed >> 4;
    pick.quotient_magnitude = division.magnitude;
    return pick;
}

static PanelPick_ai_circusManPickRandomColumnPanel_80FF614 pick_random_panel_in_column(u32 required_flags,
                                                                                       u32 forbidden_flags,
                                                                                       BattleObject *obj) {
    PanelPick_ai_circusManPickRandomColumnPanel_80FF614 pick;
    PanelColumnScan scan;
    u8 panels[PANEL_LIST_BYTES_ai_circusManPickRandomColumnPanel_80FF614];
    u32 count, panel_data_address, checked_index;

    /* first try every row except the object's own; the column comes from a ROM table indexed by alliance */
    count = scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(circus_man_columns[obj->Alliance], obj->PanelY,
                                                                        required_flags, forbidden_flags, panels);
    if (count != 0) {
        return pick_random_list_entry(panels, count);
    }

    /* nothing there: query the whole column */
    panel_data_address = required_flags;
    checked_index = forbidden_flags;
    scan = scan_panel_column_with_object_get_panel_data_offset_address(circus_man_columns[obj->Alliance], panels,
                                                                       required_flags, forbidden_flags,
                                                                       &panel_data_address, &checked_index);
    if (scan.count != 0) {
        return pick_random_list_entry(panels, scan.count);
    }

    pick.column = scan.count;
    pick.row = scan.last_row_value;
    pick.quotient_magnitude = checked_index;
    return pick;
}

Next ai_circusManPickRandomColumnPanel_80FF614(void) {
    /* the row-skipping scan runs register code that can change r4 and r5, which the original keeps */
    u32 saved_r4 = R4, object = R5;
    PanelPick_ai_circusManPickRandomColumnPanel_80FF614 pick = pick_random_panel_in_column(R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.quotient_magnitude;
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_endRelatedObjectAnims ── */
EndAnimResult end_anim_and_refresh(BattleObject *object, u32 secondValue, u32 paletteRecord, u32 lastUpdateValue,
                                   bool carry, bool overflow);

/* battle_endRelatedObjectAnims: end the current animation of the battle object's
 * related object and of its "extra vars" object, skipping either one when its
 * pointer is NULL. */

/* second_value is set from the last end_object_current_anim call; it stays as it is when there is none.
 * palette_record is set from the last end_anim_and_refresh call; it stays as it is when there is none.
 * last_update_value is set from the last end_anim_and_refresh call; it stays as it is when there is none. */
void battle_end_related_object_anims_with_second_value(BattleObject *obj, u32 *second_value, u32 *palette_record,
                                                       u32 *last_update_value) {
    /* The carry/overflow arguments only shape the returned flags, which nothing here uses. */
    BattleObject *related = obj->RelatedObject2Ptr;
    if (related != NULL) {
        EndAnimResult anim_result =
            end_anim_and_refresh(related, *second_value, *palette_record, *last_update_value, false, false);
        *last_update_value = anim_result.lastUpdateValue;
        *palette_record = anim_result.paletteRecord;
        *second_value = anim_result.secondValue;
    }

    BattleObject *extra = obj->ExtraObject60;
    if (extra != NULL) {
        EndAnimResult anim_result_again =
            end_anim_and_refresh(extra, *second_value, *palette_record, *last_update_value, false, false);
        *last_update_value = anim_result_again.lastUpdateValue;
        *palette_record = anim_result_again.paletteRecord;
        *second_value = anim_result_again.secondValue;
    }
}

/* The same for callers that do not need second_value. */
void battle_end_related_object_anims(BattleObject *obj) {
    u32 last_update_value = 0;
    u32 palette_record = 0;
    u32 second_value = 0;
    battle_end_related_object_anims_with_second_value(obj, &second_value, &palette_record, &last_update_value);
}

/* inputs: r5 (battle object), lr; outputs: r1 r2 r3 r4 r5; clobbers: nz c v r0 lr */
Next battle_endRelatedObjectAnims(void) {
    u32 object = R5;
    battle_end_related_object_anims_with_second_value(G(BattleObject, R5), &R1, &R2, &R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runStepTwice_80FF680 ── */
u32 spawn_elem_with_parent(u32 panelX, u32 panelY, u32 element, u32 extraValue, u32 params, BattleObject *parent,
                           u32 damage, u32 *childSlot);

enum {
    SPAWN_PANEL_Y = 2, /* panel row both elements are spawned at */
    FIRST_SPAWN_PARAM_BIT = 0,
    SECOND_SPAWN_PARAM_BIT = 0x100 /* marks the second spawn in its parameters */
};

/* Spawn one element of the AI attack step as a child of the attacking object. */
static void spawn_attack_step_element(AIAttackVars *vars, BattleObject *parent, u32 spawn_bit, u32 *child_slot) {
    u32 step_index = vars->AttackStepIndex;
    u32 element = vars->HitElementFlags;
    u32 params = vars->AttackVariant | spawn_bit;
    BattleObject *target = vars->TargetObjectPtr;
    u32 damage = vars->DamageAndExtraDamage;

    spawn_elem_with_parent(step_index, SPAWN_PANEL_Y, element, (uintptr_t)target, params, parent, damage, child_slot);
}

/* AI attack step executor: spawns the step's element twice. */
void run_attack_steps(AIAttackVars *vars, BattleObject *parent) {
    /* First spawn: the child slot comes from the scratch word. */
    spawn_attack_step_element(vars, parent, FIRST_SPAWN_PARAM_BIT, vars->ScratchWords);

    /* Second spawn: the child slot comes from the AI attack parameter word. */
    spawn_attack_step_element(vars, parent, SECOND_SPAWN_PARAM_BIT, vars->AiAttackParams);
}

Next aiAttack_runStepTwice_80FF680(void) {
    u32 vars = R7, parent = R5, saved_r4 = R4, saved_r6 = R6;
    run_attack_steps(G(AIAttackVars, vars), G(BattleObject, parent));
    R5 = parent;
    /* The original keeps r4, r6 and r7 across the calls, so put back the entry values. */
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = vars;
    RETURN_TO_CALLER();
}

/* ── battle_findForwardUsableAttackPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_battle_findForwardUsableAttackPanel(u32 alliance) {
    return find_player_actor(alliance).actor;
}

PanelSearchResult_object_getClosestPanelMatchingRowFiltered
find_closest_panel_object_getClosestPanelMatchingRowFiltered(u32 object, u32 filterArg1, u32 filterArg2, u32 filterArg3,
                                                             u32 callerValueA, BattleObject *callerValueB);
FrontDirection front_direction_of(BattleObject *obj);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* Find the closest usable panel directly in front of the attacker that the
 * opponent occupies. Two-stage search: first the opponent's current row/panel,
 * then a dedicated attack-panel filter; adjacent rows must be clear.
 * Returns the panel (panel_x = 0 means none from the second search, or that
 * both adjacent rows passed the last check), two leftover values and self. */
ForwardPanelResult find_forward_usable_attack_panel(BattleObject *self) {
    u32 alliance = self->Alliance;

    /* The opponent's current row. */
    BattleObject *opponent = call_battle_findPlayer_battle_findForwardUsableAttackPanel(alliance ^ 1);
    u32 opponent_row = opponent->PanelY;

    /* First search: standard filter table. */
    const Rec_byte_80FF780 *standard_filter = &byte_80FF780[alliance];
    PanelSearchResult_object_getClosestPanelMatchingRowFiltered standard =
        find_closest_panel_object_getClosestPanelMatchingRowFiltered(alliance, opponent_row, standard_filter->unk_00,
                                                                     standard_filter->unk_04, 0, self);

    if (standard.position != 0) {
        u32 self_x = self->PanelX;
        u32 self_y = self->PanelY;

        /* Panel must be in our row. */
        if (standard.filterArg1 != self_y) {
            return (ForwardPanelResult){standard.position, standard.filterArg1, self_x, self, self_y};
        }

        /* Panel must be behind us (offset × front direction <= 0). */
        u32 offset_x = standard.position - self_x;
        u32 front = front_direction_of(self).facing_multiplier;
        if ((s32)(offset_x * front) > 0) {
            return (ForwardPanelResult){standard.position, standard.filterArg1, self_x, self, self_y};
        }
    }

    /* Second search: attack-panel filter table. */
    const Rec_byte_80FF794 *attack_filter = &byte_80FF794[alliance];
    PanelSearchResult_object_getClosestPanelMatchingRowFiltered attack =
        find_closest_panel_object_getClosestPanelMatchingRowFiltered(alliance, opponent_row, attack_filter->unk_00,
                                                                     attack_filter->unk_04, 0, self);

    if (attack.position == 0) {
        return (ForwardPanelResult){0, attack.filterArg1, attack.filterArg2, self, attack.filterArg3};
    }

    u32 panel_x = attack.position;
    u32 panel_y = attack.filterArg1;

    /* Check both adjacent rows (±1) using the standard filter. */
    const Rec_byte_80FF780 *row_filter = &byte_80FF780[alliance];
    u32 wanted_set = row_filter->unk_00;
    u32 wanted_clear = row_filter->unk_04;

    PanelCheckResult_object_checkPanelParameters below =
        check_panel_flags(panel_x, panel_y + 1, wanted_set, wanted_clear);
    if (below.result != 0) {
        return (ForwardPanelResult){panel_x, panel_y + 1, wanted_set, self, wanted_clear};
    }

    PanelCheckResult_object_checkPanelParameters above =
        check_panel_flags(panel_x, panel_y - 1, wanted_set, wanted_clear);
    if (above.result != 0) {
        return (ForwardPanelResult){panel_x, panel_y - 1, wanted_set, self, wanted_clear};
    }

    /* Neither adjacent row passed the filter. */
    return (ForwardPanelResult){0, panel_y - 1, wanted_set, self, wanted_clear};
}

Next battle_findForwardUsableAttackPanel(void) {
    u32 preserved = R4;
    ForwardPanelResult res = find_forward_usable_attack_panel(G(BattleObject, R5));
    R0 = res.panel_x, R1 = res.panel_y;
    R2 = res.extra_r2;
    R4 = preserved;
    R5 = (u32)(uintptr_t)res.self;
    RETURN_TO_CALLER();
}

/* ── aiAttackForwardToType5E_80FF7A4 ── */
LinkedSpawnResult_spawnType5ELinkedToObject spawn_type_5e_linked(u32 panelX, u32 panelY, u32 element, u32 spawnArg3,
                                                                 u32 spawnArg4, BattleObject *owner);

/* AI attack-state helper: spawn a type-0x5E battle object linked to the
 * attacker on the given panel, taking its element from the attack's hit element
 * flags and its last spawn argument from the attack's timer/cycle count. */
LinkedSpawnResult_spawnType5ELinkedToObject forward_attack_update(u32 panel_x, u32 panel_y, u32 spawn_extra,
                                                                  BattleObject *owner, AIAttackVars *attack_vars) {
    u32 element = attack_vars->HitElementFlags;
    u32 timer = attack_vars->TimerOrCycles;

    return spawn_type_5e_linked(panel_x, panel_y, element, spawn_extra, timer, owner);
}

Next aiAttackForwardToType5E_80FF7A4(void) {
    u32 saved_r4 = R4; /* the original push/pop preserves r4 */
    u32 saved_r5 = R5; /* the linked object is handed back unchanged */
    LinkedSpawnResult_spawnType5ELinkedToObject result =
        forward_attack_update(R0, R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_runAttackFromVars ── */
sub_80D04DA_result spawn_and_init_object_battle_spawnObject5FAtPanel_80D04DA(u32 panel_x, u32 panel_y, u32 element,
                                                                             u32 spawn_z, u32 spawn_params, u32 damage,
                                                                             BattleObject *parent);

/* Launch the attack described by the AI's attack variables: spawn the attack object at the
 * given panel with the variables' element, variant and damage, on behalf of the attacker. */
sub_80D04DA_result run_attack_from_vars(u32 panel_x, u32 panel_y, u32 spawn_z, BattleObject *attacker,
                                        AIAttackVars *vars) {
    u32 element = vars->HitElementFlags;
    u32 variant = vars->AttackVariant;
    u32 damage = vars->DamageAndExtraDamage;

    return spawn_and_init_object_battle_spawnObject5FAtPanel_80D04DA(panel_x, panel_y, element, spawn_z, variant,
                                                                     damage, attacker);
}

Next ai_runAttackFromVars(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    run_attack_from_vars(R0, R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = saved_r5; /* the attacker stays the current object */
    R6 = saved_r6;
    RETURN_TO_CALLER();
}
