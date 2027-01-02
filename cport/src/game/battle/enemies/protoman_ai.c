/*
 * battle/enemies/protoman_ai.c
 * The AI of ProtoMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_aiDispatchScriptHandler ── */
/* battle_aiDispatchScriptHandler: 080FB9DC-080FBA0C THUMB, bn6f asm31.s:154814
 *   Picks the AI script handler for the battle object in r5 and calls it.
 *   Handler gets r0 = script id, r5 = battle object, r6 = AI state, r7 = AI state + 0xA0.
 *   Returns to the caller with r6, r7, lr as they were on entry.
 */

/* the handlers of off_80FB9F8 (typed functions, called directly) */
u32 set_ai_script_by_difficulty(BattleObject *battle_object, AIState *ai_state, u32 incoming_difficulty);
void proto_man_ai_turn(BattleObject *battleObject, AIState *aiState, AIAttackVars *attackVars, u32 *seedSign);
void protoman_tick_turn(BattleObject *battle, AIState *ai, AIAttackVars *attack_vars, u32 incoming_difficulty);
void ai_turn_update_sub_80FBB34(AIState *ai_state, BattleObject *battle_obj, AIAttackVars *attack_vars,
                                u32 incoming_difficulty);
void ai_advance_state(BattleObject *battle, AIState *state, AIAttackVars *attackVars, u32 difficulty);

/* Selectors of off_80FB9F8 (a byte offset; the ROM words, in order: 0x080fba0d, 0x080fba25, 0x080fba9b, 0x080fbb35, 0x080fbbcb). */
enum {
    RUN_BATTLE_AI_SET_SCRIPT_BY_DIFFICULTY = 0,
    RUN_AI_PROTO_MAN_CHOOSE_NEXT_ATTACK_80FBA24 = 4,
    RUN_AI_PROTO_MAN_TICK_TURN_AND_CHOOSE_ATTACK_80FBA9A = 8,
    RUN_AI_PROTO_MAN_CHOOSE_AGGRESSIVE_ATTACK_80FBB34 = 12,
    RUN_AI_PROTO_MAN_ADVANCE_ATTACK_PLAN_80FBBCA = 16,
};

static void dispatch_ai_script(BattleObject *battle_obj, u32 incoming_difficulty) {
    AIDataBlocks *blocks = (AIDataBlocks *)battle_obj->AIDataPtr;
    AIState *ai_state = &blocks->State;
    AIAttackVars *attack_vars = &blocks->AttackVars;
    u32 script_id = ai_state->ScriptId;

    switch (script_id) {
    case RUN_BATTLE_AI_SET_SCRIPT_BY_DIFFICULTY:
        set_ai_script_by_difficulty(battle_obj, ai_state, incoming_difficulty);
        break;
    case RUN_AI_PROTO_MAN_CHOOSE_NEXT_ATTACK_80FBA24: {
        u32 seedSign = 0;
        proto_man_ai_turn(battle_obj, ai_state, attack_vars, &seedSign);
        break;
    }
    case RUN_AI_PROTO_MAN_TICK_TURN_AND_CHOOSE_ATTACK_80FBA9A:
        protoman_tick_turn(battle_obj, ai_state, attack_vars, incoming_difficulty);
        break;
    case RUN_AI_PROTO_MAN_CHOOSE_AGGRESSIVE_ATTACK_80FBB34:
        ai_turn_update_sub_80FBB34(ai_state, battle_obj, attack_vars, incoming_difficulty);
        break;
    case RUN_AI_PROTO_MAN_ADVANCE_ATTACK_PLAN_80FBBCA:
        ai_advance_state(battle_obj, ai_state, attack_vars, incoming_difficulty);
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf714b500) */
        break;
    }
}

Next battle_aiDispatchScriptHandler(void) {
    /* The original pushes r6, r7, lr and pops them on return. Save the caller's
     * values, run the dispatch, then restore them so the caller sees no change. */
    u32 caller_lr = LR, caller_r6 = R6, caller_r7 = R7;

    dispatch_ai_script(G(BattleObject, R5), R2);

    R6 = caller_r6;
    R7 = caller_r7;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_aiSetScriptByDifficulty ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);

/* Pick the AI script for this enemy according to the AI difficulty tier and
 * store its id in the AI state. Returns the address of the script id table,
 * which the original hands back to its caller. */
u32 set_ai_script_by_difficulty(BattleObject *battle_object, AIState *ai_state, u32 incoming_difficulty) {
    u32 tier = get_ai_difficulty_tier(battle_object, incoming_difficulty).tier;
    const u8 *script_ids = dword_80FBA20; /* one script id byte per tier */

    ai_state->ScriptId = script_ids[tier];
    return (uintptr_t)script_ids;
}

Next battle_aiSetScriptByDifficulty(void) {
    set_ai_script_by_difficulty(G(BattleObject, R5), G(AIState, R6), R2);
    RETURN_TO_CALLER();
}

/* ── ai_protoManChooseNextAttack_80FBA24 ── */
PositiveRngResult step_positive_rng(void);
void init_proto_man_attack_0A(AIAttackVars *attack_vars, BattleObject *object);
void init_ai_attack_vars_ai_protoManInitAttack(AIAttackVars *attackVars, BattleObject *battleObj);
void start_proto_attack3(AIAttackVars *vars, BattleObject *attack_param);

void start_panel_choose_attack_ai_startPanelChooseAttack(BattleObject *obj, AIAttackVars *attackVars);
/* generated wrapper: ai_startPanelChooseAttack calls its typed function start_panel_choose_attack_ai_startPanelChooseAttack directly (C values, no guest registers) */
static inline void call_ai_startPanelChooseAttack(BattleObject *obj, AIAttackVars *attackVars) {
    start_panel_choose_attack_ai_startPanelChooseAttack(obj, attackVars);
}

enum {
    TURNS_PER_CYCLE = 4,                                      /* turn count at which the cycle ends */
    ATTACKS_BEFORE_ATTACK3 = 2,                               /* attack count at which attack 3 starts */
    STEPS_BEFORE_INIT_ATTACK = 1,                             /* step count at which the ProtoMan attack starts */
    STEP_ROLL_MASK_ai_protoManChooseNextAttack_80FBA24 = 0xF, /* random roll of 0-15 */
    STEP_ROLL_LIMIT = 12                                      /* rolls below this advance the step counter */
};

/* ai_protoManChooseNextAttack_80FBA24: per-turn AI decision for a battle object.
 * Counts turns and attacks, then starts the next attack. Once the object is at or
 * below half its max HP, the AI switches to the attack script. */

/* Switches to the attack script once HP is at or below half of max HP. Returns
 * the current HP if not switched, else the new script id. */
static u32 switch_to_script8_if_low_hp(BattleObject *battleObject, AIState *aiState) {
    u32 halfMaxHp = battleObject->MaxHP >> 1;
    u32 hp = battleObject->HP;

    if (halfMaxHp < hp) {
        return hp;
    }

    aiState->ScriptId = AI_SCRIPT_ATTACK;
    /* one word clears the turn, attack and step counters and the aggression flag */
    *(u32 *)&aiState->TurnCounter = 0;
    /* one halfword clears the substate and the attack decision flag */
    *(u16 *)&aiState->SubState = 0;
    return AI_SCRIPT_ATTACK;
}

/* seedSign receives the sign word of the RNG step on the paths that roll; it is
 * written before the attack is started and left alone on the other paths. */
void proto_man_ai_turn(BattleObject *battleObject, AIState *aiState, AIAttackVars *attackVars, u32 *seedSign) {
    if (aiState->TurnCounter < TURNS_PER_CYCLE) {
        /* Early in the cycle: advance the turn counter by 1 or 2, then pick a panel attack. */
        PositiveRngResult rng = step_positive_rng();
        *seedSign = rng.seed_sign;
        aiState->TurnCounter += (rng.value & 1) + 1;
        call_ai_startPanelChooseAttack(battleObject, attackVars);
        switch_to_script8_if_low_hp(battleObject, aiState);
        return;
    }

    /* End of the turn cycle: restart the turn count. */
    aiState->TurnCounter = 0;

    if (aiState->AttackCounter >= ATTACKS_BEFORE_ATTACK3) {
        /* Third attack in the cycle: reset the attack count and start the follow-up attack. */
        aiState->AttackCounter = 0;
        start_proto_attack3(attackVars, battleObject);
    } else {
        aiState->AttackCounter++;

        if (aiState->StepCounter >= STEPS_BEFORE_INIT_ATTACK) {
            /* Step cycle complete: reset steps and start the ProtoMan attack. */
            aiState->StepCounter = 0;
            init_ai_attack_vars_ai_protoManInitAttack(attackVars, battleObject);
        } else {
            /* Mid-cycle: a low enough random roll advances the step counter. */
            PositiveRngResult rng = step_positive_rng();
            *seedSign = rng.seed_sign;
            if ((rng.value & STEP_ROLL_MASK_ai_protoManChooseNextAttack_80FBA24) < STEP_ROLL_LIMIT) {
                aiState->StepCounter++;
            }
            init_proto_man_attack_0A(attackVars, battleObject);
        }
    }

    switch_to_script8_if_low_hp(battleObject, aiState);
}

