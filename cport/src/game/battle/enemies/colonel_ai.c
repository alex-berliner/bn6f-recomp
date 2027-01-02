/*
 * battle/enemies/colonel_ai.c
 * The AI of Colonel, first part.
 * The AI of Colonel, second part.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_callStateStepHandler ── */
/* ai_callStateStepHandler: 08101360-0810138C THUMB, bn6f asm31.s:167298
 * Runs the AI step handler for the current script id of a battle object.
 * The script id is a byte offset into the handler table at off_810137C
 * (not an entry index). */

void colonel_random_panel_attack_turn(BattleObject *target_arg, AIState *ai_state, AIAttackVars *attack_vars,
                                      u32 *next_script_id);
u32 colonel_ai_turn(BattleObject *battle, Rec_colonel_ai_turn_ai *ai, AIAttackVars *ctx);
void ai_init_attack_panel_select_step(BattleObject *battleObject, AIAttackVars *attackVars, AIState *aiState);
void set_up_and_start_script(BattleObject *battle_obj, AIAttackVars *attack_vars, AIState *ai_state);

/* Script ids, as byte offsets into the step table. */
enum { STEP_RANDOM_PANEL_ATTACK = 0, STEP_DECIDE_TURN_ACTION = 4, STEP_INIT_PANEL_SELECT = 8, STEP_START_SCRIPT = 12 };

/* AI data layout as this function uses it: the script state sits below the attack variables. */
typedef struct {
    u8 pad_00[0x80];
    AIState State;
} AiStepRecord;

/* Finds the step for the battle object's current AI state and runs it. */
static void run_ai_step(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    AIState *ai_state = &((AiStepRecord *)ai_data)->State;
    AIAttackVars *attack_vars = (AIAttackVars *)ai_data->AttackVars;
    u32 next_script_id = 0;

    switch (ai_state->ScriptId) {
    case STEP_RANDOM_PANEL_ATTACK:
        colonel_random_panel_attack_turn(battle_object, ai_state, attack_vars, &next_script_id);
        break;
    case STEP_DECIDE_TURN_ACTION:
        colonel_ai_turn(battle_object, (Rec_colonel_ai_turn_ai *)ai_state, attack_vars);
        break;
    case STEP_INIT_PANEL_SELECT:
        ai_init_attack_panel_select_step(battle_object, attack_vars, ai_state);
        break;
    case STEP_START_SCRIPT:
        set_up_and_start_script(battle_object, attack_vars, ai_state);
        break;
    default:
        break; /* past the end of the step table: out of domain */
    }
}

