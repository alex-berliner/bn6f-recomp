/*
 * battle/power_attack_setup.c
 * Picks the handler of a buster, charge or Beast power attack, and sets up the attacks of the crosses and Beast
 * forms.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── calledOnBAtkProbInit_8011764 ── */
/* register form: B-button attack handlers are reached via a computed-address bx from a jump
 * table. They have no typed C signature of their own; they take r5/r6/r7/r10, so the
 * helper sets those up and performs the call (the adapter restores r6/r7 afterwards). */
static u32 bx_handler(u32 handler, u32 battle_obj, u32 ai_data, u32 attack_vars, u32 ctx) {
    R5 = battle_obj;
    R6 = ai_data;
    R7 = attack_vars;
    R10 = ctx;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* B-button attack handler dispatch.
 *
 * Loads the battle object's AI data pointer and the B-button handler index, picks a handler
 * from a 4-entry jump table, and calls it. r6/r7/r10 are set up for the callee; r6/r7
 * are restored by the adapter (the original's push {r6,r7,lr} ... pop {r6,r7,pc}). */
u32 dispatch_b_button_attack(BattleObject *battle_obj, u32 ctx) {
    const u32 ai_data = (uintptr_t)battle_obj->AIDataPtr;
    const u32 attack_vars = ai_data + oAIData_AttackVars;
    const u8 b_button_idx = G(AIData, ai_data)->BButton;
    const u32 jump_table = A_off_80117D4;
    const u32 handler = LD32(jump_table + (b_button_idx << 2));

    return bx_handler(handler, (u32)(uintptr_t)battle_obj, ai_data, attack_vars, ctx);
}

/* calledOnBAtkProbInit_8011764(r5 = battle object, r10 = attack proc ctx) -> r0; r6/r7 preserved */
Next calledOnBAtkProbInit_8011764(void) {
    u32 saved_r6 = R6, saved_r7 = R7; /* register form: original's push {r6,r7,lr} */
    R0 = dispatch_b_button_attack(G(BattleObject, R5), R10);
    R6 = saved_r6; /* register form: original's pop {r6,r7,pc} */
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchNaviBonusHandler ── */
/* register form: the bonus handlers take the AIData pointer in r6 and its attack
 * variables in r7 (with r0 = table offset, r1 = handler address, as at the original
 * call), and this function must give its caller's r6/r7 back afterwards. */
static void call_navi_bonus_handler(u32 handler, u32 tableOffset, u32 aiData, u32 attackVars) {
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    R0 = tableOffset;
    R1 = handler;
    R6 = aiData;
    R7 = attackVars;
    GUEST_CALL_ADDR(handler);
    R6 = savedR6;
    R7 = savedR7;
}

/* Run the battle object's Navi bonus handler, chosen by the bonus index in its AI data.
 * Whatever the handler leaves in the result registers is passed on to the caller. */
void dispatch_navi_bonus(BattleObject *battleObject) {
    AIData *aiData = battleObject->AIDataPtr;
    u32 attackVars = (uintptr_t)aiData + oAIData_AttackVars;
    u32 tableOffset = aiData->NaviBonusIndex * 4;
    u32 handler = off_80117D4[tableOffset / sizeof(*off_80117D4)];

    call_navi_bonus_handler(handler, tableOffset, (uintptr_t)aiData, attackVars);
}

/* battle_dispatchNaviBonusHandler(r5 = battle object) -> whatever the handler returns */
Next battle_dispatchNaviBonusHandler(void) {
    dispatch_navi_bonus(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchBLeftAbility ── */
/* register form: the handler is called through a table and takes the attack vars
 * pointer in r7; r6 and r7 are restored afterwards, as the original's push/pop does. */
static void call_b_left_ability_handler(u32 tableOffset, u32 handler, u32 attackVars) {
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    R0 = tableOffset;
    R1 = handler;
    R7 = attackVars;
    GUEST_CALL_ADDR(handler);

    R6 = savedR6;
    R7 = savedR7;
}

/* Run the handler for the AI's B+Left ability, picked by ability id from the jump table.
 * Whatever the handler leaves in the result registers is passed on to the caller. */
void dispatch_b_left_ability(AIData *aiData) {
    u32 tableOffset = aiData->BLeftAbility * 4;
    u32 handler = off_80117D4[tableOffset / sizeof(*off_80117D4)];

    call_b_left_ability_handler(tableOffset, handler, (u32)(uintptr_t)aiData + oAIData_AttackVars);
}

/* ai_dispatchBLeftAbility(r6 = AI data) */
Next ai_dispatchBLeftAbility(void) {
    dispatch_b_left_ability(G(AIData, R6));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBusterAtkHandler ── */
/* battle_dispatchBusterAtkHandler: 080117A4-080117BA THUMB, bn6f asm00_2.s:6369.
 * Looks up the buster attack handler for the object's BPwrAtk in the table at
 * A_off_80117D4 and calls it with the AI attack variables set up. */

/* Calls the handler through its code address with the given guest register state.
 * r0 is the table offset (BPwrAtk * 4), as in the original. */
static void call_buster_handler(u32 handler, u32 table_offset, u32 battle_object, u32 ai_data, u32 attack_vars,
                                u32 r10_value) {
    /* register form: the handler reads its arguments from the guest registers and is reached through a code address */
    R0 = table_offset;
    R1 = handler;
    R5 = battle_object;
    R6 = ai_data;
    R7 = attack_vars;
    R10 = r10_value;
    GUEST_CALL_ADDR(handler);
}

void dispatch_buster_attack(BattleObject *battle_object, u32 r10_value) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 attack_vars = (uintptr_t)ai_data + oAIData_AttackVars;
    u32 table_offset = ai_data->BPwrAtk << 2;
    u32 handler = off_80117D4[table_offset / sizeof(*off_80117D4)];
    call_buster_handler(handler, table_offset, (u32)(uintptr_t)battle_object, (uintptr_t)ai_data, attack_vars,
                        r10_value);
}

Next battle_dispatchBusterAtkHandler(void) {
    /* register form: the handler overwrites r6, r7 and lr, and the original restores r6, r7 from the stack and returns through the saved lr */
    u32 caller_r6 = R6, caller_r7 = R7, caller_lr = LR;
    dispatch_buster_attack(G(BattleObject, R5), R10);
    R6 = caller_r6;
    R7 = caller_r7;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBPwrAtkHandler ── */
/* Battle "B+power attack" AI dispatcher.
 *
 * r0 holds the attack step id; it indexes a table of per-step handler routines
 * (A_off_80117D4) built into the battle AI. Before the handler runs we hand it:
 *   r5 = the acting battle object,
 *   r6 = its AI data block,
 *   r7 = the attack-variable area inside that AI data block (aiData + oAIData_AttackVars),
 * with r10 and everything else untouched. r0 itself is consumed by the table
 * lookup: the handler receives the table entry (its own Thumb address) in r0.
 *
 * The handler's register side effects belong to our caller: r0 is the handler's
 * return value, r5/r8-r12 flow through, and r6/r7 are restored by the entry
 * push/pop, so the dispatcher preserves the caller's r6/r7.
 */

/* register form: the handler is reached through a jump-table address
 * (mov lr, pc; bx r0), and its r5..r12 results must flow straight through to
 * the dispatcher's caller, so the guest registers are set up and left in place
 * around the call. r6/r7 are restored afterwards, matching the original's
 * push {r6,r7} / pop {r6,r7}. */
static u32 call_attack_handler(u32 handler, u32 object, u32 aiData, u32 attackVars, u32 callerR6, u32 callerR7) {
    R0 = handler; /* the handler finds its own address in r0 */
    R5 = object;
    R6 = aiData;
    R7 = attackVars;
    GUEST_CALL_ADDR(handler);
    R6 = callerR6;
    R7 = callerR7;
    return R0;
}

/* Run attack step `step` for battle `object`; returns the handler's r0. */
u32 dispatch_bpwr_attack(u32 step, BattleObject *object, u32 callerR6, u32 callerR7) {
    AIData *aiData = object->AIDataPtr;
    u32 attackVars = (uintptr_t)aiData + oAIData_AttackVars;
    u32 handler = off_80117D4[step];
    return call_attack_handler(handler, (u32)(uintptr_t)object, (uintptr_t)aiData, attackVars, callerR6, callerR7);
}

Next battle_dispatchBPwrAtkHandler(void) {
    R0 = dispatch_bpwr_attack(R0, G(BattleObject, R5), R6, R7);
    RETURN_TO_CALLER();
}

/* ── nullsub_44 ── */
/*
 * nullsub_44: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08011A24-08011A26 THUMB, bn6f asm00_2.s:6735). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_44_typed) */
static Next L_nullsub_44(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_08011A24:;
    /* 08011A24: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_44_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_44);
    LR = return_address;
}

/*
 * nullsub_44() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_44(void) {
    nullsub_44_typed();
    return DONE;
}

/* ── megamanChargeShotBPwrAtk_init_8011A26 ── */
u32 roll_navi_stat_pick(BattleObject *battle_object);
u32 clear_attack_vars(AIAttackVars *attack_vars);
ChargeShotSetup setup_charge_shot(BattleObject *navi_addr, BattleObject *navi, AIAttackVars *attack_vars);
BeastDamageCap evaluate_beast_damage_cap(BattleObject *battle_object);
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
PositiveRngResult step_positive_rng(void);

enum {
    SHOT_OUTCOME_NONE = 1, /* what the bugs of the Navi make of the shot */
    SHOT_OUTCOME_BUSTER_BUG = 2,
    NAVI_STAT_CHANCE_BOOST = 0x4D,
    LARGE_CHANCE_BOOST = 30,
    LARGE_BOOST_ODDS = 8, /* a large boost comes 1 time in 8, a small one every other time */
    SMALL_BOOST_ODDS = 2,
    CHARGE_SHOT_ATTACK = 0x11
};

/* The boost of this shot: the Navi's own one if the dice say so, or 0. */
static u32 roll_charge_shot_boost(BattleObject *navi) {
    u32 boost = read_alliance_navi_stat(navi, NAVI_STAT_CHANCE_BOOST).value;

    if (boost != 0) {
        u32 odds = boost < LARGE_CHANCE_BOOST ? SMALL_BOOST_ODDS : LARGE_BOOST_ODDS;
        if (step_positive_rng().value % odds != 0) {
            return 0;
        }
    }
    return boost;
}

/* Set up MegaMan's charge shot. Returns the number of the attack. */
u32 init_charge_shot(BattleObject *navi, AIAttackVars *attack_vars) {
    u32 outcome = roll_navi_stat_pick(navi);

    if (outcome == SHOT_OUTCOME_NONE) {
        return clear_attack_vars(attack_vars);
    }
    if (outcome == SHOT_OUTCOME_BUSTER_BUG) {
        return setup_charge_shot(navi, navi, attack_vars).result;
    }

    attack_vars->Damage = evaluate_beast_damage_cap(navi).damage_cap;
    attack_vars->HitElementFlags = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackBoost2 = roll_charge_shot_boost(navi);
    attack_vars->AttackVariant = 0;
    return CHARGE_SHOT_ATTACK;
}

/* megamanChargeShotBPwrAtk_init_8011A26(r5 = Navi, r7 = attack variables) -> r0 = attack */
Next megamanChargeShotBPwrAtk_init_8011A26(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = init_charge_shot(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── busterBugChargeShotDamageCalcHappensHere_8011A7E ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
BattleEmotion forward_battle_emotion(u32 alliance);
PositiveRngResult step_positive_rng(void);

enum {
    EMOTION_FORCES_BASE_DAMAGE = 5, /* with this emotion, Attack is ignored */
    CHARGE_SHOT_RESULT = 0x16,      /* value returned to the caller */
    DEFAULT_BOOST = 6,
    DAMAGE_PER_ATTACK_LEVEL = 10, /* damage per point of attack level */
    BOOST_STAT_KEPT = 6,          /* a bonus-turns stat of 6 is kept as it is */
    RARE_BOOST_STAT_A = 9,        /* these stats keep their value with 1/8 odds */
    RARE_BOOST_STAT_B = 0x23,
    RARE_ROLL_MASK = 7,  /* low 3 bits all zero: 1 in 8 */
    COMMON_ROLL_MASK = 1 /* low bit zero: 1 in 2 */
};

/* Set up the AI attack variables for a charge shot: its damage and the
 * second attack boost, which may be randomly replaced by the default. */
ChargeShotSetup setup_charge_shot(BattleObject *navi_addr, BattleObject *navi, AIAttackVars *attack_vars) {
    u32 attack_level = get_alliance_navi_stats_byte(navi_addr, offsetof(NaviStats, Attack)) + 1;
    u32 emotion = forward_battle_emotion(navi->Alliance).emotion;
    if (emotion == EMOTION_FORCES_BASE_DAMAGE) {
        attack_level = 1;
    }
    attack_vars->Damage = attack_level * DAMAGE_PER_ATTACK_LEVEL;

    u32 bonus_turns = get_alliance_navi_stats_byte(navi_addr, offsetof(NaviStats, EmotionWindowBonusTurns));

    u32 boost = bonus_turns;
    u32 last_compared = BOOST_STAT_KEPT;
    if (bonus_turns == 0) {
        boost = DEFAULT_BOOST;
    } else if (bonus_turns != BOOST_STAT_KEPT) {
        /* keep the stat's value with 1/2 odds (1/8 for the rare stats) */
        u32 roll = step_positive_rng().value;
        u32 roll_mask = COMMON_ROLL_MASK;
        last_compared = RARE_BOOST_STAT_A;
        if (bonus_turns != RARE_BOOST_STAT_A) {
            last_compared = RARE_BOOST_STAT_B;
        }
        if (bonus_turns == RARE_BOOST_STAT_A || bonus_turns == RARE_BOOST_STAT_B) {
            roll_mask = RARE_ROLL_MASK;
        }
        if (roll & roll_mask) {
            boost = DEFAULT_BOOST;
        }
    }
    attack_vars->AttackBoost2 = boost;
    /* the boost is stored as a whole word, so the three fields after it are cleared too */
    attack_vars->TimerOrCycles = 0;
    attack_vars->SubStepIndex = 0;
    attack_vars->AttackStepIndex = 0;

    attack_vars->HitElementFlags = 0;
    attack_vars->AttackVariant = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;

    ChargeShotSetup setup = {CHARGE_SHOT_RESULT, bonus_turns, last_compared};
    return setup;
}

/* busterBugChargeShotDamageCalcHappensHere_8011A7E(r5 = battle object, r7 = AI attack vars) -> r0 */
Next busterBugChargeShotDamageCalcHappensHere_8011A7E(void) {
    ChargeShotSetup setup = setup_charge_shot(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = setup.result;
    RETURN_TO_CALLER();
}

/* ── ai_clearAttackVars ── */
/* Reset the AI opponent's per-battle attack variables to zero and report success. The return value is
 * the AI module's "done" status. */

#define AI_MODULE_DONE_STATUS 0x33

/* sub_08011ADA(r7 = AI attack vars block) -> r0 = AI_MODULE_DONE_STATUS, NZ from r0 */
u32 clear_attack_vars(AIAttackVars *attack_vars) {
    attack_vars->HitElementFlags = 0;
    attack_vars->AttackVariant = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->Damage = 0;
    /* The original clears the four bytes at 0x0C..0x0F with one 32-bit store;
     * these are the same four byte fields, cleared in the same order. */
    attack_vars->AttackBoost2 = 0;
    attack_vars->TimerOrCycles = 0;
    attack_vars->SubStepIndex = 0;
    attack_vars->AttackStepIndex = 0;
    return AI_MODULE_DONE_STATUS;
}

Next ai_clearAttackVars(void) {
    R0 = clear_attack_vars(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_setupAIAttackVars_8011AF2 ── */
u32 compute_beast_damage_cap(BattleObject *battle_object);

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

u32 is_battle_flag_0x40_set(void);

u32 allianceEntryStatus(BattleObject *battleObject);

enum {
    MAX_AI_ATTACK_DAMAGE = 5,
    NAVI_STAT_ATTACK_BOOST = 0x4D,
    NAVI_STAT_TRANSFORMATION = 0x2C,
    SPECIAL_TRANSFORMATION = 0x18,
    SPECIAL_ENTRY_STATUS = 0xD,
    NORMAL_ATTACK_TIMER = 0,
    SPECIAL_ATTACK_TIMER = 8,
    SETUP_RETURN_VALUE = 0x1E
};

/* battle_setupAIAttackVars_8011AF2: Set up AI attack variables for the current enemy. Clamps beast
 * damage to 5, zeroes auxiliary fields, queries navi stats, and picks the special sub-step with
 * timer 8 (entry status 0xD with battle flag 0x40 set, or transformation 0x18), else timer 0. */

sub_8011AF2_ret setup_ai_attack_vars_battle_setupAIAttackVars_8011AF2(BattleObject *battle_obj, AIAttackVars *ai_vars) {
    /* Compute beast damage cap and clamp it */
    s32 damage = compute_beast_damage_cap(battle_obj);
    if (damage > MAX_AI_ATTACK_DAMAGE) {
        damage = MAX_AI_ATTACK_DAMAGE;
    }
    ai_vars->Damage = damage;

    /* Clear auxiliary attack fields */
    ai_vars->ExtraDamage = 0;
    ai_vars->HitElementFlags = 0;
    ai_vars->ChargeReadyFlag = 0;
    ai_vars->AttackBoost = 0;
    ai_vars->ChipUseDelay = 0;

    /* Fetch the side's attack boost stat */
    ai_vars->BoostTimerAndStepIndexes = get_alliance_navi_stats_byte(battle_obj, NAVI_STAT_ATTACK_BOOST);
    ai_vars->AttackVariant = 0;
    ai_vars->ScratchVarWord = 0;

    /* With battle flag 0x40 set, the entry status alone can select the special sub-step;
     * otherwise the side's transformation decides. */
    bool special = false;
    u32 timer = NORMAL_ATTACK_TIMER;
    u32 compared_value = 0;
    u32 compared_with = 0;

    if (is_battle_flag_0x40_set() != 0) {
        u32 status = allianceEntryStatus(battle_obj);
        compared_value = status;
        compared_with = SPECIAL_ENTRY_STATUS;
        special = status == SPECIAL_ENTRY_STATUS;
    }

    if (!special) {
        u32 transformation = get_alliance_navi_stats_byte(battle_obj, NAVI_STAT_TRANSFORMATION);
        compared_value = transformation;
        compared_with = SPECIAL_TRANSFORMATION;
        special = transformation == SPECIAL_TRANSFORMATION;
    }

    if (special) {
        timer = SPECIAL_ATTACK_TIMER;
        ai_vars->SubStepIndex = 1;
    }
    ai_vars->TimerOrCycles = timer;

    /* Clear temp attack object pointer in AI data */
    AIData *ai_data = battle_obj->AIDataPtr;
    ai_data->TempAttackObjectPtr = NULL;

    /* return value, the zero just stored as the pointer, and the last comparison's operands */
    return (sub_8011AF2_ret){SETUP_RETURN_VALUE, 0, compared_value, compared_with};
}

Next battle_setupAIAttackVars_8011AF2(void) {
    sub_8011AF2_ret result =
        setup_ai_attack_vars_battle_setupAIAttackVars_8011AF2(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.r0;
    RETURN_TO_CALLER();
}

/* ── battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A ── */
/*
 * battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A: Proposed name: aiAttack_initAttackVarsOnEntry_8011B4A. Resets the AI attack variables of a
 * battle object when its attack step starts and sets the first step timer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011B4A-08011BA2
 * THUMB, bn6f asm00_2.s:6916). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8011B4A_typed) */
static Next L_battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A(void) {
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
L_08011B4A:;
    /* 08011B4A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011B4C: bl computeBeastDamageCap_801265A */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x8011B50 | 1u;
        CALL_LEAF(computeBeastDamageCap_801265A, 0x8011B50);
        SYNC_CHECK(0x8011B50, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8011B50);
    }
    /* 08011B50: cmp r0, #5 */
    if ((s32)r0 <= (s32)5) {
        goto L_08011B56;
    }
    /* 08011B52: ble loc_8011B56 */
    /* 08011B54: mov r0, #5 */
    r0 = 5;
L_08011B56:;
    /* 08011B56: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011B58: mov r0, #0 */
    r0 = 0;
    /* 08011B5A: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011B5C: mov r0, #0 */
    r0 = 0;
    /* 08011B5E: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011B60: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08011B62: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011B64: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08011B66: mov r1, #0x4d */
    r1 = 0x4D;
    /* 08011B68: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R5, R7) LR = (u32)0x8011B6C | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8011B6C);
        SYNC_CHECK(0x8011B6C, R5, R7);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8011B6C);
    }
    /* 08011B6C: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08011B6E: mov r1, #0 */
    r1 = 0;
    /* 08011B70: strb r1, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r1);
    /* 08011B72: mov r0, #0 */
    r0 = 0;
    /* 08011B74: str r0, [r7,#oAIAttackVars_ScratchVar] */
    ST32(r7 + oAIAttackVars_ScratchVar, r0);
    /* 08011B76: bl battle_testFlag0x40_800A8F8 */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x8011B7A | 1u;
        CALL_LEAF(battle_testFlag0x40_800A8F8, 0x8011B7A);
        SYNC_CHECK(0x8011B7A, R5, R7);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x8011B7A);
    }
    /* 08011B7A: beq loc_8011B84 */
    if (COND_EQ) {
        goto L_08011B84;
    }
    /* 08011B7C: bl battle_getAllianceEntryStatus_802E4B8 */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x8011B80 | 1u;
        CALL_LEAF(battle_getAllianceEntryStatus_802E4B8, 0x8011B80);
        SYNC_CHECK(0x8011B80, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8011B80);
    }
    /* 08011B80: cmp r0, #0xd */
    nz = SUBS(r0, 0xD);
    /* 08011B82: beq loc_8011B90 */
    if (COND_EQ) {
        goto L_08011B90;
    }
L_08011B84:;
    /* 08011B84: mov r1, #0x2c */
    r1 = 0x2C;
    /* 08011B86: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R5, R7) LR = (u32)0x8011B8A | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8011B8A);
        SYNC_CHECK(0x8011B8A, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8011B8A);
    }
    /* 08011B8A: mov r1, #0 */
    r1 = 0;
    /* 08011B8C: cmp r0, #0x17 */
    nz = SUBS(r0, 0x17);
    /* 08011B8E: bne loc_8011B96 */
    if (COND_NE) {
        goto L_08011B96;
    }
L_08011B90:;
    /* 08011B90: mov r0, #1 */
    r0 = 1;
    /* 08011B92: strb r0, [r7,#oAIAttackVars_SubStepIndex] */
    ST8(r7 + oAIAttackVars_SubStepIndex, r0);
    /* 08011B94: mov r1, #8 */
    r1 = 8;
L_08011B96:;
    /* 08011B96: strb r1, [r7,#oAIAttackVars_TimerOrCycles] */
    ST8(r7 + oAIAttackVars_TimerOrCycles, r1);
    /* 08011B98: mov r1, #0 */
    r1 = 0;
    /* 08011B9A: ldr r0, [r5,#oBattleObject_AIDataPtr] */
    r0 = LD32(r5 + oBattleObject_AIDataPtr);
    /* 08011B9C: str r1, [r0,#oAIData_TempAttackObjectPtr] */
    ST32(r0 + oAIData_TempAttackObjectPtr, r1);
    /* 08011B9E: mov r0, #0x1d */
    r0 = 0x1D;
    nz = r0;
    /* 08011BA0: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8011B4A_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A(void) {
    R0 = sub_8011B4A_typed(R5, R7);
    return DONE;
}

/* ── battle_beastPwrAtkInitVars ── */
/*
 * battle_beastPwrAtkInitVars: Initializes an enemy AI attack-vars block for a beast-power attack with base
 * damage 30 x multiplier 20 and fixed difficulty/charge settings.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011BA2-08011BD0
 * THUMB, bn6f asm00_2.s:6967). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_beastPwrAtkInitVars_typed) */
static Next L_battle_beastPwrAtkInitVars(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011BA2:;
    /* 08011BA2: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011BA4: mov r0, #0x1e */
    r0 = 0x1E;
    /* 08011BA6: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011BA8: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011BAC | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011BAC);
        SYNC_CHECK(0x8011BAC, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011BAC);
    }
    /* 08011BAC: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011BAE: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011BB0: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011BB2: mov r0, #1 */
    r0 = 1;
    /* 08011BB4: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011BB6: mov r0, #1 */
    r0 = 1;
    /* 08011BB8: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
    /* 08011BBA: mov r0, #0 */
    r0 = 0;
    /* 08011BBC: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08011BBE: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011BC0: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08011BC2: ldr r0, off_8011BCC // =0x23c */
    r0 = 0x23C;
    /* 08011BC4: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08011BC6: mov r0, #0x27 */
    r0 = 0x27;
    nz = r0;
    /* 08011BC8: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_beastPwrAtkInitVars_typed(u32 a5, u32 pointer) {
    R5 = a5;
    R7 = pointer;
    u32 return_address = LR;
    run(L_battle_beastPwrAtkInitVars);
    LR = return_address;
    return R0;
}

/*
 * battle_beastPwrAtkInitVars(r5 = a5, r7 = pointer) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_beastPwrAtkInitVars(void) {
    R0 = battle_beastPwrAtkInitVars_typed(R5, R7);
    return DONE;
}

/* ── greatfireAPwrAtk_init_8011BD0 ── */
/*
 * greatfireAPwrAtk_init_8011BD0: Setup step for the Greatfire power attack: computes its base damage with the
 * Beast Out multiplier, sets an extra damage value of 0x8A, sets the init flag, and returns the next step id
 * 0x35.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011BD0-08011BE8
 * THUMB, bn6f asm00_2.s:6995). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is greatfireAPwrAtk_init_8011BD0_typed) */
static Next L_greatfireAPwrAtk_init_8011BD0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011BD0:;
    /* 08011BD0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011BD2: mov r0, #0x32 */
    r0 = 0x32;
    /* 08011BD4: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011BD6: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011BDA | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011BDA);
        SYNC_CHECK(0x8011BDA, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011BDA);
    }
    /* 08011BDA: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011BDC: mov r0, #0x8a */
    r0 = 0x8A;
    /* 08011BDE: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011BE0: mov r0, #1 */
    r0 = 1;
    /* 08011BE2: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011BE4: mov r0, #0x35 */
    r0 = 0x35;
    nz = r0;
    /* 08011BE6: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 greatfireAPwrAtk_init_8011BD0_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_greatfireAPwrAtk_init_8011BD0);
    LR = return_address;
    return R0;
}

/*
 * greatfireAPwrAtk_init_8011BD0(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next greatfireAPwrAtk_init_8011BD0(void) {
    R0 = greatfireAPwrAtk_init_8011BD0_typed(R5, R7);
    return DONE;
}

/* ── ai_setupBeastOutAttackDamage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);
/* generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 calls its typed function add_scaled_base directly (C values, no guest registers) */
static inline u32 call_battle_beastPwrAtk_addScaledBase_8012642_ai_setupBeastOutAttackDamage(u32 base, u32 scale,
                                                                                             BattleObject *r5) {
    u32 battle_object;
    BeastScaledPower result = add_scaled_base(base, scale, r5, &battle_object);
    return result.total;
}

enum {
    BEAST_OUT_ATTACK_POWER_BASE = 10,
    BEAST_OUT_ATTACK_EXTRA_DAMAGE = 0x86,
    BEAST_OUT_ATTACK_INIT_FLAG = 2,
    BEAST_OUT_ATTACK_RESULT = 0x3A
};

/* Fill in the AI attack variables for the Beast Out attack: damage is the
 * Beast power attack value scaled from the base, plus the fixed extra damage
 * field and init flag. Returns 0x3A to the caller. */
static u32 setup_beast_out_attack_damage(BattleObject *battle_object, AIAttackVars *attack_vars) {
    u32 damage = call_battle_beastPwrAtk_addScaledBase_8012642_ai_setupBeastOutAttackDamage(
        BEAST_OUT_ATTACK_POWER_BASE, BEAST_OUT_ATTACK_POWER_BASE, battle_object);

    attack_vars->Damage = damage;
    attack_vars->ExtraDamage = BEAST_OUT_ATTACK_EXTRA_DAMAGE;
    attack_vars->HitElementFlags = BEAST_OUT_ATTACK_INIT_FLAG;
    return BEAST_OUT_ATTACK_RESULT;
}

/* ai_setupBeastOutAttackDamage(r5 = battle object, r7 = AI attack vars) -> r0 */
Next ai_setupBeastOutAttackDamage(void) {
    R0 = setup_beast_out_attack_damage(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_initBeastPwrAtkAttack ── */
/*
 * ai_initBeastPwrAtkAttack: Initializes an AI attack's damage values for the beast-power attack (40 base scaled
 * by the beast-out multiplier) plus a flat extra damage of 138, and returns 60.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011C00-08011C18
 * THUMB, bn6f asm00_2.s:7033). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_initBeastPwrAtkAttack_typed) */
static Next L_ai_initBeastPwrAtkAttack(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011C00:;
    /* 08011C00: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011C02: mov r0, #0x28 */
    r0 = 0x28;
    /* 08011C04: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011C06: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011C0A | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011C0A);
        SYNC_CHECK(0x8011C0A, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011C0A);
    }
    /* 08011C0A: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011C0C: mov r0, #0x8a */
    r0 = 0x8A;
    /* 08011C0E: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011C10: mov r0, #3 */
    r0 = 3;
    /* 08011C12: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011C14: mov r0, #0x3c */
    r0 = 0x3C;
    nz = r0;
    /* 08011C16: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_initBeastPwrAtkAttack_typed(u32 a5, u32 enemy_ai_object) {
    R5 = a5;
    R7 = enemy_ai_object;
    u32 return_address = LR;
    run(L_ai_initBeastPwrAtkAttack);
    LR = return_address;
    return R0;
}

/*
 * ai_initBeastPwrAtkAttack(r5 = a5, r7 = enemy_ai_object) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next ai_initBeastPwrAtkAttack(void) {
    R0 = ai_initBeastPwrAtkAttack_typed(R5, R7);
    return DONE;
}

/* ── battle_beastPwrAtkInitAttackVars ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum {
    BEAST_POWER_INITIAL_DAMAGE = 30,
    BEAST_POWER_BASE_DAMAGE = 20,
    BEAST_POWER_INITIAL_TIMER = 0x3D,
    BEAST_POWER_INITIAL_SUBSTEP = 0x2D,
    BEAST_POWER_INITIAL_BOOST_WORD = (BEAST_POWER_INITIAL_TIMER << 8) | (BEAST_POWER_INITIAL_SUBSTEP << 16)
};

/* Scale the Beast Mode attack damage and initialize its timing and attack steps.
 * Returns the damage scaling terms. */
static BeastScaledPower init_beast_power_attack_vars(BattleObject *battle_object, AIAttackVars *attack_vars) {
    const u32 boost_word = BEAST_POWER_INITIAL_BOOST_WORD;
    u32 unchanged_object; /* the scaling hands the same battle object back */
    BeastScaledPower power =
        add_scaled_base(BEAST_POWER_INITIAL_DAMAGE, BEAST_POWER_BASE_DAMAGE, battle_object, &unchanged_object);

    attack_vars->Damage = power.total;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;
    attack_vars->HitElementFlags = AI_ATTACK_INIT_BEAST_SCALED_SETUP;

    /* Initialize AttackBoost2 through AttackStepIndex in one word. */
    __builtin_memcpy(&attack_vars->AttackBoost2, &boost_word, sizeof(boost_word));
    return power;
}

Next battle_beastPwrAtkInitAttackVars(void) {
    BeastScaledPower power = init_beast_power_attack_vars(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = BEAST_POWER_INITIAL_TIMER;
    RETURN_TO_CALLER();
}

/* ── battle_bPwrAtk_setupParams3E_8011C38 ── */
/*
 * battle_bPwrAtk_setupParams3E_8011C38: Proposed name: battle_beastPwrAtk_applyStepDamageA_8011C38. Sets the damage and extra damage
 * values for one B+power attack step using the scaled base damage helper
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011C38-08011C5E
 * THUMB, bn6f asm00_2.s:7073). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8011C38_typed) */
static Next L_battle_bPwrAtk_setupParams3E_8011C38(void) {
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08011C38:;
    /* 08011C38: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011C3A: mov r0, #0x28 */
    r0 = 0x28;
    /* 08011C3C: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011C3E: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011C42 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011C42);
        SYNC_CHECK(0x8011C42, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011C42);
    }
    /* 08011C42: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011C44: mov r0, #0 */
    r0 = 0;
    /* 08011C46: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011C48: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011C4A: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011C4C: mov r0, #3 */
    r0 = 3;
    /* 08011C4E: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011C50: mov r0, #1 */
    r0 = 1;
    /* 08011C52: lsl r0, r0, #8 */
    r0 = (r0 << 8);
    /* 08011C54: add r0, #0xf */
    r0 = ADDS(r0, 0xF);
    /* 08011C56: lsl r0, r0, #8 */
    {
        u32 t = (r0 << 8);
        c = ((r0 >> 24) & 1);
        r0 = t;
    }
    /* 08011C58: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08011C5A: mov r0, #0x3e */
    r0 = 0x3E;
    nz = r0;
    /* 08011C5C: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8011C38_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtk_setupParams3E_8011C38);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtk_setupParams3E_8011C38(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_bPwrAtk_setupParams3E_8011C38(void) {
    R0 = sub_8011C38_typed(R5, R7);
    return DONE;
}

/* ── spoutcrossBPwrAtk_init_8011C5E ── */
/* Constants for the SpoutCross beast-power attack setup. */
enum {
    BEAST_POWER_BASE_DAMAGE_spoutcrossBPwrAtk_init_8011C5E = 20,
    BEAST_POWER_MODIFIER = 10,
    BEAST_POWER_AI_TIER = 2,
    BEAST_POWER_ATTACK_BOOST2 = 0xD,
};

BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

/* Initializes the AI state for the SpoutCross beast-power attack:
 * computes the attack's damage (base 20, power modifier 10, scaled by
 * the battle object's damage multiplier) and stores it with the remaining
 * attack parameters into the attack-vars block.
 * The original stores AttackBoost2 as one 32-bit word, which also
 * zeroes the three bytes after it; the same bytes are written here
 * as separate fields, in the same order. */
static void spoutcrossBPwrAtk_init(AIAttackVars *vars, BattleObject *battle_object) {
    u32 battle_object_out; /* the helper hands the same battle object back */
    BeastScaledPower scaled = add_scaled_base(BEAST_POWER_BASE_DAMAGE_spoutcrossBPwrAtk_init_8011C5E,
                                              BEAST_POWER_MODIFIER, battle_object, &battle_object_out);

    vars->Damage = scaled.total;
    vars->AttackBoost = 0;
    vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    vars->AttackVariant = BEAST_POWER_AI_TIER;
    vars->AttackBoost2 = BEAST_POWER_ATTACK_BOOST2;
    vars->TimerOrCycles = 0;
    vars->SubStepIndex = 0;
    vars->AttackStepIndex = 0;
    vars->HitElementFlags = AI_ATTACK_INIT_BEAST_POWER_SETUP;
}

Next spoutcrossBPwrAtk_init_8011C5E(void) {
    spoutcrossBPwrAtk_init(G(AIAttackVars, R7), G(BattleObject, R5));
    R0 = 0x25; /* action id: SpoutCross beast-power attack */
    RETURN_TO_CALLER();
}

/* ── battle_initBeastPwrAttackVars_8011C88 ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum { BEAST_ATTACK_BASE_DAMAGE = 0x28, BEAST_ATTACK_DAMAGE_STEP = 0x14, BEAST_ATTACK_INIT_RESULT = 0x3F };

/* Initialize the AI attack with damage scaled by the Beast Out multiplier. */
static u32 init_beast_scaled_attack_vars(AIAttackVars *attack_vars, BattleObject *battle_object) {
    /* the helper's battle object hand-back is not needed: the caller keeps its own */
    u32 unused_battle_object;
    u32 damage =
        add_scaled_base(BEAST_ATTACK_BASE_DAMAGE, BEAST_ATTACK_DAMAGE_STEP, battle_object, &unused_battle_object).total;

    attack_vars->Damage = damage;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->AttackVariant = 1;
    attack_vars->HitElementFlags = AI_ATTACK_INIT_BEAST_SCALED_SETUP;

    return BEAST_ATTACK_INIT_RESULT;
}

Next battle_initBeastPwrAttackVars_8011C88(void) {
    R0 = init_beast_scaled_attack_vars(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_setInitialDifficultyAndChipDelay_8011CA8 ── */
/* Initial AI settings written when this AI is set up. */
enum {
    AI_INITIAL_DIFFICULTY_TIER = 0x14,
    AI_INIT_RESULT = 0x1C, /* returned to the caller in r0 */
};

/* Set this AI's difficulty tier and chip use delay.
 * Returns AI_INIT_RESULT, the result the caller receives. */
static u32 init_ai_difficulty_and_chip_delay(AIAttackVars *attackVars) {
    attackVars->AttackVariant = AI_INITIAL_DIFFICULTY_TIER;
    attackVars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
    return AI_INIT_RESULT;
}

/* aiAttack_setInitialDifficultyAndChipDelay_8011CA8(AI attack vars) -> result, nz */
Next aiAttack_setInitialDifficultyAndChipDelay_8011CA8(void) {
    R0 = init_ai_difficulty_and_chip_delay(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackProcUseChipResult ── */
/*
 * ai_attackProcUseChipResult: AI attack-state handler: queries the use-chip state machine and sets charge-ready
 * or difficulty-tier flags based on its result code.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011CB4-08011CD6
 * THUMB, bn6f asm00_2.s:7160). Contract: inputs r4 r5 r7 r8 r9 r10 r11 r12 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackProcUseChipResult_typed) */
static Next L_ai_attackProcUseChipResult(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08011CB4:;
    /* 08011CB4: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 08011CB6: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 08011CB8: bl useChipRelated_80127C0 */
    {
        R0 = r0;
        cpu.nz = nz;
        SYNC_SNAP(R4, R7) LR = (u32)0x8011CBC | 1u;
        CALL_LEAF(useChipRelated_80127C0, 0x8011CBC);
        SYNC_CHECK(0x8011CBC, R4, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x8011CBC, 0)) {
            RET_MISMATCH(0x8011CBC);
        }
    }
    /* 08011CBC: cmp r0, #0x53 */
    nz = SUBS(r0, 0x53);
    /* 08011CBE: beq loc_8011CC4 */
    if (COND_EQ) {
        goto L_08011CC4;
    }
    /* 08011CC0: cmp r0, #0x54 */
    nz = SUBS(r0, 0x54);
    /* 08011CC2: bne loc_8011CCA */
    if (COND_NE) {
        goto L_08011CCA;
    }
L_08011CC4:;
    /* 08011CC4: mov r1, #1 */
    r1 = 1;
    nz = r1;
    /* 08011CC6: strb r1, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r1);
    /* 08011CC8: b locret_8011CD4 */
    goto L_08011CD4;
L_08011CCA:;
    /* 08011CCA: cmp r0, #0x40 */
    nz = SUBS(r0, 0x40);
    /* 08011CCC: bne loc_8011CD2 */
    if (COND_NE) {
        goto L_08011CD2;
    }
    /* 08011CCE: mov r0, #0x11 */
    r0 = 0x11;
    /* 08011CD0: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
L_08011CD2:;
    /* 08011CD2: mov r0, #0x41 */
    r0 = 0x41;
    nz = r0;
L_08011CD4:;
    /* 08011CD4: pop {r4,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r4, r5,
 * r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_attackProcUseChipResult_typed(u32 a4, u32 a5, u32 ai_attack_vars, u32 a8, u32 a9, u32 a11, u32 a12) {
    R4 = a4;
    R5 = a5;
    R7 = ai_attack_vars;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_ai_attackProcUseChipResult);
    LR = return_address;
    return R0;
}

/*
 * ai_attackProcUseChipResult(r4 = a4, r5 = a5, r7 = ai_attack_vars, r8 = a8, r9 = a9, r11 = a11, r12 = a12) ->
 * r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_attackProcUseChipResult(void) {
    R0 = ai_attackProcUseChipResult_typed(R4, R5, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── slashcrossBPwrAtk_init_8011CD6 ── */
/*
 * slashcrossBPwrAtk_init_8011CD6: Setup step for the Slash Cross B power attack: computes its base damage with
 * the Beast Out multiplier, sets an extra damage value of 0x94, sets the difficulty tier to 0x10, sets the init
 * flag to 0x80, clears both attack boost values, and returns the next step id 0x41.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011CD6-08011CF8
 * THUMB, bn6f asm00_2.s:7186). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is slashcrossBPwrAtk_init_8011CD6_typed) */
static Next L_slashcrossBPwrAtk_init_8011CD6(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011CD6:;
    /* 08011CD6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011CD8: mov r0, #0x3c */
    r0 = 0x3C;
    /* 08011CDA: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011CDC: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011CE0 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011CE0);
        SYNC_CHECK(0x8011CE0, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011CE0);
    }
    /* 08011CE0: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011CE2: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011CE4: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011CE6: mov r0, #0x10 */
    r0 = 0x10;
    /* 08011CE8: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
    /* 08011CEA: mov r0, #0x80 */
    r0 = 0x80;
    /* 08011CEC: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011CEE: mov r0, #0 */
    r0 = 0;
    /* 08011CF0: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08011CF2: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011CF4: mov r0, #0x41 */
    r0 = 0x41;
    nz = r0;
    /* 08011CF6: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 slashcrossBPwrAtk_init_8011CD6_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_slashcrossBPwrAtk_init_8011CD6);
    LR = return_address;
    return R0;
}

/*
 * slashcrossBPwrAtk_init_8011CD6(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next slashcrossBPwrAtk_init_8011CD6(void) {
    R0 = slashcrossBPwrAtk_init_8011CD6_typed(R5, R7);
    return DONE;
}

/* ── battle_aiInitBeastPwrAttackVars ── */
/*
 * battle_aiInitBeastPwrAttackVars: Initializes an AI attack's variables: Beast-Out-scaled damage, fixed extra
 * damage, a difficulty tier read from NaviStats, and returns the attack ID 0x45.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011CF8-08011D20
 * THUMB, bn6f asm00_2.s:7210). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_aiInitBeastPwrAttackVars_typed) */
static Next L_battle_aiInitBeastPwrAttackVars(void) {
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08011CF8:;
    /* 08011CF8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011CFA: mov r0, #0x28 */
    r0 = 0x28;
    /* 08011CFC: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011CFE: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011D02 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011D02);
        SYNC_CHECK(0x8011D02, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8011D02);
    }
    /* 08011D02: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011D04: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011D06: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011D08: mov r1, #0x2c */
    r1 = 0x2C;
    /* 08011D0A: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011D0E | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8011D0E);
        SYNC_CHECK(0x8011D0E, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8011D0E);
    }
    /* 08011D0E: mov r1, #0 */
    r1 = 0;
    /* 08011D10: cmp r0, #4 */
    nz = SUBS(r0, 4);
    /* 08011D12: beq loc_8011D16 */
    if (COND_EQ) {
        goto L_08011D16;
    }
    /* 08011D14: mov r1, #1 */
    r1 = 1;
L_08011D16:;
    /* 08011D16: strb r1, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r1);
    /* 08011D18: mov r0, #0 */
    r0 = 0;
    /* 08011D1A: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011D1C: mov r0, #0x45 */
    r0 = 0x45;
    nz = r0;
    /* 08011D1E: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_aiInitBeastPwrAttackVars_typed(u32 a5, u32 battle_ai_object) {
    R5 = a5;
    R7 = battle_ai_object;
    u32 return_address = LR;
    run(L_battle_aiInitBeastPwrAttackVars);
    LR = return_address;
    return R0;
}

/*
 * battle_aiInitBeastPwrAttackVars(r5 = a5, r7 = battle_ai_object) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next battle_aiInitBeastPwrAttackVars(void) {
    R0 = battle_aiInitBeastPwrAttackVars_typed(R5, R7);
    return DONE;
}

/* ── battle_bPwrAtk_setupParams46_8011D20 ── */
/*
 * battle_bPwrAtk_setupParams46_8011D20: Proposed name: battle_beastPwrAtk_applyStepDamageB_8011D20. Sets the damage and extra damage
 * values for a second B+power attack step using the scaled base damage helper
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011D20-08011D38
 * THUMB, bn6f asm00_2.s:7235). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8011D20_typed) */
static Next L_battle_bPwrAtk_setupParams46_8011D20(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011D20:;
    /* 08011D20: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011D22: mov r0, #0x46 */
    r0 = 0x46;
    /* 08011D24: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011D26: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011D2A | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011D2A);
        SYNC_CHECK(0x8011D2A, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011D2A);
    }
    /* 08011D2A: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011D2C: mov r0, #0x9e */
    r0 = 0x9E;
    /* 08011D2E: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011D30: mov r0, #0x40 */
    r0 = 0x40;
    /* 08011D32: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011D34: mov r0, #0x46 */
    r0 = 0x46;
    nz = r0;
    /* 08011D36: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8011D20_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtk_setupParams46_8011D20);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtk_setupParams46_8011D20(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_bPwrAtk_setupParams46_8011D20(void) {
    R0 = sub_8011D20_typed(R5, R7);
    return DONE;
}

/* ── ai_initBeastPwrAttackVars ── */
/* Constants for the Beast Out power attack (values from the original code). */
enum {
    BEAST_PWR_BASE_DAMAGE = 40, /* base damage passed to the scaling helper */
    BEAST_OUT_MULTI_RAW = 20,   /* beast-out multiplier passed to the helper, which clamps it */
    /* AI state the caller dispatches to after this setup (ID with no known name) */
    AI_NEXT_STATE_BEAST_PWR_INIT = 0x4A,
};

BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

/* Beast Out power attack: reset the AI's per-attack state and compute the
 * attack's base damage. The attack-vars block holds the persistent state;
 * the battle object is read by the damage-scaling helper. Returns the next
 * AI state. */
static u32 init_beast_pwr_attack_vars(AIAttackVars *attack_vars, BattleObject *battle_object) {
    /* Clear the persistent attack state. */
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackBoost = 0;

    /* Fixed extra damage for this attack. */
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SPECIAL;

    /* Base damage: the base scaled by the beast-out multiplier via the shared helper.
     * The object the helper hands back is not needed here. */
    u32 unused_object;
    BeastScaledPower power = add_scaled_base(BEAST_PWR_BASE_DAMAGE, BEAST_OUT_MULTI_RAW, battle_object, &unused_object);
    attack_vars->Damage = power.total;

    return AI_NEXT_STATE_BEAST_PWR_INIT;
}

/* ai_initBeastPwrAttackVars: takes the battle object and the attack-vars
 * pointer from the guest registers and returns the next AI state. The battle
 * object register is left as it was on entry. */
Next ai_initBeastPwrAttackVars(void) {
    u32 battle_object = R5;
    R0 = init_beast_pwr_attack_vars(G(AIAttackVars, R7), G(BattleObject, battle_object));
    R5 = battle_object;
    RETURN_TO_CALLER();
}

/* ── battle_initChargeAttackVars_8011D54 ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum {
    CHARGE_ATTACK_BASE_DAMAGE = 0x5A,
    CHARGE_ATTACK_DAMAGE_PER_BEAST_LEVEL = 0x14,
    CHARGE_ATTACK_INIT_RESULT = 0x1A
};

/* Reset charge state and set up damage for the Beast Power attack. */
static u32 init_attack_vars_8011d54(AIAttackVars *attackVars, BattleObject *battle_object) {
    u32 helper_battle_object; /* handed back by the damage helper, not needed here */

    attackVars->ChargeReadyFlag = 0;
    attackVars->ChipUseDelay = 0;
    attackVars->AttackBoost = 0;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;

    attackVars->Damage = add_scaled_base(CHARGE_ATTACK_BASE_DAMAGE, CHARGE_ATTACK_DAMAGE_PER_BEAST_LEVEL, battle_object,
                                         &helper_battle_object)
                             .total;

    attackVars->HitElementFlags = AI_ATTACK_INIT_GENERIC_SETUP;
    return CHARGE_ATTACK_INIT_RESULT;
}

/* battle_initChargeAttackVars_8011D54(r5 = battle object, r7 = attack vars) -> r0 */
Next battle_initChargeAttackVars_8011D54(void) {
    u32 object = R5;
    R0 = init_attack_vars_8011d54(G(AIAttackVars, R7), G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtk_initAttackVars_8011D74 ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum { BEAST_PWR_ATK_BASE_DAMAGE = 10, BEAST_PWR_ATK_INITIAL_TIMER = 24, BEAST_PWR_ATK_INIT_RESULT = 0x4D };

/* Set up the B+power attack with damage scaled by the beast-out multiplier. */
static u32 init_attack_vars_8011D74(BattleObject *object, AIAttackVars *attackVars) {
    u32 sameObject; /* the damage helper hands the battle object back unchanged */
    BeastScaledPower power = add_scaled_base(BEAST_PWR_ATK_BASE_DAMAGE, BEAST_PWR_ATK_BASE_DAMAGE, object, &sameObject);

    attackVars->Damage = power.total;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attackVars->HitElementFlags = AI_ATTACK_INIT_GENERIC_SETUP;
    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ChipUseDelay = 0;

    /* Set TimerOrCycles and clear both step indices and AttackBoost2 in one word. */
    const u32 initialState = BEAST_PWR_ATK_INITIAL_TIMER << 8;
    __builtin_memcpy(&attackVars->AttackBoost2, &initialState, sizeof(initialState));

    return BEAST_PWR_ATK_INIT_RESULT;
}

/* battle_beastPwrAtk_initAttackVars_8011D74(r5 = object, r7 = AIAttackVars) -> r0 */
Next battle_beastPwrAtk_initAttackVars_8011D74(void) {
    R0 = init_attack_vars_8011D74(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_initBPwrAtkStepA_8011D9C ── */
/*
 * aiAttack_initBPwrAtkStepA_8011D9C: Proposed name: aiAttack_initBPwrAtkStepA_8011D9C. Sets up the attack
 * variables for one B+power attack step: clears the charge flag, chip use delay and attack boost, sets extra
 * damage to 0x9e, sets damage from battle_beastPwrAtk_addScaledBase_8012642(0x32, 0x1e), and sets the init flag
 * to 0x80.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011D9C-08011DBC
 * THUMB, bn6f asm00_2.s:7320). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_initBPwrAtkStepA_8011D9C_typed) */
static Next L_aiAttack_initBPwrAtkStepA_8011D9C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011D9C:;
    /* 08011D9C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011D9E: mov r0, #0 */
    r0 = 0;
    /* 08011DA0: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08011DA2: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08011DA4: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011DA6: mov r0, #0x9e */
    r0 = 0x9E;
    /* 08011DA8: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011DAA: mov r0, #0x32 */
    r0 = 0x32;
    /* 08011DAC: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011DAE: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011DB2 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011DB2);
        SYNC_CHECK(0x8011DB2, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011DB2);
    }
    /* 08011DB2: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011DB4: mov r0, #0x80 */
    r0 = 0x80;
    /* 08011DB6: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011DB8: mov r0, #0x4c */
    r0 = 0x4C;
    nz = r0;
    /* 08011DBA: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_initBPwrAtkStepA_8011D9C_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_initBPwrAtkStepA_8011D9C);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_initBPwrAtkStepA_8011D9C(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next aiAttack_initBPwrAtkStepA_8011D9C(void) {
    R0 = aiAttack_initBPwrAtkStepA_8011D9C_typed(R5, R7);
    return DONE;
}

/* ── ai_setupBeastPwrAtkVars ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum {
    BEAST_PWR_ATK_DAMAGE_BASE = 0x32,
    BEAST_PWR_ATK_DAMAGE_SCALE = 0x14,
    BEAST_PWR_ATK_INIT_FLAG = 4,
    BEAST_PWR_ATK_SETUP_RESULT = 0x4E
};

/* Reset the charge, delay and boost state for a Beast Out power attack and compute its damage. */
static u32 setup_beast_pwr_atk_vars(BattleObject *battle_object, AIAttackVars *attack_vars) {
    u32 setup;
    BeastScaledPower power;
    u32 returned_object; /* the helper hands back the same battle object; not needed here */

    attack_vars->ChargeReadyFlag = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SPECIAL;

    power = add_scaled_base(BEAST_PWR_ATK_DAMAGE_BASE, BEAST_PWR_ATK_DAMAGE_SCALE, battle_object, &returned_object);
    attack_vars->Damage = power.total;

    attack_vars->HitElementFlags = BEAST_PWR_ATK_INIT_FLAG;

    setup = BEAST_PWR_ATK_SETUP_RESULT;
    return setup;
}

Next ai_setupBeastPwrAtkVars(void) {
    u32 setup = setup_beast_pwr_atk_vars(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = setup;
    RETURN_TO_CALLER();
}

/* ── battle_aiAtkInitBeastOutVars ── */
/*
 * battle_aiAtkInitBeastOutVars: Initializes the AI attack-vars block for a BeastOut-style attack: resets
 * charge/delay/boost, sets extra damage, and computes the base damage from a scaled BeastOut value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011DDC-08011DFC
 * THUMB, bn6f asm00_2.s:7365). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_aiAtkInitBeastOutVars_typed) */
static Next L_battle_aiAtkInitBeastOutVars(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011DDC:;
    /* 08011DDC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011DDE: mov r0, #0 */
    r0 = 0;
    /* 08011DE0: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08011DE2: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08011DE4: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011DE6: mov r0, #0x9e */
    r0 = 0x9E;
    /* 08011DE8: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011DEA: mov r0, #0x46 */
    r0 = 0x46;
    /* 08011DEC: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011DEE: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011DF2 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011DF2);
        SYNC_CHECK(0x8011DF2, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011DF2);
    }
    /* 08011DF2: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011DF4: mov r0, #1 */
    r0 = 1;
    /* 08011DF6: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011DF8: mov r0, #0x4f */
    r0 = 0x4F;
    nz = r0;
    /* 08011DFA: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_aiAtkInitBeastOutVars_typed(u32 a5, u32 ai_attack_vars) {
    R5 = a5;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_battle_aiAtkInitBeastOutVars);
    LR = return_address;
    return R0;
}

/*
 * battle_aiAtkInitBeastOutVars(r5 = a5, r7 = ai_attack_vars) -> r0. The other results its contract lists (nz c
 * v r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_aiAtkInitBeastOutVars(void) {
    R0 = battle_aiAtkInitBeastOutVars_typed(R5, R7);
    return DONE;
}

/* ── battle_initBeastPwrAtkVars ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum {
    BEAST_PWR_ATK_BASE_DAMAGE_battle_initBeastPwrAtkVars = 0x50, /* starting total of the damage calculation */
    BEAST_PWR_ATK_DAMAGE_PER_MULTI = 0x14,                       /* damage added per step of the Beast Out multiplier */
    BEAST_PWR_ATK_INIT_RETURN = 0x50                             /* value handed back to the caller after setup */
};

/* Initialise the Beast Power attack variables for a battle AI.
 * Clears the charge and chip-delay state, sets the extra damage of the beast special,
 * computes the base damage scaled by the object's Beast Out multiplier, and marks the
 * variables as initialised. Returns the scaled damage calculation. */
static BeastScaledPower init_beast_pwr_atk_vars(AIAttackVars *vars, BattleObject *battle_object) {
    u32 handed_back_object; /* the caller keeps its own battle object */

    vars->ChargeReadyFlag = 0;
    vars->ChipUseDelay = 0;
    vars->AttackBoost = 0;
    vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SPECIAL;

    BeastScaledPower power = add_scaled_base(BEAST_PWR_ATK_BASE_DAMAGE_battle_initBeastPwrAtkVars,
                                             BEAST_PWR_ATK_DAMAGE_PER_MULTI, battle_object, &handed_back_object);
    vars->Damage = power.total;

    vars->HitElementFlags = AI_ATTACK_INIT_GENERIC_SETUP;
    return power;
}

/* battle_initBeastPwrAtkVars(r5 = battle object, r7 = attack vars) -> r0 = 0x50; c, v from the damage addition */
Next battle_initBeastPwrAtkVars(void) {
    BeastScaledPower power = init_beast_pwr_atk_vars(G(AIAttackVars, R7), G(BattleObject, R5));
    R0 = BEAST_PWR_ATK_INIT_RETURN;
    RETURN_TO_CALLER();
}

/* ── ai_beastSpAtkInit ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

/* Named values for the Beast-Out special attack setup. */
enum {
    BEAST_SP_ATK_BASE_DAMAGE = 0x32,          /* damage before the Beast-Out bonus */
    BEAST_SP_ATK_DAMAGE_PER_MULTIPLIER = 0xA, /* bonus per step of the damage multiplier */
    BEAST_SP_ATK_CHARGE_CYCLES = 2,           /* charge cycles set at init */
    AI_OPCODE_NEXT_BEAST_SP_ATK = 0x52,       /* AI script opcode returned to the script engine */
};

/* Initialise the Beast-Out special-attack state of the AI whose attack vars
 * are passed in: clear the charge/delay bookkeeping, seed the extra damage,
 * compute the damage with the attacker's Beast-Out multiplier, and mark the
 * attack as initialised. Returns the next AI-script opcode. */
static u32 beast_sp_atk_init(AIAttackVars *aiVars, BattleObject *battleObject) {
    aiVars->ChargeReadyFlag = 0;
    aiVars->ChipUseDelay = 0;
    aiVars->AttackBoost = 0;
    aiVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SPECIAL;

    u32 helperBattleObject; /* handed back by the damage helper, not needed here */
    BeastScaledPower power = add_scaled_base(BEAST_SP_ATK_BASE_DAMAGE, BEAST_SP_ATK_DAMAGE_PER_MULTIPLIER, battleObject,
                                             &helperBattleObject);
    aiVars->Damage = power.total;

    aiVars->HitElementFlags = 0;
    aiVars->ChargeCycles = BEAST_SP_ATK_CHARGE_CYCLES;

    return AI_OPCODE_NEXT_BEAST_SP_ATK;
}

/* ai_beastSpAtkInit(r5 = battle object, r7 = AI attack vars, r10 = toolkit)
 * -> r0 = next script opcode (0x52); r5 is left unchanged */
Next ai_beastSpAtkInit(void) {
    R0 = beast_sp_atk_init(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtk_initAllianceAttackVars_8011E40 ── */
u32 get_alliance_list(BattleObject *obj_addr);
SpendBugfragsResult spend_alliance_bugfrags(u32 amount, BattleObject *object);

enum {
    /* Attack-variable setup values. */
    PWRATK_DAMAGE_WITH_ALLIANCE = 200,
    PWRATK_DAMAGE_WITHOUT_ALLIANCE = 80,
    PWRATK_TIER_WITH_ALLIANCE = 6,

    /* Value handed back to the caller once the setup is done. */
    PWRATK_SETUP_RESULT = 0x13
};

typedef struct {
    u32 difficultyTier;
    bool carry;
    bool overflow;
} AttackVarsSetup;

/* Reset the AI's attack variables and choose its damage and difficulty tier. */
static AttackVarsSetup init_ai_attack_vars(AIAttackVars *attackVars, BattleObject *battleObject,
                                           SpendBugfragsResult bugfragSpend) {
    AttackVarsSetup setup;
    u32 damage;
    u32 allianceResult;

    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ChipUseDelay = AI_CHIP_USE_DELAY_SHORT;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attackVars->HitElementFlags = AI_ATTACK_INIT_AI_INIT;

    allianceResult = get_alliance_list(battleObject);
    if ((s32)allianceResult >= 1) {
        u32 flagSum;

        bugfragSpend = spend_alliance_bugfrags(1, battleObject);
        flagSum = bugfragSpend.flag_a + bugfragSpend.flag_b;

        damage = PWRATK_DAMAGE_WITH_ALLIANCE;
        setup.difficultyTier = PWRATK_TIER_WITH_ALLIANCE;
        /* the carry and overflow of the spend's final addition survive to the return */
        setup.carry = flagSum < bugfragSpend.flag_a;
        setup.overflow = ((~(bugfragSpend.flag_a ^ bugfragSpend.flag_b) & (bugfragSpend.flag_a ^ flagSum)) >> 31) != 0;
    } else {
        damage = PWRATK_DAMAGE_WITHOUT_ALLIANCE;
        setup.difficultyTier = 0;
        /* carry and overflow are those of the "allianceResult >= 1" comparison */
        setup.carry = allianceResult >= 1;
        setup.overflow = (((allianceResult ^ 1) & (allianceResult ^ (allianceResult - 1))) >> 31) != 0;
    }

    attackVars->Damage = damage;
    attackVars->AttackVariant = setup.difficultyTier;
    /* the original clears the four bytes from AttackBoost2 on with one 32-bit store */
    attackVars->AttackBoost2 = 0;
    attackVars->TimerOrCycles = 0;
    attackVars->SubStepIndex = 0;
    attackVars->AttackStepIndex = 0;

    return setup;
}

Next battle_beastPwrAtk_initAllianceAttackVars_8011E40(void) {
    SpendBugfragsResult unspent = {R3, 0, 0};
    AttackVarsSetup setup = init_ai_attack_vars(G(AIAttackVars, R7), G(BattleObject, R5), unspent);
    R0 = PWRATK_SETUP_RESULT;
    cpu.c = setup.carry;
    cpu.v = setup.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtk_initAllianceBoostVars_8011E78 ── */
u32 get_alliance_list(BattleObject *obj_addr);
SpendBugfragsResult spend_alliance_bugfrags(u32 amount, BattleObject *object);

enum {
    BUGFRAG_SPEND_AMOUNT = 1,
    DAMAGE_WITH_ALLIANCE = 200,
    DAMAGE_WITHOUT_ALLIANCE = 40,
    /* packed AttackBoost2 / TimerOrCycles / SubStepIndex / AttackStepIndex bytes */
    BOOST_WORD_WITH_ALLIANCE = 0x100C02,
    BOOST_WORD_WITHOUT_ALLIANCE = 0x100501
};

/* What the setup leaves for its caller: the value it put in the boost word,
 * what the bugfrag spend reported (only its first value is kept from entry when
 * nothing is spent) and the carry/overflow flags it ends with. */
typedef struct {
    u32 attackBoost2;
    SpendBugfragsResult spend;
    bool carry;
    bool overflow;
} InitAllianceBoostResult;

/* Initialise the attack variables for this attack. A non-empty alliance list
 * (signed count of at least 1) spends bugfrags and gives the stronger damage
 * setting. */
static InitAllianceBoostResult init_attack_vars(BattleObject *battleObject, AIAttackVars *attackVars,
                                                u32 spendLeftover) {
    InitAllianceBoostResult result;
    u32 damage;
    u32 allianceCount;

    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ChipUseDelay = AI_CHIP_USE_DELAY_SHORT;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attackVars->HitElementFlags = AI_ATTACK_INIT_RESET;

    allianceCount = get_alliance_list(battleObject);
    result.spend = (SpendBugfragsResult){spendLeftover, 0, 0};
    if ((s32)allianceCount >= 1) {
        u32 sum;

        result.spend = spend_alliance_bugfrags(BUGFRAG_SPEND_AMOUNT, battleObject);
        damage = DAMAGE_WITH_ALLIANCE;
        result.attackBoost2 = BOOST_WORD_WITH_ALLIANCE;
        /* carry and overflow of the addition the bugfrag spend ended on */
        sum = result.spend.flag_a + result.spend.flag_b;
        result.carry = sum < result.spend.flag_a;
        result.overflow = (~(result.spend.flag_a ^ result.spend.flag_b) & (result.spend.flag_a ^ sum)) >> 31;
    } else {
        damage = DAMAGE_WITHOUT_ALLIANCE;
        result.attackBoost2 = BOOST_WORD_WITHOUT_ALLIANCE;
        /* carry and overflow still come from the count check (count - 1) */
        result.carry = allianceCount >= 1;
        result.overflow = ((allianceCount ^ 1) & (allianceCount ^ (allianceCount - 1))) >> 31;
    }

    attackVars->Damage = damage;
    /* the boost word is stored as four consecutive bytes, lowest first */
    attackVars->AttackBoost2 = result.attackBoost2 & 0xFF;
    attackVars->TimerOrCycles = (result.attackBoost2 >> 8) & 0xFF;
    attackVars->SubStepIndex = (result.attackBoost2 >> 16) & 0xFF;
    attackVars->AttackStepIndex = (result.attackBoost2 >> 24) & 0xFF;
    return result;
}

Next battle_beastPwrAtk_initAllianceBoostVars_8011E78(void) {
    InitAllianceBoostResult result = init_attack_vars(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R0 = 0x1F;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_resetVarsToTier8Defaults_8011EAC ── */
enum { DEFAULT_AI_DIFFICULTY_TIER = 8, DEFAULT_ATTACK_BOOST2 = 0x300, INIT_RESULT = 0x1C };

/* Set an AI's attack variables to their starting values.
 * Returns 0x1C and reports the difficulty tier it assigned through ai_tier. */
static u32 init_ai_attack_vars_sub_8011EAC(AIAttackVars *attack_vars, u32 *ai_tier) {
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_SHORT;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attack_vars->HitElementFlags = 1;
    attack_vars->Damage = AI_ATTACK_DAMAGE_TIER8;
    attack_vars->AttackVariant = DEFAULT_AI_DIFFICULTY_TIER;

    /* The boost is one 32-bit word over AttackBoost2..AttackStepIndex (little-endian). */
    attack_vars->AttackBoost2 = DEFAULT_ATTACK_BOOST2 & 0xFF;
    attack_vars->TimerOrCycles = (DEFAULT_ATTACK_BOOST2 >> 8) & 0xFF;
    attack_vars->SubStepIndex = (DEFAULT_ATTACK_BOOST2 >> 16) & 0xFF;
    attack_vars->AttackStepIndex = (DEFAULT_ATTACK_BOOST2 >> 24) & 0xFF;

    *ai_tier = DEFAULT_AI_DIFFICULTY_TIER;
    return INIT_RESULT;
}

Next aiAttack_resetVarsToTier8Defaults_8011EAC(void) {
    u32 ai_tier;
    R0 = init_ai_attack_vars_sub_8011EAC(G(AIAttackVars, R7), &ai_tier);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initBeastPowerVars_8011ED0 ── */
/* Starting values for an attack's AI variables: no charge or boosts, a
 * chip use delay, base damage plus extra damage, and init state for beast
 * power setup. Returns ATTACK_VARS_INIT_RESULT_sub_8011ED0. */
enum {
    ATTACK_VARS_INIT_RESULT_sub_8011ED0 = 0x32,
    CHIP_USE_DELAY_FRAMES_sub_8011ED0 = 20,
    ATTACK_BASE_DAMAGE_sub_8011ED0 = 40,
};

static u32 init_attack_vars_sub_8011ED0(AIAttackVars *attackVars) {
    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ChipUseDelay = CHIP_USE_DELAY_FRAMES_sub_8011ED0;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attackVars->HitElementFlags = AI_ATTACK_INIT_BEAST_POWER_SETUP;
    attackVars->Damage = ATTACK_BASE_DAMAGE_sub_8011ED0;
    /* Clear the 32-bit word at AttackBoost2: its four bytes are these fields. */
    attackVars->AttackBoost2 = 0;
    attackVars->TimerOrCycles = 0;
    attackVars->SubStepIndex = 0;
    attackVars->AttackStepIndex = 0;
    return ATTACK_VARS_INIT_RESULT_sub_8011ED0;
}

/* aiAttack_initBeastPowerVars_8011ED0(r7 = AI attack vars) -> r0 */
Next aiAttack_initBeastPowerVars_8011ED0(void) {
    R0 = init_attack_vars_sub_8011ED0(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_resetAIAttackVars ── */
/* Defaults for a fresh attack. The original wrote 0x003C1000 as one 32-bit store
 * at AttackBoost2; split into bytes (little-endian) that is 0x00, 0x10, 0x3C, 0x00. */
enum {
    AI_SUB_STEP_INDEX_DEFAULT = 0x3C,
    AI_RESET_STATUS = 0x42, /* status code returned to the caller */
};

/* Reset an AI object's per-attack variables to their defaults before a new attack.
 * Always returns AI_RESET_STATUS. */
static u32 reset_ai_attack_vars(AIAttackVars *attack_vars) {
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_SHORT;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attack_vars->HitElementFlags = AI_ATTACK_INIT_RESET;
    attack_vars->Damage = AI_ATTACK_DAMAGE_TIER8;
    /* the four bytes of the packed boost/timer word, in address order */
    attack_vars->AttackBoost2 = 0;
    attack_vars->TimerOrCycles = AI_ATTACK_TIMER_RESET;
    attack_vars->SubStepIndex = AI_SUB_STEP_INDEX_DEFAULT;
    attack_vars->AttackStepIndex = 0;
    return AI_RESET_STATUS;
}

/* battle_resetAIAttackVars(r7 = AI attack vars) -> r0 */
Next battle_resetAIAttackVars(void) {
    R0 = reset_ai_attack_vars(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_initAiSetupVars_8011F10 ── */
/* Value the setup reports back to its caller; the code here does not show what it selects. */
#define AI_SETUP_RESULT 0x1C

/* Starting values for the AI attack variables. */
#define AI_CHIP_USE_DELAY_START_sub_8011F10 20

/* Result of the setup: the value for the caller and the difficulty tier it stored. */

/* Reset the AI attack variables to this setup's fixed starting values.
 * Returns the result value and the difficulty tier that was stored. */
static u32 init_ai_attack_vars_sub_8011F10(AIAttackVars *attack_vars) {
    u32 difficulty_tier = 1;

    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_START_sub_8011F10;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attack_vars->HitElementFlags = AI_ATTACK_INIT_AI_SETUP;
    attack_vars->Damage = AI_ATTACK_DAMAGE_TIER8;

    attack_vars->AttackVariant = difficulty_tier;

    /* clear the four bytes from AttackBoost2 through AttackStepIndex */
    attack_vars->AttackBoost2 = 0;
    attack_vars->TimerOrCycles = 0;
    attack_vars->SubStepIndex = 0;
    attack_vars->AttackStepIndex = 0;

    return AI_SETUP_RESULT;
}

Next aiAttack_initAiSetupVars_8011F10(void) {
    u32 outcome = init_ai_attack_vars_sub_8011F10(G(AIAttackVars, R7));
    R0 = outcome;
    RETURN_TO_CALLER();
}

/* ── aiAttack_initBPwrAtkStepB_8011F44 ── */
/*
 * aiAttack_initBPwrAtkStepB_8011F44: Proposed name: aiAttack_initBPwrAtkStepB_8011F44. Sets up the attack
 * variables for a second B+power attack step: computes damage from
 * battle_beastPwrAtk_addScaledBase_8012642(0x1e, 0x14), sets extra damage to 0x94, sets the init flag to 1, and
 * clears the charge flag, attack boost and chip use delay.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011F44-08011F64
 * THUMB, bn6f asm00_2.s:7601). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_initBPwrAtkStepB_8011F44_typed) */
static Next L_aiAttack_initBPwrAtkStepB_8011F44(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011F44:;
    /* 08011F44: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011F46: mov r0, #0x1e */
    r0 = 0x1E;
    /* 08011F48: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011F4A: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011F4E | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011F4E);
        SYNC_CHECK(0x8011F4E, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011F4E);
    }
    /* 08011F4E: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011F50: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011F52: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011F54: mov r0, #1 */
    r0 = 1;
    /* 08011F56: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011F58: mov r0, #0 */
    r0 = 0;
    /* 08011F5A: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08011F5C: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011F5E: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08011F60: mov r0, #0x56 */
    r0 = 0x56;
    nz = r0;
    /* 08011F62: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_initBPwrAtkStepB_8011F44_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_initBPwrAtkStepB_8011F44);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_initBPwrAtkStepB_8011F44(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next aiAttack_initBPwrAtkStepB_8011F44(void) {
    R0 = aiAttack_initBPwrAtkStepB_8011F44_typed(R5, R7);
    return DONE;
}

/* ── ai_initBeastPowerAtkVars ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum {
    BEAST_POWER_ATK_INITIAL_DAMAGE = 0x32,
    BEAST_POWER_ATK_DAMAGE_PER_LEVEL = 10,
    BEAST_POWER_ATK_INIT_RESULT = 0x57
};

/* Scale the Beast power attack's damage and reset its charge and boost state. */
static u32 init_beast_power_atk_vars(AIAttackVars *attack_vars, BattleObject *battle_object) {
    u32 unused_battle_object; /* the caller keeps its own battle object */
    BeastScaledPower power = add_scaled_base(BEAST_POWER_ATK_INITIAL_DAMAGE, BEAST_POWER_ATK_DAMAGE_PER_LEVEL,
                                             battle_object, &unused_battle_object);

    attack_vars->Damage = power.total;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->HitElementFlags = AI_ATTACK_INIT_GENERIC_SETUP;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = 0;

    return BEAST_POWER_ATK_INIT_RESULT;
}

/* ai_initBeastPowerAtkVars(r5 = battle object, r7 = AI attack vars) -> r0 */
Next ai_initBeastPowerAtkVars(void) {
    R0 = init_beast_power_atk_vars(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_setChipUseDelay ── */
enum {
    CHIP_USE_DELAY_RESULT = 0x58 /* value handed back to the caller in r0 */
};

/* Start the AI's wait before it may use its next chip.
 * Returns the constant the original leaves in r0 for its callers. */
static u32 ai_set_chip_use_delay(AIAttackVars *attack_vars) {
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
    return CHIP_USE_DELAY_RESULT;
}

Next ai_setChipUseDelay(void) {
    R0 = ai_set_chip_use_delay(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_megamanChargeShotBPrepAttack ── */
u32 init_charge_shot(BattleObject *navi, AIAttackVars *attack_vars);

enum {
    CHARGE_SHOT_STEP_KIND_MASK = 0xF, /* bits of a queued step that select its table value */
    CHARGE_SHOT_B_DAMAGE = 200,
    CHARGE_SHOT_B_VARIANT = 2,
    CHARGE_SHOT_B_STEP_ATTACK_ID = 0x11 /* result when a queued step was prepared */
};

/* Prepare the next hit of Mega Man's charge shot B.
 * With no queued steps left, the attack is set up by the power attack init instead,
 * which also supplies the result.
 * Otherwise take the next step off the queue and fill in its attack variables.
 * Returns the number of the attack. */
static u32 prep_charge_shot_b_attack(BattleObject *navi, AIData *ai_data, AIAttackVars *attack_vars) {
    u32 steps_left = ai_data->ChargeShotStepIndex;
    if (steps_left == 0) {
        return init_charge_shot(navi, attack_vars);
    }

    steps_left--;
    ai_data->ChargeShotStepIndex = steps_left;

    /* The queue of steps is a byte array, indexed by the step counter. */
    const u8 *queued_steps = (const u8 *)&ai_data->Unk_6c;

    /* Pack the step into the low half and its table value into the high half. */
    u32 step = queued_steps[steps_left];
    u32 step_param = byte_80E98C0[step & CHARGE_SHOT_STEP_KIND_MASK];
    attack_vars->ScratchVarWord = step | (step_param << 16);

    attack_vars->Damage = CHARGE_SHOT_B_DAMAGE;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->HitElementFlags = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackVariant = CHARGE_SHOT_B_VARIANT;

    return CHARGE_SHOT_B_STEP_ATTACK_ID;
}

/* ai_megamanChargeShotBPrepAttack(r5 = navi, r6 = AI data, r7 = attack vars) -> r0 */
Next ai_megamanChargeShotBPrepAttack(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    R0 = prep_charge_shot_b_attack(G(BattleObject, R5), G(AIData, R6), G(AIAttackVars, R7));
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_setupNextChargeShot_8011FCE ── */
sub_8011AF2_ret setup_ai_attack_vars_battle_setupAIAttackVars_8011AF2(BattleObject *battle_obj, AIAttackVars *ai_vars);

enum {
    SHOT_PARAM_INDEX_MASK = 0xF, /* shot byte bits that select its parameter */
    SCRIPTED_SHOT_DAMAGE = 200,
    SCRIPTED_SHOT_DIFFICULTY_TIER = 2,
    SCRIPTED_SHOT_NEXT_STATE = 0x11 /* battle state that follows a scripted shot */
};

/* Set up the attack variables for the next charge shot. While scripted shots remain in
 * AIData, take the next one (counting down); otherwise use the normal attack setup.
 * Returns the next battle state, the timer value and the operands of the final compare. */
static sub_8011AF2_ret setup_next_charge_shot(BattleObject *battle_obj, AIData *ai_data, AIAttackVars *attack_vars) {
    u32 step = ai_data->ChargeShotStepIndex;

    if (step == 0) {
        return setup_ai_attack_vars_battle_setupAIAttackVars_8011AF2(battle_obj, attack_vars);
    }

    step--;
    ai_data->ChargeShotStepIndex = step;

    /* per-step shot bytes; the low nibble selects a halfword from the table */
    const u8 *shot_list = (const u8 *)&ai_data->Unk_6c;
    u32 shot = shot_list[step];
    u32 shot_param = byte_80E98C0[shot & SHOT_PARAM_INDEX_MASK];
    attack_vars->ScratchVarWord = shot | (shot_param << 16);

    attack_vars->Damage = SCRIPTED_SHOT_DAMAGE;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->HitElementFlags = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackVariant = SCRIPTED_SHOT_DIFFICULTY_TIER;

    /* comparing 0 with 1 leaves carry and overflow clear */
    return (sub_8011AF2_ret){SCRIPTED_SHOT_NEXT_STATE, SCRIPTED_SHOT_DIFFICULTY_TIER, 0, 1};
}

/* aiAttack_setupNextChargeShot_8011FCE(r5 = battle object, r6 = AI data, r7 = AI attack vars) */
Next aiAttack_setupNextChargeShot_8011FCE(void) {
    sub_8011AF2_ret result = setup_next_charge_shot(G(BattleObject, R5), G(AIData, R6), G(AIAttackVars, R7));
    R0 = result.r0;
    RETURN_TO_CALLER();
}

/* ── aiAttack_initBPwrAtkStepC_8012018 ── */
u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset);

enum {
    AI_TIER_BPWR_STEP_C = 4,                   /* AI difficulty tier of this attack step */
    NAVI_STAT_BPWR_DAMAGE_OFFSET = 0x48,       /* navi stats halfword used as the attack's damage */
    BPWR_STEP_C_BOOST_TIMER_AND_STEPS = 0x114, /* initial boost timer and step indexes word */
    BPWR_STEP_C_NEXT_VALUE = 0x2B,             /* value handed back to the caller */
};

/* Sets up the attack variables for the third B+power attack step of this battle object:
 * clears the flags and boosts, and takes the damage from its alliance's navi stats. */
static void init_bpwr_attack_step_c(AIAttackVars *attackVars, BattleObject *battleObject) {
    attackVars->HitElementFlags = 0;
    attackVars->AttackVariant = AI_TIER_BPWR_STEP_C;
    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ExtraDamage = 0;

    attackVars->Damage = navi_stats_hword_for_object(battleObject, NAVI_STAT_BPWR_DAMAGE_OFFSET);

    attackVars->BoostTimerAndStepIndexes = BPWR_STEP_C_BOOST_TIMER_AND_STEPS;
    attackVars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
}

Next aiAttack_initBPwrAtkStepC_8012018(void) {
    init_bpwr_attack_step_c(G(AIAttackVars, R7), G(BattleObject, R5));
    R0 = BPWR_STEP_C_NEXT_VALUE;
    RETURN_TO_CALLER();
}

/* ── aiAttack_initBPwrAtkTier1Vars_8012044 ── */
/*
 * aiAttack_initBPwrAtkTier1Vars_8012044: Proposed name: aiAttack_initBPwrAtkTier1Vars_8012044. Resets the
 * B+power attack state variables to difficulty tier 1, sets the base damage through the scaled damage helper,
 * and returns step 0x13.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012044-0801206E THUMB, bn6f asm00_2.s:7772). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_initBPwrAtkTier1Vars_8012044_typed) */
static Next L_aiAttack_initBPwrAtkTier1Vars_8012044(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08012044:;
    /* 08012044: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012046: mov r0, #0 */
    r0 = 0;
    /* 08012048: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 0801204A: mov r0, #1 */
    r0 = 1;
    /* 0801204C: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
    /* 0801204E: mov r0, #1 */
    r0 = 1;
    /* 08012050: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08012052: mov r0, #0 */
    r0 = 0;
    /* 08012054: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08012056: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08012058: mov r0, #0x14 */
    r0 = 0x14;
    /* 0801205A: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 0801205C: mov r0, #0x50 */
    r0 = 0x50;
    /* 0801205E: mov r1, #0xa */
    r1 = 0xA;
    /* 08012060: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8012064 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8012064);
        SYNC_CHECK(0x8012064, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8012064);
    }
    /* 08012064: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08012066: mov r0, #0 */
    r0 = 0;
    /* 08012068: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 0801206A: mov r0, #0x13 */
    r0 = 0x13;
    nz = r0;
    /* 0801206C: pop {pc} */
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
static u32 aiAttack_initBPwrAtkTier1Vars_8012044_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_initBPwrAtkTier1Vars_8012044);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_initBPwrAtkTier1Vars_8012044(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_initBPwrAtkTier1Vars_8012044(void) {
    R0 = aiAttack_initBPwrAtkTier1Vars_8012044_typed(R5, R7);
    return DONE;
}

/* ── battle_setBeastOutAttackDamage ── */
BeastScaledPower add_scaled_base_from_index(u32 index, BattleObject *battle_object);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);

enum {
    BEAST_OUT_ATTACK_CHIP_ID = 0x48,   /* chip whose parameters the attack uses */
    BEAST_OUT_POWER_TABLE_INDEX = 0x14 /* beast power Atk base entry for the attack */
};

/* Sets up the Beast Out attack: writes its chip parameters, then its damage and
 * extra damage. Returns the value of the chip parameter setup. */
static u32 set_beast_out_attack_damage(BattleObject *objectAddress, BattleObject *battleObject,
                                       AIAttackVars *attackVarsAddress,
                                       Rec_set_beast_out_attack_damage_attackVars *attackVars) {
    ChipParamsResult chipParams = write_chip_params(BEAST_OUT_ATTACK_CHIP_ID, objectAddress, attackVarsAddress, false);
    /* Base damage: the beast power table entry, scaled for the attacking object. */
    BeastScaledPower power = add_scaled_base_from_index(BEAST_OUT_POWER_TABLE_INDEX, battleObject);
    attackVars->Damage = power.total;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;
    return chipParams.chipByteB;
}

/* battle_setBeastOutAttackDamage: 0801206E-0801208A THUMB, bn6f asm00_2.s:7801
 * Returns the chip parameter setup's value in r0. r4, r6 and r7 are saved on
 * entry and restored before returning. */
Next battle_setBeastOutAttackDamage(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R0 = set_beast_out_attack_damage(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7),
                                     G(Rec_set_beast_out_attack_damage_attackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_setupBeastOutAttack ── */
/*
 * ai_setupBeastOutAttack: AI attack setup for Beast Out: writes chip 0x49 params via loc_80126EA, reads
 * alliance from r5+oBattleObject_Alliance, scales the beast power-Atk base entry via
 * battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 (with r0=0x14), stores the result in oAIAttackVars_Damage
 * and 0x94 in oAIAttackVars_ExtraDamage at r7.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801208A-080120A6 THUMB, bn6f asm00_2.s:7821). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_setupBeastOutAttack_typed) */
static Next L_ai_setupBeastOutAttack(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_0801208A:;
    /* 0801208A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801208C: mov r0, #0x49 */
    r0 = 0x49;
    /* 0801208E: bl loc_80126EA */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x8012092 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012092);
        SYNC_CHECK(0x8012092, R7);
        r0 = R0;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x8012092);
    }
    /* 08012092: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 08012094: mov r0, #0x14 */
    r0 = 0x14;
    /* 08012096: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 08012098: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x801209C | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x801209C);
        SYNC_CHECK(0x801209C, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x801209C);
    }
    /* 0801209C: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 0801209E: mov r0, #0x94 */
    r0 = 0x94;
    nz = r0;
    /* 080120A0: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080120A2: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 080120A4: pop {pc} */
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
static u32 ai_setupBeastOutAttack_typed(u32 battle_object, u32 ai_attack_vars) {
    R5 = battle_object;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_setupBeastOutAttack);
    LR = return_address;
    return R0;
}

/*
 * ai_setupBeastOutAttack(r5 = battle_object, r7 = ai_attack_vars) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_setupBeastOutAttack(void) {
    R0 = ai_setupBeastOutAttack_typed(R5, R7);
    return DONE;
}

/* ── battle_initBPwrAtkVarsTier3_80120A6 ── */
/* Starting values of the tier-3 B+Power attack setup. */
enum {
    BPOWER_ATK_DIFFICULTY_TIER = 3,
    BPOWER_ATK_INITIAL_BOOST_TIMER_AND_STEPS = 0x114,
    BPOWER_ATK_INIT_RESULT = 0x2B /* handed back to the caller once the setup is done */
};

/* Reset the AI attack state block at `vars` to its defaults for a new battle.
 * Returns BPOWER_ATK_INIT_RESULT. */
static u32 init_ai_attack_vars_sub_80120A6(AIAttackVars *vars) {
    vars->HitElementFlags = 0;
    vars->AttackVariant = BPOWER_ATK_DIFFICULTY_TIER;
    vars->ChargeReadyFlag = 0;
    vars->AttackBoost = 0;
    vars->ExtraDamage = 0;
    vars->Damage = 0;
    vars->BoostTimerAndStepIndexes = BPOWER_ATK_INITIAL_BOOST_TIMER_AND_STEPS;
    vars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
    return BPOWER_ATK_INIT_RESULT;
}

/* battle_initBPwrAtkVarsTier3_80120A6(r7 = attack vars block) -> r0 = setup result */
Next battle_initBPwrAtkVarsTier3_80120A6(void) {
    R0 = init_ai_attack_vars_sub_80120A6(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}