/* Adapter. */
Next ai_protoManChooseNextAttack_80FBA24(void) {
    u32 savedR4 = R4;
    proto_man_ai_turn(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R3);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── ai_protoManTickTurnAndChooseAttack_80FBA9A ── */
u32 check_opponent_on_marked_panels(BattleObject *battle_obj);
PositiveRngResult step_positive_rng(void);
AIAttackVars *setup_proto_man_attack_0A(AIAttackVars *attack_vars, BattleObject *object, u32 incoming_difficulty);
AIAttackVars *setup_protoman_attack(AIAttackVars *attackVars, BattleObject *battleObj, u32 incomingDifficulty);
AIAttackVars *setup_proto_attack3(AIAttackVars *vars, BattleObject *object, u32 incoming_difficulty);
AIAttackVars *init_ai_attack_vars_aiAttack_initVarsAndTarget_80FBF54(BattleObject *battle_object, AIAttackVars *ai_vars,
                                                                     u32 incoming_difficulty);
void start_panel_choose_attack_ai_startPanelChooseAttack(BattleObject *obj, AIAttackVars *attackVars);

/* ai_protoManTickTurnAndChooseAttack_80FBA9A: ProtoMan's per-turn AI update. */

enum {
    TURNS_BEFORE_TURN_ATTACK = 2,
    TURN_ROLL_MASK_ai_protoManTickTurnAndChooseAttack_80FBA9A = 0xF,
    TURN_ROLL_COUNT_LIMIT = 0xE, /* rolls below this advance the turn counter */
    PANEL_ATTACKS_PER_STEP = 3,
    STEPS_BEFORE_ATTACK3 = 2
};

/* While HP is still above half of max HP, switch the AI to the wait script
 * and clear its counters and sub-state. */
static void wait_while_above_half_hp(BattleObject *battle, AIState *ai) {
    if ((battle->MaxHP >> 1) >= battle->HP) {
        return;
    }
    ai->ScriptId = AI_SCRIPT_WAIT;
    *(u32 *)&ai->TurnCounter = 0; /* all three counters and the aggression flag */
    *(u16 *)&ai->SubState = 0;    /* sub-state and attack decision flag */
}

/* Pick and start ProtoMan's next attack. */
static void start_next_attack(BattleObject *battle, AIState *ai, AIAttackVars *attack_vars, u32 incoming_difficulty) {
    if (check_opponent_on_marked_panels(battle) != 0) {
        /* After two counted turns, reset the turn counter and start the turn attack. */
        if (ai->TurnCounter >= TURNS_BEFORE_TURN_ATTACK) {
            ai->TurnCounter = 0;
            init_ai_attack_vars_aiAttack_initVarsAndTarget_80FBF54(battle, attack_vars, incoming_difficulty);
            return;
        }
        /* Otherwise count this turn unless the roll is one of the two highest. */
        PositiveRngResult turn_roll = step_positive_rng();
        incoming_difficulty = turn_roll.seed_shl1;
        if ((turn_roll.value & TURN_ROLL_MASK_ai_protoManTickTurnAndChooseAttack_80FBA9A) < TURN_ROLL_COUNT_LIMIT) {
            ai->TurnCounter++;
        }
    }

    /* While the attack counter is low, grow it by 1 or 2 and use the panel attack. */
    if (ai->AttackCounter < PANEL_ATTACKS_PER_STEP) {
        PositiveRngResult bump_roll = step_positive_rng();
        ai->AttackCounter += (bump_roll.value & 1) + 1;
        start_panel_choose_attack_ai_startPanelChooseAttack(battle, attack_vars);
        return;
    }

    /* Attack counter is full: reset it and advance the step counter. */
    ai->AttackCounter = 0;
    if (ai->StepCounter >= STEPS_BEFORE_ATTACK3) {
        ai->StepCounter = 0;
        setup_proto_attack3(attack_vars, battle, incoming_difficulty);
        return;
    }
    PositiveRngResult step_roll = step_positive_rng();
    ai->StepCounter += (step_roll.value & 1) + 1;

    /* Toggle the sub-state and start the matching ProtoMan attack. */
    u8 old_sub_state = ai->SubState;
    ai->SubState = old_sub_state ^ 1;
    if (old_sub_state != 0) {
        setup_protoman_attack(attack_vars, battle, step_roll.seed_shl1);
    } else {
        setup_proto_man_attack_0A(attack_vars, battle, step_roll.seed_shl1);
    }
}

/* One AI turn step: start an attack, then check whether to wait. */
void protoman_tick_turn(BattleObject *battle, AIState *ai, AIAttackVars *attack_vars, u32 incoming_difficulty) {
    start_next_attack(battle, ai, attack_vars, incoming_difficulty);
    wait_while_above_half_hp(battle, ai);
}

Next ai_protoManTickTurnAndChooseAttack_80FBA9A(void) {
    protoman_tick_turn(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── ai_protoManChooseAggressiveAttack_80FBB34 ── */
PositiveRngResult step_positive_rng(void);
AIAttackVars *setup_proto_man_attack_0A(AIAttackVars *attack_vars, BattleObject *object, u32 incoming_difficulty);
AIAttackVars *setup_protoman_attack(AIAttackVars *attackVars, BattleObject *battleObj, u32 incomingDifficulty);
AIAttackVars *setup_proto_attack3(AIAttackVars *vars, BattleObject *object, u32 incoming_difficulty);
void init_proto_man_panel_attack(BattleObject *battle_obj, AIAttackVars *ai_vars);
void start_panel_choose_attack_ai_startPanelChooseAttack(BattleObject *obj, AIAttackVars *attackVars);

enum {
    TURNS_BEFORE_ATTACK_CYCLE = 3,
    ATTACKS_BEFORE_ATTACK_3 = 2,
    AGGRESSION_FOR_PANEL_ATTACK = 4,
    RNG_ROLL_MASK = 0xF,
    RNG_BONUS_ROLL_LIMIT = 12, /* rolls below this give the extra counter step */
    LOW_HP_AI_SCRIPT = 0x10
};

/* Every third turn: rotate through attack 0A, the 0xC attack and attack 3.
 * The difficulty value handed to the attack setup is replaced by the RNG's
 * shifted old seed when a roll is made first. */
static void attack_cycle(AIState *ai, BattleObject *battle_obj, AIAttackVars *attack_vars, u32 incoming_difficulty) {
    ai->TurnCounter = 0;

    if (ai->AttackCounter >= ATTACKS_BEFORE_ATTACK_3) {
        ai->AttackCounter = 0;
        setup_proto_attack3(attack_vars, battle_obj, incoming_difficulty);
        return;
    }
    ai->AttackCounter++;

    if (ai->StepCounter >= 1) {
        ai->StepCounter = 0;
        setup_protoman_attack(attack_vars, battle_obj, incoming_difficulty);
        return;
    }

    PositiveRngResult rng = step_positive_rng();
    if ((rng.value & RNG_ROLL_MASK) < RNG_BONUS_ROLL_LIMIT) {
        ai->StepCounter++;
    }

    setup_proto_man_attack_0A(attack_vars, battle_obj, rng.seed_shl1);
}

/* Other turns: build up aggression with panel-choosing attacks, then unleash the panel attack. */
static void aggression_cycle(AIState *ai, BattleObject *battle_obj, AIAttackVars *attack_vars) {
    ai->TurnCounter++;

    if (ai->AggressionFlag >= AGGRESSION_FOR_PANEL_ATTACK) {
        ai->AggressionFlag = 0;
        init_proto_man_panel_attack(battle_obj, attack_vars);
        return;
    }
    ai->AggressionFlag++;

    if ((step_positive_rng().value & RNG_ROLL_MASK) < RNG_BONUS_ROLL_LIMIT) {
        ai->AggressionFlag++;
    }

    start_panel_choose_attack_ai_startPanelChooseAttack(battle_obj, attack_vars);
}

/* At half HP or less, switch to the low-HP script and reset its counters. */
static void finish_turn(AIState *ai, const BattleObject *battle_obj) {
    u32 max_hp = battle_obj->MaxHP;
    u32 hp = battle_obj->HP;

    if ((max_hp >> 1) < hp) {
        return;
    }

    ai->ScriptId = LOW_HP_AI_SCRIPT;
    /* one word store clears the turn, attack, step and aggression counters */
    *(u32 *)&ai->TurnCounter = 0;
    /* one halfword store clears the substate and the attack decision flag */
    *(u16 *)&ai->SubState = 0;
}

/* Proto Man's AI turn: start one attack, then check for the low-HP script change. */
void ai_turn_update_sub_80FBB34(AIState *ai_state, BattleObject *battle_obj, AIAttackVars *attack_vars,
                                u32 incoming_difficulty) {
    if (ai_state->TurnCounter >= TURNS_BEFORE_ATTACK_CYCLE) {
        attack_cycle(ai_state, battle_obj, attack_vars, incoming_difficulty);
    } else {
        aggression_cycle(ai_state, battle_obj, attack_vars);
    }

    finish_turn(ai_state, battle_obj);
}

Next ai_protoManChooseAggressiveAttack_80FBB34(void) {
    u32 saved_r4 = R4;
    ai_turn_update_sub_80FBB34(G(AIState, R6), G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_protoManAdvanceAttackPlan_80FBBCA ── */
u32 check_opponent_on_marked_panels(BattleObject *battle_obj);
PositiveRngResult step_positive_rng(void);
AIAttackVars *setup_proto_man_attack_0A(AIAttackVars *attack_vars, BattleObject *object, u32 incoming_difficulty);
AIAttackVars *setup_protoman_attack(AIAttackVars *attackVars, BattleObject *battleObj, u32 incomingDifficulty);
AIAttackVars *setup_proto_attack3(AIAttackVars *vars, BattleObject *object, u32 incoming_difficulty);
void init_proto_man_panel_attack(BattleObject *battle_obj, AIAttackVars *ai_vars);
AIAttackVars *init_ai_attack_vars_aiAttack_initVarsAndTarget_80FBF54(BattleObject *battle_object, AIAttackVars *ai_vars,
                                                                     u32 incoming_difficulty);

void start_panel_choose_attack_ai_startPanelChooseAttack(BattleObject *obj, AIAttackVars *attackVars);
/* generated wrapper: ai_startPanelChooseAttack calls its typed function start_panel_choose_attack_ai_startPanelChooseAttack directly (C values, no guest registers) */
static inline void call_ai_startPanelChooseAttack_sub_80FBBCA(BattleObject *obj, AIAttackVars *attackVars) {
    start_panel_choose_attack_ai_startPanelChooseAttack(obj, attackVars);
}

enum {
    MARKED_TURNS_BEFORE_ATTACK = 2,                       /* turns counted on a marked panel before the turn attack */
    ROLL_MASK_ai_protoManAdvanceAttackPlan_80FBBCA = 0xF, /* random rolls are out of 16 */
    TURN_COUNT_ROLL_LIMIT = 0xE,                          /* rolls below this count the turn */
    PANEL_ATTACK_ROLL_LIMIT = 8,                          /* rolls below this pick the panel attack */
    ATTACKS_PER_STEP = 2,                                 /* attack count that advances the step counter */
    STEPS_BEFORE_ATTACK3_ai_protoManAdvanceAttackPlan_80FBBCA = 2 /* step count that triggers attack 3 */
};

/* Picks ProtoMan's next attack from the turn, attack and step counters, then switches the AI
 * to the movement script if his HP is above half of the maximum.
 * difficulty is handed on to the attack setup routines. */
void ai_advance_state(BattleObject *battle, AIState *state, AIAttackVars *attackVars, u32 difficulty) {
    bool attackStarted = false;

    if (check_opponent_on_marked_panels(battle) != 0) {
        if (state->TurnCounter >= MARKED_TURNS_BEFORE_ATTACK) {
            state->TurnCounter = 0;
            init_ai_attack_vars_aiAttack_initVarsAndTarget_80FBF54(battle, attackVars, difficulty);
            attackStarted = true;
        } else {
            PositiveRngResult roll = step_positive_rng();
            difficulty = roll.seed_shl1;
            if ((roll.value & ROLL_MASK_ai_protoManAdvanceAttackPlan_80FBBCA) < TURN_COUNT_ROLL_LIMIT) {
                state->TurnCounter++;
            }
        }
    }

    if (!attackStarted) {
        if (state->AttackCounter < ATTACKS_PER_STEP) {
            state->AttackCounter++;
            if ((step_positive_rng().value & ROLL_MASK_ai_protoManAdvanceAttackPlan_80FBBCA) <
                PANEL_ATTACK_ROLL_LIMIT) {
                init_proto_man_panel_attack(battle, attackVars);
            } else {
                /* panel-choose attack: counts as one or two attacks */
                state->AttackCounter += (step_positive_rng().value & 1) + 1;
                call_ai_startPanelChooseAttack_sub_80FBBCA(battle, attackVars);
            }
        } else {
            state->AttackCounter = 0;
            if (state->StepCounter < STEPS_BEFORE_ATTACK3_ai_protoManAdvanceAttackPlan_80FBBCA) {
                PositiveRngResult roll = step_positive_rng();
                difficulty = roll.seed_shl1;
                state->StepCounter += (roll.value & 1) + 1;

                /* alternate between the two attacks */
                u8 previousSubState = state->SubState;
                state->SubState = previousSubState ^ 1;
                if (previousSubState != 0) {
                    setup_protoman_attack(attackVars, battle, difficulty);
                } else {
                    setup_proto_man_attack_0A(attackVars, battle, difficulty);
                }
            } else {
                state->StepCounter = 0;
                setup_proto_attack3(attackVars, battle, difficulty);
            }
        }
    }

    if ((battle->MaxHP >> 1) < battle->HP) {
        state->ScriptId = AI_SCRIPT_MOVE;

        /* one word store clears TurnCounter through AggressionFlag; like the console, it
         * lands on the word boundary */
        u8 *counters = &state->TurnCounter;
        counters -= (uintptr_t)counters & (sizeof(u32) - 1);
        *(u32 *)counters = 0;

        /* one halfword store clears SubState and AttackDecisionFlag, on the halfword boundary */
        u8 *subStateFlags = &state->SubState;
        subStateFlags -= (uintptr_t)subStateFlags & (sizeof(u16) - 1);
        *(u16 *)subStateFlags = 0;
    }
}

/* ai_protoManAdvanceAttackPlan_80FBBCA: AI state step, r5 = battle object, r6 = AI state, r7 = attack variables. */
Next ai_protoManAdvanceAttackPlan_80FBBCA(void) {
    u32 savedR4 = R4;
    ai_advance_state(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R2);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseClearExtraVar_80FBC8A ── */
void dispatch_phase_unless_paused(BattleObject *object, u32 linkedSpawnZ);

/* Run the battle object's current phase handler (unless paused), then, if the
 * object is on the settle animation, clear the second extra-variable word if it
 * is set. The handler's value is replaced with 0 only when the word is cleared. */
static void dispatch_phase_and_clear_extra_var(BattleObject *object, u32 handler_context, u32 *handler_value) {
    dispatch_phase_unless_paused(object, handler_context);

    if (object->CurAnim == CUR_ANIM_SETTLE && object->ExtraWord64 != 0) {
        object->ExtraWord64 = 0;
        *handler_value = 0;
    }
}

/* battleObject_dispatchPhaseClearExtraVar_80FBC8A(r3, r5 = battle object) -> r1; other outputs come from the phase handler */
Next battleObject_dispatchPhaseClearExtraVar_80FBC8A(void) {
    u32 saved_r5 = R5;
    dispatch_phase_and_clear_extra_var(G(BattleObject, R5), R3, &R1);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_finishAttack ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

enum {
    ATTACK_OBJECT_FLAG_battle_finishAttack = 0x40, /* object flag dropped when the attack ends */
    IDLE_SELF_COLLISION_TYPE_battle_finishAttack = 1,
    IDLE_TARGET_COLLISION_TYPE_battle_finishAttack = 2,
    IDLE_HIT_MODIFIER_BASE_battle_finishAttack = 3,
    IDLE_COLLISION_REGION_battle_finishAttack = 1
};

typedef struct {
    u32 panel_state;  /* 0 if ExtraWord64 was cleared, else what releasing the panel returned */
    u32 checkedIndex; /* address of the object's sprite data, from the flip update */
} FinishAttackResult_battle_finishAttack;

/* Wrap up a battle object's attack: reset its collision to the idle setup,
 * restore its facing, release the panel it had reserved and clear ExtraWord64. */
static FinishAttackResult_battle_finishAttack finish_attack_battle_finishAttack(BattleObject *object) {
    clear_object_flags(ATTACK_OBJECT_FLAG_battle_finishAttack, object);
    claim_status_slot(0, 0, object);
    update_collision_data(object, IDLE_HIT_MODIFIER_BASE_battle_finishAttack,
                          IDLE_SELF_COLLISION_TYPE_battle_finishAttack, IDLE_TARGET_COLLISION_TYPE_battle_finishAttack);
    set_collision_region_object_setCollisionRegion(object, IDLE_COLLISION_REGION_battle_finishAttack);

    /* The low halfword of the damage word becomes the self damage, and its
     * low byte also goes into the counter disabler field. */
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;
    CollisionData *collision = object->CollisionDataPtr;
    collision->SelfDamage = damage;
    collision->StaminaDamageCounterDisabler = damage;

    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    /* the header keeps the attack variables as raw bytes */
    AIAttackVars *attack_vars = (AIAttackVars *)object->AIDataPtr->AttackVars;
    u32 panel_x = attack_vars->TargetPanelX;
    u32 panel_y = attack_vars->TargetPanelY;
    RemovePanelReserveOutcome released = release_panel_reservation(panel_x, panel_y, (uintptr_t)object);

    FinishAttackResult_battle_finishAttack result;
    result.checkedIndex = released.checkedIndex;
    result.panel_state = released.result.panel_flags_or_owner;
    if (object->ExtraWord64 != 0) {
        object->ExtraWord64 = 0;
        result.panel_state = 0;
    }
    return result;
}

/* battle_finishAttack(r5 = battle object) */
Next battle_finishAttack(void) {
    FinishAttackResult_battle_finishAttack result = finish_attack_battle_finishAttack(G(BattleObject, R5));
    R1 = result.panel_state;
    R3 = result.checkedIndex;
    RETURN_TO_CALLER();
}

/* ── ai_getStartPanelChooseAttackTierByte_80FBCF2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 tier_value;
} call_sub_800FE28_result_sub_80FBCF2;
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline call_sub_800FE28_result_sub_80FBCF2 call_sub_800FE28_sub_80FBCF2(u8 *tier_params, BattleObject *object) {
    u32 result = read_ai_tier_byte(tier_params, object);
    return (call_sub_800FE28_result_sub_80FBCF2){result};
}

/* Run ai_getTableByteByDifficultyTier_800FE28 for the given object with this routine's fixed parameter word
 * (bytes 0x14, 0x10, 0x0E, 0x0C at dword_80FBD00) and return the tier value it reads. */
u32 run_800FE28_with_80FBD00_params(BattleObject *object) {
    return call_sub_800FE28_sub_80FBCF2(dword_80FBD00, object).tier_value;
}

/* ai_getStartPanelChooseAttackTierByte_80FBCF2(r5 = object) -> r0 */
Next ai_getStartPanelChooseAttackTierByte_80FBCF2(void) {
    R0 = run_800FE28_with_80FBD00_params(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getProtoManAttack0ATierByte_80FBD04 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The ROM table dword_80FBD14 has one byte for each enemy AI difficulty tier, lowest first:
 * 20, 16, 14, 12. An AI version above the last tier reads the bytes after it. */

/* Pick the ProtoMan attack 0A value for the AI difficulty tier of the given
 * battle object. */
u32 lookup_with_fixed_params(BattleObject *tier_source) {
    return read_ai_tier_byte(dword_80FBD14, tier_source);
}

/* ai_getProtoManAttack0ATierByte_80FBD04(object in R5) -> R0 */
Next ai_getProtoManAttack0ATierByte_80FBD04(void) {
    R0 = lookup_with_fixed_params(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getProtoManAttack0aTableByte_80FBD18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FBD18(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Look up the difficulty-tier table byte for the given object, using this
 * routine's 4-byte table (bytes 0x10, 0x0E, 0x0C, 0x0A), and return it. */
u32 lookup_from_table_80FBD28(BattleObject *object) {
    return call_sub_800FE28_sub_80FBD18(dword_80FBD28, object);
}

/* ai_getProtoManAttack0aTableByte_80FBD18(r5 = object) -> r0 */
Next ai_getProtoManAttack0aTableByte_80FBD18(void) {
    R0 = lookup_from_table_80FBD28(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sound_playCue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* tierByte: the AI difficulty tier byte; lookupScratch: left behind by the lookup, unused here */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sound_playCue(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* sound_playCue: 080FBD2C-080FBD40 THUMB, bn6f asm31.s:155292.
 * Looks up the AI difficulty tier byte for the given tier index, using the cue
 * descriptor at dword_80FBD3C, and returns that byte. */
u32 sound_play_cue(BattleObject *tierIndex) {
    return call_sub_800FE28_sound_playCue(dword_80FBD3C, tierIndex);
}

/* sound_playCue(tier index in R5) -> R0 */
Next sound_playCue(void) {
    R0 = sound_play_cue(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_protoManReadDifficultyParamA_80FBD40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FBD40(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Reads one byte of the AI difficulty tier table for tier_index, passing the fixed
 * table entry dword_80FBD50 as the first argument. Returns the byte read. */
u32 read_difficulty_tier_byte(BattleObject *tier_index) {
    return call_sub_800FE28_sub_80FBD40(dword_80FBD50, tier_index);
}

/* ai_protoManReadDifficultyParamA_80FBD40: entry point. Reads the difficulty tier byte for the index in the
 * incoming argument register and returns it. */
Next ai_protoManReadDifficultyParamA_80FBD40(void) {
    R0 = read_difficulty_tier_byte(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_rollAiAttackRandomDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_rollAiAttackRandomDuration(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Looks up one byte of the AI difficulty tier table for the given tier index.
 * The table address is passed as the first argument, the index as the second. */
u32 roll_ai_attack_random_duration(BattleObject *table_index) {
    return call_sub_800FE28_battle_rollAiAttackRandomDuration(dword_80FBD64, table_index);
}

/* battle_rollAiAttackRandomDuration(table index = r5, lr = return address) -> r0 */
Next battle_rollAiAttackRandomDuration(void) {
    R0 = roll_ai_attack_random_duration(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getProtoManInitAttackTierByte_80FBD68 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FBD68(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Run ai_getTableByteByDifficultyTier_800FE28 on this object with the 4-byte table at dword_80FBD78
 * (bytes 0x14, 0x10, 0x0E, 0x0C) and return its tier byte. */
u32 lookup_with_table_80FBD78(BattleObject *object) {
    return call_sub_800FE28_sub_80FBD68(dword_80FBD78, object);
}

/* ai_getProtoManInitAttackTierByte_80FBD68(r5 = object) -> r0 */
Next ai_getProtoManInitAttackTierByte_80FBD68(void) {
    R0 = lookup_with_table_80FBD78(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_protoManGetInitAttackTierByte_80FBD7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FBD7C(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Calls ai_getTableByteByDifficultyTier_800FE28 for the object, passing it the 4-byte parameter
 * table at dword_80FBD8C, and returns the tier value it reads. */
u32 read_difficulty_param_c(BattleObject *object) {
    return call_sub_800FE28_sub_80FBD7C(dword_80FBD8C, object);
}

/* ai_protoManGetInitAttackTierByte_80FBD7C(object) -> result */
Next ai_protoManGetInitAttackTierByte_80FBD7C(void) {
    R0 = read_difficulty_param_c(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_protoManGetAttack3TierByteA_80FBD90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FBD90(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Read the AI difficulty tier byte for the battle object from this
 * function's 4-byte table (bytes 0x14, 0x10, 0x0E, 0x0C). */
u32 lookup_object_table_value_sub_80FBD90(BattleObject *obj) {
    return call_sub_800FE28_sub_80FBD90(dword_80FBDA0, obj);
}

/* ai_protoManGetAttack3TierByteA_80FBD90(battle object) -> difficulty parameter */
Next ai_protoManGetAttack3TierByteA_80FBD90(void) {
    R0 = lookup_object_table_value_sub_80FBD90(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_protoManGetAttack3TierByteB_80FBDA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 tier_byte;
} call_sub_800FE28_result_sub_80FBDA4;
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline call_sub_800FE28_result_sub_80FBDA4 call_sub_800FE28_sub_80FBDA4(u8 *table_addr, BattleObject *index) {
    u32 result = read_ai_tier_byte(table_addr, index);
    return (call_sub_800FE28_result_sub_80FBDA4){result};
}

/* Run ai_getTableByteByDifficultyTier_800FE28 for the object with this routine's 4-byte parameter table
 * (bytes 0x14, 0x10, 0x0E, 0x0C) and return its result. */
u32 lookup_with_local_table(BattleObject *object_index) {
    return call_sub_800FE28_sub_80FBDA4(dword_80FBDB4, object_index).tier_byte;
}

/* ai_protoManGetAttack3TierByteB_80FBDA4(object index) -> tier byte */
Next ai_protoManGetAttack3TierByteB_80FBDA4(void) {
    R0 = lookup_with_local_table(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_getTierByte_80FBDB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80FBDB8(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Look up the difficulty tier byte for the object, using this routine's own
 * data word (dword_80FBDC8 = 0x0C0E1014) as the table base, and return it. */
u32 apply_dword_80FBDC8(BattleObject *object) {
    return call_sub_800FE28_sub_80FBDB8(dword_80FBDC8, object);
}

/* aiAttack_getTierByte_80FBDB8(r5 = object) -> r0 */
Next aiAttack_getTierByte_80FBDB8(void) {
    R0 = apply_dword_80FBDC8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getAttackBoost2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getAttackBoost2(u32 valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(G(u8, valuesByTier), tier_source);
}

/* Look up an AI attack boost for the actor, using the four-byte table
 * {20, 16, 14, 12} at dword_80FBDDC. ai_getTableByteByDifficultyTier_800FE28 picks the value. */
u32 get_attack_boost2(BattleObject *actor) {
    return call_sub_800FE28_ai_getAttackBoost2(A_dword_80FBDDC, actor);
}

/* ai_getAttackBoost2(r5 = actor) -> r0 */
Next ai_getAttackBoost2(void) {
    R0 = get_attack_boost2(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_rollAttackTimerCycles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_rollAttackTimerCycles(u32 valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(G(u8, valuesByTier), tier_source);
}

/* Roll the number of attack-timer cycles for this AI.
 * ai_getTableByteByDifficultyTier_800FE28 picks the value for `obj` from the 4-byte table at dword_80FBDF0
 * (bytes 2, 4, 4, 4). */
u32 roll_attack_timer_cycles(BattleObject *obj) {
    return call_sub_800FE28_ai_rollAttackTimerCycles(A_dword_80FBDF0, obj);
}

/* ai_rollAttackTimerCycles(r5 = battle object) -> r0 = cycle count */
Next ai_rollAttackTimerCycles(void) {
    R0 = roll_attack_timer_cycles(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_protoCheckOpponentOnMarkedPanels ── */
FindPlayerResult find_player_actor(u32 alliance);

enum {
    MARKED_PANELS_PER_ALLIANCE = 3,
};

/* ai_protoCheckOpponentOnMarkedPanels: returns 1 if the opponent of the given
 * battle object stands on one of the marked panels for its alliance, else 0. */
u32 check_opponent_on_marked_panels(BattleObject *battle_obj) {
    BattleObject *opponent = find_player_actor(battle_obj->Alliance ^ 1).actor;

    u32 opponent_panel_x = opponent->PanelX;
    u32 opponent_panel_y = opponent->PanelY;

    /* The marked-panel table holds three (x, y) pairs for each alliance. */
    for (u32 i = 0; i < MARKED_PANELS_PER_ALLIANCE; i++) {
        const Rec_byte_80FBE40 *marked_panel = &byte_80FBE40[battle_obj->Alliance * MARKED_PANELS_PER_ALLIANCE + i];
        u32 marked_x = marked_panel->unk_00;
        u32 marked_y = marked_panel->unk_01;
        if (marked_x == opponent_panel_x && marked_y == opponent_panel_y) {
            return 1;
        }
    }
    return 0;
}

Next ai_protoCheckOpponentOnMarkedPanels(void) {
    R0 = check_opponent_on_marked_panels(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_startPanelChooseAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_800FE28_with_80FBD00_params(BattleObject *object);
/* generated wrapper: ai_getStartPanelChooseAttackTierByte_80FBCF2 calls its typed function run_800FE28_with_80FBD00_params directly (C values, no guest registers) */
static inline u32 call_sub_80FBCF2(BattleObject *object) {
    return run_800FE28_with_80FBD00_params(object);
}

void start_attack4(u32 action, u32 object);
/* generated wrapper: object_setAttack4 calls its typed function start_attack4 directly (C values, no guest registers) */
static inline void call_object_setAttack4_ai_startPanelChooseAttack(u32 action, u32 object) {
    start_attack4(action, object);
}

enum { PANEL_CHOOSE_ATTACK_STATE = 9 };

/* Install Judgeman's panel chooser and set the attack duration by AI difficulty. */
void start_panel_choose_attack_ai_startPanelChooseAttack(BattleObject *obj, AIAttackVars *attackVars) {
    attackVars->PanelChooseCallback = A_judgemanChoosePanel_80FCCBC + 1; /* Thumb function pointer */
    attackVars->AttackDuration = call_sub_80FBCF2(obj);

    call_object_setAttack4_ai_startPanelChooseAttack(PANEL_CHOOSE_ATTACK_STATE, (uintptr_t)obj);
}

/* ai_startPanelChooseAttack(r5 = battle object, r7 = AI attack vars) */
Next ai_startPanelChooseAttack(void) {
    start_panel_choose_attack_ai_startPanelChooseAttack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_initProtoManAttack0A ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_versioned_attack_damage(u32 attack_index, BattleObject *battle_object);
u32 lookup_with_fixed_params(BattleObject *table_index);
u32 lookup_from_table_80FBD28(BattleObject *object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum { PROTO_MAN_DAMAGE_PARAMS_INDEX = 0, PROTO_MAN_ATTACK_0A_ACTION = 0xA };

/* Initialize ProtoMan's attack-0A AI state in attack_vars for the battle object.
 * Returns the attack vars that the damage parameters were stored in. */
AIAttackVars *setup_proto_man_attack_0A(AIAttackVars *attack_vars, BattleObject *object, u32 incoming_difficulty) {
    AIAttackVars *damage_vars;

    /* Difficulty tier comes from the battle's AI setting. */
    attack_vars->AttackVariant = get_ai_difficulty_tier(object, incoming_difficulty).tier;

    attack_vars->HitElementFlags = 0;
    damage_vars = store_versioned_attack_damage(PROTO_MAN_DAMAGE_PARAMS_INDEX, object);

    /* Panel-choose callback is the code address with the Thumb bit set. */
    attack_vars->PanelChooseCallback = A_aiAttack_pickPanelWithinRangeOfTarget_80FCD70 + 1;

    attack_vars->AttackDuration = lookup_with_fixed_params(object);
    attack_vars->AttackBoost2 = lookup_from_table_80FBD28(object);

    /* The scratch variable points at the object's extra word. */
    attack_vars->ScratchVarWord = (uintptr_t)&object->ExtraWord64;

    /* Target is the opposing side: flip the alliance bit. */
    attack_vars->TargetObjectPtr = find_player_actor(object->Alliance ^ 1).actor;

    set_attack_zero(PROTO_MAN_ATTACK_0A_ACTION, object);
    return damage_vars;
}

void init_proto_man_attack_0A(AIAttackVars *attack_vars, BattleObject *object) {
    /* No incoming difficulty here, and the returned attack vars are not needed. */
    setup_proto_man_attack_0A(attack_vars, object, 0);
}

/* ai_initProtoManAttack0A: thin adapter. */
Next ai_initProtoManAttack0A(void) {
    R3 = (uintptr_t)setup_proto_man_attack_0A(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── ai_initProtoManPanelAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_versioned_attack_damage(u32 attack_index, BattleObject *battle_object);
u32 set_attack_zero(u32 attack, BattleObject *object);

u32 sound_play_cue(BattleObject *tierIndex);
/* generated wrapper: sound_playCue calls its typed function sound_play_cue directly (C values, no guest registers) */
static inline u32 call_sound_playCue(BattleObject *tierIndex) {
    return sound_play_cue(tierIndex);
}

u32 read_difficulty_tier_byte(BattleObject *tier_index);
/* generated wrapper: ai_protoManReadDifficultyParamA_80FBD40 calls its typed function read_difficulty_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_80FBD40(BattleObject *tier_index) {
    return read_difficulty_tier_byte(tier_index);
}

u32 roll_ai_attack_random_duration(BattleObject *table_index);
/* generated wrapper: battle_rollAiAttackRandomDuration calls its typed function roll_ai_attack_random_duration directly (C values, no guest registers) */
static inline u32 call_battle_rollAiAttackRandomDuration(BattleObject *table_index) {
    return roll_ai_attack_random_duration(table_index);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_ai_initProtoManPanelAttack(u32 alliance) {
    return find_player_actor(alliance).actor;
}

enum {
    PANEL_ATTACK_PARAMS_INDEX = 1,                        /* which ProtoMan attack's damage parameters to load */
    PANEL_ATTACK_ACTION_ai_initProtoManPanelAttack = 0x0B /* action state that runs the panel attack */
};

/* ai_initProtoManPanelAttack: set up the Proto Man panel-attack AI state for one battle object.
 * battle_obj is the acting object; ai_vars is its AI attack variable block. */
void init_proto_man_panel_attack(BattleObject *battle_obj, AIAttackVars *ai_vars) {
    u32 alliance;
    BattleObject *target;

    /* Clear the object's extra-variable slot. */
    battle_obj->ExtraWord60 = 0;

    /* Difficulty tier, then reset the hit element flags.
     * Only the tier is used, so no earlier difficulty value is handed in. */
    ai_vars->AttackVariant = get_ai_difficulty_tier(battle_obj, 0).tier;
    ai_vars->HitElementFlags = 0;

    /* Load attack damage parameters. */
    store_versioned_attack_damage(PANEL_ATTACK_PARAMS_INDEX, battle_obj);

    /* Panel-selection callback (Thumb address). */
    ai_vars->PanelChooseCallback = A_object_pickRandomFilteredPanelInRow + 1;

    /* Attack timing and boost values. */
    ai_vars->AttackDuration = call_sound_playCue(battle_obj);
    ai_vars->AttackBoost2 = call_sub_80FBD40(battle_obj);
    ai_vars->TimerOrCycles = call_battle_rollAiAttackRandomDuration(battle_obj);

    /* Pointers into the acting object's own fields. */
    ai_vars->ScratchVarWord = (uintptr_t)&battle_obj->ExtraWord64;
    ai_vars->AiAttackParamWord = (uintptr_t)&battle_obj->ExtraWord60;

    /* Target the opposing side's player object. */
    alliance = battle_obj->Alliance;
    target = call_battle_findPlayer_ai_initProtoManPanelAttack(alliance ^ 1);
    ai_vars->TargetObjectPtr = target;

    /* Start the panel attack; this leaves the attack slot value at 0. */
    set_attack_zero(PANEL_ATTACK_ACTION_ai_initProtoManPanelAttack, battle_obj);
}

Next ai_initProtoManPanelAttack(void) {
    init_proto_man_panel_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_protoManInitAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_versioned_attack_damage(u32 attack_index, BattleObject *battle_object);
u32 set_attack_zero(u32 attack, BattleObject *object);

u32 lookup_with_table_80FBD78(BattleObject *object);
/* generated wrapper: ai_getProtoManInitAttackTierByte_80FBD68 calls its typed function lookup_with_table_80FBD78 directly (C values, no guest registers) */
static inline u32 call_sub_80FBD68(BattleObject *object) {
    return lookup_with_table_80FBD78(object);
}

u32 read_difficulty_param_c(BattleObject *object);
/* generated wrapper: ai_protoManGetInitAttackTierByte_80FBD7C calls its typed function read_difficulty_param_c directly (C values, no guest registers) */
static inline u32 call_sub_80FBD7C(BattleObject *object) {
    return read_difficulty_param_c(object);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_ai_protoManInitAttack(u32 alliance) {
    return find_player_actor(alliance).actor;
}

enum {
    INIT_ATTACK_PARAMS_INDEX_ai_protoManInitAttack = 2, /* which ProtoMan attack's versioned damage to load */
    PROTOMAN_ATTACK_ACTION_ai_protoManInitAttack = 0xC  /* action state that starts the attack */
};

/* Fill the attack variables for ProtoMan's attack, target the opposing player
 * and start the attack state. Returns the attack variables that received the
 * versioned damage. */
AIAttackVars *setup_protoman_attack(AIAttackVars *attackVars, BattleObject *battleObj, u32 incomingDifficulty) {
    /* The AI difficulty tier picks the attack variant. */
    attackVars->AttackVariant = get_ai_difficulty_tier(battleObj, incomingDifficulty).tier;
    attackVars->HitElementFlags = 0;

    AIAttackVars *damageVars = store_versioned_attack_damage(INIT_ATTACK_PARAMS_INDEX_ai_protoManInitAttack, battleObj);

    /* Panel-choose callback is the thumb address of object_checkPanelBehindObject. */
    attackVars->PanelChooseCallback = A_object_checkPanelBehindObject + 1;

    attackVars->AttackDuration = call_sub_80FBD68(battleObj);
    attackVars->AttackBoost2 = call_sub_80FBD7C(battleObj);

    /* The scratch value holds the address of the object's extra word. */
    attackVars->ScratchVarWord = (uintptr_t)&battleObj->ExtraWord64;

    /* Target is the player on the opposing alliance. */
    u32 opposingAlliance = battleObj->Alliance ^ 1;
    attackVars->TargetObjectPtr = call_battle_findPlayer_ai_protoManInitAttack(opposingAlliance);

    set_attack_zero(PROTOMAN_ATTACK_ACTION_ai_protoManInitAttack, battleObj);
    return damageVars;
}

/* Initialise the AI attack variables for a battle object and start its attack. */
void init_ai_attack_vars_ai_protoManInitAttack(AIAttackVars *attackVars, BattleObject *battleObj) {
    /* The incoming difficulty only feeds a result that is not used here. */
    setup_protoman_attack(attackVars, battleObj, 0);
}

/* Thin adapter. The original pushes and pops r4 around its calls, and the
 * callees clobber it, so r4 is saved on entry and restored before returning. */
Next ai_protoManInitAttack(void) {
    u32 savedR4 = R4;
    R3 = (uintptr_t)setup_protoman_attack(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── ai_startProtoAttack3 ── */
u32 lookup_object_table_value_sub_80FBD90(BattleObject *obj);
/* generated wrapper: ai_protoManGetAttack3TierByteA_80FBD90 calls its typed function lookup_object_table_value_sub_80FBD90 directly (C values, no guest registers) */
static inline u32 call_sub_80FBD90(BattleObject *obj) {
    return lookup_object_table_value_sub_80FBD90(obj);
}

u32 lookup_with_local_table(BattleObject *object_index);
/* generated wrapper: ai_protoManGetAttack3TierByteB_80FBDA4 calls its typed function lookup_with_local_table directly (C values, no guest registers) */
static inline u32 call_sub_80FBDA4(BattleObject *object_index) {
    return lookup_with_local_table(object_index);
}

AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_versioned_attack_damage(u32 attack_index, BattleObject *battle_object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    PROTO_ATTACK3_PARAMS_INDEX = 3, /* which ProtoMan attack's versioned damage to load */
    PROTO_ATTACK3_ACTION = 0xD      /* action state that performs this attack */
};

/* Set up the proto-attack AI variables for one object and start the attack.
 * Returns the attack vars that the damage was stored in. */
AIAttackVars *setup_proto_attack3(AIAttackVars *vars, BattleObject *object, u32 incoming_difficulty) {
    AiTierResult tier_result = get_ai_difficulty_tier(object, incoming_difficulty);
    vars->AttackVariant = tier_result.tier;
    vars->HitElementFlags = 0;

    /* Load the version-scaled damage for this attack. */
    AIAttackVars *damage_vars = store_versioned_attack_damage(PROTO_ATTACK3_PARAMS_INDEX, object);

    vars->PanelChooseCallback = A_battle_findFrontPanelLineForObject + 1;
    vars->AttackDuration = call_sub_80FBD90(object);
    vars->AttackBoost2 = call_sub_80FBDA4(object);

    /* The scratch variable points at the object's extra word. */
    vars->ScratchVarWord = (uintptr_t)&object->ExtraWord64;

    set_attack_zero(PROTO_ATTACK3_ACTION, object);
    return damage_vars;
}

void start_proto_attack3(AIAttackVars *vars, BattleObject *attack_param) {
    setup_proto_attack3(vars, attack_param, 0);
}

/* ai_startProtoAttack3: r7 = attack vars, r5 = object; returns through lr. */
Next ai_startProtoAttack3(void) {
    AIAttackVars *damage_vars = setup_proto_attack3(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initVarsAndTarget_80FBF54 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_versioned_attack_damage(u32 attack_index, BattleObject *battle_object);

u32 apply_dword_80FBDC8(BattleObject *object);
/* generated wrapper: aiAttack_getTierByte_80FBDB8 calls its typed function apply_dword_80FBDC8 directly (C values, no guest registers) */
static inline u32 call_sub_80FBDB8(BattleObject *object) {
    return apply_dword_80FBDC8(object);
}

u32 get_attack_boost2(BattleObject *actor);
/* generated wrapper: ai_getAttackBoost2 calls its typed function get_attack_boost2 directly (C values, no guest registers) */
static inline u32 call_ai_getAttackBoost2(BattleObject *actor) {
    return get_attack_boost2(actor);
}

u32 roll_attack_timer_cycles(BattleObject *obj);
/* generated wrapper: ai_rollAttackTimerCycles calls its typed function roll_attack_timer_cycles directly (C values, no guest registers) */
static inline u32 call_ai_rollAttackTimerCycles(BattleObject *obj) {
    return roll_attack_timer_cycles(obj);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_aiAttack_initVarsAndTarget_80FBF54(u32 alliance) {
    return find_player_actor(alliance).actor;
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_aiAttack_initVarsAndTarget_80FBF54(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

/* aiAttack_initVarsAndTarget_80FBF54: 080FBF54-080FBF92 THUMB, bn6f asm31.s:155643 */

enum {
    PROTOMAN_ATTACK_PARAMS_INDEX = 4, /* which attack's versioned damage parameters to load */
    PROTOMAN_ATTACK_ACTION = 0xE      /* action state the object enters to attack */
};

/* Sets up the per-attack AI state for one battle object: difficulty tier,
 * attack duration, boost and timer, plus the scratch value and the target
 * object on the opposing side. Calls run in the original order.
 * Returns the attack vars given back by the damage parameter loader. */
AIAttackVars *init_ai_attack_vars_aiAttack_initVarsAndTarget_80FBF54(BattleObject *battle_object, AIAttackVars *ai_vars,
                                                                     u32 incoming_difficulty) {
    AiTierResult difficulty_tier;
    AIAttackVars *damage_vars;
    u32 attack_duration_aiAttack_initVarsAndTarget_80FBF54;
    u32 attack_boost;
    u32 timer_cycles;
    u32 target_alliance;
    BattleObject *target_object;

    difficulty_tier = get_ai_difficulty_tier(battle_object, incoming_difficulty);
    ai_vars->AttackVariant = difficulty_tier.tier;
    ai_vars->HitElementFlags = 0;

    damage_vars = store_versioned_attack_damage(PROTOMAN_ATTACK_PARAMS_INDEX, battle_object);

    attack_duration_aiAttack_initVarsAndTarget_80FBF54 = call_sub_80FBDB8(battle_object);
    ai_vars->AttackDuration = attack_duration_aiAttack_initVarsAndTarget_80FBF54;

    attack_boost = call_ai_getAttackBoost2(battle_object);
    ai_vars->AttackBoost2 = attack_boost;

    timer_cycles = call_ai_rollAttackTimerCycles(battle_object);
    ai_vars->TimerOrCycles = timer_cycles;

    /* The scratch value is the address of the object's extra word. */
    ai_vars->ScratchVarWord = (uintptr_t)&battle_object->ExtraWord64;

    /* Target the opposing side: alliance is a 0/1 flag, so flip it. */
    target_alliance = battle_object->Alliance ^ 1;
    target_object = call_battle_findPlayer_aiAttack_initVarsAndTarget_80FBF54(target_alliance);
    ai_vars->TargetObjectPtr = target_object;

    call_object_setAttack0_aiAttack_initVarsAndTarget_80FBF54(PROTOMAN_ATTACK_ACTION, battle_object);
    return damage_vars;
}

/* aiAttack_initVarsAndTarget_80FBF54: r5 = battle object, r7 = AI vars. */
Next aiAttack_initVarsAndTarget_80FBF54(void) {
    AIAttackVars *damage_vars =
        init_ai_attack_vars_aiAttack_initVarsAndTarget_80FBF54(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── ai_loadVersionedAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_ai_loadVersionedAttackParams(
    u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { ATTACK_VERSION_TABLE_BYTES = 8 };

/* Load ProtoMan's version-scaled damage and extra damage for the selected attack. */
AIAttackVars *store_versioned_attack_damage(u32 attack_index, BattleObject *battle_object) {
    u32 table_offset = attack_index * ATTACK_VERSION_TABLE_BYTES;
    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_ai_loadVersionedAttackParams(
        A_byte_80FBFFC + table_offset, battle_object);
    u32 extra_damage = call_battle_aiGetVersionedTableEntry_800FE12_ai_loadVersionedAttackParams(
        A_byte_80FC038 + table_offset, battle_object);

    /* The AI data stores the attack variables in a byte array. */
    AIAttackVars *vars = (AIAttackVars *)battle_object->AIDataPtr->AttackVars;
    vars->DamageAndExtraDamage = damage | (extra_damage << 16);
    return vars;
}

Next ai_loadVersionedAttackParams(void) {
    R3 = (uintptr_t)store_versioned_attack_damage(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_runCurrentStepHandler_80FC074 ── */
/* the handlers of off_80FC088 (typed functions, called directly) */
void run_panel_attack(BattleObject *object, u32 exit_arg, AIAttackVars *attack_vars);
CollisionPanelsResult commit_attack_step(BattleObject *obj, AIAttackVars *ai_vars);
ExitAttackResult ai_attack_phase_update_body(BattleObject *obj, AIAttackVars *attackVars, u32 object_data);
/* Selectors of off_80FC088 (a byte offset; the ROM words, in order: 0x080fc095, 0x080fc0ed, 0x080fc119). */
enum {
    RUN_AI_ATTACK_CHOOSE_AND_RESERVE_FUTURE_PANEL_80FC094 = 0,
    RUN_AI_ATTACK_STEP_COMMIT = 4,
    RUN_AI_ATTACK_PHASE_UPDATE = 8,
};

/* Run the handler for the attack's current step. The byte at AttackStep is used
 * as a byte offset into the three-entry handler table: aiAttack_chooseAndReserveFuturePanel_80FC094,
 * ai_attackStepCommit, ai_attackPhaseUpdate. */
static void run_attack_step_sub_80FC074(AIAttackVars *attackVars, BattleObject *object, u32 exit_arg,
                                        AIAttackVars *attack_vars) {
    u32 stepOffset = attackVars->AttackStep;
    /* Step handler address table */

    switch (stepOffset) {
    case RUN_AI_ATTACK_CHOOSE_AND_RESERVE_FUTURE_PANEL_80FC094:
        run_panel_attack(object, exit_arg, attack_vars);
        break;
    case RUN_AI_ATTACK_STEP_COMMIT:
        commit_attack_step(object, attack_vars);
        break;
    case RUN_AI_ATTACK_PHASE_UPDATE:
        ai_attack_phase_update_body(object, attack_vars, 0);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf712b500) */
        break;
    }
}

/* aiAttack_runCurrentStepHandler_80FC074(r7 = AI attack vars); the output registers are whatever the
 * step handler leaves in them. r7 is kept across the handler call. */
Next aiAttack_runCurrentStepHandler_80FC074(void) {
    u32 attackVarsAddr = R7;

    run_attack_step_sub_80FC074(G(AIAttackVars, attackVarsAddr), G(BattleObject, R5), R6, G(AIAttackVars, R7));
    R7 = attackVarsAddr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_chooseAndReserveFuturePanel_80FC094 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* aiAttack_chooseAndReserveFuturePanel_80FC094: 080FC094-080FC0EC THUMB, bn6f asm31.s:155782
 * Panel attack step for one object. If it can move and the attack's callback
 * picks a panel, reserve that panel and start the attack animation. Otherwise
 * mark the attack as not succeeded and leave the attack state. */

/* Asks the attack's callback for a panel, giving it the flags of the object's
 * alliance. Returns false if it gave none (X == 0). */
static bool choose_panel_sub_80FC094(BattleObject *object, AIAttackVars *attack_vars, u32 *panel_x, u32 *panel_y) {
    u32 alliance = object->Alliance;
    const Rec_byte_80FC0DC *entry = &byte_80FC0DC[alliance];
    u32 callback = attack_vars->PanelChooseCallback;

    AiPanelPosition panel = choose_ai_target_panel(0, callback, entry->unk_00, entry->unk_04, object, attack_vars);
    *panel_x = panel.x;
    *panel_y = panel.y;
    return *panel_x != 0;
}

void run_panel_attack(BattleObject *object, u32 exit_arg, AIAttackVars *attack_vars) {
    u32 panel_x = 0;
    u32 panel_y = 0;

    if (object_can_move(object) && choose_panel_sub_80FC094(object, attack_vars, &panel_x, &panel_y)) {
        object->FuturePanelX = panel_x;
        object->FuturePanelY = panel_y;
        reserve_panel(panel_x, panel_y, (ObjectHeader *)object);
        object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

        object->CurAnim = CUR_ANIM_DESPAWN;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
        /* Move the attack on to its next step. */
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    } else {
        attack_vars->AttackSucceeded = 0;
        exit_attack_state_object_exitAttackState(object);
    }
}

/* Thin adapter: the object, the exit argument and the AI attack vars. */
Next aiAttack_chooseAndReserveFuturePanel_80FC094(void) {
    run_panel_attack(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepCommit ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackStepCommit(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Count down the attack's step timer. When it runs out, commit the pending
 * panel move: sync the object's current panel to its future panel, release
 * the object's reservation on that panel, update the object's coordinates and
 * collision, then restart the timer and set the attack step. */
CollisionPanelsResult commit_attack_step(BattleObject *obj, AIAttackVars *ai_vars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 remaining_ticks = ai_vars->StepTimer - 1;
    ai_vars->StepTimer = remaining_ticks;
    if (remaining_ticks > 0) {
        return panels;
    }

    /* the object waits for the animation to play through before the next step */
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;

    u8 future_x = obj->FuturePanelX;
    u8 future_y = obj->FuturePanelY;
    obj->PanelX = future_x;
    obj->PanelY = future_y;

    remove_panel_reserve(future_x, future_y, (uintptr_t)obj);
    call_object_setCoordinatesFromPanels_ai_attackStepCommit(obj);
    panels = update_collision_panels_object_updateCollisionPanels(obj);

    /* short pause before the next sub-step */
    ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    ai_vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    ai_vars->StepInitialized = 0;

    return panels;
}

/* ai_attackStepCommit: battle object and attack AI vars come in as pointers.
 * Results are left to the callees, or untouched when the timer hasn't run out. */
Next ai_attackStepCommit(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = commit_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackPhaseUpdate ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define WORD_ALL_ONES_ai_attackPhaseUpdate 0xFFFFFFFF /* a word with every bit set */

/* ObjectFlags1 bit cleared when the wind-up phase ends. */
enum { FLAG1_CLEARED_ON_WINDUP_END = 0x40 };

/* Decrement the attack's step timer. Returns true while the timer is still
 * counting down (the original's bgt after sub #1). */
static bool tick_step_timer_ai_attackPhaseUpdate(AIAttackVars *attackVars) {
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    return remaining > 0;
}

/* Result for an update that stays in the attack state: the given object data,
 * a clear carry, and a keep mask that preserves everything else the caller had. */
static ExitAttackResult stay_in_attack_ai_attackPhaseUpdate(u32 object_data) {
    ExitAttackResult unchanged = {object_data, 0, WORD_ALL_ONES_ai_attackPhaseUpdate, 0, 0};
    return unchanged;
}

/* Attack-phase AI update for one battle object.
 * obj:         battle object
 * attackVars:  AI attack variables
 * object_data: incoming value, handed back unless a callee replaces it */
ExitAttackResult ai_attack_phase_update_body(BattleObject *obj, AIAttackVars *attackVars, u32 object_data) {
    if (attackVars->StepInitialized == 0) {
        /* Wind-up: when the timer runs out, start the moving phase. */
        if (tick_step_timer_ai_attackPhaseUpdate(attackVars)) {
            return stay_in_attack_ai_attackPhaseUpdate(object_data);
        }
        obj->CurAnim = 0;
        clear_object_flags(FLAG1_CLEARED_ON_WINDUP_END, obj);
        SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
        attackVars->StepTimer = attackVars->AttackDuration;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        return stay_in_attack_ai_attackPhaseUpdate((uintptr_t)moving.collisionData);
    }

    /* Attack running: when the timer runs out, leave the attack state. */
    if (tick_step_timer_ai_attackPhaseUpdate(attackVars)) {
        return stay_in_attack_ai_attackPhaseUpdate(object_data);
    }
    return exit_attack_state_object_exitAttackState(obj);
}

/* ai_attackPhaseUpdate (0x080FC118): thin adapter. */
Next ai_attackPhaseUpdate(void) {
    ExitAttackResult result = ai_attack_phase_update_body(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStep_80FC152 ── */
void ai_move_to_panel(BattleObject *obj, AIAttackVars *vars);
CollisionPanelsResult commit_future_panel_on_timer(BattleObject *battleObject, AIAttackVars *attack);
void attack_step_timer_end(AIAttackVars *attack_vars, BattleObject *object);
void charge_front_panel_attack(BattleObject *object, AIAttackVars *vars, u32 row_index_or_flip_mode);
void ai_melee_windup_step(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *obj, AIAttackVars *vars,
                          u32 *actor_value_out, u32 *collision_or_height_out);
ExitAttackResult step_timed_element_attack(BattleObject *object, AIAttackVars *vars, u32 exit_value);

/* Byte offsets of the steps in the handler table off_80FC164. */
enum {
    STEP_MOVE_TO_PANEL = 0x0,
    STEP_COMMIT_FUTURE_PANEL = 0x4,
    STEP_TIMER_END = 0x8,
    STEP_CHARGE_FRONT_PANEL = 0xC,
    STEP_MELEE_WINDUP = 0x10,
    STEP_TIMED_ELEMENT = 0x14
};

/* Dispatch the current step of this attack. The disassembly names the byte read here AttackStep, but it
 * is used as the step selector: a byte offset into the table of step handlers. The melee windup and timed
 * element steps also receive their own handler address as a value. */
static void run_attack_step_sub_80FC152(BattleObject *object, AIAttackVars *attackVars, u32 spawnY,
                                        u32 spawnZOrFlipMode) {
    u32 stepOffset = attackVars->AttackStep;
    u32 handler = off_80FC164[stepOffset / sizeof(*off_80FC164)];
    u32 actorValue;
    u32 collisionOrHeight;

    switch (stepOffset) {
    case STEP_MOVE_TO_PANEL:
        ai_move_to_panel(object, attackVars);
        break;
    case STEP_COMMIT_FUTURE_PANEL:
        commit_future_panel_on_timer(object, attackVars);
        break;
    case STEP_TIMER_END:
        attack_step_timer_end(attackVars, object);
        break;
    case STEP_CHARGE_FRONT_PANEL:
        charge_front_panel_attack(object, attackVars, spawnZOrFlipMode);
        break;
    case STEP_MELEE_WINDUP:
        ai_melee_windup_step(handler, spawnY, spawnZOrFlipMode, object, attackVars, &actorValue, &collisionOrHeight);
        break;
    case STEP_TIMED_ELEMENT:
        step_timed_element_attack(object, attackVars, handler);
        break;
    default:
        break; /* past the table: out of domain */
    }
}

/* aiAttack_dispatchStep_80FC152(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_dispatchStep_80FC152(void) {
    u32 caller_r4 = R4;
    u32 object = R5;
    u32 attack_vars = R7;
    run_attack_step_sub_80FC152(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    R4 = caller_r4;
    R5 = object;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── ai_stepMoveToPanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Marks the attack as failed and leaves the attack state. */
static void leave_attack_state_ai_stepMoveToPanel(BattleObject *obj, AIAttackVars *vars) {
    vars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

/* Moves the object toward a panel chosen by the AI's callback. If the object can't
 * move, or no panel is chosen, the object leaves its attack state instead. */
void ai_move_to_panel(BattleObject *obj, AIAttackVars *vars) {
    const Rec_byte_80FC1CC *panel_filter;
    AiPanelPosition panel;

    if (!object_can_move(obj)) {
        leave_attack_state_ai_stepMoveToPanel(obj, vars);
        return;
    }

    /* Each alliance has its own pair of required and excluded panel flags. */
    panel_filter = &byte_80FC1CC[obj->Alliance];

    panel = choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback, panel_filter->unk_00,
                                   panel_filter->unk_04, obj, vars);
    if (panel.x == 0) {
        leave_attack_state_ai_stepMoveToPanel(obj, vars);
        return;
    }

    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    obj->CurAnim = CUR_ANIM_DESPAWN;
    vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    vars->AttackSucceeded = 1;
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* Thin adapter for ai_stepMoveToPanel. */
Next ai_stepMoveToPanel(void) {
    ai_move_to_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_commitFuturePanelOnTimer_80FC1DC ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Count down the attack's step timer. Until it reaches zero, leave the panels alone.
 * When it runs out, move the object onto its reserved future panel, release the
 * reservation, recompute its position and collision, then re-arm the step timer and
 * the attack step. */
CollisionPanelsResult commit_future_panel_on_timer(BattleObject *battleObject, AIAttackVars *attack) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* The timer is signed: it goes to -1 when it was already zero, and that still runs the move. */
    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining > 0) {
        return panels;
    }

    /* The object waits for its move animation before the next step. */
    battleObject->CurAnim = CUR_ANIM_ANIM_WAIT;

    u8 futureX = battleObject->FuturePanelX;
    u8 futureY = battleObject->FuturePanelY;
    battleObject->PanelX = futureX;
    battleObject->PanelY = futureY;

    remove_panel_reserve(futureX, futureY, (uintptr_t)battleObject);
    set_coordinates_from_panels(battleObject);
    panels = update_collision_panels_object_updateCollisionPanels(battleObject);

    attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    /* The original stores the attack step as 16 bits, so the byte after it is cleared too. */
    attack->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attack->StepInitialized = 0;

    return panels;
}

/* aiAttack_commitFuturePanelOnTimer_80FC1DC: battle object and AI attack vars in. The two output values are
 * the incoming ones while the timer runs, else what the collision update leaves behind. */
Next aiAttack_commitFuturePanelOnTimer_80FC1DC(void) {
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = commit_future_panel_on_timer(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = caller_r4;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTimerEnd ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { OBJECT_FLAG_CHARGE_HOLD = 0x40, ATTACK_END_ATTACK_STEP_ai_attackStepTimerEnd = 0xC };

/* End the charge and resume movement when the attack step expires. */
void attack_step_timer_end(AIAttackVars *attack_vars, BattleObject *object) {
    s32 time_left = attack_vars->StepTimer - 1;

    attack_vars->StepTimer = time_left;
    if (time_left > 0) {
        return;
    }

    clear_object_flags(OBJECT_FLAG_CHARGE_HOLD, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* Set AttackStep and clear StepInitialized in one halfword write. */
    const u16 elements = ATTACK_END_ATTACK_STEP_ai_attackStepTimerEnd;
    __builtin_memcpy(&attack_vars->AttackStep, &elements, sizeof(elements));
}

Next ai_attackStepTimerEnd(void) {
    attack_step_timer_end(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_chargeFrontPanelAttack ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    HIGHLIGHT_BLINK_BIT_ai_chargeFrontPanelAttack =
        4, /* the panel is highlighted while this bit of the cycle count is clear */
    CHARGE_HIGHLIGHT_SHAPE_ai_chargeFrontPanelAttack = 6 /* panel region shape shown while charging */
};

/* Charge the front-panel attack. The first call starts the charge: sets the element, switches the
 * object to the charge animation, and loads the step timer from AttackBoost2. Later calls count charge
 * cycles. On every cycle where the blink bit of the count is clear, the panel in front is highlighted.
 * When the step timer runs out, the attack moves to its next step. */
void charge_front_panel_attack(BattleObject *object, AIAttackVars *vars, u32 row_index_or_flip_mode) {
    u32 cycles;
    s32 timer;

    if (vars->StepInitialized == 0) {
        /* Start the charge. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_WAIT_TIMER;
        vars->StepTimer = vars->AttackBoost2;
        vars->ChargeCycles = 0;
        return;
    }

    /* Count one more charge cycle. */
    cycles = vars->ChargeCycles + 1;
    vars->ChargeCycles = cycles;

    /* Blink the highlight on the panel in front. */
    if ((cycles & HIGHLIGHT_BLINK_BIT_ai_chargeFrontPanelAttack) == 0) {
        u32 front_column = front_direction_of(object).facing_multiplier + object->PanelX;
        u32 front_row = object->PanelY;
        u32 flip = object->AllianceAndDirectionFlip;

        row_index_or_flip_mode =
            highlight_panel_region(front_column, front_row, CHARGE_HIGHLIGHT_SHAPE_ai_chargeFrontPanelAttack, flip)
                .row_index_or_flip_mode;
    }

    /* Tick the step timer. When it reaches zero or below, go to the next step. */
    timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer <= 0) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    }
}

Next ai_chargeFrontPanelAttack(void) {
    charge_front_panel_attack(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepMeleeWindup ── */
ObjectFlip read_object_flip(BattleObject *obj);
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackStepMeleeWindup(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_ai_attackStepMeleeWindup(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_ai_attackStepMeleeWindup;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_ai_attackStepMeleeWindup
call_object_getCoordinatesForPanels_ai_attackStepMeleeWindup(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_ai_attackStepMeleeWindup){result.x, result.y};
}

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack_b11(u32 *result_slot, u32 result_slot_address,
                                                                        u32 x, u32 y, u32 z, BattleObject *attacker);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void spawn_attack_collision_ai_spawnAttackCollision(u32 panel_x, u32 panel_y, u32 extra_flags, BattleObject *object,
                                                    AIAttackVars *attack_vars);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* ai_attackStepMeleeWindup (080FC26A): melee attack AI step.
 * First step: element becomes windup, animation switches, a temp attack is spawned
 * and the windup sound plays. Later steps count StepTimer down. At the strike frame the
 * strike collision and effect spawn; when the timer runs out, the attack step is set. */

enum {
    MELEE_ANIM_WINDUP = 5,
    MELEE_SOUND_WINDUP = 0xB0,
    MELEE_COUNTER_WINDUP = 0x0C,
    MELEE_TIMER_WINDUP = 0x1E,
    MELEE_TIMER_STRIKE = 0x14,
    MELEE_ATTACK_STEP = 0x14,
    MELEE_COLLISION_FLAGS = 6,
    MELEE_EFFECT_BASE = 0x25,        /* effect spawn parameters, before the facing byte */
    MELEE_EFFECT_HEIGHT = 0x00100000 /* 16.0 in 16.16 fixed point */
};

/* The two out-parameters hold values the step leaves behind for its caller;
 * each is written only on the paths where this step determines it. */
void ai_melee_windup_step(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *obj, AIAttackVars *vars,
                          u32 *actor_value_out, u32 *collision_or_height_out) {
    if (vars->StepInitialized == 0) {
        /* First step: start the windup. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = MELEE_ANIM_WINDUP;

        u32 *slot_address = vars->ScratchWords;
        SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawned =
            spawn_temp_attack_b11(slot_address, (uintptr_t)slot_address, spawn_x, spawn_y, spawn_z, obj);
        play_sound_effect(MELEE_SOUND_WINDUP, spawned.header_flags_or_slot_mask);

        CounterResult counter = set_counter_time(MELEE_COUNTER_WINDUP, obj, spawn_z);
        vars->StepTimer = MELEE_TIMER_WINDUP;

        *actor_value_out = counter.actor_type_or_mask;
        *collision_or_height_out = counter.collision_address;
        return;
    }

    /* Later steps: count the timer down. Compared as a signed 32-bit value,
     * so 0 - 1 gives -1. */
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;

    if (timer == MELEE_TIMER_STRIKE) {
        /* Spawn the strike collision on the panel in front, then its visual effect. */
        u32 front = call_object_getFrontDirection_ai_attackStepMeleeWindup(obj);
        u32 panel_x = front + obj->PanelX;
        u32 panel_y = obj->PanelY;

        spawn_attack_collision_ai_spawnAttackCollision(panel_x, panel_y, MELEE_COLLISION_FLAGS, obj, vars);

        u32 effect_params = (call_object_getFlip_ai_attackStepMeleeWindup(obj) << 8) + MELEE_EFFECT_BASE;

        u32 front_after = call_object_getFrontDirection_ai_attackStepMeleeWindup(obj);
        call_object_getCoordinatesForPanels_result_ai_attackStepMeleeWindup pos =
            call_object_getCoordinatesForPanels_ai_attackStepMeleeWindup(front_after + obj->PanelX, obj->PanelY);
        spawn_effect_object_0(pos.x, pos.y, MELEE_EFFECT_HEIGHT, effect_params);

        /* The first value stays as the effect spawn left it. */
        *collision_or_height_out = MELEE_EFFECT_HEIGHT;
        return;
    }

    if (timer > 0) {
        return; /* still winding up */
    }

    /* Timer has run out: mark the attack step. */
    vars->StepAndInitFlag = MELEE_ATTACK_STEP;
}

/* Entry point. The saved registers are put back because the callees can change them. */
Next ai_attackStepMeleeWindup(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ai_melee_windup_step(R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4, R5 = saved_r5;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_stepTimedElementAttack ── */
u32 clear_word_if_non_null(u32 *word, u32 current_value);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define WORD_ALL_ONES_ai_stepTimedElementAttack 0xFFFFFFFF /* a word with every bit set */

/* Timed attack step for one AI element.
 * Element not yet armed: arm it and load the step timer from the attack duration.
 * Armed: count the timer down. While it is still positive, do nothing more.
 * Once it has expired, clear the scratch word and end the attack state.
 * Until the attack ends, the result keeps the caller's values unchanged. */
ExitAttackResult step_timed_element_attack(BattleObject *object, AIAttackVars *vars, u32 exit_value) {
    /* nothing ended: pass the exit value through and keep everything else */
    ExitAttackResult unchanged = {exit_value, 0, WORD_ALL_ONES_ai_stepTimedElementAttack, 0, 0};

    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = vars->AttackDuration;
        return unchanged;
    }

    s32 remaining = vars->StepTimer - 1;
    vars->StepTimer = remaining;
    if (remaining > 0) {
        return unchanged;
    }

    /* the scratch field holds a 32-bit pointer to the word to clear */
    u32 *scratch_word = *(u32 **)&vars->ScratchVar;
    clear_word_if_non_null(scratch_word, exit_value);

    return exit_attack_state_object_exitAttackState(object);
}

Next ai_stepTimedElementAttack(void) {
    ExitAttackResult result = step_timed_element_attack(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStep_80FC302 ── */
/* the handlers of off_80FC314 (typed functions, called directly) */
void start_panel_attack_sub_80FC338(BattleObject *object, AIAttackVars *ai);
CollisionPanelsResult attack_commit_move(BattleObject *battleObj, AIAttackVars *attackVars);
void tick_attack_step_timer_aiAttack_tickStepTimerAndStartMove_80FC3C4(BattleObject *object, AIAttackVars *attack);
void ai_guardAttackStep_impl(u32 spawnZ, u32 spawnParams, BattleObject *object, AIAttackVars *attackVars);
ChargeStepResult_ai_chargeAttackStep run_charge_attack(BattleObject *obj, AIAttackVars *aiVars);
ChargeFrontPanelResult charge_front_panel(BattleObject *object, Rec_charge_front_panel_attackVars *attackVars,
                                          u32 *stateWordOrRow, bool carryIn, bool overflowIn);
WindupStrikeResult windup_and_strike_front_panel(u32 attack_x, u32 attack_y, u32 attack_z, BattleObject *object,
                                                 AIAttackVars *vars);
ChargeThenHitResult charge_then_hit(AIAttackVars *vars, bool carry, bool overflow);
void ai_lungeCommitOrTick(BattleObject *obj, AIAttackVars *vars);
/* Calls the attack step selected by the attack step. The table at
 * off_80FC314 is indexed by the raw byte (the load is not scaled), so the
 * entry sits at table + AttackStep. The callee may change the attack-vars
 * register, so the adapter restores it after the step returns. */

/* Selectors of off_80FC314 (a byte offset; the ROM words, in order: 0x080fc339, 0x080fc399, 0x080fc3c5, 0x080fc3e3, 0x080fc445, 0x080fc4d3, 0x080fc51d, 0x080fc58f, 0x080fc5af). */
enum {
    RUN_AI_ATTACK_CHOOSE_AND_RESERVE_PANEL_80FC338 = 0,
    RUN_AI_ATTACK_COMMIT_MOVE = 4,
    RUN_AI_ATTACK_TICK_STEP_TIMER_AND_START_MOVE_80FC3C4 = 8,
    RUN_AI_GUARD_ATTACK_STEP = 12,
    RUN_AI_CHARGE_ATTACK_STEP = 16,
    RUN_AI_ATTACK_CHARGE_FRONT_PANEL = 20,
    RUN_AI_ATTACK_WINDUP_AND_STRIKE_FRONT_PANEL_80FC51C = 24,
    RUN_AI_ATTACK_CHARGE_THEN_HIT = 28,
    RUN_AI_STEP_ATTACK_LUNGE_COMMIT = 32,
};

/* attack_vars: the AI attack variables block of the object being updated. */
static void dispatch_attack_step_sub_80FC302(AIAttackVars *attack_vars, BattleObject *object, u32 spawnZ,
                                             u32 spawnParams, Rec_charge_front_panel_attackVars *attackVars,
                                             u32 attack_y) {
    u32 hit_element = attack_vars->AttackStep;
    switch (hit_element) {
    case RUN_AI_ATTACK_CHOOSE_AND_RESERVE_PANEL_80FC338:
        start_panel_attack_sub_80FC338(object, attack_vars);
        break;
    case RUN_AI_ATTACK_COMMIT_MOVE:
        attack_commit_move(object, attack_vars);
        break;
    case RUN_AI_ATTACK_TICK_STEP_TIMER_AND_START_MOVE_80FC3C4:
        tick_attack_step_timer_aiAttack_tickStepTimerAndStartMove_80FC3C4(object, attack_vars);
        break;
    case RUN_AI_GUARD_ATTACK_STEP:
        ai_guardAttackStep_impl(spawnZ, spawnParams, object, attack_vars);
        break;
    case RUN_AI_CHARGE_ATTACK_STEP:
        run_charge_attack(object, attack_vars);
        break;
    case RUN_AI_ATTACK_CHARGE_FRONT_PANEL: {
        u32 stateWordOrRow = 0;
        charge_front_panel(object, attackVars, &stateWordOrRow, false, false);
        break;
    }
    case RUN_AI_ATTACK_WINDUP_AND_STRIKE_FRONT_PANEL_80FC51C:
        /* windup_and_strike_front_panel takes the handler's address, which the original leaves in its register */
        windup_and_strike_front_panel(
            off_80FC314[RUN_AI_ATTACK_WINDUP_AND_STRIKE_FRONT_PANEL_80FC51C / sizeof(*off_80FC314)], attack_y, spawnZ,
            object, attack_vars);
        break;
    case RUN_AI_ATTACK_CHARGE_THEN_HIT:
        charge_then_hit(attack_vars, false, false);
        break;
    case RUN_AI_STEP_ATTACK_LUNGE_COMMIT:
        ai_lungeCommitOrTick(object, attack_vars);
        break;
    default: /* out of domain: byte offset 36 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf712b500) */
        break;
    }
}

/* aiAttack_dispatchStep_80FC302(attack vars address) -> dispatches to the attack step.
 * Results are left by the callee, so the adapter writes no outputs.
 * The attack vars address is saved at entry and written back on return. */
Next aiAttack_dispatchStep_80FC302(void) {
    u32 attack_vars_addr = R7, saved_r4 = R4;
    dispatch_attack_step_sub_80FC302(G(AIAttackVars, attack_vars_addr), G(BattleObject, R5), R3, R4,
                                     G(Rec_charge_front_panel_attackVars, R7), R2);
    R7 = attack_vars_addr;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_chooseAndReservePanel_80FC338 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Try to start a panel attack: if the object can move and the chooser returns a panel,
 * reserve it and set up the attack step. Otherwise mark the attack as failed and leave the attack state. */
void start_panel_attack_sub_80FC338(BattleObject *object, AIAttackVars *ai) {
    if (object_can_move(object)) {
        /* Alliance selects an 8-byte table entry holding the two words the chooser gets */
        const Rec_byte_80FC388 *entry = &byte_80FC388[object->Alliance];
        AiPanelPosition panel = choose_ai_target_panel((uintptr_t)ai->TargetObjectPtr, ai->PanelChooseCallback,
                                                       entry->unk_00, entry->unk_04, object, ai);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object->CurAnim = CUR_ANIM_DESPAWN;
            ai->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
            ai->AttackSucceeded = 1;
            ai->StepAndInitFlag = AI_ATTACK_STEP_START;
            return;
        }
    }

    /* No move possible or no panel chosen: leave the attack state */
    ai->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

/* aiAttack_chooseAndReservePanel_80FC338(r5 = object, r7 = AI attack vars). Nothing is computed for the
 * caller. */
Next aiAttack_chooseAndReservePanel_80FC338(void) {
    start_panel_attack_sub_80FC338(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackCommitMove ── */
/* Constants for the ids this step writes. They are named by use, not from a
 * database entry: ANIM_ATTACK_COMMIT is the attack animation played on commit
 * (not CUR_ANIM_ANIM_WAIT, which is a wait), and ATTACK_STEP_COMMIT_ATTACK is
 * the attack step set when the attack starts (not AI_ATTACK_STEP_NEXT_STEP,
 * which is a step number). */
enum {
    ANIM_ATTACK_COMMIT = 3,       /* anim id: attack animation on commit */
    ATTACK_STEP_COMMIT_ATTACK = 8 /* attack step id for this attack */
};

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Countdown for the commit step. While the timer runs, do nothing.
 * When it runs out, snap the object onto its destination panel, release the
 * panel reservation, update its coordinates and collision, then open the hit window. */
CollisionPanelsResult attack_commit_move(BattleObject *battleObj, AIAttackVars *attackVars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return panels;
    }

    /* Move the object to its future panel and switch to the attack animation. */
    battleObj->CurAnim = ANIM_ATTACK_COMMIT;
    u8 futureX = battleObj->FuturePanelX;
    u8 futureY = battleObj->FuturePanelY;
    battleObj->PanelX = futureX;
    battleObj->PanelY = futureY;

    remove_panel_reserve(futureX, futureY, (uintptr_t)battleObj);
    set_coordinates_from_panels(battleObj);
    panels = update_collision_panels_object_updateCollisionPanels(battleObj);

    /* Reset the step timer and set the attack step for the attack.
     * The original stored 16 bits at AttackStep, which also clears the StepInitialized byte. */
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->AttackStep = ATTACK_STEP_COMMIT_ATTACK;
    attackVars->StepInitialized = 0;

    return panels;
}

/* ai_attackCommitMove(battle object, attack vars).
 * The result values are not written here: on the early return they keep their entry
 * values, and on the commit path they are what the callees leave. */
Next ai_attackCommitMove(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = attack_commit_move(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & ~panels.done_mask) | panels.delta_y, R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickStepTimerAndStartMove_80FC3C4 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { OBJECT_FLAG_CLEARED_ON_MOVE = 0x40, MOVE_ATTACK_STEP = 0x0C };

/* Count down the attack step timer; when it expires, start the object moving. */
void tick_attack_step_timer_aiAttack_tickStepTimerAndStartMove_80FC3C4(BattleObject *object, AIAttackVars *attack) {
    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    clear_object_flags(OBJECT_FLAG_CLEARED_ON_MOVE, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* Set AttackStep and clear StepInitialized in one halfword store. */
    u16 elements = MOVE_ATTACK_STEP;
    __builtin_memcpy(&attack->AttackStep, &elements, sizeof(elements));
}

Next aiAttack_tickStepTimerAndStartMove_80FC3C4(void) {
    tick_attack_step_timer_aiAttack_tickStepTimerAndStartMove_80FC3C4(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_guardAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_guardAttackStep(u32 flagBits, BattleObject *object) {
    return object_set_flag1(flagBits, object).flags;
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_guardAttackStep(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SpawnChildResult_sub_80D1BF4 spawn_child_object_sub_80D1BF4(BattleObject *relatedObject, u32 param, u32 spawnY,
                                                            u32 spawnZ, u32 spawnParams, BattleObject *parent);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
LinkedSpawnResult_ai_spawnLinkedGuardObject_80E7A88 spawn_linked_guard_object(u32 x, u32 y, u32 z, u32 params,
                                                                              BattleObject *owner);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
u32 set_entity_guard_state(BattleObject *entity, u32 previous_result);

enum {
    GUARD_ATTACK_SOUND = 0xA0, /* sound effect played when the guard goes up */
};

/* ai_guardAttackStep: attack-step handler for the guard attack.
 * spawnZ and spawnParams are handed on to the guard object's spawn. */
void ai_guardAttackStep_impl(u32 spawnZ, u32 spawnParams, BattleObject *object, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* First step: start the guard attack and spawn its linked objects. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        u32 objectFlags = call_object_setFlag1_ai_guardAttackStep(OBJECT_FLAGS_GUARD, object);

        u8 timer = attackVars->TimerOrCycles;
        attackVars->StepTimer = timer;

        SpawnChildResult_sub_80D1BF4 guard = spawn_child_object_sub_80D1BF4(
            (BattleObject *)attackVars->AiAttackParams, timer, objectFlags, spawnZ, spawnParams, object);
        play_sound_effect(GUARD_ATTACK_SOUND, guard.param);

        LinkedSpawnResult_ai_spawnLinkedGuardObject_80E7A88 linked =
            spawn_linked_guard_object(guard.relatedObject, guard.param, guard.next_spawn_z, spawnParams, object);
        attackVars->PanelParamFlags2 = linked.object_address; /* the spawned object, or 0 */
        return;
    }

    /* Later steps. */
    if (*attackVars->AiAttackParams != 0) {
        /* Attack param is set: mark the attack step and set the guard state if an object was stored. */
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
        if (attackVars->PanelParamFlags2 != 0) {
            set_entity_guard_state(attackVars->PanelParamObject, 0);
        }
        return;
    }

    /* Count down the step timer; keep waiting while it is still positive. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return;
    }

    /* Timer expired: clear the flag, leave the attack state, and apply the stored guard state. */
    call_object_clearFlag_ai_guardAttackStep(1, object);
    ExitAttackResult exitResult = exit_attack_state_object_exitAttackState(object);
    if (attackVars->PanelParamFlags2 != 0) {
        set_entity_guard_state(attackVars->PanelParamObject, exitResult.ai_or_collision_data);
    }
}

Next ai_guardAttackStep(void) {
    ai_guardAttackStep_impl(R3, R4, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chargeAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_chargeAttackStep(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

PanelPos_ai_getChargeThroughPanelX charge_through_panel_x(BattleObject *object, AIAttackVars *attackVars);
typedef struct {
    u32 x;
    u32 y;
} call_ai_getChargeThroughPanelX_result;
/* generated wrapper: ai_getChargeThroughPanelX calls its typed function charge_through_panel_x directly (C values, no guest registers) */
static inline call_ai_getChargeThroughPanelX_result call_ai_getChargeThroughPanelX(BattleObject *object,
                                                                                   AIAttackVars *attackVars) {
    PanelPos_ai_getChargeThroughPanelX result = charge_through_panel_x(object, attackVars);
    return (call_ai_getChargeThroughPanelX_result){result.x, result.y};
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_ai_chargeAttackStep(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

call_spawnIllusionObject_80E33FA_result_aiAttack_spawnChargeAfterimage_80FCFA8 spawn_charge_afterimage(
    BattleObject *object);

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_ai_chargeAttackStep(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

u32 aim_at_target_panel(BattleObject *obj, AIAttackVars *vars);

SpawnResult_sub_80D4C0A spawn_attack_child(AIAttackVars *attack_vars, u32 element_mask, u32 arg2, u32 arg3, u32 arg4,
                                           BattleObject *parent);
/* generated wrapper: aiAttack_spawnLinkedHitObject_80D4C0A calls its typed function spawn_attack_child directly (C values, no guest registers) */
static inline u32 call_aiAttack_spawnLinkedHitObject_80D4C0A(AIAttackVars *attack_vars, u32 element_mask, u32 arg2,
                                                             u32 arg3, u32 arg4, BattleObject *parent) {
    return spawn_attack_child(attack_vars, element_mask, arg2, arg3, arg4, parent).object;
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_ai_chargeAttackStep(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_chargeAttackStep (0x080FC444): one frame of the charge attack.
 * First frame: start charging, find the panel to charge toward, then either end the
 * attack, go straight to the hit state (already on the target panel), or begin the move.
 * Every frame after that: move by velocity, update panels, and count down the timer. */

enum {
    HIT_ELEMENT_CHARGE = 0x14, /* AttackStep value set when the charge finishes */
    HIT_OBJECT_ELEMENT_MASK = 0xFF
};

/* What one step leaves behind for the caller: the status value (which also gives N and Z),
 * three leftover values from the last thing done, and the C and V flags. */

/* The attack is over: object_exitAttackState ends it. */
static ChargeStepResult_ai_chargeAttackStep end_charge_attack(BattleObject *obj) {
    ExitAttackResult ended = exit_attack_state_object_exitAttackState(obj);
    ChargeStepResult_ai_chargeAttackStep res;

    res.status = 0;
    /* the first word of the exit result: the value it leaves beside the status */
    res.detail = *(const u32 *)&ended;
    /* NOT EXACT when ending the attack keeps these two values (keep_mask set): the original
     * then leaves what the calls before the exit left there, which their typed interfaces
     * used here do not return. They are 0 in that case. */
    res.first_coord = ended.object_flags;
    res.second_coord = ended.ai_data;
    res.carry = ended.carry != 0;
    res.overflow = false;
    return res;
}

/* Already on the target panel: go straight to the hit state. The timer is not touched. */
static ChargeStepResult_ai_chargeAttackStep reached_target_panel(AIAttackVars *aiVars, u32 panelX, u32 panelY) {
    ChargeStepResult_ai_chargeAttackStep res;

    aiVars->StepAndInitFlag = HIT_ELEMENT_CHARGE;
    res.status = HIT_ELEMENT_CHARGE;
    res.detail = panelY;
    res.first_coord = panelX;
    res.second_coord = panelY;
    /* from the panel comparison that matched */
    res.carry = true;
    res.overflow = false;
    return res;
}

/* First step, target elsewhere: reserve the destination panel and spawn the charge effects. */
static void begin_charge_move(BattleObject *obj, AIAttackVars *aiVars) {
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    call_spawnIllusionObject_80E33FA_result_aiAttack_spawnChargeAfterimage_80FCFA8 after;
    u32 aim;

    obj->FuturePanelX = panelX;
    obj->FuturePanelY = panelY;
    call_object_reservePanel_ai_chargeAttackStep(panelX, panelY, (ObjectHeader *)obj);
    after = spawn_charge_afterimage(obj);
    call_object_setFlag1_ai_chargeAttackStep(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    aim = aim_at_target_panel(obj, aiVars);
    /* the hit object is given the object's action bytes, starting at CurAction */
    aiVars->ScratchPointerOrPanel = call_aiAttack_spawnLinkedHitObject_80D4C0A(
        (AIAttackVars *)&obj->CurAction, HIT_OBJECT_ELEMENT_MASK, aim, after.z, 1, obj);
}

/* Every frame after the first: move by velocity, update panels, count down the timer. */
static ChargeStepResult_ai_chargeAttackStep advance_charge(BattleObject *obj, AIAttackVars *aiVars) {
    ChargeStepResult_ai_chargeAttackStep res;
    CollisionPanelsResult panels;
    u32 prevPanelX, timer;
    s32 remaining;

    obj->YCoord = obj->YCoord + obj->YVelocity;
    obj->XCoord = obj->XCoord + obj->XVelocity;

    prevPanelX = obj->PanelX;
    call_object_setPanelsFromCoordinates_ai_chargeAttackStep(obj);
    panels = update_collision_panels_object_updateCollisionPanels(obj);
    res.detail = panels.delta_y;
    res.first_coord = panels.old_x;
    res.second_coord = panels.old_y;

    /* Leave an afterimage when the object has moved to a different panel. */
    if (obj->PanelX != prevPanelX) {
        call_spawnIllusionObject_80E33FA_result_aiAttack_spawnChargeAfterimage_80FCFA8 after =
            spawn_charge_afterimage(obj);
        res.detail = after.x;
        res.first_coord = after.y;
        res.second_coord = after.z;
    }

    /* Count down the step timer. */
    timer = aiVars->StepTimer;
    remaining = timer - 1;
    aiVars->StepTimer = remaining;
    res.carry = timer != 0;
    res.overflow = false;

    if (remaining > 0) {
        res.status = remaining;
    } else {
        /* Timer ran out: the charge is complete. */
        aiVars->StepAndInitFlag = HIT_ELEMENT_CHARGE;
        res.status = HIT_ELEMENT_CHARGE;
    }
    return res;
}

ChargeStepResult_ai_chargeAttackStep run_charge_attack(BattleObject *obj, AIAttackVars *aiVars) {
    call_ai_getChargeThroughPanelX_result target;

    if (aiVars->StepInitialized != 0) {
        return advance_charge(obj, aiVars);
    }

    /* First step: start charging and find the panel to charge toward. */
    aiVars->StepInitialized = AI_STEP_INITIALIZED;
    call_object_clearFlag_ai_chargeAttackStep(1, obj);
    aiVars->ScratchPointerOrPanel = 0;

    target = call_ai_getChargeThroughPanelX(obj, aiVars);
    if (target.x == 0) {
        return end_charge_attack(obj); /* no panel to charge toward */
    }

    aiVars->TargetPanelX = target.x;
    aiVars->TargetPanelY = target.y;

    if (target.x == obj->PanelX && target.y == obj->PanelY) {
        return reached_target_panel(aiVars, target.x, target.y);
    }

    begin_charge_move(obj, aiVars);
    return advance_charge(obj, aiVars);
}

/* ai_chargeAttackStep: r5 = object, r7 = AI attack vars; r4 to r6 are kept for the caller. */
Next ai_chargeAttackStep(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    ChargeStepResult_ai_chargeAttackStep step = run_charge_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    R0 = step.status, R1 = step.detail, R2 = step.first_coord, R3 = step.second_coord;
    SET_FLAGS_NZ(step.status);
    cpu.c = step.carry;
    cpu.v = step.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_field_08_to_8(BattleObject *object);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackChargeFrontPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    CHARGE_STATE_INIT = 0,
    CHARGE_BLINK_BIT_ai_attackChargeFrontPanel = 1 << 2, /* highlight is on 4 frames, off 4 frames */
    CHARGE_DONE_VALUE_ai_attackChargeFrontPanel = 0x18,
    SCRATCH_OBJECT_STATE_WORD_ai_attackChargeFrontPanel = 8, /* state word set by set_field_08_to_8 */
    PANEL_SHAPE_SINGLE_ai_attackChargeFrontPanel = 1
};

/* One frame of an AI attack's charge-up: the first frame sets up the timer, later frames
 * blink the panel in front of the user until the timer runs out.
 * stateWordOrRow receives the state word given to the scratch object, or the highlighted row
 * (which the highlight may then replace); otherwise it is left alone. */
ChargeFrontPanelResult charge_front_panel(BattleObject *object, Rec_charge_front_panel_attackVars *attackVars,
                                          u32 *stateWordOrRow, bool carryIn, bool overflowIn) {
    ChargeFrontPanelResult result;

    if (attackVars->StepInitialized == CHARGE_STATE_INIT) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackBoost2;
        attackVars->ChargeCycles = 0;

        BattleObject *scratch = attackVars->ScratchPointerOrPanel;
        result.value = (uintptr_t)scratch;
        if (scratch != NULL) {
            set_field_08_to_8(scratch);
            *stateWordOrRow = SCRATCH_OBJECT_STATE_WORD_ai_attackChargeFrontPanel;
        }

        /* this path leaves carry and overflow as they were */
        result.carry = carryIn;
        result.overflow = overflowIn;
        return result;
    }

    u32 cycles = attackVars->ChargeCycles + 1;
    attackVars->ChargeCycles = cycles;

    if ((cycles & CHARGE_BLINK_BIT_ai_attackChargeFrontPanel) == 0) {
        u32 column = call_object_getFrontDirection_ai_attackChargeFrontPanel(object) + object->PanelX;
        u32 row = object->PanelY;
        *stateWordOrRow = row;
        highlight_panel_region(column, row, PANEL_SHAPE_SINGLE_ai_attackChargeFrontPanel,
                               object->AllianceAndDirectionFlip);
    }

    u32 timer = attackVars->StepTimer;
    u32 remaining = timer - 1;
    attackVars->StepTimer = remaining;

    /* carry and overflow of timer - 1; a halfword timer can never overflow */
    result.carry = timer >= 1;
    result.overflow = false;
    result.value = remaining;
    if ((s32)remaining <= 0) {
        attackVars->StepAndInitFlag = CHARGE_DONE_VALUE_ai_attackChargeFrontPanel;
        result.value = CHARGE_DONE_VALUE_ai_attackChargeFrontPanel;
    }
    return result;
}

Next ai_attackChargeFrontPanel(void) {
    ChargeFrontPanelResult result = charge_front_panel(G(BattleObject, R5), G(Rec_charge_front_panel_attackVars, R7),
                                                       &R1, CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupAndStrikeFrontPanel_80FC51C ── */
FrontDirection front_direction_of(BattleObject *obj);
#define WORD_ALL_ONES_aiAttack_windupAndStrikeFrontPanel_80FC51C 0xFFFFFFFF /* a word with every bit set */

/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_aiAttack_windupAndStrikeFrontPanel_80FC51C(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_aiAttack_windupAndStrikeFrontPanel_80FC51C(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_aiAttack_windupAndStrikeFrontPanel_80FC51C;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_aiAttack_windupAndStrikeFrontPanel_80FC51C
call_object_getCoordinatesForPanels_aiAttack_windupAndStrikeFrontPanel_80FC51C(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_aiAttack_windupAndStrikeFrontPanel_80FC51C){result.x, result.y};
}

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack_b11(u32 *result_slot, u32 result_slot_address,
                                                                        u32 x, u32 y, u32 z, BattleObject *attacker);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void spawn_attack_collision_ai_spawnAttackCollision(u32 panel_x, u32 panel_y, u32 extra_flags, BattleObject *object,
                                                    AIAttackVars *attack_vars);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    STRIKE_TIMER_FRAMES = 0x14,                                         /* step timer value at which the strike fires */
    NEXT_ATTACK_STEP_aiAttack_windupAndStrikeFrontPanel_80FC51C = 0x1C, /* step entered when the timer runs out */
    WINDUP_SOUND_aiAttack_windupAndStrikeFrontPanel_80FC51C = 0xB0,     /* sound effect played as the windup starts */
    WINDUP_COUNTER_FRAMES = 0xC,                                        /* counter time granted during the windup */
    STRIKE_COLLISION_FLAGS = 1,
    STRIKE_EFFECT_PARAM = 0x18,       /* low byte of the hit effect's parameters */
    STRIKE_EFFECT_HEIGHT = 0x10 << 16 /* 16.16 fixed-point height of the hit effect */
};

/* aiAttack_windupAndStrikeFrontPanel_80FC51C: AI attack that winds up, then strikes the front panel.
 *
 * First call (StepInitialized == 0): set the strike element and the windup animation, spawn the
 *   temp attack, play the windup sound, open the counter window and start the step timer.
 * Later calls: count the timer down. At STRIKE_TIMER_FRAMES the strike fires. When the timer
 *   runs out, the attack moves to its next step. */

/* What the attack leaves for its caller. The N and Z flags follow value; C and V follow
 * the comparison of cmp_left with cmp_right. keep_mask is all ones when the three counter
 * values are not replaced (they are then zero here), and zero when they are. */

/* Strike phase: spawn the attack collision on the front panel, then the hit effect. */
static WindupStrikeResult strike_front_panel(BattleObject *object, AIAttackVars *vars) {
    u32 front_direction = call_object_getFrontDirection_aiAttack_windupAndStrikeFrontPanel_80FC51C(object);
    u32 collision_column = front_direction + object->PanelX;
    u32 collision_row = object->PanelY;
    spawn_attack_collision_ai_spawnAttackCollision(collision_column, collision_row, STRIKE_COLLISION_FLAGS, object,
                                                   vars);

    /* The effect is flipped to match the attacker. */
    u32 effect_params =
        (call_object_getFlip_aiAttack_windupAndStrikeFrontPanel_80FC51C(object) << 8) + STRIKE_EFFECT_PARAM;

    front_direction = call_object_getFrontDirection_aiAttack_windupAndStrikeFrontPanel_80FC51C(object);
    u32 effect_column = front_direction + object->PanelX;
    u32 effect_row = object->PanelY;
    call_object_getCoordinatesForPanels_result_aiAttack_windupAndStrikeFrontPanel_80FC51C position =
        call_object_getCoordinatesForPanels_aiAttack_windupAndStrikeFrontPanel_80FC51C(effect_column, effect_row);
    BattleObject *effect = spawn_effect_object_0(position.x, position.y, STRIKE_EFFECT_HEIGHT, effect_params);

    /* The spawn leaves carry and overflow clear. */
    return (WindupStrikeResult){
        (uintptr_t)effect, WORD_ALL_ONES_aiAttack_windupAndStrikeFrontPanel_80FC51C, 0, 0, 0, 0, 1};
}

WindupStrikeResult windup_and_strike_front_panel(u32 attack_x, u32 attack_y, u32 attack_z, BattleObject *object,
                                                 AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        /* Windup: enter the strike element, play the windup animation and start the timer. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_ATTACK_START;

        u32 *result_slot = vars->ScratchWords;
        SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn;
        spawn = spawn_temp_attack_b11(result_slot, vars->ScratchVarWord, attack_x, attack_y, attack_z, object);

        play_sound_effect(WINDUP_SOUND_aiAttack_windupAndStrikeFrontPanel_80FC51C, spawn.header_flags_or_slot_mask);

        CounterResult counter = set_counter_time(WINDUP_COUNTER_FRAMES, object, attack_z);

        vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        return (WindupStrikeResult){AI_ATTACK_STEP_TIMER_WAIT_STANDARD,
                                    0,
                                    counter.actor_type_or_mask,
                                    (uintptr_t)counter.ai_data,
                                    counter.collision_address,
                                    counter.flag_lhs,
                                    counter.flag_rhs};
    }

    /* Count the timer down. */
    s32 step_timer = vars->StepTimer - 1;
    vars->StepTimer = step_timer;

    if (step_timer == STRIKE_TIMER_FRAMES) {
        return strike_front_panel(object, vars);
    }

    if (step_timer > 0) {
        return (WindupStrikeResult){
            step_timer, WORD_ALL_ONES_aiAttack_windupAndStrikeFrontPanel_80FC51C, 0, 0, 0, step_timer, 0};
    }

    /* Timer ran out: move on to the next step. */
    vars->StepAndInitFlag = NEXT_ATTACK_STEP_aiAttack_windupAndStrikeFrontPanel_80FC51C;
    return (WindupStrikeResult){NEXT_ATTACK_STEP_aiAttack_windupAndStrikeFrontPanel_80FC51C,
                                WORD_ALL_ONES_aiAttack_windupAndStrikeFrontPanel_80FC51C,
                                0,
                                0,
                                0,
                                NEXT_ATTACK_STEP_aiAttack_windupAndStrikeFrontPanel_80FC51C,
                                0};
}

/* aiAttack_windupAndStrikeFrontPanel_80FC51C(r1, r2, r3, r5 = battle object, r7 = AI attack vars) */
Next aiAttack_windupAndStrikeFrontPanel_80FC51C(void) {
    /* The original keeps these; callees with register code inside may not. */
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    WindupStrikeResult res = windup_and_strike_front_panel(R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = res.value;
    R1 = (R1 & res.keep_mask) | res.actor_type_or_mask, R2 = (R2 & res.keep_mask) | res.ai_data_address,
    R3 = (R3 & res.keep_mask) | res.collision_address;
    SET_FLAGS_CMP(res.cmp_left, res.cmp_right);
    SET_FLAGS_NZ(res.value);
    R4 = entryR4, R5 = entryR5, R6 = entryR6, R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeThenHit ── */
/* Value written over AttackStep and StepInitialized together when the charge ends. */
enum { HIT_ACTIVE = 0x20 };

/* Attack step that charges for AttackDuration frames, then turns on its hit.
 * StepInitialized doubles as the "charge started" marker.
 * carry/overflow are the flags at entry; the first frame leaves them unchanged. */
ChargeThenHitResult charge_then_hit(AIAttackVars *vars, bool carry, bool overflow) {
    ChargeThenHitResult result;
    result.carry = carry;
    result.overflow = overflow;

    if (vars->StepInitialized == 0) {
        /* first frame: mark the charge as started and load its timer */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        u32 duration = vars->AttackDuration;
        vars->StepTimer = duration;
        result.value = duration;
        return result;
    }

    /* count the charge down by one frame */
    u32 timer = vars->StepTimer;
    u32 remaining = timer - 1;
    vars->StepTimer = remaining;
    result.carry = timer >= 1;
    result.overflow = (((timer ^ 1) & (timer ^ remaining)) >> 31) != 0;
    result.value = remaining;

    if (timer <= 1) {
        /* charge finished: enable the hit; the halfword store also clears StepInitialized */
        result.value = HIT_ACTIVE;
        *(u16 *)&vars->AttackStep = HIT_ACTIVE;
    }
    return result;
}

Next ai_attackChargeThenHit(void) {
    ChargeThenHitResult r = charge_then_hit(G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_stepAttackLungeCommit ── */
u32 clear_word_if_non_null(u32 *word, u32 current_value);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_stepAttackLungeCommit (0x080FC5AE): one tick of the lunge attack. The first tick enters the
 * lunge, snaps the object onto its future panel and starts the step timer. Later ticks count the
 * timer down and, when it runs out, leave the attack state. */

enum {
    LUNGE_ANIM_ID = 3,
    LUNGE_COMMIT_FRAMES = 13,
    LUNGE_CLEARED_OBJECT_FLAGS_ai_stepAttackLungeCommit = 0x40 /* ObjectFlags1 bits dropped when the lunge starts */
};

void ai_lungeCommitOrTick(BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        /* First tick: enter the lunge and commit to the target panel. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = LUNGE_ANIM_ID;

        /* The whole word at ScratchVar is the address of a word to clear. */
        u32 *scratchWord = *(u32 **)&vars->ScratchVar;
        clear_word_if_non_null(scratchWord, 0);

        u32 futureX = obj->FuturePanelX;
        u32 futureY = obj->FuturePanelY;
        obj->PanelX = futureX;
        obj->PanelY = futureY;
        remove_panel_reserve(futureX, futureY, (uintptr_t)obj);
        set_coordinates_from_panels(obj);
        update_collision_panels_object_updateCollisionPanels(obj);

        clear_object_flags(LUNGE_CLEARED_OBJECT_FLAGS_ai_stepAttackLungeCommit, obj);
        object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);

        vars->StepTimer = LUNGE_COMMIT_FRAMES;
        return;
    }

    /* Later ticks: count the step timer down; leave the attack state once it runs out. */
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer <= 0) {
        exit_attack_state_object_exitAttackState(obj);
    }
}

Next ai_stepAttackLungeCommit(void) {
    ai_lungeCommitOrTick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackRunHitElementStep_80FC5FA ── */
/* the handlers of off_80FC60C (typed functions, called directly) */
void start_attack_move_sub_80FC628(BattleObject *obj, AIAttackVars *attack);
CollisionPanelsResult attack_move_step(BattleObject *battle_object, AIAttackVars *attack_vars);
void wait_then_set_attack_step(AIAttackVars *attackVars);
HighlightRegionLeftovers charge_with_front_panel_highlight(BattleObject *object, AIAttackVars *attackVars,
                                                           HighlightRegionLeftovers leftovers);
void attack_strike_ahead_step(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *attacker, AIAttackVars *attack_vars);
void wood_countdown_hit(AIAttackVars *attackVars);
MoveToFuturePanelLeftovers moveToFuturePanelThenExit(BattleObject *object, AIAttackVars *attackVars,
                                                     u32 collisionOrAiData, u32 panelYOrAiData);
/* Selectors of off_80FC60C (a byte offset; the ROM words, in order: 0x080fc629, 0x080fc685, 0x080fc6ad, 0x080fc6bd, 0x080fc701, 0x080fc773, 0x080fc793). */
enum {
    RUN_AI_ATTACK_RESERVE_CHOSEN_AND_CURRENT_PANEL_80FC628 = 0,
    RUN_AI_ATTACK_MOVE_STEP = 4,
    RUN_AI_ATTACK_WAIT_SET_ATTACK_STEP = 8,
    RUN_AI_ATTACK_CHARGE_WITH_FRONT_PANEL_HIGHLIGHT_80FC6BC = 12,
    RUN_AI_ATTACK_STRIKE_AHEAD_STEP = 16,
    RUN_AI_ATTACK_WOOD_COUNTDOWN_HIT = 20,
    RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_THEN_EXIT_80FC792 = 24,
};

/* Looks up the handler for the attack's AttackStep byte and runs it. The table is
 * indexed by that byte used as a plain byte offset (not scaled by 4), as in the
 * original's `ldr r1, [r1, r0]`. */
static void run_attack_step_ai_attackRunHitElementStep_80FC5FA(AIAttackVars *attackVars, BattleObject *obj, u32 spawn_y,
                                                               u32 spawn_z) {
    u32 hitElement = attackVars->AttackStep;
    switch (hitElement) {
    case RUN_AI_ATTACK_RESERVE_CHOSEN_AND_CURRENT_PANEL_80FC628:
        start_attack_move_sub_80FC628(obj, attackVars);
        break;
    case RUN_AI_ATTACK_MOVE_STEP:
        attack_move_step(obj, attackVars);
        break;
    case RUN_AI_ATTACK_WAIT_SET_ATTACK_STEP:
        wait_then_set_attack_step(attackVars);
        break;
    case RUN_AI_ATTACK_CHARGE_WITH_FRONT_PANEL_HIGHLIGHT_80FC6BC:
        charge_with_front_panel_highlight(obj, attackVars, (HighlightRegionLeftovers){0, 0});
        break;
    case RUN_AI_ATTACK_STRIKE_AHEAD_STEP:
        /* attack_strike_ahead_step takes the handler's address, which the original leaves in its register */
        attack_strike_ahead_step(off_80FC60C[RUN_AI_ATTACK_STRIKE_AHEAD_STEP / sizeof(*off_80FC60C)], spawn_y, spawn_z,
                                 obj, attackVars);
        break;
    case RUN_AI_ATTACK_WOOD_COUNTDOWN_HIT:
        wood_countdown_hit(attackVars);
        break;
    case RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_THEN_EXIT_80FC792:
        moveToFuturePanelThenExit(obj, attackVars, 0, spawn_z);
        break;
    default: /* out of domain: byte offset 28 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf711b500) */
        break;
    }
}

Next ai_attackRunHitElementStep_80FC5FA(void) {
    u32 saved_r5 = R5, saved_r4 = R4;
    u32 saved_r7 = R7;
    run_attack_step_ai_attackRunHitElementStep_80FC5FA(G(AIAttackVars, R7), G(BattleObject, R5), R2, R3);
    R7 = saved_r7;
    R5 = saved_r5; /* a handler may work on another object; the caller goes on with its own */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_reserveChosenAndCurrentPanel_80FC628 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Clear the move flag and hand control back to the object's attack state machine. */
static void abort_attack_move(BattleObject *obj, AIAttackVars *attack) {
    attack->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

/* Start the attack move. If the object can't move, or the panel chooser returns no panel,
 * end the attack state instead. Otherwise claim the chosen panel, reserve the object's current
 * panel as its future panel, lock sliding, and start the move animation. */
void start_attack_move_sub_80FC628(BattleObject *obj, AIAttackVars *attack) {
    if (!object_can_move(obj)) {
        abort_attack_move(obj, attack);
        return;
    }

    /* Panel flag requirements handed to the chooser. */
    u32 required_flags = dword_80FC67C;
    u32 excluded_flags = dword_80FC680;

    AiPanelPosition panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback,
                                                   required_flags, excluded_flags, obj, attack);

    if (panel.x == 0) {
        abort_attack_move(obj, attack);
        return;
    }

    /* Remember the chosen panel and reserve it. */
    attack->TargetPanelX = panel.x;
    attack->TargetPanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);

    /* Future panel becomes the current panel, and that panel is reserved too. */
    u32 current_panel_x = obj->PanelX;
    u32 current_panel_y = obj->PanelY;
    obj->FuturePanelX = current_panel_x;
    obj->FuturePanelY = current_panel_y;
    reserve_panel(current_panel_x, current_panel_y, (ObjectHeader *)obj);

    /* Lock sliding and start the move animation. */
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    obj->CurAnim = CUR_ANIM_DESPAWN;
    attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack->AttackSucceeded = 1;
    attack->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* aiAttack_reserveChosenAndCurrentPanel_80FC628(r5 = object, r7 = attack vars) */
Next aiAttack_reserveChosenAndCurrentPanel_80FC628(void) {
    start_attack_move_sub_80FC628(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackMoveStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackMoveStep(BattleObject *battle_object) {
    set_coordinates_from_panels(battle_object);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* ai_attackMoveStep: 080FC684-080FC6AC, bn6f asm31.s:156622.
 * Counts down the attack's step timer. When it runs out, snaps the object onto
 * the target panel, updates its collision panels, and re-arms the timer and
 * the attack step. */
CollisionPanelsResult attack_move_step(BattleObject *battle_object, AIAttackVars *attack_vars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* The timer is a u16; the step is done in signed arithmetic, so a timer of 0
     * (result -1) is not above zero and the attack moves on. */
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return panels;
    }

    battle_object->CurAnim = CUR_ANIM_ANIM_WAIT;

    u8 panel_x = attack_vars->TargetPanelX;
    u8 panel_y = attack_vars->TargetPanelY;
    battle_object->PanelX = panel_x;
    battle_object->PanelY = panel_y;

    call_object_setCoordinatesFromPanels_ai_attackMoveStep(battle_object);
    panels = update_collision_panels_object_updateCollisionPanels(battle_object);

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    /* The original stores a halfword at AttackStep, which covers AttackStep and
     * StepInitialized: the low byte goes first, then the high byte (0). */
    attack_vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attack_vars->StepInitialized = 0;

    return panels;
}

/* ai_attackMoveStep: r5 = battle object, r7 = attack vars. */
Next ai_attackMoveStep(void) {
    CollisionPanelsResult panels = attack_move_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitSetHitElement ── */
/* Count down the attack's step timer; when it runs out, set the attack's attack step.
 * The timer is stored as 16 bits, but the expiry test uses the signed result of the
 * subtraction, so a timer that was already 0 also counts as expired. */
void wait_then_set_attack_step(AIAttackVars *attackVars) {
    s32 timeLeft = attackVars->StepTimer - 1;

    attackVars->StepTimer = timeLeft;
    if (timeLeft <= 0) {
        /* The original writes AI_ATTACK_STEP_INTRO as one 16-bit store over AttackStep (0x00)
         * and StepInitialized (0x01). The header has no u16 member at 0x00, so the two bytes are
         * written separately (low byte first, as the halfword store did). This keeps the same
         * final bytes but not the same access width. */
        attackVars->AttackStep = AI_ATTACK_STEP_INTRO & 0xFF;
        attackVars->StepInitialized = AI_ATTACK_STEP_INTRO >> 8;
    }
}

/* ai_attackWaitSetHitElement(r7 = AI attack vars) */
Next ai_attackWaitSetHitElement(void) {
    wait_then_set_attack_step(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_chargeWithFrontPanelHighlight_80FC6BC ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    FRONT_PANEL_HIGHLIGHT_SHAPE = 4, /* panel shape flashed in front of the attacker */
};

/* Charging attack with a front-panel flash.
 * First call: switch the attacker to the charge animation (anim 0xF), set the
 * attack element to 4, start the step timer from AttackBoost2, and reset the
 * charge cycle count.
 * Later calls: count the charge cycle, and on the "on" half of every 8-cycle
 * period (cycle bit 2 clear) highlight the panel in front of the attacker.
 * Then count the step timer down, and when it reaches zero set the attack step
 * to 0x10.
 * Returns what the highlight left behind, or the values passed in when no
 * highlight is made. */
HighlightRegionLeftovers charge_with_front_panel_highlight(BattleObject *object, AIAttackVars *attackVars,
                                                           HighlightRegionLeftovers leftovers) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_WAIT_TIMER;
        attackVars->StepTimer = attackVars->AttackBoost2;
        attackVars->ChargeCycles = 0;
        return leftovers;
    }

    u32 cycles = attackVars->ChargeCycles + 1;
    attackVars->ChargeCycles = cycles;

    /* Flash on when bit 2 of the cycle count is clear. */
    if (((cycles >> 2) & 1) == 0) {
        u32 frontDirection = front_direction_of(object).facing_multiplier;
        u32 panelX = frontDirection + object->PanelX;
        leftovers = highlight_panel_region(panelX, object->PanelY, FRONT_PANEL_HIGHLIGHT_SHAPE,
                                           object->AllianceAndDirectionFlip);
    }

    /* Count the step timer down; when it runs out, set the attack step. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    }

    return leftovers;
}

/* aiAttack_chargeWithFrontPanelHighlight_80FC6BC: r5 = object, r7 = attack vars. */
Next aiAttack_chargeWithFrontPanelHighlight_80FC6BC(void) {
    HighlightRegionLeftovers untouched = {R2, R3};
    HighlightRegionLeftovers leftovers =
        charge_with_front_panel_highlight(G(BattleObject, R5), G(AIAttackVars, R7), untouched);
    RETURN_TO_CALLER();
}

/* ── ai_attackStrikeAheadStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack_b11(u32 *result_slot, u32 result_slot_address,
                                                                        u32 x, u32 y, u32 z, BattleObject *attacker);
/* generated wrapper: battle_spawnTempAttackB11 calls its typed function spawn_temp_attack_b11 directly (C values, no guest registers) */
static inline u32 call_battle_spawnTempAttackB11_ai_attackStrikeAheadStep(u32 r0, u32 x, u32 y, u32 z,
                                                                          BattleObject *attacker) {
    return spawn_temp_attack_b11(G(u32, r0), r0, x, y, z, attacker).header_flags_or_slot_mask;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
FrontDirection front_direction_of(BattleObject *obj);
void spawn_attack_collision_ai_spawnAttackCollision(u32 panel_x, u32 panel_y, u32 extra_flags, BattleObject *object,
                                                    AIAttackVars *attack_vars);
ObjectFlip read_object_flip(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* ai_attackStrikeAheadStep: 080FC700-080FC772 THUMB (bn6f asm31.s:156707). Strike-ahead attack AI
 * step. - Idle (StepInitialized == 0): switch to the strike attack, play its sound, set the counter time
 * and start the step timer at 30. - Otherwise count the step timer down: at 20 spawn the collision one
 * panel ahead and the effect object, at 0 or below write the finish value, in between do nothing. */

enum {
    STRIKE_ANIM = 5,
    STRIKE_SOUND = 0xB0,
    STRIKE_COUNTER_TIME = 0xC,
    STRIKE_START_TIMER = 0x1E, /* 30 frames */
    STRIKE_SPAWN_TIMER = 0x14, /* timer value that fires the strike */
    STRIKE_FINISH_STEP = 0x14, /* written once the timer has run out */
    STRIKE_COLLISION_FLAGS_ai_attackStrikeAheadStep = 4,
    STRIKE_EFFECT_ID = 0x27,
    STRIKE_EFFECT_HEIGHT_ai_attackStrikeAheadStep = 0x10 /* whole pixels of the 16.16 Z position */
};

/* Panel column of the tile in front of the object (facing offset plus its column). */
static u32 panel_x_in_front(BattleObject *obj) {
    u32 facing = front_direction_of(obj).facing_multiplier;
    return facing + obj->PanelX;
}

/* Spawn the collision in front of the attacker and the effect object on that panel. */
static void fire_strike_effects(BattleObject *attacker, AIAttackVars *attack_vars) {
    u32 hit_column = panel_x_in_front(attacker);
    u32 hit_row = attacker->PanelY;
    spawn_attack_collision_ai_spawnAttackCollision(hit_column, hit_row, STRIKE_COLLISION_FLAGS_ai_attackStrikeAheadStep,
                                                   attacker, attack_vars);

    u32 flip = read_object_flip(attacker).flipped;
    u32 effect_params = (flip << 8) + STRIKE_EFFECT_ID;

    u32 effect_column = panel_x_in_front(attacker);
    u32 effect_row = attacker->PanelY;
    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(effect_column, effect_row);

    spawn_effect_object_0(position.x, position.y, STRIKE_EFFECT_HEIGHT_ai_attackStrikeAheadStep << 16, effect_params);
}

/* Idle path: start the strike attack. */
static void start_strike_attack(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *attacker,
                                AIAttackVars *attack_vars) {
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    attacker->CurAnim = STRIKE_ANIM;

    u32 sound_param = call_battle_spawnTempAttackB11_ai_attackStrikeAheadStep(attack_vars->ScratchVarWord, spawn_x,
                                                                              spawn_y, spawn_z, attacker);
    play_sound_effect(STRIKE_SOUND, sound_param);
    set_counter_time(STRIKE_COUNTER_TIME, attacker, 0);

    attack_vars->StepTimer = STRIKE_START_TIMER;
}

void attack_strike_ahead_step(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *attacker,
                              AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        start_strike_attack(spawn_x, spawn_y, spawn_z, attacker, attack_vars);
        return;
    }

    /* Count the step timer down; the comparison below is signed. */
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;

    if (timer == STRIKE_SPAWN_TIMER) {
        fire_strike_effects(attacker, attack_vars);
    } else if (timer <= 0) {
        attack_vars->StepAndInitFlag = STRIKE_FINISH_STEP;
    }
}

Next ai_attackStrikeAheadStep(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    attack_strike_ahead_step(R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackWoodCountdownHit ── */
/* Wood attack countdown: the first call sets the attack element and starts the
 * step timer from the attack duration. Later calls count the timer down, and once
 * it runs out they write the attack step. */
void wood_countdown_hit(AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackDuration;
        return;
    }

    s32 timeLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = timeLeft;

    if (timeLeft <= 0) {
        /* The original stores the step-hit value as one 16-bit write: the low byte
         * lands in AttackStep and the high byte in the next byte, StepInitialized. */
        attackVars->AttackStep = AI_ATTACK_STEP_HIT & 0xFF;
        attackVars->StepInitialized = AI_ATTACK_STEP_HIT >> 8;
    }
}

/* ai_attackWoodCountdownHit(r7 = AI attack vars) */
Next ai_attackWoodCountdownHit(void) {
    wood_countdown_hit(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToFuturePanelThenExit_80FC792 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_word_if_non_null(u32 *word, u32 current_value);

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_aiAttack_moveToFuturePanelThenExit_80FC792(u32 gridX, u32 gridY,
                                                                                             u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttack_moveToFuturePanelThenExit_80FC792(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline u32 call_object_updateCollisionPanels_aiAttack_moveToFuturePanelThenExit_80FC792(BattleObject *object) {
    return update_collision_panels_object_updateCollisionPanels(object).old_y;
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_aiAttack_moveToFuturePanelThenExit_80FC792(u32 clear_mask,
                                                                                    BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_aiAttack_moveToFuturePanelThenExit_80FC792(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Moves the attacker onto its future panel, then ends the attack after a short
 * countdown. The two values handed back to the caller are what the callees leave
 * behind (unchanged while counting down). */
enum {
    OBJECT_FLAG_CLEARED_ON_PANEL_MOVE = 0x40,
};

/* First frame of the attack: mark the attack as started, move the object onto
 * its future panel (releasing and reserving panels), and start the countdown. */
static MoveToFuturePanelLeftovers startMoveToFuturePanel_aiAttack_moveToFuturePanelThenExit_80FC792(
    BattleObject *object, AIAttackVars *attackVars) {
    MoveToFuturePanelLeftovers leftovers;

    attackVars->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_ANIM_WAIT;

    /* The second argument only comes back as the result, which nothing reads here. */
    clear_word_if_non_null(attackVars->ScratchWords, 0);

    /* Release the reservation on the current panel. */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    call_object_removePanelReserve_aiAttack_moveToFuturePanelThenExit_80FC792(panelX, panelY, (uintptr_t)object);

    /* Move to the future panel and release its reservation. */
    u32 futureX = object->FuturePanelX;
    u32 futureY = object->FuturePanelY;
    object->PanelX = futureX;
    object->PanelY = futureY;
    call_object_removePanelReserve_aiAttack_moveToFuturePanelThenExit_80FC792(futureX, futureY, (uintptr_t)object);

    call_object_setCoordinatesFromPanels_aiAttack_moveToFuturePanelThenExit_80FC792(object);
    leftovers.panelYOrAiData = call_object_updateCollisionPanels_aiAttack_moveToFuturePanelThenExit_80FC792(object);
    call_object_clearFlag_aiAttack_moveToFuturePanelThenExit_80FC792(OBJECT_FLAG_CLEARED_ON_PANEL_MOVE, object);
    leftovers.collisionOrAiData = call_object_setFlag1_aiAttack_moveToFuturePanelThenExit_80FC792(
        1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER;
    return leftovers;
}

MoveToFuturePanelLeftovers moveToFuturePanelThenExit(BattleObject *object, AIAttackVars *attackVars,
                                                     u32 collisionOrAiData, u32 panelYOrAiData) {
    MoveToFuturePanelLeftovers leftovers = {collisionOrAiData, panelYOrAiData};

    if (attackVars->StepInitialized == 0) {
        return startMoveToFuturePanel_aiAttack_moveToFuturePanelThenExit_80FC792(object, attackVars);
    }

    /* Count down; when the timer runs out, end the attack state. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return leftovers;
    }

    ExitAttackResult exitResult = exit_attack_state_object_exitAttackState(object);
    leftovers.collisionOrAiData = exitResult.ai_or_collision_data;
    leftovers.panelYOrAiData = (panelYOrAiData & exitResult.keep_mask) | exitResult.ai_data;
    return leftovers;
}

/* aiAttack_moveToFuturePanelThenExit_80FC792: r5 = object, r7 = attack vars -> r1, r3 */
Next aiAttack_moveToFuturePanelThenExit_80FC792(void) {
    MoveToFuturePanelLeftovers leftovers = moveToFuturePanelThenExit(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = leftovers.collisionOrAiData;
    R3 = leftovers.panelYOrAiData;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementHandler_80FC7E6 ── */
/* aiAttack_dispatchHitElementHandler_80FC7E6: runs the current step of the AI
 * attack. The raw AttackStep byte is a byte offset into the handler table
 * off_80FC7F8. */

enum {
    STEP_CHOOSE_MOVE_PANEL = 0,
    STEP_MOVE_AFTER_TIMER = 4,
    STEP_HIT_FLAGS_TIMER = 8,
    STEP_CHARGE_TELEGRAPH = 12,
    STEP_TWO_PANEL_THRUST = 16,
    STEP_WAIT_TIMEOUT = 20
};

void choose_and_reserve_move_panel(BattleObject *object, AIAttackVars *attackVars);
void attack_step_tick_sub_80FC86C(BattleObject *object_addr, BattleObject *object, AIAttackVars *attack);
void attack_step_timer_hit_flags(BattleObject *object, AIAttackVars *attack_vars);
void charge_attack_update_panel_telegraph(BattleObject *battle_object, AIAttackVars *attack_vars,
                                          u32 row_index_or_flip_mode);
void run_two_panel_thrust_attack(u32 x, u32 y, u32 z, BattleObject *obj, AIAttackVars *vars, u32 *left_first,
                                 u32 *left_second);
ExitAttackResult ai_attack_wait_timeout_step(BattleObject *battleObject, AIAttackVars *attackVars, u32 heldValue);

/* Calls the handler of the attack's current step. thrust_y and thrust_z are
 * passed through to the steps that use them. */
static void dispatch_attack_step_aiAttack_dispatchHitElementHandler_80FC7E6(BattleObject *object,
                                                                            AIAttackVars *attack_vars, u32 thrust_y,
                                                                            u32 thrust_z) {
    switch (attack_vars->AttackStep) {
    case STEP_CHOOSE_MOVE_PANEL:
        choose_and_reserve_move_panel(object, attack_vars);
        break;
    case STEP_MOVE_AFTER_TIMER:
        attack_step_tick_sub_80FC86C(object, object, attack_vars);
        break;
    case STEP_HIT_FLAGS_TIMER:
        attack_step_timer_hit_flags(object, attack_vars);
        break;
    case STEP_CHARGE_TELEGRAPH:
        charge_attack_update_panel_telegraph(object, attack_vars, thrust_z);
        break;
    case STEP_TWO_PANEL_THRUST: {
        /* the thrust receives its own table entry as x */
        u32 handler = off_80FC7F8[STEP_TWO_PANEL_THRUST / sizeof(*off_80FC7F8)];
        u32 left_first;
        u32 left_second;
        run_two_panel_thrust_attack(handler, thrust_y, thrust_z, object, attack_vars, &left_first, &left_second);
        break;
    }
    case STEP_WAIT_TIMEOUT:
        /* the wait step receives its own table entry as the held value */
        ai_attack_wait_timeout_step(object, attack_vars, off_80FC7F8[STEP_WAIT_TIMEOUT / sizeof(*off_80FC7F8)]);
        break;
    default:
        /* past the handler table: out of domain */
        break;
    }
}

/* aiAttack_dispatchHitElementHandler_80FC7E6(r7 = AI attack vars) */
Next aiAttack_dispatchHitElementHandler_80FC7E6(void) {
    u32 saved_r4 = R4, object = R5, attack_vars = R7, return_address = LR;
    dispatch_attack_step_aiAttack_dispatchHitElementHandler_80FC7E6(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    R4 = saved_r4, R5 = object, R7 = attack_vars, LR = return_address;
    RETURN_TO_CALLER();
}

/* ── aiAttack_chooseAndReserveMovePanel_80FC810 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Leave the attack state without a move: clear the moved flag, then exit. */
static void leave_attack_state_aiAttack_chooseAndReserveMovePanel_80FC810(BattleObject *object,
                                                                          AIAttackVars *attackVars) {
    attackVars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

/* Ask the AI for a move panel if the object can move; if it gets one, reserve it and
 * start the slide. Otherwise leave the attack state. */
void choose_and_reserve_move_panel(BattleObject *object, AIAttackVars *attackVars) {
    const Rec_byte_80FC85C *panelMasks;
    AiPanelPosition panel;

    if (!object_can_move(object)) {
        leave_attack_state_aiAttack_chooseAndReserveMovePanel_80FC810(object, attackVars);
        return;
    }

    /* Each alliance has its own pair of panel flag masks for the panel search. */
    panelMasks = &byte_80FC85C[object->Alliance];

    panel = choose_ai_target_panel(0, attackVars->PanelChooseCallback, panelMasks->unk_00, panelMasks->unk_04, object,
                                   attackVars);

    /* An X of 0 means no panel was found. */
    if (panel.x == 0) {
        leave_attack_state_aiAttack_chooseAndReserveMovePanel_80FC810(object, attackVars);
        return;
    }

    /* Record the chosen panel, reserve it, and start the move. */
    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    object->CurAnim = CUR_ANIM_DESPAWN;
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->AttackSucceeded = 1;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

Next aiAttack_chooseAndReserveMovePanel_80FC810(void) {
    choose_and_reserve_move_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToFuturePanelAfterTimer_80FC86C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_80FC86C(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80FC86C(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Attack step timer. Each tick counts the timer down. Once it runs out (it was 0 or 1
 * before this tick), the object moves to its future panel, claims that panel, and the
 * attack timer restarts with the attack step set. Returns the incoming state and flags
 * unchanged while counting. The callee wrappers take guest addresses, so the object's
 * guest address is passed alongside its typed pointer. */

void attack_step_tick_sub_80FC86C(BattleObject *object_addr, BattleObject *object, AIAttackVars *attack) {
    u16 timer = attack->StepTimer;

    attack->StepTimer = timer - 1;
    if (timer > 1) { /* still counting down */
        return;
    }

    object->CurAnim = CUR_ANIM_ANIM_WAIT;

    u8 panel_x = object->FuturePanelX;
    u8 panel_y = object->FuturePanelY;
    object->PanelX = panel_x;
    object->PanelY = panel_y;

    call_object_removePanelReserve_sub_80FC86C(panel_x, panel_y, (uintptr_t)object_addr);
    call_object_setCoordinatesFromPanels_sub_80FC86C(object_addr);
    update_collision_panels_object_updateCollisionPanels(object_addr);

    attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attack->StepInitialized = 0;
}

/* aiAttack_moveToFuturePanelAfterTimer_80FC86C: passes the incoming state and flags through; the object and the
 * attack vars come in as guest addresses and are wrapped as typed pointers here. */
Next aiAttack_moveToFuturePanelAfterTimer_80FC86C(void) {
    attack_step_tick_sub_80FC86C(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTimerHitCFlags ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { OBJECT_FLAG_ATTACK_STEP = 0x40, TIMER_END_ATTACK_STEP = 0xC };

/* Resume movement when the attack step timer expires. */
void attack_step_timer_hit_flags(BattleObject *object, AIAttackVars *attack_vars) {
    s32 time_left = attack_vars->StepTimer - 1;

    attack_vars->StepTimer = time_left;
    if (time_left > 0) {
        return;
    }

    clear_object_flags(OBJECT_FLAG_ATTACK_STEP, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    /* The original halfword store sets AttackStep and clears StepInitialized. */
    const u16 elements = TIMER_END_ATTACK_STEP;
    __builtin_memcpy(&attack_vars->AttackStep, &elements, sizeof(elements));
}

Next ai_attackStepTimerHitCFlags(void) {
    attack_step_timer_hit_flags(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chargeAttackUpdatePanelTelegraph ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    TELEGRAPH_BLINK_OFF_BIT_ai_chargeAttackUpdatePanelTelegraph =
        1 << 2,                 /* the telegraph is drawn only while this cycle-count bit is clear */
    TELEGRAPH_PANELS_AHEAD = 2, /* columns in front of the object */
    TELEGRAPH_PANEL_SHAPE_ai_chargeAttackUpdatePanelTelegraph = 9 /* highlight shape used for the charge telegraph */
};

/* ai_chargeAttackUpdatePanelTelegraph (080FC8B6). First call (StepInitialized == 0): start the charge,
 * set the charge animation, and load the step timer from AttackBoost2. Later calls: count ChargeCycles
 * and, on the first half of every 8-cycle window, highlight the telegraph panel in front of the
 * object. Then count the step timer down; at zero or below, move the attack to its next step. */
void charge_attack_update_panel_telegraph(BattleObject *battle_object, AIAttackVars *attack_vars,
                                          u32 row_index_or_flip_mode) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_object->CurAnim = CUR_ANIM_WAIT_TIMER;
        attack_vars->StepTimer = attack_vars->AttackBoost2;
        attack_vars->ChargeCycles = 0;
        return;
    }

    u32 cycles = attack_vars->ChargeCycles + 1;
    attack_vars->ChargeCycles = cycles;

    if ((cycles & TELEGRAPH_BLINK_OFF_BIT_ai_chargeAttackUpdatePanelTelegraph) == 0) {
        u32 front = front_direction_of(battle_object).facing_multiplier;
        u32 column = front * TELEGRAPH_PANELS_AHEAD + battle_object->PanelX;
        u32 row = battle_object->PanelY;
        u32 flip = battle_object->AllianceAndDirectionFlip;

        row_index_or_flip_mode =
            highlight_panel_region(column, row, TELEGRAPH_PANEL_SHAPE_ai_chargeAttackUpdatePanelTelegraph, flip)
                .row_index_or_flip_mode;
    }

    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    if (remaining <= 0) {
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    }
}

/* Thin adapter: arguments are r5 (battle object) and r7 (attack vars); r1 is left as the highlight call leaves it. */
Next ai_chargeAttackUpdatePanelTelegraph(void) {
    charge_attack_update_panel_telegraph(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── ai_runTwoPanelThrustAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack_b11(u32 *result_slot, u32 result_slot_address,
                                                                        u32 x, u32 y, u32 z, BattleObject *attacker);
/* generated wrapper: battle_spawnTempAttackB11 calls its typed function spawn_temp_attack_b11 directly (C values, no guest registers) */
static inline u32 call_battle_spawnTempAttackB11_ai_runTwoPanelThrustAttack(u32 r0, u32 x, u32 y, u32 z,
                                                                            BattleObject *attacker) {
    return spawn_temp_attack_b11(G(u32, r0), r0, x, y, z, attacker).header_flags_or_slot_mask;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_runTwoPanelThrustAttack(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void spawn_attack_collision_ai_spawnAttackCollision(u32 panel_x, u32 panel_y, u32 extra_flags, BattleObject *object,
                                                    AIAttackVars *attack_vars);

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_ai_runTwoPanelThrustAttack(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_ai_runTwoPanelThrustAttack;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_ai_runTwoPanelThrustAttack
call_object_getCoordinatesForPanels_ai_runTwoPanelThrustAttack(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_ai_runTwoPanelThrustAttack){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* ai_runTwoPanelThrustAttack: a two-stage thrust attack. The first call arms it (plays the
 * sound and starts the step timer); later calls count the timer down and fire the hit
 * and the thrust effect on the panels in front of the object.
 *
 * The attack also leaves two values behind for its caller: the effect's screen X and height
 * (as the effect spawn leaves them), or what setting the counter time returned. */

enum {
    THRUST_SOUND = 0xB0,
    THRUST_COUNTER_FRAMES = 12,
    THRUST_HIT_TIMER = 0x14, /* step timer value for the hit and the far effect */
    THRUST_NEAR_TIMER = 0xF, /* step timer value for the near effect */
    THRUST_FAR_PANELS = 2,
    THRUST_NEAR_PANELS = 1,
    THRUST_COLLISION_FLAGS = 9,
    THRUST_FAR_EFFECT = 0x27,
    THRUST_NEAR_EFFECT = 0x25
};

/* Panel column `panels_ahead` steps in front of `obj`. */
static u32 panel_x_ahead(BattleObject *obj, u32 panels_ahead) {
    u32 front = call_object_getFrontDirection_ai_runTwoPanelThrustAttack(obj);
    return front * panels_ahead + obj->PanelX;
}

/* Spawns the thrust effect on the panel ahead of `obj`. The flip bit goes in bit 8 of the
 * effect parameter, added to effect_base. */
static void spawn_thrust_effect(BattleObject *obj, u32 panels_ahead, u32 effect_base, u32 *left_x, u32 *left_height) {
    u32 flip = call_object_getFlip_ai_runTwoPanelThrustAttack(obj);
    u32 effect_param = (flip << 8) + effect_base;
    u32 panel_x = panel_x_ahead(obj, panels_ahead);
    u32 panel_y = obj->PanelY;
    call_object_getCoordinatesForPanels_result_ai_runTwoPanelThrustAttack pos =
        call_object_getCoordinatesForPanels_ai_runTwoPanelThrustAttack(panel_x, panel_y);
    /* Stored before the spawn, which may replace them. */
    *left_x = pos.x;
    *left_height = 0;
    spawn_effect_object_0(pos.x, pos.y, 0, effect_param);
}

/* Spawn the hit collision on the panel two steps ahead, then the thrust effect there. */
static void thrust_hit_step(BattleObject *obj, AIAttackVars *vars, u32 *left_x, u32 *left_height) {
    u32 panel_x = panel_x_ahead(obj, THRUST_FAR_PANELS);
    u32 panel_y = obj->PanelY;
    spawn_attack_collision_ai_spawnAttackCollision(panel_x, panel_y, THRUST_COLLISION_FLAGS, obj, vars);
    spawn_thrust_effect(obj, THRUST_FAR_PANELS, THRUST_FAR_EFFECT, left_x, left_height);
}

/* First call (StepInitialized == 0): arm the attack, play the sound, and start the timer. */
static void start_thrust_attack(u32 x, u32 y, u32 z, BattleObject *obj, AIAttackVars *vars, u32 *left_actor_mask,
                                u32 *left_collision_address) {
    vars->StepInitialized = AI_STEP_INITIALIZED;
    obj->CurAnim = CUR_ANIM_ATTACK_START;
    u32 result_slot_address = vars->ScratchVarWord;
    u32 spawned = call_battle_spawnTempAttackB11_ai_runTwoPanelThrustAttack(result_slot_address, x, y, z, obj);
    play_sound_effect(THRUST_SOUND, spawned);
    CounterResult counter = set_counter_time(THRUST_COUNTER_FRAMES, obj, *left_collision_address);
    vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
    *left_actor_mask = counter.actor_type_or_mask;
    *left_collision_address = counter.collision_address;
}

/* Later calls: count the step timer down and act on the new value. */
static void step_thrust_timer(BattleObject *obj, AIAttackVars *vars, u32 *left_x, u32 *left_height) {
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;

    if (timer == THRUST_HIT_TIMER) {
        thrust_hit_step(obj, vars, left_x, left_height);
    } else if (timer == THRUST_NEAR_TIMER) {
        spawn_thrust_effect(obj, THRUST_NEAR_PANELS, THRUST_NEAR_EFFECT, left_x, left_height);
    } else if (timer <= 0) {
        /* Timer has run out: flag the attack step. */
        vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    }
}

void run_two_panel_thrust_attack(u32 x, u32 y, u32 z, BattleObject *obj, AIAttackVars *vars, u32 *left_first,
                                 u32 *left_second) {
    if (vars->StepInitialized == 0) {
        start_thrust_attack(x, y, z, obj, vars, left_first, left_second);
    } else {
        step_thrust_timer(obj, vars, left_first, left_second);
    }
}

Next ai_runTwoPanelThrustAttack(void) {
    /* The callees' register code may overwrite these; the caller's values are put back on return. */
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    run_two_panel_thrust_attack(R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = savedR4, R5 = object, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitTimeout ── */
u32 clear_word_if_non_null(u32 *word, u32 current_value);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Keep mask of an exit result that leaves the caller's value as it is. */
#define KEEP_CALLER_VALUE 0xFFFFFFFF

/* ai_attackWaitTimeout: 080FC9A2-080FC9C8 THUMB, bn6f asm31.s:157075
 *
 * Attack wait step. If no attack element is set yet, arm the attack: element 4,
 * step timer = attack duration. Otherwise count the step timer down; when it
 * runs out, clear the scratch word and leave the attack state.
 * While still waiting, the returned value keeps what the caller already held.
 */
ExitAttackResult ai_attack_wait_timeout_step(BattleObject *battleObject, AIAttackVars *attackVars, u32 heldValue) {
    /* Held value passed through, no carry, keep everything else, add nothing. */
    ExitAttackResult stillWaiting = {heldValue, 0, KEEP_CALLER_VALUE, 0, 0};

    if (attackVars->StepInitialized == 0) {
        /* No element yet: arm the attack with the default element and the full duration. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackDuration;
        return stillWaiting;
    }

    /* Count the step timer down in 32 bits, so a timer already at zero goes
     * negative and counts as expired. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return stillWaiting;
    }

    /* Timer expired: clear the word the scratch variable points to (if any),
     * then leave the attack state. The pointer fills the whole word that starts
     * at ScratchVar. */
    u32 *scratchWord = *(u32 **)&attackVars->ScratchVar;
    clear_word_if_non_null(scratchWord, heldValue);
    return exit_attack_state_object_exitAttackState(battleObject);
}

Next ai_attackWaitTimeout(void) {
    ExitAttackResult result = ai_attack_wait_timeout_step(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_runCurrentElementStep_80FC9C8 ── */
AttackStepResult_sub_80FC9F8 attack_step_sub_80FC9F8(BattleObject *obj, u32 r6_in, AIAttackVars *vars);
ChargeArmResult charge_and_arm_strike(BattleObject *obj, AIAttackVars *vars, u32 *detail, u32 *record, u32 *modifier,
                                      bool carry, bool overflow);
u32 advance_to_target_step(BattleObject *object, AIAttackVars *vars, u32 *r1);
AttackStepResult_sub_80FCB64 ai_attack_step_sub_80FCB64(BattleObject *obj, AIAttackVars *vars);
StepTimerResult tick_attack_step_timer_sub_80FCC02(AIAttackVars *attack, bool carryIn, bool overflowIn);
ChargeStepResult_ai_attackElementChargeStep attack_step_charge_step(BattleObject *object, AIAttackVars *attack_vars,
                                                                    u32 scratch_value, bool carry, bool overflow);
PanelTickResult commit_future_panel_move_tick(BattleObject *obj, AIAttackVars *ai_vars);

/* AttackStep values: byte offsets into the step table off_80FC9DC. */
enum {
    STEP_SPAWN_EFFECT_AND_PICK_TARGET = 0x0,
    STEP_CHARGE_AND_ARM_STRIKE = 0x4,
    STEP_ADVANCE_TO_TARGET = 0x8,
    STEP_MOVING_ATTACK = 0xC,
    STEP_WAIT_ATTACK_DURATION = 0x10,
    STEP_ELEMENT_CHARGE = 0x14,
    STEP_COMMIT_PANEL_MOVE = 0x18
};

/* Runs this frame's step of the attack, selected by the current attack step. */
static void run_current_element_step(BattleObject *obj, AIAttackVars *attack_vars, u32 ai_data_address, u32 record,
                                     u32 modifier, bool carry, bool overflow) {
    u32 element = attack_vars->AttackStep;
    /* Some steps take the handler's table entry as an incoming value. */
    u32 step_address = off_80FC9DC[element / sizeof(*off_80FC9DC)];

    switch (element) {
    case STEP_SPAWN_EFFECT_AND_PICK_TARGET:
        attack_step_sub_80FC9F8(obj, ai_data_address, attack_vars);
        break;
    case STEP_CHARGE_AND_ARM_STRIKE:
        charge_and_arm_strike(obj, attack_vars, &step_address, &record, &modifier, carry, overflow);
        break;
    case STEP_ADVANCE_TO_TARGET:
        advance_to_target_step(obj, attack_vars, &step_address);
        break;
    case STEP_MOVING_ATTACK:
        ai_attack_step_sub_80FCB64(obj, attack_vars);
        break;
    case STEP_WAIT_ATTACK_DURATION:
        tick_attack_step_timer_sub_80FCC02(attack_vars, carry, overflow);
        break;
    case STEP_ELEMENT_CHARGE:
        attack_step_charge_step(obj, attack_vars, step_address, carry, overflow);
        break;
    case STEP_COMMIT_PANEL_MOVE:
        commit_future_panel_move_tick(obj, attack_vars);
        break;
    default:
        break; /* past the step table: out of domain */
    }
}

/* aiAttack_runCurrentElementStep_80FC9C8: r5 = attacking object, r7 = attack vars.
 * Restores r7 after the step returns, as the original's pop does. */
Next aiAttack_runCurrentElementStep_80FC9C8(void) {
    u32 attack_vars = R7, saved_r4 = R4;
    run_current_element_step(G(BattleObject, R5), G(AIAttackVars, attack_vars), R6, R2, R3, CARRY_FLAG(),
                             OVERFLOW_FLAG());
    R7 = attack_vars;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnEffectThenPickTargetPanel_80FC9F8 ── */
/* The attack-state step of an AI attack: spawn an effect, wait, then pick the
 * target panel. */

ObjectFlip read_object_flip(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
AttackPanelResult_ai_getAttackTargetPanel find_attack_target_panel(BattleObject *attacker, AIAttackVars *attack_vars,
                                                                   u32 previous_candidate, u32 previous_table_addr);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    SPAWN_EFFECT_KIND = 3,            /* low byte of the spawned effect's parameters */
    SPAWN_EFFECT_FLIP_SHIFT = 8,      /* the attacker's facing goes in the next byte */
    SPAWN_EFFECT_HEIGHT = 0x10 << 16, /* 16.16 height of the effect */
    TARGET_WAIT_FRAMES = 0x14         /* wait between the effect and picking the target */
};

#define FLAG_OPERAND_SIGN_BIT                                                 0x80000000u
#define FLAG_OPERAND_MAX_POSITIVE                                             0x7FFFFFFFu
#define FLAG_OPERAND_ALL_ONES_aiAttack_spawnEffectThenPickTargetPanel_80FC9F8 0xFFFFFFFFu

static FlagPair flags_as_cmp_sub_80FC9F8(bool n, bool z, bool c, bool v) {
    FlagPair p;
    if (v) {
        p.a = c ? FLAG_OPERAND_SIGN_BIT : FLAG_OPERAND_MAX_POSITIVE;
        p.b = c ? FLAG_OPERAND_SIGN_BIT : 1u;
    } else {
        p.a = c ? 1u : 0u;
        p.b = c ? FLAG_OPERAND_ALL_ONES_aiAttack_spawnEffectThenPickTargetPanel_80FC9F8 : 0u;
    }
    if (z) {
        p.result = 0;
    } else {
        p.result = n ? FLAG_OPERAND_SIGN_BIT : 1u;
    }
    return p;
}

/* The attack-state step. First frame: start the attack effect and arm the
 * countdown. Later frames: count down, then pick the target panel, or end the
 * attack state if no target is found. */
AttackStepResult_sub_80FC9F8 attack_step_sub_80FC9F8(BattleObject *obj, u32 unused_ai_data, AIAttackVars *vars) {
    AttackStepResult_sub_80FC9F8 res;

    if (vars->StepInitialized == 0) {
        /* First frame: mark the attack as started and spawn its effect. */
        vars->StepInitialized = AI_STEP_INITIALIZED;

        u32 flip = read_object_flip(obj).flipped;
        u32 effect_params = (flip << SPAWN_EFFECT_FLIP_SHIFT) + SPAWN_EFFECT_KIND;

        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(panel_x, panel_y);

        spawn_effect_object_0(pos.x, pos.y, SPAWN_EFFECT_HEIGHT, effect_params);
        /* The sound call's second value is the effect's leftover Y coordinate. */
        SoundQueueFlags sound = play_sound_effect(SOUND_LOG_IN_77, pos.y);

        vars->StepTimer = TARGET_WAIT_FRAMES;
        res.timer_or_hit_element = TARGET_WAIT_FRAMES;

        u32 lhs = sound.lhs;
        u32 rhs = sound.rhs;
        u32 sum = lhs + rhs;
        bool carry = sum < lhs;
        bool overflow = ((~(lhs ^ rhs) & (lhs ^ sum)) >> 31) != 0;
        res.flags = flags_as_cmp_sub_80FC9F8(false, false, carry, overflow);
        return res;
    }

    /* Later frames: count the timer down. */
    u32 timer = vars->StepTimer;
    u32 next = timer - 1;
    vars->StepTimer = next;
    if ((s32)next > 0) {
        res.timer_or_hit_element = next;
        /* A positive countdown: only C is set. */
        res.flags = flags_as_cmp_sub_80FC9F8(false, false, true, false);
        return res;
    }

    /* Timer expired: look for a target panel. */
    AttackPanelResult_ai_getAttackTargetPanel target = find_attack_target_panel(obj, vars, 0, 0);
    if (target.attack_x != 0) {
        vars->TargetPanelX = target.attack_x;
        vars->TargetPanelY = target.target_y;
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        res.timer_or_hit_element = AI_ATTACK_STEP_START;

        u32 lhs = target.cmp_a;
        u32 rhs = target.cmp_b;
        bool carry = lhs >= rhs;
        bool overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;
        res.flags = flags_as_cmp_sub_80FC9F8(false, false, carry, overflow);
        return res;
    }

    /* No target: leave the attack state. */
    ExitAttackResult exit_result = exit_attack_state_object_exitAttackState(obj);
    res.timer_or_hit_element = 0;
    res.flags = flags_as_cmp_sub_80FC9F8(false, true, exit_result.carry, false);
    return res;
}

Next aiAttack_spawnEffectThenPickTargetPanel_80FC9F8(void) {
    u32 entry_r4 = R4, object = R5; /* both are unchanged on return */
    AttackStepResult_sub_80FC9F8 step = attack_step_sub_80FC9F8(G(BattleObject, object), R6, G(AIAttackVars, R7));
    R4 = entry_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_chargeAndArmStrike_80FCA4E ── */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);

/* Delay (in frames) is loaded into StepTimer from AttackBoost2 on the first call.
 * While it counts down, the target panel blinks (4 frames on, 4 frames off).
 * When it expires, the attacker reserves its panel and arms its collision. */

enum {
    CHARGE_BLINK_BIT = 4, /* bit of ChargeCycles: highlight while clear */
    TARGET_HIGHLIGHT_SHAPE_aiAttack_chargeAndArmStrike_80FCA4E = 0x12,
    STRIKE_HIT_MODIFIER_BASE_aiAttack_chargeAndArmStrike_80FCA4E = 1,
    STRIKE_SELF_COLLISION_TYPE_aiAttack_chargeAndArmStrike_80FCA4E = 0x53,
    STRIKE_TARGET_COLLISION_TYPE_aiAttack_chargeAndArmStrike_80FCA4E = 2,
    STRIKE_ATTACK_STEP = 8
};

/* The three leftover words are only written on the paths that produce them; the callees may
 * also leave their own values there. Carry and overflow are passed in because the first call
 * leaves them unchanged. */
ChargeArmResult charge_and_arm_strike(BattleObject *obj, AIAttackVars *vars, u32 *detail, u32 *record, u32 *modifier,
                                      bool carry, bool overflow) {
    ChargeArmResult res;

    /* First call: start the charge (StepInitialized doubles as the phase marker). */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = vars->AttackBoost2;
        vars->ChargeCycles = 0;
        res.value = 0;
        res.carry = carry;
        res.overflow = overflow;
        return res;
    }

    /* Blink the target panel. */
    u32 cycles = vars->ChargeCycles + 1;
    vars->ChargeCycles = cycles;
    if ((cycles & CHARGE_BLINK_BIT) == 0) {
        u32 targetX = vars->TargetPanelX;
        u32 targetY = vars->TargetPanelY;
        u32 alliance = obj->AllianceAndDirectionFlip;
        *detail = targetY;
        HighlightRegionLeftovers leftovers = highlight_panel_region(
            targetX, targetY, TARGET_HIGHLIGHT_SHAPE_aiAttack_chargeAndArmStrike_80FCA4E, alliance);
        *record = leftovers.row_or_lookup_address;
        *modifier = leftovers.row_index_or_flip_mode;
    }

    /* Count down the charge. */
    u32 oldTimer = vars->StepTimer;
    u32 timer = oldTimer - 1;
    vars->StepTimer = timer;
    if ((s32)timer > 0) {
        res.value = timer;
        res.carry = oldTimer >= 1;
        res.overflow = false;
        return res;
    }

    /* Charge done: hold the current panel and set up the hit. */
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    obj->FuturePanelX = panelX;
    obj->FuturePanelY = panelY;
    reserve_panel(panelX, panelY, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
    *modifier = STRIKE_HIT_MODIFIER_BASE_aiAttack_chargeAndArmStrike_80FCA4E;
    update_collision_data(obj, STRIKE_HIT_MODIFIER_BASE_aiAttack_chargeAndArmStrike_80FCA4E,
                          STRIKE_SELF_COLLISION_TYPE_aiAttack_chargeAndArmStrike_80FCA4E,
                          STRIKE_TARGET_COLLISION_TYPE_aiAttack_chargeAndArmStrike_80FCA4E);

    /* Damage word: low half is self damage, high half the stamina/counter disabler. */
    u32 damage = vars->DamageAndExtraDamage;
    CollisionData *collision = obj->CollisionDataPtr;
    collision->SelfDamage = damage & 0xFFFF;
    collision->StaminaDamageCounterDisabler = damage >> 16;

    vars->SubStepIndex = 0;
    vars->StepAndInitFlag = STRIKE_ATTACK_STEP;

    *detail = damage >> 16;
    *record = (uintptr_t)collision;
    res.value = STRIKE_ATTACK_STEP;
    res.carry = (damage >> 15) & 1;
    res.overflow = false;
    return res;
}

/* aiAttack_chargeAndArmStrike_80FCA4E(r5 = battle object, r7 = attack vars) */
Next aiAttack_chargeAndArmStrike_80FCA4E(void) {
    ChargeArmResult res =
        charge_and_arm_strike(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R2, &R3, CARRY_FLAG(), OVERFLOW_FLAG());
    SET_FLAGS_NZ(R0 = res.value);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_advanceToTargetStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_word_if_non_null(u32 *word, u32 current_value);

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_ai_advanceToTargetStep(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_ai_advanceToTargetStep(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_advanceToTargetStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
typedef struct {
    u32 direction;
    u32 delta_y;
} call_object_updateCollisionPanels_result_ai_advanceToTargetStep;
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline call_object_updateCollisionPanels_result_ai_advanceToTargetStep
call_object_updateCollisionPanels_ai_advanceToTargetStep(BattleObject *object) {
    CollisionPanelsResult result = update_collision_panels_object_updateCollisionPanels(object);
    return (call_object_updateCollisionPanels_result_ai_advanceToTargetStep){result.direction, result.delta_y};
}

enum {
    STEP_TIMER_FRAMES = 6,               /* length of the whole step */
    HOP_TIMER_TICK = 3,                  /* timer value on which the attacker hops */
    STEP_AFTER_TIMER = 0xC,              /* attack step entered when the timer runs out */
    TARGET_PANEL_BLOCKED_FLAG = 0x800000 /* panel parameter bit: cannot hop there */
};

/* One frame of an AI attacker stepping next to its target panel.
 * First frame: play animation 4 and arm a 6-frame step timer. When the timer reaches 3, hop to
 * the panel beside the target (unless it is blocked); when it runs out, move on.
 * Returns the step's result value. *aux_value is the second value handed back to the caller:
 * it stays unchanged on the paths that do not produce one. */
u32 advance_to_target_step(BattleObject *object, AIAttackVars *vars, u32 *aux_value) {
    if (vars->StepInitialized == 0) {
        /* first frame (StepInitialized doubles as the "started" marker) */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_DESPAWN;
        u32 *word_to_clear = vars->ScratchWords;
        u32 cleared_value = clear_word_if_non_null(word_to_clear, 0);
        if (word_to_clear != NULL) {
            /* a second value is produced only when there was a word to clear */
            *aux_value = cleared_value;
        }
        vars->StepTimer = AI_ATTACK_STEP_TIMER_WINDUP_STEP;
        return STEP_TIMER_FRAMES;
    }

    u32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;

    if (timer != HOP_TIMER_TICK) {
        u32 result = timer;
        if ((s32)timer <= 0) {
            /* step finished: advance the attack */
            result = STEP_AFTER_TIMER;
            vars->StepAndInitFlag = result;
        }
        return result;
    }

    /* hop: face the direction for this sub-step, mirrored by alliance */
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u32 sub_step = vars->SubStepIndex;
    u32 flip = dword_80FCB5C[sub_step] ^ object->Alliance;
    vars->AttackStepIndex = flip;
    call_sprite_setFlip_ai_advanceToTargetStep(flip, (uintptr_t)object);

    /* (dx, dy) from the target panel: four sub-steps per alliance */
    const Rec_byte_80FCB48 *offset = &byte_80FCB48[(object->Alliance << 2) + vars->SubStepIndex];
    s32 dx = offset->unk_00;
    s32 dy = offset->unk_01;
    u32 panel_x = vars->TargetPanelX + dx;
    u32 panel_y = vars->TargetPanelY + dy;

    if (call_object_getPanelParameters_ai_advanceToTargetStep(panel_x, panel_y) & TARGET_PANEL_BLOCKED_FLAG) {
        /* destination panel unusable: switch to the fallback phase */
        vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
        *aux_value = panel_y;
        return AI_ATTACK_STEP_COUNTDOWN;
    }

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    call_object_setCoordinatesFromPanels_ai_advanceToTargetStep(object);
    call_object_updateCollisionPanels_result_ai_advanceToTargetStep collision =
        call_object_updateCollisionPanels_ai_advanceToTargetStep(object);
    *aux_value = collision.delta_y;
    return collision.direction;
}

/* ai_advanceToTargetStep(r5 = battle object, r7 = AI attack vars) */
Next ai_advanceToTargetStep(void) {
    u32 aux_value = R1;
    R0 = advance_to_target_step(G(BattleObject, R5), G(AIAttackVars, R7), &aux_value);
    R1 = aux_value;
    RETURN_TO_CALLER();
}

/* ── aiAttack_movingAttackSubStep_80FCB64 ── */
StepDirection start_attack_step_sub_80FCF36(BattleObject *obj, AIAttackVars *attack);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 set_field_08_to_8(BattleObject *object);
illusion_spawn_result spawn_illusion_for_attack_step(BattleObject *attacker, AIAttackVars *aiVars);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack_b11(u32 *result_slot, u32 result_slot_address,
                                                                        u32 x, u32 y, u32 z, BattleObject *attacker);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnResult_sub_80D4C0A spawn_attack_child(AIAttackVars *attack_vars, u32 element_mask, u32 pos_y, u32 pos_z,
                                           u32 spawn_params, BattleObject *parent);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);

enum {
    DASH_ATTACK_SOUND = 0xB0,
    HITS_ALL_ELEMENTS = 0xFF,
    HIT_OBJECT_SPAWN_PARAMS = 1,
    DASH_COUNTER_TIME_FRAMES = 6,
    DASH_COLLISION_REGION_aiAttack_movingAttackSubStep_80FCB64 = 1,
    NEXT_STEP_DASH_AGAIN = 8,
    NEXT_STEP_DASHES_DONE = 0x10
};

/* aiAttack_movingAttackSubStep_80FCB64: one frame of a moving (dash) AI attack step. */

AttackStepResult_sub_80FCB64 ai_attack_step_sub_80FCB64(BattleObject *obj, AIAttackVars *vars) {
    /* First frame of the step: start the animation and spawn the effects. */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_ATTACK_START;

        illusion_spawn_result illusion = spawn_illusion_for_attack_step(obj, vars);

        u32 result_slot_address = vars->ScratchVarWord;
        SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 temp_attack =
            spawn_temp_attack_b11(vars->ScratchWords, result_slot_address, illusion.header_flags_or_slot_map,
                                  illusion.pause_flag_or_slot_mask, illusion.z_or_pool_end, obj);

        play_sound_effect(DASH_ATTACK_SOUND, temp_attack.header_flags_or_slot_mask);

        /* Set the dash velocity and step timer. */
        StepDirection direction = start_attack_step_sub_80FCF36(obj, vars);

        /* The hit object takes the bytes from CurAction on as its attack vars. */
        SpawnResult_sub_80D4C0A hit = spawn_attack_child((AIAttackVars *)&obj->CurAction, HITS_ALL_ELEMENTS,
                                                         direction.dx, direction.dy, HIT_OBJECT_SPAWN_PARAMS, obj);
        obj = hit.parent;
        vars->AiAttackParamWord = hit.object;

        if (vars->SubStepIndex == 0) {
            set_counter_time(DASH_COUNTER_TIME_FRAMES, obj, 0);
        }
    }

    /* Remember the panel column from before the move. */
    u32 panel_before = obj->PanelX;

    /* Every frame: move the object and refresh its panel and collision state. */
    obj->YCoord = obj->YCoord + obj->YVelocity;
    obj->XCoord = obj->XCoord + obj->XVelocity;

    u32 row_magnitude = 0;
    update_object_panels_with_row_magnitude(obj, &row_magnitude);

    u32 step_info = update_collision_panels_object_updateCollisionPanels(obj).delta_y;

    if (obj->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        step_info = 0;
    }

    /* The object moved to another panel: re-register its collision and spawn an illusion. */
    if (obj->PanelX != panel_before) {
        set_collision_region_object_setCollisionRegion(obj, DASH_COLLISION_REGION_aiAttack_movingAttackSubStep_80FCB64);
        step_info = spawn_illusion_for_attack_step(obj, vars).header_flags_or_slot_map;
    }

    /* Count down the step timer. While it is still running, stop here. */
    u32 timer_before = vars->StepTimer;
    s32 timer_after = timer_before - 1;
    vars->StepTimer = timer_after;
    if (timer_after > 0) {
        /* timer left, step info, then the two sides of the last compare */
        return (AttackStepResult_sub_80FCB64){timer_after, step_info, timer_before, 1};
    }

    /* Timer expired: release the hit object and count this dash. */
    BattleObject *hit_object = vars->AiAttackParamObject;
    if (hit_object != NULL) {
        set_field_08_to_8(hit_object);
    }

    u32 sub_step = vars->SubStepIndex + 1;
    vars->SubStepIndex = sub_step;

    u32 cycles = vars->TimerOrCycles;
    u32 next_step;
    if (sub_step >= cycles) {
        next_step = NEXT_STEP_DASHES_DONE;
    } else {
        next_step = NEXT_STEP_DASH_AGAIN;
    }
    vars->StepAndInitFlag = next_step;

    /* next step, dash count, then the two sides of the last compare */
    return (AttackStepResult_sub_80FCB64){next_step, cycles, sub_step, cycles};
}

/* aiAttack_movingAttackSubStep_80FCB64: thin adapter. The object and attack vars registers are preserved. */
Next aiAttack_movingAttackSubStep_80FCB64(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    u32 entry_r7 = R7;
    ai_attack_step_sub_80FCB64(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = entry_r4;
    R5 = entry_r5;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitAttackDurationStep_80FCC02 ── */
/* Marker written to StepInitialized once the step timer has started. */
#define ATTACK_STEP_TIMER_STARTED 4

/* AttackStep value written when the attack step's timer runs out. */
#define ATTACK_STEP_DONE 0x14

/* Result of one tick, plus what the adapter needs to rebuild the flags. */

/* Compare operands that reproduce a given carry/overflow pair, indexed by [carry][overflow]. */
#define CARRY_OVERFLOW_LHS(carry, overflow) ((overflow) ? ((carry) ? 0x80000000u : 0x7FFFFFFFu) : 0u)
#define CARRY_OVERFLOW_RHS(carry, overflow) ((overflow) ? ((carry) ? 1u : 0xFFFFFFFFu) : ((carry) ? 0u : 1u))

/* On the first call, start the step timer from the attack duration.
 * On later calls, count it down and set AttackStep once it runs out.
 * carryIn/overflowIn are kept as they are by the setup path. */
StepTimerResult tick_attack_step_timer_sub_80FCC02(AIAttackVars *attack, bool carryIn, bool overflowIn) {
    StepTimerResult result;

    /* StepInitialized doubles as the "timer started" marker here */
    if (attack->StepInitialized == 0) {
        u16 duration;

        attack->StepInitialized = AI_STEP_INITIALIZED;
        duration = attack->AttackDuration;
        result.timerValue = duration;
        attack->StepTimer = duration;

        result.cmpLhs = CARRY_OVERFLOW_LHS(carryIn, overflowIn);
        result.cmpRhs = CARRY_OVERFLOW_RHS(carryIn, overflowIn);
        result.nzValue = ATTACK_STEP_TIMER_STARTED;
    } else {
        u16 timer = attack->StepTimer;
        /* 0 - 1 wraps to 0xFFFFFFFF here, as in the original 32-bit subtraction */
        u32 remaining = timer - 1;

        attack->StepTimer = remaining;
        result.timerValue = remaining;

        result.cmpLhs = timer;
        result.cmpRhs = 1;

        if ((s32)remaining <= 0) {
            result.timerValue = ATTACK_STEP_DONE;
            attack->AttackStep = result.timerValue;
            /* The original stores AttackStep as 16 bits, so the high byte
             * also writes 0 into StepInitialized. */
            attack->StepInitialized = 0;
        }
        result.nzValue = result.timerValue;
    }

    return result;
}

Next aiAttack_waitAttackDurationStep_80FCC02(void) {
    StepTimerResult result = tick_attack_step_timer_sub_80FCC02(G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── ai_attackElementChargeStep ── */
u32 clear_word_if_non_null(u32 *word, u32 current_value);

enum {
    CHARGE_ANIM_ai_attackElementChargeStep = 4,
    CHARGE_STEP_FRAMES_ai_attackElementChargeStep = 3,
    CHARGE_DONE_HIT_ELEM = 0x18 /* written to AttackStep when the timer runs out */
};

/* One frame of the element charge. The first call starts the animation and timer;
 * later calls count the timer down and set AttackStep once it expires.
 * Carry and overflow stay as passed in on the first call; later they are those of
 * the countdown subtraction. */
ChargeStepResult_ai_attackElementChargeStep attack_step_charge_step(BattleObject *object, AIAttackVars *attack_vars,
                                                                    u32 scratch_value, bool carry, bool overflow) {
    ChargeStepResult_ai_attackElementChargeStep result = {0, scratch_value, carry, overflow};

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CHARGE_ANIM_ai_attackElementChargeStep;

        result.scratch_value = clear_word_if_non_null(attack_vars->ScratchWords, scratch_value);
        attack_vars->StepTimer = CHARGE_STEP_FRAMES_ai_attackElementChargeStep;
        result.value = CHARGE_STEP_FRAMES_ai_attackElementChargeStep;
        return result;
    }

    u32 timer = attack_vars->StepTimer;
    u32 remaining = timer - 1;
    attack_vars->StepTimer = remaining;
    result.carry = timer >= 1;
    result.overflow = false; /* a 16-bit timer minus one cannot overflow */

    if ((s32)remaining > 0) {
        result.value = remaining;
        return result;
    }

    attack_vars->StepAndInitFlag = CHARGE_DONE_HIT_ELEM;
    result.value = CHARGE_DONE_HIT_ELEM;
    return result;
}

Next ai_attackElementChargeStep(void) {
    ChargeStepResult_ai_attackElementChargeStep result =
        attack_step_charge_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_commitFuturePanelMoveTick_80FCC4C ── */
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* aiAttack_commitFuturePanelMoveTick_80FCC4C (bn6f asm31.s:157449).
 * First tick: commit the future panel move (flip, collision data, panel coordinates)
 * and start the step timer. Later ticks: count the timer down and leave the attack
 * state when it runs out. */

enum {
    MOVE_HIT_MODIFIER_BASE_aiAttack_commitFuturePanelMoveTick_80FCC4C = 3,
    MOVE_SELF_COLLISION_TYPE_ARG = 1,
    MOVE_TARGET_COLLISION_TYPE_ARG = 2,
    MOVE_CLEARED_LOW_OBJECT_FLAG = 0x40,
    MOVE_CLEARED_HIGH_OBJECT_FLAG = 1 << 22
};

PanelTickResult commit_future_panel_move_tick(BattleObject *obj, AIAttackVars *ai_vars) {
    /* The callers do not use the result. */
    PanelTickResult result = {0};

    if (ai_vars->StepInitialized == 0) {
        /* First tick: commit the future move and start the timer. */
        u32 flip;
        u32 future_x;
        u32 future_y;

        ai_vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;

        flip = read_object_flip(obj).flipped;
        set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);
        update_collision_data(obj, MOVE_HIT_MODIFIER_BASE_aiAttack_commitFuturePanelMoveTick_80FCC4C,
                              MOVE_SELF_COLLISION_TYPE_ARG, MOVE_TARGET_COLLISION_TYPE_ARG);

        {
            u16 damage_counter = obj->DamageAndStaminaDamageCounterDisabler;
            CollisionData *collision = obj->CollisionDataPtr;
            collision->SelfDamage = damage_counter;
            collision->StaminaDamageCounterDisabler = damage_counter & 0xFF;
        }

        future_x = obj->FuturePanelX;
        future_y = obj->FuturePanelY;
        obj->PanelX = future_x;
        obj->PanelY = future_y;
        remove_panel_reserve(future_x, future_y, (uintptr_t)obj);

        set_coordinates_from_panels(obj);
        update_collision_panels_object_updateCollisionPanels(obj);
        clear_object_flags(MOVE_CLEARED_LOW_OBJECT_FLAG, obj);
        clear_object_flags(MOVE_CLEARED_HIGH_OBJECT_FLAG, obj);
        object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
        ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER;
    } else {
        /* Later ticks: count the timer down. */
        u32 timer = ai_vars->StepTimer;
        ai_vars->StepTimer = timer - 1;

        /* Timer expired (or was already zero): leave the attack state. */
        if (timer <= 1) {
            exit_attack_state_object_exitAttackState(obj);
        }
    }
    return result;
}

Next aiAttack_commitFuturePanelMoveTick_80FCC4C(void) {
    commit_future_panel_move_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── judgemanChoosePanel_80FCCBC ── */
PositiveRngResult step_positive_rng(void);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PanelRegion get_panel_region_with_checked_index(u32 x, u32 y, u32 required_flags, u32 forbidden_flags, u32 shape,
                                                u32 alliance, u8 *out_list, u32 *checked_index);

enum {
    OFFSET_COUNT = 6,
    MAX_ATTEMPTS = 2,
    /* Room for the candidate panels, each packed as (y << 4 | x) */
    CANDIDATE_CAPACITY = 24,
    PACKED_X_MASK_judgemanChoosePanel_80FCCBC = 7,

    /* The fixed offsets are tried first when the low bits of the roll are below the threshold */
    METHOD_ROLL_MASK = 0xF,
    OFFSETS_FIRST_THRESHOLD = 0xC,

    /* Panel offset list used by the region search; the original also reuses it as the offset index afterwards */
    REGION_SHAPE_judgemanChoosePanel_80FCCBC = 0x10
};

/* x = chosen panel X (0 if there is none), y = chosen panel Y.
 * With no panel, y is the value the last search left behind. */
typedef struct {
    u32 x;
    u32 y;
} JudgemanPanel;

/* Try the panels at fixed offsets from Judgeman (two rows above and below), starting
 * at table entry `first`. At least one entry is always checked. Each panel that passes
 * is stored in `list` as (y << 4 | x). Returns how many were stored and gives the Y
 * of the last panel looked at. */
static u32 collect_offset_panels(BattleObject *object, u32 required, u32 forbidden, u8 *list, u32 *last_y,
                                 u32 *checked_index) {
    u32 count = 0;
    u32 i = 0;

    do {
        const Rec_byte_80FCD64 *offset = &byte_80FCD64[i];
        u32 x = offset->unk_00 + object->PanelX;
        u32 y = offset->unk_01 + object->PanelY;

        *last_y = y;
        if (test_panel_with_checked_index(x, y, required, forbidden, checked_index).check.result != 0) {
            list[count] = x | (y << 4);
            count++;
        }
        i++;
    } while (i < OFFSET_COUNT);

    return count;
}

/* Pick a random panel for Judgeman that matches the required/forbidden panel flags.
 * Usually (12 in 16) the fixed offsets are tried first, otherwise the general panel
 * region search; if the first method finds nothing, the other one is tried.
 * FIXED BUG (docs/ORIGINAL_BUGS.md, 7): an offset search after a region search tries all offsets. The original does not set
 * the index back and reads one entry behind the table.
 * division_magnitude gets the magnitude of the draw, or the panel index the last search checked when no panel is picked. */
static JudgemanPanel choose_judgeman_panel(u32 required, u32 forbidden, BattleObject *object, u32 *division_magnitude) {
    u8 candidates[CANDIDATE_CAPACITY];
    bool use_offsets = (step_positive_rng().value & METHOD_ROLL_MASK) < OFFSETS_FIRST_THRESHOLD;
    u32 count = 0;
    JudgemanPanel panel = {0, 0};

    for (u32 attempt = 0; attempt < MAX_ATTEMPTS; attempt++) {
        if (use_offsets) {
            count = collect_offset_panels(object, required, forbidden, candidates, &panel.y, division_magnitude);
        } else {
            PanelRegion region = get_panel_region_with_checked_index(
                object->PanelX, object->PanelY, required, forbidden, REGION_SHAPE_judgemanChoosePanel_80FCCBC,
                object->Alliance, candidates, division_magnitude);
            count = region.count;
            panel.y = region.r1_left;
        }
        if (count != 0) {
            break;
        }
        use_offsets = !use_offsets;
    }

    if (count != 0) {
        BiosDivision pick = bios_divide(step_positive_rng().value, count);
        u32 entry = candidates[pick.remainder];

        panel.x = entry & PACKED_X_MASK_judgemanChoosePanel_80FCCBC;
        panel.y = entry >> 4;
        *division_magnitude = pick.magnitude;
    }

    return panel;
}

/* judgemanChoosePanel_80FCCBC(r2 = required flags, r3 = forbidden flags, r5 = object)
 * -> r0 = panel X, r1 = panel Y, r3 = division magnitude, or as the last search left it */
Next judgemanChoosePanel_80FCCBC(void) {
    JudgemanPanel panel = choose_judgeman_panel(R2, R3, G(BattleObject, R5), &R3);
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickPanelWithinRangeOfTarget_80FCD70 ── */
PanelSearchResult_object_getClosestPanelMatchingRowFiltered
find_closest_panel_object_getClosestPanelMatchingRowFiltered(u32 object, u32 filterArg1, u32 filterArg2, u32 filterArg3,
                                                             u32 callerValueA, BattleObject *callerValueB);

#define MAX_COLUMN_DISTANCE 3

typedef struct {
    u32 panel_x;    /* X of the accepted panel, or 0 if none is close enough */
    u32 search_row; /* row argument as the panel search leaves it */
} NearbyPanelResult;

/* Find the closest panel in the target's row that passes the panel filters,
 * searching on the side of the acting object.
 * Gives the panel's X if it is within 3 columns of the target, else 0. */
static NearbyPanelResult find_nearby_panel_in_row(BattleObject *target, BattleObject *actor, u32 filter_a,
                                                  u32 filter_b) {
    PanelSearchResult_object_getClosestPanelMatchingRowFiltered search =
        find_closest_panel_object_getClosestPanelMatchingRowFiltered(actor->Alliance, target->PanelY, filter_a,
                                                                     filter_b, (uintptr_t)target, actor);
    NearbyPanelResult result = {search.position, search.filterArg1};

    if (result.panel_x == 0) {
        return result;
    }

    s32 distance = target->PanelX - result.panel_x;
    if (distance < 0) {
        distance = -distance;
    }

    if (distance > MAX_COLUMN_DISTANCE) {
        result.panel_x = 0;
    }
    return result;
}

/* aiAttack_pickPanelWithinRangeOfTarget_80FCD70(target object, panel filters a and b, acting object) -> panel X or 0, search row */
Next aiAttack_pickPanelWithinRangeOfTarget_80FCD70(void) {
    u32 filter_b = R3;
    NearbyPanelResult found = find_nearby_panel_in_row(G(BattleObject, R0), G(BattleObject, R5), R2, filter_b);
    R0 = found.panel_x;
    R1 = found.search_row;
    R3 = filter_b;
    RETURN_TO_CALLER();
}

/* ── object_pickRandomFilteredPanelInRow ── */
u32 get_panels_in_row_filtered_with_checked_index(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out,
                                                  u32 *second_result, u32 *checked_index);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
/* Pick a random panel of the object's row that passes the flags. Column 0: none does. */
static PickedPanelWithValue pick_panel_in_row_of(BattleObject *object, u32 required, u32 forbidden) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    PickedPanelWithValue pick = {0, 0, 0};
    u32 count = get_panels_in_row_filtered_with_checked_index(object->PanelY, required, forbidden, panels, &pick.row,
                                                              &pick.last_value);
    if (count != 0) {
        pick = pick_listed_panel(panels, count);
    }
    return pick;
}

/* object_pickRandomFilteredPanelInRow(r0 = battle object, r2, r3 = panel flags) -> r0 = column, r1 = row, r3 */
Next object_pickRandomFilteredPanelInRow(void) {
    PickedPanelWithValue pick = pick_panel_in_row_of(G(BattleObject, R0), R2, R3);
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── object_checkPanelBehindObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_checkPanelBehindObject(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

typedef struct {
    u32 x; /* panel column behind the object, or 0 if the panel fails the check */
    u32 y; /* panel row of the object */
} PanelBehindObject;

/* Check the panel directly behind a battle object against the given panel
 * parameter masks. `position` supplies the panel coordinates to start from;
 * `object` is the battle object whose facing decides which side is "behind".
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
static PanelBehindObject check_panel_behind_object(BattleObject *position, u32 required_flags, u32 forbidden_flags,
                                                   BattleObject *object, u32 *checked_index) {
    PanelBehindObject panel;

    /* one column against the facing direction */
    u32 front_direction = call_object_getFrontDirection_object_checkPanelBehindObject(object);
    panel.x = position->PanelX - front_direction;
    panel.y = position->PanelY;

    if (test_panel_with_checked_index(panel.x, panel.y, required_flags, forbidden_flags, checked_index).check.result ==
        0) {
        panel.x = 0;
    }

    return panel;
}

/* object_checkPanelBehindObject(r0 = object holding the panel position, r2, r3 = panel
 * parameter masks, r5 = battle object) -> r0 = panel X or 0, r1 = panel Y */
Next object_checkPanelBehindObject(void) {
    PanelBehindObject panel = check_panel_behind_object(G(BattleObject, R0), R2, R3, G(BattleObject, R5), &R3);
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── battle_findFrontPanelLineForObject ── */
PanelSearchResult_object_getClosestPanelMatchingRowFiltered
find_closest_panel_object_getClosestPanelMatchingRowFiltered(u32 object, u32 filterArg1, u32 filterArg2, u32 filterArg3,
                                                             u32 callerValueA, BattleObject *callerValueB);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);

enum {
    SEARCHED_PANEL_ROW = 2, /* grid row the panel search runs along */
    FRONT_COLUMN_STEP = 2   /* columns from the matched panel to the panel checked in front of it */
};

typedef struct {
    u32 column; /* matched panel column, or 0 when there is none */
    u32 row;    /* grid row handed back by the panel search */
} FrontPanelLine;

/* Searches the object's row of panels with the mask pair of its side. The panel found must also
 * pass the caller's mask pair, and the panel in front of it must be inside the grid;
 * otherwise the column is 0.
 * When the search itself finds nothing, its "must be clear" mask is handed back in leftoverMask;
 * on the other paths this function does not write it, so what the later checks left stays. */
static FrontPanelLine find_front_panel_line(BattleObject *object, u32 wantedSet, u32 wantedClear, u32 *leftoverMask) {
    u32 side = object->Alliance;
    const Rec_byte_80FCE30 *sideMasks = &byte_80FCE30[side];

    PanelSearchResult_object_getClosestPanelMatchingRowFiltered closest =
        find_closest_panel_object_getClosestPanelMatchingRowFiltered(side, SEARCHED_PANEL_ROW, sideMasks->unk_00,
                                                                     sideMasks->unk_04, wantedSet, object);
    FrontPanelLine line = {0, closest.filterArg1};

    u32 column = closest.position;
    if (column == 0) {
        *leftoverMask = closest.filterArg3;
        return line;
    }

    if (test_panel_with_checked_index(column, line.row, wantedSet, wantedClear, leftoverMask).check.result == 0) {
        return line;
    }

    u32 frontColumn = column + FRONT_COLUMN_STEP * front_direction_of(object).facing_multiplier;
    if (panel_on_grid(frontColumn, line.row).valid == 0) {
        return line;
    }

    line.column = column;
    return line;
}

/* battle_findFrontPanelLineForObject(r2 = wanted set mask, r3 = wanted clear mask, r5 = object) -> r0, r1, r3 */
Next battle_findFrontPanelLineForObject(void) {
    u32 object = R5;
    FrontPanelLine line = find_front_panel_line(G(BattleObject, object), R2, R3, &R3);
    R0 = line.column;
    R1 = line.row;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_spawnAttackCollision ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r5;
    bool c, v;
} call_object_spawnCollisionRegion_result_ai_spawnAttackCollision;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_ai_spawnAttackCollision
call_object_spawnCollisionRegion_ai_spawnAttackCollision(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5,
                                                         u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_ai_spawnAttackCollision){
        region.panel_y, region.element, (u32)(uintptr_t)region.template_object, region.flag_b != 0, false};
}

/* Collision flags every AI attack region has; the caller's flags are OR'ed on top. */
#define AI_ATTACK_COLLISION_BASE_FLAGS 0x0705FF00
#define AI_ATTACK_COLLISION_MODE       3

/* Spawn the collision region for an AI-controlled attack by `object` on the given panel,
 * dealing the damage stored in its attack variables. */
void spawn_attack_collision_ai_spawnAttackCollision(u32 panel_x, u32 panel_y, u32 extra_flags, BattleObject *object,
                                                    AIAttackVars *attack_vars) {
    u32 flags = AI_ATTACK_COLLISION_BASE_FLAGS | extra_flags;
    /* the byte at the InitFlag offset is handed to the region as its third argument */
    u32 region_param = attack_vars->HitElementFlags;
    u32 damage = attack_vars->DamageAndExtraDamage;

    call_object_spawnCollisionRegion_ai_spawnAttackCollision(panel_x, panel_y, region_param, 0, flags, object, damage,
                                                             AI_ATTACK_COLLISION_MODE);
}

/* ai_spawnAttackCollision(r0 = panel X, r1 = panel Y, r2 = extra collision flags,
 *                         r5 = object, r7 = AI attack vars)
 * r5 is left as object_spawnCollisionRegion leaves it; r4, r6 and r7 are preserved. */
Next ai_spawnAttackCollision(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* the call uses these for arguments */
    spawn_attack_collision_ai_spawnAttackCollision(R0, R1, R2, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_getChargeThroughPanelX ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_getChargeThroughPanelX(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_ai_getChargeThroughPanelX(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

/* Target panel position for a charge-through attack: the column one step behind the object's facing
 * direction, plus the target's X offset, and the target's Y offset. X is returned only if the panel is
 * valid, otherwise 0. */

PanelPos_ai_getChargeThroughPanelX charge_through_panel_x(BattleObject *object, AIAttackVars *attackVars) {
    PanelPos_ai_getChargeThroughPanelX pos;

    u32 facing = call_object_getFrontDirection_ai_getChargeThroughPanelX(object);
    BattleObject *target = attackVars->TargetObjectPtr;

    /* Negate the facing direction (u32 wraparound matches the original neg). */
    pos.x = (0u - facing) + target->PanelX;
    pos.y = target->PanelY;

    if (call_object_isValidPanel_ai_getChargeThroughPanelX(pos.x, pos.y) == 0) {
        pos.x = 0;
    }

    return pos;
}

Next ai_getChargeThroughPanelX(void) {
    PanelPos_ai_getChargeThroughPanelX pos = charge_through_panel_x(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = pos.x;
    R1 = pos.y;
    RETURN_TO_CALLER();
}

/* ── ai_setVelocityAndTimerToTargetPanel_80FCE7E ── */
/* Fixed-point (16.16) constants: travel speed per step and travel-time scale factors. */
#define MOVE_SPEED_UNIT 0x90000u  /* 9.0 */
#define X_TIME_FACTOR   0x280000u /* 40.0 */
#define Y_TIME_FACTOR   0x180000u /* 24.0 */

typedef struct {
    u32 aim;            /* same column: the Y velocity; otherwise the vertical direction */
    u32 time_magnitude; /* magnitude of the last travel-time division */
} PanelAim;

/* Distance between two panel coordinates. */
static u32 panel_distance(s32 a, s32 b) {
    return a >= b ? a - b : b - a;
}

/* +1 if the object must move toward a higher coordinate, otherwise -1 (as u32). */
static u32 direction_toward(s32 from, s32 to) {
    return from < to ? 1 : -1;
}

/* Sets the object's velocities and the attack's step timer so it travels to the
 * target panel. Same column: vertical only.
 * Otherwise: horizontal first, then vertical. */
static PanelAim set_velocity_to_target_panel(BattleObject *obj, AIAttackVars *vars) {
    s32 cur_x = obj->PanelX;
    s32 tgt_x = vars->TargetPanelX;
    s32 cur_y = obj->PanelY;
    s32 tgt_y = vars->TargetPanelY;

    if (cur_x == tgt_x) {
        /* Same column: move only vertically. */
        u32 y_dir = direction_toward(cur_y, tgt_y);
        u32 y_speed = y_dir * MOVE_SPEED_UNIT;
        BiosDivision y_time = bios_divide(panel_distance(cur_y, tgt_y) * Y_TIME_FACTOR, MOVE_SPEED_UNIT);

        obj->XVelocity = 0;
        obj->YVelocity = y_speed;
        vars->StepTimer = y_time.quotient;
        return (PanelAim){y_speed, y_time.magnitude};
    }

    /* Different column: move horizontally first, then vertically. */
    u32 x_dir = direction_toward(cur_x, tgt_x);
    BiosDivision x_time = bios_divide(panel_distance(cur_x, tgt_x) * X_TIME_FACTOR, MOVE_SPEED_UNIT);
    obj->XVelocity = x_dir * MOVE_SPEED_UNIT;
    vars->StepTimer = x_time.quotient;

    /* The vertical travel time is divided by the 16-bit step timer just stored. */
    u32 y_dir = direction_toward(cur_y, tgt_y);
    BiosDivision y_step = bios_divide(panel_distance(cur_y, tgt_y) * Y_TIME_FACTOR, vars->StepTimer);
    obj->YVelocity = y_step.quotient * y_dir;
    return (PanelAim){y_dir, y_step.magnitude};
}

/* Aims the object at the target panel. Same column: returns the Y velocity.
 * Otherwise: returns the vertical direction. */
u32 aim_at_target_panel(BattleObject *obj, AIAttackVars *vars) {
    return set_velocity_to_target_panel(obj, vars).aim;
}

/* ai_setVelocityAndTimerToTargetPanel_80FCE7E(r5 = battle object, r7 = AI attack vars) -> r2, r3 */
Next ai_setVelocityAndTimerToTargetPanel_80FCE7E(void) {
    PanelAim result = set_velocity_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R2 = result.aim;
    R3 = result.time_magnitude;
    RETURN_TO_CALLER();
}

/* ── ai_getAttackTargetPanel ── */
/* ai_getAttackTargetPanel: 080FCF04-080FCF36 THUMB
 * Check whether the target occupies a panel the attacker's alliance can hit.
 */
enum { ATTACK_TARGET_ROW_ai_getAttackTargetPanel = 2, ATTACK_PANELS_PER_ALLIANCE = 3 };

AttackPanelResult_ai_getAttackTargetPanel find_attack_target_panel(BattleObject *attacker, AIAttackVars *attack_vars,
                                                                   u32 previous_candidate, u32 previous_table_addr) {
    AttackPanelResult_ai_getAttackTargetPanel out;
    BattleObject *target = attack_vars->TargetObjectPtr;
    u32 target_x = target->PanelX;
    u32 target_y = target->PanelY;

    out.target_y = target_y;

    /* Only targets in the middle row can be hit. */
    if (target_y != ATTACK_TARGET_ROW_ai_getAttackTargetPanel) {
        out.attack_x = 0;
        out.candidate_x = previous_candidate;
        out.panel_table_addr = previous_table_addr;
        out.cmp_a = target_y;
        out.cmp_b = ATTACK_TARGET_ROW_ai_getAttackTargetPanel;
        return out;
    }

    const u8 *panels = &byte_80FCF30[attacker->Alliance * ATTACK_PANELS_PER_ALLIANCE];
    out.panel_table_addr = A_byte_80FCF30;

    for (u32 index = 0; index < ATTACK_PANELS_PER_ALLIANCE; index++) {
        u32 candidate_x = panels[index];
        out.candidate_x = candidate_x;
        if (target_x == candidate_x) {
            out.attack_x = target_x;
            out.cmp_a = target_x;
            out.cmp_b = candidate_x;
            return out;
        }
    }

    /* The final loop comparison determines the flags when no panel matches. */
    out.attack_x = 0;
    out.cmp_a = ATTACK_PANELS_PER_ALLIANCE;
    out.cmp_b = ATTACK_PANELS_PER_ALLIANCE;
    return out;
}

Next ai_getAttackTargetPanel(void) {
    AttackPanelResult_ai_getAttackTargetPanel res =
        find_attack_target_panel(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    R0 = res.attack_x;
    R1 = res.target_y;
    RETURN_TO_CALLER();
}

/* ── aiAttack_setSubStepVelocityAndTimer_80FCF36 ── */
/* Signed direction of one step of an attack pattern (each component is -1, 0 or 1). */

/* Sets the object's velocity from the current step's direction table entry and
 * loads the step's duration into the attack state. Returns the direction. */
StepDirection start_attack_step_sub_80FCF36(BattleObject *obj, AIAttackVars *attack) {
    enum {
        STEPS_PER_ALLIANCE = 4, /* length of one alliance's row in the direction table */
        STEP_SPEED_X = 0xC8000, /* horizontal speed of a step */
        STEP_SPEED_Y = 0x78000  /* vertical speed of a step */
    };
    u32 alliance = obj->Alliance;
    u32 step = attack->SubStepIndex;
    u32 entry = alliance * STEPS_PER_ALLIANCE + step;
    StepDirection dir;

    dir.dx = byte_80FCF6C[entry].unk_00;
    dir.dy = byte_80FCF6C[entry].unk_01;

    /* The speeds, scaled by the direction. */
    obj->XVelocity = STEP_SPEED_X * dir.dx;
    obj->YVelocity = STEP_SPEED_Y * dir.dy;

    /* Step duration: 4-byte table entry per step, stored as a halfword.
     * The step index is read again here, as the original does, in case the
     * velocity stores changed it. */
    step = attack->SubStepIndex;
    attack->StepTimer = byte_80FCF80[step];

    return dir;
}

/* aiAttack_setSubStepVelocityAndTimer_80FCF36(r5 = battle object, r7 = attack vars) -> r2 = dx, r3 = dy */
Next aiAttack_setSubStepVelocityAndTimer_80FCF36(void) {
    StepDirection dir = start_attack_step_sub_80FCF36(G(BattleObject, R5), G(AIAttackVars, R7));
    R2 = (u32)dir.dx;
    R3 = (u32)dir.dy;
    RETURN_TO_CALLER();
}

/* ── battle_spawnTempAttackB11 ── */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);

/* Parameter word that selects this kind of temporary attack. */
enum { TEMP_ATTACK_B11_PARAMS = 0xB11 };

/* Spawn the 0xB11 temporary attack object for the object `attacker` at the given position.
 * The spawned object's pointer is stored through `result_slot`; `result_slot_address` is the same
 * location as a number, which the spawn routine hands back if it fails. */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack_b11(u32 *result_slot, u32 result_slot_address,
                                                                        u32 x, u32 y, u32 z, BattleObject *attacker) {
    return spawn_temp_attack(x, y, z, TEMP_ATTACK_B11_PARAMS, attacker, result_slot, result_slot_address);
}

/* battle_spawnTempAttackB11(r0 = result slot, r1 = x, r2 = y, r3 = z, r5 = attacker)
 * r2 is left as the spawn routine returns it; r4 and r7 are preserved. */
Next battle_spawnTempAttackB11(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawned =
        spawn_temp_attack_b11(G(u32, R0), R0, R1, R2, R3, G(BattleObject, R5));
    R2 = spawned.header_flags_or_slot_mask;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── clearWordIfNonNull ── */
/* Zero the given word unless the pointer is null.
 * Returns 0 if the word was cleared, else `current_value` unchanged. */
u32 clear_word_if_non_null(u32 *word, u32 current_value) {
    if (word != NULL) {
        *word = 0;
        return 0;
    }
    return current_value;
}

Next clearWordIfNonNull(void) {
    clear_word_if_non_null(G(u32, R0), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnChargeAfterimage_80FCFA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_aiAttack_spawnChargeAfterimage_80FCFA8(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);
/* generated wrapper: spawnIllusionObject_80E33FA calls its typed function spawn_illusion_object directly (C values, no guest registers) */
static inline call_spawnIllusionObject_80E33FA_result_aiAttack_spawnChargeAfterimage_80FCFA8
call_spawnIllusionObject_80E33FA_aiAttack_spawnChargeAfterimage_80FCFA8(u32 r1, u32 r2, u32 r3, u32 r4,
                                                                        BattleObject *parent, u32 extra0, u32 extra1) {
    illusion_spawn_result result = spawn_illusion_object(r1, r2, r3, r4, parent, extra0, extra1);
    return (call_spawnIllusionObject_80E33FA_result_aiAttack_spawnChargeAfterimage_80FCFA8){
        result.header_flags_or_slot_map, result.pause_flag_or_slot_mask, result.z_or_pool_end,
        (u32)(uintptr_t)result.parent};
}

enum {
    /* the two fixed low bytes of the illusion's parameter word */
    AFTERIMAGE_PARAM_LOW = 0x08,
    AFTERIMAGE_PARAM_HIGH = 0x0B,
    /* the two extra variables stored in the illusion object */
    AFTERIMAGE_EXTRA_VAR0 = 0x8318,
    AFTERIMAGE_EXTRA_VAR1 = 0x101001E
};

/* Pack the flip state, the current animation and the fixed spawn parameters into
 * the single parameter word of the illusion, one byte each (high to low). */
static u32 pack_afterimage_key(u32 flip, u32 curAnim) {
    u32 key = flip;
    key = (key << 8) + curAnim;
    key = (key << 8) + AFTERIMAGE_PARAM_HIGH;
    key = (key << 8) + AFTERIMAGE_PARAM_LOW;
    return key;
}

/* Spawn a charge afterimage: an illusion copy of the attacking object at its
 * position, with its facing and current animation. */
call_spawnIllusionObject_80E33FA_result_aiAttack_spawnChargeAfterimage_80FCFA8 spawn_charge_afterimage(
    BattleObject *object) {
    u32 flip = call_object_getFlip_aiAttack_spawnChargeAfterimage_80FCFA8(object);
    u32 key = pack_afterimage_key(flip, object->CurAnim);

    u32 posX = object->XCoord;
    u32 posY = object->YCoord;
    u32 posZ = object->ZCoord;

    return call_spawnIllusionObject_80E33FA_aiAttack_spawnChargeAfterimage_80FCFA8(
        posX, posY, posZ, key, object, AFTERIMAGE_EXTRA_VAR0, AFTERIMAGE_EXTRA_VAR1);
}

Next aiAttack_spawnChargeAfterimage_80FCFA8(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedLr = LR;
    call_spawnIllusionObject_80E33FA_result_aiAttack_spawnChargeAfterimage_80FCFA8 spawn =
        spawn_charge_afterimage(G(BattleObject, R5));
    R1 = spawn.x, R2 = spawn.y, R3 = spawn.z;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, LR = savedLr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnIllusionForAttackStep_80FCFD2 ── */
illusion_spawn_result spawn_illusion_object(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 extra0,
                                            u32 extra1);

enum {
    ILLUSION_PARAMS_LOW = 0x0B08, /* fixed low half of the spawn parameter word */
    ATTACK_STEP_PARAM_SHIFT = 24, /* the attack step index goes in the top byte */
    ILLUSION_EXTRA_VAR0_aiAttack_spawnIllusionForAttackStep_80FCFD2 =
        0x8318, /* first extra var stored in the illusion */
    ILLUSION_EXTRA_VAR1_aiAttack_spawnIllusionForAttackStep_80FCFD2 =
        0x101000F /* second extra var stored in the illusion */
};

/* Packs the attack step index into the top byte of the illusion's spawn parameter word. */
static u32 illusion_spawn_packed_param(u32 attackStepIndex) {
    return (attackStepIndex << ATTACK_STEP_PARAM_SHIFT) | ILLUSION_PARAMS_LOW;
}

/* Spawns an illusion copy of the attacking object at its coordinates for the current attack step. */
illusion_spawn_result spawn_illusion_for_attack_step(BattleObject *attacker, AIAttackVars *aiVars) {
    u32 stepIndex = aiVars->AttackStepIndex;

    return spawn_illusion_object(attacker->XCoord, attacker->YCoord, attacker->ZCoord,
                                 illusion_spawn_packed_param(stepIndex), attacker,
                                 ILLUSION_EXTRA_VAR0_aiAttack_spawnIllusionForAttackStep_80FCFD2,
                                 ILLUSION_EXTRA_VAR1_aiAttack_spawnIllusionForAttackStep_80FCFD2);
}

/* aiAttack_spawnIllusionForAttackStep_80FCFD2 (0x080FCFD2)
 * inputs: r5, r7, lr   outputs: r1 r2 r3 r5 r6 r7 lr */
Next aiAttack_spawnIllusionForAttackStep_80FCFD2(void) {
    u32 saved_r5 = R5;
    illusion_spawn_result illusion = spawn_illusion_for_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = illusion.header_flags_or_slot_map;
    R2 = illusion.pause_flag_or_slot_mask;
    R3 = illusion.z_or_pool_end;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}
