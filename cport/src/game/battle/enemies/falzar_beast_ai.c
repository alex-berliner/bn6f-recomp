/*
 * battle/enemies/falzar_beast_ai.c
 * The AI of the navi FBeast.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchScriptHandler_8107C4C ── */
/* the handlers of off_8107C68 (typed functions, called directly) */
u32 set_ai_script_by_difficulty_tier(BattleObject *battleObject, AIState *aiState, u32 incomingDifficulty);
u32 ai_turnCycleAttackTick(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars);
void tick_attack_pattern(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars);
u32 run_step_cycle_targeted_attack_tick(BattleObject *actor, AIState *state, AIAttackVars *attackData);
cycle_result cycle_attack_patterns(BattleObject *battleObj, AIState *ai, AIAttackVars *attackVars);
/* Selectors of off_8107C68 (a byte offset; the ROM words, in order: 0x08107c7d, 0x08107c95, 0x08107cf1, 0x08107d63, 0x08107dd5). */
enum {
    RUN_BATTLE_SET_AI_SCRIPT_ID_BY_DIFFICULTY_TIER = 0,
    RUN_AI_RUN_TURN_CYCLE_ATTACK_TICK_8107C94 = 4,
    RUN_AI_TICK_ATTACK_PATTERN = 8,
    RUN_AI_RUN_STEP_CYCLE_TARGETED_ATTACK_TICK_8107D62 = 12,
    RUN_AI_CYCLE_ATTACK_PATTERNS = 16,
};

static void run_ai_script_sub_8107C4C(BattleObject *battleObject) {
    AIDataBlocks *blocks = (AIDataBlocks *)battleObject->AIDataPtr;
    AIState *state = &blocks->State;

    /* The script ID is a byte offset into the handler table. */
    u32 scriptId = state->ScriptId;

    switch (scriptId) {
    case RUN_BATTLE_SET_AI_SCRIPT_ID_BY_DIFFICULTY_TIER:
        set_ai_script_by_difficulty_tier(battleObject, state, 0);
        break;
    case RUN_AI_RUN_TURN_CYCLE_ATTACK_TICK_8107C94:
        ai_turnCycleAttackTick(battleObject, state, &blocks->AttackVars);
        break;
    case RUN_AI_TICK_ATTACK_PATTERN:
        tick_attack_pattern(battleObject, state, &blocks->AttackVars);
        break;
    case RUN_AI_RUN_STEP_CYCLE_TARGETED_ATTACK_TICK_8107D62:
        run_step_cycle_targeted_attack_tick(battleObject, state, &blocks->AttackVars);
        break;
    case RUN_AI_CYCLE_ATTACK_PATTERNS:
        cycle_attack_patterns(battleObject, state, &blocks->AttackVars);
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf708b500) */
        break;
    }
}