/* ai_callStateStepHandler(r5 = battle object) */
Next ai_callStateStepHandler(void) {
    u32 saved_r6 = R6, saved_r5 = R5, saved_r7 = R7, return_address = LR;
    run_ai_step(G(BattleObject, R5));
    R6 = saved_r6, R7 = saved_r7, LR = return_address, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_colonelRandomPanelAttackTurnStep ── */
void queue_random_panel_attack(AIAttackVars *attackVars, BattleObject *targetArg);

enum {
    COLONEL_RANDOM_PANEL_TURNS = 2, /* attacks queued before moving on */
    COLONEL_NEXT_SCRIPT_ID = 4
};

/* Colonel AI turn step: queue a random-panel attack for two turns, then reset the
 * turn counter and switch to the next script.
 * next_script_id is written only when the script changes; while attacks are being
 * queued it keeps whatever the queue routine left there. */
void colonel_random_panel_attack_turn(BattleObject *target_arg, AIState *ai_state, AIAttackVars *attack_vars,
                                      u32 *next_script_id) {
    if (ai_state->TurnCounter < COLONEL_RANDOM_PANEL_TURNS) {
        ai_state->TurnCounter++;
        queue_random_panel_attack(attack_vars, target_arg);
        return;
    }

    ai_state->TurnCounter = 0;
    ai_state->ScriptId = COLONEL_NEXT_SCRIPT_ID;
    *next_script_id = COLONEL_NEXT_SCRIPT_ID;
}

/* ai_colonelRandomPanelAttackTurnStep(r5, r6 = AI state, r7 = attack vars) -> r1 */
Next ai_colonelRandomPanelAttackTurnStep(void) {
    colonel_random_panel_attack_turn(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R1);
    RETURN_TO_CALLER();
}

/* ── ai_colonelDecideTurnAction_81013AA ── */
enum {
    ATTACKS_BEFORE_PANEL_ATTACK = 2, /* low-HP turns counted before the panel attack */
    IDLE_TURNS_BEFORE_DECISION = 3,  /* random panel attacks queued while the target is off the listed panels */
    NO_INCOMING_DIFFICULTY = 0       /* difficulty value handed to the setup routines when none was read here */
};

/* What the colonel's turn leaves for its caller besides the exit value. */
typedef struct {
    u32 status;      /* what the last attack setup or tier lookup returned */
    u32 setup_value; /* loaded attack parameters, or the target's panel Y */
} ColonelTurn;

u32 colonel_target_hp_at_or_below_threshold(BattleObject *colonel);
ColonelPanelInitResult init_colonel_panel_attack_ai_initColonelPanelAttack(AIAttackVars *attack_vars,
                                                                           BattleObject *battle_object,
                                                                           u32 incoming_difficulty);
PanelLookup_sub_8101584 find_panel_code(BattleObject *obj);
PositiveRngResult step_positive_rng(void);
ColonelAttackSetup setup_colonel_attack(BattleObject *battleObj, AIAttackVars *attackVars);
ColonelAttackInitResult init_colonel_attack(BattleObject *battle_obj, AIAttackVars *ai_vars, u32 incoming_difficulty,
                                            const u8 *boost_by_tier);
AIAttackVars *init_colonel_panel_attack(AIAttackVars *attackVars, BattleObject *battleObj, u32 attackBoost2,
                                        u32 incomingDifficulty);
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
void queue_random_panel_attack(AIAttackVars *attackVars, BattleObject *targetArg);

/* Start Colonel's standard attack with the per-tier boost table. */
static ColonelTurn start_colonel_attack(BattleObject *battle, AIAttackVars *attack_vars, u32 incoming_difficulty,
                                        const u8 *boost_by_tier) {
    ColonelAttackInitResult attack = init_colonel_attack(battle, attack_vars, incoming_difficulty, boost_by_tier);
    return (ColonelTurn){attack.set_attack_value, (uintptr_t)attack.loaded_params};
}

/* The colonel's per-turn AI decision. */
static ColonelTurn decide_colonel_turn(BattleObject *battle, Rec_colonel_ai_turn_ai *ai, AIAttackVars *attack_vars,
                                       const u8 *boost_by_tier, u32 *exit_value) {
    *exit_value = (uintptr_t)battle->AIDataPtr->TargetObjectPtr; /* what an attack start leaves */

    /* Low-HP reaction: count attacks, and after two, launch the panel attack. */
    if (colonel_target_hp_at_or_below_threshold(battle) != 0) {
        if (ai->AttackCounter >= ATTACKS_BEFORE_PANEL_ATTACK) {
            ai->AttackCounter = 0;
            ColonelPanelInitResult panel =
                init_colonel_panel_attack_ai_initColonelPanelAttack(attack_vars, battle, NO_INCOMING_DIFFICULTY);
            return (ColonelTurn){panel.attack_result_ai_initColonelPanelAttack, (uintptr_t)panel.attack_params};
        }
        ai->AttackCounter++;
    }

    PanelLookup_sub_8101584 target = find_panel_code(battle);

    if (target.code == 0) {
        /* No target: queue random panel attacks, then on every fourth turn pick another action. */
        if (ai->TurnCounter < IDLE_TURNS_BEFORE_DECISION) {
            ai->TurnCounter++;
            queue_random_panel_attack(attack_vars, battle);
            return (ColonelTurn){0, target.panel_y};
        }
        ai->TurnCounter = 0;

        /* The colonel is below half HP: attack, then switch to the move script. */
        u32 half_max_hp = battle->MaxHP >> 1;
        u32 current_hp = battle->HP;
        if (half_max_hp > current_hp) {
            ColonelTurn turn = start_colonel_attack(battle, attack_vars, current_hp, boost_by_tier);
            ai->ScriptId = AI_SCRIPT_MOVE;
            *exit_value = AI_SCRIPT_MOVE;
            return turn;
        }

        /* Otherwise toggle the aggression flag; if it is now set, use the vars/target attack. */
        ai->AggressionFlag ^= 1;
        if (ai->AggressionFlag != 0) {
            ColonelAttackSetup setup = setup_colonel_attack(battle, attack_vars);
            return (ColonelTurn){setup.actionResult, (uintptr_t)setup.paramsSlot};
        }
        return start_colonel_attack(battle, attack_vars, current_hp, boost_by_tier);
    }

    /* Target found: start the attack if the step counter is already set. */
    if (ai->StepCounter >= 1) {
        ai->StepCounter = 0;
        return start_colonel_attack(battle, attack_vars, NO_INCOMING_DIFFICULTY, boost_by_tier);
    }

    /* Step is 0: add 1 or 2 from the RNG, then set up the panel-targeting attack. */
    PositiveRngResult rng = step_positive_rng();
    ai->StepCounter += (rng.value & 1) + 1;

    AIAttackVars *panel_setup = init_colonel_panel_attack(attack_vars, battle, target.code, rng.seed_shl1);

    AiTierResult tier = get_ai_difficulty_tier(battle, NO_INCOMING_DIFFICULTY);
    if ((s32)tier.tier < 1) {
        *exit_value = (uintptr_t)tier.aiData;
    } else {
        ai->ScriptId = AI_SCRIPT_ATTACK;
        *exit_value = AI_SCRIPT_ATTACK;
    }
    return (ColonelTurn){tier.tier, (uintptr_t)panel_setup};
}

/* The colonel's per-turn AI decision, for callers that need no register results. */
u32 colonel_ai_turn(BattleObject *battle, Rec_colonel_ai_turn_ai *ai, AIAttackVars *ctx) {
    u32 exit_value = 0;
    decide_colonel_turn(battle, ai, ctx, colonel_action_odds, &exit_value);
    return exit_value;
}

/* The shared exit at loc_810141E: the callee's results are already in place, so there is
 * nothing left to compute. */
static void colonel_ai_exit(void) {
}

/* ai_colonelDecideTurnAction_81013AA: the full function. */
Next ai_colonelDecideTurnAction_81013AA(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    ColonelTurn turn = decide_colonel_turn(G(BattleObject, R5), G(Rec_colonel_ai_turn_ai, R6), G(AIAttackVars, R7),
                                           colonel_action_odds, &R1);
    R0 = turn.status;
    R3 = turn.setup_value;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* loc_810141E: jump target at the end of the shared code. It only pops the {r4,r6,lr}
 * frame pushed by the caller. */
Next loc_810141E(void) {
    colonel_ai_exit();
    RETURN_POP_FRAME(1u << 4 | 1u << 6);
}

/* ── battle_aiInitAttackPanelSelectStep ── */
void ai_initAttackPanelSelect(BattleObject *battleObject, AIAttackVars *attackVars);

/* AI script that runs after the attack panel selection has been set up. */
#define AI_SCRIPT_AFTER_PANEL_SELECT_INIT 4

/* Set up attack panel selection for this AI, then switch its script to the next step. */
void ai_init_attack_panel_select_step(BattleObject *battleObject, AIAttackVars *attackVars, AIState *aiState) {
    ai_initAttackPanelSelect(battleObject, attackVars);

    aiState->ScriptId = AI_SCRIPT_AFTER_PANEL_SELECT_INIT;
}

Next battle_aiInitAttackPanelSelectStep(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    ai_init_attack_panel_select_step(G(BattleObject, R5), G(AIAttackVars, R7), G(AIState, R6));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── aiState_transitionToScriptId4_8101456 ── */
void init_colonel_vars_and_target(BattleObject *battleObj, AIAttackVars *attackVars);

enum { SCRIPT_ID_AFTER_SETUP = 4 };

/* Set up the Colonel attack variables and target, then switch the AI state to script 4. */
void set_up_and_start_script(BattleObject *battle_obj, AIAttackVars *attack_vars, AIState *ai_state) {
    init_colonel_vars_and_target(battle_obj, attack_vars);

    ai_state->ScriptId = SCRIPT_ID_AFTER_SETUP;
}

Next aiState_transitionToScriptId4_8101456(void) {
    u32 saved_r6 = R6;
    set_up_and_start_script(G(BattleObject, R5), G(AIAttackVars, R7), G(AIState, R6));
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── nullsub_8101462 ── */
/*
 * nullsub_8101462: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08101462-08101466
 * THUMB, bn6f asm31.s:169380). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8101462_typed) */
static Next L_nullsub_8101462(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 08101462: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08101464: pop {pc} */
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
static void sub_8101462_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_8101462);
    LR = return_address;
}

/*
 * nullsub_8101462() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_8101462(void) {
    sub_8101462_typed();
    return DONE;
}

/* ── nullsub_8101466 ── */
/*
 * nullsub_8101466: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08101466-0810146A THUMB, bn6f asm31.s:169388). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8101466_typed) */
static Next L_nullsub_8101466(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 08101466: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08101468: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8101466_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_8101466);
    LR = return_address;
}

/*
 * nullsub_8101466() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_8101466(void) {
    sub_8101466_typed();
    return DONE;
}

/* ── battle_initCombatStateWrapper ── */
struct BattleInitCombatResult init_object_combat_state(BattleObject *battle_object);

/* Initialise the combat state of the battle object being set up.
 * A plain forwarder: the result is whatever the object combat state setup
 * produces. */
static struct BattleInitCombatResult init_combat_state(BattleObject *battle_object) {
    return init_object_combat_state(battle_object);
}

/* battle_initCombatStateWrapper(r5 = battle object) -> callee's registers and flags */
Next battle_initCombatStateWrapper(void) {
    struct BattleInitCombatResult res = init_combat_state(G(BattleObject, R5));
    R3 = COLLISION_UPDATE_LEFTOVER_ADDRESS; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── battle_resetObjectOnBattleEnd ── */
EndAnimResult end_anim_and_refresh(BattleObject *object, u32 secondValue, u32 paletteRecord, u32 lastUpdateValue,
                                   bool carry, bool overflow);
/* Reset an object's combat state when the battle ends, and end the animation of its second related object.
 * Returns what the last of the two left behind. */
static EndAnimResult reset_object_on_battle_end(BattleObject *object) {
    struct BattleInitCombatResult reset = init_object_combat_state(object);
    BattleObject *related = object->RelatedObject2Ptr;
    if (related == NULL) {
        return (EndAnimResult){.secondValue = reset.disabler_high,
                               .lastUpdateValue = COLLISION_UPDATE_LEFTOVER_ADDRESS};
    }
    return end_anim_and_refresh(related, reset.disabler_high, reset.collision_address,
                                COLLISION_UPDATE_LEFTOVER_ADDRESS, false, false);
}

/* battle_resetObjectOnBattleEnd(r5 = battle object) -> r1, r3 */
Next battle_resetObjectOnBattleEnd(void) {
    EndAnimResult last = reset_object_on_battle_end(G(BattleObject, R5));
    R1 = last.secondValue;
    R3 = last.lastUpdateValue;
    RETURN_TO_CALLER();
}

/* ── ai_getPanelAttackDurationByTier_8101484 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8101484(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Run ai_getTableByteByDifficultyTier_800FE28 for this object with this routine's four-byte table
 * (30, 24, 20, 16) and return its result. */
u32 lookup_object_table_value_sub_8101484(BattleObject *object) {
    return call_sub_800FE28_sub_8101484(dword_8101494, object);
}

/* ai_getPanelAttackDurationByTier_8101484(r5 = object) -> r0 */
Next ai_getPanelAttackDurationByTier_8101484(void) {
    R0 = lookup_object_table_value_sub_8101484(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getColonelPanelAttackTierByte_8101498 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The ROM table dword_81014A8 has one byte for each enemy AI difficulty tier, lowest first:
 * 24, 24, 24, 24. An AI version above the last tier reads the bytes after it. */

/* Return the panel attack duration for this object's AI difficulty tier. */
u32 lookup_with_table_81014A8(BattleObject *object) {
    return read_ai_tier_byte(dword_81014A8, object);
}

/* ai_getColonelPanelAttackTierByte_8101498(r5 = object) -> r0 */
Next ai_getColonelPanelAttackTierByte_8101498(void) {
    R0 = lookup_with_table_81014A8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_colonelPanelAttackSetTimers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_colonelPanelAttackSetTimers(u32 valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(G(u8, valuesByTier), tier_source);
}

/* Set the timers for Colonel's panel attack: pass the packed timer table
 * (four bytes of 0x1E, i.e. 30 each) to the difficulty tier lookup and
 * return the byte it finds. actor is the object the lookup works on. */
u32 colonel_panel_attack_set_timers(BattleObject *actor) {
    return call_sub_800FE28_ai_colonelPanelAttackSetTimers(A_dword_81014BC, actor);
}

/* ai_colonelPanelAttackSetTimers(actor) -> tier byte in R0 */
Next ai_colonelPanelAttackSetTimers(void) {
    R0 = colonel_panel_attack_set_timers(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── getAiAttackDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_getAiAttackDuration(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Look up how long this object's AI attack lasts. ai_getTableByteByDifficultyTier_800FE28 selects the value
 * for `object` from a four-byte duration table (all four entries are 40). */
u32 get_ai_attack_duration_getAiAttackDuration(BattleObject *object) {
    return call_sub_800FE28_getAiAttackDuration(dword_81014D0, object);
}

/* getAiAttackDuration(r5 = battle object) -> r0 = duration */
Next getAiAttackDuration(void) {
    R0 = get_ai_attack_duration_getAiAttackDuration(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierByteAll24_81014D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_81014D4(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Run ai_getTableByteByDifficultyTier_800FE28 for the object at `object`, using this function's fixed
 * parameter table (the four bytes 0x18, 0x18, 0x18, 0x18 at dword_81014E4).
 * Returns the tier byte the lookup produced. */
u32 lookup_with_uniform_0x18_table(BattleObject *object) {
    return call_sub_800FE28_sub_81014D4(dword_81014E4, object);
}

/* ai_getTierByteAll24_81014D4(object = object) -> the attack panel selection timing */
Next ai_getTierByteAll24_81014D4(void) {
    R0 = lookup_with_uniform_0x18_table(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_lookupDifficultyTierByteA_81014E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_81014E8(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Run ai_getTableByteByDifficultyTier_800FE28 on this function's four-entry byte table {2, 3, 3, 4}
 * for the given object, and return its tier value. */
u32 resolve_table_value(BattleObject *object) {
    return call_sub_800FE28_sub_81014E8(dword_81014F8, object);
}

/* ai_lookupDifficultyTierByteA_81014E8(object) -> result */
Next ai_lookupDifficultyTierByteA_81014E8(void) {
    R0 = resolve_table_value(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getColonelAttackDuration ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* Colonel's attack duration: the duration table (one byte per enemy AI difficulty
 * tier: 0x14, 0x10, 0x0C, 0x0A) is read at the tier of the attacking battle object. */
u32 get_colonel_attack_duration(const u8 *durationByTier, BattleObject *attacker) {
    return read_ai_tier_byte(durationByTier, attacker);
}

/* ai_getColonelAttackDuration(r5 = battle object) -> r0 = duration */
Next ai_getColonelAttackDuration(void) {
    R0 = get_colonel_attack_duration(G(u8, A_dword_810150C), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_lookupDifficultyTierByteB_8101510 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* Return the object's byte from a four-entry difficulty tier table (30, 26, 22, 18),
 * picked by the enemy AI difficulty tier of the object. */
u32 select_table_value_8101510(const u8 *values_by_tier, BattleObject *object) {
    return read_ai_tier_byte(values_by_tier, object);
}

/* ai_lookupDifficultyTierByteB_8101510(object) -> the tier byte */
Next ai_lookupDifficultyTierByteB_8101510(void) {
    R0 = select_table_value_8101510(G(u8, A_dword_8101520), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getColonelAttackTierByte_8101524 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8101524(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Look up the object's tier byte in the 4-entry table at dword_8101534
 * (80, 70, 66, 60) and return the value ai_getTableByteByDifficultyTier_800FE28 picks. */
u32 colonel_attack_tier_byte(BattleObject *object) {
    return call_sub_800FE28_sub_8101524(dword_8101534, object);
}

/* ai_getColonelAttackTierByte_8101524(r5 = object) -> r0 */
Next ai_getColonelAttackTierByte_8101524(void) {
    R0 = colonel_attack_tier_byte(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_readColonelAttackTierByte_8101538 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* Return the Colonel attack's byte for the object's enemy AI difficulty tier,
 * taken from the given 4-entry table. */
u32 lookup_with_table_8101548(const u8 *values_by_tier, BattleObject *object) {
    return read_ai_tier_byte(values_by_tier, object);
}

/* ai_readColonelAttackTierByte_8101538(object) -> the tier byte */
Next ai_readColonelAttackTierByte_8101538(void) {
    R0 = lookup_with_table_8101548(G(u8, A_dword_8101548), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getColonelPanelAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getColonelPanelAttackParams(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* byte_8101568 holds two consecutive 4-entry byte tables */
#define COLONEL_PARAM_TABLE_SIZE 4

/* Look up the two parameters of Colonel's panel attack for this actor,
 * one from each table, by the actor's AI difficulty tier. */
ColonelPanelAttackParams get_colonel_panel_attack_params(BattleObject *actor) {
    ColonelPanelAttackParams params;

    params.first = call_sub_800FE28_ai_getColonelPanelAttackParams(byte_8101568, actor);
    params.second = call_sub_800FE28_ai_getColonelPanelAttackParams(&byte_8101568[COLONEL_PARAM_TABLE_SIZE], actor);
    return params;
}

/* Adapter: takes the actor and hands back the two panel-attack parameters. */
Next ai_getColonelPanelAttackParams(void) {
    ColonelPanelAttackParams params = get_colonel_panel_attack_params(G(BattleObject, R5));
    R0 = params.first;
    R1 = params.second;
    RETURN_TO_CALLER();
}

/* ── ai_colonelPanelAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_colonelPanelAttackParams(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Pick Colonel's panel attack parameter from his four-entry table
 * (30, 24, 16, 12). ai_getTableByteByDifficultyTier_800FE28 chooses the entry for this battle object. */
u32 colonel_panel_attack_params(BattleObject *battle_object) {
    return call_sub_800FE28_ai_colonelPanelAttackParams(byte_8101580, battle_object);
}

/* ai_colonelPanelAttackParams(r5 = battle object) -> r0 */
Next ai_colonelPanelAttackParams(void) {
    R0 = colonel_panel_attack_params(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getOpposingPlayerPanelCode_8101584 ── */
FindPlayerResult find_player_actor(u32 alliance);

enum {
    PANEL_CODE_ENTRY_COUNT = 5, /* entries in the (column, row, code) table */
    MIRRORED_COLUMN_SUM = 7     /* a column and its mirror image add up to this */
};

/* Panel lookup: find the player on the side opposite the object and scan a table
 * of (x, y, code) panel triples. The table's x is mirrored when the object's
 * alliance is nonzero. Returns the matching code, or 0 if none matches. */

PanelLookup_sub_8101584 find_panel_code(BattleObject *obj) {
    PanelLookup_sub_8101584 out;
    BattleObject *player = find_player_actor(obj->Alliance ^ 1).actor;
    u32 panel_x = player->PanelX;
    u32 panel_y = player->PanelY;
    u32 code = 0;
    u32 slot;

    for (slot = 0; slot < PANEL_CODE_ENTRY_COUNT; slot++) {
        const Rec_byte_81015D4 *entry = &byte_81015D4[slot];
        u32 x = entry->unk_00;
        u32 y = entry->unk_01;
        u32 entry_code = entry->unk_02;
        if (obj->Alliance != 0) {
            x = MIRRORED_COLUMN_SUM - x; /* mirror columns for this side */
        }
        if (x == panel_x && y == panel_y) {
            code = entry_code;
            break;
        }
    }

    out.code = code;
    out.panel_y = panel_y;
    return out;
}

Next ai_getOpposingPlayerPanelCode_8101584(void) {
    PanelLookup_sub_8101584 lookup = find_panel_code(G(BattleObject, R5));
    R0 = lookup.code;
    R3 = lookup.panel_y;
    RETURN_TO_CALLER();
}

/* ── ai_colonelTargetHpAtOrBelowThreshold ── */
u32 pack_ai_table_entries(u32 row, BattleObject *battle_object);
FindPlayerResult find_player_actor(u32 alliance);

enum {
    COLONEL_HP_THRESHOLD_ROW = 4 /* row of the AI-version tables that holds the HP threshold */
};

/* Colonel AI condition: returns 1 if the opposing player's HP is at or below
 * Colonel's HP threshold, otherwise 0. */
u32 colonel_target_hp_at_or_below_threshold(BattleObject *colonel) {
    BattleObject *target = find_player_actor(colonel->Alliance ^ 1).actor;
    u16 target_hp = target->HP;

    /* Only the low halfword of the looked-up pair is the threshold. */
    u16 threshold = pack_ai_table_entries(COLONEL_HP_THRESHOLD_ROW, colonel);

    return target_hp <= threshold;
}

/* ai_colonelTargetHpAtOrBelowThreshold(r5 = Colonel's battle object) -> r0 (bool) */
Next ai_colonelTargetHpAtOrBelowThreshold(void) {
    u32 saved_r4 = R4; /* the original preserves r4 across its calls */
    R0 = colonel_target_hp_at_or_below_threshold(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_colonelQueueRandomPanelAttack ── */
u32 lookup_object_table_value_sub_8101484(BattleObject *object);
void start_attack4(u32 action, u32 object);

enum {
    COLONEL_PANEL_ATTACK_ACTION = 9, /* action started for the random-panel attack */
};

/* ai_colonelQueueRandomPanelAttack: 08101606-0810161A THUMB
 * Points the AI attack's panel chooser at object_pickRandomFilteredPanel, stores
 * the attack duration for the current AI tier, then starts the panel attack. */
void queue_random_panel_attack(AIAttackVars *attackVars, BattleObject *targetArg) {
    attackVars->PanelChooseCallback = A_object_pickRandomFilteredPanel + 1;

    u32 duration = lookup_object_table_value_sub_8101484(targetArg);
    attackVars->AttackDuration = duration;

    start_attack4(COLONEL_PANEL_ATTACK_ACTION, (uintptr_t)targetArg);
}

/* ai_colonelQueueRandomPanelAttack(r5 = target arg, r7 = attack vars, lr = return) */
Next ai_colonelQueueRandomPanelAttack(void) {
    queue_random_panel_attack(G(AIAttackVars, R7), G(BattleObject, R5));
    R0 = 0; /* the attack start returns 0 */
    R1 = (u32)(uintptr_t)G(BattleObject, R5)->AIDataPtr->TargetObjectPtr;
    RETURN_TO_CALLER();
}

/* ── ai_colonelInitPanelAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *load_colonel_attack_params(u32 attack_id, BattleObject *battle_object);

u32 lookup_with_table_81014A8(BattleObject *object);
/* generated wrapper: ai_getColonelPanelAttackTierByte_8101498 calls its typed function lookup_with_table_81014A8 directly (C values, no guest registers) */
static inline u32 call_sub_8101498(BattleObject *object) {
    return lookup_with_table_81014A8(object);
}

u32 colonel_panel_attack_set_timers(BattleObject *actor);
/* generated wrapper: ai_colonelPanelAttackSetTimers calls its typed function colonel_panel_attack_set_timers directly (C values, no guest registers) */
static inline u32 call_ai_colonelPanelAttackSetTimers(BattleObject *actor) {
    return colonel_panel_attack_set_timers(actor);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_ai_colonelInitPanelAttack(u32 alliance) {
    return find_player_actor(alliance).actor;
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_ai_colonelInitPanelAttack(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

enum { COLONEL_PANEL_ATTACK_ACTION_ai_colonelInitPanelAttack = 0xA };

/* Set up the colonel's panel-attack state for a new attack cycle: store the
 * boost, look up the difficulty tier, reset the hit element flags, load the
 * attack parameters, start the timers, and point the target at the opposing
 * player. Returns the attack vars that the parameter load reports. */
AIAttackVars *init_colonel_panel_attack(AIAttackVars *attackVars, BattleObject *battleObj, u32 attackBoost2,
                                        u32 incomingDifficulty) {
    attackVars->AttackBoost2 = attackBoost2;
    AiTierResult tierResult = get_ai_difficulty_tier(battleObj, incomingDifficulty);
    attackVars->AttackVariant = tierResult.tier;
    attackVars->HitElementFlags = 0;

    AIAttackVars *paramVars = load_colonel_attack_params(0, battleObj);
    attackVars->AttackDuration = call_sub_8101498(battleObj);
    attackVars->TimerOrCycles = call_ai_colonelPanelAttackSetTimers(battleObj);

    attackVars->PanelChooseCallback = A_ai_pickRandomPanelScanningColumns + 1;

    /* Target the first player on the opposing side. */
    u32 alliance = battleObj->Alliance;
    u32 opposingAlliance = alliance ^ 1;
    attackVars->TargetObjectPtr = call_battle_findPlayer_ai_colonelInitPanelAttack(opposingAlliance);

    call_object_setAttack0_ai_colonelInitPanelAttack(COLONEL_PANEL_ATTACK_ACTION_ai_colonelInitPanelAttack, battleObj);
    return paramVars;
}

/* ai_colonelInitPanelAttack: 0810161A-08101652 THUMB
 * inputs: r0 (attack boost), r2 (incoming difficulty), r5 (battle object), r7 (AI attack vars)
 * outputs: r2 (left by the callees) r3 r5 r6 */
Next ai_colonelInitPanelAttack(void) {
    R3 = (uintptr_t)init_colonel_panel_attack(G(AIAttackVars, R7), G(BattleObject, R5), R0, R2);
    RETURN_TO_CALLER();
}

/* ── battle_aiInitAttackPanelSelect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
/* generated wrapper: battle_getAiDifficultyTier_800FE36 calls its typed function get_ai_difficulty_tier directly (C values, no guest registers) */
static inline u32 call_battle_getAiDifficultyTier_800FE36_battle_aiInitAttackPanelSelect(BattleObject *battleObject) {
    return get_ai_difficulty_tier(battleObject, 0).tier;
}

AIAttackVars *load_colonel_attack_params(u32 attack_id, BattleObject *battle_object);

u32 get_ai_attack_duration_getAiAttackDuration(BattleObject *object);
/* generated wrapper: getAiAttackDuration calls its typed function get_ai_attack_duration_getAiAttackDuration directly (C values, no guest registers) */
static inline u32 call_getAiAttackDuration(BattleObject *object) {
    return get_ai_attack_duration_getAiAttackDuration(object);
}

u32 lookup_with_uniform_0x18_table(BattleObject *object);
/* generated wrapper: ai_getTierByteAll24_81014D4 calls its typed function lookup_with_uniform_0x18_table directly (C values, no guest registers) */
static inline u32 call_sub_81014D4(BattleObject *object) {
    return lookup_with_uniform_0x18_table(object);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_battle_aiInitAttackPanelSelect(u32 alliance) {
    return find_player_actor(alliance).actor;
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_battle_aiInitAttackPanelSelect(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

enum {
    PANEL_SELECT_ATTACK_BOOST = 4,
    PANEL_SELECT_COLONEL_ATTACK = 1, /* attack number for the Colonel parameter tables */
    PANEL_SELECT_ACTION = 10         /* action state the object is put into */
};

/* Start the AI's attack-panel selection for a battle object: set the attack
 * parameters, then aim the attack at the player object on the opposing side.
 * Returns the pointer handed back by the Colonel parameter loader. */
static AIAttackVars *init_attack_panel_select(BattleObject *battleObject, AIAttackVars *attackVars) {
    AIAttackVars *loadedVars;
    u32 alliance;

    attackVars->AttackBoost2 = PANEL_SELECT_ATTACK_BOOST;

    attackVars->AttackVariant = call_battle_getAiDifficultyTier_800FE36_battle_aiInitAttackPanelSelect(battleObject);

    attackVars->HitElementFlags = 0;

    loadedVars = load_colonel_attack_params(PANEL_SELECT_COLONEL_ATTACK, battleObject);

    attackVars->AttackDuration = call_getAiAttackDuration(battleObject);

    attackVars->TimerOrCycles = call_sub_81014D4(battleObject);

    /* Panel-choose callback (the added 1 is the Thumb bit). */
    attackVars->PanelChooseCallback = A_ai_pickRandomPanelScanningColumns + 1;

    /* Target the player on the other side (alliance flipped). */
    alliance = battleObject->Alliance;
    attackVars->TargetObjectPtr = call_battle_findPlayer_battle_aiInitAttackPanelSelect(alliance ^ 1);

    call_object_setAttack0_battle_aiInitAttackPanelSelect(PANEL_SELECT_ACTION, battleObject);

    return loadedVars;
}

void ai_initAttackPanelSelect(BattleObject *battleObject, AIAttackVars *attackVars) {
    init_attack_panel_select(battleObject, attackVars);
}

/* battle_aiInitAttackPanelSelect: r5 = battle object, r7 = attack-vars block.
 * r3 is what the Colonel parameter loader returns; r5 and r6 are untouched. */
Next battle_aiInitAttackPanelSelect(void) {
    R3 = (uintptr_t)init_attack_panel_select(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_initColonelVarsAndTarget_810168C ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *load_colonel_attack_params(u32 attack_id, BattleObject *battle_object);
u32 get_colonel_attack_duration(const u8 *durationByTier, BattleObject *attacker);
u32 resolve_table_value(BattleObject *object);
u32 select_table_value_8101510(const u8 *values_by_tier, BattleObject *object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    COLONEL_ATTACK_PARAMS_ID = 2,
    ACTION_COLONEL_ATTACK = 0xB,
};

/* Sets up the colonel AI attack variables for this battle object, picks the
 * opposing side's player object as the attack target and starts the attack action. */
ColonelAttackSetup setup_colonel_attack(BattleObject *battleObj, AIAttackVars *attackVars) {
    ColonelAttackSetup setup;

    /* Difficulty tier, then mark the attack vars as initialized.
     * The incoming difficulty only feeds a result that is not used here. */
    attackVars->AttackVariant = get_ai_difficulty_tier(battleObj, 0).tier;
    attackVars->HitElementFlags = 1;

    setup.paramsSlot = load_colonel_attack_params(COLONEL_ATTACK_PARAMS_ID, battleObj);

    /* Per-difficulty timing and boost values; the two ROM tables have no header declaration. */
    attackVars->AttackDuration = get_colonel_attack_duration(dword_810150C, battleObj);
    attackVars->AttackBoost2 = resolve_table_value(battleObj);
    attackVars->TimerOrCycles = select_table_value_8101510(dword_8101520, battleObj);

    /* Panel-choose callback: the Thumb address of battle_pickRandomPanelInEndColumn_81038FE. */
    attackVars->PanelChooseCallback = A_battle_pickRandomPanelInEndColumn_81038FE + 1;

    /* Target the player on the opposing side (alliance flipped). */
    attackVars->TargetObjectPtr = find_player_actor(battleObj->Alliance ^ 1).actor;

    setup.actionResult = set_attack_zero(ACTION_COLONEL_ATTACK, battleObj);
    return setup;
}

void init_colonel_vars_and_target(BattleObject *battleObj, AIAttackVars *attackVars) {
    setup_colonel_attack(battleObj, attackVars);
}

/* Thin adapter: r5 = battle object, r7 = AI attack vars. */
Next aiAttack_initColonelVarsAndTarget_810168C(void) {
    ColonelAttackSetup setup = setup_colonel_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = setup.actionResult;
    R3 = (uintptr_t)setup.paramsSlot;
    R1 = (u32)(uintptr_t)G(BattleObject, R5)->AIDataPtr->TargetObjectPtr;
    RETURN_TO_CALLER();
}

/* ── ai_initColonelAttack ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *load_colonel_attack_params(u32 attack_id, BattleObject *battle_object);
u32 colonel_attack_tier_byte(BattleObject *object);
u32 lookup_with_table_8101548(const u8 *values_by_tier, BattleObject *object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    COLONEL_PARAMS_ATTACK_ID = 3, /* selects which Colonel parameter pair to load */
    COLONEL_INIT_ACTION = 0xC     /* action the Colonel object starts in */
};

/* Set up the colonel's attack: store the difficulty tier and timing, reset the
 * hit element flags, set the panel-choose callback, and target the opposing
 * player. Then start action 0xC on the colonel object. */
ColonelAttackInitResult init_colonel_attack(BattleObject *battle_obj, AIAttackVars *ai_vars, u32 incoming_difficulty,
                                            const u8 *boost_by_tier) {
    ColonelAttackInitResult result;
    u32 alliance;

    ai_vars->AttackVariant = get_ai_difficulty_tier(battle_obj, incoming_difficulty).tier;
    ai_vars->HitElementFlags = 0;

    result.loaded_params = load_colonel_attack_params(COLONEL_PARAMS_ATTACK_ID, battle_obj);

    ai_vars->AttackDuration = colonel_attack_tier_byte(battle_obj);
    ai_vars->AttackBoost2 = lookup_with_table_8101548(boost_by_tier, battle_obj);

    /* The literal pool holds battle_pickRandomPanelInEndColumn_81038FE+1 (the Thumb callback address). */
    ai_vars->PanelChooseCallback = A_battle_pickRandomPanelInEndColumn_81038FE + 1;

    /* Target the player on the opposite side of this object. */
    alliance = battle_obj->Alliance ^ 1;
    ai_vars->TargetObjectPtr = find_player_actor(alliance).actor;

    result.set_attack_value = set_attack_zero(COLONEL_INIT_ACTION, battle_obj);
    return result;
}

/* Thin adapter: r5 = battle object, r7 = AI attack vars, r2 = incoming difficulty. */
Next ai_initColonelAttack(void) {
    ColonelAttackInitResult result =
        init_colonel_attack(G(BattleObject, R5), G(AIAttackVars, R7), R2, G(u8, A_dword_8101548));
    R0 = result.set_attack_value;
    R3 = (uintptr_t)result.loaded_params;
    R1 = (u32)(uintptr_t)G(BattleObject, R5)->AIDataPtr->TargetObjectPtr;
    RETURN_TO_CALLER();
}

/* ── ai_initColonelPanelAttack ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *load_colonel_attack_params(u32 attack_id, BattleObject *battle_object);
ColonelPanelAttackParams get_colonel_panel_attack_params(BattleObject *actor);
u32 colonel_panel_attack_params(BattleObject *battle_object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    COLONEL_PANEL_PARAMS_ID = 4,       /* attack whose packed parameters are loaded for the panel attack */
    ACTION_COLONEL_PANEL_ATTACK = 0xD, /* action state the battle object enters */
};

/* Sets up the Colonel's panel-attack AI state for battle object `battle_object`:
 * fills the AI attack variables, targets the opposing player and starts the
 * attack action. */
ColonelPanelInitResult init_colonel_panel_attack_ai_initColonelPanelAttack(AIAttackVars *attack_vars,
                                                                           BattleObject *battle_object,
                                                                           u32 incoming_difficulty) {
    ColonelPanelInitResult result;

    attack_vars->AttackVariant = get_ai_difficulty_tier(battle_object, incoming_difficulty).tier;
    attack_vars->HitElementFlags = 0;

    result.attack_params = load_colonel_attack_params(COLONEL_PANEL_PARAMS_ID, battle_object);

    /* Boost and timer come from the same query. */
    ColonelPanelAttackParams panel_params = get_colonel_panel_attack_params(battle_object);
    attack_vars->AttackBoost2 = panel_params.first;
    attack_vars->TimerOrCycles = panel_params.second;

    attack_vars->AttackDuration = colonel_panel_attack_params(battle_object);

    /* Scratch slot points at the battle object's extra variables. */
    attack_vars->ScratchVarWord = (uintptr_t)battle_object->ExtraVars;

    /* Panel-choose callback (Thumb address). */
    attack_vars->PanelChooseCallback = A_object_checkPanelTwoBehind + 1;

    /* Target the opposing side's player object. */
    u32 opposing_alliance = battle_object->Alliance ^ 1;
    attack_vars->TargetObjectPtr = find_player_actor(opposing_alliance).actor;

    result.attack_result_ai_initColonelPanelAttack = set_attack_zero(ACTION_COLONEL_PANEL_ATTACK, battle_object);
    return result;
}

/* ai_initColonelPanelAttack(r5 = battle object, r7 = AI attack vars) */
Next ai_initColonelPanelAttack(void) {
    ColonelPanelInitResult result =
        init_colonel_panel_attack_ai_initColonelPanelAttack(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    R0 = result.attack_result_ai_initColonelPanelAttack;
    R3 = (uintptr_t)result.attack_params;
    R1 = (u32)(uintptr_t)G(BattleObject, R5)->AIDataPtr->TargetObjectPtr;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectCombatState ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    COMBAT_INIT_CLEARED_FLAGS = 0x40,  /* ObjectFlags1 bit(s) cleared when combat state is reset */
    COMBAT_INIT_SELF_TABLE_ARG = 1,    /* own-side argument of the collision update */
    COMBAT_INIT_TARGET_TABLE_ARG = 2,  /* target-side argument of the collision update */
    COMBAT_INIT_HIT_MODIFIER_BASE = 3, /* base hit modifier of the collision update */
};

/* battle_initObjectCombatState: 0810173C-0810176E
 * Clears the object's combat flag, claims a status-list slot, sets up the collision
 * data and its region, then copies the damage-counter disabler into the collision
 * record: low halfword -> self damage, low byte -> stamina damage counter disabler.
 * Returns the low halfword, the high halfword, the collision data address, and as
 * carry bit 15 of the disabler (the last bit shifted out to get the high halfword). */
struct BattleInitCombatResult init_object_combat_state(BattleObject *battle_object) {
    u32 disabler;
    CollisionData *collision;
    u32 self_damage;

    clear_object_flags(COMBAT_INIT_CLEARED_FLAGS, battle_object);
    status_list_add(0, 0, battle_object);
    update_collision_data(battle_object, COMBAT_INIT_HIT_MODIFIER_BASE, COMBAT_INIT_SELF_TABLE_ARG,
                          COMBAT_INIT_TARGET_TABLE_ARG);
    set_collision_region_object_setCollisionRegion(battle_object, 1); /* collision region 1 */

    disabler = battle_object->DamageAndStaminaDamageCounterDisabler;
    collision = battle_object->CollisionDataPtr;

    self_damage = disabler & 0xFFFF;
    collision->SelfDamage = self_damage;
    collision->StaminaDamageCounterDisabler = self_damage;

    return (struct BattleInitCombatResult){self_damage, disabler >> 16, (uintptr_t)collision, (disabler >> 15) & 1};
}

/* r0 = low halfword, r1 = high halfword, r2 = collision ptr, r3 = the ROM address the
 * collision update leaves there, r5 = battle object.
 * Flags come from the LSR #16 on r1: N = 0, Z = (r1 == 0), C = bit 15 of the input.
 * CMN(-c, r1 + c) reproduces that: for c = 0 it is CMN(0, r1), and for c = 1
 * it is CMN(0xFFFFFFFF, r1 + 1), which carries out and leaves r1 in the result.
 * V is cleared by this. */
Next battle_initObjectCombatState(void) {
    u32 entry_lr = LR;
    struct BattleInitCombatResult res = init_object_combat_state(G(BattleObject, R5));

    R0 = res.self_damage;
    R1 = res.disabler_high;
    R2 = res.collision_address, R3 = COLLISION_UPDATE_LEFTOVER_ADDRESS;
    SET_FLAGS_ADD(0u - res.carry, res.disabler_high + res.carry);
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── ai_loadColonelAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_ai_loadColonelAttackParams(u32 table,
                                                                                          BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { COLONEL_ATTACK_TABLE_ENTRY_SIZE = 8 };

/* Pack Colonel's version-specific damage and extra damage into the attack vars. */
AIAttackVars *load_colonel_attack_params(u32 attack_id, BattleObject *battle_object) {
    u32 table_offset = attack_id * COLONEL_ATTACK_TABLE_ENTRY_SIZE;
    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_ai_loadColonelAttackParams(A_byte_81017D8 + table_offset,
                                                                                         battle_object);
    u32 extra_damage = call_battle_aiGetVersionedTableEntry_800FE12_ai_loadColonelAttackParams(
        A_byte_8101814 + table_offset, battle_object);

    AIAttackVars *attack_vars = (AIAttackVars *)battle_object->AIDataPtr->AttackVars;
    attack_vars->DamageAndExtraDamage = damage | (extra_damage << 16);
    return attack_vars;
}

/* ai_loadColonelAttackParams(r0 = attack id, r5 = battle object) -> r3 */
Next ai_loadColonelAttackParams(void) {
    R3 = (uintptr_t)load_colonel_attack_params(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getVersionedTableValuePair_810179C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_sub_810179C(u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum {
    AI_TABLE_ROW_SIZE = 8 /* bytes per row of the AI parameter tables */
};

/* Looks up the entry for the object's AI version in one row of an AI
 * parameter table. */
static u32 ai_table_entry_at(u32 table, u32 row, BattleObject *battle_object) {
    return call_battle_aiGetVersionedTableEntry_800FE12_sub_810179C(row * AI_TABLE_ROW_SIZE + table, battle_object);
}

/* Packs the entries of one row from two AI tables: the first table's in the
 * low halfword, the second's shifted into the high halfword. */
u32 pack_ai_table_entries(u32 row, BattleObject *battle_object) {
    u32 low_entry = ai_table_entry_at(A_byte_81017D8, row, battle_object);
    u32 high_entry = ai_table_entry_at(A_byte_8101814, row, battle_object);
    return (high_entry << 16) | low_entry;
}

/* ai_getVersionedTableValuePair_810179C(r0 = row, r5 = battle object) -> r0 = packed entries.
 * r4 and r6 are preserved by the original, so they are not written here. */
Next ai_getVersionedTableValuePair_810179C(void) {
    R0 = pack_ai_table_entries(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStepByHitElement_81030A0 ── */
/* the handlers of off_81030B4 (typed functions, called directly) */
void start_panel_lunge(BattleObject *object, u32 state_arg, AIAttackVars *attack_vars);
void ai_attackStepAdvanceFuture3_body(BattleObject *battleObject, AIAttackVars *attackVars,
                                      CollisionPanelsResult *panels);
ExitAttackResult update_attack_state_sub_810313C(BattleObject *battle_object, AIAttackVars *attack_vars, u32 data_addr,
                                                 u32 ai_data_addr);
/* Selectors of off_81030B4 (a byte offset; the ROM words, in order: 0x081030c1, 0x08103111, 0x0810313d). */
enum {
    RUN_AI_START_PANEL_LUNGE = 0,
    RUN_AI_ATTACK_STEP_ADVANCE_FUTURE3 = 4,
    RUN_AI_ATTACK_WAIT_THEN_SET_MOVING_THEN_EXIT_810313C = 8,
};

/* Run the current step of this attack. The byte read from the attack variables
 * is already a byte offset into the handler table (0, 4 or 8):
 * ai_startPanelLunge, ai_attackStepAdvanceFuture3, aiAttack_waitThenSetMovingThenExit_810313C. */
static void run_attack_step_sub_81030A0(AIAttackVars *attack_vars, BattleObject *object, u32 state_arg,
                                        AIAttackVars *attack_vars_2) {
    u32 step_offset = attack_vars->AttackStep;

    switch (step_offset) {
    case RUN_AI_START_PANEL_LUNGE:
        start_panel_lunge(object, state_arg, attack_vars_2);
        break;
    case RUN_AI_ATTACK_STEP_ADVANCE_FUTURE3: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        ai_attackStepAdvanceFuture3_body(object, attack_vars_2, &panels);
        break;
    }
    case RUN_AI_ATTACK_WAIT_THEN_SET_MOVING_THEN_EXIT_810313C:
        update_attack_state_sub_810313C(object, attack_vars_2, 0, 0);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf70bb500) */
        break;
    }
}

/* aiAttack_dispatchStepByHitElement_81030A0(r7 = AIAttackVars); the output registers are whatever the handler
 * leaves, except r7, which is preserved across the handler. */
Next aiAttack_dispatchStepByHitElement_81030A0(void) {
    u32 attack_vars_addr = R7;
    run_attack_step_sub_81030A0(G(AIAttackVars, attack_vars_addr), G(BattleObject, R5), R6, G(AIAttackVars, R7));
    R7 = attack_vars_addr;
    RETURN_TO_CALLER();
}

/* ── ai_startPanelLunge ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_startPanelLunge: 081030C0-08103110 THUMB, bn6f asm31.s:171478
 *
 * If the object cannot move, exit its attack state. Otherwise pick a panel
 * with the AI's callback, reserve it, lock the object's slide, and start the
 * lunge animation. The state argument is not used here. */
void start_panel_lunge(BattleObject *object, u32 state_arg, AIAttackVars *attack_vars) {
    if (!object_can_move(object)) {
        exit_attack_state_object_exitAttackState(object);
        return;
    }

    /* The panel requirements are selected by the object's alliance. */
    const Rec_byte_8103100 *entry = &byte_8103100[object->Alliance];
    u32 required_flags = entry->unk_00;
    u32 excluded_flags = entry->unk_04;

    AiPanelPosition panel = choose_ai_target_panel(0, attack_vars->PanelChooseCallback, required_flags, excluded_flags,
                                                   object, attack_vars);

    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;

    /* The reservation gets the chooser's full 32-bit coordinates. */
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    object->CurAnim = CUR_ANIM_DESPAWN; /* used here as the lunge animation */
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* ai_startPanelLunge(r5 = object, r6 = state arg, r7 = attack vars) */
Next ai_startPanelLunge(void) {
    start_panel_lunge(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepAdvanceFuture3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* object_removePanelReserve returns the reservation result in its r3; it is unused here. */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackStepAdvanceFuture3(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackStepAdvanceFuture3(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* ai_attackStepAdvanceFuture3 (08103110)
 * Counts down the attack step timer. When it runs out, moves the battle object
 * onto its future panel, plays the attack animation, releases the panel
 * reservation, refreshes its coordinates and collision, then arms the next step
 * timer and sets the attack step for the strike. */

enum { FUTURE3_ANIM_SHOOT = 3, FUTURE3_STEP_TIMER_TICKS = 3, FUTURE3_ATTACK_STEP_NEXT = 8 };

void ai_attackStepAdvanceFuture3_body(BattleObject *battleObject, AIAttackVars *attackVars,
                                      CollisionPanelsResult *panels) {
    /* Count the step timer down by one tick. The branch tests the signed
     * result, so a timer already at 0 counts as expired. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;

    /* Timer still running: nothing else happens this frame. */
    if (remaining > 0) {
        return;
    }

    /* Timer expired: snap the object onto its future panel and play the animation. */
    u8 futurePanelX = battleObject->FuturePanelX;
    u8 futurePanelY = battleObject->FuturePanelY;
    battleObject->CurAnim = FUTURE3_ANIM_SHOOT;
    battleObject->PanelX = futurePanelX;
    battleObject->PanelY = futurePanelY;

    /* Release the reservation on the new panel, then refresh coordinates and collision from it. */
    call_object_removePanelReserve_ai_attackStepAdvanceFuture3(futurePanelX, futurePanelY, (uintptr_t)battleObject);
    call_object_setCoordinatesFromPanels_ai_attackStepAdvanceFuture3(battleObject);
    *panels = update_collision_panels_object_updateCollisionPanels(battleObject);

    /* Arm the next step. */
    attackVars->StepTimer = FUTURE3_STEP_TIMER_TICKS;
    attackVars->AttackStep = FUTURE3_ATTACK_STEP_NEXT;
    attackVars->StepInitialized = 0;
}

Next ai_attackStepAdvanceFuture3(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    /* The second and fourth argument registers are left as the collision update
     * leaves them (or untouched before the timer ends). */
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    ai_attackStepAdvanceFuture3_body(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R1 = (R1 & ~panels.done_mask) | panels.delta_y, R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4,
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitThenSetMovingThenExit_810313C ── */
/* Declarations of the game functions it calls. */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    STARTUP_CLEARED_OBJECT_FLAG_sub_810313C = 1 << 6 /* ObjectFlags1 bit dropped when the startup phase ends */
};

/* Counts down an attack's step timer and stores the new value.
 * Returns true when the timer has run out (it was 1 or less before this step).
 * The timer is read as unsigned. */
static bool tick_step_timer_sub_810313C(AIAttackVars *attack_vars) {
    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    return remaining <= 0;
}

/* Advances one AI attack step.
 * Element 0 is the startup phase: when its timer runs out, clear the animation,
 * set the "currently moving" flag and switch to the active phase (element 4)
 * with the attack's duration.
 * Any other element is the active phase: when its timer runs out, exit the
 * attack state.
 * The result is laid out as the one of leaving the attack state: its first member
 * is the data address handed back to the caller and ai_data the AI data address.
 * Both incoming values are kept unless a callee replaces them. */
ExitAttackResult update_attack_state_sub_810313C(BattleObject *battle_object, AIAttackVars *attack_vars, u32 data_addr,
                                                 u32 ai_data_addr) {
    ExitAttackResult outcome = {data_addr, .ai_data = ai_data_addr};
    u8 attack_element = attack_vars->StepInitialized;

    if (attack_element == 0) {
        /* Startup phase */
        if (!tick_step_timer_sub_810313C(attack_vars)) {
            return outcome;
        }

        battle_object->CurAnim = 0;
        clear_object_flags(STARTUP_CLEARED_OBJECT_FLAG_sub_810313C, battle_object);
        SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battle_object);
        outcome = (ExitAttackResult){(uintptr_t)moving.collisionData, .ai_data = ai_data_addr};

        attack_vars->StepTimer = attack_vars->AttackDuration;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED; /* StepInitialized value of the second, moving phase */
    } else {
        /* Active phase */
        if (tick_step_timer_sub_810313C(attack_vars)) {
            outcome = exit_attack_state_object_exitAttackState(battle_object);
            /* the incoming AI data address survives when the flags stay */
            outcome.ai_data |= ai_data_addr & outcome.keep_mask;
        }
    }
    return outcome;
}

/* aiAttack_waitThenSetMovingThenExit_810313C(battle object, attack vars) -> data values left by the callees */
Next aiAttack_waitThenSetMovingThenExit_810313C(void) {
    ExitAttackResult result = update_attack_state_sub_810313C(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementStep_8103176 ── */
/* the handlers of off_8103188 (typed functions, called directly) */
void ai_try_panel_move(BattleObject *object, AIAttackVars *attack_vars);
CollisionPanelsResult attack_step_advance_panel(BattleObject *object, AIAttackVars *attackVars);
void end_attack_step(BattleObject *object, AIAttackVars *attack_vars);
void sweep_attack_update(BattleObject *battleObj, BattleObject *battleObjAddr, AIAttackVars *attackVars);
void attack_windup(u32 x, u32 y, u32 z, BattleObject *object, AIAttackVars *vars);
ExitAttackResult wait_then_exit_attack_sub_81032D0(BattleObject *object, AIAttackVars *attack_vars);
/* aiAttack_dispatchHitElementStep_8103176: AI attack step dispatch. Looks up the handler for the attack's
 * attack step in a table of code addresses and calls it. The handler receives
 * the attack step, its own address and the attack vars. */

/* Selectors of off_8103188 (a byte offset; the ROM words, in order: 0x081031a1, 0x08103201, 0x0810322d, 0x0810324f, 0x08103287, 0x081032d1). */
enum {
    RUN_AI_ATTACK_CHOOSE_AND_RESERVE_PANEL_81031A0 = 0,
    RUN_AI_ATTACK_STEP_ADVANCE_PANEL = 4,
    RUN_AI_END_ATTACK_STEP = 8,
    RUN_BATTLE_SWEEP_ATTACK_UPDATE = 12,
    RUN_AI_ATTACK_WINDUP = 16,
    RUN_AI_ATTACK_WAIT_DURATION_THEN_EXIT_81032D0 = 20,
};

static void dispatch_attack_step_sub_8103176(AIAttackVars *attack_vars, BattleObject *object, u32 y, u32 z) {
    u32 hit_element = attack_vars->AttackStep;
    /* Handler address table, byte offset is the unscaled attack step */
    switch (hit_element) {
    case RUN_AI_ATTACK_CHOOSE_AND_RESERVE_PANEL_81031A0:
        ai_try_panel_move(object, attack_vars);
        break;
    case RUN_AI_ATTACK_STEP_ADVANCE_PANEL:
        attack_step_advance_panel(object, attack_vars);
        break;
    case RUN_AI_END_ATTACK_STEP:
        end_attack_step(object, attack_vars);
        break;
    case RUN_BATTLE_SWEEP_ATTACK_UPDATE:
        sweep_attack_update(object, object, attack_vars);
        break;
    case RUN_AI_ATTACK_WINDUP:
        /* attack_windup takes the handler's address, which the original leaves in its register */
        attack_windup(off_8103188[RUN_AI_ATTACK_WINDUP / sizeof(*off_8103188)], y, z, object, attack_vars);
        break;
    case RUN_AI_ATTACK_WAIT_DURATION_THEN_EXIT_81032D0:
        wait_then_exit_attack_sub_81032D0(object, attack_vars);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf70bb500) */
        break;
    }
}

/* aiAttack_dispatchHitElementStep_8103176(r7 = attack vars) -> no results, no flags. */
Next aiAttack_dispatchHitElementStep_8103176(void) {
    u32 saved_r5 = R5, saved_r4 = R4;
    dispatch_attack_step_sub_8103176(G(AIAttackVars, R7), G(BattleObject, R5), R2, R3);
    R5 = saved_r5; /* a handler may work on another object; the caller goes on with its own */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_chooseAndReservePanel_81031A0 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    /* Animation set when the attack starts its move to the reserved panel. */
    ATTACK_PANEL_STEP_ANIM = 4
};

/* Leave the attack state, marking the attack as not successful. */
static void leave_attack_state_sub_81031A0(BattleObject *object, AIAttackVars *attack_vars) {
    attack_vars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

/* If the object can move and the AI picks a panel, reserve it and start the attack
 * move. Otherwise leave the attack state. */
void ai_try_panel_move(BattleObject *object, AIAttackVars *attack_vars) {
    const Rec_byte_81031F0 *panel_flags;
    AiPanelPosition panel;

    if (!object_can_move(object)) {
        leave_attack_state_sub_81031A0(object, attack_vars);
        return;
    }

    /* Per-alliance table entry: two words passed to the panel chooser. */
    panel_flags = &byte_81031F0[object->Alliance];

    panel = choose_ai_target_panel((uintptr_t)attack_vars->TargetObjectPtr, attack_vars->PanelChooseCallback,
                                   panel_flags->unk_00, panel_flags->unk_04, object, attack_vars);

    /* A column of 0 means no panel was found. */
    if (panel.x == 0) {
        leave_attack_state_sub_81031A0(object, attack_vars);
        return;
    }

    /* Remember the chosen panel and reserve it. */
    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    /* Start the move animation and timers. */
    object->CurAnim = ATTACK_PANEL_STEP_ANIM;
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack_vars->AttackSucceeded = 1;
    /* The step is stored as a halfword starting at this byte. */
    *(u16 *)&attack_vars->AttackStep = AI_ATTACK_STEP_START;
}

/* aiAttack_chooseAndReservePanel_81031A0(r5 = object, r7 = AI attack vars) */
Next aiAttack_chooseAndReservePanel_81031A0(void) {
    ai_try_panel_move(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepAdvancePanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackStepAdvancePanel(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackStepAdvancePanel(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Advance an attack's panel step once its step timer runs out.
 * The timer counts down each frame; while time remains, nothing else happens.
 * On expiry, the object moves onto its queued panel, that panel is reserved,
 * coordinates and collision are updated, and the timer restarts for the next step. */
CollisionPanelsResult attack_step_advance_panel(BattleObject *object, AIAttackVars *attackVars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return panels;
    }

    /* Snap the object onto the panel it was heading for. */
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 futurePanelX = object->FuturePanelX;
    u8 futurePanelY = object->FuturePanelY;
    object->PanelX = futurePanelX;
    object->PanelY = futurePanelY;

    /* The panel and object helpers take the object's guest address. */
    BattleObject *objectAddr = object;
    call_object_removePanelReserve_ai_attackStepAdvancePanel(futurePanelX, futurePanelY, (uintptr_t)objectAddr);
    call_object_setCoordinatesFromPanels_ai_attackStepAdvancePanel(objectAddr);
    panels = update_collision_panels_object_updateCollisionPanels(objectAddr);

    /* Restart the timer for the next step and set the attack step. */
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attackVars->StepInitialized = 0;

    return panels;
}

/* The object and attack vars come in; the callees set the outputs. */
Next ai_attackStepAdvancePanel(void) {
    CollisionPanelsResult panels = attack_step_advance_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_endAttackStep ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Named constants for this part */
#define ATTACK_STEP_END_CLEAR_FLAG 0x40 /* ObjectFlags1 bit cleared when the attack step ends */

/* Count down the current attack step. */
void end_attack_step(BattleObject *object, AIAttackVars *attack_vars) {
    s32 time_left = attack_vars->StepTimer - 1;

    attack_vars->StepTimer = time_left;
    if (time_left > 0) {
        return;
    }

    object->CurAnim = 0;
    clear_object_flags(ATTACK_STEP_END_CLEAR_FLAG, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    /* The original stores 16 bits at AttackStep: the step id in the low byte,
     * and 0 in the next byte, which is StepInitialized. */
    attack_vars->AttackStep = AI_ATTACK_STEP_INTRO;
    attack_vars->StepInitialized = 0;
}

Next ai_endAttackStep(void) {
    end_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_sweepAttackUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void highlight_sweep_panel(BattleObject *obj, u32 sweepIndex, const u8 *sweepOrigins);
/* generated wrapper: battle_highlightSweepPanel calls its typed function highlight_sweep_panel directly (C values, no guest registers) */
static inline void call_battle_highlightSweepPanel(u32 r0, BattleObject *obj) {
    highlight_sweep_panel(obj, r0 - 1, G(u8, A_dword_8103A04));
}

/* Bit 2 of the charge count: the highlight sweeps on frames where this bit is clear. */
enum { SWEEP_CHARGE_BIT = 0x4 };

/* One frame of the sweep attack. The first frame arms it. Later frames count
 * charge cycles, sweep the highlight every 8th cycle, and count down the step timer. */
void sweep_attack_update(BattleObject *battleObj, BattleObject *battleObjAddr, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* Arm the attack: set the sweep element and start the animation. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;
        attackVars->StepTimer = attackVars->TimerOrCycles;
        attackVars->ChargeCycles = 0;
        return;
    }

    /* Count charge cycles. Bit 2 of the new count decides whether to sweep this frame. */
    if ((++attackVars->ChargeCycles & SWEEP_CHARGE_BIT) == 0) {
        call_battle_highlightSweepPanel(attackVars->AttackBoost2, battleObjAddr);
    }

    /* Count down the step timer. When it runs out, mark the attack step. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer <= 0) {
        /* The original stores 16 bits over AttackStep (low byte) and StepInitialized (high byte). */
        attackVars->AttackStep = AI_ATTACK_STEP_MOVE & 0xFF;
        attackVars->StepInitialized = AI_ATTACK_STEP_MOVE >> 8;
    }
}

Next battle_sweepAttackUpdate(void) {
    sweep_attack_update(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackWindup ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ChildSpawnRegs spawn_child_object_sub_80C47EC(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
BattleObject *spawn_sweep_hitbox(u32 sweepIndex, BattleObject *object, AIAttackVars *attackVars);
void spawn_alliance_panel_effect(u32 panel_number, BattleObject *battle_object);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);

enum {
    WINDUP_CHILD_SPAWN_PARAMS = 0x1C,
    SOUND_ATTACK_WINDUP = 0xC7,
    WINDUP_COUNTER_TIME_ai_attackWindup = 0x0C,
    WINDUP_SHAKE_MAGNITUDE = 2,
    WINDUP_SHAKE_FRAMES = 0x1E
};

/* The values the windup step hands back to its caller. */

/* One frame of the attack windup AI step.
 *   x, y, z: position values passed on to the windup child object
 *   object:  the battle object doing the attack
 *   vars:    the AI attack variables
 * First frame (StepInitialized == 0): switch to the windup element, start the windup
 * animation and effects, and arm the step timer.
 * Later frames: count the step timer down; when it runs out, set the attack step. */
void attack_windup(u32 x, u32 y, u32 z, BattleObject *object, AIAttackVars *vars) {
    ChildSpawnRegs child;
    s32 timer;

    if (vars->StepInitialized != 0) {
        /* Windup already running: count the step timer down */
        timer = vars->StepTimer - 1;
        vars->StepTimer = timer;
        if (timer <= 0) {
            vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
        }

        return;
    }

    /* First frame: enter the windup element and start the windup animation */
    vars->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_ATTACK_START;

    /* Spawn the windup effect child, then play the windup sound */
    child = spawn_child_object_sub_80C47EC(x, y, z, WINDUP_CHILD_SPAWN_PARAMS, object);
    play_sound_effect(SOUND_ATTACK_WINDUP, child.child_flags_or_slot_mask);

    set_counter_time(WINDUP_COUNTER_TIME_ai_attackWindup, object, 0);

    /* Sweep hitbox and alliance panel effect, both driven by AttackBoost2 */
    spawn_sweep_hitbox(vars->AttackBoost2, object, vars);
    spawn_alliance_panel_effect(vars->AttackBoost2, object);

    /* Screen shake, then arm the step timer */
    camera_initShakeEffect(WINDUP_SHAKE_MAGNITUDE, WINDUP_SHAKE_FRAMES);
    vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
}

Next ai_attackWindup(void) {
    u32 saved_r4 = R4; /* the original pops r4 back on return */
    u32 object = R5;
    attack_windup(R1, R2, R3, G(BattleObject, object), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitDurationThenExit_81032D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Attack wait state: hold for the attack duration in frames, then reset to animation 0 and leave the attack
 * state. */
ExitAttackResult wait_then_exit_attack_sub_81032D0(BattleObject *object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        /* first frame: start the countdown */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    s32 frames_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = frames_left;
    if (frames_left > 0) {
        return ATTACK_GOES_ON;
    }

    object->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(object);
}

Next aiAttack_waitDurationThenExit_81032D0(void) {
    ExitAttackResult result = wait_then_exit_attack_sub_81032D0(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackHandler ── */
/* the handlers of off_8103308 (typed functions, called directly) */
void pick_move_panel(BattleObject *obj, u32 exitParam, AIAttackVars *attackVars);
void battlesweep_step(AIAttackVars *attackVars, BattleObject *object);
void finish_step_when_timer_expires_sub_81033AC(BattleObject *object, AIAttackVars *attackVars);
void tick_attack_step4(BattleObject *battleObj, AIAttackVars *attackVars);
void step_multishot_attack(u32 shot_param, BattleObject *battle_obj, AIAttackVars *attack_vars, const u32 *sound_param,
                           u32 *actor_type_or_mask, u32 *collision_address);
ExitAttackResult ai_tickAttackTimer(BattleObject *battleObject, AIAttackVars *attackVars);
/* Handler table at A_off_8103308: one Thumb code address per attack step.
 * The table is indexed by byte offset, as the original's [r1, r0] load is. */

/* Selectors of off_8103308 (a byte offset; the ROM words, in order: 0x08103321, 0x08103381, 0x081033ad, 0x081033cf, 0x081033f7, 0x08103453). */
enum {
    RUN_AI_PICK_MOVE_PANEL = 0,
    RUN_AI_BATTLESWEEP_STEP = 4,
    RUN_AI_ATTACK_STEP_TIMER_EXPIRE_RESUME_MOVE_81033AC = 8,
    RUN_AI_ATTACK_TICK_ELEMENT4 = 12,
    RUN_AI_STEP_MULTI_SHOT_ATTACK = 16,
    RUN_AI_RUN_ATTACK_BY_TIMER = 20,
};

/* Looks up the handler for this attack's attack step and runs it.
 * The handler's results stay where it leaves them. */
static void dispatch_attack_handler(AIAttackVars *attack_vars, BattleObject *obj, u32 exitParam,
                                    AIAttackVars *attackVars, u32 shot_param) {
    u32 hit_element = attack_vars->AttackStep;
    /* It needs a typed declaration of the table. The attack step is used directly as a byte offset. */
    switch (hit_element) {
    case RUN_AI_PICK_MOVE_PANEL:
        pick_move_panel(obj, exitParam, attackVars);
        break;
    case RUN_AI_BATTLESWEEP_STEP:
        battlesweep_step(attackVars, obj);
        break;
    case RUN_AI_ATTACK_STEP_TIMER_EXPIRE_RESUME_MOVE_81033AC:
        finish_step_when_timer_expires_sub_81033AC(obj, attackVars);
        break;
    case RUN_AI_ATTACK_TICK_ELEMENT4:
        tick_attack_step4(obj, attackVars);
        break;
    case RUN_AI_STEP_MULTI_SHOT_ATTACK: {
        u32 left_r2 = 0;
        u32 left_r1 = 0;
        u32 left_r3 = shot_param;
        step_multishot_attack(shot_param, obj, attackVars, &left_r2, &left_r1, &left_r3);
        break;
    }
    case RUN_AI_RUN_ATTACK_BY_TIMER:
        ai_tickAttackTimer(obj, attackVars);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf70bb500) */
        break;
    }
}

/* ai_dispatchAttackHandler: 081032F4-08103320 THUMB
 *   inputs:  r3 r5 r6 r7 r10 lr
 *   outputs: r1 r3 r5 r8 r9 r10 r11 r12 (left by the handler)
 *   clobbers: nz c v r0 r2 r4 r6 lr
 *   preserved: r7 */
Next ai_dispatchAttackHandler(void) {
    u32 saved_r7 = R7; /* the original pushes r7 and pops it back */
    dispatch_attack_handler(G(AIAttackVars, saved_r7), G(BattleObject, R5), R6, G(AIAttackVars, R7), R3);
    R7 = saved_r7; /* restore r7 on the return path */
    RETURN_TO_CALLER();
}

/* ── ai_pickMovePanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_pickMovePanel: 08103320-08103380 THUMB, bn6f asm31.s:171828
 * Pick a panel for a move. If no move is possible or the panel callback
 * returns no panel, end the attack state instead. */

/* Leave the attack state: mark the attack as not successful, then exit. */
static void leave_attack_state_ai_pickMovePanel(BattleObject *obj, AIAttackVars *attackVars) {
    attackVars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

/* exitParam is part of the interface the callers use; leaving the attack state does not need it. */
void pick_move_panel(BattleObject *obj, u32 exitParam, AIAttackVars *attackVars) {
    if (!object_can_move(obj)) {
        leave_attack_state_ai_pickMovePanel(obj, attackVars);
        return;
    }

    /* Two-word table entry selected by alliance: the panel flags passed to the chooser. */
    u32 alliance = obj->Alliance;
    const Rec_byte_8103370 *entry = &byte_8103370[alliance];
    u32 requiredFlags = entry->unk_00;
    u32 excludedFlags = entry->unk_04;

    BattleObject *target = attackVars->TargetObjectPtr;
    u32 chooser = attackVars->PanelChooseCallback;

    AiPanelPosition panel =
        choose_ai_target_panel((uintptr_t)target, chooser, requiredFlags, excludedFlags, obj, attackVars);
    if (panel.x == 0) {
        leave_attack_state_ai_pickMovePanel(obj, attackVars);
        return;
    }

    /* Reserve the chosen panel and set up the move. */
    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    obj->CurAnim = CUR_ANIM_DESPAWN;
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->AttackSucceeded = 1;
    /* Restart the attack's step sequence (halfword at the start of the attack vars). */
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* ai_pickMovePanel(r5 = object, r6 = exit parameter, r7 = attack vars) */
Next ai_pickMovePanel(void) {
    pick_move_panel(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_battlesweepStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_battlesweepStep(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_battlesweepStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* One step of the battle-sweep attack. Counts down the step timer; when it runs out, moves the object
 * to its future panel, updates the collision panels, and arms the next step (brief pause timer, hit
 * element). */
void battlesweep_step(AIAttackVars *attackVars, BattleObject *object) {
    s32 remainingTicks = attackVars->StepTimer - 1;
    attackVars->StepTimer = remainingTicks;

    if (remainingTicks > 0) {
        return;
    }

    object->CurAnim = CUR_ANIM_ANIM_WAIT;

    u8 futureX = object->FuturePanelX;
    u8 futureY = object->FuturePanelY;
    object->PanelX = futureX;
    object->PanelY = futureY;

    call_object_removePanelReserve_ai_battlesweepStep(futureX, futureY, (uintptr_t)object);
    call_object_setCoordinatesFromPanels_ai_battlesweepStep(object);
    update_collision_panels_object_updateCollisionPanels(object);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attackVars->StepInitialized = 0; /* the high byte of the 16-bit store to AttackStep */
}

Next ai_battlesweepStep(void) {
    battlesweep_step(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTimerExpireResumeMove_81033AC ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Attack step timer end: the step ends and the object resumes its move.
 * Step-end flag bit cleared on the object when its attack step ends. */
enum {
    AI_STEP_END_CLEAR_OBJECT_FLAG = 0x40,
    /* Attack step written when the step ends. The shared AI_ATTACK_STEP_INTRO
     * does not apply: this phase resumes a move, it does not introduce an attack. */
    AI_ATTACK_STEP_RESUME_MOVE = 0xC,
};

/* Count down the attack step timer. When it runs out, switch the object to animation 0, update its
 * object flags, and set the attack step to resume the move. */
void finish_step_when_timer_expires_sub_81033AC(BattleObject *object, AIAttackVars *attackVars) {
    s32 timerLeft = attackVars->StepTimer - 1;

    attackVars->StepTimer = timerLeft;
    if (timerLeft > 0) {
        return;
    }

    object->CurAnim = 0;
    clear_object_flags(AI_STEP_END_CLEAR_OBJECT_FLAG, object);
    object_set_flag1(1 << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    attackVars->AttackStep = AI_ATTACK_STEP_RESUME_MOVE;
    attackVars->StepInitialized = 0;
}

Next ai_attackStepTimerExpireResumeMove_81033AC(void) {
    finish_step_when_timer_expires_sub_81033AC(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackTickElement4 ── */
/* ai_attackTickElement4: AI attack element-4 step.
 * The first tick (StepInitialized == 0) arms the attack: default element, charge-hold
 * animation, and the step timer is loaded from the attack's cycle count. Later ticks
 * count the step timer down; when it runs out, the substep resets and the attack
 * moves on to its move step.
 */
void tick_attack_step4(BattleObject *battleObj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_CHARGE_HOLD;
        attackVars->StepTimer = attackVars->TimerOrCycles;
        return;
    }

    /* Count down; keep going while the timer is still above zero (signed compare). */
    s32 remainingTicks = attackVars->StepTimer - 1;
    attackVars->StepTimer = remainingTicks;
    if (remainingTicks > 0) {
        return;
    }

    attackVars->SubStepIndex = 0;
    /* The original stored this as one 16-bit write at AttackStep (0x00), which also
     * zeroes the byte at 0x01, StepInitialized. Both bytes are written here in the same order. */
    attackVars->AttackStep = AI_ATTACK_STEP_MOVE;
    attackVars->StepInitialized = 0;
}

/* ai_attackTickElement4(r5 = battle object, r7 = attack vars); no outputs */
Next ai_attackTickElement4(void) {
    tick_attack_step4(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_stepMultiShotAttack ── */
void spawn_attack_shot(u32 variant, u32 spawner_arg, BattleObject *attacker_addr, BattleObject *attacker,
                       AIAttackVars *attack_vars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    SHOT_SOUND = 0xAE,        /* first sound effect played with each shot */
    SHOT_SECOND_SOUND = 0xFF, /* second sound effect played with each shot */
    SHOT_COUNTER_TIME = 0x12  /* counter time set on the first shot */
};

/* ai_stepMultiShotAttack (0x081033F6): one step of the multi-shot attack.
 * StepInitialized 0 = not started yet: fire the first shot and cue the attack animation.
 * StepInitialized 4 = firing: count the step timer down, then move on to the next shot.
 *
 * sound_param, actor_type_or_mask and collision_address are live words shared with the caller:
 * the shot spawn can change them, so they are read only after it. The last two are results,
 * replaced only when the counter time is set. */
void step_multishot_attack(u32 shot_param, BattleObject *battle_obj, AIAttackVars *attack_vars, const u32 *sound_param,
                           u32 *actor_type_or_mask, u32 *collision_address) {
    if (attack_vars->StepInitialized != 0) {
        /* Firing phase: tick the step timer. */
        s32 timer = attack_vars->StepTimer - 1;
        attack_vars->StepTimer = timer;
        if (timer > 0) {
            return; /* step not finished */
        }

        /* Timer ran out: spend one boost and advance, or end with a hit. */
        s32 boost = attack_vars->AttackBoost2 - 1;
        attack_vars->AttackBoost2 = boost;
        if (boost > 0) {
            attack_vars->SubStepIndex++;
            attack_vars->StepInitialized = 0;
        } else {
            attack_vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
        }
        return;
    }

    /* Start of the attack: fire a shot and set the attack animation. */
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    battle_obj->CurAnim = CUR_ANIM_READY;
    battle_obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    spawn_attack_shot(attack_vars->SubStepIndex, shot_param, battle_obj, battle_obj, attack_vars);

    play_sound_effect(SHOT_SOUND, *sound_param);
    play_sound_effect(SHOT_SECOND_SOUND, *sound_param);

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;

    /* Only the first sub-step sets the object's counter time. */
    if (attack_vars->SubStepIndex == 0) {
        CounterResult counter = set_counter_time(SHOT_COUNTER_TIME, battle_obj, *collision_address);
        *actor_type_or_mask = counter.actor_type_or_mask;
        *collision_address = counter.collision_address;
    }
}

/* ai_stepMultiShotAttack: r3 = shot param, r5 = battle object, r7 = AI attack vars.
 * r1 and r3 are results; r4, r6 and r7 are kept across the shot spawn. */
Next ai_stepMultiShotAttack(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    step_multishot_attack(R3, G(BattleObject, R5), G(AIAttackVars, R7), &R2, &R1, &R3);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_runAttackByTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_runAttackByTimer: AI attack step timer. The first call arms the attack: it marks the element as active
 * and loads the step timer from the attack duration. Later calls count the timer down. When it runs out, the
 * battle object's animation is cleared and the attack state is exited. */
ExitAttackResult ai_tickAttackTimer(BattleObject *battleObject, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* First call: arm the attack and start its timer from the duration. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    /* Count the timer down. The original compares the 32-bit result of the
     * decrement as signed, so the test is done on a signed value here too. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return ATTACK_GOES_ON;
    }

    /* Timer expired: clear the animation and leave the attack state. */
    battleObject->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(battleObject);
}

Next ai_runAttackByTimer(void) {
    ExitAttackResult result = ai_tickAttackTimer(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackStepByHitElement_8103476 ── */
/* the handlers of off_8103488 (typed functions, called directly) */
LeapResult leap_to_target_panel(BattleObject *object, AIAttackVars *attack_vars);
void ai_step_move_tick_body(BattleObject *object, BattleObject *object_addr, AIAttackVars *ai_vars,
                            CollisionPanelsResult *panels);
void tick_attack_step_timer_ai_attackStepTimerTick(BattleObject *obj, AIAttackVars *attack_vars);
void ai_attack_step_countdown_and_fire(u32 attackArg, BattleObject *attacker, AIAttackVars *attack);
ExitAttackResult attack_step_wait_revert_idle(BattleObject *object, AIAttackVars *attack_vars);
/* Selectors of off_8103488 (a byte offset; the ROM words, in order: 0x0810349d, 0x081034fd, 0x08103529, 0x0810354b, 0x0810357b). */
enum {
    RUN_AI_ATTACK_LEAP_TO_TARGET_PANEL = 0,
    RUN_AI_STEP_MOVE_TICK = 4,
    RUN_AI_ATTACK_STEP_TIMER_TICK = 8,
    RUN_AI_ATTACK_TIMED_PANEL_ATTACK_STEP_810354A = 12,
    RUN_AI_ATTACK_STEP_WAIT_REVERT_IDLE = 16,
};

/* Looks up the step routine for the attack's attack step and runs it.
 * The table is indexed by the raw attack step byte used as a byte offset. */
static void dispatch_attack_step_by_attack_step_ai_dispatchAttackStepByHitElement_8103476(AIAttackVars *attackVars,
                                                                                          BattleObject *object,
                                                                                          AIAttackVars *attack_vars,
                                                                                          u32 attackArg) {
    u32 hitElement = attackVars->AttackStep;
    switch (hitElement) {
    case RUN_AI_ATTACK_LEAP_TO_TARGET_PANEL:
        leap_to_target_panel(object, attack_vars);
        break;
    case RUN_AI_STEP_MOVE_TICK: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        ai_step_move_tick_body(object, object, attack_vars, &panels);
        break;
    }
    case RUN_AI_ATTACK_STEP_TIMER_TICK:
        tick_attack_step_timer_ai_attackStepTimerTick(object, attack_vars);
        break;
    case RUN_AI_ATTACK_TIMED_PANEL_ATTACK_STEP_810354A:
        ai_attack_step_countdown_and_fire(attackArg, object, attack_vars);
        break;
    case RUN_AI_ATTACK_STEP_WAIT_REVERT_IDLE:
        attack_step_wait_revert_idle(object, attack_vars);
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf70bb500) */
        break;
    }
}

/* ai_dispatchAttackStepByHitElement_8103476: r7 = attack vars.
 * The routine may change r7, but the original pops it back from the stack,
 * so r7 is restored from the value saved at entry. */
Next ai_dispatchAttackStepByHitElement_8103476(void) {
    u32 attackVars = R7;
    dispatch_attack_step_by_attack_step_ai_dispatchAttackStepByHitElement_8103476(
        G(AIAttackVars, attackVars), G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── ai_attackLeapToTargetPanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackLeapToTargetPanel: 0810349C-081034FC THUMB, bn6f asm31.s:172057 */

/* Cannot leap: mark the attack as failed and leave the attack state. */
static LeapResult give_up_leap(BattleObject *object, AIAttackVars *attack_vars) {
    ExitAttackResult exited;

    attack_vars->AttackSucceeded = 0;
    exited = exit_attack_state_object_exitAttackState(object);
    return (LeapResult){exited.ai_or_collision_data, exited.ai_data};
}

/* Leap toward the panel chosen by the callback. Gives up if the object cannot move or no panel
 * is chosen (panel X == 0). */
LeapResult leap_to_target_panel(BattleObject *object, AIAttackVars *attack_vars) {
    Rec_byte_81034EC *table_entry;
    AiPanelPosition panel;
    SetFlagResult flagged;

    if (!object_can_move(object)) {
        return give_up_leap(object, attack_vars);
    }

    /* Per-alliance table of two words (required and excluded panel flags), 8 bytes per alliance */
    table_entry = &byte_81034EC[object->Alliance];
    panel = choose_ai_target_panel((uintptr_t)attack_vars->TargetObjectPtr, attack_vars->PanelChooseCallback,
                                   table_entry->unk_00, table_entry->unk_04, object, attack_vars);
    if (panel.x == 0) {
        return give_up_leap(object, attack_vars);
    }

    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;

    /* Reserve the panel, lock sliding, and start the leap animation */
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    flagged = object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    object->CurAnim = CUR_ANIM_DESPAWN;
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack_vars->AttackSucceeded = 1;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    /* callers do not use the second value after a successful leap */
    return (LeapResult){(uintptr_t)flagged.collisionData, 0};
}

/* Thin adapter: r5 = object, r6 = exit argument, r7 = attack vars. */
Next ai_attackLeapToTargetPanel(void) {
    LeapResult result = leap_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_stepMoveTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_stepMoveTick(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_stepMoveTick(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* ai_stepMoveTick (081034FC-08103528, THUMB)
 *
 * Counts down the attack's step timer. While it is still running, nothing else
 * happens and the passed-in value is returned unchanged. When it runs out, the
 * object snaps to its future panel, releases the reserved panel, refreshes its
 * panel coordinates and collision panels, then restarts the timer and sets
 * AttackStep for the next step.
 *
 * Note: the machine C stores AttackStep with ST16, but the assembly is
 * strh, a halfword store. The typed field is a u8, so the byte after it
 * (StepInitialized) is written explicitly to zero, which is what the halfword
 * store does to it.
 */

/* Animation 3 is the move animation. CUR_ANIM_ANIM_WAIT has the same value but
 * means "wait for the animation to finish before the next step", which is not
 * what this step does, so the move animation gets its own name. */
enum { CUR_ANIM_STEP_MOVE = 0x3 };

void ai_step_move_tick_body(BattleObject *object, BattleObject *object_addr, AIAttackVars *ai_vars,
                            CollisionPanelsResult *panels) {
    /* Count the step timer down. The result is signed so that an expired
     * timer goes below zero and is treated as finished. */
    s32 remaining = ai_vars->StepTimer - 1;
    ai_vars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    /* Step finished: play the move animation and snap to the future panel. */
    object->CurAnim = CUR_ANIM_STEP_MOVE;
    u8 future_x = object->FuturePanelX;
    u8 future_y = object->FuturePanelY;
    object->PanelX = future_x;
    object->PanelY = future_y;

    call_object_removePanelReserve_ai_stepMoveTick(future_x, future_y, (uintptr_t)object_addr);
    call_object_setCoordinatesFromPanels_ai_stepMoveTick(object_addr);
    *panels = update_collision_panels_object_updateCollisionPanels(object_addr);

    /* Restart the timer and set the attack step for the next step. */
    ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    ai_vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    ai_vars->StepInitialized = 0;
}

Next ai_stepMoveTick(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    ai_step_move_tick_body(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTimerTick ── */
/* Bits of ObjectFlags1 cleared when the attack step ends. */
enum { ATTACK_STEP_END_CLEAR_FLAGS = 0x40 };

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Count down the current attack step. When the timer runs out, reset the object to animation 0, swap
 * its object flags to "currently moving" and set the attack step to the intro step. */
void tick_attack_step_timer_ai_attackStepTimerTick(BattleObject *obj, AIAttackVars *attack_vars) {
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    obj->CurAnim = 0;
    clear_object_flags(ATTACK_STEP_END_CLEAR_FLAGS, obj);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    /* The original stores one halfword: AttackStep is the low byte, StepInitialized the high byte. */
    attack_vars->AttackStep = AI_ATTACK_STEP_INTRO;
    attack_vars->StepInitialized = AI_ATTACK_STEP_INTRO >> 8;
}

Next ai_attackStepTimerTick(void) {
    tick_attack_step_timer_ai_attackStepTimerTick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_timedPanelAttackStep_810354A ── */
u32 attack_random_panels(u32 attack_arg, BattleObject *self, AIAttackVars *attack_vars);

enum {
    PANEL_ATTACK_START_ANIM = 0xC,
    PANEL_ATTACK_FIRE_FRAME = 0x14 /* countdown value on which the panels are attacked */
};

/* Timed panel attack step: start the animation, count down, attack random panels partway through and
 * move on when the countdown ends. */
void ai_attack_step_countdown_and_fire(u32 attackArg, BattleObject *attacker, AIAttackVars *attack) {
    /* Start the attack animation and countdown on the first frame. */
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        attacker->CurAnim = PANEL_ATTACK_START_ANIM;
        attack->StepTimer = AI_ATTACK_STEP_TIMER_CHIP_ATTACK;
        return;
    }

    s32 framesRemaining = attack->StepTimer - 1;
    attack->StepTimer = framesRemaining;

    /* Shuffle the eligible panels and attack them. */
    if (framesRemaining == PANEL_ATTACK_FIRE_FRAME) {
        attack_random_panels(attackArg, attacker, attack);
        return;
    }

    if (framesRemaining > 0) {
        return;
    }

    /* One halfword store: sets the next step in AttackStep and clears StepInitialized. */
    *(u16 *)&attack->AttackStep = AI_ATTACK_STEP_MOVE;
}

Next aiAttack_timedPanelAttackStep_810354A(void) {
    ai_attack_step_countdown_and_fire(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWaitRevertIdle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackStepWaitRevertIdle: 0810357A-0810359E Runs once per frame during an attack's wait step. The first
 * frame arms the wait timer from AttackDuration and enters the wait state. */
ExitAttackResult attack_step_wait_revert_idle(BattleObject *object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        /* First frame of the wait: enter the wait state and load the timer. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    /* Count the timer down; keep waiting while it is still above zero. */
    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    if (remaining > 0) {
        return ATTACK_GOES_ON;
    }

    /* Timer expired: switch to idle animation and leave the attack state. */
    object->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(object);
}

Next ai_attackStepWaitRevertIdle(void) {
    ExitAttackResult result = attack_step_wait_revert_idle(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStep_810359E ── */

/* the handlers of off_81035B0 (typed functions, called directly) */
void ai_attack_move_to_chosen_panel(BattleObject *obj, AIAttackVars *vars);
CollisionPanelsResult step_attack_arrive(BattleObject *attacker, AIAttackVars *attack_vars);
void attack_timer_end(BattleObject *object, AIAttackVars *attack_vars);
void update_timed_attack_step_sub_8103682(BattleObject *battle_object, AIAttackVars *attack_vars);
void spawn_attack_on_facing_tile(BattleObject *object, AIAttackVars *attack, u32 attack_z);
void attack_step_sub_81036F0(BattleObject *object, AIAttackVars *vars);
void tick_delayed_attack_step(AIAttackVars *vars);
void ai_attack_step_elem4(BattleObject *battle_obj, AIAttackVars *attack_vars);
u32 attack_step_move_and_charge(BattleObject *object, AIAttackVars *attack_vars, u32 passthrough,
                                CollisionPanelsResult *panels);
ExitAttackResult attack_step_boost2_seed_exit(BattleObject *battleObject, u32 heldValue, AIAttackVars *attackVars);

/* Selectors of off_81035B0 (a byte offset; the ROM words, in order: 0x081035d9, 0x08103635, 0x08103661, 0x08103683, 0x081036a7, 0x081036f1, 0x08103755, 0x08103775, 0x0810379f, 0x081037e5). */
enum {
    RUN_AI_ATTACK_MOVE_TO_CHOSEN_PANEL = 0,
    RUN_AI_STEP_ATTACK_ARRIVE = 4,
    RUN_AI_ATTACK_TIMER_END = 8,
    RUN_AI_ATTACK_STEP_HOLD_FOR_DURATION_8103682 = 12,
    RUN_AI_SPAWN_ATTACK_ON_FACING_TILE = 16,
    RUN_AI_ATTACK_STEP_SPAWN_TYPE4_OBJECT0X43_81036F0 = 20,
    RUN_AI_ATTACK_TICK_WAIT_TIMER_STEP_8103754 = 24,
    RUN_AI_ATTACK_STEP_ELEM4 = 28,
    RUN_AI_ATTACK_STEP_MOVE_AND_CHARGE = 32,
    RUN_AI_ATTACK_STEP_BOOST2_SEED_EXIT = 36,
};

/* Pick the step handler for the attack's current attack step and run it. */
static void dispatch_attack_step_sub_810359E(AIAttackVars *attack_vars, BattleObject *object, u32 attack_z) {
    u32 step_offset = attack_vars->AttackStep;

    switch (step_offset) {
    case RUN_AI_ATTACK_MOVE_TO_CHOSEN_PANEL:
        ai_attack_move_to_chosen_panel(object, attack_vars);
        break;
    case RUN_AI_STEP_ATTACK_ARRIVE:
        step_attack_arrive(object, attack_vars);
        break;
    case RUN_AI_ATTACK_TIMER_END:
        attack_timer_end(object, attack_vars);
        break;
    case RUN_AI_ATTACK_STEP_HOLD_FOR_DURATION_8103682:
        update_timed_attack_step_sub_8103682(object, attack_vars);
        break;
    case RUN_AI_SPAWN_ATTACK_ON_FACING_TILE:
        spawn_attack_on_facing_tile(object, attack_vars, attack_z);
        break;
    case RUN_AI_ATTACK_STEP_SPAWN_TYPE4_OBJECT0X43_81036F0:
        attack_step_sub_81036F0(object, attack_vars);
        break;
    case RUN_AI_ATTACK_TICK_WAIT_TIMER_STEP_8103754:
        tick_delayed_attack_step(attack_vars);
        break;
    case RUN_AI_ATTACK_STEP_ELEM4:
        ai_attack_step_elem4(object, attack_vars);
        break;
    case RUN_AI_ATTACK_STEP_MOVE_AND_CHARGE: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        attack_step_move_and_charge(object, attack_vars, off_81035B0[step_offset / sizeof(*off_81035B0)], &panels);
        break;
    }
    case RUN_AI_ATTACK_STEP_BOOST2_SEED_EXIT:
        attack_step_boost2_seed_exit(object, off_81035B0[step_offset / sizeof(*off_81035B0)], attack_vars);
        break;
    default: /* out of domain: byte offset 40 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf70bb500) */
        break;
    }
}

/* Called with the battle object and the AI attack vars; r3 is a height for the facing tile attack. */
Next aiAttack_dispatchStep_810359E(void) {
    u32 attack_vars_addr = R7, saved_r4 = R4, saved_r6 = R6;
    dispatch_attack_step_sub_810359E(G(AIAttackVars, attack_vars_addr), G(BattleObject, R5), R3);
    R7 = attack_vars_addr; /* the attack vars pointer is preserved across the step handler */
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackMoveToChosenPanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackMoveToChosenPanel: 081035D8-08103634 THUMB, bn6f asm31.s:172242
 * AI attack step: if the attacker can move, ask the AI's panel-choose callback
 * for a panel, reserve it, and start the move. Otherwise give up the attack. */

/* Stop the attack: clear the success flag and leave the attack state. */
static void give_up_attack(BattleObject *obj, AIAttackVars *vars) {
    vars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

void ai_attack_move_to_chosen_panel(BattleObject *obj, AIAttackVars *vars) {
    AiPanelPosition panel;
    BattleObject *target_obj;
    u32 callback;
    u32 required_flags;
    u32 excluded_flags;
    u32 current_x;
    u32 current_y;

    if (!object_can_move(obj)) {
        give_up_attack(obj, vars);
        return;
    }

    /* Ask the AI for a panel to move to. */
    required_flags = dword_810362C;
    excluded_flags = dword_8103630;
    target_obj = vars->TargetObjectPtr;
    callback = vars->PanelChooseCallback;
    panel = choose_ai_target_panel((uintptr_t)target_obj, callback, required_flags, excluded_flags, obj, vars);
    if (panel.x == 0) {
        give_up_attack(obj, vars);
        return;
    }

    /* Remember the chosen panel and reserve it. */
    vars->TargetPanelX = panel.x;
    vars->TargetPanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);

    /* Reserve the object's current panel as its destination. */
    current_x = obj->PanelX;
    current_y = obj->PanelY;
    obj->FuturePanelX = current_x;
    obj->FuturePanelY = current_y;
    reserve_panel(current_x, current_y, (ObjectHeader *)obj);

    /* Start the move animation and timers. */
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    obj->CurAnim = CUR_ANIM_DESPAWN;
    vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    vars->AttackSucceeded = 1;
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

Next ai_attackMoveToChosenPanel(void) {
    ai_attack_move_to_chosen_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_stepAttackArrive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_stepAttackArrive(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_stepAttackArrive(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* ai_stepAttackArrive (0x08103634): count down the attack step timer. While it is
 * still positive, do nothing. When it runs out, move the attacker onto the
 * target panel, update its collision state, and set up the next step. */
CollisionPanelsResult step_attack_arrive(BattleObject *attacker, AIAttackVars *attack_vars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* Signed test of the decremented value: a timer already at 0 also expires. */
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return panels;
    }

    /* Timer expired: the attacker lands on the target panel. */
    attacker->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 panel_x = attack_vars->TargetPanelX;
    u8 panel_y = attack_vars->TargetPanelY;
    attacker->PanelX = panel_x;
    attacker->PanelY = panel_y;

    call_object_removePanelReserve_ai_stepAttackArrive(panel_x, panel_y, (uintptr_t)attacker);
    call_object_setCoordinatesFromPanels_ai_stepAttackArrive(attacker);
    panels = update_collision_panels_object_updateCollisionPanels(attacker);

    /* Arm the next step. The attack step is set together with a cleared
     * attack element in the byte after it. */
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack_vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attack_vars->StepInitialized = 0;

    return panels;
}

/* ai_stepAttackArrive(r5 = attacker, r7 = attack vars); r1 and r3 stay as the
 * collision update leaves them, or unchanged while the timer is running. */
Next ai_stepAttackArrive(void) {
    u32 return_addr = LR;
    u32 held_r4 = R4;
    u32 held_r6 = R6;
    CollisionPanelsResult panels = step_attack_arrive(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & ~panels.done_mask) | panels.delta_y, R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = held_r4;
    R6 = held_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackTimerEnd ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    OBJECT_FLAG_ATTACK_STATE = 0x40, /* state flag cleared when the attack step timer expires */
    ATTACK_STEP_AFTER_ATTACK = 0xC   /* halfword stored at AttackStep when the timer expires */
};

/* Count down the attack's current step. When it runs out, reset the object to animation 0, swap its
 * object flags and reset the attack vars' attack step. */
void attack_timer_end(BattleObject *object, AIAttackVars *attack_vars) {
    /* signed result of the decrement: a timer already at 0 also counts as expired */
    s32 time_left = attack_vars->StepTimer - 1;

    attack_vars->StepTimer = time_left;
    if (time_left > 0) {
        return;
    }

    object->CurAnim = 0;
    clear_object_flags(OBJECT_FLAG_ATTACK_STATE, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    /* the original wrote one halfword covering both bytes */
    attack_vars->AttackStep = ATTACK_STEP_AFTER_ATTACK;
    attack_vars->StepInitialized = 0;
}

Next ai_attackTimerEnd(void) {
    attack_timer_end(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepHoldForDuration_8103682 ── */
enum {
    SUB_8103682_ANIM = 0xA,
    SUB_8103682_DONE = 0x10 /* written to AttackStep when the timer runs out */
};

/* Timed attack step. The first call starts the animation and loads the step
 * timer from the attack duration. Later calls count the timer down and signal
 * through AttackStep once it has expired. StepInitialized doubles as the
 * "already started" marker. */
void update_timed_attack_step_sub_8103682(BattleObject *battle_object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_object->CurAnim = SUB_8103682_ANIM;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return;
    }

    s32 time_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = time_left;
    if (time_left <= 0) {
        /* The original stores DONE as a 16-bit value at AttackStep, which also
         * clears the byte after it (StepInitialized), so the step can restart. */
        attack_vars->AttackStep = SUB_8103682_DONE;
        attack_vars->StepInitialized = 0;
    }
}

/* ai_attackStepHoldForDuration_8103682(battle object, AI attack vars) */
Next ai_attackStepHoldForDuration_8103682(void) {
    update_timed_attack_step_sub_8103682(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_spawnAttackOnFacingTile ── */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
PanelAttackSpawnResult spawn_panel_attack_object_battle_spawnPanelAttackObject(u32 panelX, u32 panelY, u32 element,
                                                                               u32 spawnArg3, u32 spawnArg4,
                                                                               BattleObject *parent, u32 damage,
                                                                               u32 *objectSlot);
Type1ChildOutcome spawn_child(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);

enum { FACING_TILE_CHILD_PARAMS = 0x1D, FACING_TILE_WINDUP_SOUND = 0xCF };

/* Attack step: wind up for a few frames, then spawn the attack object on the panel in front. ATTACK_Z is its height. */
void spawn_attack_on_facing_tile(BattleObject *object, AIAttackVars *attack, u32 attack_z) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_WINDUP;
        /* the child takes its parent's position */
        Type1ChildOutcome child = spawn_child(0, 0, 0, FACING_TILE_CHILD_PARAMS, object);
        play_sound_effect(FACING_TILE_WINDUP_SOUND, child.values.child_flags_or_slot_mask);
        attack->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left > 0) {
        return;
    }
    u32 column = get_alliance_direction_object_getEnemyDirection(object).direction + object->PanelX;
    spawn_panel_attack_object_battle_spawnPanelAttackObject(column, object->PanelY, attack->HitElementFlags, attack_z,
                                                            attack->AttackVariant, object, 0, attack->ScratchWords);
    attack->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
}

/* ai_spawnAttackOnFacingTile(r5 = battle object, r7 = attack vars, r3) */
Next ai_spawnAttackOnFacingTile(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_attack_on_facing_tile(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepSpawnType4Object0x43_81036F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_81036F0(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

PanelPick_sub_8103B20 pick_panel_target_sub_8103B20(BattleObject *cursor, BattleObject *object);
typedef struct {
    u32 value;
    u32 value2;
    BattleObject *value3;
} call_sub_8103B20_result;
/* generated wrapper: battle_findColumn1PanelNearRow_8103B20 calls its typed function pick_panel_target_sub_8103B20 directly (C values, no guest registers) */
static inline call_sub_8103B20_result call_sub_8103B20(BattleObject *cursor, BattleObject *object) {
    PanelPick_sub_8103B20 result = pick_panel_target_sub_8103B20(cursor, object);
    return (call_sub_8103B20_result){result.r0, result.r1, result.r5};
}

SpawnOnPanelResult_80E56D0 spawn_object_on_panel_sub_80E56D0(u32 panelX, u32 panelY, u32 element, u32 extraVars,
                                                             u32 spawnParams, BattleObject *relatedObject,
                                                             u32 damageWord, u32 chipIdWord);

QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);
typedef struct {
    u32 value;
    u32 value2;
} call_battle_queueEffectRequest_result_sub_81036F0;
/* generated wrapper: battle_queueEffectRequest calls its typed function queue_effect_with_head directly (C values, no guest registers) */
static inline call_battle_queueEffectRequest_result_sub_81036F0 call_battle_queueEffectRequest_sub_81036F0(
    u32 effect_id, u32 kind, u32 payload, u32 unused_r4, u32 aux) {
    QueueResult result = queue_effect_with_head(effect_id, kind, payload, aux);
    return (call_battle_queueEffectRequest_result_sub_81036F0){result.queued, result.displaced_object};
}

enum {
    RECORD_PHASE_WAIT = 0,     /* nothing to do yet */
    RECORD_PHASE_HIT = 1,      /* go straight to the hit step */
    SPAWN_CHIP_ID_WORD = 0x181 /* chip id word given to the spawned object */
};

/* The attack's scratch word points at a slot that holds the record of this attack. */
static BattleObject *attack_record(AIAttackVars *vars) {
    BattleObject **slot = vars->ScratchObjects;
    return *slot;
}

/* AI attack step: spawns type 4 object 0x43 on the attacker's panel and queues an effect
 * request for it. */
void attack_step_sub_81036F0(BattleObject *object, AIAttackVars *vars) {
    BattleObject *record = attack_record(vars);

    /* No record: go to the hit step. */
    if (record == NULL) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
        return;
    }

    u32 phase = record->PhaseInitialized;
    if (phase == RECORD_PHASE_WAIT) {
        return;
    }
    if (phase == RECORD_PHASE_HIT) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
        return;
    }

    /* Raise object flag bit 12 and pick the target panel. */
    call_object_setFlag1_sub_81036F0(1u << 12, object);

    call_sub_8103B20_result step = call_sub_8103B20(attack_record(vars)->RelatedObject2Ptr, object);
    vars->SubStepIndex = step.value;
    vars->AttackStepIndex = step.value2;
    object = step.value3;

    /* Packed step index: (attack step << 8) | sub step. */
    u32 step_index = (step.value2 << 8) | step.value;
    u32 attack_param = (uintptr_t)attack_record(vars)->RelatedObject2Ptr;
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = vars->HitElementFlags;
    u32 damage = vars->DamageAndExtraDamage;

    SpawnOnPanelResult_80E56D0 spawn = spawn_object_on_panel_sub_80E56D0(
        panel_x, panel_y, element, attack_param, step_index, object, damage, SPAWN_CHIP_ID_WORD);
    object = spawn.relatedObject;

    /* Queue the effect for this object's alliance. */
    u32 alliance = object->Alliance;
    call_battle_queueEffectRequest_sub_81036F0(alliance, 1, spawn.object, step_index, (uintptr_t)object);

    vars->StepAndInitFlag = AI_ATTACK_STEP_PANEL_MOVE;
}

/* aiAttack_stepSpawnType4Object0x43_81036F0(r5 = object, r7 = attack vars); r4 r5 r6 r7 unchanged */
Next aiAttack_stepSpawnType4Object0x43_81036F0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    attack_step_sub_81036F0(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickWaitTimerStep_8103754 ── */
/* StepInitialized value that marks the wait step as started. */

/* Element value written to AttackStep when the delayed hit fires.
 * No element name is in the symbols database yet. */
#define ELEMENT_DELAYED_HIT 0x1C

/* Attack step: wait for TimerOrCycles frames, then write ELEMENT_DELAYED_HIT to the attack's attack step field.
 * StepInitialized doubles as the "timer started" marker for this step. */
void tick_delayed_attack_step(AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        /* First frame: mark the step as started and load the countdown. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = vars->TimerOrCycles;
        return;
    }

    s32 frames_left = vars->StepTimer - 1;
    vars->StepTimer = frames_left;
    if (frames_left <= 0) {
        /* The original stores a halfword here, so the byte after AttackStep
         * (StepInitialized) is cleared as well. */
        vars->AttackStep = ELEMENT_DELAYED_HIT;
        vars->StepInitialized = 0;
    }
}

/* aiAttack_tickWaitTimerStep_8103754(r7 = AI attack vars) */
Next aiAttack_tickWaitTimerStep_8103754(void) {
    tick_delayed_attack_step(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepElem4 ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Values this step writes that have no name in bn6f_constants.h yet. The animation ID
 * is not CUR_ANIM_DESPAWN, which means something else. */
enum {
    CUR_ANIM_ELEMENT_ATTACK_POSE = 4, /* anim ID 4: element attack pose */
    ATTACK_STEP_ATTACK_ELEM4 = 0x20,  /* attack step written when the element-4 timer runs out */
};

/* ai_attackStepElem4 (0x08103774): the first call sets up the attack step and starts the step timer.
 * Later calls count the timer down, and when it runs out the attack step is set to
 * ATTACK_STEP_ATTACK_ELEM4. */
void ai_attack_step_elem4(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        /* First step: mark the element as started, stop sliding,
         * switch the object's animation, and arm the brief pause timer. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battle_obj);
        battle_obj->CurAnim = CUR_ANIM_ELEMENT_ATTACK_POSE;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
        return;
    }

    /* Later steps: count the timer down. When it reaches zero
     * (or would go negative), set the attack step.
     * The original stores the attack step as 16 bits, which also
     * clears the byte after it (StepInitialized), so both bytes are written. */
    u16 step_timer = attack_vars->StepTimer;
    attack_vars->StepTimer = step_timer - 1;
    if (step_timer <= 1) {
        attack_vars->AttackStep = ATTACK_STEP_ATTACK_ELEM4;
        attack_vars->StepInitialized = 0;
    }
}

Next ai_attackStepElem4(void) {
    ai_attack_step_elem4(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepMoveAndCharge ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* ai_attackStepMoveAndCharge: 0810379E-081037E4 (bn6f).
 * First step (StepInitialized == 0): arm the attack, move the object onto its
 * future panel, set the moving flags, and start the step timer.
 * Later steps: count the timer down, and when it runs out set AttackStep. */

enum { ANIM_ATTACK_STEP = 3, STEP_TIMER_START = 3, FLAGS_CLEARED_FOR_STEP = 0x40, ATTACK_STEP_EXPIRED = 0x24 };

/* On the first step returns the address of the object's collision data, as
 * given by object_setFlag1; later steps return passthrough unchanged. */
u32 attack_step_move_and_charge(BattleObject *object, AIAttackVars *attack_vars, u32 passthrough,
                                CollisionPanelsResult *panels) {
    if (attack_vars->StepInitialized != 0) {
        /* Later steps: count the timer down; expire the attack step when it reaches zero. */
        s32 timer = attack_vars->StepTimer - 1;
        attack_vars->StepTimer = timer;
        if (timer <= 0) {
            /* Halfword write starting at AttackStep. */
            attack_vars->StepAndInitFlag = ATTACK_STEP_EXPIRED;
        }
        return passthrough;
    }

    /* First step: start charging the attack and move onto the future panel. */
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = ANIM_ATTACK_STEP;

    u8 future_x = object->FuturePanelX;
    u8 future_y = object->FuturePanelY;
    object->PanelX = future_x;
    object->PanelY = future_y;

    remove_panel_reserve(future_x, future_y, (uintptr_t)object);
    set_coordinates_from_panels(object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);
    clear_object_flags(FLAGS_CLEARED_FOR_STEP, object);
    SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    attack_vars->StepTimer = STEP_TIMER_START;
    return (uintptr_t)moving.collisionData;
}

/* Adapter: r1 comes from the typed function. Any value left in r3 comes from
 * the callees, and the later-step path keeps the entry value. r4, r6 and the
 * return address are held across the calls. */
Next ai_attackStepMoveAndCharge(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = attack_step_move_and_charge(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepBoost2SeedExit ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define KEEP_ALL_BITS 0xFFFFFFFFu

/* ai_attackStepBoost2SeedExit: 081037E4-08103808
 * Step handler for the boost-2 seed attack. If the step-initialized flag is clear, mark it
 * as active, stop the object's animation and load the boost-2 value into the step
 * timer. Otherwise count the timer down and, once it is no longer positive, exit the
 * attack state. Returns the exit result; while the step is still running it keeps the
 * caller's values. */
ExitAttackResult attack_step_boost2_seed_exit(BattleObject *battleObject, u32 heldValue, AIAttackVars *attackVars) {
    /* "Nothing exited" result: the held value passes through and the keep mask keeps all bits */
    ExitAttackResult unchanged = {heldValue, 0, KEEP_ALL_BITS, 0, 0};
    s32 remainingTime;

    if (attackVars->StepInitialized == 0) {
        /* First step: arm the element, reset the animation, start the boost timer */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = 0;
        attackVars->StepTimer = attackVars->AttackBoost2;
        return unchanged;
    }

    /* Later steps: count the timer down; exit the attack state once it reaches zero */
    remainingTime = attackVars->StepTimer - 1;
    attackVars->StepTimer = remainingTime;
    if (remainingTime > 0) {
        return unchanged;
    }

    return exit_attack_state_object_exitAttackState(battleObject);
}

Next ai_attackStepBoost2SeedExit(void) {
    ExitAttackResult result = attack_step_boost2_seed_exit(G(BattleObject, R5), R1, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── object_pickRandomFilteredPanel ── */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
PositiveRngResult step_positive_rng(void);

/* Column and row of the chosen panel. */
typedef struct {
    u32 column;
    u32 row;
} PanelPick_object_pickRandomFilteredPanel;

enum {
    NEIGHBOUR_COUNT_object_pickRandomFilteredPanel = 4,    /* panels next to the object */
    PANEL_LIST_SIZE_object_pickRandomFilteredPanel = 0x18, /* room for the candidate list */
    PANEL_ENTRY_COLUMN_MASK = 7 /* a list entry holds the column in its low bits, the row in its high nibble */
};

/* Offsets (dx, dy) to the four neighbours: left, up, right, down. */
static const s8 k_neighbour_offsets[NEIGHBOUR_COUNT_object_pickRandomFilteredPanel][2] = {
    {-1, 0},
    {0, -1},
    {1, 0},
    {0, 1},
};

/* Reserve the four panels around the object. */
static void reserve_neighbour_panels(BattleObject *obj) {
    for (u32 i = 0; i < NEIGHBOUR_COUNT_object_pickRandomFilteredPanel; i++) {
        u32 col = obj->PanelX;
        u32 row = obj->PanelY;
        reserve_panel(col + k_neighbour_offsets[i][0], row + k_neighbour_offsets[i][1], (ObjectHeader *)obj);
    }
}

/* Release the reservations made by reserve_neighbour_panels. */
static void release_neighbour_panels(BattleObject *obj) {
    for (u32 i = 0; i < NEIGHBOUR_COUNT_object_pickRandomFilteredPanel; i++) {
        u32 col = obj->PanelX;
        u32 row = obj->PanelY;
        remove_panel_reserve(col + k_neighbour_offsets[i][0], row + k_neighbour_offsets[i][1], (uintptr_t)obj);
    }
}

/* Choose a random entry from the candidate list of 'count' entries (count != 0).
 * The original uses the BIOS division; C's % gives the same remainder for these operands. */
static PanelPick_object_pickRandomFilteredPanel pick_candidate(u8 *list, u32 count) {
    PanelPick_object_pickRandomFilteredPanel pick;
    u32 rng = step_positive_rng().value;
    u32 entry = list[rng % count];

    pick.column = entry & PANEL_ENTRY_COLUMN_MASK;
    pick.row = entry >> 4; /* high nibble */
    return pick;
}

/* Pick a random panel, other than the object's own, that passes the attribute filters.
 * The four neighbouring panels are reserved during the first search. */
static PanelPick_object_pickRandomFilteredPanel pick_random_filtered_panel_object_pickRandomFilteredPanel(
    BattleObject *obj, u32 required, u32 forbidden) {
    PanelPick_object_pickRandomFilteredPanel pick;
    u8 list[PANEL_LIST_SIZE_object_pickRandomFilteredPanel];
    u32 count;

    reserve_neighbour_panels(obj);
    count = get_other_panels_filtered(required, forbidden, obj, list);
    release_neighbour_panels(obj);

    /* Nothing free around us: try again now that our own reservations are gone. */
    if (count == 0) {
        count = get_other_panels_filtered(required, forbidden, obj, list);
    }

    if (count != 0) {
        pick = pick_candidate(list, count);
    } else {
        /* No candidates at all: stay on the object's own panel. */
        pick.column = obj->PanelX;
        pick.row = obj->PanelY;
    }

    return pick;
}

Next object_pickRandomFilteredPanel(void) {
    u32 entry_r7 = R7; /* the original pops r7 back to its entry value */
    PanelPick_object_pickRandomFilteredPanel pick =
        pick_random_filtered_panel_object_pickRandomFilteredPanel(G(BattleObject, R5), R2, R3);
    R0 = pick.column;
    R1 = pick.row;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelScanningColumns ── */
FrontDirection front_direction_of(BattleObject *obj);
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
/* Pick a random panel outside the target's row that passes the flags, from the column nearest to the far edge of the
 * field (as the object faces) that has one. Column 0: none has. */
static PickedPanelWithValue pick_rearmost_panel_off_target_row(BattleObject *target, u32 required, u32 forbidden,
                                                               BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    s32 step = -front_direction_of(object).facing_multiplier;
    s32 column = object->Alliance == 0 ? PANEL_PICK_COLUMNS : 1;
    do {
        u32 count = scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(column, target->PanelY, required,
                                                                                forbidden, panels);
        if (count != 0) {
            return pick_listed_panel(panels, count);
        }
        column += step;
    } while (column >= 1 && column <= PANEL_PICK_COLUMNS);
    return (PickedPanelWithValue){0, PANEL_PICK_ROWS + 1, forbidden};
}

/* ai_pickRandomPanelScanningColumns(r0 = target, r2, r3 = panel flags, r5 = battle object) -> r0 = column, r1 = row, r3 */
Next ai_pickRandomPanelScanningColumns(void) {
    PickedPanelWithValue pick = pick_rearmost_panel_off_target_row(G(BattleObject, R0), R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelInEndColumn_81038FE ── */
/* battle_pickRandomPanelInEndColumn_81038FE: pick one random panel from the far-left or far-right column,
 * skipping the row of the given battle object. The owner's alliance selects
 * the column. Returns the panel's X and Y. If no panel qualifies, X is 0 and
 * Y is the row counter the panel scan ended on. */

enum {
    FIRST_PANEL_COLUMN = 1,
    LAST_PANEL_COLUMN = 6,
    ROW_LEFT_BY_PANEL_SCAN = 4,
    PANEL_LIST_SIZE_battle_pickRandomPanelInEndColumn_81038FE = 0x18,
    PACKED_PANEL_X_MASK = 7,
    PACKED_PANEL_Y_SHIFT = 4
};

u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
PositiveRngResult step_positive_rng(void);

struct panel_pick_sub_81038FE {
    u32 panel_x;
    u32 panel_y;
    bool drawn;        /* false: no panel qualified */
    u32 draw_quotient; /* the random number divided by the panel count, when drawn */
};

static struct panel_pick_sub_81038FE pick_random_column_panel(BattleObject *object, BattleObject *owner,
                                                              u32 required_flags, u32 forbidden_flags) {
    u8 panel_list[PANEL_LIST_SIZE_battle_pickRandomPanelInEndColumn_81038FE];

    /* Owners with nonzero alliance search the last column, otherwise the first. */
    u32 column = FIRST_PANEL_COLUMN;
    if (owner->Alliance != 0) {
        column = LAST_PANEL_COLUMN;
    }

    u32 count = scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(column, object->PanelY, required_flags,
                                                                            forbidden_flags, panel_list);

    /* No qualifying panel. */
    struct panel_pick_sub_81038FE pick = {0, ROW_LEFT_BY_PANEL_SCAN, false, 0};
    if (count == 0) {
        return pick;
    }

    /* Choose a random entry in [0, count) and unpack its coordinates. */
    PositiveRngResult rng = step_positive_rng();
    BiosDivision draw = bios_divide(rng.value, count);
    u32 packed_panel = panel_list[draw.remainder];

    pick.panel_x = packed_panel & PACKED_PANEL_X_MASK;
    pick.panel_y = packed_panel >> PACKED_PANEL_Y_SHIFT;
    pick.drawn = true;
    pick.draw_quotient = draw.magnitude;
    return pick;
}

/* The third result: the draw's quotient; without a draw the search's forbidden flags stay in place. */
static u32 quotient_when_drawn(struct panel_pick_sub_81038FE pick, u32 forbidden_flags) {
    return pick.drawn ? pick.draw_quotient : forbidden_flags;
}

Next battle_pickRandomPanelInEndColumn_81038FE(void) {
    u32 forbidden_flags = R3;
    struct panel_pick_sub_81038FE pick =
        pick_random_column_panel(G(BattleObject, R0), G(BattleObject, R5), R2, forbidden_flags);
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    R3 = quotient_when_drawn(pick, forbidden_flags);
    RETURN_TO_CALLER();
}

/* ── object_checkPanelTwoBehind ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_checkPanelTwoBehind(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

enum { PANELS_BEHIND = 2 };

typedef struct {
    u32 column;
    u32 row;
} TwoBehindResult;

/* Return the column two panels behind the object if its flags match.
 * A failed check clears the column but preserves the row.
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
static TwoBehindResult check_panel_two_behind(BattleObject *object, BattleObject *facing_object, u32 required_flags,
                                              u32 forbidden_flags, u32 *checked_index) {
    u32 column = object->PanelX;
    u32 row = object->PanelY;
    u32 direction = call_object_getFrontDirection_object_checkPanelTwoBehind(facing_object);
    u32 target_column = column - PANELS_BEHIND * direction;

    if (test_panel_with_checked_index(target_column, row, required_flags, forbidden_flags, checked_index)
            .check.result) {
        return (TwoBehindResult){target_column, row};
    }

    return (TwoBehindResult){0, row};
}

Next object_checkPanelTwoBehind(void) {
    TwoBehindResult result = check_panel_two_behind(G(BattleObject, R0), G(BattleObject, R5), R2, R3, &R3);
    R0 = result.column;
    R1 = result.row;
    RETURN_TO_CALLER();
}

/* ── ai_spawnSweepHitbox ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 damageDisabler;
    BattleObject *regionObject;
} call_object_spawnCollisionRegion_result_ai_spawnSweepHitbox;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_ai_spawnSweepHitbox
call_object_spawnCollisionRegion_ai_spawnSweepHitbox(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6,
                                                     u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_ai_spawnSweepHitbox){region.element, region.template_object};
}

enum { SWEEP_REGION_COLORS = 3 };

/* Spawn the sweep hitbox at the alliance's panel position using the
 * hitbox pattern for the current one-based attack step. */
BattleObject *spawn_sweep_hitbox(u32 sweepIndex, BattleObject *object, AIAttackVars *attackVars) {
    u32 step = sweepIndex - 1;
    u32 alliance = object->Alliance;
    const Rec_dword_8103A04 *position = &dword_8103A04[alliance];
    u32 panelX = position->unk_00;
    u32 panelY = position->unk_01;
    u32 elementFlags = attackVars->HitElementFlags;
    u32 pattern = byte_8103990[step];
    u32 damage = attackVars->DamageAndExtraDamage;

    return call_object_spawnCollisionRegion_ai_spawnSweepHitbox(panelX, panelY, elementFlags, 0, pattern, object,
                                                                damage, SWEEP_REGION_COLORS)
        .regionObject;
}

/* Keep the attacking object and its AI attack variables unchanged. */
Next ai_spawnSweepHitbox(void) {
    spawn_sweep_hitbox(R0, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_spawnAlliancePanelEffect ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Spawn the panel effect for battle_object, choosing the variant by panel_number (1-based).
 * The panel the effect is placed on comes from a table indexed by the object's alliance,
 * and the effect parameter combines the alliance with a per-variant table byte. */
void spawn_alliance_panel_effect(u32 panel_number, BattleObject *battle_object) {
    u32 variant_index = panel_number - 1;

    const Rec_dword_8103A04 *alliance_panel = &dword_8103A04[battle_object->Alliance];
    u32 column = alliance_panel->unk_00;
    u32 row = alliance_panel->unk_01;

    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(column, row);

    /* The alliance byte is read again after the coordinate call. */
    u32 alliance = battle_object->Alliance;
    u32 variant_byte = dword_81039D4[variant_index];
    u32 effect_params = (alliance << 8) | variant_byte;

    spawn_effect_object_0(coords.x, coords.y, 0, effect_params);
}

/* battle_spawnAlliancePanelEffect(r0 = panel number, r5 = battle object) */
Next battle_spawnAlliancePanelEffect(void) {
    /* The original preserves r4 and r5 across the spawn. */
    u32 saved_r4 = R4;
    u32 object = R5;
    spawn_alliance_panel_effect(R0, G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_highlightSweepPanel ── */
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum { SWEEP_COORDS_PER_ALLIANCE = 2 };

/* Highlight the current sweep column relative to the alliance's origin,
 * handing back what the region highlight leaves behind. */
static HighlightRegionLeftovers highlight_sweep_column(BattleObject *obj, u32 sweepIndex, const u8 *sweepOrigins) {
    u32 originIndex = obj->Alliance * SWEEP_COORDS_PER_ALLIANCE;
    u32 originX = sweepOrigins[originIndex];
    u32 originY = sweepOrigins[originIndex + 1];
    u32 panelShape = dword_81039FC[sweepIndex];
    u32 allianceAndFlip = obj->AllianceAndDirectionFlip;

    return highlight_panel_region(originX, originY, panelShape, allianceAndFlip);
}

/* Highlight the current sweep column relative to the alliance's origin. */
void highlight_sweep_panel(BattleObject *obj, u32 sweepIndex, const u8 *sweepOrigins) {
    highlight_sweep_column(obj, sweepIndex, sweepOrigins);
}

/* The sweep column is one-based. */
Next battle_highlightSweepPanel(void) {
    HighlightRegionLeftovers leftovers = highlight_sweep_column(G(BattleObject, R5), R0 - 1, G(u8, A_dword_8103A04));
    RETURN_TO_CALLER();
}

/* ── ai_spawnAttackShot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnType53Result spawn_type53_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                      BattleObject *parent, u32 damageWord, u32 extraVars);
/* generated wrapper: battle_spawnType53Object calls its typed function spawn_type53_object directly (C values, no guest registers) */
static inline void call_battle_spawnType53Object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                 BattleObject *parent, u32 damageWord, u32 extraVars) {
    spawn_type53_object(panelX, panelY, element, spawnZ, spawnParams, parent, damageWord, extraVars);
}

/* Spawn the attacker's shot (a type 53 battle object) on the attacker's panel.
 * The shot's parameter word is the variant in the upper bits and the AI's
 * difficulty tier in the low byte. The spawner's arguments are passed through
 * unchanged, and the damage word is Damage in the low half and ExtraDamage
 * in the high half. */
void spawn_attack_shot(u32 variant, u32 spawner_arg, BattleObject *attacker_addr, BattleObject *attacker,
                       AIAttackVars *attack_vars) {
    u32 params = (variant << 8) | attack_vars->AttackVariant;
    u32 panel_x = attacker->PanelX;
    u32 panel_y = attacker->PanelY;
    u32 init_flag = attack_vars->HitElementFlags;
    u32 damage_word = attack_vars->Damage | (attack_vars->ExtraDamage << 16);
    u32 target = (uintptr_t)attack_vars->TargetObjectPtr;

    call_battle_spawnType53Object(panel_x, panel_y, init_flag, spawner_arg, params, attacker_addr, damage_word, target);
}

/* ai_spawnAttackShot(r0 = shot variant, r3, r5 = attacker, r7 = AI attack vars)
 * r1, r2, r3 and r5 are left as the spawner returns them; r4, r6 and r7 are
 * restored, since loading the spawner's arguments overwrites them. */
Next ai_spawnAttackShot(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_attack_shot(R0, R3, G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_attackRandomPanelsTargetRowFirst_8103A20 ── */
PanelTest test_panel(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
u32 invoke_attack(u32 panelX, u32 panelY, u32 spawnArg3, BattleObject *attacker, const AIAttackVars *attackVars);

enum {
    PANEL_ROWS = 3,
    COLUMNS_PER_SIDE = 2,
    PANEL_LIST_SIZE_battle_attackRandomPanelsTargetRowFirst_8103A20 = PANEL_ROWS * COLUMNS_PER_SIDE,
    PANEL_COLUMN_MASK = 7,
    PANEL_ROW_SHIFT_battle_attackRandomPanelsTargetRowFirst_8103A20 = 4
};

/* Append usable panels from the target's row or from the remaining rows.
 * Each byte holds the column in the low nibble and the row in the high nibble. */
static u32 collect_panels_sub_8103A20(u8 *panels, u32 count, BattleObject *self, u32 target_row, bool want_target_row,
                                      u32 *attack_arg) {
    for (u32 i = 0; i < COLUMNS_PER_SIDE; i++) {
        for (u32 row = 1; row <= PANEL_ROWS; row++) {
            u32 column = dword_8103B00[self->Alliance * COLUMNS_PER_SIDE + i];
            if ((row == target_row) != want_target_row) {
                continue;
            }

            u32 forbidden_flags = dword_8103B0C[0];
            PanelTest test = test_panel(column, row, dword_8103B08[0], forbidden_flags);
            /* the panel test leaves the forbidden mask as the next attack argument */
            *attack_arg = forbidden_flags;
            if (test.check.result != 0) {
                panels[count] = column | (row << PANEL_ROW_SHIFT_battle_attackRandomPanelsTargetRowFirst_8103A20);
                count++;
            }
        }
    }
    return count;
}

/* Shuffle each group separately so panels in the target's row come first, then attack them.
 * Return the last attack limit read, or zero if no panels were usable. */
u32 attack_random_panels(u32 attack_arg, BattleObject *self, AIAttackVars *attack_vars) {
    u8 panels[PANEL_LIST_SIZE_battle_attackRandomPanelsTargetRowFirst_8103A20];
    u32 target_row = attack_vars->TargetObjectPtr->PanelY;

    /* Shuffle usable panels in the target's row. */
    u32 in_row_count = collect_panels_sub_8103A20(panels, 0, self, target_row, true, &attack_arg);
    if (in_row_count != 0) {
        attack_arg = shuffle_byte_list_ShuffleByteList_PrimaryRNG(panels, in_row_count, in_row_count).last_index;
    }

    /* Append and shuffle usable panels in the other rows. */
    u32 count = collect_panels_sub_8103A20(panels, in_row_count, self, target_row, false, &attack_arg);
    u32 other_count = count - in_row_count;
    if (other_count != 0) {
        attack_arg =
            shuffle_byte_list_ShuffleByteList_PrimaryRNG(panels + in_row_count, other_count, other_count).last_index;
    }

    /* Attack the listed panels in order, up to the attack limit (at least one). */
    u32 attack_limit = 0;
    for (u32 i = 0; i < count;) {
        u32 panel = panels[i];
        attack_arg = invoke_attack(panel & PANEL_COLUMN_MASK,
                                   panel >> PANEL_ROW_SHIFT_battle_attackRandomPanelsTargetRowFirst_8103A20, attack_arg,
                                   self, attack_vars);

        i++;
        attack_limit = attack_vars->AttackBoost2;
        if (i >= attack_limit) {
            break;
        }
    }

    return attack_limit;
}

/* battle_attackRandomPanelsTargetRowFirst_8103A20(r3, r5 = battle object, r7 = AI attack vars) -> r1 */
Next battle_attackRandomPanelsTargetRowFirst_8103A20(void) {
    u32 saved_r4 = R4, object = R5, vars = R7;
    R1 = attack_random_panels(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = object;
    R7 = vars;
    RETURN_TO_CALLER();
}

/* ── ai_invokeAttack ── */
u32 init_object_type54(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                       u32 damageWord, u32 extraWord);

/* The attack's damage word: Damage is the low half and ExtraDamage the high half. */
static u32 attack_damage_word_ai_invokeAttack(const AIAttackVars *attackVars) {
    return (attackVars->ExtraDamage << 16) | attackVars->Damage;
}

/* Spawn the attack object for an AI-controlled attacker on the given panel,
 * with the init flag and difficulty tier held in its attack variables.
 * Returns what the spawner returns. */
u32 invoke_attack(u32 panelX, u32 panelY, u32 spawnArg3, BattleObject *attacker, const AIAttackVars *attackVars) {
    u32 initFlag = attackVars->HitElementFlags;
    u32 difficultyTier = attackVars->AttackVariant;

    return init_object_type54(panelX, panelY, initFlag, spawnArg3, difficultyTier, attacker,
                              attack_damage_word_ai_invokeAttack(attackVars), (uintptr_t)attackVars->TargetObjectPtr);
}

/* ai_invokeAttack(r0 = panel x, r1 = panel y, r3 = spawn argument, r5 = attacker, r7 = attack vars) -> r3 */
Next ai_invokeAttack(void) {
    u32 saved_r4 = R4, saved_r5 = R5; /* the callees leave these changed */
    R3 = invoke_attack(R0, R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_findColumn1PanelNearRow_8103B20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_sub_8103B20(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum { PANEL_PROBE_ROW_COUNT = 3 };

/* Check column 1 at the cursor's row, then the rows below and above it.
 * Fall back to the object's own panel if none matches the required flags. */
PanelPick_sub_8103B20 pick_panel_target_sub_8103B20(BattleObject *cursor, BattleObject *object) {
    u32 row = cursor->PanelY;
    u32 probeRows[PANEL_PROBE_ROW_COUNT] = {row, row + 1, row - 1};
    u32 requiredFlags = dword_8103B80;
    u32 forbiddenFlags = dword_8103B84;

    for (s32 i = 0; i < PANEL_PROBE_ROW_COUNT; i++) {
        if (call_object_checkPanelParameters_sub_8103B20(1, probeRows[i], requiredFlags, forbiddenFlags)) {
            return (PanelPick_sub_8103B20){1, probeRows[i], object};
        }
    }

    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    return (PanelPick_sub_8103B20){panelX, panelY, object};
}

Next battle_findColumn1PanelNearRow_8103B20(void) {
    PanelPick_sub_8103B20 pick = pick_panel_target_sub_8103B20(G(BattleObject, R0), G(BattleObject, R5));
    R0 = pick.r0;
    R1 = pick.r1;
    R5 = (u32)(uintptr_t)pick.r5;
    RETURN_TO_CALLER();
}