Next ai_dispatchScriptHandler_8107C4C(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    run_ai_script_sub_8107C4C(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_setAiScriptIdByDifficultyTier ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);

/* Select the AI script for the object's difficulty tier.
 * Returns the address of the script ID table, which callers receive. */
u32 set_ai_script_by_difficulty_tier(BattleObject *battleObject, AIState *aiState, u32 incomingDifficulty) {
    u32 tier = get_ai_difficulty_tier(battleObject, incomingDifficulty).tier;
    const u8 *scriptTable = dword_8107C90;
    u8 scriptId = scriptTable[tier];

    aiState->ScriptId = scriptId;
    return (uintptr_t)scriptTable;
}

Next battle_setAiScriptIdByDifficultyTier(void) {
    set_ai_script_by_difficulty_tier(G(BattleObject, R5), G(AIState, R6), R2);
    RETURN_TO_CALLER();
}

/* ── ai_runTurnCycleAttackTick_8107C94 ── */
/* Turn-cycle constants: the AI takes one attack per turn cycle and
 * picks a free panel on the other ticks. */
enum {
    TURN_CYCLE_LENGTH = 5, /* ticks per turn cycle; the last one starts an attack */
    ATTACK_REPEAT_COUNT_ai_runTurnCycleAttackTick_8107C94 =
        2, /* the second attack kind runs this many times per round */
    SCRIPT_ATTACK_RESULT = 8
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_attack_state_ai_initAttackState(BattleObject *attacker, AIAttackVars *attackVars);
/* generated wrapper: ai_initAttackState calls its typed function init_attack_state_ai_initAttackState directly (C values, no guest registers) */
static inline void call_ai_initAttackState(BattleObject *attacker, AIAttackVars *attackVars) {
    init_attack_state_ai_initAttackState(attacker, attackVars);
}

void init_attack_0b(BattleObject *object, AIAttackVars *attackVars);
/* generated wrapper: ai_initAttack0B_8108046 calls its typed function init_attack_0b directly (C values, no guest registers) */
static inline void call_sub_8108046(BattleObject *object, AIAttackVars *attackVars) {
    init_attack_0b(object, attackVars);
}

void init_attack0(BattleObject *attacker, AIAttackVars *attackVars);
/* generated wrapper: battle_aiInitAttack0 calls its typed function init_attack0 directly (C values, no guest registers) */
static inline void call_battle_aiInitAttack0(BattleObject *attacker, AIAttackVars *attackVars) {
    init_attack0(attacker, attackVars);
}

void start_random_free_panel_attack(BattleObject *attacker, AIAttackVars *attackVars);
/* generated wrapper: ai_attackRandomFreePanel calls its typed function start_random_free_panel_attack directly (C values, no guest registers) */
static inline void call_ai_attackRandomFreePanel(BattleObject *attacker, AIAttackVars *attackVars) {
    start_random_free_panel_attack(attacker, attackVars);
}

/* Attack chooser for the turn cycle. SubState alternates between two attack
 * kinds; the first kind runs once, then the second runs ATTACK_REPEAT_COUNT_ai_runTurnCycleAttackTick_8107C94
 * times before resetting. A zero SubState selects battle_aiInitAttack0. */
static void start_turn_cycle_attack(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars, u8 subState) {
    if (subState == 0) {
        call_battle_aiInitAttack0(battleObj, attackVars);
        return;
    }
    u8 attackCounter = aiState->AttackCounter;
    if (attackCounter >= ATTACK_REPEAT_COUNT_ai_runTurnCycleAttackTick_8107C94) {
        aiState->AttackCounter = 0;
        call_sub_8108046(battleObj, attackVars);
    } else {
        aiState->AttackCounter = attackCounter + 1;
        call_ai_initAttackState(battleObj, attackVars);
    }
}

/* Per-tick AI step. Every TURN_CYCLE_LENGTH ticks it starts the next attack and flips SubState; on the
 * other ticks it picks a random free panel. Once HP is at or below half of max, it switches the AI
 * script to the attack script and resets the cycle. */
u32 ai_turnCycleAttackTick(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars) {
    u8 turnCounter = aiState->TurnCounter;
    if (turnCounter < TURN_CYCLE_LENGTH) {
        aiState->TurnCounter = turnCounter + 1;
        call_ai_attackRandomFreePanel(battleObj, attackVars);
    } else {
        aiState->TurnCounter = 0;
        u8 subState = aiState->SubState;
        aiState->SubState = subState ^ 1;
        start_turn_cycle_attack(battleObj, aiState, attackVars, subState);
    }

    /* Keep going while HP is above half of max. */
    u16 maxHp = battleObj->MaxHP;
    u16 hp = battleObj->HP;
    if ((maxHp >> 1) < hp) {
        return hp;
    }

    /* HP is at or below half: switch to the attack script and reset the cycle.
     * The original clears TurnCounter..AggressionFlag with one 32-bit store and
     * SubState..AttackDecisionFlag with one 16-bit store; the same bytes are
     * cleared here field by field, in the same order. */
    aiState->ScriptId = AI_SCRIPT_ATTACK;
    aiState->TurnCounter = 0;
    aiState->AttackCounter = 0;
    aiState->StepCounter = 0;
    aiState->AggressionFlag = 0;
    aiState->SubState = 0;
    aiState->AttackDecisionFlag = 0;
    return SCRIPT_ATTACK_RESULT;
}

Next ai_runTurnCycleAttackTick_8107C94(void) {
    ai_turnCycleAttackTick(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_tickAttackPattern ── */
void set_up_attack_state(BattleObject *attacker, AIAttackVars *attackVars);
void setup_attack_0b(BattleObject *battleObject, AIAttackVars *attackVars);
void init_attack0(BattleObject *attacker, AIAttackVars *attackVars);
void setup_targeted_panel_attack(BattleObject *attacker, AIAttackVars *attackVars);
void start_random_free_panel_attack(BattleObject *attacker, AIAttackVars *attackVars);

enum {
    TURNS_PER_CYCLE_ai_tickAttackPattern = 4, /* random panel attacks before the step advances */
    STEPS_PER_CYCLE = 4,                      /* steps before the targeted panel attack */
    ATTACKS_BEFORE_ATTACK_0B = 2
};

/* ai_tickAttackPattern: 08107CF0-08107D62 THUMB, bn6f asm31.s:182177
 * Advances the AI's turn, step and attack counters and starts the next action.
 * While the battle object is above half of its max HP, the AI then switches to the wait script.
 */

void tick_attack_pattern(BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars) {
    if (aiState->TurnCounter < TURNS_PER_CYCLE_ai_tickAttackPattern) {
        /* Mid-cycle: count the turn and attack a random free panel. */
        aiState->TurnCounter++;
        start_random_free_panel_attack(battleObj, attackVars);
    } else {
        /* A full turn cycle has finished: restart it and advance the step. */
        aiState->TurnCounter = 0;

        if (aiState->StepCounter >= STEPS_PER_CYCLE) {
            /* Step cycle finished: start a targeted panel attack. */
            aiState->StepCounter = 0;
            setup_targeted_panel_attack(battleObj, attackVars);
        } else {
            aiState->StepCounter++;
            u8 subState = aiState->SubState;
            aiState->SubState = subState ^ 1;

            if (subState == 0) {
                init_attack0(battleObj, attackVars);
            } else if (aiState->AttackCounter >= ATTACKS_BEFORE_ATTACK_0B) {
                /* Enough attacks done: reset the count and run the follow-up attack. */
                aiState->AttackCounter = 0;
                setup_attack_0b(battleObj, attackVars);
            } else {
                aiState->AttackCounter++;
                set_up_attack_state(battleObj, attackVars);
            }
        }
    }

    /* Final check: above half max HP, switch to the wait script and reset the counters. */
    if (battleObj->MaxHP >> 1 < battleObj->HP) {
        aiState->ScriptId = AI_SCRIPT_WAIT;
        /* one word: turn, attack and step counters and the aggression flag */
        *(u32 *)&aiState->TurnCounter = 0;
        /* one halfword: sub-state and attack decision flag */
        *(u16 *)&aiState->SubState = 0;
    }
}

Next ai_tickAttackPattern(void) {
    u32 savedR4 = R4;
    tick_attack_pattern(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── ai_runStepCycleTargetedAttackTick_8107D62 ── */
void init_attack_state_ai_initAttackState(BattleObject *attacker, AIAttackVars *attackVars);
void init_attack0(BattleObject *attacker, AIAttackVars *attackVars);
void init_targeted_panel_attack(BattleObject *attacker, AIAttackVars *attackVars);
void start_random_free_panel_attack(BattleObject *attacker, AIAttackVars *attackVars);

void init_attack_0b(BattleObject *object, AIAttackVars *attackVars);
/* generated wrapper: ai_initAttack0B_8108046 calls its typed function init_attack_0b directly (C values, no guest registers) */
static inline void call_sub_8108046_ai_runStepCycleTargetedAttackTick_8107D62(BattleObject *object,
                                                                              AIAttackVars *attackVars) {
    init_attack_0b(object, attackVars);
}

enum {
    RANDOM_PANEL_ATTACKS_PER_STEP = 4,
    STEPS_BEFORE_TARGETED_ATTACK_ai_runStepCycleTargetedAttackTick_8107D62 = 4,
    ATTACK_STATES_BEFORE_ATTACK_0B = 2,
    LOW_HP_SCRIPT_ID = 0x10
};

/* Per-frame attack tick. Returns the actor's HP while it is above half,
 * else the id of the low-HP script it switched to. */
u32 run_step_cycle_targeted_attack_tick(BattleObject *actor, AIState *state, AIAttackVars *attackData) {
    u8 turns = state->TurnCounter;

    /* Attack random free panels for four turns between steps. */
    if (turns < RANDOM_PANEL_ATTACKS_PER_STEP) {
        state->TurnCounter = turns + 1;
        start_random_free_panel_attack(actor, attackData);
    } else {
        state->TurnCounter = 0;
        u8 steps = state->StepCounter;

        if (steps >= STEPS_BEFORE_TARGETED_ATTACK_ai_runStepCycleTargetedAttackTick_8107D62) {
            /* Finish the cycle with a targeted panel attack. */
            state->StepCounter = 0;
            init_targeted_panel_attack(actor, attackData);
        } else {
            state->StepCounter = steps + 1;

            /* Alternate between attack zero and the three-attack sequence. */
            u8 subState = state->SubState;
            state->SubState = subState ^ 1;

            if (subState == 0) {
                init_attack0(actor, attackData);
            } else {
                u8 attacks = state->AttackCounter;

                if (attacks < ATTACK_STATES_BEFORE_ATTACK_0B) {
                    state->AttackCounter = attacks + 1;
                    init_attack_state_ai_initAttackState(actor, attackData);
                } else {
                    state->AttackCounter = 0;
                    call_sub_8108046_ai_runStepCycleTargetedAttackTick_8107D62(actor, attackData);
                }
            }
        }
    }

    /* Switch scripts and reset the cycle at half HP or below. */
    u32 halfHP = actor->MaxHP >> 1;
    u32 hp = actor->HP;
    if (hp > halfHP) {
        return hp;
    }

    state->ScriptId = LOW_HP_SCRIPT_ID;
    /* One word store: clears the turn, attack and step counters and the aggression flag. */
    *(u32 *)&state->TurnCounter = 0;
    /* One halfword store: clears the substate and the attack decision flag. */
    *(u16 *)&state->SubState = 0;
    return LOW_HP_SCRIPT_ID;
}

Next ai_runStepCycleTargetedAttackTick_8107D62(void) {
    u32 savedR4 = R4;
    u32 state = R6;
    run_step_cycle_targeted_attack_tick(G(BattleObject, R5), G(AIState, state), G(AIAttackVars, R7));
    R4 = savedR4;
    R6 = state;
    RETURN_TO_CALLER();
}

/* ── ai_cycleAttackPatterns ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_attack0(BattleObject *attacker, AIAttackVars *attackVars);
/* generated wrapper: battle_aiInitAttack0 calls its typed function init_attack0 directly (C values, no guest registers) */
static inline void call_battle_aiInitAttack0_ai_cycleAttackPatterns(BattleObject *attacker, AIAttackVars *attackVars) {
    init_attack0(attacker, attackVars);
}

void init_attack_0b(BattleObject *object, AIAttackVars *attackVars);
/* generated wrapper: ai_initAttack0B_8108046 calls its typed function init_attack_0b directly (C values, no guest registers) */
static inline void call_sub_8108046_ai_cycleAttackPatterns(BattleObject *object, AIAttackVars *attackVars) {
    init_attack_0b(object, attackVars);
}

void init_targeted_panel_attack(BattleObject *attacker, AIAttackVars *attackVars);
/* generated wrapper: ai_initTargetedPanelAttack_81080A6 calls its typed function init_targeted_panel_attack directly (C values, no guest registers) */
static inline void call_ai_initTargetedPanelAttack_81080A6_ai_cycleAttackPatterns(BattleObject *attacker,
                                                                                  AIAttackVars *attackVars) {
    init_targeted_panel_attack(attacker, attackVars);
}

void init_ai_attack_vars_sub_81080E6(BattleObject *battleObject, AIAttackVars *attackVars);
/* generated wrapper: ai_initAttack0E_81080E6 calls its typed function init_ai_attack_vars_sub_81080E6 directly (C values, no guest registers) */
static inline void call_sub_81080E6(BattleObject *battleObject, AIAttackVars *attackVars) {
    init_ai_attack_vars_sub_81080E6(battleObject, attackVars);
}

void init_attack_state_ai_initAttackState(BattleObject *attacker, AIAttackVars *attackVars);
/* generated wrapper: ai_initAttackState calls its typed function init_attack_state_ai_initAttackState directly (C values, no guest registers) */
static inline void call_ai_initAttackState_ai_cycleAttackPatterns(BattleObject *attacker, AIAttackVars *attackVars) {
    init_attack_state_ai_initAttackState(attacker, attackVars);
}

void start_random_free_panel_attack(BattleObject *attacker, AIAttackVars *attackVars);
/* generated wrapper: ai_attackRandomFreePanel calls its typed function start_random_free_panel_attack directly (C values, no guest registers) */
static inline void call_ai_attackRandomFreePanel_ai_cycleAttackPatterns(BattleObject *attacker,
                                                                        AIAttackVars *attackVars) {
    start_random_free_panel_attack(attacker, attackVars);
}

enum {
    FREE_PANEL_TURNS = 4,            /* turns of free-panel attacks before the next pattern step */
    ATTACKS_PER_ROUND = 5,           /* pattern steps before the sub-state toggles */
    STEPS_BEFORE_TARGETED_ATTACK = 4 /* alternating attacks before a targeted panel attack */
};

/* Result of one AI turn. */

/* Advance the attack pattern by one step and start the attack it selects.
 * Exactly one attack routine is started per call. */
static void advance_attack_pattern(BattleObject *battleObj, AIState *ai, AIAttackVars *attackVars) {
    u8 turn = ai->TurnCounter;
    if (turn < FREE_PANEL_TURNS) {
        /* Still inside the current turn: keep the free-panel attack going. */
        ai->TurnCounter = turn + 1;
        call_ai_attackRandomFreePanel_ai_cycleAttackPatterns(battleObj, attackVars);
        return;
    }

    /* Turn finished: start the next attack round. */
    ai->TurnCounter = 0;
    u8 attackCount = ai->AttackCounter;
    if (attackCount < ATTACKS_PER_ROUND) {
        ai->AttackCounter = attackCount + 1;
        u8 step = ai->StepCounter;
        if (step < STEPS_BEFORE_TARGETED_ATTACK) {
            ai->StepCounter = step + 1;
            /* Alternate between the two attack kinds each step. */
            u8 decision = ai->AttackDecisionFlag;
            ai->AttackDecisionFlag = decision ^ 1;
            if (decision != 0) {
                call_sub_8108046_ai_cycleAttackPatterns(battleObj, attackVars);
            } else {
                call_battle_aiInitAttack0_ai_cycleAttackPatterns(battleObj, attackVars);
            }
        } else {
            ai->StepCounter = 0;
            call_ai_initTargetedPanelAttack_81080A6_ai_cycleAttackPatterns(battleObj, attackVars);
        }
    } else {
        /* Attack round finished: alternate the sub-state. */
        ai->AttackCounter = 0;
        u8 subState = ai->SubState;
        ai->SubState = subState ^ 1;
        if (subState != 0) {
            call_sub_81080E6(battleObj, attackVars);
        } else {
            call_ai_initAttackState_ai_cycleAttackPatterns(battleObj, attackVars);
        }
    }
}

/* Check the battle object's HP against half its max HP. The result carries the
 * two values the turn hands back and the flags of its final compare. */
static cycle_result check_low_hp(BattleObject *battleObj, AIState *ai) {
    u32 halfMaxHP = battleObj->MaxHP >> 1;
    u32 hp = battleObj->HP;

    if (halfMaxHP >= hp) {
        return (cycle_result){halfMaxHP, hp, -1, halfMaxHP - hp + 1};
    }

    /* HP is below half: switch the AI to its movement script and reset its state. */
    ai->ScriptId = AI_SCRIPT_MOVE;
    /* One word clears the turn, attack and step counters and the aggression flag. */
    *(u32 *)&ai->TurnCounter = 0;
    /* One halfword clears the sub-state and the attack decision flag. */
    *(u16 *)&ai->SubState = 0;
    /* CMN(0, 0) gives the same. */
    return (cycle_result){0, AI_SCRIPT_MOVE, 0, 0};
}

cycle_result cycle_attack_patterns(BattleObject *battleObj, AIState *ai, AIAttackVars *attackVars) {
    advance_attack_pattern(battleObj, ai, attackVars);
    return check_low_hp(battleObj, ai);
}

/* ai_cycleAttackPatterns(r5 = battle object, r6 = AI state, r7 = context) */
Next ai_cycleAttackPatterns(void) {
    cycle_result res = cycle_attack_patterns(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_invalidateRelatedObjectAnimCopy ── */
u32 invalidate_anim_copy(BattleObject *obj, u32 previous_result);
RemovePanelReserveResult reset_collision_and_release_panel(BattleObject *object, u32 *checked_index);

/* Attack handler: make the second related object copy its animation again, then end the attack with the
 * shared reset (collision data, status slot, reserved panel). */
static void invalidate_related_anim_and_reset(BattleObject *object) {
    u32 checked_index = 0;

    invalidate_anim_copy(object->RelatedObject2Ptr, 0);
    reset_collision_and_release_panel(object, &checked_index);
}

/* ai_invalidateRelatedObjectAnimCopy(r5 = battle object). The original returns past its caller
 * (docs/ORIGINAL_BUGS.md 17); this one returns to it. */
Next ai_invalidateRelatedObjectAnimCopy(void) {
    invalidate_related_anim_and_reset(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8107E72 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

enum {
    RESET_CLEARED_OBJECT_FLAG_sub_8107E72 = 0x40,
    RESET_SELF_COLLISION_TYPE = 0x10,
    RESET_TARGET_COLLISION_TYPE = 2,
    RESET_HIT_MODIFIER_BASE_sub_8107E72 = 3,
    AI_DATA_ATTACK_VARS_OFFSET = 0xA0
};

/* Shared tail of sub_8107E72, entered at loc_8107E74.
 * Clears the object's flag, claims its status slot, resets its collision data,
 * copies the damage-disabler counter into the collision record, and releases
 * the panel reservation for the AI target panel.
 * checked_index is set from the last remove_panel_reserve call. */
RemovePanelReserveResult reset_collision_and_release_panel(BattleObject *object, u32 *checked_index) {
    clear_object_flags(RESET_CLEARED_OBJECT_FLAG_sub_8107E72, object);
    claim_status_slot(0, 0, object);
    update_collision_data(object, RESET_HIT_MODIFIER_BASE_sub_8107E72, RESET_SELF_COLLISION_TYPE,
                          RESET_TARGET_COLLISION_TYPE);
    set_collision_region_object_setCollisionRegion(object, 1);

    /* Copy the damage-disabler counter into the collision record:
     * the low halfword goes to SelfDamage, the low byte to the stamina counter. */
    u32 damage_disabler = object->DamageAndStaminaDamageCounterDisabler;
    CollisionData *collision_data = object->CollisionDataPtr;
    collision_data->SelfDamage = damage_disabler & 0xFFFF;
    collision_data->StaminaDamageCounterDisabler = damage_disabler & 0xFF;

    /* Release the reserve on the AI attack target panel. */
    AIAttackVars *ai_attack_vars = (AIAttackVars *)((u8 *)object->AIDataPtr + AI_DATA_ATTACK_VARS_OFFSET);
    u32 target_panel_x = ai_attack_vars->TargetPanelX;
    u32 target_panel_y = ai_attack_vars->TargetPanelY;
    RemovePanelReserveOutcome reserve_outcome =
        release_panel_reservation(target_panel_x, target_panel_y, (uintptr_t)object);
    *checked_index = reserve_outcome.checkedIndex;
    return reserve_outcome.result;
}

/* sub_8107E72: its push {lr} frame is returned through RETURN_TO_CALLER. */
Next sub_8107E72(void) {
    R3 = RESET_HIT_MODIFIER_BASE_sub_8107E72; /* in place for the collision refresh; the callees may replace it */
    RemovePanelReserveResult res = reset_collision_and_release_panel(G(BattleObject, R5), &R3);
    R0 = res.released;
    R1 = res.panel_flags_or_owner;
    R2 = res.reserve_flag_or_lookup_address;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* loc_8107E74: entered by a jump that already pushed {lr}; pop that frame on return. */
Next loc_8107E74(void) {
    R3 = RESET_HIT_MODIFIER_BASE_sub_8107E72; /* in place for the collision refresh; the callees may replace it */
    RemovePanelReserveResult res = reset_collision_and_release_panel(G(BattleObject, R5), &R3);
    R0 = res.released;
    R1 = res.panel_flags_or_owner;
    R2 = res.reserve_flag_or_lookup_address;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(0);
}

/* ── ai_pickAttackValue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_pickAttackValue(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_pickAttackValue(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

enum { ATTACK_BONUS_COLLISION_FLAGS = 0xA000, ATTACK_VALUE_BONUS = 0x10 };

u32 pick_attack_value(BattleObject *object) {
    u32 maxHP = object->MaxHP;
    u32 hp = object->HP;
    const Rec_byte_8107EE0 *attackTable = byte_8107EE0;

    /* Use the second difficulty table below half HP. */
    if (hp < (maxHP >> 1)) {
        attackTable += 1;
    }

    u32 attackValue = call_sub_800FE28_ai_pickAttackValue((u8 *)attackTable, object);

    /* Either collision flag grants the attack bonus. */
    if (call_object_getFlag_ai_pickAttackValue(object) & ATTACK_BONUS_COLLISION_FLAGS) {
        attackValue += ATTACK_VALUE_BONUS;
    }

    return attackValue;
}

Next ai_pickAttackValue(void) {
    R0 = pick_attack_value(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getAttack0DurationFromData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getAttack0DurationFromData(const u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte((u8 *)valuesByTier, tier_source);
}

/* Attack 0 duration for this battle object: the byte in the duration table
 * for the object's AI difficulty tier.
 * The table is ROM data with no struct, so its fixed address is converted to a pointer
 * here and not read through a guest-address cast. */
u32 get_attack0_duration(BattleObject *battleObject) {
    const u8 *attack0DurationTable = (const u8 *)A_dword_8107EF8; /* ROM table of attack-0 durations by AI tier */
    return call_sub_800FE28_ai_getAttack0DurationFromData(attack0DurationTable, battleObject);
}

Next ai_getAttack0DurationFromData(void) {
    R0 = get_attack0_duration(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiLoadAttack0Data ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_aiLoadAttack0Data(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 load_attack0_data(BattleObject *battleObject) {
    return call_sub_800FE28_battle_aiLoadAttack0Data(dword_8107F0C, battleObject);
}

Next battle_aiLoadAttack0Data(void) {
    R0 = load_attack0_data(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_pickAttackDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_pickAttackDuration(u8 *valuesByTier, u32 tier_source) {
    return read_ai_tier_byte(valuesByTier, G(BattleObject, tier_source));
}

/* Pick an attack duration from the AI's duration table. */
u32 pick_attack_duration(u32 battleObject) {
    return call_sub_800FE28_ai_pickAttackDuration(dword_8107F20, battleObject);
}

Next ai_pickAttackDuration(void) {
    R0 = pick_attack_duration(R5);
    RETURN_TO_CALLER();
}

/* ── ai_getAttackBoostValue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getAttackBoostValue(u8 *valuesByTier, u32 tier_source) {
    return read_ai_tier_byte(valuesByTier, G(BattleObject, tier_source));
}

/* byte_8107F40 holds two consecutive per-tier tables of this many entries each. */
enum { ATTACK_BOOST_TABLE_SIZE = 4 };

/* Returns the AI's attack boost for the object's difficulty tier. */
u32 get_attack_boost_value(u32 battleObject) {
    u32 boost = call_sub_800FE28_ai_getAttackBoostValue(byte_8107F40, battleObject);

    /* Look up the second attack parameter, keeping the first as the boost. */
    call_sub_800FE28_ai_getAttackBoostValue(&byte_8107F40[ATTACK_BOOST_TABLE_SIZE], battleObject);
    return boost;
}

Next ai_getAttackBoostValue(void) {
    R0 = get_attack_boost_value(R5);
    RETURN_TO_CALLER();
}

/* ── ai_getDifficultyTierByte_8107F48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8107F48(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 get_object_table_value(BattleObject *object) {
    return call_sub_800FE28_sub_8107F48(dword_8107F58, object);
}

Next ai_getDifficultyTierByte_8107F48(void) {
    R0 = get_object_table_value(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierBytePair_8107F5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8107F5C(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

enum { AI_TIER_TABLE_SIZE = 4 };

/* Look up both values for the enemy's AI difficulty tier. */
BattleValuePair get_battle_values(BattleObject *battleObject) {
    BattleValuePair values;
    values.first = call_sub_800FE28_sub_8107F5C(byte_8107F78, battleObject);
    values.second = call_sub_800FE28_sub_8107F5C(&byte_8107F78[AI_TIER_TABLE_SIZE], battleObject);
    return values;
}

Next ai_getTierBytePair_8107F5C(void) {
    BattleValuePair values = get_battle_values(G(BattleObject, R5));
    R0 = values.first;
    R1 = values.second;
    RETURN_TO_CALLER();
}

/* ── ai_getAttackDurationByTier ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers).
 * The table is passed as its ROM address and converted to a pointer here. */
static inline u32 call_sub_800FE28_ai_getAttackDurationByTier(u8 *tierTableAddress, BattleObject *tier_source) {
    return read_ai_tier_byte((const u8 *)tierTableAddress, tier_source);
}

/* Look up the attack duration for the enemy's difficulty tier.
 * The per-tier duration table is ROM data at A_dword_8107F90. bn6f_structs.h has no
 * struct or typed global for it, so only its address is passed; no type is invented. */
u32 get_attack_duration_by_tier(BattleObject *difficulty_tier) {
    return call_sub_800FE28_ai_getAttackDurationByTier(dword_8107F90, difficulty_tier);
}

Next ai_getAttackDurationByTier(void) {
    R0 = get_attack_duration_by_tier(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierBytePair_8107F94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8107F94(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

enum { AI_TIER_TABLE_SIZE_sub_8107F94 = 4 };

/* Read the enemy's difficulty tier from both adjacent byte tables. */
u32 lookup_object_values(BattleObject *object, u32 *second) {
    u32 first = call_sub_800FE28_sub_8107F94(off_8107FB0, object);
    *second = call_sub_800FE28_sub_8107F94(&off_8107FB0[AI_TIER_TABLE_SIZE_sub_8107F94], object);
    return first;
}

Next ai_getTierBytePair_8107F94(void) {
    u32 second;
    R0 = lookup_object_values(G(BattleObject, R5), &second);
    R1 = second;
    RETURN_TO_CALLER();
}

/* ── ai_getTierByte_8107FB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8107FB8(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Return the byte for the enemy's AI difficulty tier from the table at dword_8107FC8,
 * whose four entries are all 0x1E. */
u32 run_with_1e_pattern(BattleObject *battle_object) {
    return call_sub_800FE28_sub_8107FB8(dword_8107FC8, battle_object);
}

/* ai_getTierByte_8107FB8(r5 = battle object) -> r0 */
Next ai_getTierByte_8107FB8(void) {
    R0 = run_with_1e_pattern(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierByte14_8107FCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8107FCC(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Passes the fill pattern 0x14141414 (via its address in ROM) and the caller's r5 to
 * ai_getTableByteByDifficultyTier_800FE28, and returns whatever ai_getTableByteByDifficultyTier_800FE28 returns in r0. The original saves lr,
 * makes the call, and restores pc, so this is a plain pass-through. */
u32 dispatch_fill_pattern(BattleObject *arg) {
    return call_sub_800FE28_sub_8107FCC(dword_8107FDC, arg);
}

/* ai_getTierByte14_8107FCC(r5 = arg, lr = return address) -> r0 */
Next ai_getTierByte14_8107FCC(void) {
    R0 = dispatch_fill_pattern(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_rollAttackTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_rollAttackTimer(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Picks the AI's attack timer value: the entry of the byte table at byte_8107FF0
 * (four 0x50 bytes) for the enemy AI difficulty tier of the given battle object. */
u32 roll_attack_timer(BattleObject *battleObject) {
    return call_sub_800FE28_ai_rollAttackTimer(byte_8107FF0, battleObject);
}

/* ai_rollAttackTimer(r5 = battle object) -> r0 */
Next ai_rollAttackTimer(void) {
    R0 = roll_attack_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_attackRandomFreePanel ── */
enum {
    RANDOM_PANEL_ATTACK_ACTION = 9 /* action started on the attacker for this attack */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 pick_attack_value(BattleObject *object);
/* generated wrapper: ai_pickAttackValue calls its typed function pick_attack_value directly (C values, no guest registers) */
static inline u32 call_ai_pickAttackValue(BattleObject *object) {
    return pick_attack_value(object);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_ai_attackRandomFreePanel(u32 alliance) {
    return find_player_actor(alliance).actor;
}

void start_attack4(u32 action, u32 object);
/* generated wrapper: object_setAttack4 calls its typed function start_attack4 directly (C values, no guest registers) */
static inline void call_object_setAttack4_ai_attackRandomFreePanel(u32 action, u32 object) {
    start_attack4(action, object);
}

/* Target the opposing player and choose a random free panel nearby. */
void start_random_free_panel_attack(BattleObject *attacker, AIAttackVars *attackVars) {
    attackVars->PanelChooseCallback = A_object_findRandomFreeNearbyPanel + 1;

    u32 duration = call_ai_pickAttackValue(attacker);
    attackVars->AttackDuration = duration;

    u32 opposingAlliance = attacker->Alliance ^ 1u;
    BattleObject *target = call_battle_findPlayer_ai_attackRandomFreePanel(opposingAlliance);
    attackVars->TargetObjectPtr = target;

    call_object_setAttack4_ai_attackRandomFreePanel(RANDOM_PANEL_ATTACK_ACTION, (uintptr_t)attacker);
}

Next ai_attackRandomFreePanel(void) {
    u32 savedR4 = R4;
    start_random_free_panel_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_aiInitAttack0 ── */
enum {
    ATTACK0_ACTION_STATE = 0xA /* action state the enemy enters to perform attack 0 */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
/* generated wrapper: battle_getAiDifficultyTier_800FE36 calls its typed function get_ai_difficulty_tier directly (C values, no guest registers) */
static inline u32 call_battle_getAiDifficultyTier_800FE36_battle_aiInitAttack0(BattleObject *battleObject) {
    return get_ai_difficulty_tier(battleObject, 0).tier;
}

u32 load_attack_params(u32 attackIndex, BattleObject *battleObject);
/* generated wrapper: ai_loadAttackParams calls its typed function load_attack_params directly (C values, no guest registers) */
static inline void call_ai_loadAttackParams_battle_aiInitAttack0(u32 attackIndex, BattleObject *battleObject) {
    load_attack_params(attackIndex, battleObject);
}

u32 get_attack0_duration(BattleObject *battleObject);
/* generated wrapper: ai_getAttack0DurationFromData calls its typed function get_attack0_duration directly (C values, no guest registers) */
static inline u32 call_ai_getAttack0DurationFromData(BattleObject *battleObject) {
    return get_attack0_duration(battleObject);
}

u32 load_attack0_data(BattleObject *battleObject);
/* generated wrapper: battle_aiLoadAttack0Data calls its typed function load_attack0_data directly (C values, no guest registers) */
static inline u32 call_battle_aiLoadAttack0Data(BattleObject *battleObject) {
    return load_attack0_data(battleObject);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_battle_aiInitAttack0(u32 alliance) {
    return find_player_actor(alliance).actor;
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_battle_aiInitAttack0(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

/* Initialize attack 0 and target the player on the opposing side. */
void init_attack0(BattleObject *attacker, AIAttackVars *attackVars) {
    u32 difficulty = call_battle_getAiDifficultyTier_800FE36_battle_aiInitAttack0(attacker);
    attackVars->AttackVariant = difficulty;
    attackVars->HitElementFlags = AI_ATTACK_INIT_BEAST_POWER_SETUP;

    call_ai_loadAttackParams_battle_aiInitAttack0(0, attacker);

    u32 duration = call_ai_getAttack0DurationFromData(attacker);
    attackVars->AttackDuration = duration;

    u32 boost = call_battle_aiLoadAttack0Data(attacker);
    attackVars->AttackBoost2 = boost;

    u32 opposingAlliance = attacker->Alliance ^ 1;
    BattleObject *target = call_battle_findPlayer_battle_aiInitAttack0(opposingAlliance);
    attackVars->TargetObjectPtr = target;

    call_object_setAttack0_battle_aiInitAttack0(ATTACK0_ACTION_STATE, attacker);
}

Next battle_aiInitAttack0(void) {
    init_attack0(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_initAttack0B_8108046 ── */
u32 pick_attack_duration(u32 battleObject);
u32 get_attack_boost_value(u32 battleObject);
u32 set_attack_zero(u32 attack, BattleObject *object);
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 load_attack_params(u32 attackIndex, BattleObject *battleObject);

enum {
    ATTACK_0B_ACTION = 0xB, /* action state entered for this attack */
};

/* Initialize attack 0xB using the AI's difficulty tier and attack parameters. */
void setup_attack_0b(BattleObject *battleObject, AIAttackVars *attackVars) {
    u32 object = (uintptr_t)battleObject;

    /* Only the tier is used, so the difficulty value the lookup passes through is given as 0. */
    AiTierResult tierResult = get_ai_difficulty_tier(battleObject, 0);
    attackVars->AttackVariant = tierResult.tier;
    attackVars->HitElementFlags = AI_ATTACK_INIT_AI_SETUP;

    load_attack_params(1, battleObject);

    u32 duration = pick_attack_duration(object);
    attackVars->AttackDuration = duration;

    /* The boost also determines the initial timer or cycle count. */
    u32 boost = get_attack_boost_value(object);
    attackVars->AttackBoost2 = boost;
    attackVars->TimerOrCycles = boost;

    set_attack_zero(ATTACK_0B_ACTION, battleObject);
}

void init_attack_0b(BattleObject *object, AIAttackVars *attackVars) {
    setup_attack_0b(object, attackVars);
}

Next ai_initAttack0B_8108046(void) {
    setup_attack_0b(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_initAttackState ── */
u32 get_object_table_value(BattleObject *object);
/* generated wrapper: ai_getDifficultyTierByte_8107F48 calls its typed function get_object_table_value directly (C values, no guest registers) */
static inline u32 call_sub_8107F48(BattleObject *object) {
    return get_object_table_value(object);
}

BattleValuePair get_battle_values(BattleObject *battleObject);
typedef struct {
    u32 first;
    u32 second;
} call_sub_8107F5C_result;
/* generated wrapper: ai_getTierBytePair_8107F5C calls its typed function get_battle_values directly (C values, no guest registers) */
static inline call_sub_8107F5C_result call_sub_8107F5C(BattleObject *battleObject) {
    BattleValuePair result = get_battle_values(battleObject);
    return (call_sub_8107F5C_result){result.first, result.second};
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_ai_initAttackState(u32 alliance) {
    return find_player_actor(alliance).actor;
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_ai_initAttackState(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 load_attack_params(u32 attackIndex, BattleObject *battleObject);

enum {
    INIT_ATTACK_PARAMS_INDEX = 2, /* enemy attack whose parameters are loaded here */
    INIT_ATTACK_ACTION = 0xC      /* action state the attacker is put into */
};

/* Fill in the enemy's attack variables, target the opposing player and start the attack. */
void set_up_attack_state(BattleObject *attacker, AIAttackVars *attackVars) {
    /* Only the tier is used, so no incoming difficulty value is needed. */
    AiTierResult tierResult = get_ai_difficulty_tier(attacker, 0);
    attackVars->AttackVariant = tierResult.tier;
    attackVars->HitElementFlags = 0;

    load_attack_params(INIT_ATTACK_PARAMS_INDEX, attacker);
    attackVars->PanelChooseCallback = A_battle_checkPanelBehindObject + 1;

    u32 duration = call_sub_8107F48(attacker);
    attackVars->AttackDuration = duration;

    call_sub_8107F5C_result params = call_sub_8107F5C(attacker);
    attackVars->AttackBoost2 = params.first;
    attackVars->TimerOrCycles = params.second;

    /* Target the opposing player and start the attack. */
    u32 opposingAlliance = attacker->Alliance ^ 1;
    BattleObject *target = call_battle_findPlayer_ai_initAttackState(opposingAlliance);
    attackVars->TargetObjectPtr = target;

    call_object_setAttack0_ai_initAttackState(INIT_ATTACK_ACTION, attacker);
}

void init_attack_state_ai_initAttackState(BattleObject *attacker, AIAttackVars *attackVars) {
    set_up_attack_state(attacker, attackVars);
}

Next ai_initAttackState(void) {
    u32 savedR4 = R4;
    set_up_attack_state(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── ai_initTargetedPanelAttack_81080A6 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 load_attack_params(u32 attackIndex, BattleObject *battleObject);
u32 get_difficulty_param_pair(u32 difficulty, BattleObject *battleObject);
u32 get_attack_duration_by_tier(BattleObject *enemy);
u32 lookup_object_values(BattleObject *object, u32 *second);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    TARGETED_PANEL_ATTACK_PARAMS = 3,    /* enemy attack whose parameters are loaded */
    TARGETED_PANEL_DIFFICULTY_INDEX = 4, /* difficulty index of the packed parameter pair */
    TARGETED_PANEL_ATTACK_ACTION = 0xD   /* action state that runs the attack */
};

/* Fill in the attack variables of an enemy attack aimed at the opposing player, then start the attack. */
void setup_targeted_panel_attack(BattleObject *attacker, AIAttackVars *attackVars) {
    /* Only the tier is used here, so no incoming difficulty needs to be carried through. */
    attackVars->AttackVariant = get_ai_difficulty_tier(attacker, 0).tier;
    attackVars->HitElementFlags = 0;

    load_attack_params(TARGETED_PANEL_ATTACK_PARAMS, attacker);
    attackVars->ScratchVarWord = get_difficulty_param_pair(TARGETED_PANEL_DIFFICULTY_INDEX, attacker);

    /* Choose the panel behind the target. */
    attackVars->PanelChooseCallback = A_battle_checkPanelBehindObject + 1;

    attackVars->AttackDuration = get_attack_duration_by_tier(attacker);

    u32 timerOrCycles;
    attackVars->AttackBoost2 = lookup_object_values(attacker, &timerOrCycles);
    attackVars->TimerOrCycles = timerOrCycles;

    /* Target the opposing player and start the attack. */
    attackVars->TargetObjectPtr = find_player_actor(attacker->Alliance ^ 1u).actor;

    set_attack_zero(TARGETED_PANEL_ATTACK_ACTION, attacker);
}

void init_targeted_panel_attack(BattleObject *attacker, AIAttackVars *attackVars) {
    setup_targeted_panel_attack(attacker, attackVars);
}

Next ai_initTargetedPanelAttack_81080A6(void) {
    u32 savedR4 = R4;
    setup_targeted_panel_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── ai_initAttack0E_81080E6 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 load_attack_params(u32 attackIndex, BattleObject *battleObject);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

u32 run_with_1e_pattern(BattleObject *r5);
/* generated wrapper: ai_getTierByte_8107FB8 calls its typed function run_with_1e_pattern directly (C values, no guest registers) */
static inline u32 call_sub_8107FB8(BattleObject *r5) {
    return run_with_1e_pattern(r5);
}

u32 dispatch_fill_pattern(BattleObject *arg);
/* generated wrapper: ai_getTierByte14_8107FCC calls its typed function dispatch_fill_pattern directly (C values, no guest registers) */
static inline u32 call_sub_8107FCC(BattleObject *arg) {
    return dispatch_fill_pattern(arg);
}

u32 roll_attack_timer(BattleObject *r5);
/* generated wrapper: ai_rollAttackTimer calls its typed function roll_attack_timer directly (C values, no guest registers) */
static inline u32 call_ai_rollAttackTimer(BattleObject *r5) {
    return roll_attack_timer(r5);
}

enum {
    AI_ATTACK_INIT_FLAGS = 0x20,                   /* initial HitElementFlags: marks the attack vars as set up */
    ATTACK_PARAMS_INDEX = 5,                       /* enemy AI attack whose parameters are loaded */
    AI_ATTACK_ACTION_ai_initAttack0E_81080E6 = 0xE /* action state the object enters to run this attack */
};

/* Set up the AI attack variables for a battle object: difficulty tier, init flag, attack parameters,
 * the panel-choose callback, the attack duration and boost, the attack timer, the target object (the
 * opposing side's player), and the action. */
static void setup_ai_attack(BattleObject *battleObject, AIAttackVars *attackVars) {
    /* Only the tier is used, so no incoming difficulty value is needed. */
    attackVars->AttackVariant = get_ai_difficulty_tier(battleObject, 0).tier;
    attackVars->HitElementFlags = AI_ATTACK_INIT_FLAGS;

    load_attack_params(ATTACK_PARAMS_INDEX, battleObject);

    /* Panel-choose callback is the Thumb entry point of ai_findTargetRowFilteredByPanel. */
    attackVars->PanelChooseCallback = A_ai_findTargetRowFilteredByPanel + 1;

    /* Timing and boost values. */
    attackVars->AttackDuration = call_sub_8107FB8(battleObject);
    attackVars->AttackBoost2 = call_sub_8107FCC(battleObject);
    attackVars->TimerOrCycles = call_ai_rollAttackTimer(battleObject);

    /* Target the player on the opposing side (alliance is inverted). */
    attackVars->TargetObjectPtr = find_player_actor(battleObject->Alliance ^ 1).actor;

    set_attack_zero(AI_ATTACK_ACTION_ai_initAttack0E_81080E6, battleObject);
}

void init_ai_attack_vars_sub_81080E6(BattleObject *battleObject, AIAttackVars *attackVars) {
    setup_ai_attack(battleObject, attackVars);
}

/* ai_initAttack0E_81080E6: r5 = battle object, r7 = AI attack vars. */
Next ai_initAttack0E_81080E6(void) {
    setup_ai_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_loadAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_ai_loadAttackParams(u32 table,
                                                                                   BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { ATTACK_PARAM_ROW_BYTES = 8 };

/* Load the version-specific damage and extra damage for this attack. */
u32 load_attack_params(u32 attackIndex, BattleObject *battleObject) {
    u32 offset = attackIndex * ATTACK_PARAM_ROW_BYTES;
    u32 damage =
        call_battle_aiGetVersionedTableEntry_800FE12_ai_loadAttackParams(A_byte_8108190 + offset, battleObject);
    u32 extraDamage =
        call_battle_aiGetVersionedTableEntry_800FE12_ai_loadAttackParams(A_byte_81081D8 + offset, battleObject);

    AIAttackVars *attackVars = (AIAttackVars *)battleObject->AIDataPtr->AttackVars;
    attackVars->DamageAndExtraDamage = damage | (extraDamage << 16);
    return (uintptr_t)attackVars;
}

Next ai_loadAttackParams(void) {
    load_attack_params(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiGetDifficultyParamPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_battle_aiGetDifficultyParamPair(
    u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

/* Each difficulty row contains four version-specific 16-bit values. */
enum { AI_DIFFICULTY_ROW_BYTES = 8 };

u32 get_difficulty_param_pair(u32 difficulty, BattleObject *battleObject) {
    u32 rowOffset = difficulty * AI_DIFFICULTY_ROW_BYTES;
    u32 lowParam = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiGetDifficultyParamPair(
        A_byte_8108190 + rowOffset, battleObject);
    u32 highParam = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiGetDifficultyParamPair(
        A_byte_81081D8 + rowOffset, battleObject);

    return lowParam | (highParam << 16);
}

Next battle_aiGetDifficultyParamPair(void) {
    R0 = get_difficulty_param_pair(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchTargetStepTimerPhase_810821C ── */
/* the handlers of off_8108230 (typed functions, called directly) */
void attack_choose_target_panel(BattleObject *object, AIAttackVars *attack);
CollisionPanelsResult attack_step_forward(BattleObject *object, AIAttackVars *attackVars);
ExitAttackResult tick_attack_timer_advance_or_exit(BattleObject *object, AIAttackVars *attack, u32 data_address);
/* Selectors of off_8108230 (a byte offset; the ROM words, in order: 0x0810823d, 0x08108299, 0x081082c5). */
enum {
    RUN_AI_ATTACK_CHOOSE_TARGET_PANEL = 0,
    RUN_AI_ATTACK_STEP_FORWARD = 4,
    RUN_AI_ATTACK_TICK_TIMER_ADVANCE_OR_EXIT_81082C4 = 8,
};

/* AttackStep holds the byte offset of the current attack phase. */
static void update_ai_attack_sub_810821C(AIAttackVars *attackVars, BattleObject *object) {
    u8 phase = attackVars->AttackStep;
    switch (phase) {
    case RUN_AI_ATTACK_CHOOSE_TARGET_PANEL:
        attack_choose_target_panel(object, attackVars);
        break;
    case RUN_AI_ATTACK_STEP_FORWARD:
        attack_step_forward(object, attackVars);
        break;
    case RUN_AI_ATTACK_TICK_TIMER_ADVANCE_OR_EXIT_81082C4:
        tick_attack_timer_advance_or_exit(object, attackVars, 0);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf706b500) */
        break;
    }
}

Next aiAttack_dispatchTargetStepTimerPhase_810821C(void) {
    u32 attackVars = R7;
    u32 returnAddress = LR;
    update_ai_attack_sub_810821C(G(AIAttackVars, attackVars), G(BattleObject, R5));
    R7 = attackVars;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── ai_attackChooseTargetPanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Reserve the panel that the attack's panel chooser picks and start moving there; without one, the attack ends. */
void attack_choose_target_panel(BattleObject *object, AIAttackVars *attack) {
    if (object_can_move(object)) {
        const Rec_byte_8108288 *panelFlags = &byte_8108288[object->Alliance];
        AiPanelPosition panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback,
                                                       panelFlags->unk_00, panelFlags->unk_04, object, attack);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object->CurAnim = CUR_ANIM_DESPAWN;
            attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
            attack->StepAndInitFlag = AI_ATTACK_STEP_START;
            return;
        }
    }
    /* The object cannot move or no panel fits: leave the attack state. */
    attack->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

Next ai_attackChooseTargetPanel(void) {
    attack_choose_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepForward ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackStepForward(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackStepForward(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

CollisionPanelsResult attack_step_forward(BattleObject *object, AIAttackVars *attackVars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0) {
        return panels;
    }

    /* Move onto the reserved panel and update collision coverage. */
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 panelX = object->FuturePanelX;
    u8 panelY = object->FuturePanelY;
    object->PanelX = panelX;
    object->PanelY = panelY;

    call_object_removePanelReserve_ai_attackStepForward(panelX, panelY, (uintptr_t)object);
    call_object_setCoordinatesFromPanels_ai_attackStepForward(object);
    panels = update_collision_panels_object_updateCollisionPanels(object);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    return panels;
}

Next ai_attackStepForward(void) {
    CollisionPanelsResult panels = attack_step_forward(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickTimerAdvanceOrExit_81082C4 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define WORD_ALL_ONES_aiAttack_tickTimerAdvanceOrExit_81082C4 0xFFFFFFFF /* a word with every bit set */

enum {
    ATTACK_START_CLEARED_FLAGS = 0x40 /* object flag dropped when the movement phase starts */
};

/* Tick the attack step timer. When it runs out, the first phase starts the movement phase;
 * the later phase ends the attack.
 * The result is that of the attack's exit. When the attack does not exit, it carries the address
 * of the data last used by a callee (else the one passed in) and keeps the caller's other value. */
ExitAttackResult tick_attack_timer_advance_or_exit(BattleObject *object, AIAttackVars *attack, u32 data_address) {
    /* data address, carry, keep mask (keep all), object flags, AI data */
    ExitAttackResult unchanged = {data_address, 0, WORD_ALL_ONES_aiAttack_tickTimerAdvanceOrExit_81082C4, 0, 0};
    u8 phase = attack->StepInitialized;
    s32 remaining = attack->StepTimer - 1;

    attack->StepTimer = remaining;
    if (remaining > 0) {
        return unchanged;
    }

    if (phase != 0) {
        return exit_attack_state_object_exitAttackState(object);
    }

    /* Start the movement phase for the configured attack duration. */
    object->CurAnim = 0;
    clear_object_flags(ATTACK_START_CLEARED_FLAGS, object);
    ExitAttackResult started = {
        (uintptr_t)object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object).collisionData, 0,
        WORD_ALL_ONES_aiAttack_tickTimerAdvanceOrExit_81082C4, 0, 0};

    u16 duration = attack->AttackDuration;
    attack->StepTimer = duration;
    attack->StepInitialized = AI_STEP_INITIALIZED;
    return started;
}

Next aiAttack_tickTimerAdvanceOrExit_81082C4(void) {
    ExitAttackResult result = tick_attack_timer_advance_or_exit(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchVolleyState_81082FE ── */
void pick_targets_and_warn_panels_tick(BattleObject *attacker, AIAttackVars *attack);
PanelSpawnResult_sub_80CE6E6 step_volley_attack(u32 previousValue, u32 spawnArg, BattleObject *object,
                                                AIAttackVars *attack);
ExitAttackResult update_attack_wait(BattleObject *object, AIAttackVars *attackVars, ExitAttackResult stillWaiting);

/* Byte offsets of the volley attack's states in its handler table. */
enum { VOLLEY_STATE_PICK_TARGETS = 0, VOLLEY_STATE_STEP_VOLLEY = 4, VOLLEY_STATE_WAIT = 8 };

/* All-ones keep mask: the wait update starts out leaving the object flags and AI data values as they are. */
#define WAIT_KEEP_ALL 0xFFFFFFFF

/* Run the current state of the volley attack: pick targets and warn their panels,
 * fire the volleys, or wait out the attack. The attack state is a byte offset into
 * the handler table. */
static void update_volley_attack(BattleObject *attacker, AIAttackVars *attackVars, u32 scratch) {
    u32 stateOffset = attackVars->AttackStep;
    u32 handler = off_8108310[stateOffset / sizeof(*off_8108310)];

    switch (stateOffset) {
    case VOLLEY_STATE_PICK_TARGETS:
        pick_targets_and_warn_panels_tick(attacker, attackVars);
        break;
    case VOLLEY_STATE_STEP_VOLLEY:
        step_volley_attack(handler, scratch, attacker, attackVars);
        break;
    case VOLLEY_STATE_WAIT: {
        ExitAttackResult stillWaiting = {handler, 0, WAIT_KEEP_ALL, 0, 0};
        update_attack_wait(attacker, attackVars, stillWaiting);
        break;
    }
    default: /* past the three-entry table: not a valid attack state */
        break;
    }
}

Next aiAttack_dispatchVolleyState_81082FE(void) {
    u32 attackVars = R7;
    u32 returnAddress = LR;
    update_volley_attack(G(BattleObject, R5), G(AIAttackVars, attackVars), R3);
    R7 = attackVars;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickTargetsAndWarnPanelsTick_810831C ── */
u32 highlight_occupied_panels(u8 *object);
void pick_attack_panel_targets(BattleObject *attacker, AIAttackVars *attack);

enum {
    WARNING_FLASH_OFF_BIT = 4 /* panels are highlighted while this bit of the tick count is clear */
};

/* First tick: pick the target panels and start the warning timer. Later ticks: flash those panels until the timer
 * ends, then start the next attack step. */
void pick_targets_and_warn_panels_tick(BattleObject *attacker, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        pick_attack_panel_targets(attacker, attack);
        attack->StepTimer = attack->AttackBoost2;
        attack->ChargeCycles = 0;
        return;
    }
    u32 cycles = attack->ChargeCycles + 1;
    attack->ChargeCycles = cycles;
    if ((cycles & WARNING_FLASH_OFF_BIT) == 0) {
        highlight_occupied_panels((u8 *)attack);
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
}

/* aiAttack_pickTargetsAndWarnPanelsTick_810831C(r5 = battle object, r7 = attack vars) */
Next aiAttack_pickTargetsAndWarnPanelsTick_810831C(void) {
    pick_targets_and_warn_panels_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_stepVolleyAttack ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
PanelSpawnResult_sub_80CE6E6 spawn_attack_panel_object(u32 shot, u32 spawnArg, BattleObject *source,
                                                       AIAttackVars *attackVars);

PanelSpawnResult_sub_80CE6E6 step_volley_attack(u32 previousValue, u32 spawnArg, BattleObject *object,
                                                AIAttackVars *attack) {
    enum { VOLLEY_ANIM = 0xC, VOLLEY_COUNTER_TIME = 12, VOLLEY_SHOTS = 3, SHOT_INTERVAL = 5, VOLLEY_DURATION = 30 };

    /* Passed through unchanged unless a callee replaces them. */
    PanelSpawnResult_sub_80CE6E6 result = {previousValue, spawnArg, (uintptr_t)object};

    if (attack->StepInitialized == 0) {
        /* Start the volley animation and open the counter window. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = VOLLEY_ANIM;
        CounterResult counter = set_counter_time(VOLLEY_COUNTER_TIME, object, spawnArg);

        attack->TimerOrCycles = 0;
        attack->ChargeCycles = SHOT_INTERVAL;
        attack->StepTimer = VOLLEY_DURATION;
        return (PanelSpawnResult_sub_80CE6E6){counter.actor_type_or_mask, counter.collision_address, (uintptr_t)object};
    }

    /* Fire three shots at five-frame intervals. */
    if (attack->TimerOrCycles < VOLLEY_SHOTS) {
        s32 charge = attack->ChargeCycles - 1;
        attack->ChargeCycles = charge;

        if (charge <= 0) {
            result = spawn_attack_panel_object(attack->TimerOrCycles, spawnArg, object, attack);

            attack->TimerOrCycles++;
            attack->ChargeCycles = SHOT_INTERVAL;
        }
    }

    /* Advance to the next attack step when the volley ends. */
    s32 timeLeft = attack->StepTimer - 1;
    attack->StepTimer = timeLeft;
    if (timeLeft <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }

    return result;
}

Next ai_stepVolleyAttack(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    PanelSpawnResult_sub_80CE6E6 result = step_volley_attack(R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_attackStateWaitUpdate ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Holds the attacker idle for the attack's duration, then leaves the attack state.
 * Returns what ending the attack reports, or `stillWaiting` while the attack goes on. */
ExitAttackResult update_attack_wait(BattleObject *object, AIAttackVars *attackVars, ExitAttackResult stillWaiting) {
    if (attackVars->StepInitialized == 0) {
        /* Start the wait in the idle animation. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        u16 duration = attackVars->AttackDuration;
        attackVars->StepTimer = duration;
        return stillWaiting;
    }

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining <= 0) {
        return exit_attack_state_object_exitAttackState(object);
    }
    return stillWaiting;
}

Next ai_attackStateWaitUpdate(void) {
    ExitAttackResult stillWaiting = {R1, 0, 0xFFFFFFFF, 0, 0};
    ExitAttackResult result = update_attack_wait(G(BattleObject, R5), G(AIAttackVars, R7), stillWaiting);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchWindupStrikeByElement ── */
void step_delayed_element_attack(AIAttackVars *attackVars);
void update_attack_panel_warning(BattleObject *object, AIAttackVars *attack);
void step_windup_strike_attack(BattleObject *attacker, AIAttackVars *attackVars);
void update_attack_duration(BattleObject *object, AIAttackVars *attackVars);

/* AttackStep holds a byte offset into the attack step table. */
enum { STEP_DELAYED_ELEMENT = 0x0, STEP_PANEL_WARNING = 0x4, STEP_WINDUP_STRIKE = 0x8, STEP_TIMED_DURATION = 0xC };

/* Run the attack step selected by the attack's attack step.
 * The selected step's code address is stored in *stepAddress before the step runs. */
static void dispatch_windup_strike_by_element(BattleObject *object, AIAttackVars *attackVars, u32 *stepAddress) {
    u32 element = attackVars->AttackStep;

    *stepAddress = off_81083D8[element / sizeof(*off_81083D8)];

    switch (element) {
    case STEP_DELAYED_ELEMENT:
        step_delayed_element_attack(attackVars);
        break;
    case STEP_PANEL_WARNING:
        update_attack_panel_warning(object, attackVars);
        break;
    case STEP_WINDUP_STRIKE:
        step_windup_strike_attack(object, attackVars);
        break;
    case STEP_TIMED_DURATION:
        update_attack_duration(object, attackVars);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* The step address is an output in r1 unless the step itself replaces it, so it
 * has to be in place before the step runs. r7 is preserved across the steps. */
Next ai_dispatchWindupStrikeByElement(void) {
    u32 savedR7 = R7;
    dispatch_windup_strike_by_element(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_delayedElementAttackStep ── */
void step_delayed_element_attack(AIAttackVars *attackVars) {
    /* Start the delay in the first frame. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackBoost2;
        return;
    }

    /* Go to the next step when the delay expires. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining <= 0) {
        /* A halfword at the start of the attack variables: it also clears StepInitialized. */
        u16 *nextStep = (u16 *)attackVars;
        *nextStep = AI_ATTACK_STEP_START;
    }
}

Next ai_delayedElementAttackStep(void) {
    step_delayed_element_attack(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_blinkPanelRegionThenAdvance_8108408 ── */
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    BLINK_HIDDEN_PHASE_BIT = 4, /* of ChargeCycles: 4 frames highlighted, 4 frames not */
    WARNING_PANEL_SHAPE_aiAttack_blinkPanelRegionThenAdvance_8108408 =
        0x27 /* panel offset list of the highlighted region */
};

/* One frame of the panel warning: set it up on the first call, then blink the region and count the
 * timer down until the attack moves to its next step. */
static void step_panel_warning(BattleObject *object, AIAttackVars *attack, u32 row_index_or_flip_mode) {
    if (attack->StepInitialized == 0) {
        /* Initialize the warning timer and blink counter. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        attack->StepTimer = attack->TimerOrCycles;
        attack->ChargeCycles = 0;
        return;
    }

    u32 cycles = attack->ChargeCycles + 1;
    attack->ChargeCycles = cycles;

    /* Blink the panel warning every four frames. */
    if ((cycles & BLINK_HIDDEN_PHASE_BIT) == 0) {
        u32 alliance = object->Alliance;
        const Rec_dword_8108450 *origin = &dword_8108450[alliance];
        u32 column = origin->unk_00;
        u32 row = origin->unk_01;
        u32 direction = object->AllianceAndDirectionFlip;
        row_index_or_flip_mode =
            highlight_panel_region(column, row, WARNING_PANEL_SHAPE_aiAttack_blinkPanelRegionThenAdvance_8108408,
                                   direction)
                .row_index_or_flip_mode;
    }

    /* Advance the attack when the warning expires. */
    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
}

void update_attack_panel_warning(BattleObject *object, AIAttackVars *attack) {
    step_panel_warning(object, attack, 0);
}

Next aiAttack_blinkPanelRegionThenAdvance_8108408(void) {
    step_panel_warning(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── ai_stepWindupStrikeAttack ── */
enum {
    WINDUP_STRIKE_ANIM = 0xC,                           /* attacker animation during the windup */
    WINDUP_COUNTER_TIME_ai_stepWindupStrikeAttack = 12, /* frames the attacker can be countered */
    STRIKE_LAUNCH_FRAMES_LEFT = 20,                     /* step timer value at which the strike animation plays */
    STRIKE_EFFECT_PARAM_ai_stepWindupStrikeAttack = 3   /* second effect argument of the strike animation */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline void call_object_setCounterTime_ai_stepWindupStrikeAttack(u32 value, BattleObject *obj) {
    set_counter_time(value, obj, 0);
}

void play_side_variant_anim(BattleObject *battle_object, BattleObject *battle_object_addr, u32 effect_arg_a,
                            u32 effect_arg_b, u32 effect_arg_c);
/* generated wrapper: battle_playSideVariantAnim calls its typed function play_side_variant_anim directly (C values, no guest registers) */
static inline void call_battle_playSideVariantAnim(u32 effect_arg_a, u32 effect_arg_b, BattleObject *r5,
                                                   u32 effect_arg_c) {
    play_side_variant_anim(r5, r5, effect_arg_a, effect_arg_b, effect_arg_c);
}

void step_windup_strike_attack(BattleObject *attacker, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* Start the windup and open the counter window. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attacker->CurAnim = WINDUP_STRIKE_ANIM;
        call_object_setCounterTime_ai_stepWindupStrikeAttack(WINDUP_COUNTER_TIME_ai_stepWindupStrikeAttack, attacker);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        return;
    }

    s32 framesLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = framesLeft;

    if (framesLeft == STRIKE_LAUNCH_FRAMES_LEFT) {
        /* Play the strike animation ten frames into the windup. */
        u8 initFlag = attackVars->HitElementFlags;
        u32 damage = attackVars->DamageAndExtraDamage;
        call_battle_playSideVariantAnim(initFlag, STRIKE_EFFECT_PARAM_ai_stepWindupStrikeAttack, attacker, damage);
    } else if (framesLeft <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }
}

Next ai_stepWindupStrikeAttack(void) {
    u32 savedR4 = R4, savedR6 = R6;
    step_windup_strike_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepDurationStartExit ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* keep_mask value that leaves the caller's other values as they were */
#define KEEP_ALL_VALUES 0xFFFFFFFF

/* Start the attack duration timer on the first tick, then count it down and exit the attack when it expires.
 * Returns what leaving the attack hands back; while the attack goes on, the passed value is kept as it is. */
static ExitAttackResult tick_attack_duration_ai_attackStepDurationStartExit(BattleObject *object,
                                                                            AIAttackVars *attackVars, u32 kept_value) {
    /* carried value, no carry, keep the other values, nothing to add to them */
    ExitAttackResult still_attacking = {kept_value, 0, KEEP_ALL_VALUES, 0, 0};

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attackVars->StepTimer = attackVars->AttackDuration;
        return still_attacking;
    }

    /* Test the countdown before truncating it to 16 bits. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining <= 0) {
        return exit_attack_state_object_exitAttackState(object);
    }
    return still_attacking;
}

/* Tick the attack duration for callers that need nothing back. */
void update_attack_duration(BattleObject *object, AIAttackVars *attackVars) {
    tick_attack_duration_ai_attackStepDurationStartExit(object, attackVars, 0);
}

Next ai_attackStepDurationStartExit(void) {
    ExitAttackResult result =
        tick_attack_duration_ai_attackStepDurationStartExit(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_tickAttackStepByHitElement_81084C0 ── */
/* the handlers of off_81084D4 (typed functions, called directly) */
void choose_move_panel_and_reserve(BattleObject *object, AIAttackVars *attack);
CollisionPanelsResult sweep_move_step(BattleObject *object, AIAttackVars *attackVars);
u32 update_ai_attack_timer(BattleObject *object, AIAttackVars *attackVars, u32 collisionAddress);
void sweep_set_element(AIAttackVars *attackVars);
void charge_front_panel_attack_step(BattleObject *object, AIAttackVars *attackVars);
void attack_wood_step(BattleObject *attacker, AIAttackVars *attackVars, u32 previousCollisionAddress);
void update_attack_charge_telegraph(BattleObject *object, AIAttackVars *attackVars, u32 row_index_or_flip_mode);
void update_attack_windup_ai_attackWindupSpawnHitRegion_8108688(BattleObject *object, AIAttackVars *attack,
                                                                u32 *callResult, u32 *collisionAddress);
void tick_delayed_hit(AIAttackVars *attack);
ExitAttackResult attack_move_to_target_step(BattleObject *object, AIAttackVars *attackVars, u32 passedThrough,
                                            CollisionPanelsResult *panels);
/* Selectors of off_81084D4 (a byte offset; the ROM words, in order: 0x081084fd, 0x08108559, 0x08108581, 0x081085a3, 0x081085c3, 0x08108603, 0x08108649, 0x08108689, 0x081086dd, 0x081086fd). */
enum {
    RUN_AI_ATTACK_CHOOSE_MOVE_PANEL_AND_RESERVE_81084FC = 0,
    RUN_AI_SWEEP_MOVE_STEP = 4,
    RUN_BATTLE_AI_ATTACK_TIMER_EXPIRE = 8,
    RUN_BATTLE_SWEEP_SET_ELEMENT = 12,
    RUN_AI_CHARGE_FRONT_PANEL_ATTACK_STEP = 16,
    RUN_AI_ATTACK_WOOD_STEP = 20,
    RUN_AI_ATTACK_CHARGE_TELEGRAPH = 24,
    RUN_AI_ATTACK_WINDUP_SPAWN_HIT_REGION_8108688 = 28,
    RUN_AI_ATTACK_DELAYED_HIT_TICK = 32,
    RUN_AI_ATTACK_MOVE_TO_TARGET_STEP = 36,
};

static void tick_attack_step_by_attack_step(AIAttackVars *attackVars, BattleObject *object) {
    /* AttackStep holds a byte offset into the attackVars step table. */
    u32 stepOffset = attackVars->AttackStep;
    switch (stepOffset) {
    case RUN_AI_ATTACK_CHOOSE_MOVE_PANEL_AND_RESERVE_81084FC:
        choose_move_panel_and_reserve(object, attackVars);
        break;
    case RUN_AI_SWEEP_MOVE_STEP:
        sweep_move_step(object, attackVars);
        break;
    case RUN_BATTLE_AI_ATTACK_TIMER_EXPIRE:
        update_ai_attack_timer(object, attackVars, 0);
        break;
    case RUN_BATTLE_SWEEP_SET_ELEMENT:
        sweep_set_element(attackVars);
        break;
    case RUN_AI_CHARGE_FRONT_PANEL_ATTACK_STEP:
        charge_front_panel_attack_step(object, attackVars);
        break;
    case RUN_AI_ATTACK_WOOD_STEP:
        attack_wood_step(object, attackVars, 0);
        break;
    case RUN_AI_ATTACK_CHARGE_TELEGRAPH:
        update_attack_charge_telegraph(object, attackVars, 0);
        break;
    case RUN_AI_ATTACK_WINDUP_SPAWN_HIT_REGION_8108688: {
        u32 callResult = 0;
        u32 collisionAddress = 0;
        update_attack_windup_ai_attackWindupSpawnHitRegion_8108688(object, attackVars, &callResult, &collisionAddress);
        break;
    }
    case RUN_AI_ATTACK_DELAYED_HIT_TICK:
        tick_delayed_hit(attackVars);
        break;
    case RUN_AI_ATTACK_MOVE_TO_TARGET_STEP: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        attack_move_to_target_step(object, attackVars, 0, &panels);
        break;
    }
    default: /* out of domain: byte offset 40 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf706b500) */
        break;
    }
}

Next ai_tickAttackStepByHitElement_81084C0(void) {
    u32 saved_r5 = R5, saved_r4 = R4;
    u32 attackVars = R7;
    tick_attack_step_by_attack_step(G(AIAttackVars, attackVars), G(BattleObject, R5));
    R7 = attackVars;
    R5 = saved_r5; /* a handler may work on another object; the caller goes on with its own */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_chooseMovePanelAndReserve_81084FC ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Let the panel chooser pick a panel, reserve it and start the move; without one, the attack ends. */
void choose_move_panel_and_reserve(BattleObject *object, AIAttackVars *attack) {
    AiPanelPosition panel = {0, 0};

    if (object_can_move(object)) {
        panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback, dword_8108550,
                                       dword_8108554, object, attack);
    }
    if (panel.x == 0) {
        attack->AttackSucceeded = 0;
        exit_attack_state_object_exitAttackState(object);
        return;
    }

    /* Hold both the panel it goes to and the one it stands on during the move. */
    attack->TargetPanelX = panel.x;
    attack->TargetPanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object->FuturePanelX = object->PanelX;
    object->FuturePanelY = object->PanelY;
    reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    object->CurAnim = CUR_ANIM_DESPAWN;
    attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack->AttackSucceeded = 1;
    attack->StepAndInitFlag = AI_ATTACK_STEP_START;
}

Next aiAttack_chooseMovePanelAndReserve_81084FC(void) {
    choose_move_panel_and_reserve(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_sweepMoveStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_sweepMoveStep(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

CollisionPanelsResult sweep_move_step(BattleObject *object, AIAttackVars *attackVars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0) {
        return panels;
    }

    /* Move to the target panel and update collision coverage. */
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 targetX = attackVars->TargetPanelX;
    u8 targetY = attackVars->TargetPanelY;
    object->PanelX = targetX;
    object->PanelY = targetY;
    call_object_setCoordinatesFromPanels_ai_sweepMoveStep(object);
    panels = update_collision_panels_object_updateCollisionPanels(object);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    return panels;
}

Next ai_sweepMoveStep(void) {
    CollisionPanelsResult panels = sweep_move_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackTimerExpire ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    ATTACK_EXPIRE_CLEARED_OBJECT_FLAGS = 0x40 /* object flag dropped when the attack step runs out */
};

/* Count down the attack step and restore movement when it expires.
 * Returns the attacker's collision data address once expired, else the passed value unchanged. */
u32 update_ai_attack_timer(BattleObject *object, AIAttackVars *attackVars, u32 collisionAddress) {
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return collisionAddress;
    }

    object->CurAnim = 0;
    clear_object_flags(ATTACK_EXPIRE_CLEARED_OBJECT_FLAGS, object);
    SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    return (uintptr_t)moving.collisionData;
}

Next battle_aiAttackTimerExpire(void) {
    R1 = update_ai_attack_timer(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── battle_sweepSetElement ── */
/* Sweep attack phases and timing. The hit phase value is not AI_ATTACK_STEP_MOVE:
 * that constant means the move phase, and this write switches the sweep into its hit phase. */
#define SWEEP_HIT_PHASE 0x10
/* Not AI_ATTACK_STEP_TIMER_INTRO_WAIT: this is the delay before the attack step is applied, not an intro. */
#define SWEEP_HIT_DELAY_TICKS 10

/* Initialize the sweep's attack element, then set its attack step after 10 ticks. */
void sweep_set_element(AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = SWEEP_HIT_DELAY_TICKS;
        return;
    }

    s32 ticksLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = ticksLeft;
    if (ticksLeft <= 0) {
        attackVars->AttackStep = SWEEP_HIT_PHASE;
        /* The original stored 16 bits at AttackStep, so the byte after it (StepInitialized) is cleared too. */
        attackVars->StepInitialized = 0;
    }
}

Next battle_sweepSetElement(void) {
    sweep_set_element(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chargeFrontPanelAttackStep ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    TELEGRAPH_BLINK_OFF_BIT = 4, /* cycle counter bit: the highlight is skipped while it is set */
    TELEGRAPH_PANEL_SHAPE = 2,   /* panel shape highlighted ahead of the user */
};

/* Values the step leaves behind for its caller; unchanged unless the panel was highlighted. */

void charge_front_panel_attack_step(BattleObject *object, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* Start charging and load the attack's charge duration. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackBoost2;
        attackVars->ChargeCycles = 0;
        return;
    }

    u32 cycles = attackVars->ChargeCycles + 1;
    attackVars->ChargeCycles = cycles;

    /* Flash the panel ahead for four frames out of every eight. */
    if ((cycles & TELEGRAPH_BLINK_OFF_BIT) == 0) {
        u32 direction = front_direction_of(object).facing_multiplier;
        u32 panelX = object->PanelX + direction;
        u32 panelY = object->PanelY;
        u32 orientation = object->AllianceAndDirectionFlip;

        highlight_panel_region(panelX, panelY, TELEGRAPH_PANEL_SHAPE, orientation);
    }

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;

    if (remaining <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    }
}

Next ai_chargeFrontPanelAttackStep(void) {
    HighlightRegionLeftovers entryValues = {R2, R3};
    charge_front_panel_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackWoodStep ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ai_attackWoodStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void spawn_effect_at_front_panel(u32 effectIndex, BattleObject *object);
void spawn_attack_hit_region(u32 regionIndex, BattleObject *attacker, AIAttackVars *attackVars);

enum {
    WOOD_ATTACK_ANIM_ai_attackWoodStep = 0xC,
    WOOD_ATTACK_COUNTER_TIME = 8,
    WOOD_ATTACK_SOUND = 0x1C5,
    WOOD_ATTACK_HIT_TIMER = 17 /* step timer value at which the hit region appears */
};

/* Per-frame step of an AI boss's Wood attack. */
void attack_wood_step(BattleObject *attacker, AIAttackVars *attackVars, u32 previousCollisionAddress) {
    if (attackVars->StepInitialized == 0) {
        /* Start the Wood attack and open the counter window. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attacker->CurAnim = WOOD_ATTACK_ANIM_ai_attackWoodStep;

        CounterResult counter = set_counter_time(WOOD_ATTACK_COUNTER_TIME, attacker, previousCollisionAddress);
        call_PlaySoundEffect_ai_attackWoodStep(WOOD_ATTACK_SOUND, (uintptr_t)counter.ai_data);
        spawn_effect_at_front_panel(0, attacker);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        return;
    }

    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    if (timer == WOOD_ATTACK_HIT_TIMER) {
        /* Spawn the hit region three frames into the attack. */
        spawn_attack_hit_region(0, attacker, attackVars);
    } else if (timer <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
    }
}

Next ai_attackWoodStep(void) {
    u32 kept_r5 = R5, savedR4 = R4, savedR6 = R6, savedR7 = R7;
    attack_wood_step(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeTelegraph ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    CHARGE_FLASH_OFF_BIT = 4,        /* panels flash while this bit of the charge cycle count is clear */
    TELEGRAPH_PANEL_REGION_SHAPE = 4 /* region shape highlighted ahead of the user */
};

/* Count down the charge of an AI attack, flashing the panels ahead of the user. */
void update_attack_charge_telegraph(BattleObject *object, AIAttackVars *attackVars, u32 row_index_or_flip_mode) {
    if (attackVars->StepInitialized == 0) {
        /* Start the charge and initialize its countdown. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->TimerOrCycles;
        attackVars->ChargeCycles = 0;
        return;
    }

    u32 chargeCycles = attackVars->ChargeCycles + 1;
    attackVars->ChargeCycles = chargeCycles;

    /* Flash the panels ahead for four frames out of every eight. */
    if ((chargeCycles & CHARGE_FLASH_OFF_BIT) == 0) {
        u32 direction = front_direction_of(object).facing_multiplier;
        u32 frontX = object->PanelX + direction;
        u32 panelY = object->PanelY;
        u32 allianceAndFlip = object->AllianceAndDirectionFlip;
        row_index_or_flip_mode = highlight_panel_region(frontX, panelY, TELEGRAPH_PANEL_REGION_SHAPE, allianceAndFlip)
                                     .row_index_or_flip_mode;
    }

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_PANEL_MOVE;
    }
}

Next ai_attackChargeTelegraph(void) {
    update_attack_charge_telegraph(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── ai_attackWindupSpawnHitRegion_8108688 ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void spawn_effect_at_front_panel(u32 effectIndex, BattleObject *object);
u32 invalidate_anim_copy(BattleObject *obj, u32 previous_result);
void spawn_attack_hit_region(u32 regionIndex, BattleObject *attacker, AIAttackVars *attackVars);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ai_attackWindupSpawnHitRegion_8108688(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    WINDUP_ANIMATION_ai_attackWindupSpawnHitRegion_8108688 = 0x0C,
    WINDUP_COUNTER_TIME_ai_attackWindupSpawnHitRegion_8108688 = 8,
    WINDUP_SOUND_ai_attackWindupSpawnHitRegion_8108688 = 0x1C6,
    WINDUP_EFFECT_INDEX = 1,
    HIT_REGION_INDEX = 1,
    HIT_REGION_SPAWN_TIMER_ai_attackWindupSpawnHitRegion_8108688 = 17, /* three frames into the windup */
    NEXT_ATTACK_STEP_ai_attackWindupSpawnHitRegion_8108688 = 0x20
};

/* First call: start the windup. Later calls: count down, spawn the hit region, then move on.
 * The two out-values are written only where a call made here produces them. */
void update_attack_windup_ai_attackWindupSpawnHitRegion_8108688(BattleObject *object, AIAttackVars *attack,
                                                                u32 *callResult, u32 *collisionAddress) {
    if (attack->StepInitialized == 0) {
        /* Start the windup animation and open the counter window. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = WINDUP_ANIMATION_ai_attackWindupSpawnHitRegion_8108688;
        object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

        CounterResult counter =
            set_counter_time(WINDUP_COUNTER_TIME_ai_attackWindupSpawnHitRegion_8108688, object, *collisionAddress);
        *callResult = counter.actor_type_or_mask;
        *collisionAddress = counter.collision_address;
        call_PlaySoundEffect_ai_attackWindupSpawnHitRegion_8108688(WINDUP_SOUND_ai_attackWindupSpawnHitRegion_8108688,
                                                                   (uintptr_t)counter.ai_data);
        spawn_effect_at_front_panel(WINDUP_EFFECT_INDEX, object);

        attack->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;

        BattleObject *relatedObject = object->RelatedObject2Ptr;
        if (relatedObject != NULL) {
            *callResult = invalidate_anim_copy(relatedObject, *callResult);
        }
        return;
    }

    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;

    if (remaining == HIT_REGION_SPAWN_TIMER_ai_attackWindupSpawnHitRegion_8108688) {
        spawn_attack_hit_region(HIT_REGION_INDEX, object, attack);
    } else if (remaining <= 0) {
        attack->StepAndInitFlag = NEXT_ATTACK_STEP_ai_attackWindupSpawnHitRegion_8108688;
    }
}

Next ai_attackWindupSpawnHitRegion_8108688(void) {
    u32 kept_r5 = R5, savedR4 = R4, savedR6 = R6, savedR7 = R7;
    update_attack_windup_ai_attackWindupSpawnHitRegion_8108688(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── ai_attackDelayedHitTick ── */
/* Attack step written when a delayed attack's timer runs out. The original stores
 * this as a 16-bit value at AttackStep, which also clears the StepInitialized byte
 * next to it. */
#define DELAYED_HIT_TRIGGER_ELEMENT 0x24

/* Delayed AI attack tick: the first call arms the attack. Each later call counts
 * StepTimer down, and when it runs out the hit is triggered. */
void tick_delayed_hit(AIAttackVars *attack) {
    /* Arm the attack on its first tick. */
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        attack->StepTimer = attack->AttackDuration;
        return;
    }

    /* Count the delay down; trigger the hit when it expires. */
    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining <= 0) {
        attack->AttackStep = DELAYED_HIT_TRIGGER_ELEMENT;
        /* The original stored 16 bits at AttackStep, so the StepInitialized byte
         * next to it is cleared as well. */
        attack->StepInitialized = 0;
    }
}

Next ai_attackDelayedHitTick(void) {
    tick_delayed_hit(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackMoveToTargetStep ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define KEEP_HELD_VALUES 0xFFFFFFFF /* keep_mask that leaves all held values as they were */

enum {
    MOVE_START_CLEARED_FLAGS_ai_attackMoveToTargetStep = 0x40 /* object flag cleared when the move starts */
};

/* Move the attacker to its reserved destination panel, then hold there until the
 * step timer runs out and end the attack. `passedThrough` is handed back as the
 * first result value while the hold is still running. */
ExitAttackResult attack_move_to_target_step(BattleObject *object, AIAttackVars *attackVars, u32 passedThrough,
                                            CollisionPanelsResult *panels) {
    /* Same layout as the result of ending the attack; by default it keeps all held values. */
    ExitAttackResult result = {passedThrough, 0, KEEP_HELD_VALUES, 0, 0};

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;

        /* Release the starting panel and move to the reserved destination. */
        u8 panelX = object->PanelX;
        u8 panelY = object->PanelY;
        remove_panel_reserve(panelX, panelY, (uintptr_t)object);

        u8 targetX = object->FuturePanelX;
        u8 targetY = object->FuturePanelY;
        object->PanelX = targetX;
        object->PanelY = targetY;
        remove_panel_reserve(targetX, targetY, (uintptr_t)object);

        set_coordinates_from_panels(object);
        *panels = update_collision_panels_object_updateCollisionPanels(object);
        clear_object_flags(MOVE_START_CLEARED_FLAGS_ai_attackMoveToTargetStep, object);
        SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
        ExitAttackResult started = {(uintptr_t)moving.collisionData, 0, KEEP_HELD_VALUES, 0, 0};
        result = started;

        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER;
    } else {
        /* Wait for the movement animation to finish. */
        s32 remaining = attackVars->StepTimer - 1;
        attackVars->StepTimer = remaining;
        if (remaining <= 0) {
            result = exit_attack_state_object_exitAttackState(object);
        }
    }
    return result;
}

Next ai_attackMoveToTargetStep(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 caller_r4 = R4;
    ExitAttackResult result = attack_move_to_target_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels);
    R4 = caller_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementStep_810874A ── */
/* the handlers of off_810875C (typed functions, called directly) */
void try_jump_to_target_panel(BattleObject *object, AIAttackVars *attack);
CollisionPanelsResult tick_then_warp_to_target_panel(BattleObject *object, AIAttackVars *attack);
u32 tick_attack_step_finish(BattleObject *object, AIAttackVars *attackVars, u32 unchangedValue);
HighlightRegionLeftovers update_charge_panel_strike(BattleObject *object, AIAttackVars *attackVars,
                                                    HighlightRegionLeftovers leftovers);
void step_front_projectile(BattleObject *attacker, AIAttackVars *attackVars, u32 soundArg, u32 *targetY,
                           u32 *attackerY);
u32 approach_target(BattleObject *object, AIAttackVars *attack);
CollisionPanelsResult snap_to_target_panel_and_arm_hit(BattleObject *object, AIAttackVars *attack);
void update_attack_step_sub_8108964(BattleObject *object, AIAttackVars *attackVars, u32 collisionData);
void update_attack_step_timer_sub_8108986(AIAttackVars *attackVars);
void update_linked_front_attack(BattleObject *object, AIAttackVars *attack);
void wait_attack_duration_tick(AIAttackVars *attackVars);
void hop_to_target_panel(BattleObject *object, AIAttackVars *attack);
/* Selectors of off_810875C (a byte offset; the ROM words, in order: 0x0810878d, 0x081087f1, 0x08108819, 0x0810883b, 0x0810887b, 0x081088cb, 0x0810893d, 0x08108965, 0x08108987, 0x081089a7, 0x08108a3b, 0x08108a5b). */
enum {
    RUN_AI_TRY_JUMP_TO_TARGET_PANEL = 0,
    RUN_AI_ATTACK_TICK_THEN_WARP_TO_TARGET_PANEL_81087F0 = 4,
    RUN_AI_ATTACK_STEP_TICK_FINISH = 8,
    RUN_AI_CHARGE_PANEL_STRIKE_UPDATE = 12,
    RUN_BATTLE_ATTACK_STEP_SPAWN_FRONT_PROJECTILE = 16,
    RUN_AI_ATTACK_STEP_APPROACH_TARGET = 20,
    RUN_AI_ATTACK_SNAP_TO_TARGET_PANEL_AND_ARM_HIT_810893C = 24,
    RUN_AI_ATTACK_WAIT_THEN_SET_MOVING_FLAG_8108964 = 28,
    RUN_AI_ATTACK_WAIT_TIMER_THEN_SET_STEP24_8108986 = 32,
    RUN_AI_ATTACK_REPEAT_FRONT_SPAWN_STEP_81089A6 = 36,
    RUN_AI_ATTACK_WAIT_ATTACK_DURATION_STEP_8108A3A = 40,
    RUN_AI_ATTACK_HOP_TO_TARGET_PANEL = 44,
};

static void dispatch_attack_step_aiAttack_dispatchHitElementStep_810874A(AIAttackVars *attackVars,
                                                                         BattleObject *object) {
    /* AttackStep is a byte offset into the attackVars step table. */
    u32 hitElement = attackVars->AttackStep;
    switch (hitElement) {
    case RUN_AI_TRY_JUMP_TO_TARGET_PANEL:
        try_jump_to_target_panel(object, attackVars);
        break;
    case RUN_AI_ATTACK_TICK_THEN_WARP_TO_TARGET_PANEL_81087F0:
        tick_then_warp_to_target_panel(object, attackVars);
        break;
    case RUN_AI_ATTACK_STEP_TICK_FINISH:
        tick_attack_step_finish(object, attackVars, 0);
        break;
    case RUN_AI_CHARGE_PANEL_STRIKE_UPDATE:
        update_charge_panel_strike(object, attackVars, (HighlightRegionLeftovers){0, 0});
        break;
    case RUN_BATTLE_ATTACK_STEP_SPAWN_FRONT_PROJECTILE: {
        u32 targetY = 0;
        u32 attackerY = 0;
        step_front_projectile(object, attackVars, 0, &targetY, &attackerY);
        break;
    }
    case RUN_AI_ATTACK_STEP_APPROACH_TARGET:
        approach_target(object, attackVars);
        break;
    case RUN_AI_ATTACK_SNAP_TO_TARGET_PANEL_AND_ARM_HIT_810893C:
        snap_to_target_panel_and_arm_hit(object, attackVars);
        break;
    case RUN_AI_ATTACK_WAIT_THEN_SET_MOVING_FLAG_8108964:
        update_attack_step_sub_8108964(object, attackVars, 0);
        break;
    case RUN_AI_ATTACK_WAIT_TIMER_THEN_SET_STEP24_8108986:
        update_attack_step_timer_sub_8108986(attackVars);
        break;
    case RUN_AI_ATTACK_REPEAT_FRONT_SPAWN_STEP_81089A6:
        update_linked_front_attack(object, attackVars);
        break;
    case RUN_AI_ATTACK_WAIT_ATTACK_DURATION_STEP_8108A3A:
        wait_attack_duration_tick(attackVars);
        break;
    case RUN_AI_ATTACK_HOP_TO_TARGET_PANEL:
        hop_to_target_panel(object, attackVars);
        break;
    default: /* out of domain: byte offset 48 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf705b500) */
        break;
    }
}

Next aiAttack_dispatchHitElementStep_810874A(void) {
    u32 saved_r5 = R5;
    u32 attackVars = R7;
    dispatch_attack_step_aiAttack_dispatchHitElementStep_810874A(G(AIAttackVars, attackVars), G(BattleObject, R5));
    R7 = attackVars;
    R5 = saved_r5; /* a handler may work on another object; the caller goes on with its own */
    RETURN_TO_CALLER();
}

/* ── ai_tryJumpToTargetPanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Let the panel chooser pick a panel, reserve it and start the jump; without one, the attack ends. */
void try_jump_to_target_panel(BattleObject *object, AIAttackVars *attack) {
    AiPanelPosition panel = {0, 0};

    if (object_can_move(object)) {
        panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback, dword_81087E8,
                                       dword_81087EC, object, attack);
    }
    if (panel.x == 0) {
        attack->AttackSucceeded = 0;
        exit_attack_state_object_exitAttackState(object);
        return;
    }

    /* Hold both the panel it goes to and the one it stands on during the move. */
    attack->TargetPanelX = panel.x;
    attack->TargetPanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object->FuturePanelX = object->PanelX;
    object->FuturePanelY = object->PanelY;
    reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    object->CurAnim = CUR_ANIM_DESPAWN;
    attack->AiAttackParamWord = 0;
    attack->PanelParamFlags2 = 0;
    attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack->AttackSucceeded = 1;
    attack->StepAndInitFlag = AI_ATTACK_STEP_START;
}

Next ai_tryJumpToTargetPanel(void) {
    try_jump_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickThenWarpToTargetPanel_81087F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttack_tickThenWarpToTargetPanel_81087F0(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

CollisionPanelsResult tick_then_warp_to_target_panel(BattleObject *object, AIAttackVars *attack) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 ticksLeft = attack->StepTimer - 1;
    attack->StepTimer = ticksLeft;
    if (ticksLeft > 0) {
        return panels;
    }

    /* Warp to the target panel and refresh the object's collision panels. */
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 targetX = attack->TargetPanelX;
    u8 targetY = attack->TargetPanelY;
    object->PanelX = targetX;
    object->PanelY = targetY;
    call_object_setCoordinatesFromPanels_aiAttack_tickThenWarpToTargetPanel_81087F0(object);
    panels = update_collision_panels_object_updateCollisionPanels(object);

    attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    return panels;
}

Next aiAttack_tickThenWarpToTargetPanel_81087F0(void) {
    CollisionPanelsResult panels = tick_then_warp_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTickFinish ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    STEP_FINISH_CLEARED_FLAGS = 0x40, /* ObjectFlags1 bit dropped when an attack step ends */
};

/* Count down the current AI attack step. When it expires, reset the animation,
 * swap the object's movement flags and go back to the intro step.
 * Returns the object's collision data address if the step ended, else unchangedValue. */
u32 tick_attack_step_finish(BattleObject *object, AIAttackVars *attackVars, u32 unchangedValue) {
    s32 ticksLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = ticksLeft;
    if (ticksLeft > 0) {
        return unchangedValue;
    }

    /* Reset the animation and restore movement when the step ends. */
    object->CurAnim = 0;
    clear_object_flags(STEP_FINISH_CLEARED_FLAGS, object);
    SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    return (uintptr_t)moving.collisionData;
}

Next ai_attackStepTickFinish(void) {
    R1 = tick_attack_step_finish(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_chargePanelStrikeUpdate ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    TELEGRAPH_BLINK_BIT = 4,    /* the highlight is shown while this bit of the cycle counter is clear */
    STRIKE_HIGHLIGHT_SHAPE = 2, /* panel region shape highlighted ahead of the object */
};

/* Charge the panel strike, telegraphing it until the charge timer expires.
 * Returns the highlight leftovers, as they came in unless the region was highlighted this frame. */
HighlightRegionLeftovers update_charge_panel_strike(BattleObject *object, AIAttackVars *attackVars,
                                                    HighlightRegionLeftovers leftovers) {
    /* Start charging and initialize the countdown. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackBoost2;
        attackVars->ChargeCycles = 0;
        return leftovers;
    }

    u32 cycles = attackVars->ChargeCycles + 1;
    attackVars->ChargeCycles = cycles;

    /* Flash the strike region ahead for four frames out of every eight. */
    if ((cycles & TELEGRAPH_BLINK_BIT) == 0) {
        u32 direction = front_direction_of(object).facing_multiplier;
        u32 panelX = object->PanelX + direction;
        u32 panelY = object->PanelY;
        u32 allianceAndFlip = object->AllianceAndDirectionFlip;
        leftovers = highlight_panel_region(panelX, panelY, STRIKE_HIGHLIGHT_SHAPE, allianceAndFlip);
    }

    /* Advance to the strike when the charge timer expires. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    }

    return leftovers;
}

Next ai_chargePanelStrikeUpdate(void) {
    HighlightRegionLeftovers leftovers =
        update_charge_panel_strike(G(BattleObject, R5), G(AIAttackVars, R7), (HighlightRegionLeftovers){R2, R3});
    RETURN_TO_CALLER();
}

/* ── battle_attackStepSpawnFrontProjectile ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void spawn_effect_at_front_panel(u32 effectIndex, BattleObject *object);
void spawn_front_panel_hit_region(BattleObject *attacker, AIAttackVars *attackVars);
TargetAheadResult_battle_checkTargetAheadInRow check_target_ahead_in_row(BattleObject *attacker,
                                                                         AIAttackVars *attackVars);

enum {
    SPAWN_PROJECTILE_ANIM = 0xC,    /* animation this attack step starts */
    SPAWN_PROJECTILE_SOUND = 0x1C5, /* sound effect this attack step plays */
    FRONT_EFFECT_INDEX = 0,         /* which front-panel effect is spawned */
    HIT_REGION_SPAWN_TIMER = 17,    /* step timer value at which the hit region appears */
    TARGET_AHEAD_DURATION = 20,
    NO_TARGET_DURATION = 40
};

/* One frame of the front projectile attack step. targetY and attackerY are
 * written only on the frame that checks for a target ahead. */
void step_front_projectile(BattleObject *attacker, AIAttackVars *attackVars, u32 soundArg, u32 *targetY,
                           u32 *attackerY) {
    if (attackVars->StepInitialized == 0) {
        /* Start the attack animation and show the effect on the front panel. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attacker->CurAnim = SPAWN_PROJECTILE_ANIM;
        play_sound_effect(SPAWN_PROJECTILE_SOUND, soundArg);
        spawn_effect_at_front_panel(FRONT_EFFECT_INDEX, attacker);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        return;
    }

    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    if (timer == HIT_REGION_SPAWN_TIMER) {
        /* Create the hit region and remember whether a target is ahead. */
        spawn_front_panel_hit_region(attacker, attackVars);
        TargetAheadResult_battle_checkTargetAheadInRow target = check_target_ahead_in_row(attacker, attackVars);
        attackVars->SubStepIndex = target.inRange;
        *targetY = target.targetY;
        *attackerY = target.attackerY;
    } else if (timer <= 0) {
        bool targetAhead = attackVars->SubStepIndex != 0;
        attackVars->StepAndInitFlag = targetAhead ? TARGET_AHEAD_DURATION : NO_TARGET_DURATION;
    }
}

Next battle_attackStepSpawnFrontProjectile(void) {
    u32 kept_r5 = R5;
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    step_front_projectile(G(BattleObject, R5), G(AIAttackVars, R7), R2, &R1, &R3);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepApproachTarget ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
bool object_can_move(BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    APPROACH_DISTANCE_PANELS = 3,
    /* Value left for the caller when the movement check says the object is blocked. */
    CAN_MOVE_BLOCKED_VALUE = 0x5040
};

/* Reserve the panel short of the target and start the lunge, or signal that the attacker cannot move.
 * Returns the step's leftover value that callers read. */
u32 approach_target(BattleObject *object, AIAttackVars *attack) {
    remove_panel_reserve(attack->TargetPanelX, attack->TargetPanelY, (uintptr_t)object);

    if (!object_can_move(object)) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_MOTION;
        return CAN_MOVE_BLOCKED_VALUE;
    }

    /* Stay on the current row, three panels short of the target. */
    u32 direction = front_direction_of(object).facing_multiplier;
    BattleObject *target = attack->TargetObjectPtr;
    u32 x = target->PanelX - APPROACH_DISTANCE_PANELS * direction;
    u32 y = object->PanelY;

    /* The object's own future panel needs no movement check. */
    if (x != object->FuturePanelX || y != object->FuturePanelY) {
        u32 required = dword_8108934;
        u32 forbidden = dword_8108938;
        if (!check_panel_flags(x, y, required, forbidden).result) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_MOTION;
            return y;
        }
    }

    /* Reserve the destination and start the approach animation. */
    attack->TargetPanelX = x;
    attack->TargetPanelY = y;
    reserve_panel(x, y, (ObjectHeader *)object);
    u32 collision_data = (uintptr_t)object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object).collisionData;

    object->CurAnim = CUR_ANIM_DESPAWN;
    attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack->AttackSucceeded = 1;
    attack->StepAndInitFlag = AI_ATTACK_STEP_HIT;

    return collision_data;
}

Next ai_attackStepApproachTarget(void) {
    R1 = approach_target(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_snapToTargetPanelAndArmHit_810893C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttack_snapToTargetPanelAndArmHit_810893C(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

CollisionPanelsResult snap_to_target_panel_and_arm_hit(BattleObject *object, AIAttackVars *attack) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer > 0) {
        return panels;
    }

    /* Snap to the target panel and refresh collision coverage. */
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 targetX = attack->TargetPanelX;
    u8 targetY = attack->TargetPanelY;
    object->PanelX = targetX;
    object->PanelY = targetY;
    call_object_setCoordinatesFromPanels_aiAttack_snapToTargetPanelAndArmHit_810893C(object);
    panels = update_collision_panels_object_updateCollisionPanels(object);

    /* Arm the hit for the next attack step. */
    attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack->StepAndInitFlag = AI_ATTACK_STEP_PANEL_MOVE;

    return panels;
}

Next aiAttack_snapToTargetPanelAndArmHit_810893C(void) {
    CollisionPanelsResult panels = snap_to_target_panel_and_arm_hit(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitThenSetMovingFlag_8108964 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_8108964(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_sub_8108964(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum { FLAGS_TO_CLEAR_BEFORE_MOVING = 0x40, MOVING_ATTACK_STEP = 0x20 };

/* Reset the animation and mark the object as moving when the step timer expires. */
void update_attack_step_sub_8108964(BattleObject *object, AIAttackVars *attackVars, u32 collisionData) {
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    object->CurAnim = 0;
    call_object_clearFlag_sub_8108964(FLAGS_TO_CLEAR_BEFORE_MOVING, object);
    collisionData = call_object_setFlag1_sub_8108964(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* Set the attack step and clear the attack step. */
    attackVars->StepAndInitFlag = MOVING_ATTACK_STEP;
}

Next aiAttack_waitThenSetMovingFlag_8108964(void) {
    update_attack_step_sub_8108964(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitTimerThenSetStep24_8108986 ── */
enum {
    ATTACK_STEP_AFTER_WAIT = 0x24 /* step offset the attack moves to once the wait is over */
};

void update_attack_step_timer_sub_8108986(AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* Initialize the attack and start its countdown. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->TimerOrCycles;
        return;
    }

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;

    /* Writing the halfword also clears StepInitialized, so the next step starts fresh. */
    if (remaining <= 0) {
        attackVars->StepAndInitFlag = ATTACK_STEP_AFTER_WAIT;
    }
}

Next aiAttack_waitTimerThenSetStep24_8108986(void) {
    update_attack_step_timer_sub_8108986(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_repeatFrontSpawnStep_81089A6 ── */
SetField11Result set_entity_field_11_ff(BattleObject *entity, u32 currentValue);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SpawnLinkedResult_object_spawnLinkedType3 spawn_random_linked_front_object(BattleObject *object,
                                                                           AIAttackVars *attackVars);

enum {
    FRONT_SPAWN_FRAMES = 0x5A,
    FRONT_SPAWN_INTERVAL = 3,
    FRONT_SPAWN_SOUND = 0xAE,
    FRONT_SPAWN_ATTACK_Z = 0xC00,
    FRONT_SPAWN_FIRST_PARAMS = 0xC06,
    FRONT_SPAWN_SECOND_PARAMS = 5,
    FRONT_SPAWN_END_STEP = 0x28
};

/* Start the attack: spawn the first object in front and attach two temporary attack objects, which are kept in the
 * attack variables. */
static void start_front_spawns(BattleObject *object, AIAttackVars *attack) {
    attack->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_DIM_ATTACK;
    SpawnLinkedResult_object_spawnLinkedType3 front = spawn_random_linked_front_object(object, attack);
    u32 spawn_z = FRONT_SPAWN_ATTACK_Z;
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 first =
        spawn_linked_temp_attack(front.link_value, front.neighbor_or_slot_mask, spawn_z, FRONT_SPAWN_FIRST_PARAMS,
                                 object, (u32 *)&object->RelatedObject1Ptr, front.object, &spawn_z);
    attack->AiAttackParamObject = first.object;
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 second = spawn_linked_temp_attack(
        first.active_flags_or_incoming_value, first.header_flags_or_slot_mask, spawn_z, FRONT_SPAWN_SECOND_PARAMS,
        object, (u32 *)&object->RelatedObject1Ptr, (uintptr_t)first.object, &spawn_z);
    attack->PanelParamFlags2 = (uintptr_t)second.object;
    play_sound_effect(FRONT_SPAWN_SOUND, 0);
    attack->StepTimer = FRONT_SPAWN_FRAMES;
    attack->ChargeCycles = FRONT_SPAWN_INTERVAL;
}

/* One frame of an attack that spawns an object in front every few frames until its step timer runs out. */
void update_linked_front_attack(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        start_front_spawns(object, attack);
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        attack->StepAndInitFlag = FRONT_SPAWN_END_STEP;
        return;
    }
    s32 interval_left = attack->ChargeCycles - 1;
    attack->ChargeCycles = interval_left;
    if (interval_left > 0) {
        return;
    }
    attack->ChargeCycles = FRONT_SPAWN_INTERVAL;
    object->CurAnim = CUR_ANIM_DIM_ATTACK;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    spawn_random_linked_front_object(object, attack);
    play_sound_effect(FRONT_SPAWN_SOUND, 0);
    /* Restart the animations of the attached objects. */
    if (attack->AiAttackParamObject != NULL) {
        set_entity_field_11_ff(attack->AiAttackParamObject, 0);
    }
    if (object->RelatedObject2Ptr != NULL) {
        invalidate_anim_copy(object->RelatedObject2Ptr, 0);
    }
    BattleObject *second = (BattleObject *)(uintptr_t)attack->PanelParamFlags2; /* an object in this attack */
    if (second != NULL) {
        set_entity_field_11_ff(second, 0);
    }
}

/* aiAttack_repeatFrontSpawnStep_81089A6(r5 = battle object, r7 = attack vars) */
Next aiAttack_repeatFrontSpawnStep_81089A6(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_linked_front_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitAttackDurationStep_8108A3A ── */
/* Attack step written when the attack step ends. The ID has no bn6f name yet. */
enum { ATTACK_STEP_END_ID = 0x2C };

/* Holds the attack for its configured duration. The first call starts the attack;
 * later calls count the step timer down and advance the attack when it runs out. */
void wait_attack_duration_tick(AIAttackVars *attackVars) {
    /* First entry: reset the attack element to its default and load the timer. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackDuration;
        return;
    }

    /* Count down. Time is up when the timer was 0 or 1 before this tick. */
    if (attackVars->StepTimer-- <= 1) {
        /* The original stores a halfword at AttackStep: byte 0 is the attack step,
         * byte 1 (StepInitialized) is cleared. Same writes, in the same order. */
        attackVars->AttackStep = ATTACK_STEP_END_ID;
        attackVars->StepInitialized = 0;
    }
}

Next aiAttack_waitAttackDurationStep_8108A3A(void) {
    wait_attack_duration_tick(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackHopToTargetPanel ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

void reset_battle_object_phase(BattleObject *battle_object);
/* generated wrapper: battle_resetObjectPhaseCounter_80B8E58 calls its typed function reset_battle_object_phase directly (C values, no guest registers) */
static inline void call_battle_resetObjectPhaseCounter_80B8E58_ai_attackHopToTargetPanel(u32 battle_object) {
    reset_battle_object_phase(G(BattleObject, battle_object));
}

enum {
    HOP_CLEARED_OBJECT_FLAG_ai_attackHopToTargetPanel = 0x40 /* object flag bit dropped when the hop starts */
};

/* AI attack step: the first call hops the enemy onto its future panel, later
 * calls count the step timer down and then leave the attack state. */
void hop_to_target_panel(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        /* The hop has started: finish the attack when the step timer runs out. */
        s32 ticksLeft = attack->StepTimer - 1;
        attack->StepTimer = ticksLeft;
        if (ticksLeft <= 0) {
            exit_attack_state_object_exitAttackState(object);
        }
        return;
    }

    attack->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_ANIM_WAIT;

    /* Release the target reservation and move to the future panel. */
    u8 targetX = attack->TargetPanelX;
    u8 targetY = attack->TargetPanelY;
    remove_panel_reserve(targetX, targetY, (uintptr_t)object);

    u8 panelX = object->FuturePanelX;
    u8 panelY = object->FuturePanelY;
    object->PanelX = panelX;
    object->PanelY = panelY;
    remove_panel_reserve(panelX, panelY, (uintptr_t)object);

    set_coordinates_from_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);
    clear_object_flags(HOP_CLEARED_OBJECT_FLAG_ai_attackHopToTargetPanel, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    attack->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER;

    /* Reset the phase counters of any associated objects. */
    u32 attackParam = attack->AiAttackParamWord;
    if (attackParam != 0) {
        call_battle_resetObjectPhaseCounter_80B8E58_ai_attackHopToTargetPanel(attackParam);
    }

    u32 panelParam = attack->PanelParamFlags2;
    if (panelParam != 0) {
        call_battle_resetObjectPhaseCounter_80B8E58_ai_attackHopToTargetPanel(panelParam);
    }
}

Next ai_attackHopToTargetPanel(void) {
    hop_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementStep_8108ABC ── */
/* the handlers of off_8108AD0 (typed functions, called directly) */
void ai_try_pick_panel(BattleObject *obj, AIAttackVars *ai);
AttackStepResult_sub_8108B38 advance_attack_step_timer(BattleObject *battleObj,
                                                       Rec_advance_attack_step_timer_attackVars *attackVars,
                                                       CollisionPanelsResult *panels);
void ai_step_timer_hit_c_move_resume(BattleObject *object, AIAttackVars *attackVars);
PanelWarningResult update_panel_warning(BattleObject *object, Rec_update_panel_warning_attackVars *attackVars,
                                        bool carry, bool overflow);
FrontPanelTickResult_aiAttack_issueFrontPanelAttackTick_8108BC2 issue_front_panel_attack_tick(
    BattleObject *object, Rec_issue_front_panel_attack_tick_attackVars *attackVars, u32 soundParam);
HoldTickResult hold_duration_then_exit(BattleObject *obj, AIAttackVars *vars, u32 leftover, bool carry, bool overflow);
/* Selectors of off_8108AD0 (a byte offset; the ROM words, in order: 0x08108ae9, 0x08108b39, 0x08108b65, 0x08108b83, 0x08108bc3, 0x08108bed). */
enum {
    RUN_AI_ATTACK_TRY_PICK_PANEL_FROM_CALLBACK = 0,
    RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_STEP_8108B38 = 4,
    RUN_AI_ATTACK_STEP_TIMER_HIT_CMOVE_RESUME = 8,
    RUN_AI_ATTACK_CHARGE_WITH_BLINKING_FRONT_HIGHLIGHT_8108B82 = 12,
    RUN_AI_ATTACK_ISSUE_FRONT_PANEL_ATTACK_TICK_8108BC2 = 16,
    RUN_AI_ATTACK_HOLD_DURATION_THEN_EXIT_TICK_8108BEC = 20,
};

/* attack_vars: the attack's AI variable block (r7). */
static void dispatch_hit_element_step_aiAttack_dispatchHitElementStep_8108ABC(u8 *attack_vars, BattleObject *obj) {
    u32 hit_element = *attack_vars;
    switch (hit_element) {
    case RUN_AI_ATTACK_TRY_PICK_PANEL_FROM_CALLBACK:
        ai_try_pick_panel(obj, (AIAttackVars *)attack_vars);
        break;
    case RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_STEP_8108B38: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        advance_attack_step_timer(obj, (Rec_advance_attack_step_timer_attackVars *)attack_vars, &panels);
        break;
    }
    case RUN_AI_ATTACK_STEP_TIMER_HIT_CMOVE_RESUME:
        ai_step_timer_hit_c_move_resume(obj, (AIAttackVars *)attack_vars);
        break;
    case RUN_AI_ATTACK_CHARGE_WITH_BLINKING_FRONT_HIGHLIGHT_8108B82:
        update_panel_warning(obj, (Rec_update_panel_warning_attackVars *)attack_vars, false, false);
        break;
    case RUN_AI_ATTACK_ISSUE_FRONT_PANEL_ATTACK_TICK_8108BC2:
        issue_front_panel_attack_tick(obj, (Rec_issue_front_panel_attack_tick_attackVars *)attack_vars, 0);
        break;
    case RUN_AI_ATTACK_HOLD_DURATION_THEN_EXIT_TICK_8108BEC:
        hold_duration_then_exit(obj, (AIAttackVars *)attack_vars, 0, false, false);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf705b500) */
        break;
    }
}

/* aiAttack_dispatchHitElementStep_8108ABC: r7 = attack vars.
 * The called handler's results are left in the registers, so nothing is written here. */
Next aiAttack_dispatchHitElementStep_8108ABC(void) {
    dispatch_hit_element_step_aiAttack_dispatchHitElementStep_8108ABC(G(u8, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_attackTryPickPanelFromCallback ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackTryPickPanelFromCallback: 08108AE8-08108B38 THUMB, bn6f asm31.s:186292
 *
 * Attack AI step: if the object can move, ask the attack's panel-choose callback for
 * a target panel. If it picks one, reserve that panel, lock the object from sliding,
 * and start the attack animation. Otherwise end the attack state.
 */

enum {
    /* Animation shown once the panel is picked. CUR_ANIM_DESPAWN has the same value,
     * but here the object goes on attacking. */
    PICKED_PANEL_CUR_ANIM = 4,
    /* Step-and-init-flag value of the attack step that follows this one. */
    PICKED_PANEL_NEXT_STEP = 4
};

/* Ends the attack state, marking the attack as not successful. */
static void end_attack_state(BattleObject *obj, AIAttackVars *ai) {
    ai->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

void ai_try_pick_panel(BattleObject *obj, AIAttackVars *ai) {
    u32 requiredFlags;
    u32 excludedFlags;
    BattleObject *target;
    u32 chooser;
    AiPanelPosition panel;

    /* Object cannot move right now: end the attack state. */
    if (!object_can_move(obj)) {
        end_attack_state(obj, ai);
        return;
    }

    /* Panel flag words passed to the callback, read from the literal table. */
    requiredFlags = dword_8108B30.unk_00;
    excludedFlags = dword_8108B30.unk_04;
    target = ai->TargetObjectPtr;
    chooser = ai->PanelChooseCallback;

    panel = choose_ai_target_panel((uintptr_t)target, chooser, requiredFlags, excludedFlags, obj, ai);

    /* The callback returned no panel: end the attack state. */
    if (panel.x == 0) {
        end_attack_state(obj, ai);
        return;
    }

    /* Start moving to the chosen panel and reserve it. */
    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    obj->CurAnim = PICKED_PANEL_CUR_ANIM;
    ai->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    ai->AttackSucceeded = 1;
    ai->StepAndInitFlag = PICKED_PANEL_NEXT_STEP;
}

/* ai_attackTryPickPanelFromCallback: r5 = object, r7 = AI attack vars */
Next ai_attackTryPickPanelFromCallback(void) {
    ai_try_pick_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToFuturePanelStep_8108B38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_8108B38(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_8108B38(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* One frame of an attack's step timer. While the timer is above zero it only counts down.
 * When it runs out, the object moves onto its reserved panel, the collision panels are
 * updated, and the timer and attack step are reset for the next step. */
AttackStepResult_sub_8108B38 advance_attack_step_timer(BattleObject *battleObj,
                                                       Rec_advance_attack_step_timer_attackVars *attackVars,
                                                       CollisionPanelsResult *panels) {
    u32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;

    if ((s32)remaining > 0) {
        return (AttackStepResult_sub_8108B38){remaining, true};
    }

    /* Timer expired: step onto the reserved panel. */
    battleObj->CurAnim = CUR_ANIM_ANIM_WAIT;
    u32 futureX = battleObj->FuturePanelX;
    u32 futureY = battleObj->FuturePanelY;
    battleObj->PanelX = futureX;
    battleObj->PanelY = futureY;
    call_object_removePanelReserve_sub_8108B38(futureX, futureY, (uintptr_t)battleObj);
    call_object_setCoordinatesFromPanels_sub_8108B38(battleObj);
    *panels = update_collision_panels_object_updateCollisionPanels(battleObj);

    /* Restart the timer and set the attack step for the next step. */
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    return (AttackStepResult_sub_8108B38){AI_ATTACK_STEP_NEXT_STEP, false};
}

/* aiAttack_moveToFuturePanelStep_8108B38(r5 = battle object, r7 = attack variables) -> r0, flags */
Next aiAttack_moveToFuturePanelStep_8108B38(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 savedR4 = R4, savedR6 = R6, returnAddr = LR;
    AttackStepResult_sub_8108B38 result =
        advance_attack_step_timer(G(BattleObject, R5), G(Rec_advance_attack_step_timer_attackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R0 = result.value;
    SET_FLAGS_NZ(R0);
    /* counting down: C set and V clear from the decrement; else as the collision update left them */
    cpu.c = result.countingDown || (panels.step_size >= 2), cpu.v = !result.countingDown && OVERFLOW_FLAG();
    R4 = savedR4, R6 = savedR6, LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTimerHitCMoveResume ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_attackStepTimerHitCMoveResume(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
typedef struct {
    u32 collisionData;
    u32 flags;
} call_object_setFlag1_result_ai_attackStepTimerHitCMoveResume;
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline call_object_setFlag1_result_ai_attackStepTimerHitCMoveResume
call_object_setFlag1_ai_attackStepTimerHitCMoveResume(u32 flagBits, BattleObject *object) {
    SetFlagResult result = object_set_flag1(flagBits, object);
    return (call_object_setFlag1_result_ai_attackStepTimerHitCMoveResume){(u32)(uintptr_t)result.collisionData,
                                                                          result.flags};
}

enum {
    ATTACK_HOLD_OBJECT_FLAG = 0x40, /* object flag dropped when the step timer expires */
    MOVE_RESUME_ATTACK_STEP = 0xC   /* attack step set when movement resumes */
};

/* ai_attackStepTimerHitCMoveResume: 08108B64-08108B82, bn6f asm31.s:186365. Counts down the attack
 * step timer. When it runs out (timer <= 1), clears the object's attack-hold flag, sets the "currently
 * moving" flag, and sets the attack step. */

void ai_step_timer_hit_c_move_resume(BattleObject *object, AIAttackVars *attackVars) {
    u32 timer = attackVars->StepTimer;
    u32 remaining = timer - 1;

    attackVars->StepTimer = remaining;

    /* Timer still running: the remaining time is positive as a signed value. */
    if ((s32)remaining > 0) {
        /* Flags are those of timer - 1. */
        return;
    }

    /* Timer expired: drop the attack hold, start moving, and set the attack step. */
    call_object_clearFlag_ai_attackStepTimerHitCMoveResume(ATTACK_HOLD_OBJECT_FLAG, object);
    call_object_setFlag1_ai_attackStepTimerHitCMoveResume(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    attackVars->StepAndInitFlag = MOVE_RESUME_ATTACK_STEP;

    /* (element - 1) - (-1) equals the element, with a borrow (C = 0) and no signed overflow (V = 0). */
}

Next ai_attackStepTimerHitCMoveResume(void) {
    ai_step_timer_hit_c_move_resume(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_chargeWithBlinkingFrontHighlight_8108B82 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_8108B82(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    HIGHLIGHT_BLINK_BIT = 4,         /* panel is highlighted 4 frames out of every 8 */
    WARNING_PANEL_SHAPE = 0x28,      /* panel region shape of the warning highlight */
    TIMER_EXPIRED_ATTACK_STEP = 0x10 /* written to AttackStep once the step timer runs out */
};

/* Attack step: blink a warning on the panel in front of the attacker until the
 * step timer expires, then signal it through AttackStep. */
PanelWarningResult update_panel_warning(BattleObject *object, Rec_update_panel_warning_attackVars *attackVars,
                                        bool carry, bool overflow) {
    PanelWarningResult result;

    /* StepInitialized doubles as the "step initialized" marker */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackBoost2;
        attackVars->ChargeCycles = 0;
        result.value = 0;
        result.carry = carry;
        result.overflow = overflow;
        return result;
    }

    u32 frames = attackVars->ChargeCycles + 1;
    attackVars->ChargeCycles = frames;

    if (!(frames & HIGHLIGHT_BLINK_BIT)) {
        u32 frontX = call_object_getFrontDirection_sub_8108B82(object) + object->PanelX;
        highlight_panel_region(frontX, object->PanelY, WARNING_PANEL_SHAPE, object->AllianceAndDirectionFlip);
    }

    u32 timer = attackVars->StepTimer;
    u32 remaining = timer - 1;
    attackVars->StepTimer = remaining;

    result.value = remaining;
    result.carry = timer >= 1;
    result.overflow = false; /* a 16-bit timer minus one cannot overflow */

    if ((s32)remaining <= 0) {
        attackVars->StepAndInitFlag = TIMER_EXPIRED_ATTACK_STEP;
        result.value = TIMER_EXPIRED_ATTACK_STEP;
    }
    return result;
}

Next aiAttack_chargeWithBlinkingFrontHighlight_8108B82(void) {
    PanelWarningResult result = update_panel_warning(G(BattleObject, R5), G(Rec_update_panel_warning_attackVars, R7),
                                                     CARRY_FLAG(), OVERFLOW_FLAG());
    SET_FLAGS_NZ(R0 = result.value);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_issueFrontPanelAttackTick_8108BC2 ── */
void set_attack_at_front_panel(BattleObject *object, Rec_issue_front_panel_attack_tick_attackVars *attackVars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Sound played when the front-panel attack is issued. */
#define FRONT_PANEL_ATTACK_SOUND 0xB8

/* One tick of a front-panel attack: the first tick places the attack, plays its sound and
 * starts the step timer; later ticks count the timer down and move on to the countdown
 * step once it runs out. */
FrontPanelTickResult_aiAttack_issueFrontPanelAttackTick_8108BC2 issue_front_panel_attack_tick(
    BattleObject *object, Rec_issue_front_panel_attack_tick_attackVars *attackVars, u32 soundParam) {
    FrontPanelTickResult_aiAttack_issueFrontPanelAttackTick_8108BC2 result;

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;

        set_attack_at_front_panel(object, attackVars);
        SoundQueueFlags sound = play_sound_effect(FRONT_PANEL_ATTACK_SOUND, soundParam);

        u32 duration = attackVars->TimerOrCycles;
        attackVars->StepTimer = duration;

        /* the flags are those of the addition that PlaySoundEffect ends on */
        u32 lhs = sound.lhs;
        u32 rhs = sound.rhs;
        u32 sum = lhs + rhs;
        result.value = duration;
        result.carry = sum < lhs;
        result.overflow = ((~(lhs ^ rhs) & (lhs ^ sum)) >> 31) != 0;
        return result;
    }

    u32 timer = attackVars->StepTimer;
    u32 remaining = timer - 1;
    attackVars->StepTimer = remaining;

    /* flags of the decrement: a 16-bit timer cannot overflow */
    result.carry = timer >= 1;
    result.overflow = false;

    if ((s32)remaining > 0) {
        result.value = remaining;
    } else {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
        result.value = AI_ATTACK_STEP_COUNTDOWN;
    }
    return result;
}

Next aiAttack_issueFrontPanelAttackTick_8108BC2(void) {
    u32 savedR4 = R4, savedR6 = R6;
    FrontPanelTickResult_aiAttack_issueFrontPanelAttackTick_8108BC2 result =
        issue_front_panel_attack_tick(G(BattleObject, R5), G(Rec_issue_front_panel_attack_tick_attackVars, R7), R2);
    R4 = savedR4, R6 = savedR6;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_holdDurationThenExitTick_8108BEC ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define WORD_ALL_ONES_aiAttack_holdDurationThenExitTick_8108BEC 0xFFFFFFFF /* a word with every bit set */

/* Hold animation 0 for the attack's duration, then leave the attack state.
 * The first tick sets the pose and loads the step timer; later ticks count it down. */
HoldTickResult hold_duration_then_exit(BattleObject *obj, AIAttackVars *vars, u32 leftover, bool carry, bool overflow) {
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;

        u32 duration = vars->AttackDuration;
        vars->StepTimer = duration;
        return (HoldTickResult){duration, 0, leftover, WORD_ALL_ONES_aiAttack_holdDurationThenExitTick_8108BEC,
                                0,        0, carry,    overflow};
    }

    s32 remaining = vars->StepTimer - 1;
    vars->StepTimer = remaining;
    if (remaining > 0) {
        /* Counting down a positive time neither borrows nor overflows. */
        return (HoldTickResult){remaining, remaining, leftover, WORD_ALL_ONES_aiAttack_holdDurationThenExitTick_8108BEC,
                                0,         0,         true,     false};
    }

    ExitAttackResult left = exit_attack_state_object_exitAttackState(obj);
    return (HoldTickResult){
        0, 0, left.ai_or_collision_data, left.keep_mask, left.object_flags, left.ai_data, left.carry, false};
}

/* aiAttack_holdDurationThenExitTick_8108BEC(r5 = battle object, r7 = attack vars)
 * -> r0, r1, r2, r3 and condition flags */
Next aiAttack_holdDurationThenExitTick_8108BEC(void) {
    HoldTickResult r =
        hold_duration_then_exit(G(BattleObject, R5), G(AIAttackVars, R7), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = r.value;
    R1 = r.leftover;
    R2 = (R2 & r.keep_mask) | r.object_flags, R3 = (R3 & r.keep_mask) | r.ai_data;
    SET_FLAGS_NZ(r.flag_value);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── object_findRandomFreeNearbyPanel ── */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
s32 scan_panels_filtered(u32 ignore_row, u32 wanted_set, u32 wanted_clear, u8 *panel_list);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);

enum {
    NEARBY_PANEL_COUNT = 9,                                 /* the 3x3 area around the object */
    PANEL_LIST_SIZE_object_findRandomFreeNearbyPanel = 24,  /* bytes for the list of candidate panels */
    PANEL_COLUMN_MASK_object_findRandomFreeNearbyPanel = 7, /* a list entry is column | row << 4 */
    PANEL_ROW_SHIFT_object_findRandomFreeNearbyPanel = 4
};

typedef struct {
    u32 x;
    u32 y;
    bool drawn;        /* a free panel was drawn; else x, y are where the object stands */
    u32 draw_quotient; /* the random number divided by the panel count, when drawn */
} NearbyPanel;

/* Reserve, or release, every panel of the 3x3 area around the object. */
static void set_nearby_panel_reservations(BattleObject *object, bool reserve) {
    for (u32 i = 0; i < NEARBY_PANEL_COUNT; ++i) {
        const Rec_byte_8108CA8 *offset = &byte_8108CA8[i];
        s32 dx = offset->unk_00;
        s32 dy = offset->unk_01;
        u32 x = object->PanelX + dx;
        u32 y = object->PanelY + dy;

        if (reserve) {
            reserve_panel(x, y, (ObjectHeader *)object);
        } else {
            remove_panel_reserve(x, y, (uintptr_t)object);
        }
    }
}

/* Pick a random destination panel for the object, preferably away from where it is. */
static NearbyPanel find_random_free_nearby_panel(BattleObject *target, u32 requiredFlags, u32 excludedFlags,
                                                 BattleObject *object) {
    NearbyPanel result;
    u8 panels[PANEL_LIST_SIZE_object_findRandomFreeNearbyPanel];

    /* First search with the object's surrounding 3x3 area reserved. */
    set_nearby_panel_reservations(object, true);
    u32 count = scan_panels_filtered(target->PanelY, requiredFlags, excludedFlags, panels);
    set_nearby_panel_reservations(object, false);

    /* Allow nearby panels if the first search found nothing. */
    if (count == 0) {
        count = get_other_panels_filtered(requiredFlags, excludedFlags, object, panels);
    }

    if (count != 0) {
        u32 random = step_positive_rng().value;
        BiosDivision roll = bios_divide(random, count);
        u32 panel = panels[roll.remainder];
        result.x = panel & PANEL_COLUMN_MASK_object_findRandomFreeNearbyPanel;
        result.y = panel >> PANEL_ROW_SHIFT_object_findRandomFreeNearbyPanel;
        result.drawn = true;
        result.draw_quotient = roll.magnitude;
    } else {
        /* No free destination. Stay on the current panel. */
        result.x = object->PanelX;
        result.y = object->PanelY;
        result.drawn = false;
        result.draw_quotient = 0;
    }

    return result;
}

/* The third result: the draw's quotient; without a draw the search's forbidden flags stay in place. */
static u32 quotient_when_drawn_object_findRandomFreeNearbyPanel(NearbyPanel panel, u32 forbidden_flags) {
    return panel.drawn ? panel.draw_quotient : forbidden_flags;
}

Next object_findRandomFreeNearbyPanel(void) {
    u32 forbidden_flags = R3;
    NearbyPanel panel = find_random_free_nearby_panel(G(BattleObject, R0), R2, forbidden_flags, G(BattleObject, R5));
    R0 = panel.x;
    R1 = panel.y;
    R3 = quotient_when_drawn_object_findRandomFreeNearbyPanel(panel, forbidden_flags);
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelBehindObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_checkPanelBehindObject(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

typedef struct {
    u32 x;
    u32 y;
} BehindPanelResult;

/* Check the panel one step behind the object.
 * If the panel fails the check, clear its column but keep its row.
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
static BehindPanelResult check_panel_behind_object_battle_checkPanelBehindObject(BattleObject *object, u32 panelParams,
                                                                                 u32 panelMask,
                                                                                 BattleObject *facingObject,
                                                                                 u32 *checked_index) {
    u32 direction = call_object_getFrontDirection_battle_checkPanelBehindObject(facingObject);
    u32 x = object->PanelX - direction;
    u32 y = object->PanelY;

    if (!test_panel_with_checked_index(x, y, panelParams, panelMask, checked_index).check.result) {
        x = 0;
    }

    return (BehindPanelResult){x, y};
}

Next battle_checkPanelBehindObject(void) {
    BehindPanelResult panel =
        check_panel_behind_object_battle_checkPanelBehindObject(G(BattleObject, R0), R2, R3, G(BattleObject, R5), &R3);
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── ai_findTargetRowFilteredByPanel ── */
PanelSearchResult_object_getClosestPanelMatchingRowFiltered
find_closest_panel_object_getClosestPanelMatchingRowFiltered(u32 object, u32 filterArg1, u32 filterArg2, u32 filterArg3,
                                                             u32 callerValueA, BattleObject *callerValueB);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

enum {
    TARGET_SEARCH_FILTER_ARG = 2 /* first filter argument of the closest-panel search */
};

/* Result of the target search: the panel position (0 if none), the value the
 * closest-panel search leaves for the caller, and the state of the condition flags. */
typedef struct {
    u32 position;
    u32 searchArg;
    bool carry;
    bool overflow;
} TargetRowResult;

/* Caller's values held across the callees and put back afterwards. */
typedef struct {
    u32 heldValue;
    u32 returnAddress;
} EntryValues;

/* Find the closest panel that matches the filter pair of the object's side (from
 * the 8-byte entries at byte_8108D14), then check that panel with the caller's
 * two parameters. Gives the panel position if the check passes, else 0.
 * The two filter outputs are written only when no panel is found; otherwise they
 * stay as the panel check leaves them. */
static TargetRowResult find_target_row_filtered_by_panel(
    u32 wantedSet, u32 wantedClear, Rec_find_target_row_filtered_by_panel_battleObject *battleObject, bool carry,
    bool overflow, u32 *leftFilterLo, u32 *leftFilterHi) {
    u32 side = battleObject->unk_16;
    u32 filterLo = byte_8108D14[side].unk_00;
    u32 filterHi = byte_8108D14[side].unk_04;

    PanelSearchResult_object_getClosestPanelMatchingRowFiltered closest =
        find_closest_panel_object_getClosestPanelMatchingRowFiltered(side, TARGET_SEARCH_FILTER_ARG, filterLo, filterHi,
                                                                     wantedSet, (BattleObject *)battleObject);
    if (closest.position == 0) {
        *leftFilterLo = closest.filterArg2;
        *leftFilterHi = closest.filterArg3;
        return (TargetRowResult){0, closest.filterArg1, carry, overflow};
    }

    PanelCheckResult_object_checkPanelParameters check =
        test_panel_with_checked_index(closest.position, closest.filterArg1, wantedSet, wantedClear, leftFilterHi).check;
    /* carry and overflow come from the panel check's final compare */
    bool checkCarry = check.cmp_lhs >= check.cmp_rhs;
    bool checkOverflow =
        (((check.cmp_lhs ^ check.cmp_rhs) & (check.cmp_lhs ^ (check.cmp_lhs - check.cmp_rhs))) >> 31) != 0;
    if (check.result == 0) {
        /* panel rejected */
        return (TargetRowResult){0, closest.filterArg1, checkCarry, checkOverflow};
    }
    return (TargetRowResult){closest.position, closest.filterArg1, checkCarry, checkOverflow};
}

/* ai_findTargetRowFilteredByPanel: r2, r3 = panel parameters, r5 = battle object.
 * Returns the found panel position in r0, or 0. */
Next ai_findTargetRowFilteredByPanel(void) {
    EntryValues saved = {R4, LR}; /* callees may clobber these; restore them */
    TargetRowResult found = find_target_row_filtered_by_panel(
        R2, R3, G(Rec_find_target_row_filtered_by_panel_battleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG(), &R2, &R3);
    R0 = found.position, R1 = found.searchArg;
    R4 = saved.heldValue, LR = saved.returnAddress;
    cpu.c = found.carry, cpu.v = found.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_pickAttackPanelTargets ── */
u32 get_panels_in_row_filtered(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out, u32 *second_result);
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
enum { TARGET_MIDDLE_ROW = 2 };

/* Pick a random entry of the list, as it stands there. */
static u8 pick_listed_entry(const u8 *panels, u32 count) {
    return panels[bios_divide(step_positive_rng().value, count).remainder];
}

/* Choose the three panels of an attack and store them in the attack parameter, one byte each (0: no panel): the
 * target's panel, a random one of the middle row, and a random one of the other rows. The target's panel is reserved
 * during both scans, so that it is not picked twice. */
void pick_attack_panel_targets(BattleObject *attacker, AIAttackVars *attack) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    u8 *targets = (u8 *)&attack->AiAttackParamWord;
    u32 column = 0, row = 0;
    PanelParamPair flags = get_alliance_dependent_panel_param_args(three_panel_attack_filters, attacker);

    attack->AiAttackParamWord = 0;
    BattleObject *target = attack->TargetObjectPtr;
    if (panel_on_grid(target->PanelX, target->PanelY).valid != 0) {
        column = target->PanelX;
        row = target->PanelY;
        *targets = column | (row << LISTED_PANEL_ROW_SHIFT);

        reserve_panel(column, row, (ObjectHeader *)attacker);
        u32 second_result;
        u32 count = get_panels_in_row_filtered(TARGET_MIDDLE_ROW, flags.param, flags.args, panels, &second_result);
        release_panel_reservation(column, row, (uintptr_t)attacker);
        if (count != 0) {
            targets[ATTACK_TARGET_MIDDLE_ROW] = pick_listed_entry(panels, count);
        }
    }

    reserve_panel(column, row, (ObjectHeader *)attacker);
    u32 count = scan_panels_filtered(TARGET_MIDDLE_ROW, flags.param, flags.args, panels);
    release_panel_reservation(column, row, (uintptr_t)attacker);
    if (count != 0) {
        targets[ATTACK_TARGET_OUTER_ROW] = pick_listed_entry(panels, count);
    }
}

/* ai_pickAttackPanelTargets(r5 = battle object, r7 = attack vars) */
Next ai_pickAttackPanelTargets(void) {
    pick_attack_panel_targets(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── object_highlightOccupiedPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_object_highlightOccupiedPanels(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

/* Layout of the occupied-panel bytes in the object (no struct for these yet). */
enum {
    OCCUPIED_PANEL_SLOTS = 3,                               /* up to three occupied-panel bytes per object */
    OBJECT_OCCUPIED_PANELS_OFFSET = 52,                     /* no struct: byte offset of the first panel byte (0x34) */
    PANEL_COLUMN_MASK_object_highlightOccupiedPanels = 0x7, /* low 3 bits: panel column, 0 marks an unused slot */
    PANEL_ROW_SHIFT = 4                                     /* high 4 bits: panel row */
};

/* Highlight up to three occupied panels. A zero column marks an unused slot. */
u32 highlight_occupied_panels(u8 *object) {
    u32 row = 0;

    for (u32 i = 0; i < OCCUPIED_PANEL_SLOTS; ++i) {
        u8 panel = object[OBJECT_OCCUPIED_PANELS_OFFSET + i];
        u32 column = panel & PANEL_COLUMN_MASK_object_highlightOccupiedPanels;
        row = panel >> PANEL_ROW_SHIFT;

        if (column != 0) {
            row = call_object_highlightPanel_object_highlightOccupiedPanels(column, row);
        }
    }

    return row;
}

Next object_highlightOccupiedPanels(void) {
    highlight_occupied_panels(G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnObjectAtPackedPanel_8108E10 ── */
/* Spawns the panel object for one shot of a volley attack at its packed panel position. */

PanelSpawnResult_sub_80CE6E6 spawn_panel_object_sub_80CE6E6(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg3,
                                                            u32 spawn_arg4, BattleObject *source, u32 damage_disabler);

/* A packed panel byte holds the column in its low 3 bits and the row in its high nibble. */
enum { PANEL_COLUMN_MASK_sub_8108E10 = 7 };

/* Spawn a panel object at the shot's packed attack position. A zero column skips the spawn,
 * which hands back the row and the spawn argument as they are (the third member is unused). */
PanelSpawnResult_sub_80CE6E6 spawn_attack_panel_object(u32 shot, u32 spawnArg, BattleObject *source,
                                                       AIAttackVars *attackVars) {
    const u8 *packedPanels = (const u8 *)&attackVars->AiAttackParam;
    u8 position = packedPanels[shot];
    u32 column = position & PANEL_COLUMN_MASK_sub_8108E10;
    u32 row = position >> 4;

    if (column == 0) {
        return (PanelSpawnResult_sub_80CE6E6){row, spawnArg, 0};
    }

    return spawn_panel_object_sub_80CE6E6(column, row, attackVars->HitElementFlags, spawnArg, 0, source,
                                          attackVars->DamageAndExtraDamage);
}

Next aiAttack_spawnObjectAtPackedPanel_8108E10(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    PanelSpawnResult_sub_80CE6E6 spawned = spawn_attack_panel_object(R0, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnHitRegion ── */
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum { HIT_REGION_COLORS = 1 };

static CollisionRegionResult spawn_region_with_damage(u32 panelX, u32 panelY, u32 element, u32 region,
                                                      BattleObject *attacker, u32 damage) {
    CollisionRegionResult result =
        spawn_collision_region_impl(panelX, panelY, element, 0, region, attacker, damage, HIT_REGION_COLORS);
    return result;
}

/* Spawn the selected hit region one panel in front of the attacker and return the spawn's result. */
static CollisionRegionResult spawn_hit_region_ahead(u32 regionIndex, BattleObject *attacker, AIAttackVars *attackVars) {
    u32 region = byte_8108E58[regionIndex];
    u32 direction = front_direction_of(attacker).facing_multiplier;
    u32 panelX = attacker->PanelX + direction;
    u32 panelY = attacker->PanelY;
    u8 element = attackVars->HitElementFlags;
    u32 damage = attackVars->DamageAndExtraDamage;

    return spawn_region_with_damage(panelX, panelY, element, region, attacker, damage);
}

/* Spawn the selected hit region one panel in front of the attacker. */
void spawn_attack_hit_region(u32 regionIndex, BattleObject *attacker, AIAttackVars *attackVars) {
    spawn_hit_region_ahead(regionIndex, attacker, attackVars);
}

Next ai_attackSpawnHitRegion(void) {
    CollisionRegionResult res = spawn_hit_region_ahead(R0, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectAtFrontPanel ── */
ObjectFlip read_object_flip(BattleObject *obj);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    EFFECT_HEIGHT_PIXELS = 16 /* the effect appears this far above the panel */
};

/* Spawn the selected effect one panel ahead, facing the same way as the object. */
static void spawn_front_effect(u32 effectIndex, BattleObject *object) {
    u32 effect = dword_8108E94[effectIndex];
    effect += read_object_flip(object).flipped << 8;

    u32 direction = front_direction_of(object).facing_multiplier;
    u32 panelX = object->PanelX + direction;
    u32 panelY = object->PanelY;
    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(panelX, panelY);

    u32 height = EFFECT_HEIGHT_PIXELS << 16;
    spawn_effect_object_0(position.x, position.y, height, effect);
}

void spawn_effect_at_front_panel(u32 effectIndex, BattleObject *object) {
    spawn_front_effect(effectIndex, object);
}

Next battle_spawnEffectAtFrontPanel(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    spawn_front_effect(R0, G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnFrontPanelHitRegion_8108E98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_spawnFrontPanelHitRegion_8108E98(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

typedef struct {
    u32 element, spawnFlags, regionObject;
} call_object_spawnCollisionRegion_result_battle_spawnFrontPanelHitRegion_8108E98;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_spawnFrontPanelHitRegion_8108E98
call_object_spawnCollisionRegion_battle_spawnFrontPanelHitRegion_8108E98(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                         BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_spawnFrontPanelHitRegion_8108E98){
        region.panel_y, region.element, (u32)(uintptr_t)region.template_object};
}

enum { FRONT_PANEL_HIT_REGION_SPAWN_PARAMS = 0x405FF02, FRONT_PANEL_HIT_REGION_COLORS = 0x1001 };

/* Spawn a damage region one panel ahead of the attacker. */
void spawn_front_panel_hit_region(BattleObject *attacker, AIAttackVars *attackVars) {
    u32 direction = call_object_getFrontDirection_battle_spawnFrontPanelHitRegion_8108E98(attacker);
    u32 panelX = attacker->PanelX + direction;
    u32 panelY = attacker->PanelY;
    u8 elementFlags = attackVars->HitElementFlags;
    u32 damage = attackVars->DamageAndExtraDamage;

    call_object_spawnCollisionRegion_battle_spawnFrontPanelHitRegion_8108E98(
        panelX, panelY, elementFlags, 0, FRONT_PANEL_HIT_REGION_SPAWN_PARAMS, attacker, damage,
        FRONT_PANEL_HIT_REGION_COLORS);
}

Next battle_spawnFrontPanelHitRegion_8108E98(void) {
    u32 savedR4 = R4, savedR6 = R6, attackVars = R7;
    spawn_front_panel_hit_region(G(BattleObject, R5), G(AIAttackVars, attackVars));
    R4 = savedR4;
    R6 = savedR6;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── battle_checkTargetAheadInRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_checkTargetAheadInRow(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum { MAX_TARGET_DISTANCE_PANELS = 2 };

/* Check whether the target is one or two panels ahead in the same row. */
TargetAheadResult_battle_checkTargetAheadInRow check_target_ahead_in_row(BattleObject *attacker,
                                                                         AIAttackVars *attackVars) {
    u32 direction = call_object_getFrontDirection_battle_checkTargetAheadInRow(attacker);
    BattleObject *target = attackVars->TargetObjectPtr;
    u32 targetX = target->PanelX;
    u32 targetY = target->PanelY;
    u32 attackerX = attacker->PanelX;
    u32 attackerY = attacker->PanelY;

    bool inRange = targetY == attackerY &&
                   (targetX == attackerX + direction || targetX == attackerX + MAX_TARGET_DISTANCE_PANELS * direction);

    return (TargetAheadResult_battle_checkTargetAheadInRow){inRange, targetY, attackerY};
}

Next battle_checkTargetAheadInRow(void) {
    TargetAheadResult_battle_checkTargetAheadInRow result =
        check_target_ahead_in_row(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.inRange;
    RETURN_TO_CALLER();
}

/* ── battle_spawnRandomLinkedFrontObject_8108EE6 ── */
PositiveRngResult step_positive_rng(void);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnLinkedResult_object_spawnLinkedType3 spawn_linked_type3_object_spawnLinkedType3(u32 x, u32 y, u32 z, u32 params,
                                                                                     BattleObject *owner, u32 damage,
                                                                                     u32 extra_vars);

enum {
    SPAWN_HEIGHT_COUNT = 4, /* entries in the height table at dword_8108F24 */
    FRONT_OBJECT_PARAMS = 4 /* parameter word of the spawned object */
};

/* Spawn a linked object one panel ahead at a randomly chosen height. */
SpawnLinkedResult_object_spawnLinkedType3 spawn_random_linked_front_object(BattleObject *object,
                                                                           AIAttackVars *attackVars) {
    u32 heightIndex = step_positive_rng().value & (SPAWN_HEIGHT_COUNT - 1);
    u32 height = dword_8108F24[heightIndex] << 16;

    u32 column = object->PanelX + front_direction_of(object).facing_multiplier;
    u32 row = object->PanelY;
    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(column, row);

    return spawn_linked_type3_object_spawnLinkedType3(position.x, position.y, height, FRONT_OBJECT_PARAMS, object,
                                                      attackVars->ScratchVarWord, (uintptr_t)attackVars);
}

Next battle_spawnRandomLinkedFrontObject_8108EE6(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    SpawnLinkedResult_object_spawnLinkedType3 spawned =
        spawn_random_linked_front_object(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = spawned.object;
    R1 = spawned.link_value, R2 = spawned.neighbor_or_slot_mask, R3 = spawned.z_or_pool_end;
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_setAttackAtFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_setAttackAtFrontPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

LinkedSpawnResult_battle_spawnObject81LinkedToSource spawn_object81_linked_to_source(u32 panelX, u32 panelY,
                                                                                     u32 element, u32 spawnArg3,
                                                                                     u32 spawnParam,
                                                                                     BattleObject *source, u32 damage);
/* generated wrapper: battle_spawnObject81LinkedToSource calls its typed function spawn_object81_linked_to_source directly (C values, no guest registers) */
static inline void call_battle_spawnObject81LinkedToSource_ai_setAttackAtFrontPanel(u32 panelX, u32 panelY, u32 element,
                                                                                    u32 spawnArg3, u32 spawnParam,
                                                                                    BattleObject *source, u32 damage) {
    spawn_object81_linked_to_source(panelX, panelY, element, spawnArg3, spawnParam, source, damage);
}

/* Low half of the spawn parameter word; bits 16 and up carry the attack's timer value. */
#define FRONT_ATTACK_PARAMS 0x0E01

/* Spawn the attack's object (type 0x81, linked to the attacker) on the panel
 * in front of the attacker, using the damage and timer from its attack vars. */
void set_attack_at_front_panel(BattleObject *object, Rec_issue_front_panel_attack_tick_attackVars *attackVars) {
    u32 frontStep = call_object_getFrontDirection_ai_setAttackAtFrontPanel(object);
    u32 panelX = frontStep + object->PanelX;
    u32 panelY = object->PanelY;
    u32 initFlag = attackVars->InitFlag;
    u32 timer = attackVars->TimerOrCycles;
    u32 params = FRONT_ATTACK_PARAMS | (timer << 16);
    u32 damage = attackVars->Damage;

    call_battle_spawnObject81LinkedToSource_ai_setAttackAtFrontPanel(panelX, panelY, initFlag, 0, params, object,
                                                                     damage);
}

/* ai_setAttackAtFrontPanel(r5 = attacking object, r7 = its AI attack vars)
 * r4 and r6 are restored because the original saves them around the spawn call. */
Next ai_setAttackAtFrontPanel(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    set_attack_at_front_panel(G(BattleObject, R5), G(Rec_issue_front_panel_attack_tick_attackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}
