/*
 * battle/enemies/bass_ai.c
 * The AI of Bass, which stands between the two parts of Colonel.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_battleObjectStateDispatch ── */
void dispatch_ai_state_battle_objectDispatchAiState(BattleObject *battleObject, AIState *aiState,
                                                    AIAttackVars *attackVars);
void ai_attack9Step_body(BattleObject *battle_object, AIState *ai_state, AIAttackVars *attack_vars);
void dispatch_attack9(BattleObject *object, u32 object_address, AIState *ai_state, AIAttackVars *attack_vars,
                      const u8 *attack_var_by_tier, const u8 *param_by_tier, u16 *damage_table, u16 *extra_damage_table,
                      u32 incoming_difficulty);
void aiAttack_frontPanelCheckTick_aiAttack_frontPanelCheckTick_8101E70(BattleObject *battle_object, AIState *ai_state,
                                                                       AIAttackVars *attack_vars);
void attack9_panel_choose_state(BattleObject *battle_object, BattleObject *battle_object_address,
                                Rec_attack9_panel_choose_state_r6 *ai_state, AIAttackVars *attack_vars);
void ai_alternate_setup_or_reset_tick(BattleObject *object, AIState *ai, AIAttackVars *attack_vars);
void choose_panel_or_reset_state(BattleObject *battle_object, Rec_choose_panel_or_reset_state_r6 *ai_state,
                                 AIAttackVars *attack_vars);

/* ScriptId values (byte offsets into the handler table) */
enum {
    SCRIPT_MAIN = 0,
    SCRIPT_ATTACK9 = 4,
    SCRIPT_START_ATTACK9 = 8,
    SCRIPT_FRONT_PANEL = 0xC,
    SCRIPT_CHOOSE_PANEL = 0x10,
    SCRIPT_ALTERNATE = 0x14,
    SCRIPT_PANEL_OR_RESET = 0x18
};

/* Runs the script of the AI of the object (ScriptId). */
static void ai_dispatch_state(BattleObject *object, u32 difficulty) {
    AIDataBlocks *blocks = (AIDataBlocks *)object->AIDataPtr;
    AIState *state = &blocks->State;
    AIAttackVars *vars = &blocks->AttackVars;

    switch (state->ScriptId) {
    case SCRIPT_MAIN:
        dispatch_ai_state_battle_objectDispatchAiState(object, state, vars);
        break;
    case SCRIPT_ATTACK9:
        ai_attack9Step_body(object, state, vars);
        break;
    case SCRIPT_START_ATTACK9:
        dispatch_attack9(object, (uintptr_t)object, state, vars, dword_81019C4, dword_81019C8, byte_81019CC,
                         byte_81019D4, difficulty);
        break;
    case SCRIPT_FRONT_PANEL:
        aiAttack_frontPanelCheckTick_aiAttack_frontPanelCheckTick_8101E70(object, state, vars);
        break;
    case SCRIPT_CHOOSE_PANEL:
        attack9_panel_choose_state(object, object, (Rec_attack9_panel_choose_state_r6 *)state, vars);
        break;
    case SCRIPT_ALTERNATE:
        ai_alternate_setup_or_reset_tick(object, state, vars);
        break;
    case SCRIPT_PANEL_OR_RESET:
        choose_panel_or_reset_state(object, (Rec_choose_panel_or_reset_state_r6 *)state, vars);
        break;
    default: /* past the handler table */
        break;
    }
}

/* ai_battleObjectStateDispatch(r5 = battle object) */
Next ai_battleObjectStateDispatch(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ai_dispatch_state(G(BattleObject, R5), R2);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchAiState ── */
void advance_ai_action_counters(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
void decide_pattern_action(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
void advance_turn_state_counters(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
void choose_action_script(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);

/* AI routine slots, as byte offsets into the game's handler table. */
enum {
    AI_SLOT_ACTION_COUNTERS = 0,
    AI_SLOT_PATTERN_ACTION = 4,
    AI_SLOT_TURN_STATE_COUNTERS = 8,
    AI_SLOT_ACTION_SCRIPT = 12,
    AI_SLOT_LOW_HP_OFFSET = 4, /* added when HP is below half */
    AI_SLOT_VARIANT_OFFSET = 8 /* added when Param1 is 1 */
};

/* Pick the AI slot from the enemy's variant (Param1) and health. */
static u32 ai_state_slot(u32 param1, u32 hp, u32 halfMaxHp) {
    u32 slot = 0;
    if (param1 == 1) {
        slot += AI_SLOT_VARIANT_OFFSET;
    }
    if (hp < halfMaxHp) {
        slot += AI_SLOT_LOW_HP_OFFSET;
    }
    return slot;
}

/* Read the battle object's state, choose the AI routine and run it. */
void dispatch_ai_state_battle_objectDispatchAiState(BattleObject *battleObject, AIState *aiState,
                                                    AIAttackVars *attackVars) {
    u32 param1 = battleObject->Param1;
    u32 hp = battleObject->HP;
    u32 halfMaxHp = battleObject->MaxHP >> 1;

    switch (ai_state_slot(param1, hp, halfMaxHp)) {
    case AI_SLOT_ACTION_COUNTERS:
        advance_ai_action_counters(battleObject, aiState, attackVars);
        break;
    case AI_SLOT_PATTERN_ACTION:
        decide_pattern_action(battleObject, aiState, attackVars);
        break;
    case AI_SLOT_TURN_STATE_COUNTERS:
        advance_turn_state_counters(battleObject, aiState, attackVars);
        break;
    case AI_SLOT_ACTION_SCRIPT:
        choose_action_script(battleObject, aiState, attackVars);
        break;
    default: /* the slot is always one of the four above */
        break;
    }
}

/* battle_objectDispatchAiState(r5 = battle object, r6 = AI state, r7 = attack variables) */
Next battle_objectDispatchAiState(void) {
    u32 callerLr = LR;
    dispatch_ai_state_battle_objectDispatchAiState(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    LR = callerLr;
    RETURN_TO_CALLER();
}

/* ── ai_advanceAIActionCounters ── */
void setup_attack_9_panel_choose(u32 panel_choose_callback, BattleObject *battle_object, AIAttackVars *attack_vars);
PanelListMatch find_panel_in_offset_list(u32 base_x, u32 base_y, BattleObject *target,
                                         const PanelOffset_sub_810222C *entry, BattleObject *facing_object);
PositiveRngResult step_positive_rng(void);
void start_attack_0a(BattleObject *attacker, AIAttackVars *attack_vars);
void load_step_params_and_start(BattleObject *object, AIAttackVars *attackVars);
u32 get_opponent_navi_stats_byte(BattleObject *object);

/* Let the next frames run `script` from its start. */
void start_ai_script(AIState *ai_state, enum AiScript script) {
    ai_state->ScriptId = script;
    /* One halfword store: clears SubState and AttackDecisionFlag. */
    *(u16 *)&ai_state->SubState = 0;
}

/* Move to a random panel. */
void move_to_random_panel(BattleObject *object, AIAttackVars *attack_vars) {
    setup_attack_9_panel_choose(A_object_pickRandomPanelByAttr + 1, object, attack_vars);
}

/* Attack from a panel in the stop column; which attack depends on a byte of the opponent's stats. */
void start_stop_column_script(BattleObject *object, AIState *ai_state) {
    if (get_opponent_navi_stats_byte(object) != 0) {
        start_ai_script(ai_state, AI_SCRIPT_STOP_COLUMN);
    } else {
        start_ai_script(ai_state, AI_SCRIPT_STOP_COLUMN_STRONGER);
    }
}

/* Flip a 0/1 byte and tell whether it is 1 now. */
bool flip_toggle(u8 *toggle) {
    *toggle ^= 1;
    return *toggle != 0;
}

/* Take the two plain attacks in turn. */
void alternate_plain_attacks(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    if (flip_toggle(&ai_state->Unk_0d)) {
        start_attack_0a(object, attack_vars);
    } else {
        start_ai_script(ai_state, AI_SCRIPT_OBJECT_PANEL);
    }
}

/* Take the two attacks on a player one column ahead in turn. */
void alternate_near_attacks(AIState *ai_state) {
    if (flip_toggle(&ai_state->Unk_0f)) {
        start_ai_script(ai_state, AI_SCRIPT_FILTERED_FRONT_PANEL);
    } else {
        start_ai_script(ai_state, AI_SCRIPT_FIRST_FRONT_PANEL);
    }
}

/* Take the two attacks on a player two or three columns ahead in turn. */
void alternate_far_attacks(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    if (flip_toggle(&ai_state->Unk_0e)) {
        start_ai_script(ai_state, AI_SCRIPT_CHECKED_FRONT_PANEL);
    } else {
        load_step_params_and_start(object, attack_vars);
    }
}

/* Whether the AI's target stands on one of the panels of the list. */
bool target_is_on(const PanelOffset_sub_810222C *panels, BattleObject *object) {
    return find_panel_in_offset_list(0, 0, object->AIDataPtr->BattleObjectPtr, panels, object).found != 0;
}

/* Count one up, or two when the roll has `second_step_bit` set. */
void count_with_roll(u8 *counter, u32 second_step_bit) {
    *counter += 1;
    if (step_positive_rng().value & second_step_bit) {
        *counter += 1;
    }
}

/* Enemy with more than half of its HP: move for three turns, then act. Every other time the action depends on how far the player is. */
void advance_ai_action_counters(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    if (ai_state->TurnCounter < TURNS_BEFORE_ACTION) {
        count_with_roll(&ai_state->TurnCounter, SECOND_TURN_STEP_BIT);
        move_to_random_panel(object, attack_vars);
        return;
    }
    ai_state->TurnCounter = 0;

    if (!flip_toggle(&ai_state->Unk_0c)) {
        if (target_is_on(PANELS_ONE_COLUMN_AHEAD, object)) {
            if (ai_state->AttackCounter >= 1) {
                ai_state->AttackCounter = 0;
                alternate_near_attacks(ai_state);
                return;
            }
            count_with_roll(&ai_state->AttackCounter, SECOND_COUNT_BIT);
        }
        if (target_is_on(PANELS_TWO_OR_THREE_COLUMNS_AHEAD, object)) {
            if (ai_state->StepCounter >= 1) {
                ai_state->StepCounter = 0;
                alternate_far_attacks(object, ai_state, attack_vars);
                return;
            }
            count_with_roll(&ai_state->StepCounter, SECOND_COUNT_BIT);
        }
    }
    alternate_plain_attacks(object, ai_state, attack_vars);
}

/* ai_advanceAIActionCounters(r5 = battle object, r6 = AI state, r7 = attack vars) */
Next ai_advanceAIActionCounters(void) {
    advance_ai_action_counters(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_decidePatternAction ── */
bool target_is_on(const PanelOffset_sub_810222C *panels, BattleObject *object);
void move_to_random_panel(BattleObject *object, AIAttackVars *attack_vars);
bool flip_toggle(u8 *toggle);
void alternate_plain_attacks(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
void alternate_near_attacks(AIState *ai_state);
void alternate_far_attacks(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
enum {
    PATTERN_ADVANCE_ROLL_MASK = 0xF,
    PATTERN_ROLL_FAILS_BELOW = 4,
};

/* True three times out of four. */
static bool roll_advances(void) {
    return (step_positive_rng().value & PATTERN_ADVANCE_ROLL_MASK) >= PATTERN_ROLL_FAILS_BELOW;
}

/* Enemy with less than half of its HP: move and act in turn. Every other time the action depends on how far the player is. */
void decide_pattern_action(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    if (ai_state->TurnCounter >= 1) {
        ai_state->TurnCounter = 0;
        move_to_random_panel(object, attack_vars);
        return;
    }

    if (roll_advances()) {
        ai_state->TurnCounter += 1;
        if (flip_toggle(&ai_state->Unk_0c)) {
            alternate_plain_attacks(object, ai_state, attack_vars);
            return;
        }
        if (target_is_on(PANELS_ONE_COLUMN_AHEAD, object)) {
            if (ai_state->AttackCounter >= 1) {
                ai_state->AttackCounter = 0;
                alternate_near_attacks(ai_state);
                return;
            }
            if (roll_advances()) {
                ai_state->AttackCounter += 1;
            }
        }
    }

    if (target_is_on(PANELS_TWO_OR_THREE_COLUMNS_AHEAD, object)) {
        if (ai_state->StepCounter >= 1) {
            ai_state->StepCounter = 0;
            alternate_far_attacks(object, ai_state, attack_vars);
            return;
        }
        ai_state->StepCounter += 1;
    }
    alternate_plain_attacks(object, ai_state, attack_vars);
}

/* ai_decidePatternAction(r5 = battle object, r6 = AI state, r7 = attack vars) */
Next ai_decidePatternAction(void) {
    decide_pattern_action(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_advanceTurnStateCounters ── */
bool target_is_on(const PanelOffset_sub_810222C *panels, BattleObject *object);
void start_stop_column_script(BattleObject *object, AIState *ai_state);
void start_ai_script(AIState *ai_state, enum AiScript script);
void move_to_random_panel(BattleObject *object, AIAttackVars *attack_vars);
void count_with_roll(u8 *counter, u32 second_step_bit);
void alternate_plain_attacks(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
enum {
    STOP_COLUMN_AFTER_ATTACKS = 3,
    SEARCH_AFTER_STEPS = 2,
};

/* Every third time, attack by where the player stands; else, and when he stands elsewhere, take a plain attack. */
void attack_by_distance(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    if (ai_state->StepCounter >= SEARCH_AFTER_STEPS) {
        ai_state->StepCounter = 0;
        if (target_is_on(PANELS_ONE_COLUMN_AHEAD, object)) {
            start_ai_script(ai_state, AI_SCRIPT_FILTERED_FRONT_PANEL);
            return;
        }
        if (target_is_on(PANELS_THREE_COLUMNS_AHEAD, object)) {
            start_ai_script(ai_state, AI_SCRIPT_CHECKED_FRONT_PANEL);
            return;
        }
    } else {
        ai_state->StepCounter += 1;
    }
    alternate_plain_attacks(object, ai_state, attack_vars);
}

/* Stronger variant with more than half of its HP: move for three turns, then attack; after three attacks use the stop column. */
void advance_turn_state_counters(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    if (ai_state->TurnCounter < TURNS_BEFORE_ACTION) {
        count_with_roll(&ai_state->TurnCounter, SECOND_TURN_STEP_BIT);
        move_to_random_panel(object, attack_vars);
        return;
    }
    ai_state->TurnCounter = 0;

    if (ai_state->AttackCounter >= STOP_COLUMN_AFTER_ATTACKS) {
        ai_state->AttackCounter = 0;
        start_stop_column_script(object, ai_state);
        return;
    }
    count_with_roll(&ai_state->AttackCounter, SECOND_COUNT_BIT);
    attack_by_distance(object, ai_state, attack_vars);
}

/* ai_advanceTurnStateCounters(r5 = battle object, r6 = AI state, r7 = attack vars) */
Next ai_advanceTurnStateCounters(void) {
    advance_turn_state_counters(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chooseActionScript ── */
void start_stop_column_script(BattleObject *object, AIState *ai_state);
void start_attack_0a(BattleObject *attacker, AIAttackVars *attack_vars);
void start_ai_script(AIState *ai_state, enum AiScript script);
void move_to_random_panel(BattleObject *object, AIAttackVars *attack_vars);
void load_step_params_and_start(BattleObject *object, AIAttackVars *attackVars);
u32 get_opponent_navi_stats_byte(BattleObject *object);
PanelListMatch find_panel_in_offset_list(u32 base_x, u32 base_y, BattleObject *target,
                                         const PanelOffset_sub_810222C *entry, BattleObject *facing_object);
void count_with_roll(u8 *counter, u32 second_step_bit);
void attack_by_distance(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PanelSearchResult find_front_panel_sub_8103038(BattleObject *battleObject,
                                               const Rec_find_front_panel_sub_8103038_entry *panelParams,
                                               u32 *checked_index);

/* Panels the player can be hit on from the stop column, by a byte of the opponent's stats. */
#define PANELS_HIT_FROM_STOP_COLUMN          ((const PanelOffset_sub_810222C *)(uintptr_t)A_byte_8101DD7)
#define PANELS_HIT_FROM_STOP_COLUMN_BY_OTHER ((const PanelOffset_sub_810222C *)(uintptr_t)A_byte_8101DE6)
#define STOP_COLUMN_PANEL_PARAMS             ((const Rec_find_front_panel_sub_8103038_entry *)(uintptr_t)A_byte_810308C)

enum {
    OPPOSITE_SIDE = 1,
    STOP_COLUMN_TOGGLE = 4, /* bit of Unk_0c: a hit from the stop column was possible last time */
    MOVES_BEFORE_ATTACK = 4,
    SECOND_MOVE_BIT = 1 << 4, /* bit of the roll that counts the move twice */
};

/* Whether the closest opponent can be hit from the panel in the stop column. */
static bool can_hit_from_stop_column(BattleObject *object) {
    u32 checked_index = 0;
    PanelSearchResult panel = find_front_panel_sub_8103038(object, STOP_COLUMN_PANEL_PARAMS, &checked_index);
    if (panel.column == 0) {
        return false;
    }
    BattleObject *opponent = find_closest_enemy(object->Alliance ^ OPPOSITE_SIDE, object).object;
    if (opponent == NULL) {
        return false;
    }
    const PanelOffset_sub_810222C *panels = PANELS_HIT_FROM_STOP_COLUMN;
    if (get_opponent_navi_stats_byte(object) != 0) {
        panels = PANELS_HIT_FROM_STOP_COLUMN_BY_OTHER;
    }
    return find_panel_in_offset_list(panel.column, panel.row, opponent, panels, object).found != 0;
}

/* Stronger variant with less than half of its HP: use the stop column every second time it can hit from there;
 * else move four times, then attack. */
void choose_action_script(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    if (can_hit_from_stop_column(object)) {
        ai_state->Unk_0c ^= STOP_COLUMN_TOGGLE;
        if (ai_state->Unk_0c == 0) {
            start_stop_column_script(object, ai_state);
            return;
        }
    }

    if (ai_state->AttackCounter < MOVES_BEFORE_ATTACK) {
        count_with_roll(&ai_state->AttackCounter, SECOND_MOVE_BIT);
        move_to_random_panel(object, attack_vars);
        return;
    }
    /* The original clears TurnCounter here, not AttackCounter: from now on it attacks every time. */
    ai_state->TurnCounter = 0;
    attack_by_distance(object, ai_state, attack_vars);
}

/* ai_chooseActionScript(r5 = battle object, r6 = AI state, r7 = attack vars) */
Next ai_chooseActionScript(void) {
    choose_action_script(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* The ends of ai_chooseActionScript that the other three run into, entered with the frame {r4, r6, lr} on the stack. */

Next loc_8101D64(void) {
    move_to_random_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_POP_FRAME((1 << 4) | (1 << 6));
}

Next loc_8101D6C(void) {
    start_attack_0a(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_POP_FRAME((1 << 4) | (1 << 6));
}

Next loc_8101D72(void) {
    start_ai_script(G(AIState, R6), AI_SCRIPT_OBJECT_PANEL);
    RETURN_POP_FRAME((1 << 4) | (1 << 6));
}

Next loc_8101D7C(void) {
    start_ai_script(G(AIState, R6), AI_SCRIPT_FILTERED_FRONT_PANEL);
    RETURN_POP_FRAME((1 << 4) | (1 << 6));
}

Next loc_8101D86(void) {
    start_ai_script(G(AIState, R6), AI_SCRIPT_CHECKED_FRONT_PANEL);
    RETURN_POP_FRAME((1 << 4) | (1 << 6));
}

Next loc_8101D90(void) {
    start_ai_script(G(AIState, R6), AI_SCRIPT_FIRST_FRONT_PANEL);
    RETURN_POP_FRAME((1 << 4) | (1 << 6));
}

Next loc_8101D9A(void) {
    load_step_params_and_start(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_POP_FRAME((1 << 4) | (1 << 6));
}

Next loc_8101DA0(void) {
    start_stop_column_script(G(BattleObject, R5), G(AIState, R6));
    RETURN_POP_FRAME((1 << 4) | (1 << 6));
}

/* ── ai_attack9Step ── */
void setup_attack_9_panel_choose(u32 panel_choose_callback, BattleObject *battle_object, AIAttackVars *attack_vars);
void init_attack_vars_sub_8101F70(AIAttackVars *vars, BattleObject *battle_object);

enum {
    ATTACK_DECIDED = 4, /* AttackDecisionFlag once the attack has been set up */
};

/* ai_attack9Step: if no attack has been decided yet, mark it as decided and run the
 * panel-choice setup. Otherwise clear the AI script and sub-state, and if the attack has
 * already moved, run the follow-up routine. */
void ai_attack9Step_body(BattleObject *battle_object, AIState *ai_state, AIAttackVars *attack_vars) {
    if (ai_state->AttackDecisionFlag == 0) {
        ai_state->AttackDecisionFlag = ATTACK_DECIDED;
        /* The panel-choose callback is battle_checkObjectPanelFlags (Thumb address). */
        setup_attack_9_panel_choose(A_battle_checkObjectPanelFlags + 1, battle_object, attack_vars);
        return;
    }

    ai_state->ScriptId = 0;
    /* One halfword store that clears both SubState and AttackDecisionFlag. */
    *(u16 *)&ai_state->SubState = 0;
    if (attack_vars->AttackSucceeded != 0) {
        init_attack_vars_sub_8101F70(attack_vars, battle_object);
    }
}

/* ai_attack9Step(r5 = battle object, r6 = AI state, r7 = AI attack vars) */
Next ai_attack9Step(void) {
    ai_attack9Step_body(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttack9 ── */
void setup_attack_9_panel_choose(u32 panel_choose_callback, BattleObject *battle_object, AIAttackVars *attack_vars);
void init_ai_attack_vars_sub_8101FAE(BattleObject *object, u32 object_address, AIAttackVars *ai,
                                     const u8 *attack_var_by_tier, const u8 *param_by_tier, u16 *damage_table,
                                     u16 *extra_damage_table, u32 incoming_difficulty);

enum {
    ATTACK_DECISION_MADE_ai_dispatchAttack9 = 4 /* AttackDecisionFlag once the panel choice has been started */
};

/* AI attack-9 dispatcher. On the first pass, mark the attack as decided and start the panel
 * choice. On later passes, clear the AI script and sub-state, and if the attack succeeded,
 * load the attack variables for the follow-up attack. */
void dispatch_attack9(BattleObject *object, u32 object_address, AIState *ai_state, AIAttackVars *attack_vars,
                      const u8 *attack_var_by_tier, const u8 *param_by_tier, u16 *damage_table, u16 *extra_damage_table,
                      u32 incoming_difficulty) {
    if (ai_state->AttackDecisionFlag == 0) {
        /* First attack frame: pick a panel for the attack. */
        ai_state->AttackDecisionFlag = ATTACK_DECISION_MADE_ai_dispatchAttack9;
        setup_attack_9_panel_choose(A_object_getFirstFrontPanelInDirectionFiltered + 1, object, attack_vars);
        return;
    }

    /* Attack already decided: clear the script and sub-state. */
    ai_state->ScriptId = 0;
    /* One halfword store: clears SubState and AttackDecisionFlag together. */
    *(u16 *)&ai_state->SubState = 0;

    if (attack_vars->AttackSucceeded == 0) {
        return;
    }

    init_ai_attack_vars_sub_8101FAE(object, object_address, attack_vars, attack_var_by_tier, param_by_tier,
                                    damage_table, extra_damage_table, incoming_difficulty);
}

Next ai_dispatchAttack9(void) {
    dispatch_attack9(G(BattleObject, R5), R5, G(AIState, R6), G(AIAttackVars, R7), G(u8, A_dword_81019C4),
                     G(u8, A_dword_81019C8), G(u16, A_byte_81019CC), G(u16, A_byte_81019D4), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_frontPanelCheckTick_8101E70 ── */
void setup_attack_9_panel_choose(u32 panel_choose_callback, BattleObject *battle_object, AIAttackVars *attack_vars);
void aiAttack_loadTableParamsTier1AndStart(AIAttackVars *aiVars, BattleObject *r5Arg);

enum { ATTACK_DECISION_PANEL_CHOICE_REQUESTED = 4 };

/* aiAttack_frontPanelCheckTick_8101E70: per-tick attack check.
 * If no attack decision is pending, request one (9-panel choose). Otherwise
 * clear the script id and sub-state, and if the attack has already moved, load
 * the tier-1 table parameters and start that attack. */
void aiAttack_frontPanelCheckTick_aiAttack_frontPanelCheckTick_8101E70(BattleObject *battle_object, AIState *ai_state,
                                                                       AIAttackVars *attack_vars) {
    if (ai_state->AttackDecisionFlag == 0) {
        ai_state->AttackDecisionFlag = ATTACK_DECISION_PANEL_CHOICE_REQUESTED;
        /* The callback is a Thumb code address, hence the +1. */
        setup_attack_9_panel_choose(A_battle_checkFrontPanelFlags + 1, battle_object, attack_vars);
        return;
    }

    ai_state->ScriptId = 0;
    /* One halfword store: clears SubState and AttackDecisionFlag together. */
    *(u16 *)&ai_state->SubState = 0;
    if (attack_vars->AttackSucceeded != 0) {
        aiAttack_loadTableParamsTier1AndStart(attack_vars, battle_object);
    }
}

/* Entry point: r5 = battle object, r6 = AI state, r7 = attack vars.
 * r1 is left as the callee leaves it, or untouched when nothing is called. */
Next aiAttack_frontPanelCheckTick_8101E70(void) {
    aiAttack_frontPanelCheckTick_aiAttack_frontPanelCheckTick_8101E70(G(BattleObject, R5), G(AIState, R6),
                                                                      G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attack9PanelChooseState ── */
void setup_attack_9_panel_choose(u32 panel_choose_callback, BattleObject *battle_object, AIAttackVars *attack_vars);
void init_attack_vars_battle_aiInitAttackVars(AIAttackVars *attack_vars, BattleObject *r5);

/* ai_attack9PanelChooseState: 08101E96-08101EBC THUMB, bn6f asm31.s:170713
 *
 * Attack-9 panel choose state.
 * First entry (decision flag clear): mark the decision as made and choose
 * the first front panel. Later entries: reset the AI script and sub-state, and
 * if the piece has moved, re-initialise the attack variables.
 */

enum { ATTACK_DECISION_MADE_ai_attack9PanelChooseState = 4 };

/* Entry point of the front-panel search, passed to ai_setupAttack9PanelChoose. */
#define ATTACK9_FIND_FIRST_FRONT_PANEL (A_aiAttack_findFirstFrontPanel_8102FF4 + 1)

void attack9_panel_choose_state(BattleObject *battle_object, BattleObject *battle_object_address,
                                Rec_attack9_panel_choose_state_r6 *ai_state, AIAttackVars *attack_vars) {
    if (ai_state->AttackDecisionFlag == 0) {
        /* First call: mark the decision as made and pick the first front panel. */
        ai_state->AttackDecisionFlag = ATTACK_DECISION_MADE_ai_attack9PanelChooseState;
        setup_attack_9_panel_choose(ATTACK9_FIND_FIRST_FRONT_PANEL, battle_object, attack_vars);
        return;
    }

    /* Later calls: reset the script and sub-state. */
    ai_state->ScriptId = 0;
    ai_state->SubState = 0;

    if (attack_vars->AttackSucceeded != 0) {
        /* The piece has moved: re-initialise the attack variables. */
        init_attack_vars_battle_aiInitAttackVars(attack_vars, battle_object_address);
    }
}

Next ai_attack9PanelChooseState(void) {
    attack9_panel_choose_state(G(BattleObject, R5), G(BattleObject, R5), G(Rec_attack9_panel_choose_state_r6, R6),
                               G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_alternateSetupOrResetTick_8101EBC ── */
void setup_attack_9_panel_choose(u32 panel_choose_callback, BattleObject *battle_object, AIAttackVars *attack_vars);
void init_attack0d_vars(AIAttackVars *vars, BattleObject *ctx);

enum {
    ATTACK_DECISION_MADE = 4 /* AttackDecisionFlag once the panel choice has been started */
};

/* Alternate AI attack step: the first tick starts a panel-choice attack, the next one resets
 * the AI script and, if the object has moved, initializes the attack variables. */
void ai_alternate_setup_or_reset_tick(BattleObject *object, AIState *ai, AIAttackVars *attack_vars) {
    if (ai->AttackDecisionFlag == 0) {
        /* First tick: remember the decision and choose a panel. */
        ai->AttackDecisionFlag = ATTACK_DECISION_MADE;
        setup_attack_9_panel_choose(A_battle_findStopColumnInRow2_8103038 + 1, object, attack_vars);
        return;
    }

    /* Decision already made: reset the script state. */
    ai->ScriptId = 0;
    *(u16 *)&ai->SubState = 0; /* one halfword: also clears AttackDecisionFlag */

    if (attack_vars->AttackSucceeded != 0) {
        init_attack0d_vars(attack_vars, object);
    }
}

Next aiAttack_alternateSetupOrResetTick_8101EBC(void) {
    /* Result of a plain reset (0, Z set); a setup routine, when called, leaves its own instead. */
    ai_alternate_setup_or_reset_tick(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_choosePanelOrResetState_8101EE2 ── */
void setup_attack_9_panel_choose(u32 panel_choose_callback, BattleObject *battle_object, AIAttackVars *attack_vars);
void init_attack_vars_d(BattleObject *object, AIAttackVars *attackVars);

enum { ATTACK_DECISION_PANEL_CHOICE = 4 };

/* With no attack decision pending, start the panel-choosing attack. Otherwise
 * reset the AI script and, if the last attack succeeded, re-initialise the
 * attack variables. */
void choose_panel_or_reset_state(BattleObject *battle_object, Rec_choose_panel_or_reset_state_r6 *ai_state,
                                 AIAttackVars *attack_vars) {
    if (ai_state->AttackDecisionFlag == 0) {
        ai_state->AttackDecisionFlag = ATTACK_DECISION_PANEL_CHOICE;
        setup_attack_9_panel_choose(A_battle_findStopColumnInRow2_8103038 + 1, battle_object, attack_vars);
        return;
    }

    /* Decision already made: reset the AI script state. */
    ai_state->ScriptId = 0;
    ai_state->SubState = 0;

    if (attack_vars->AttackSucceeded != 0) {
        init_attack_vars_d(battle_object, attack_vars);
    }
}

Next aiAttack_choosePanelOrResetState_8101EE2(void) {
    /* The result when no attack routine runs: 0, with Z set and N clear.
     * An attack routine, when run, replaces both with its own. */
    choose_panel_or_reset_state(G(BattleObject, R5), G(Rec_choose_panel_or_reset_state_r6, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_setupAttack9PanelChoose ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierByte look_up_ai_tier_byte(const u8 *valuesByTier, BattleObject *enemy, u32 incomingDifficulty);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function look_up_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_setupAttack9PanelChoose(u32 valuesByTier, BattleObject *enemy) {
    return look_up_ai_tier_byte(G(u8, valuesByTier), enemy, 0).value;
}

void start_attack4(u32 action, u32 object);

enum {
    PANEL_CHOOSE_ATTACK_ACTION_ai_setupAttack9PanelChoose = 9 /* attack action that runs the panel-choose callback */
};

/* ai_setupAttack9PanelChoose (08101F08): stores the panel-choose callback and the
 * target object in the attack vars, looks up two panel-table values by AI
 * difficulty tier, then starts the panel-choose attack. */
void setup_attack_9_panel_choose(u32 panel_choose_callback, BattleObject *battle_object, AIAttackVars *attack_vars) {
    /* Save the panel-choose callback. */
    attack_vars->PanelChooseCallback = panel_choose_callback;

    /* The target is the battle object referenced by this object's AI data. */
    AIData *ai_data = battle_object->AIDataPtr;
    BattleObject *target_object = ai_data->BattleObjectPtr;
    attack_vars->TargetObjectPtr = target_object;

    /* Attack duration: only its low byte is written, from the first table lookup. */
    u32 duration_value = call_sub_800FE28_ai_setupAttack9PanelChoose(A_dword_8101978, battle_object);
    *(u8 *)&attack_vars->AttackDuration = duration_value;

    /* Keep the second lookup as a scratch value for the attack. */
    u32 scratch_value = call_sub_800FE28_ai_setupAttack9PanelChoose(A_dword_810197C, battle_object);
    attack_vars->ScratchVarWord = scratch_value;

    start_attack4(PANEL_CHOOSE_ATTACK_ACTION_ai_setupAttack9PanelChoose, (uintptr_t)battle_object);
}

/* ai_setupAttack9PanelChoose(r0 = panel choose callback, r5 = battle object, r7 = attack vars) */
Next ai_setupAttack9PanelChoose(void) {
    setup_attack_9_panel_choose(R0, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_loadVarsAndSetAttack0A_8101F2A ── */
enum {
    LOADED_ATTACK_ACTION = 0x0A /* action the object enters once its attack vars are loaded */
};

/* The ROM tables that hold this attack's parameters. */
typedef struct {
    const u8 *attack_duration_aiAttack_loadVarsAndSetAttack0A_8101F2A; /* one byte per AI difficulty tier */
    const u8 *attack_boost2;
    const u8 *timer_or_cycles;
    const u8 *sub_step_index;
    const u8 *attack_step_index;
    u16 *damage; /* one entry per AI version */
    u16 *extra_damage;
} AttackTables;

AiTierByte look_up_ai_tier_byte(const u8 *valuesByTier, BattleObject *enemy, u32 incomingDifficulty);
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
u32 set_attack_zero(u32 attack, BattleObject *object);

/* Load the AI attack tables for the current attack into the attack vars, clear the hit element flags,
 * then start the attack action. */
static void load_attack_vars_sub_8101F2A(BattleObject *attacker, u32 attacker_address, AIAttackVars *attack_vars,
                                         const AttackTables *tables, u32 incoming_difficulty) {
    AiTierByte duration = look_up_ai_tier_byte(tables->attack_duration_aiAttack_loadVarsAndSetAttack0A_8101F2A,
                                               attacker, incoming_difficulty);
    /* only the low byte of the duration is written */
    *(u8 *)&attack_vars->AttackDuration = duration.value;

    AiTierByte boost = look_up_ai_tier_byte(tables->attack_boost2, attacker, duration.lookup.difficulty);
    attack_vars->AttackBoost2 = boost.value;

    AiTierByte timer = look_up_ai_tier_byte(tables->timer_or_cycles, attacker, boost.lookup.difficulty);
    attack_vars->TimerOrCycles = timer.value;

    AiTierByte sub_step = look_up_ai_tier_byte(tables->sub_step_index, attacker, timer.lookup.difficulty);
    attack_vars->SubStepIndex = sub_step.value;

    AiTierByte attack_step_aiAttack_loadVarsAndSetAttack0A_8101F2A =
        look_up_ai_tier_byte(tables->attack_step_index, attacker, sub_step.lookup.difficulty);
    attack_vars->AttackStepIndex = attack_step_aiAttack_loadVarsAndSetAttack0A_8101F2A.value;

    attack_vars->Damage = lookup_versioned_table_entry(tables->damage, attacker).table_entry;
    attack_vars->ExtraDamage = lookup_versioned_table_entry(tables->extra_damage, attacker).table_entry;

    attack_vars->HitElementFlags = 0;

    set_attack_zero(LOADED_ATTACK_ACTION, attacker);
}

/* Attack 0xA's values by AI difficulty tier, and its damage by AI version. */
#define ATTACK_0A_DURATIONS    ((const u8 *)(uintptr_t)A_dword_8101980)
#define ATTACK_0A_BOOSTS       ((const u8 *)(uintptr_t)A_dword_8101984)
#define ATTACK_0A_TIMERS       ((const u8 *)(uintptr_t)A_dword_8101988)
#define ATTACK_0A_SUB_STEPS    ((const u8 *)(uintptr_t)A_dword_810198C)
#define ATTACK_0A_STEPS        ((const u8 *)(uintptr_t)A_dword_8101990)
#define ATTACK_0A_DAMAGE       ((u16 *)(uintptr_t)A_byte_8101994)
#define ATTACK_0A_EXTRA_DAMAGE ((u16 *)(uintptr_t)A_byte_810199C)

/* Load the attack's parameters from its own tables and start it. */
void start_attack_0a(BattleObject *attacker, AIAttackVars *attack_vars) {
    const AttackTables tables = {ATTACK_0A_DURATIONS, ATTACK_0A_BOOSTS, ATTACK_0A_TIMERS,      ATTACK_0A_SUB_STEPS,
                                 ATTACK_0A_STEPS,     ATTACK_0A_DAMAGE, ATTACK_0A_EXTRA_DAMAGE};
    /* The first lookup's incoming difficulty only feeds values that are not used. */
    load_attack_vars_sub_8101F2A(attacker, (uintptr_t)attacker, attack_vars, &tables, 0);
}

/* aiAttack_loadVarsAndSetAttack0A_8101F2A(r5 = attacking object, r7 = attack-vars block) */
Next aiAttack_loadVarsAndSetAttack0A_8101F2A(void) {
    start_attack_0a(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_loadVarsAndSetAttack0B_8101F70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8101F70(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_sub_8101F70(u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    LOADED_VARS_ATTACK = 0x0B /* action state the object enters once its attack vars are loaded */
};

/* Set up an AI attack: fill the attack vars from the object's difficulty-tier and
 * AI-version tables, clear the hit element flags, then start the attack. */
void init_attack_vars_sub_8101F70(AIAttackVars *vars, BattleObject *battle_object) {
    vars->AttackBoost2 = call_sub_800FE28_sub_8101F70(dword_81019A4, battle_object);
    vars->TimerOrCycles = call_sub_800FE28_sub_8101F70(dword_81019A8, battle_object);
    vars->SubStepIndex = call_sub_800FE28_sub_8101F70(dword_81019AC, battle_object);
    vars->AttackStepIndex = call_sub_800FE28_sub_8101F70(dword_81019B0, battle_object);

    vars->Damage = call_battle_aiGetVersionedTableEntry_800FE12_sub_8101F70(A_byte_81019B4, battle_object);
    vars->ExtraDamage = call_battle_aiGetVersionedTableEntry_800FE12_sub_8101F70(A_byte_81019BC, battle_object);

    vars->HitElementFlags = 0;

    set_attack_zero(LOADED_VARS_ATTACK, battle_object);
}

/* aiAttack_loadVarsAndSetAttack0B_8101F70(r5 = battle object, r7 = attack vars pointer) */
Next aiAttack_loadVarsAndSetAttack0B_8101F70(void) {
    init_attack_vars_sub_8101F70(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_loadTableVarsAndSetAttack0xC_8101FAE ── */
u32 set_attack_zero(u32 attack, BattleObject *object);
AiTierByte look_up_ai_tier_byte(const u8 *valuesByTier, BattleObject *enemy, u32 incomingDifficulty);
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);

enum {
    ATTACK_BOOST_INITIAL = 0x100, /* starting word of the boost timer and step indexes */
    ATTACK_START_ACTION = 0xC     /* action state the object enters once the variables are set */
};

/* ai_loadTableVarsAndSetAttack0xC_8101FAE: initialize the AI attack variables from the battle tables,
 * then set the attack to 0xC. */
void init_ai_attack_vars_sub_8101FAE(BattleObject *object, u32 object_address, AIAttackVars *ai,
                                     const u8 *scratch_by_tier, const u8 *param_by_tier, u16 *damage_table,
                                     u16 *extra_damage_table, u32 incoming_difficulty) {
    /* Scratch variable and attack parameter depend on the AI difficulty tier. */
    AiTierByte scratch = look_up_ai_tier_byte(scratch_by_tier, object, incoming_difficulty);
    ai->ScratchVarWord = scratch.value;

    AiTierByte attack_param = look_up_ai_tier_byte(param_by_tier, object, scratch.lookup.difficulty);
    ai->AiAttackParamWord = attack_param.value;

    /* Damage values are 16-bit table entries picked by AI version. */
    ai->Damage = lookup_versioned_table_entry(damage_table, object).table_entry;
    ai->ExtraDamage = lookup_versioned_table_entry(extra_damage_table, object).table_entry;

    /* Clear the hit element flags, reset the boost word and clear the attack variant. */
    ai->HitElementFlags = 0;
    ai->BoostTimerAndStepIndexes = ATTACK_BOOST_INITIAL;
    ai->AttackVariant = 0;

    set_attack_zero(ATTACK_START_ACTION, object);
}

Next ai_loadTableVarsAndSetAttack0xC_8101FAE(void) {
    init_ai_attack_vars_sub_8101FAE(G(BattleObject, R5), R5, G(AIAttackVars, R7), G(u8, A_dword_81019C4),
                                    G(u8, A_dword_81019C8), G(u16, A_byte_81019CC), G(u16, A_byte_81019D4), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_loadTableParamsTier1AndStart_8101FE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_aiAttack_loadTableParamsTier1AndStart_8101FE4(u8 *valuesByTier,
                                                                                 BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_aiAttack_loadTableParamsTier1AndStart_8101FE4(
    u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_aiAttack_loadTableParamsTier1AndStart_8101FE4(u32 attack,
                                                                                        BattleObject *object) {
    set_attack_zero(attack, object);
}

enum {
    AI_TABLE_ATTACK_ACTION = 0xC /* action state the attack starts in once its parameters are loaded */
};

/* aiAttack_loadTableParamsTier1AndStart_8101FE4 (0x08101FE4):
 * Loads the AI attack's tuning values into the attack vars: the boost and timer
 * bytes by difficulty tier, the damage values by AI version. Clears the hit
 * element flags, selects attack variant 1 and starts the attack's action. */
void aiAttack_loadTableParamsTier1AndStart(AIAttackVars *aiVars, BattleObject *battle_object) {
    u32 attackBoost2 = call_sub_800FE28_aiAttack_loadTableParamsTier1AndStart_8101FE4(dword_81019DC, battle_object);
    aiVars->AttackBoost2 = attackBoost2;

    u32 timerOrCycles = call_sub_800FE28_aiAttack_loadTableParamsTier1AndStart_8101FE4(dword_81019E0, battle_object);
    aiVars->TimerOrCycles = timerOrCycles;

    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_aiAttack_loadTableParamsTier1AndStart_8101FE4(
        A_byte_81019E4, battle_object);
    aiVars->Damage = damage;

    u32 extraDamage = call_battle_aiGetVersionedTableEntry_800FE12_aiAttack_loadTableParamsTier1AndStart_8101FE4(
        A_byte_81019EC, battle_object);
    aiVars->ExtraDamage = extraDamage;

    aiVars->HitElementFlags = 0;
    aiVars->AttackVariant = 1;

    call_object_setAttack0_aiAttack_loadTableParamsTier1AndStart_8101FE4(AI_TABLE_ATTACK_ACTION, battle_object);
}

/* Thin adapter: takes the AI attack vars and the battle object that runs the attack. */
Next aiAttack_loadTableParamsTier1AndStart_8101FE4(void) {
    aiAttack_loadTableParamsTier1AndStart(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiInitAttackVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierByte look_up_ai_tier_byte(const u8 *valuesByTier, BattleObject *enemy, u32 incomingDifficulty);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function look_up_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_aiInitAttackVars(u32 valuesByTier, BattleObject *enemy) {
    return look_up_ai_tier_byte(G(u8, valuesByTier), enemy, 0).value;
}

TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_battle_aiInitAttackVars(u32 table,
                                                                                       BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    INITIAL_TIMER_OR_CYCLES = 4,
    INITIAL_ATTACK_VARIANT = 2,
    AI_INIT_ATTACK_STATE = 0xC, /* action state the object is put into */
};

/* battle_aiInitAttackVars (08102016): fills the AI attack-variable block with its
 * starting values (several looked up by the enemy's difficulty tier or AI version),
 * then puts the battle object into the initial attack state. */
void init_attack_vars_battle_aiInitAttackVars(AIAttackVars *attack_vars, BattleObject *battle_object) {
    attack_vars->ScratchVarWord = call_sub_800FE28_battle_aiInitAttackVars(A_dword_81019F4, battle_object);
    attack_vars->AiAttackParamWord = call_sub_800FE28_battle_aiInitAttackVars(A_dword_81019F8, battle_object);
    attack_vars->AttackBoost2 = call_sub_800FE28_battle_aiInitAttackVars(A_dword_81019FC, battle_object);
    attack_vars->Damage =
        call_battle_aiGetVersionedTableEntry_800FE12_battle_aiInitAttackVars(A_byte_8101A00, battle_object);
    attack_vars->ExtraDamage =
        call_battle_aiGetVersionedTableEntry_800FE12_battle_aiInitAttackVars(A_byte_8101A08, battle_object);

    attack_vars->TimerOrCycles = INITIAL_TIMER_OR_CYCLES;
    attack_vars->SubStepIndex = 1;
    attack_vars->AttackStepIndex = 0;
    attack_vars->HitElementFlags = 1;
    attack_vars->AttackVariant = INITIAL_ATTACK_VARIANT;

    set_attack_zero(AI_INIT_ATTACK_STATE, battle_object);
}

/* battle_aiInitAttackVars: r7 = attack variable block, r5 passed through. */
Next battle_aiInitAttackVars(void) {
    init_attack_vars_battle_aiInitAttackVars(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_loadStepParamsAndStart_810205C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_aiAttack_loadStepParamsAndStart_810205C(u8 *valuesByTier,
                                                                           BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_aiAttack_loadStepParamsAndStart_810205C(
    u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    STEP_HIT_ELEMENT_FLAGS = 0x10, /* hit element flags the attack starts with */
    STEP_ATTACK_VARIANT = 3,       /* attack variant the attack starts with */
    ATTACK_ACTION_STATE = 0xC      /* action state that runs the attack */
};

/* aiAttack_loadStepParamsAndStart_810205C: 0810205C-0810209E THUMB Fills the AI attack variables for
 * the current attack from two tier table entries and two damage table entries, resets the step
 * counters, then starts the attack action state on the object. */
void load_step_params_and_start(BattleObject *object, AIAttackVars *attackVars) {
    /* Scratch value and attack parameter are picked by AI difficulty tier */
    attackVars->ScratchVarWord = call_sub_800FE28_aiAttack_loadStepParamsAndStart_810205C(dword_8101A10, object);
    attackVars->AiAttackParamWord = call_sub_800FE28_aiAttack_loadStepParamsAndStart_810205C(dword_8101A14, object);

    /* Damage values come from the AI-versioned tables */
    attackVars->Damage =
        call_battle_aiGetVersionedTableEntry_800FE12_aiAttack_loadStepParamsAndStart_810205C(A_byte_8101A18, object);
    attackVars->ExtraDamage =
        call_battle_aiGetVersionedTableEntry_800FE12_aiAttack_loadStepParamsAndStart_810205C(A_byte_8101A20, object);

    /* Reset the step state */
    attackVars->AttackBoost2 = 0;
    attackVars->TimerOrCycles = 1;
    attackVars->SubStepIndex = 1;
    attackVars->AttackStepIndex = 1;
    attackVars->HitElementFlags = STEP_HIT_ELEMENT_FLAGS;
    attackVars->AttackVariant = STEP_ATTACK_VARIANT;

    set_attack_zero(ATTACK_ACTION_STATE, object);
}

/* Thin adapter: the other output registers and the N/Z/C/V flags are those
 * left by starting the attack. */
Next aiAttack_loadStepParamsAndStart_810205C(void) {
    load_step_params_and_start(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiInitAttack0D ── */
enum {
    ATTACK0D_ATTACK_BOOST = 4,   /* starting value of AttackBoost2 */
    ATTACK0D_SUB_STEP_INDEX = 8, /* starting value of SubStepIndex */
    ATTACK0D_ACTION = 0xD        /* action state the object is put into for this attack */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierByte look_up_ai_tier_byte(const u8 *valuesByTier, BattleObject *enemy, u32 incomingDifficulty);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function look_up_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_aiInitAttack0D(u32 valuesByTier, BattleObject *enemy) {
    return look_up_ai_tier_byte(G(u8, valuesByTier), enemy, 0).value;
}

TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_battle_aiInitAttack0D(u32 table,
                                                                                     BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_battle_aiInitAttack0D(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

/* battle_aiInitAttack0D (0810209E): fill in the attack-0D AI variables in
 * `vars` for the battle object `object`. The per-tier bytes and the
 * version-scaled damage values are looked up for that object, then the object
 * is put into the attack's action state. */
void init_attack0d_vars(AIAttackVars *vars, BattleObject *object) {
    u32 panel_param_flags;

    vars->ScratchVarWord = call_sub_800FE28_battle_aiInitAttack0D(A_dword_8101A28, object);
    vars->AiAttackParamWord = call_sub_800FE28_battle_aiInitAttack0D(A_dword_8101A2C, object);

    panel_param_flags = call_sub_800FE28_battle_aiInitAttack0D(A_dword_8101A30, object);
    vars->PanelParamFlags2 = panel_param_flags;
    vars->ScratchPointerOrPanel = call_sub_800FE28_battle_aiInitAttack0D(A_dword_8101A34, object);

    vars->Damage = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiInitAttack0D(A_byte_8101A38, object);
    vars->ExtraDamage = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiInitAttack0D(A_byte_8101A40, object);

    vars->AttackBoost2 = ATTACK0D_ATTACK_BOOST;
    vars->TimerOrCycles = panel_param_flags;
    vars->SubStepIndex = ATTACK0D_SUB_STEP_INDEX;
    vars->AttackStepIndex = 0;
    vars->HitElementFlags = 1;
    vars->AttackVariant = 0;

    call_object_setAttack0_battle_aiInitAttack0D(ATTACK0D_ACTION, object);
}

/* Thin adapter: battle_aiInitAttack0D(r5 = battle object, r7 = attack vars) */
Next battle_aiInitAttack0D(void) {
    init_attack0d_vars(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiInitAttackVarsD ── */
/* Fixed parameters of enemy AI attack D. */
enum {
    AI_ATTACK_D_BOOST = 2,
    AI_ATTACK_D_TIMER_OR_CYCLES = 13,
    AI_ATTACK_D_HIT_ELEMENT_FLAGS = 0x20,
    AI_ATTACK_D_ACTION = 0xD /* action state the object enters to run attack D */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierByte look_up_ai_tier_byte(const u8 *valuesByTier, BattleObject *enemy, u32 incomingDifficulty);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function look_up_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_aiInitAttackVarsD(u32 valuesByTier, BattleObject *enemy) {
    return look_up_ai_tier_byte(G(u8, valuesByTier), enemy, 0).value;
}

TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_battle_aiInitAttackVarsD(u32 table,
                                                                                        BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_battle_aiInitAttackVarsD(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

/* Initialize the AI parameters and damage for attack D, then start it. */
void init_attack_vars_d(BattleObject *object, AIAttackVars *attackVars) {
    u32 scratch = call_sub_800FE28_battle_aiInitAttackVarsD(A_dword_8101A48, object);
    attackVars->ScratchVarWord = scratch;

    u32 attackParam = call_sub_800FE28_battle_aiInitAttackVarsD(A_dword_8101A4C, object);
    attackVars->AiAttackParamWord = attackParam;

    u32 panelFlags = call_sub_800FE28_battle_aiInitAttackVarsD(A_dword_8101A50, object);
    attackVars->PanelParamFlags2 = panelFlags;

    u32 panel = call_sub_800FE28_battle_aiInitAttackVarsD(A_dword_8101A54, object);
    attackVars->ScratchPointerOrPanel = panel;

    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiInitAttackVarsD(A_byte_8101A58, object);
    attackVars->Damage = damage;

    u32 extraDamage = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiInitAttackVarsD(A_byte_8101A60, object);
    attackVars->ExtraDamage = extraDamage;

    attackVars->AttackBoost2 = AI_ATTACK_D_BOOST;
    attackVars->TimerOrCycles = AI_ATTACK_D_TIMER_OR_CYCLES;

    /* The low byte of the panel flags selects the initial substep. */
    u32 initialSubstep = attackVars->PanelParamFlags2;
    attackVars->SubStepIndex = initialSubstep;
    attackVars->AttackStepIndex = 0;
    attackVars->HitElementFlags = AI_ATTACK_D_HIT_ELEMENT_FLAGS;
    attackVars->AttackVariant = 1;

    call_object_setAttack0_battle_aiInitAttackVarsD(AI_ATTACK_D_ACTION, object);
}

Next battle_aiInitAttackVarsD(void) {
    init_attack_vars_d(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── nullsub_8102142 ── */
/*
 * nullsub_8102142: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08102142-08102146
 * THUMB, bn6f asm31.s:171081). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8102142_typed) */
static Next L_nullsub_8102142(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 08102142: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08102144: pop {pc} */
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
static void sub_8102142_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_8102142);
    LR = return_address;
}

/*
 * nullsub_8102142() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_8102142(void) {
    sub_8102142_typed();
    return DONE;
}

/* ── nullsub_8102146 ── */
/*
 * nullsub_8102146: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08102146-0810214A
 * THUMB, bn6f asm31.s:171089). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8102146_typed) */
static Next L_nullsub_8102146(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 08102146: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08102148: pop {pc} */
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
static void sub_8102146_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_8102146);
    LR = return_address;
}

/*
 * nullsub_8102146() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_8102146(void) {
    sub_8102146_typed();
    return DONE;
}

/* ── battle_endRelatedObject2Anim ── */
EndAnimResult end_anim_and_refresh(BattleObject *object, u32 secondValue, u32 paletteRecord, u32 lastUpdateValue,
                                   bool carry, bool overflow);

/* End the current animation of the battle object's second related object (its partner).
 * The flags are the ones ending the animation produces.
 * last_update_value is set from the last end_object_current_anim call; it stays as it is when there is none. */
static EndAnimFlags end_related_object2_anim(BattleObject *object, bool carry, bool overflow, u32 *last_update_value) {
    EndAnimResult anim_result =
        end_anim_and_refresh(object->RelatedObject2Ptr, 0, 0, *last_update_value, carry, overflow);
    *last_update_value = anim_result.lastUpdateValue;
    return anim_result.flags;
}

/* battle_endRelatedObject2Anim(r5 = battle object) -> flags */
Next battle_endRelatedObject2Anim(void) {
    u32 object = R5, carry = CARRY_FLAG(), overflow = OVERFLOW_FLAG();
    cpu.c = 0, cpu.v = 0;
    EndAnimFlags r = end_related_object2_anim(G(BattleObject, R5), carry, overflow, &R3);
    R5 = object;
    cpu.c = r.carry, cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── battleObject_endRelatedObject2Anim_8102154 ── */
/* battleObject_endRelatedObject2Anim_8102154 (0x08102154):
 * Ends the current animation of the battle object's related object 2. */

EndAnimResult end_anim_and_refresh(BattleObject *object, u32 secondValue, u32 paletteRecord, u32 lastUpdateValue,
                                   bool carry, bool overflow);

/* End the current animation of related object 2.
 * second_value is set from the last end_object_current_anim call; it stays as it is when there is none.
 * last_update_value is set from the last end_anim_and_refresh call; it stays as it is when there is none. */
static EndAnimFlags end_related_object2_anim_battleObject_endRelatedObject2Anim_8102154(BattleObject *battleObject,
                                                                                        bool carry, bool overflow,
                                                                                        u32 *second_value,
                                                                                        u32 *last_update_value) {
    BattleObject *relatedObject2 = battleObject->RelatedObject2Ptr;
    EndAnimResult anim_result =
        end_anim_and_refresh(relatedObject2, *second_value, 0, *last_update_value, carry, overflow);
    *last_update_value = anim_result.lastUpdateValue;
    *second_value = anim_result.secondValue;
    return anim_result.flags;
}

/* Thin adapter. */
Next battleObject_endRelatedObject2Anim_8102154(void) {
    u32 callerLr = LR, savedR5 = R5, carry = CARRY_FLAG(), overflow = OVERFLOW_FLAG();
    cpu.c = 0, cpu.v = 0;
    EndAnimFlags r = end_related_object2_anim_battleObject_endRelatedObject2Anim_8102154(G(BattleObject, R5), carry,
                                                                                         overflow, &R1, &R3);
    R5 = savedR5, LR = callerLr;
    cpu.c = r.carry, cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_isPanelInOffsetList_810222C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
typedef struct {
    u32 facing_multiplier;
    u32 direction_flip;
} call_object_getFrontDirection_result_sub_810222C;
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline call_object_getFrontDirection_result_sub_810222C call_object_getFrontDirection_sub_810222C(
    BattleObject *obj) {
    FrontDirection result = front_direction_of(obj);
    return (call_object_getFrontDirection_result_sub_810222C){result.facing_multiplier, result.direction_flip};
}

enum {
    OFFSET_LIST_END = 0x7F /* x value that ends a panel offset list */
};

/* One signed (x, y) entry of a panel offset list, layout as this function uses it. */

/* found is 0 or 1. The other two values are what the search leaves behind for its caller:
 * the last expected Y and the last target coordinate compared. */

/* Is the target's panel in the list? With a nonzero base_x, each entry is an offset
 * from (base_x, base_y) whose X is mirrored by the facing object's front direction.
 * With base_x zero, the entries are compared as they are.
 *
 * For an empty list, last_compared is 0; the original leaves there whatever
 * object_getFrontDirection left behind. */
PanelListMatch find_panel_in_offset_list(u32 base_x, u32 base_y, BattleObject *target,
                                         const PanelOffset_sub_810222C *entry, BattleObject *facing_object) {
    /* The target's panel is read before the call, as in the original. */
    u32 target_x = target->PanelX;
    u32 target_y = target->PanelY;

    call_object_getFrontDirection_result_sub_810222C direction =
        call_object_getFrontDirection_sub_810222C(facing_object);
    u32 front = direction.facing_multiplier;

    /* Until an entry is examined, this is the value the direction lookup produced. */
    u32 last_expected_y = direction.direction_flip;
    u32 last_compared = 0;

    for (;;) {
        s32 offset_x = entry->x;
        if (offset_x == OFFSET_LIST_END) {
            PanelListMatch none = {0, last_expected_y, last_compared};
            return none;
        }

        u32 expected_x;
        u32 expected_y;
        if (base_x == 0) {
            expected_x = offset_x;
            expected_y = entry->y;
        } else {
            expected_x = offset_x * front + base_x;
            expected_y = entry->y + base_y;
        }
        last_expected_y = expected_y;

        last_compared = target_x;
        if (target_x == expected_x) {
            last_compared = target_y;
            if (target_y == expected_y) {
                PanelListMatch hit = {1, last_expected_y, last_compared};
                return hit;
            }
        }

        entry++;
    }
}

/* battle_isPanelInOffsetList_810222C(r0 = base x, r1 = base y, r2 = target, r3 = offset list, r5 = facing object) -> r0 */
Next battle_isPanelInOffsetList_810222C(void) {
    PanelListMatch res =
        find_panel_in_offset_list(R0, R1, G(BattleObject, R2), G(PanelOffset_sub_810222C, R3), G(BattleObject, R5));
    R0 = res.found;
    RETURN_TO_CALLER();
}

/* ── ai_getOpponentNaviStatsByte ── */
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);

enum {
    NAVI_STATS_AI_SCRIPT_INPUT_OFFSET = 0x20 /* NaviStats byte used by the enemy AI action-script chooser */
};

/* Read the AI script input byte from the battle stats of the navi on the other side from `object`. */
u32 get_opponent_navi_stats_byte(BattleObject *object) {
    u32 opponent_alliance = object->Alliance ^ 1;

    return get_navi_stats_byte_GetBattleNaviStatsByte(opponent_alliance, NAVI_STATS_AI_SCRIPT_INPUT_OFFSET);
}

/* ai_getOpponentNaviStatsByte(battle object) -> byte; the second output is left as the stats read leaves it */
Next ai_getOpponentNaviStatsByte(void) {
    R0 = get_opponent_navi_stats_byte(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchPanelClaimStep_8102290 ── */
/* the handlers of off_81022A4 (typed functions, called directly) */
void claim_target_panel_and_step(BattleObject *object, AIAttackVars *attack);
void attack_move_step_update(BattleObject *obj, AIAttackVars *vars);
ExitDelayResult exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(BattleObject *r5,
                                                                                          u32 useAltExit,
                                                                                          AIAttackVars *attackVars);
/* Selectors of off_81022A4 (a byte offset; the ROM words, in order: 0x081022b1, 0x081022e5, 0x081097bb). */
enum {
    RUN_AI_ATTACK_CLAIM_TARGET_PANEL_AND_STEP_81022B0 = 0,
    RUN_AI_ATTACK_MOVE_STEP_UPDATE = 4,
    RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFTER_DELAY_81097BA = 8,
};

/* Run the current step of this AI attack: claim the target panel and step,
 * update the movement, or leave the attack state after a delay. */
static void run_claim_panel_attack(AIAttackVars *attack_vars, BattleObject *object) {
    /* The first byte of the attack variables is a byte offset into the step table. */
    u32 step_offset = attack_vars->AttackStep;

    switch (step_offset) {
    case RUN_AI_ATTACK_CLAIM_TARGET_PANEL_AND_STEP_81022B0:
        claim_target_panel_and_step(object, attack_vars);
        break;
    case RUN_AI_ATTACK_MOVE_STEP_UPDATE:
        attack_move_step_update(object, attack_vars);
        break;
    case RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFTER_DELAY_81097BA:
        exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(object, 0, attack_vars);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf70cb5d0) */
        break;
    }
}

/* aiAttack_dispatchPanelClaimStep_8102290(r5 = battle object, r6, r7 = AI attack vars); the output registers
 * are whatever the step handler leaves behind. */
Next aiAttack_dispatchPanelClaimStep_8102290(void) {
    u32 saved_r6 = R6;
    run_claim_panel_attack(G(AIAttackVars, R7), G(BattleObject, R5));
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_claimTargetPanelAndStep_81022B0 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
void attack_phase_out(BattleObject *object, AIAttackVars *attackVars);
void attack_move_step_update(BattleObject *obj, AIAttackVars *vars);

/* Reserve the panel that the attack's panel chooser picks and take the first step of the attack; without one, it ends. */
void claim_target_panel_and_step(BattleObject *object, AIAttackVars *attack) {
    if (object_can_move(object)) {
        AiPanelPosition panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback,
                                                       0, 0, object, attack);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            attack->TargetPanelX = panel.x;
            object->FuturePanelY = panel.y;
            attack->TargetPanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            attack_phase_out(object, attack);
            attack_move_step_update(object, attack);
            return;
        }
    }
    /* The object cannot move or no panel fits: leave the attack state. */
    attack->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

Next aiAttack_claimTargetPanelAndStep_81022B0(void) {
    claim_target_panel_and_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackMoveStepUpdate ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void spawn_illusion_pair(u32 variant, BattleObject *owner);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_collision_panels_to_current(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    ILLUSION_FRAMES_DIVISOR = 3, /* illusions appear after one and after two thirds of the move */
    MOVE_RESERVED_PANEL_FLAG = 0x40,
    NEXT_STEP_OFFSET = 4
};

/* One frame of an attack's move: go on by the speed, change panels half way, leave two illusions behind, and land on the
 * reserved panel when the step timer runs out. */
void attack_move_step_update(BattleObject *object, AIAttackVars *attack) {
    object->XCoord += object->XVelocity;
    object->YCoord += object->YVelocity;
    if (attack->StepTimer == attack->ChargeCycles) {
        update_object_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);
    }

    s32 framesLeft = attack->StepTimer;
    s32 moveFrames = attack->ScratchVarWord;
    if ((moveFrames + moveFrames) / ILLUSION_FRAMES_DIVISOR == framesLeft ||
        moveFrames / ILLUSION_FRAMES_DIVISOR == framesLeft) {
        spawn_illusion_pair(0, object);
    }

    framesLeft--;
    attack->StepTimer = framesLeft;
    if (framesLeft >= 0) {
        return;
    }
    object->PanelX = object->FuturePanelX;
    object->PanelY = object->FuturePanelY;
    remove_panel_reserve(object->PanelX, object->PanelY, (uintptr_t)object);
    set_coordinates_from_panels(object);
    set_collision_panels_to_current(object);
    clear_object_flags(MOVE_RESERVED_PANEL_FLAG, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    attack->AttackSucceeded = true;
    set_collision_region_object_setCollisionRegion(object, 1);
    attack->StepTimer = attack->AttackDuration;
    attack->StepAndInitFlag = attack->AttackStep + NEXT_STEP_OFFSET;
}

Next ai_attackMoveStepUpdate(void) {
    attack_move_step_update(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackPhaseOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_ai_attackPhaseOut(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_ai_attackPhaseOut(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

void set_slide_velocity_to_target(BattleObject *object, AIAttackVars *attack);
/* generated wrapper: aiAttack_setSlideVelocityToTarget_810990E calls its typed function set_slide_velocity_to_target directly (C values, no guest registers) */
static inline void call_aiAttack_setSlideVelocityToTarget_810990E(BattleObject *object, AIAttackVars *attack) {
    set_slide_velocity_to_target(object, attack);
}

/* ai_attackPhaseOut: 08102366-081023A0 THUMB, bn6f asm31.s:171408
 *   inputs:  r5 (object) r7 (attack vars) lr
 *   outputs: -
 *   clobbers: nz c v r0 r1 r2 r3 lr
 *   preserved: - */

enum {
    PANEL_REACH = 1,                        /* panels away that still count as near the target */
    PANEL_REACH_SPAN = 2 * PANEL_REACH + 1, /* number of panel offsets within reach on one axis */
    PHASE_OUT_STEP_ADVANCE = 4              /* added to the attack step to give the new step value */
};

/* True when the target panel is at most one panel away from the object's panel
 * on this axis. */
static bool panel_within_reach(u32 targetPanel, u32 panel) {
    s32 delta = targetPanel - panel + PANEL_REACH;
    return delta >= 0 && delta < PANEL_REACH_SPAN;
}

void attack_phase_out(BattleObject *object, AIAttackVars *attackVars) {
    /* Halve the scratch value while the object is near the target panel. */
    if (panel_within_reach(attackVars->TargetPanelX, object->PanelX) &&
        panel_within_reach(attackVars->TargetPanelY, object->PanelY)) {
        u32 scratch = attackVars->ScratchVarWord;
        attackVars->ScratchVarWord = scratch >> 1;
    }

    /* The object cannot slide during this phase. */
    call_object_setFlag1_ai_attackPhaseOut(OBJECT_FLAGS_CANNOT_SLIDE, object);

    /* Set the new step value from the attack step. */
    attackVars->StepAndInitFlag = attackVars->AttackStep + PHASE_OUT_STEP_ADVANCE;

    call_object_clearCollisionRegion_ai_attackPhaseOut(object);
    call_aiAttack_setSlideVelocityToTarget_810990E(object, attackVars);
}

/* ai_attackPhaseOut(r5 = object, r7 = attack vars) */
Next ai_attackPhaseOut(void) {
    attack_phase_out(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementSubStep_81023A0 ── */
/* the handlers of off_81023B4 (typed functions, called directly) */
AttackWindupResult_aiAttack_windupAndCollectTargetPanels_81023C0 windup_and_collect_target_panels(
    BattleObject *obj, AIAttackVars *vars, u32 previous_collision_address);
void battlesweep_alternating_step(AIAttackVars *vars, u32 sound_arg, BattleObject *attacker);
void tick_attack_step_timer_ai_attackStepWaitByIndex(BattleObject *battleObj, AIAttackVars *attackVars);
/* Selectors of off_81023B4 (a byte offset; the ROM words, in order: 0x081023c1, 0x08102429, 0x08102489). */
enum {
    RUN_AI_ATTACK_WINDUP_AND_COLLECT_TARGET_PANELS_81023C0 = 0,
    RUN_AI_ATTACK_BATTLESWEEP_ALTERNATING_STEP_8102428 = 4,
    RUN_AI_ATTACK_STEP_WAIT_BY_INDEX = 8,
};

static u32 dispatch_attack_step_substep(AIAttackVars *attackVars, BattleObject *obj) {
    u8 substepOffset = attackVars->AttackStep;

    switch (substepOffset) {
    case RUN_AI_ATTACK_WINDUP_AND_COLLECT_TARGET_PANELS_81023C0:
        return windup_and_collect_target_panels(obj, attackVars, 0).object;
    case RUN_AI_ATTACK_BATTLESWEEP_ALTERNATING_STEP_8102428:
        battlesweep_alternating_step(attackVars, 0, obj);
        return (uintptr_t)obj;
    case RUN_AI_ATTACK_STEP_WAIT_BY_INDEX:
        tick_attack_step_timer_ai_attackStepWaitByIndex(obj, attackVars);
        return (uintptr_t)obj;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        return (uintptr_t)obj;
    }
}

/* aiAttack_dispatchHitElementSubStep_81023A0(r7 = AI attack vars) */
Next aiAttack_dispatchHitElementSubStep_81023A0(void) {
    u32 saved_r4 = R4;
    R5 = dispatch_attack_step_substep(G(AIAttackVars, R7), G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupAndCollectTargetPanels_81023C0 ── */
u32 collect_filtered_panels_object_collectFilteredPanels(BattleObject *target, const u8 *excluded, u8 *destination,
                                                         u32 request, BattleObject *object);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    PANEL_LISTS_OFFSET = 0x34, /* where the panel lists start in the attack vars */
    PANEL_LIST_COUNT = 2,
    PANEL_LIST_SIZE_aiAttack_windupAndCollectTargetPanels_81023C0 = 8,
    WAIT_ANIM_ATTACK_DURATION = 9, /* attack duration that winds up with the wait animation */
    COLLECT_PANELS_ANIM = 0x0C,    /* animation: windup over, target panels collected */
    WINDUP_COUNTER_TIME_aiAttack_windupAndCollectTargetPanels_81023C0 = 8 /* counter time set when the windup ends */
};

/* Attack vars, layout as this function uses it: two panel lists, selected by the scratch var. */
typedef struct {
    u8 pad_00[PANEL_LISTS_OFFSET];
    u8 PanelLists[PANEL_LIST_COUNT][PANEL_LIST_SIZE_aiAttack_windupAndCollectTargetPanels_81023C0];
} WindupPanelLists;

/* Windup for one AI attack step. Returns the value left by the duration check or the counter setup,
 * the collision data address (unchanged while still winding up) and the attacking object. */
AttackWindupResult_aiAttack_windupAndCollectTargetPanels_81023C0 windup_and_collect_target_panels(
    BattleObject *obj, AIAttackVars *vars, u32 previous_collision_address) {
    /* First step of the attack: start the windup animation and load the step timer. */
    if (vars->StepInitialized == 0) {
        obj->CurAnim = CUR_ANIM_DELAY;
        vars->StepTimer = vars->AttackDuration;
        vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* This difference is also handed back to the caller while the windup is still running. */
    u32 duration_difference = vars->AttackDuration - WAIT_ANIM_ATTACK_DURATION;
    if (duration_difference == 0) {
        obj->CurAnim = CUR_ANIM_WAIT;
    }

    /* Count down the step timer. Keep going only once it reaches zero or below. */
    s32 step_timer = vars->StepTimer - 1;
    vars->StepTimer = step_timer;
    if (step_timer > 0) {
        return (AttackWindupResult_aiAttack_windupAndCollectTargetPanels_81023C0){
            duration_difference, previous_collision_address, (uintptr_t)obj};
    }

    /* Timer expired: switch to the collect animation and reload the counters. */
    obj->CurAnimAndCurAnimCopy = COLLECT_PANELS_ANIM;
    vars->ChargeCycles = vars->SubStepIndex;
    vars->StepTimer = vars->AttackBoost2;

    /* Clear the scratch state. */
    vars->ScratchVarWord = 0;
    vars->AiAttackParamWord = 0;
    vars->PanelParamFlags2 = 0;
    vars->ScratchPointerOrPanel = 0;
    vars->Unk_40 = 0;

    /* Collect target panels: one list filters the choice, the other receives the picked panels. */
    BattleObject *target_object = vars->TargetObjectPtr;
    WindupPanelLists *lists = (WindupPanelLists *)vars;
    u8 *filter_list = lists->PanelLists[vars->ScratchVarWord ^ 1];
    u8 *picked_list = lists->PanelLists[vars->ScratchVarWord];
    collect_filtered_panels_object_collectFilteredPanels(target_object, filter_list, picked_list, vars->TimerOrCycles,
                                                         obj);

    CounterResult counter = set_counter_time(WINDUP_COUNTER_TIME_aiAttack_windupAndCollectTargetPanels_81023C0, obj, 0);

    /* Move on to the next attack step. */
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;

    return (AttackWindupResult_aiAttack_windupAndCollectTargetPanels_81023C0){
        counter.actor_type_or_mask, counter.collision_address, (uintptr_t)obj};
}

Next aiAttack_windupAndCollectTargetPanels_81023C0(void) {
    AttackWindupResult_aiAttack_windupAndCollectTargetPanels_81023C0 result =
        windup_and_collect_target_panels(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R5 = result.object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_battlesweepAlternatingStep_8102428 ── */
/* aiAttack_battlesweepAlternatingStep_8102428: battlesweep AI step.
 * Counts down the step timer. While it stays >= 0, only the current panel list is
 * re-highlighted. When it runs out, the timer reloads from AttackBoost2, the sweep
 * attacks the current list, the list index flips, and the new list is refilled.
 * The charge countdown then ends the sweep by moving on to the next attack step. */

enum { PANEL_LIST_WORDS_aiAttack_battlesweepAlternatingStep_8102428 = 2 };

/* One zero-terminated list of panel bytes, cleared word by word; layout as this function uses it. */
typedef struct {
    u32 words[PANEL_LIST_WORDS_aiAttack_battlesweepAlternatingStep_8102428];
} BattlesweepPanelList;

void battlesweep_hit_panels(const u8 *panels, u32 soundArg, BattleObject *attacker, AIAttackVars *attackVars);
u32 collect_filtered_panels_object_collectFilteredPanels(BattleObject *target, const u8 *excluded, u8 *destination,
                                                         u32 request, BattleObject *object);
highlight_result highlight_panel_list(const u8 *panels, u32 untouchedValue);

void battlesweep_alternating_step(AIAttackVars *vars, u32 sound_arg, BattleObject *attacker) {
    /* The two panel lists the sweep alternates between, selected by ScratchVarWord. */
    BattlesweepPanelList *lists = (BattlesweepPanelList *)&vars->AiAttackParam;

    s32 step_left = vars->StepTimer - 1;
    vars->StepTimer = step_left;

    if (step_left >= 0) {
        /* Timer still running: just highlight the current panel list. */
        highlight_panel_list((const u8 *)lists[vars->ScratchVarWord].words, 0);
        return;
    }

    /* Timer expired: reload it from AttackBoost2 and run this step's attack. */
    vars->StepTimer = vars->AttackBoost2;

    battlesweep_hit_panels((const u8 *)lists[vars->ScratchVarWord].words, sound_arg, attacker, vars);

    /* Flip the list index. */
    u32 index_before = vars->ScratchVarWord;
    u32 index_after = index_before ^ 1;
    vars->ScratchVarWord = index_after;

    BattleObject *target = vars->TargetObjectPtr;
    BattlesweepPanelList *old_list = &lists[index_before];
    BattlesweepPanelList *new_list = &lists[index_after];

    /* Clear the list that is about to be refilled. */
    new_list->words[0] = 0;
    new_list->words[1] = 0;

    /* Refill it, using the list just attacked as the filter. */
    collect_filtered_panels_object_collectFilteredPanels(target, (u8 *)old_list->words, (u8 *)new_list->words,
                                                         vars->TimerOrCycles, attacker);

    /* Charge countdown: when it reaches zero, the sweep is over. */
    s32 charge_left = vars->ChargeCycles - 1;
    vars->ChargeCycles = charge_left;
    if (charge_left <= 0) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
}

Next aiAttack_battlesweepAlternatingStep_8102428(void) {
    u32 saved_r4 = R4, attacker = R5, saved_r6 = R6, attack_vars = R7;
    battlesweep_alternating_step(G(AIAttackVars, attack_vars), R2, G(BattleObject, attacker));
    R4 = saved_r4;
    R5 = attacker;
    R6 = saved_r6;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWaitByIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
/* generated wrapper: object_exitAttackState calls its typed function exit_attack_state_object_exitAttackState directly (C values, no guest registers) */
static inline void call_object_exitAttackState_ai_attackStepWaitByIndex(BattleObject *battle_object) {
    exit_attack_state_object_exitAttackState(battle_object);
}

/* Count down an attack step's timer. When the attack element is first entered (0),
 * reset the animation and load the timer from the step index, then mark the element
 * as active. When the timer runs out, leave the attack state. */
void tick_attack_step_timer_ai_attackStepWaitByIndex(BattleObject *battleObj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        battleObj->CurAnim = 0;
        attackVars->StepTimer = attackVars->AttackStepIndex;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Decrement the 16-bit timer. The step keeps running while the result is > 0. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    /* The exit call only uses the battle object. */
    call_object_exitAttackState_ai_attackStepWaitByIndex(battleObj);
}

/* ai_attackStepWaitByIndex(r5 = battle object, r7 = attack vars) */
Next ai_attackStepWaitByIndex(void) {
    tick_attack_step_timer_ai_attackStepWaitByIndex(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementStep_81024AA ── */
void advance_attack_step_sub_81024CC(BattleObject *battle_object, AIAttackVars *ai_vars);
void attack_step_wait_then_hit(BattleObject *battleObj, AIAttackVars *attackVars);
void step_spawn_pair_then_advance(u32 r3, BattleObject *battleObject, AIAttackVars *attackVars);
ExitAttackResult tick_attack_step_sub_8102544(BattleObject *object, AIAttackVars *attack_vars);

/* Byte offsets into the step handler table, as held in AttackStep. */
enum {
    STEP_PLAY_ANIMATION = 0x0,
    STEP_WAIT_THEN_HIT = 0x4,
    STEP_SPAWN_PAIR = 0x8,
    STEP_WAIT_THEN_EXIT = 0xC,
};

/* Run the current step of a hit-element attack. AttackStep holds the byte offset of the
 * step in the handler table. The handler's code address is stored through handlerAddress
 * before the step runs, so a step that does not overwrite it leaves it there. */
static ExitAttackResult dispatch_attack_step_aiAttack_dispatchHitElementStep_81024AA(BattleObject *battleObject,
                                                                                     AIAttackVars *attackVars,
                                                                                     u32 spawnParam,
                                                                                     u32 *handlerAddress) {
    u32 stepOffset = attackVars->AttackStep;

    *handlerAddress = off_81024BC[stepOffset / sizeof(*off_81024BC)];

    switch (stepOffset) {
    case STEP_PLAY_ANIMATION:
        advance_attack_step_sub_81024CC(battleObject, attackVars);
        break;
    case STEP_WAIT_THEN_HIT:
        attack_step_wait_then_hit(battleObject, attackVars);
        break;
    case STEP_SPAWN_PAIR:
        step_spawn_pair_then_advance(spawnParam, battleObject, attackVars);
        break;
    case STEP_WAIT_THEN_EXIT:
        return tick_attack_step_sub_8102544(battleObject, attackVars);
    default: /* past the end of the table: out of domain */
        break;
    }
    return ATTACK_GOES_ON;
}

/* aiAttack_dispatchHitElementStep_81024AA(r5 = battle object, r7 = AI attack vars). */
Next aiAttack_dispatchHitElementStep_81024AA(void) {
    ExitAttackResult result =
        dispatch_attack_step_aiAttack_dispatchHitElementStep_81024AA(G(BattleObject, R5), G(AIAttackVars, R7), R3, &R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_playAnim8ThenSetStep4_81024CC ── */
/* Advances the attack's step timer. On the first step (StepInitialized still 0),
 * load the timer from AttackBoost2, play the ready animation, and set StepInitialized
 * to AI_STEP_INITIALIZED. Then count the timer down. Once it reaches zero or
 * below, set AttackStep to AI_ATTACK_STEP_START. */
void advance_attack_step_sub_81024CC(BattleObject *battle_object, AIAttackVars *ai_vars) {
    if (ai_vars->StepInitialized == 0) {
        ai_vars->StepTimer = ai_vars->AttackBoost2;
        battle_object->CurAnim = CUR_ANIM_READY;
        ai_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* The comparison uses the 32-bit result before it is truncated to 16 bits. */
    s32 step_timer = ai_vars->StepTimer - 1;
    ai_vars->StepTimer = step_timer;
    if (step_timer <= 0) {
        /* The original stores 16 bits at AttackStep, so the high byte also lands in
         * StepInitialized. Write both bytes in the same order (low, then high). */
        ai_vars->AttackStep = AI_ATTACK_STEP_START & 0xFF;
        ai_vars->StepInitialized = AI_ATTACK_STEP_START >> 8;
    }
}

/* aiAttack_playAnim8ThenSetStep4_81024CC(battle object, AI attack vars); no results, flags clobbered */
Next aiAttack_playAnim8ThenSetStep4_81024CC(void) {
    advance_attack_step_sub_81024CC(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWaitThenHit ── */
/* ai_attackStepWaitThenHit (0x081024EE).
 * On the first step (StepInitialized == 0), load the step timer from TimerOrCycles, set the
 * battle object's animation to the follow-up animation, and mark the step as started.
 * Then count the step timer down. When it reaches zero or below, set AttackStep to the
 * strike step. */
void attack_step_wait_then_hit(BattleObject *battleObj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = attackVars->TimerOrCycles;
        battleObj->CurAnim = CUR_ANIM_NEXT_STEP;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Signed result, so a timer of 0 becomes -1 and is treated as expired. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining <= 0) {
        /* The original stores 16 bits here: AttackStep gets the strike step and the
         * next byte, StepInitialized, is cleared to 0. */
        attackVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
        attackVars->StepInitialized = 0;
    }
}

/* Thin adapter: passes the battle object and the attack vars in. */
Next ai_attackStepWaitThenHit(void) {
    attack_step_wait_then_hit(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepSpawnPairThenAdvance_8102510 ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void spawn_attack_pair(u32 spawnParam, BattleObject *attacker, AIAttackVars *attackVars);

enum {
    ATTACK_COUNTER_TIME_FRAMES = 0x10, /* counter time set when the attack starts */
    ATTACK_STEP_LAST_TIMER = 0xE       /* the step ends once the timer passes this */
};

/* Attack step: on the first call (StepInitialized == 0) start the attack timer and set the
 * battle object to animation 9. When the timer reaches 3, spawn the attack pair. Then
 * advance the timer, and once it exceeds 14 move the attack on to step 0xC.
 * spawnParam is handed to the spawn; setting the counter time replaces it, and also
 * reports the actor type or battle effect mask through counterActorMask. */
static void run_spawn_pair_step(u32 *spawnParam, u32 *counterActorMask, BattleObject *battleObject,
                                AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = 0;
        CounterResult counter = set_counter_time(ATTACK_COUNTER_TIME_FRAMES, battleObject, *spawnParam);
        *counterActorMask = counter.actor_type_or_mask;
        *spawnParam = counter.collision_address;
        battleObject->CurAnim = CUR_ANIM_WINDUP;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    if (attackVars->StepTimer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        spawn_attack_pair(*spawnParam, battleObject, attackVars);
    }

    /* Compare the unwrapped sum, as the original does before the halfword store */
    u32 timer = attackVars->StepTimer + 1;
    attackVars->StepTimer = timer;
    if (timer > ATTACK_STEP_LAST_TIMER) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }
}

void step_spawn_pair_then_advance(u32 spawnParam, BattleObject *battleObject, AIAttackVars *attackVars) {
    u32 counterActorMask = 0;
    run_spawn_pair_step(&spawnParam, &counterActorMask, battleObject, attackVars);
}

/* aiAttack_stepSpawnPairThenAdvance_8102510: r3 = spawn arg, r5 = battle object, r7 = attack vars */
Next aiAttack_stepSpawnPairThenAdvance_8102510(void) {
    u32 savedR4 = R4, savedR6 = R6;
    run_spawn_pair_step(&R3, &R1, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitThenExitAttack_8102544 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Tick the attack step timer for aiAttack_waitThenExitAttack_8102544 (08102544).
 * On the first tick of an attack (element unset), start the step timer from the
 * step index and mark the attack element as 4. Then count the timer down; once it
 * has run out (remaining value <= 0), leave the attack state. */
ExitAttackResult tick_attack_step_sub_8102544(BattleObject *object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepTimer = attack_vars->AttackStepIndex;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    if (remaining > 0) {
        return ATTACK_GOES_ON;
    }

    return exit_attack_state_object_exitAttackState(object);
}

Next aiAttack_waitThenExitAttack_8102544(void) {
    ExitAttackResult result = tick_attack_step_sub_8102544(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchDifficultyAttackHandler ── */
/* ai_dispatchDifficultyAttackHandler: 08102562-08102588 THUMB
 * Picks one of four attack handlers by AI difficulty tier and calls it.
 * The table off_8102578 holds the handlers' code addresses, one per tier.
 */

void dispatch_attack_step_aiAttack_dispatchHitElementHandler_8102588(u32 spawnY, u32 spawnZ, u32 callerWord,
                                                                     BattleObject *object, AIAttackVars *attackVars);
void dispatch_attack_by_element_ai_dispatchAttackByElement(BattleObject *attacker, AIAttackVars *attack_vars,
                                                           u32 spawn_arg2, u32 spawn_arg3, u32 *handler_value);
void dispatch_delayed_element(BattleObject *battle_object, AIAttackVars *attack_vars, u32 y_or_sound_param,
                              u32 z_or_collision_address, u32 spawn_params);
void run_attack_state_handler_aiAttack_runStateHandlerByIndex_8102896(AIAttackVars *attackVars, BattleObject *attacker,
                                                                      u32 effectArg);

/* Byte offsets into the handler table, one per difficulty tier. */
enum { HANDLER_HIT_ELEMENT = 0, HANDLER_ATTACK_BY_ELEMENT = 4, HANDLER_DELAYED_ELEMENT = 8, HANDLER_STATE_STEP = 12 };

/* Byte offset into the handler table for this AI's difficulty tier. */
static u32 difficulty_tier_offset(AIAttackVars *attackVars) {
    return attackVars->AttackVariant << 2;
}

/* Handler code address for a given table offset. */
static u32 difficulty_handler_address(u32 tierOffset) {
    return off_8102578[tierOffset / sizeof(*off_8102578)];
}

/* Runs the attack handler of this AI's difficulty tier. */
static void dispatch_difficulty_attack(BattleObject *attacker, AIAttackVars *attackVars, u32 spawnY, u32 spawnZ,
                                       u32 spawnParams) {
    u32 tierOffset = difficulty_tier_offset(attackVars);
    u32 handlerAddress = difficulty_handler_address(tierOffset);

    switch (tierOffset) {
    case HANDLER_HIT_ELEMENT:
        dispatch_attack_step_aiAttack_dispatchHitElementHandler_8102588(spawnY, spawnZ, spawnParams, attacker,
                                                                        attackVars);
        break;
    case HANDLER_ATTACK_BY_ELEMENT:
        dispatch_attack_by_element_ai_dispatchAttackByElement(attacker, attackVars, spawnY, spawnZ, &handlerAddress);
        break;
    case HANDLER_DELAYED_ELEMENT:
        dispatch_delayed_element(attacker, attackVars, spawnY, spawnZ, spawnParams);
        break;
    case HANDLER_STATE_STEP:
        run_attack_state_handler_aiAttack_runStateHandlerByIndex_8102896(attackVars, attacker, spawnZ);
        break;
    default:
        /* the table has only four tiers */
        break;
    }
}

/* Dispatch entry point: tier lookup, handler call, then return to the caller. */
Next ai_dispatchDifficultyAttackHandler(void) {
    u32 object = R5;
    dispatch_difficulty_attack(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3, R4);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementHandler_8102588 ── */
/* Attack steps, as byte offsets into the handler table off_810259C. */
enum { STEP_SPAWN_TEMP_ATTACK = 0, STEP_SPAWN_OBJECT_3C = 4, STEP_DESPAWN = 8 };

SpawnThenWaitResult spawn_attack_then_wait(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *battle_obj,
                                           AIAttackVars *attack_vars, u32 caller_word);
AttackStepResult_ai_attackStepSpawnObject3C attack_step_spawn_object_3c(BattleObject *obj, AIAttackVars *vars);
AttackDespawnStep step_attack_despawn(BattleObject *object, u32 priorScratch, AIAttackVars *attackVars);

/* Runs the attack step selected by the attack's attack step byte.
 * The handler's table entry is also handed on to the steps that read it. */
void dispatch_attack_step_aiAttack_dispatchHitElementHandler_8102588(u32 spawnY, u32 spawnZ, u32 callerWord,
                                                                     BattleObject *object, AIAttackVars *attackVars) {
    u32 step = attackVars->AttackStep;
    u32 handler = off_810259C[step / sizeof(*off_810259C)];

    switch (step) {
    case STEP_SPAWN_TEMP_ATTACK:
        spawn_attack_then_wait(handler, spawnY, spawnZ, object, attackVars, callerWord);
        break;
    case STEP_SPAWN_OBJECT_3C:
        attack_step_spawn_object_3c(object, attackVars);
        break;
    case STEP_DESPAWN:
        step_attack_despawn(object, handler, attackVars);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* aiAttack_dispatchHitElementHandler_8102588: 08102588-081025A8 THUMB
 *   inputs:  nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   clobbers (unused by callers): -
 *   preserved: - */
Next aiAttack_dispatchHitElementHandler_8102588(void) {
    dispatch_attack_step_aiAttack_dispatchHitElementHandler_8102588(R2, R3, R4, G(BattleObject, R5),
                                                                    G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnTempAttackObjectThenWait_81025A8 ── */
/* Typed helpers for aiAttack_spawnTempAttackObjectThenWait_81025A8 */

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);

enum {
    TEMP_ATTACK_SPAWN_PARAMS = 0x30 /* parameter word of the spawned attack object */
};

/* One frame of the attack script. While StepInitialized is clear, start the attack:
 * switch animation, load the step timer from the scratch variable and spawn the
 * attack object. Otherwise count the step timer down and flag the attack step
 * when it runs out. */
SpawnThenWaitResult spawn_attack_then_wait(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *battle_obj,
                                           AIAttackVars *attack_vars, u32 caller_word) {
    SpawnThenWaitResult result;
    result.caller_word = caller_word;

    if (attack_vars->StepInitialized == 0) {
        /* Start the attack. */
        battle_obj->CurAnim = CUR_ANIM_PANEL_MOVE;
        u32 scratch = attack_vars->ScratchVarWord;
        attack_vars->StepTimer = scratch;

        /* Spawn the attack object; its pointer is kept in the AI data. */
        AIData *ai_data = battle_obj->AIDataPtr;
        result.spawn = spawn_temp_attack(spawn_x, spawn_y, spawn_z, TEMP_ATTACK_SPAWN_PARAMS, battle_obj,
                                         (u32 *)&ai_data->TempAttackObjectPtr, scratch);

        /* Mark the attack as running. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        result.value = AI_STEP_INITIALIZED;
    } else {
        /* Attack in progress: count the step timer down. */
        u32 timer = attack_vars->StepTimer;
        u32 next = timer - 1;
        attack_vars->StepTimer = next;

        /* Nothing was spawned: the first two spawn coordinates pass through unchanged,
         * and the carry is that of the countdown (no borrow while the timer was not 0). */
        result.spawn = (SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30){NULL, spawn_x, spawn_y, next, timer != 0};

        if ((s32)next > 0) {
            result.value = next;
        } else {
            /* Timer expired: flag the attack step. */
            attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
            result.value = AI_ATTACK_STEP_START;
        }
    }
    return result;
}

Next aiAttack_spawnTempAttackObjectThenWait_81025A8(void) {
    SpawnThenWaitResult res = spawn_attack_then_wait(R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7), R4);
    R4 = res.caller_word; /* the spawn can leave its parameter word here */
    SET_FLAGS_NZ(R0 = res.value);
    cpu.c = res.spawn.c_flag;
    cpu.v = 0; /* neither the spawn nor the countdown can overflow */
    RETURN_TO_CALLER();
}

/* ── ai_attackStepSpawnObject3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_set_object_anim(BattleObject *object, u32 anim);
/* generated wrapper: battle_setObjectAnim calls its typed function battle_set_object_anim directly (C values, no guest registers) */
static inline void call_battle_setObjectAnim_ai_attackStepSpawnObject3C(BattleObject *object, u32 anim) {
    battle_set_object_anim(object, anim);
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
typedef struct {
    bool c;
    bool v;
} call_object_setCounterTime_result_ai_attackStepSpawnObject3C;
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline call_object_setCounterTime_result_ai_attackStepSpawnObject3C
call_object_setCounterTime_ai_attackStepSpawnObject3C(u32 value, BattleObject *obj) {
    CounterResult result = set_counter_time(value, obj, 0);
    return (call_object_setCounterTime_result_ai_attackStepSpawnObject3C){
        (u32)result.flag_lhs >= (u32)result.flag_rhs,
        ((((u32)result.flag_lhs ^ (u32)result.flag_rhs) &
          ((u32)result.flag_lhs ^ ((u32)result.flag_lhs - (u32)result.flag_rhs))) >>
         31) != 0};
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_ai_attackStepSpawnObject3C(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackStepSpawnObject3C(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SpawnOnPanelResult spawn_object3C_on_panel(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                           BattleObject *parent, u32 damage);
/* generated wrapper: battle_spawnObject3COnPanel calls its typed function spawn_object3C_on_panel directly (C values, no guest registers) */
static inline void call_battle_spawnObject3COnPanel_ai_attackStepSpawnObject3C(u32 panelX, u32 panelY, u32 element,
                                                                               u32 spawnZ, u32 spawnParams,
                                                                               BattleObject *parent, u32 damage) {
    spawn_object3C_on_panel(panelX, panelY, element, spawnZ, spawnParams, parent, damage);
}

/* ai_attackStepSpawnObject3C: 081025DA-08102636
 * One step of an AI attack. On the first step (StepInitialized == 0) it starts the
 * attack object's animation and the counter time. On later steps it advances StepTimer.
 * At timer 5 it shakes the camera and spawns the attack object on the panel in front.
 * When the timer reaches its end it moves the attack on to the next step. */

enum {
    COUNTER_TIME_FRAMES_ai_attackStepSpawnObject3C = 0x10,
    SHAKE_DURATION_FRAMES_ai_attackStepSpawnObject3C = 0x14,
    SPAWN_HEIGHT_Z = 0x180000,
    ATTACK_STEP_END_TIMER = 0x12,
    /* values handed back to the caller by the start and end of the step */
    STEP_STARTED_RESULT = 4,
    STEP_FINISHED_RESULT = 8
};

/* compare operands that produce a given carry / overflow pair */
#define CMP_SIGNED_MIN       0x80000000u
#define CMP_ABOVE_SIGNED_MIN 0x80000001u

static CmpOperands_ai_attackStepSpawnObject3C flags_nz_clear(bool carry, bool overflow) {
    if (carry) {
        return overflow ? (CmpOperands_ai_attackStepSpawnObject3C){CMP_SIGNED_MIN, 1}
                        : (CmpOperands_ai_attackStepSpawnObject3C){1, 0};
    }
    return (CmpOperands_ai_attackStepSpawnObject3C){0, CMP_ABOVE_SIGNED_MIN};
}

AttackStepResult_ai_attackStepSpawnObject3C attack_step_spawn_object_3c(BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        /* First step: start the attack object's animation and the counter time. */
        obj->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;
        vars->StepTimer = 0;

        BattleObject *attackObj = obj->AIDataPtr->TempAttackObjectPtr;
        call_battle_setObjectAnim_ai_attackStepSpawnObject3C(attackObj, 1);
        call_object_setCounterTime_result_ai_attackStepSpawnObject3C counter =
            call_object_setCounterTime_ai_attackStepSpawnObject3C(COUNTER_TIME_FRAMES_ai_attackStepSpawnObject3C, obj);

        vars->StepInitialized = AI_STEP_INITIALIZED;
        return (AttackStepResult_ai_attackStepSpawnObject3C){STEP_STARTED_RESULT, flags_nz_clear(counter.c, counter.v)};
    }

    /* Later steps: at timer 5, shake the camera and spawn the attack object in front. */
    if (vars->StepTimer == AI_ATTACK_STEP_TIMER_SETTLE_DELAY) {
        call_camera_initShakeEffect_80302a8_ai_attackStepSpawnObject3C(
            1, SHAKE_DURATION_FRAMES_ai_attackStepSpawnObject3C);
        u32 facing = call_object_getFrontDirection_ai_attackStepSpawnObject3C(obj);
        u32 spawnX = facing + obj->PanelX;
        u32 spawnY = obj->PanelY;
        u32 spawnParams = vars->BoostTimerAndStepIndexes;
        u32 damage = vars->DamageAndExtraDamage;
        call_battle_spawnObject3COnPanel_ai_attackStepSpawnObject3C(spawnX, spawnY, 0, SPAWN_HEIGHT_Z, spawnParams, obj,
                                                                    damage);
    }

    /* Advance the timer. The original reloads it here, after any spawn. */
    u32 bumped = vars->StepTimer + 1;
    vars->StepTimer = bumped;

    if (bumped == ATTACK_STEP_END_TIMER) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return (AttackStepResult_ai_attackStepSpawnObject3C){STEP_FINISHED_RESULT, flags_nz_clear(true, false)};
    }
    return (AttackStepResult_ai_attackStepSpawnObject3C){
        bumped, (CmpOperands_ai_attackStepSpawnObject3C){bumped, ATTACK_STEP_END_TIMER}};
}

Next ai_attackStepSpawnObject3C(void) {
    /* The original pops r4, r6 and r7 back to their entry values. The wrappers do not,
     * so save them here and write them back before returning. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    AttackStepResult_ai_attackStepSpawnObject3C res =
        attack_step_spawn_object_3c(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackDespawnAndExit ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* What one step of the despawn state leaves for its caller. */

/* Attack step: wait AiAttackParam frames, then drop the link to the temporary
 * attack object and leave the attack state. */
AttackDespawnStep step_attack_despawn(BattleObject *object, u32 priorScratch, AIAttackVars *attackVars) {
    /* first frame: start the countdown (StepInitialized doubles as the "started" marker) */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = attackVars->AiAttackParamWord;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    u32 timer = attackVars->StepTimer;
    u32 timeLeft = timer - 1;
    attackVars->StepTimer = timeLeft;

    if ((s32)timeLeft >= 0) {
        /* still waiting: flags are those of the countdown's subtraction;
         * the scratch value is unchanged and an all-ones keep mask preserves the rest */
        return (AttackDespawnStep){
            .value = timeLeft,
            .leftovers = {priorScratch, 0, -1, 0, 0},
            .flagLhs = timer,
            .flagRhs = -1,
        };
    }

    object->RelatedObject1Ptr = NULL;
    AIData *aiData = object->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;
    object->CurAnim = 0;

    ExitAttackResult exitResult = exit_attack_state_object_exitAttackState(object);
    return (AttackDespawnStep){
        .value = 0,
        .leftovers = exitResult,
        .flagLhs = 0u - exitResult.carry,
        .flagRhs = exitResult.carry,
    };
}

/* ai_attackDespawnAndExit(r5 = battle object, r7 = attack vars) */
Next ai_attackDespawnAndExit(void) {
    AttackDespawnStep result = step_attack_despawn(G(BattleObject, R5), R1, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackByElement ── */
/* ai_dispatchAttackByElement: 08102660 (bn6f asm31.s:171886)
 * Runs the attack routine that matches the attack's attack step.
 * The element is a byte offset into the handler table (no scaling). */

u32 sword_area_highlight_step(BattleObject *object, AIAttackVars *attack, u32 lastPanelY);
void update_front_panel_strike(BattleObject *attacker, AIAttackVars *attackVars, u32 spawnArg1, u32 spawnArg2,
                               u32 spawnArg3);
void tick_attack_timer_then_exit(BattleObject *object, AIAttackVars *attack);

/* Byte offsets of the handlers in the table. */
enum { ATTACK_SWORD_AREA = 0, ATTACK_FRONT_PANEL_STRIKE = 4, ATTACK_TIMER_THEN_EXIT = 8 };

/* handler_value starts as the chosen handler's table entry, which the handler receives.
 * The sword attack replaces it with its result; the other attacks leave their own value there. */
void dispatch_attack_by_element_ai_dispatchAttackByElement(BattleObject *attacker, AIAttackVars *attack_vars,
                                                           u32 spawn_arg2, u32 spawn_arg3, u32 *handler_value) {
    u32 element = attack_vars->AttackStep;
    u32 handler_address = off_8102674[element / sizeof(*off_8102674)];

    *handler_value = handler_address;
    switch (element) {
    case ATTACK_SWORD_AREA:
        *handler_value = sword_area_highlight_step(attacker, attack_vars, handler_address);
        break;
    case ATTACK_FRONT_PANEL_STRIKE:
        update_front_panel_strike(attacker, attack_vars, handler_address, spawn_arg2, spawn_arg3);
        break;
    case ATTACK_TIMER_THEN_EXIT:
        tick_attack_timer_then_exit(attacker, attack_vars);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

Next ai_dispatchAttackByElement(void) {
    u32 saved_r4 = R4;
    dispatch_attack_by_element_ai_dispatchAttackByElement(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3, &R1);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_swordAreaHighlightStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_swordAreaHighlightStep(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battle_swordAreaHighlightStep(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

enum { SWORD_AREA_COLUMNS = 2 };

u32 sword_area_highlight_step(BattleObject *object, AIAttackVars *attack, u32 lastPanelY) {
    /* Start the warning timer on the first frame. */
    if (attack->StepInitialized == 0) {
        attack->StepTimer = attack->AttackBoost2;
        attack->StepInitialized = AI_STEP_INITIALIZED;
        return lastPanelY;
    }

    /* Flash the two columns ahead for two frames out of every four. */
    if (attack->StepTimer & AI_ATTACK_STEP_TIMER_START_STEP) {
        u32 direction = call_object_getFrontDirection_battle_swordAreaHighlightStep(object);
        u32 x = object->PanelX;
        u32 y = object->PanelY;

        for (int column = 0; column < SWORD_AREA_COLUMNS; column++) {
            x += direction;
            call_object_highlightPanel_battle_swordAreaHighlightStep(x, y);
            call_object_highlightPanel_battle_swordAreaHighlightStep(x, y - 1);
            call_object_highlightPanel_battle_swordAreaHighlightStep(x, y + 1);
        }
        lastPanelY = y + 1;
    }

    /* Advance the attack when the warning expires. */
    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    }

    return lastPanelY;
}

Next battle_swordAreaHighlightStep(void) {
    sword_area_highlight_step(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackFrontPanelStrike ── */
enum {
    TEMP_ATTACK_PARAMS = 0xE03,
    COUNTER_WINDOW_FRAMES_ai_attackFrontPanelStrike = 16,
    ATTACK_WINDUP_SOUND_ai_attackFrontPanelStrike = 0xCE,
    STRIKE_REGION_PARAMS = 0x0705FF11, /* four packed bytes of the collision region */
    STRIKE_REGION_COLORS = 3,
    IMPACT_EFFECT_HEIGHT_PIXELS = 16,
    IMPACT_EFFECT_VARIANT = 0x400, /* the object's flip is added to this */
    IMPACT_EFFECT_TYPE_BYTE = 0x1B,
    STRIKE_STEP_FRAMES = 30
};

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ObjectFlip read_object_flip(BattleObject *obj);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

void update_front_panel_strike(BattleObject *attacker, AIAttackVars *attackVars, u32 spawnArg1, u32 spawnArg2,
                               u32 spawnArg3) {
    if (attackVars->StepInitialized == 0) {
        /* Start the windup and open the counter window. */
        attacker->CurAnim = CUR_ANIM_ATTACK_START;
        attackVars->StepTimer = 0;

        /* The temp attack object's pointer is stored in the attacker's first related object slot. */
        spawn_temp_attack(spawnArg1, spawnArg2, spawnArg3, TEMP_ATTACK_PARAMS, attacker,
                          (u32 *)&attacker->RelatedObject1Ptr, 0);

        CounterResult counter = set_counter_time(COUNTER_WINDOW_FRAMES_ai_attackFrontPanelStrike, attacker, 0);
        play_sound_effect(ATTACK_WINDUP_SOUND_ai_attackFrontPanelStrike, (uintptr_t)counter.ai_data);

        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        return;
    }

    if (attackVars->StepTimer == AI_ATTACK_STEP_TIMER_INTRO_WAIT) {
        /* Strike the panel immediately in front of the attacker. */
        u32 direction = front_direction_of(attacker).facing_multiplier;
        u32 panelX = attacker->PanelX + direction;
        u32 panelY = attacker->PanelY;
        u32 element = attackVars->HitElementFlags;
        u32 damage = attackVars->DamageAndExtraDamage;

        spawn_collision_region_impl(panelX, panelY, element, 0, STRIKE_REGION_PARAMS, attacker, damage,
                                    STRIKE_REGION_COLORS);

        /* Place the impact effect on the struck panel, facing the attacker's direction. */
        PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(panelX, panelY);
        u32 flip = read_object_flip(attacker).flipped;
        u32 effect = ((IMPACT_EFFECT_VARIANT + flip) << 8) + IMPACT_EFFECT_TYPE_BYTE;

        spawn_effect_object_0(position.x, position.y, IMPACT_EFFECT_HEIGHT_PIXELS << 16, effect);
    }

    u32 timer = attackVars->StepTimer + 1;
    attackVars->StepTimer = timer;

    if (timer == STRIKE_STEP_FRAMES) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
}

Next ai_attackFrontPanelStrike(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    update_front_panel_strike(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2, R3);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickTimerThenExit_8102772 ── */
/* Last step of an attack: wait as long as TimerOrCycles says, let go of the attack's objects and leave the attack state. */
void tick_attack_timer_then_exit(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepTimer = attack->TimerOrCycles;
        attack->StepInitialized = AI_STEP_INITIALIZED;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left < 0) {
        object->RelatedObject1Ptr = NULL;
        object->AIDataPtr->TempAttackObjectPtr = NULL;
        object->CurAnim = 0;
        exit_attack_state_object_exitAttackState(object);
    }
}

/* aiAttack_tickTimerThenExit_8102772(r5 = battle object, r7 = attack vars) */
Next aiAttack_tickTimerThenExit_8102772(void) {
    tick_attack_timer_then_exit(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackDelayedElementDispatch ── */
/* Delayed-element handler table, indexed by the attack's attack step.
 * The original adds the raw element byte as a byte offset (no scaling). */

DelayedElementInitResult attack_delayed_init(BattleObject *battleObj,
                                             Rec_attack_delayed_element_init_attackVars *attackVars, u32 x, u32 y,
                                             u32 z, u32 incomingParams);
SpawnAndWaitTickResult spawn_type4_and_wait_step(BattleObject *battleObject, Rec_tick_attack_attackVars *attackVars,
                                                 u32 soundParam, u32 collisionAddress);
WaitForObjectResult wait_for_object_timer(BattleObject *object, AIAttackVars *attack_vars, u32 ai_data);

/* Byte offsets of the handlers in the table. */
enum {
    STEP_INIT = 0,
    STEP_SPAWN_AND_WAIT_ai_attackDelayedElementDispatch = 4,
    STEP_WAIT_FOR_OBJECT_ai_attackDelayedElementDispatch = 8
};

/* Looks up the handler for this attack's attack step and runs it.
 * The handlers also take over the values the dispatcher was entered with,
 * and some receive the handler's own code address as an argument. */
void dispatch_delayed_element(BattleObject *battle_object, AIAttackVars *attack_vars, u32 y_or_sound_param,
                              u32 z_or_collision_address, u32 spawn_params) {
    u32 hit_element = attack_vars->AttackStep;
    u32 handler_address = off_81027B8[hit_element / sizeof(*off_81027B8)];

    switch (hit_element) {
    case STEP_INIT:
        attack_delayed_init(battle_object, (Rec_attack_delayed_element_init_attackVars *)attack_vars, handler_address,
                            y_or_sound_param, z_or_collision_address, spawn_params);
        break;
    case STEP_SPAWN_AND_WAIT_ai_attackDelayedElementDispatch:
        spawn_type4_and_wait_step(battle_object, (Rec_tick_attack_attackVars *)attack_vars, y_or_sound_param,
                                  z_or_collision_address);
        break;
    case STEP_WAIT_FOR_OBJECT_ai_attackDelayedElementDispatch:
        wait_for_object_timer(battle_object, attack_vars, handler_address);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* ai_attackDelayedElementDispatch: 081027A4-081027C4 THUMB, bn6f asm31.s:172070
 * inputs:  nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 * outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 * clobbers: -
 * preserved: - */
Next ai_attackDelayedElementDispatch(void) {
    u32 object = R5;
    dispatch_delayed_element(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3, R4);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_attackDelayedElementInit ── */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);

enum {
    /* Animation played while the element is being set up (not used here as a panel move). */
    DELAYED_ATTACK_ANIM = 0x12,
    /* Parameters of the temporary attack object spawned for the element. */
    DELAYED_ATTACK_SPAWN_PARAMS = 0x16,
    /* Attack step entered once the delay runs out. */
    STEP_AFTER_DELAY = 4
};

/* Ticks the delayed-attack timer of an attack. On the first frame it arms the timer
 * from the scratch var, plays the setup animation and spawns the temporary attack object.
 * When the timer runs out it moves the attack on to its next step. */
DelayedElementInitResult attack_delayed_init(BattleObject *battleObj,
                                             Rec_attack_delayed_element_init_attackVars *attackVars, u32 x, u32 y,
                                             u32 z, u32 incomingParams) {
    DelayedElementInitResult result;

    result.spawn = (SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30){NULL, x, y, 0, 0};
    result.spawnParams = incomingParams;

    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = attackVars->ScratchVar;
        battleObj->CurAnim = DELAYED_ATTACK_ANIM;
        result.spawnParams = DELAYED_ATTACK_SPAWN_PARAMS;
        /* The spawned object is stored in the attacker's first related-object slot. */
        result.spawn = spawn_temp_attack(x, y, z, DELAYED_ATTACK_SPAWN_PARAMS, battleObj,
                                         (u32 *)&battleObj->RelatedObject1Ptr, DELAYED_ATTACK_ANIM);
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Tick the timer down by one frame. */
    u32 timerBefore = attackVars->StepTimer;
    u32 timerAfter = timerBefore - 1;
    attackVars->StepTimer = timerAfter;

    if ((s32)timerAfter >= 0) {
        /* Still running: the flags of timer - 1 equal those of (-1) + timer. */
        result.value = timerAfter;
        result.flagsLhs = -1;
        result.flagsRhs = timerBefore;
    } else {
        attackVars->StepAndInitFlag = STEP_AFTER_DELAY;
        result.value = STEP_AFTER_DELAY;
        result.flagsLhs = 1;
        result.flagsRhs = 1;
    }
    return result;
}

/* ai_attackDelayedElementInit(r1, r2, r3, r5 = battle object, r7 = attack vars) */
Next ai_attackDelayedElementInit(void) {
    DelayedElementInitResult res =
        attack_delayed_init(G(BattleObject, R5), G(Rec_attack_delayed_element_init_attackVars, R7), R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnType4AndWaitStep_81027F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_81027F4(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 battle_set_object_anim(BattleObject *object, u32 anim);
/* generated wrapper: battle_setObjectAnim calls its typed function battle_set_object_anim directly (C values, no guest registers) */
static inline void call_battle_setObjectAnim_sub_81027F4(BattleObject *object, u32 anim) {
    battle_set_object_anim(object, anim);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_sub_81027F4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

SpawnType4Result spawn_type4_with_extra_vars(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler, u32 extraVars);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    /* Stored in the byte that marks the attack as started; it is a started marker here,
     * not an element reset, so the shared element default name does not apply. */
    COUNTER_WINDOW_FRAMES = 0x10,
    CHARGE_CYCLE_MASK = 0xF,   /* the charge counter wraps every 16 frames */
    CHARGE_CYCLE_SOUND = 0x12B /* sound effect played once per charge cycle */
};

/* What one tick of this attack step leaves for its caller. */

/* One frame of an attack AI. If no attack is running yet (StepInitialized == 0), start one:
 * spawn the attack object in front of this object, set the animation, and arm the
 * step timer. Then advance the charge counter (playing the charge sound when it wraps to 1)
 * and step the attack timer, raising AttackStep once it reaches AttackBoost2. */
SpawnAndWaitTickResult spawn_type4_and_wait_step(BattleObject *battleObject, Rec_tick_attack_attackVars *attackVars,
                                                 u32 soundParam, u32 collisionAddress) {
    if (attackVars->StepInitialized == 0) {
        u32 frontDirection = call_object_getFrontDirection_sub_81027F4(battleObject);
        u32 element = attackVars->InitFlag;

        /* Spawn the attack object one panel in front. */
        spawn_type4_with_extra_vars(battleObject->PanelX + frontDirection, battleObject->PanelY, element, 0,
                                    attackVars->AttackBoost2, battleObject, attackVars->Damage, 0);

        battleObject->CurAnim = CUR_ANIM_CHARGE_HOLD;

        /* The spawn hands the element back, and the counter-time setup takes it as
         * the collision address to keep when it writes nothing. */
        CounterResult counter = set_counter_time(COUNTER_WINDOW_FRAMES, battleObject, element);
        soundParam = (uintptr_t)counter.ai_data;
        collisionAddress = counter.collision_address;

        call_battle_setObjectAnim_sub_81027F4(battleObject->RelatedObject1Ptr, 1);

        attackVars->StepTimer = 0;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* The sound plays on the step of the charge counter to 1. */
    u32 chargeCycles = (attackVars->ChargeCycles + 1) & CHARGE_CYCLE_MASK;
    attackVars->ChargeCycles = chargeCycles;
    if (chargeCycles == 1) {
        call_PlaySoundEffect_sub_81027F4(CHARGE_CYCLE_SOUND, soundParam);
    }

    /* Attack timer: count up, and once it reaches the boost value, move to the next step. */
    u32 stepTimer = attackVars->StepTimer + 1;
    attackVars->StepTimer = stepTimer;
    u32 boost = attackVars->AttackBoost2_u8;

    SpawnAndWaitTickResult result;
    result.boost = boost;
    result.soundParam = soundParam;
    result.collisionAddress = collisionAddress;
    result.cmpLeft = stepTimer;
    result.cmpRight = boost;
    if (stepTimer < boost) {
        result.nzValue = stepTimer - boost; /* still waiting: flags of the comparison */
    } else {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        result.nzValue = AI_ATTACK_STEP_NEXT_STEP;
    }
    return result;
}

/* aiAttack_spawnType4AndWaitStep_81027F4(r2, r5 = battle object, r7 = attack vars, r8) -> r0, r1, r2, r3 */
Next aiAttack_spawnType4AndWaitStep_81027F4(void) {
    /* The original keeps r4 to r7, so hold them across the callees. */
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    SpawnAndWaitTickResult result =
        spawn_type4_and_wait_step(G(BattleObject, R5), G(Rec_tick_attack_attackVars, R7), R2, R3);
    (R0 = R8, R1 = result.boost, R2 = result.soundParam, R3 = result.collisionAddress);
    (R4 = entryR4, R5 = entryR5, R6 = entryR6, R7 = entryR7);
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitForObjectTimer ── */
#define WORD_ALL_ONES 0xFFFFFFFF /* a word with every bit set */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_set_object_anim(BattleObject *object, u32 anim);
/* generated wrapper: battle_setObjectAnim calls its typed function battle_set_object_anim directly (C values, no guest registers) */
static inline u32 call_battle_setObjectAnim_ai_attackWaitForObjectTimer(BattleObject *object, u32 anim) {
    return battle_set_object_anim(object, anim);
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    WAIT_ANIM_ai_attackWaitForObjectTimer = 0x12, /* user's animation while waiting on the object */
};

/* Wait for the attack's object for AiAttackParam frames, then drop it and leave the attack.
 * The AI data value is handed back unchanged unless a callee replaces it. */
WaitForObjectResult wait_for_object_timer(BattleObject *object, AIAttackVars *attack_vars, u32 ai_data) {
    if (attack_vars->StepInitialized == 0) {
        /* first frame: pose the user, start the object's animation, arm the timer */
        object->CurAnim = WAIT_ANIM_ai_attackWaitForObjectTimer;
        ai_data = call_battle_setObjectAnim_ai_attackWaitForObjectTimer(object->RelatedObject1Ptr, 0);
        attack_vars->StepTimer = attack_vars->AiAttackParamWord;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    if (remaining >= 0) {
        /* still counting down: flags are those of the timer decrement; the all-ones
         * keep mask leaves the object flags and AI data copy as they were */
        ExitAttackResult unchanged = {ai_data, 0, WORD_ALL_ONES, 0, 0};
        return (WaitForObjectResult){remaining, unchanged, remaining + 1, -1};
    }

    /* time is up: forget the object and end the attack */
    object->RelatedObject1Ptr = NULL;
    object->AIDataPtr->TempAttackObjectPtr = NULL;
    ExitAttackResult exit_state = exit_attack_state_object_exitAttackState(object);
    return (WaitForObjectResult){0, exit_state, 0u - exit_state.carry, exit_state.carry};
}

/* ai_attackWaitForObjectTimer(r5 = battle object, r7 = attack vars) */
Next ai_attackWaitForObjectTimer(void) {
    WaitForObjectResult result = wait_for_object_timer(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_runStateHandlerByIndex_8102896 ── */
/* the handlers of off_81028A8 (typed functions, called directly) */
u32 attack_column_highlight_step(BattleObject *attacker, AIAttackVars *attackVars, u32 result);
void spawn_crack_panel_tick(BattleObject *attacker, AIAttackVars *attack, u32 effectArg);
ExitAttackResult update_attack_wait_timer(BattleObject *object, AIAttackVars *attackVars, u32 exitData, u32 exitAiData);
/* Selectors of off_81028A8 (a byte offset; the ROM words, in order: 0x081028b5, 0x081028ff, 0x0810293d). */
enum {
    RUN_AI_ATTACK_COLUMN_HIGHLIGHT_STEP = 0,
    RUN_AI_ATTACK_SPAWN_CRACK_PANEL_TICK_81028FE = 4,
    RUN_AI_ATTACK_WAIT_TIMER_END = 8,
};

void run_attack_state_handler_aiAttack_runStateHandlerByIndex_8102896(AIAttackVars *attackVars, BattleObject *attacker,
                                                                      u32 effectArg) {
    /* This attack uses AttackStep as a byte offset into its handler table. */
    u32 stateOffset = attackVars->AttackStep;
    switch (stateOffset) {
    case RUN_AI_ATTACK_COLUMN_HIGHLIGHT_STEP:
        attack_column_highlight_step(attacker, attackVars, 0);
        break;
    case RUN_AI_ATTACK_SPAWN_CRACK_PANEL_TICK_81028FE:
        spawn_crack_panel_tick(attacker, attackVars, effectArg);
        break;
    case RUN_AI_ATTACK_WAIT_TIMER_END:
        update_attack_wait_timer(attacker, attackVars, 0, effectArg);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

Next aiAttack_runStateHandlerByIndex_8102896(void) {
    run_attack_state_handler_aiAttack_runStateHandlerByIndex_8102896(G(AIAttackVars, R7), G(BattleObject, R5), R3);
    RETURN_TO_CALLER();
}

/* ── ai_attackColumnHighlightStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_ai_attackColumnHighlightStep(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

u32 attack_column_highlight_step(BattleObject *attacker, AIAttackVars *attackVars, u32 result) {
    /* Lock onto the target's panel when the attack starts. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = attackVars->ScratchVarWord;
        attacker->CurAnim = CUR_ANIM_READY;

        BattleObject *target = attackVars->TargetObjectPtr;
        result = target->PanelXY;
        /* The original stores PanelXY as one 16-bit value: X in the low byte, Y in the high byte. */
        attackVars->TargetPanelX = result & 0xFF;
        attackVars->TargetPanelY = (result >> 8) & 0xFF;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Flash the target panel and its vertical neighbors for two frames out of four. */
    if (attackVars->StepTimer & AI_ATTACK_STEP_TIMER_START_STEP) {
        u32 x = attackVars->TargetPanelX;
        u32 y = attackVars->TargetPanelY;

        call_object_highlightPanel_ai_attackColumnHighlightStep(x, y);
        call_object_highlightPanel_ai_attackColumnHighlightStep(x, y - 1);
        result = call_object_highlightPanel_ai_attackColumnHighlightStep(x, y + 1);
    }

    /* Advance the attack when the countdown passes zero. */
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer < 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }

    return result;
}

Next ai_attackColumnHighlightStep(void) {
    attack_column_highlight_step(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnCrackPanelTick_81028FE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline void call_object_setCounterTime_aiAttack_spawnCrackPanelTick_81028FE(u32 value, BattleObject *obj) {
    set_counter_time(value, obj, 0);
}

SetupCrackPanelEffectResult setup_crack_panel_effect(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                     BattleObject *sourceObj, u32 damage);
/* generated wrapper: battle_setupCrackPanelEffect calls its typed function setup_crack_panel_effect directly (C values, no guest registers) */
static inline void call_battle_setupCrackPanelEffect(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                     BattleObject *sourceObj, u32 damage) {
    setup_crack_panel_effect(panelX, panelY, element, spawnZ, spawnParams, sourceObj, damage);
}

enum {
    COUNTER_WINDOW_FRAMES_aiAttack_spawnCrackPanelTick_81028FE = 8, /* counter time set when the windup starts */
    ATTACK_STEP_LAST_FRAME = 14                                     /* the step ends once the timer passes this */
};

void spawn_crack_panel_tick(BattleObject *attacker, AIAttackVars *attack, u32 effectArg) {
    /* Start the attack animation and open the counter window. */
    if (attack->StepInitialized == 0) {
        attacker->CurAnim = CUR_ANIM_WINDUP;
        call_object_setCounterTime_aiAttack_spawnCrackPanelTick_81028FE(
            COUNTER_WINDOW_FRAMES_aiAttack_spawnCrackPanelTick_81028FE, attacker);
        attack->StepTimer = 0;
        attack->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Crack the target panel on the telegraph frame. */
    if (attack->StepTimer == AI_ATTACK_STEP_TIMER_TELEGRAPH) {
        u8 panelX = attack->TargetPanelX;
        u8 panelY = attack->TargetPanelY;
        u8 element = attack->HitElementFlags;
        u32 spawnParams = attack->BoostTimerAndStepIndexes;
        u32 damage = attack->DamageAndExtraDamage;

        call_battle_setupCrackPanelEffect(panelX, panelY, element, effectArg, spawnParams, attacker, damage);
    }

    /* Advance to the next attack step after the last frame. */
    u32 timer = (u32)attack->StepTimer + 1;
    attack->StepTimer = timer;
    if (timer > ATTACK_STEP_LAST_FRAME) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
}

Next aiAttack_spawnCrackPanelTick_81028FE(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    spawn_crack_panel_tick(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitTimerEnd ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Count down the attack's delay, then leave the attack state. The returned record starts with the
 * exit data and ends with the AI data; both stay as passed in while the wait is still running. */
ExitAttackResult update_attack_wait_timer(BattleObject *object, AIAttackVars *attackVars, u32 exitData,
                                          u32 exitAiData) {
    ExitAttackResult result = {exitData, 0, 0, 0, exitAiData};

    /* Initialize the wait timer on the first frame. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = attackVars->AiAttackParamWord;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* The wait ends when the timer counts past zero. */
    if (attackVars->StepTimer-- != 0) {
        return result;
    }

    /* Clear both attack object references before leaving the attack state. */
    object->RelatedObject1Ptr = NULL;
    AIData *aiData = object->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;

    result = exit_attack_state_object_exitAttackState(object);
    /* The AI data is either kept from before or replaced by the exit routine's. */
    result.ai_data |= exitAiData & result.keep_mask;
    return result;
}

Next ai_attackWaitTimerEnd(void) {
    ExitAttackResult result = update_attack_wait_timer(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitStepTable_8102962 ── */
/* aiAttack_dispatchHitStepTable_8102962: 08102962-0810296E THUMB, bn6f asm31.s:170416. Runs the
 * step of a multi-step AI attack selected by the attack's AttackStep byte, which is a byte offset
 * into the handler table at A_off_8102974. The selected table entry is also an input of some steps. */

StepTimerTick_sub_810298C tick_attack_step_timer_sub_810298C(AIAttackVars *attackVars);
AttackStepResult_sub_81029AA step_attack_windup(BattleObject *object, AIAttackVars *attackVars);
QuakeStepOutcome step_quake_attack(u32 x, u32 y, u32 z, u32 spawnParams, BattleObject *object, AIAttackVars *vars);
AttackStepOutcome step_highlight_attack(BattleObject *battleObj, AIAttackVars *attackVars, u32 *soundParam);
PanelAttackTickResult run_panel_attack_tick(u32 *scratch, BattleObject *battleObj, AIAttackVars *attackVars,
                                            u32 callerSavedA, u32 callerSavedB);
PlayAnimThenExitTickResult ai_attack_tick_aiAttack_playAnimThenExitTick_8102AF2(BattleObject *battle_obj,
                                                                                AIAttackVars *attack_vars,
                                                                                u32 anim_result, u32 variant);

/* Byte offsets of the steps in the handler table. */
enum {
    HIT_STEP_COUNTDOWN = 0,
    HIT_STEP_WINDUP = 4,
    HIT_STEP_QUAKE = 8,
    HIT_STEP_HIGHLIGHT = 12,
    HIT_STEP_PANEL_HITS = 16,
    HIT_STEP_PLAY_ANIM_THEN_EXIT = 20
};

/* Run the step selected by this attack's attack step. The carried values are what the dispatcher
 * was entered with; each step takes the ones it uses. */
static void dispatch_hit_step(BattleObject *object, AIAttackVars *attack_vars, u32 carried_y, u32 carried_z,
                              u32 carried_spawn_params, u32 carried_value) {
    u32 element = attack_vars->AttackStep;
    /* ROM table of handler addresses; the element is already a byte offset */
    u32 handler_address = off_8102974[element / sizeof(*off_8102974)];

    switch (element) {
    case HIT_STEP_COUNTDOWN:
        tick_attack_step_timer_sub_810298C(attack_vars);
        break;
    case HIT_STEP_WINDUP:
        step_attack_windup(object, attack_vars);
        break;
    case HIT_STEP_QUAKE:
        step_quake_attack(handler_address, carried_y, carried_z, carried_spawn_params, object, attack_vars);
        break;
    case HIT_STEP_HIGHLIGHT: {
        u32 sound_param = carried_y;
        step_highlight_attack(object, attack_vars, &sound_param);
        break;
    }
    case HIT_STEP_PANEL_HITS: {
        u32 scratch = carried_z;
        run_panel_attack_tick(&scratch, object, attack_vars, carried_spawn_params, carried_value);
        break;
    }
    case HIT_STEP_PLAY_ANIM_THEN_EXIT:
        ai_attack_tick_aiAttack_playAnimThenExitTick_8102AF2(object, attack_vars, handler_address, carried_y);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* aiAttack_dispatchHitStepTable_8102962(r5 = battle object, r7 = attack vars) */
Next aiAttack_dispatchHitStepTable_8102962(void) {
    u32 object = R5;
    dispatch_hit_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3, R4, R6);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_countdownThenAdvanceHit_810298C ── */
/* Element ids used by the step timer. */
enum {
    HIT_ELEMENT_TIMED_OUT = 4, /* AttackStep value when the countdown ends */
};

/* Result of one tick of the step timer. */

/* Count down an attack's step timer. On the first call (StepInitialized still 0),
 * the timer is loaded from ScratchVar. When the timer runs out, AttackStep is
 * set to 4. */
StepTimerTick_sub_810298C tick_attack_step_timer_sub_810298C(AIAttackVars *attackVars) {
    StepTimerTick_sub_810298C tick;
    u16 timerAfter;

    /* First call: StepInitialized is still 0, so load the timer from ScratchVar. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = attackVars->ScratchVar;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    tick.timerBefore = attackVars->StepTimer;
    timerAfter = tick.timerBefore - 1;
    attackVars->StepTimer = timerAfter;

    if (tick.timerBefore == 0) {
        /* The original sets AttackStep with one 16-bit write, which also
         * zeroes the byte after it (StepInitialized). */
        tick.timerOrHitElement = HIT_ELEMENT_TIMED_OUT;
        attackVars->AttackStep = HIT_ELEMENT_TIMED_OUT;
        attackVars->StepInitialized = 0;
    } else {
        tick.timerOrHitElement = timerAfter;
    }
    return tick;
}

Next aiAttack_countdownThenAdvanceHit_810298C(void) {
    StepTimerTick_sub_810298C tick = tick_attack_step_timer_sub_810298C(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_chargeWindupStepTick_81029AA ── */

enum {
    ATTACK_STEP_ANIM = 0xE,
    ATTACK_STEP_DELAY = 7,
    /* attack step id written when the windup delay has elapsed (no database name) */
    ATTACK_STEP_WINDUP_DONE = 8
};

/* On first entry, start the attack animation and reset the step timer.
 * Then count the timer up; from the 7th frame on, set the AttackStep field to the windup-done id. */
AttackStepResult_sub_81029AA step_attack_windup(BattleObject *object, AIAttackVars *attackVars) {
    AttackStepResult_sub_81029AA result;
    u32 timer;

    /* The StepInitialized byte doubles as the "already started" marker here. */
    if (attackVars->StepInitialized == 0) {
        object->CurAnim = ATTACK_STEP_ANIM;
        attackVars->StepTimer = 0;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    timer = attackVars->StepTimer + 1;
    attackVars->StepTimer = timer;

    result.timer = timer;
    if (timer < ATTACK_STEP_DELAY) {
        result.returnValue = timer;
        result.nzResult = timer - ATTACK_STEP_DELAY;
    } else {
        /* The original stores the id as a 16-bit write at AttackStep, so the high byte
         * (StepInitialized) is cleared to 0 as well. */
        attackVars->AttackStep = ATTACK_STEP_WINDUP_DONE;
        attackVars->StepInitialized = 0;
        result.returnValue = ATTACK_STEP_WINDUP_DONE;
        result.nzResult = ATTACK_STEP_WINDUP_DONE;
    }
    return result;
}

Next aiAttack_chargeWindupStepTick_81029AA(void) {
    AttackStepResult_sub_81029AA result = step_attack_windup(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_stepQuakeAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
/* generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 calls its typed function spawn_temp_attack directly (C values, no guest registers);
 * returns the value the spawn leaves for the following sound call */
static inline u32 call_spawn_t1_0x5_tempAttackObject_80B8E30_ai_stepQuakeAttack(u32 x, u32 y, u32 z, u32 params,
                                                                                BattleObject *related_obj,
                                                                                u32 *result_addr, u32 orig_value) {
    return spawn_temp_attack(x, y, z, params, related_obj, result_addr, orig_value).header_flags_or_slot_mask;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_ai_stepQuakeAttack(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_ai_stepQuakeAttack(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

#define QUAKE_ANIM_ai_stepQuakeAttack       0xF
#define QUAKE_SPAWN_ARG                     0x2831
#define QUAKE_START_SOUND                   0xFD
#define QUAKE_LOOP_SOUND                    0xE3
#define QUAKE_SOUND_MASK                    0xF /* the rumble replays every 16 frames */
#define QUAKE_SHAKE_TIME_ai_stepQuakeAttack 0x3C
#define QUAKE_HIT_STEP                      0xC

/* What one frame of the quake attack leaves for its caller. */

/* One frame of the quake attack. On the first frame, spawn the attack object and start
 * the screen shake. Then play the rumble every 16 frames, advance the step timer and
 * arm the hit once it reaches QUAKE_HIT_STEP. */
QuakeStepOutcome step_quake_attack(u32 x, u32 y, u32 z, u32 spawnParams, BattleObject *object, AIAttackVars *vars) {
    QuakeStepOutcome result;
    u32 soundParam = y;

    if (vars->StepInitialized == 0) {
        object->CurAnim = QUAKE_ANIM_ai_stepQuakeAttack;
        spawnParams = QUAKE_SPAWN_ARG;
        u32 startSoundParam = call_spawn_t1_0x5_tempAttackObject_80B8E30_ai_stepQuakeAttack(
            x, y, z, spawnParams, object, (u32 *)&object->AIDataPtr->TempAttackObjectPtr,
            QUAKE_ANIM_ai_stepQuakeAttack);
        vars->StepTimer = 0;
        call_PlaySoundEffect_ai_stepQuakeAttack(QUAKE_START_SOUND, startSoundParam);
        soundParam = call_camera_initShakeEffect_80302a8_ai_stepQuakeAttack(0, QUAKE_SHAKE_TIME_ai_stepQuakeAttack);
        vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    if ((vars->StepTimer & QUAKE_SOUND_MASK) == 0) {
        soundParam = call_PlaySoundEffect_ai_stepQuakeAttack(QUAKE_LOOP_SOUND, soundParam);
    }

    u32 timer = vars->StepTimer + 1;
    vars->StepTimer = timer;

    result.soundMask = QUAKE_SOUND_MASK;
    result.soundParam = soundParam;
    result.spawnParams = spawnParams;
    result.timer = timer;
    result.stepValue = timer;
    result.nzValue = timer - QUAKE_HIT_STEP;
    if (timer >= QUAKE_HIT_STEP) {
        vars->StepAndInitFlag = QUAKE_HIT_STEP;
        result.stepValue = QUAKE_HIT_STEP;
        result.nzValue = QUAKE_HIT_STEP;
    }
    return result;
}

/* ai_stepQuakeAttack(r5 = battle object, r7 = attack vars; r1-r4 forwarded to the step) */
Next ai_stepQuakeAttack(void) {
    u32 vars = R7;
    QuakeStepOutcome step = step_quake_attack(R1, R2, R3, R4, G(BattleObject, R5), G(AIAttackVars, vars));
    R0 = step.stepValue, R1 = step.soundMask;
    R2 = step.soundParam, R4 = step.spawnParams;
    R7 = vars; /* keep the attack vars pointer across the callees */
    SET_FLAGS_CMP(step.timer, QUAKE_HIT_STEP);
    SET_FLAGS_NZ(step.nzValue);
    RETURN_TO_CALLER();
}

/* ── aiAttack_highlightPanelsAndWaitStep_8102A1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_set_object_anim(BattleObject *object, u32 anim);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void highlight_attack_area(BattleObject *obj, AIAttackVars *attackVars);

/* Battle-AI attack step (aiAttack_highlightPanelsAndWaitStep_8102A1C). The first step starts the windup
 * animation and sound and moves the attack to the running phase. Each step
 * advances the step timer. Once the timer reaches the attack's length, the
 * attack step is set to its end value. */

enum {
    ATTACK_PHASE_READY = 0x00,           /* StepInitialized: windup not started yet */
    ANIM_ATTACK_HOLD = 0x10,             /* CurAnim while the attack is being prepared */
    ANIM_WINDUP_BASIC = 0x29,            /* windup animation, difficulty tier 0 */
    ANIM_WINDUP_ADVANCED = 0x2C,         /* windup animation, difficulty tier != 0 */
    SFX_WINDUP_BASIC = 0x191,            /* windup sound, difficulty tier 0 */
    SFX_WINDUP_ADVANCED = 0x193,         /* windup sound, difficulty tier != 0 */
    HIGHLIGHT_START_STEP = 5,            /* steps before the panel highlight may run */
    HIGHLIGHT_BLINK_BIT_sub_8102A1C = 2, /* timer bit: highlight on steps where it is set */
    ATTACK_END_EXTRA_STEPS = 5,          /* steps added to the attack parameter */
    ATTACK_STEP_ATTACK_OVER = 0x10       /* AttackStep value once the attack is over */
};

/* First step of the attack: start the windup animation and sound, then
 * switch the attack to the running phase. */
static void begin_attack_windup(BattleObject *battleObj, AIAttackVars *attackVars, u32 *soundParam) {
    u32 windupAnim;
    u32 windupSfx;
    u32 tier;
    AIData *aiData;
    BattleObject *attackObj;

    battleObj->CurAnim = ANIM_ATTACK_HOLD;
    aiData = battleObj->AIDataPtr;
    attackObj = aiData->TempAttackObjectPtr;
    tier = attackVars->AttackVariant;

    if (tier == 0) {
        windupAnim = ANIM_WINDUP_BASIC;
        windupSfx = SFX_WINDUP_BASIC;
    } else {
        windupAnim = ANIM_WINDUP_ADVANCED;
        windupSfx = SFX_WINDUP_ADVANCED;
    }

    battle_set_object_anim(attackObj, windupAnim);
    /* the difficulty tier goes along as the sound parameter and is left for the caller */
    *soundParam = tier;
    play_sound_effect(windupSfx, tier);

    attackVars->StepTimer = 0;
    attackVars->StepInitialized = AI_STEP_INITIALIZED;
}

AttackStepOutcome step_highlight_attack(BattleObject *battleObj, AIAttackVars *attackVars, u32 *soundParam) {
    AttackStepOutcome outcome;
    u32 timer;
    u32 limit;

    if (attackVars->StepInitialized == ATTACK_PHASE_READY) {
        begin_attack_windup(battleObj, attackVars, soundParam);
    }

    /* After the start delay, highlight the attack area in a blinking pattern. */
    timer = attackVars->StepTimer;
    if (timer >= HIGHLIGHT_START_STEP && (timer & HIGHLIGHT_BLINK_BIT_sub_8102A1C) != 0) {
        highlight_attack_area(battleObj, attackVars);
    }

    /* Advance the step timer. The compared value is the unmasked sum,
     * while the stored timer is truncated to 16 bits. */
    timer = attackVars->StepTimer + 1;
    attackVars->StepTimer = timer;

    limit = attackVars->AiAttackParamWord + ATTACK_END_EXTRA_STEPS;

    outcome.timer = timer;
    outcome.limit = limit;
    if ((s32)timer < (s32)limit) {
        outcome.value = timer;
        outcome.flagsValue = timer - limit;
    } else {
        /* Attack finished: set the end attack step. */
        attackVars->StepAndInitFlag = ATTACK_STEP_ATTACK_OVER;
        outcome.value = ATTACK_STEP_ATTACK_OVER;
        outcome.flagsValue = ATTACK_STEP_ATTACK_OVER;
    }
    return outcome;
}

Next aiAttack_highlightPanelsAndWaitStep_8102A1C(void) {
    AttackStepOutcome outcome = step_highlight_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_patternHitsWithShakeStep_8102A6E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_set_object_anim(BattleObject *object_addr, u32 anim);
/* generated wrapper: battle_setObjectAnim calls its typed function battle_set_object_anim directly (C values, no guest registers) */
static inline void call_battle_setObjectAnim_sub_8102A6E(BattleObject *object_addr, u32 anim) {
    battle_set_object_anim(object_addr, anim);
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_sub_8102A6E(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

SpawnFrontPanelAttackResult spawn_front_panel_attack_ai_spawnFrontPanelAttack(u32 spawnArg3,
                                                                              BattleObject *ownerObjectAddr,
                                                                              BattleObject *ownerObject,
                                                                              AIAttackVars *aiVars, u32 callerSavedA,
                                                                              u32 callerSavedB);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
PanelAttackState place_panel_attack_hits(u32 step, u32 timer_base, u32 r3_in, BattleObject *battle_object,
                                         AIAttackVars *attack_vars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    TEMP_ATTACK_ANIM_TIER_0 = 0x2A,      /* attack object animation at difficulty tier 0 */
    TEMP_ATTACK_ANIM_HIGHER_TIER = 0x2D, /* attack object animation at any other tier */
    PANEL_ATTACK_COUNTER_TIME = 8,
    FIRST_STRIKE_TICK = 0,
    SECOND_STRIKE_TICK = 8,
    THIRD_STRIKE_TICK = 0x10,
    THIRD_PATTERN_STEP = 2,
    PANEL_ATTACK_SHAKE_MAGNITUDE = 2,
    PANEL_ATTACK_SHAKE_DURATION = 3,
    PANEL_ATTACK_SOUND = 0x12B,
    PANEL_ATTACK_END_MARGIN_TICKS = 0x10
};

/* Pattern step struck on this tick (ticks 0, 8 and 16 start steps 0, 1, 2), or -1. */
static s32 pattern_step_at_tick(u32 stepTimer) {
    if (stepTimer == FIRST_STRIKE_TICK) {
        return 0;
    }
    if (stepTimer == SECOND_STRIKE_TICK) {
        return 1;
    }
    if (stepTimer == THIRD_STRIKE_TICK) {
        return THIRD_PATTERN_STEP;
    }
    return -1;
}

/* One tick of the front-panel attack. *scratch carries a working value from callee to callee;
 * the last one left is part of what this attack step hands back. The two saved values are only
 * passed through the spawn call. */
PanelAttackTickResult run_panel_attack_tick(u32 *scratch, BattleObject *battleObj, AIAttackVars *attackVars,
                                            u32 callerSavedA, u32 callerSavedB) {
    u32 nextStep, threshold, shake, stepValue, flagValue;
    s32 patternStep;

    /* First tick of the attack: start the animation and spawn the front-panel effect. */
    if (attackVars->StepInitialized == 0) {
        u32 animId = TEMP_ATTACK_ANIM_TIER_0;
        BattleObject *tempAttackObj;
        SpawnFrontPanelAttackResult spawn;

        battleObj->CurAnim = CUR_ANIM_STEP_BACK;
        tempAttackObj = battleObj->AIDataPtr->TempAttackObjectPtr;
        if (attackVars->AttackVariant != 0) {
            animId = TEMP_ATTACK_ANIM_HIGHER_TIER;
        }
        call_battle_setObjectAnim_sub_8102A6E(tempAttackObj, animId);

        spawn = spawn_front_panel_attack_ai_spawnFrontPanelAttack(*scratch, battleObj, battleObj, attackVars,
                                                                  callerSavedA, callerSavedB);

        attackVars->StepTimer = 0;
        *scratch = set_counter_time(PANEL_ATTACK_COUNTER_TIME, battleObj, spawn.spawnResult).collision_address;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Strike a panel pattern step on ticks 0, 8 and 16. */
    patternStep = pattern_step_at_tick(attackVars->StepTimer);
    if (patternStep >= 0) {
        PanelAttackState strike =
            place_panel_attack_hits(patternStep, attackVars->PanelParamFlags2, *scratch, battleObj, attackVars);
        /* the first member of the strike state is the next working value */
        __builtin_memcpy(scratch, &strike, sizeof *scratch);
    }

    /* Shake the camera. Its result feeds the sound call below. */
    shake = call_camera_initShakeEffect_80302a8_sub_8102A6E(PANEL_ATTACK_SHAKE_MAGNITUDE, PANEL_ATTACK_SHAKE_DURATION);

    /* Difficulty tier 0: play the sound every 16 ticks. */
    if (attackVars->AttackVariant == 0 && (attackVars->StepTimer & AI_ATTACK_STEP_TIMER_PERIODIC_RESET) == 0) {
        play_sound_effect(PANEL_ATTACK_SOUND, shake);
    }

    /* Advance the step timer. It is stored as 16 bits but compared as 32. */
    nextStep = attackVars->StepTimer + 1;
    attackVars->StepTimer = nextStep;
    threshold = attackVars->PanelParamFlags2 + PANEL_ATTACK_END_MARGIN_TICKS;

    if ((s32)nextStep > (s32)threshold) {
        /* Past the threshold: mark the attack step. N and Z follow the stored value,
         * C and V stay as the compare set them. */
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
        stepValue = AI_ATTACK_STEP_COUNTDOWN;
        flagValue = AI_ATTACK_STEP_COUNTDOWN;
    } else {
        /* Still running: the result is the new tick and the flags are the compare's. */
        stepValue = nextStep;
        flagValue = nextStep - threshold;
    }

    /* step value, end threshold, shake result, compared tick, N/Z value */
    return (PanelAttackTickResult){stepValue, threshold, shake, nextStep, flagValue};
}

/* aiAttack_patternHitsWithShakeStep_8102A6E(r3, r5 = battle object, r7 = AI attack vars) -> r0, r1, r2, r3, flags */
Next aiAttack_patternHitsWithShakeStep_8102A6E(void) {
    u32 scratch = R3, savedA = R4, object = R5, savedB = R6, vars = R7;
    PanelAttackTickResult res = run_panel_attack_tick(&scratch, G(BattleObject, R5), G(AIAttackVars, R7), R4, R6);
    R0 = res.step_value, R1 = res.threshold, R2 = res.shake_value, R3 = scratch;
    R4 = savedA, R5 = object, R6 = savedB, R7 = vars;
    SET_FLAGS_CMP(res.cmpLeft, res.threshold);
    SET_FLAGS_NZ(res.nzValue);
    RETURN_TO_CALLER();
}

/* ── aiAttack_playAnimThenExitTick_8102AF2 ── */
u32 battle_set_object_anim(BattleObject *object, u32 anim);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* aiAttack_playAnimThenExitTick_8102AF2: 08102AF2-08102B34 THUMB.
 * Per-tick AI step of an attack. On the first tick, switch the object to the
 * attack animation and arm the step timer. Each tick then counts the timer down.
 * When it runs out, clear the temporary object links, end the attack state and
 * store 0 over the attack's first halfword.
 */

enum {
    TEMP_OBJECT_ANIM_FIRST_VARIANT = 0x2B, /* temporary attack object, attack variant 0 */
    TEMP_OBJECT_ANIM_OTHER_VARIANT = 0x2E  /* temporary attack object, any other variant */
};

/* Results of one tick. */

PlayAnimThenExitTickResult ai_attack_tick_aiAttack_playAnimThenExitTick_8102AF2(BattleObject *battle_obj,
                                                                                AIAttackVars *attack_vars,
                                                                                u32 anim_result, u32 variant) {
    PlayAnimThenExitTickResult res;
    u32 timer, next_timer;

    if (attack_vars->StepInitialized == 0) {
        /* First tick: switch to the attack animation and arm the step timer. */
        BattleObject *temp_obj;

        battle_obj->CurAnim = CUR_ANIM_DASH;
        temp_obj = battle_obj->AIDataPtr->TempAttackObjectPtr;
        variant = attack_vars->AttackVariant;
        if (variant == 0) {
            anim_result = battle_set_object_anim(temp_obj, TEMP_OBJECT_ANIM_FIRST_VARIANT);
        } else {
            anim_result = battle_set_object_anim(temp_obj, TEMP_OBJECT_ANIM_OTHER_VARIANT);
        }
        attack_vars->StepTimer = attack_vars->ScratchPointerOrPanel;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    res.variant = variant;

    /* Count the step timer down. */
    timer = attack_vars->StepTimer;
    next_timer = timer - 1;
    attack_vars->StepTimer = next_timer;

    if ((s32)next_timer > 0) {
        /* Still running: flags are those of timer - 1. */
        res.timer_left = next_timer;
        /* A keep mask of -1 (all ones) leaves the passed-through values as they are. */
        res.exit = (ExitAttackResult){anim_result, 0, -1, 0, 0};
        res.compared = timer;
        res.nz_value = next_timer;
        return res;
    }

    /* Time is up: end the attack and exit the attack state. */
    battle_obj->CurAnim = 0;
    battle_obj->AIDataPtr->TempAttackObjectPtr = NULL;
    battle_obj->RelatedObject1Ptr = NULL;

    res.exit = exit_attack_state_object_exitAttackState(battle_obj);
    attack_vars->StepAndInitFlag = 0;

    /* Flags are those of ending the attack: zero set, carry as it reported, no overflow. */
    res.timer_left = 0;
    res.compared = res.exit.carry;
    res.nz_value = 0;
    return res;
}

/* Entry point: r5 = battle object, r7 = attack vars. */
Next aiAttack_playAnimThenExitTick_8102AF2(void) {
    PlayAnimThenExitTickResult res =
        ai_attack_tick_aiAttack_playAnimThenExitTick_8102AF2(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_highlightAreaByDifficultyTier_8102B34 ── */
FrontDirection front_direction_of(BattleObject *obj);
highlight_result highlight_panel(u32 panel, u32 arg1);

/* dx value that ends a panel list */
enum { PANEL_LIST_END = 0x7F };

/* Highlight the panels of an attack's area in front of the attacker.
 * The area is a list of signed (dx, dy) pairs relative to the attacker's panel,
 * with dx counted in the direction the attacker faces. Any nonzero AI difficulty
 * tier selects the second, differently shaped list. */
void highlight_attack_area(BattleObject *obj, AIAttackVars *attackVars) {
    u32 frontDirection = front_direction_of(obj).facing_multiplier;
    const Rec_byte_8102B68 *offset = byte_8102B68;

    /* both lists are made of the same (dx, dy) pairs */
    if (attackVars->AttackVariant != 0) {
        offset = (const Rec_byte_8102B68 *)byte_8102B78;
    }

    while (offset->unk_00 != PANEL_LIST_END) {
        u32 panelX = offset->unk_00 * frontDirection + obj->PanelX;
        u32 panelY = offset->unk_01 + obj->PanelY;

        highlight_panel(panelX, panelY);
        offset++;
    }
}

/* aiAttack_highlightAreaByDifficultyTier_8102B34(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_highlightAreaByDifficultyTier_8102B34(void) {
    BattleObject *attacker = G(BattleObject, R5);

    highlight_attack_area(attacker, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnPatternStepHits_8102B84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_8102B84(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

ObjectHeader *spawn_child_attack_object_ai_spawnPanelAttackHit_80D07A0(u32 panel_x, u32 panel_y, u32 element,
                                                                       u32 spawn_z, u32 spawn_params,
                                                                       BattleObject *parent, u32 damage);

enum { LAST_PATTERN_STEP = 2, FRAMES_PER_PATTERN_STEP = 8, PATTERN_END = 0x7F, HIT_SPAWN_Z = 0x60000 };

/* Records the attack step and timer, then spawns one panel attack per (dx, dy) byte
 * pair in the pattern table for this step. dx is scaled by the object's facing
 * direction. Does nothing when AttackVariant != 0.
 * Returns the value left for the caller (passed through, the frames per step, or the
 * element of the last hit spawned), the attacker and its attack variables. */
PanelAttackState place_panel_attack_hits(u32 step, u32 timer_base, u32 leftover_value, BattleObject *battle_object,
                                         AIAttackVars *attack_vars) {
    const PanelOffset_aiAttack_spawnPatternStepHits_8102B84 *offset;
    u32 facing;

    if (attack_vars->AttackVariant != 0) {
        return (PanelAttackState){leftover_value, battle_object, attack_vars};
    }

    attack_vars->AttackStepIndex = step;
    attack_vars->TimerOrCycles = (LAST_PATTERN_STEP - step) * FRAMES_PER_PATTERN_STEP + timer_base;
    leftover_value = FRAMES_PER_PATTERN_STEP; /* left by the timer multiply, even if no hit is spawned */

    offset = off_8102BDC[step];
    facing = call_object_getFrontDirection_sub_8102B84(battle_object);

    while (offset->dx != PATTERN_END) {
        u32 column = offset->dx * facing + battle_object->PanelX;
        u32 row = offset->dy + battle_object->PanelY;
        u32 element = attack_vars->HitElementFlags;
        u32 boost = attack_vars->BoostTimerAndStepIndexes;
        u32 damage = attack_vars->DamageAndExtraDamage;

        spawn_child_attack_object_ai_spawnPanelAttackHit_80D07A0(column, row, element, HIT_SPAWN_Z, boost,
                                                                 battle_object, damage);
        leftover_value = element;

        offset++;
    }
    return (PanelAttackState){leftover_value, battle_object, attack_vars};
}

/* The original pushes and pops r4 and r6 around its loop, so the adapter saves them on entry and
 * restores them before returning. */
Next aiAttack_spawnPatternStepHits_8102B84(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    PanelAttackState s = place_panel_attack_hits(R0, R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = (u32)(uintptr_t)s.r5;
    R7 = (u32)(uintptr_t)s.r7;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_spawnFrontPanelAttack ── */
/* typed functions of the game functions it calls */
FrontDirection front_direction_of(BattleObject *obj);
SpawnObjectBAResult spawn_object_ba(u32 x, u32 y, u32 z, u32 spawnArg, u32 params, BattleObject *owner, u32 damage);

/* Values the function hands back to its caller. Each one is either a value
 * the spawn call produced or the entry value that the original leaves unchanged. */

enum {
    FRONT_PANEL_ATTACK_AI_TIER = 1 /* the only AI difficulty tier that spawns the attack */
};

/* On AI difficulty tier 1, spawn a front-panel attack object on the panel
 * in front of the owner. Otherwise leave everything unchanged. */
SpawnFrontPanelAttackResult spawn_front_panel_attack_ai_spawnFrontPanelAttack(u32 spawnArg3,
                                                                              BattleObject *ownerObjectAddr,
                                                                              BattleObject *ownerObject,
                                                                              AIAttackVars *aiVars, u32 callerSavedA,
                                                                              u32 callerSavedB) {
    /* Start from the entry values; these are what the caller expects back. */
    SpawnFrontPanelAttackResult out = {spawnArg3, ownerObjectAddr, aiVars, callerSavedA, callerSavedB};

    if (aiVars->AttackVariant != FRONT_PANEL_ATTACK_AI_TIER) {
        return out;
    }

    /* Target column: the owner's front direction plus its panel X. */
    u32 frontDirection = front_direction_of(ownerObjectAddr).facing_multiplier;
    u32 panelX = ownerObject->PanelX;
    u32 targetColumn = frontDirection + panelX;
    u32 targetRow = ownerObject->PanelY;

    u32 initFlag = aiVars->HitElementFlags;
    /* The original reads four bytes at AttackBoost2 as one 32-bit word,
     * little-endian: AttackBoost2 is the lowest byte. */
    u32 attackBoost2 = aiVars->AttackBoost2 | (aiVars->TimerOrCycles << 8) | (aiVars->SubStepIndex << 16) |
                       (aiVars->AttackStepIndex << 24);
    /* Damage and ExtraDamage read as one 32-bit word; Damage is the low half. */
    u32 damage = aiVars->Damage | (aiVars->ExtraDamage << 16);

    SpawnObjectBAResult spawned =
        spawn_object_ba(targetColumn, targetRow, initFlag, spawnArg3, attackBoost2, ownerObjectAddr, damage);

    out.spawnResult = spawned.z;
    out.ownerAddr = spawned.owner;
    /* The attack variables and the two saved values stay as they were. */
    return out;
}

/* ai_spawnFrontPanelAttack: hands back the spawn result; the owner object,
 * the attack variables and the two saved values are preserved. */
Next ai_spawnFrontPanelAttack(void) {
    u32 object = R5;
    SpawnFrontPanelAttackResult result = spawn_front_panel_attack_ai_spawnFrontPanelAttack(
        R3, G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7), R4, R6);
    R5 = object;
    R7 = (u32)(uintptr_t)result.aiVarsAddr;
    R4 = result.callerSavedA;
    R6 = result.callerSavedB;
    RETURN_TO_CALLER();
}

/* ── object_pickRandomPanelByAttr ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
void release_reserved_panels_around(BattleObject *object);
void reserve_surrounding_panels(BattleObject *object);

/* Pick a random other panel that passes the flags of the object's side, at best none of those around the object:
 * they are reserved for the first scan. If no panel passes, the object stays where it is. */
static PickedPanelWithValue pick_panel_away_from_object(BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    PanelParamPair flags = get_alliance_dependent_panel_param_args(away_panel_filters, object);

    reserve_surrounding_panels(object);
    u32 count = get_other_panels_filtered(flags.param, flags.args, object, panels);
    release_reserved_panels_around(object);
    if (count == 0) {
        count = get_other_panels_filtered(flags.param, flags.args, object, panels);
    }
    if (count == 0) {
        return (PickedPanelWithValue){object->PanelX, object->PanelY, flags.args};
    }
    return pick_listed_panel(panels, count);
}

/* object_pickRandomPanelByAttr(r5 = battle object) -> r0 = column, r1 = row, r3 */
Next object_pickRandomPanelByAttr(void) {
    PickedPanelWithValue pick = pick_panel_away_from_object(G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── battle_reserveSurroundingPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_battle_reserveSurroundingPanels(u32 panel_x, u32 panel_y,
                                                                            ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

enum { SURROUNDING_PANEL_COUNT = 8 };

/* Reserve the eight panels surrounding the object's current panel. */
void reserve_surrounding_panels(BattleObject *object) {
    for (u32 i = 0; i < SURROUNDING_PANEL_COUNT; ++i) {
        const Rec_byte_8102CE8 *offset = &byte_8102CE8[i];
        u32 x = object->PanelX;
        u32 y = object->PanelY;

        x += offset->unk_00;
        y += offset->unk_01;
        call_object_reservePanel_battle_reserveSurroundingPanels(x, y, (ObjectHeader *)object);
    }
}

Next battle_reserveSurroundingPanels(void) {
    reserve_surrounding_panels(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_releaseReservedPanelsAround ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_object_releaseReservedPanelsAround(u32 gridX, u32 gridY,
                                                                                     u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

enum { NEIGHBOR_PANEL_COUNT = 8 };

/* Release the object's reservations on all eight neighboring panels. */
void release_reserved_panels_around(BattleObject *object) {
    for (u32 i = 0; i < NEIGHBOR_PANEL_COUNT; i++) {
        const Rec_byte_8102CE8 *offset = &byte_8102CE8[i];
        u32 panelX = object->PanelX;
        u32 panelY = object->PanelY;
        s32 dx = offset->unk_00;
        s32 dy = offset->unk_01;

        call_object_removePanelReserve_object_releaseReservedPanelsAround(panelX + dx, panelY + dy, (uintptr_t)object);
    }
}

Next object_releaseReservedPanelsAround(void) {
    release_reserved_panels_around(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_collectFilteredPanels ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
PanelOnGrid panel_on_grid(u32 column, u32 row);
ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
u32 battle_nibble_id_missing(u32 lowNibble, u32 highNibble, const u8 *list);
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

enum {
    COLLECT_PANELS_MAX = 0x7F,        /* of a request: how many panels to collect at most */
    COLLECT_PANELS_SECOND_PASS = 0x80 /* of a request: do not fill the list up from the excluded panels */
};

/* List the panels in front of the object that pass the flags of its side and are not in EXCLUDED, after the COUNT
 * panels already listed: the target's panel, if it is there. Returns the new count. */
static u32 list_panels_ahead(const u8 *excluded, u8 *panels, u32 count, BattleObject *object) {
    PanelParamPair flags = get_alliance_dependent_panel_param_args(collect_panel_filters, object);
    u32 step = front_direction_of(object).facing_multiplier;
    bool target_listed = count != 0;
    for (u32 column = object->PanelX + step; panel_on_grid(column, 1).valid != 0; column += step) {
        for (u32 row = 1; row <= PANEL_PICK_ROWS; row++) {
            u32 panel = column | (row << LISTED_PANEL_ROW_SHIFT);
            if (battle_nibble_id_missing(column, row, excluded) == 0 || (target_listed && panel == panels[0])) {
                continue;
            }
            if (check_panel_flags(column, row, flags.param, flags.args).result != 0) {
                panels[count++] = panel;
            }
        }
    }
    return count;
}

/* Collect panels to attack in front of the object, in random order, and write them to DESTINATION. Panels in EXCLUDED
 * are left out, but if there are then too few, some of them fill the list up. The target's panel comes first if it
 * is ahead and not excluded. Returns the number of panels written. */
u32 collect_filtered_panels_object_collectFilteredPanels(BattleObject *target, const u8 *excluded, u8 *destination,
                                                         u32 request, BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE] = {0};
    u32 limit = request & COLLECT_PANELS_MAX;

    bool target_ahead = (s32)front_direction_of(object).facing_multiplier > 0 ? target->PanelX > object->PanelX
                                                                              : target->PanelX < object->PanelX;
    u32 target_count = 0;
    if (target_ahead && battle_nibble_id_missing(target->PanelX, target->PanelY, excluded) != 0) {
        panels[0] = target->PanelX | (target->PanelY << LISTED_PANEL_ROW_SHIFT);
        target_count = 1;
    }
    u32 count = list_panels_ahead(excluded, panels, target_count, object);

    if (count < limit && (request & COLLECT_PANELS_SECOND_PASS) == 0) {
        /* Too few: collect again, this time leaving out only the panels found above. */
        u8 extra_panels[PANEL_PICK_LIST_SIZE] = {0};
        u32 missing = limit - count;
        u32 extra_count = collect_filtered_panels_object_collectFilteredPanels(
            target, panels, extra_panels, missing + COLLECT_PANELS_SECOND_PASS, object);
        if (extra_count != 0) {
            shuffle_byte_list_ShuffleByteList_PrimaryRNG(extra_panels, extra_count, extra_count);
            u32 added = missing < extra_count ? missing : extra_count;
            copy_bytes_backward(extra_panels, panels + count, added);
            count += added;
        }
    }
    if (count == 0) {
        return 0;
    }

    /* The target's panel stays first. */
    u32 shuffled = count - target_count;
    shuffle_byte_list_ShuffleByteList_PrimaryRNG(panels + target_count, shuffled, shuffled);
    u32 written = count < limit ? count : limit;
    copy_bytes_backward(panels, destination, written);
    return written;
}

/* object_collectFilteredPanels(r0 = target, r1 = excluded panels, r2 = destination, r3 = request, r5 = battle object)
 * -> r0 = number of panels */
Next object_collectFilteredPanels(void) {
    R0 = collect_filtered_panels_object_collectFilteredPanels(G(BattleObject, R0), G(u8, R1), G(u8, R2), R3,
                                                              G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_nibbleIdInList ── */
/* Look up a packed ID (two nibbles) in a zero-terminated byte list.
 * Returns 0 if the ID is in the list, or 1 if it is absent. */
u32 battle_nibble_id_missing(u32 lowNibble, u32 highNibble, const u8 *list) {
    u32 id = lowNibble | (highNibble << 4);

    for (;;) {
        u8 entry = *list;
        if (entry == 0) {
            return 1;
        }
        if (entry == id) {
            return 0;
        }
        list++;
    }
}

Next battle_nibbleIdInList(void) {
    R0 = battle_nibble_id_missing(R0, R1, G(u8, R2));
    RETURN_TO_CALLER();
}

/* ── ai_attackBattlesweepHitPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
ObjectFlip read_object_flip(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    SWEEP_SOUND_EFFECT = 0xB9,
    PANEL_COLUMN_MASK_ai_attackBattlesweepHitPanels = 7, /* low bits of a panel list entry */
    PANEL_ROW_SHIFT_ai_attackBattlesweepHitPanels = 4,   /* high nibble of a panel list entry */
    SWEEP_REGION_PARAMS = 0x0A05FF01,                    /* packed settings of the sweep's collision region */
    SWEEP_EFFECT_TYPE = 0x54                             /* low byte of the effect object's params */
};

/* Hit each panel in the zero-terminated list and show the sweep effect. */
void battlesweep_hit_panels(const u8 *panels, u32 soundArg, BattleObject *attacker, AIAttackVars *attackVars) {
    play_sound_effect(SWEEP_SOUND_EFFECT, soundArg);

    for (u8 panel = *panels; panel != 0; panel = *++panels) {
        u32 column = panel & PANEL_COLUMN_MASK_ai_attackBattlesweepHitPanels;
        u32 row = panel >> PANEL_ROW_SHIFT_ai_attackBattlesweepHitPanels;
        u32 element = attackVars->HitElementFlags;
        u32 damage = attackVars->DamageAndExtraDamage;

        spawn_collision_region_impl(column, row, element, 0, SWEEP_REGION_PARAMS, attacker, damage, 0);

        /* Face the sweep effect in the attacker's direction. */
        u32 effectParams = (read_object_flip(attacker).flipped << 8) | SWEEP_EFFECT_TYPE;
        PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(column, row);
        spawn_effect_object_0(pos.x, pos.y, 0, effectParams);
    }
}

Next ai_attackBattlesweepHitPanels(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, attackVars = R7;
    battlesweep_hit_panels(G(u8, R0), R2, G(BattleObject, R5), G(AIAttackVars, attackVars));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── battle_highlightPanelList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battle_highlightPanelList(void) {
    return battle_get_chip_use_frame_counter();
}

highlight_result highlight_panel(u32 panel, u32 arg1);

enum {
    HIGHLIGHT_BLINK_BIT_battle_highlightPanelList =
        0x04, /* the list is highlighted only while this bit of the battle counter is set */
    PANEL_COLUMN_MASK_battle_highlightPanelList = 0x07, /* packed panel: column in the low bits */
    PANEL_ROW_SHIFT_battle_highlightPanelList = 4       /* packed panel: row in the high nibble */
};

/* Highlight the zero-terminated list of packed panel coordinates while the blink bit is set.
 * Returns the last panel highlight's result; if none ran, its second value is the one passed in. */
highlight_result highlight_panel_list(const u8 *panels, u32 untouchedValue) {
    highlight_result lastHighlight = {untouchedValue, 0};

    if (!(call_battle_getStateUnk40_800A704_battle_highlightPanelList() &
          HIGHLIGHT_BLINK_BIT_battle_highlightPanelList)) {
        return lastHighlight;
    }

    for (; *panels != 0; panels++) {
        u8 panel = *panels;
        u32 column = panel & PANEL_COLUMN_MASK_battle_highlightPanelList;
        u32 row = panel >> PANEL_ROW_SHIFT_battle_highlightPanelList;
        lastHighlight = highlight_panel(column, row);
    }
    return lastHighlight;
}

Next battle_highlightPanelList(void) {
    highlight_result res = highlight_panel_list(G(const u8, R0), R1);
    RETURN_TO_CALLER();
}

/* ── battle_checkObjectPanelFlags ── */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

enum {
    BACK_COLUMN = 1,         /* back column of alliance 0 */
    BACK_COLUMN_SPACING = 5, /* distance to the back column of the other alliance */
    MIDDLE_ROW = 2
};

typedef struct {
    u32 column; /* column of the checked panel, or 0 if the check failed */
    u32 row;
} PanelFlagCheckResult;

/* Check the middle row's back panel using the object's alliance-specific flags.
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
static PanelFlagCheckResult check_object_panel_flags(BattleObject *object, u32 *checked_index) {
    u32 alliance = object->Alliance;
    const Rec_byte_8102F0C *flags = &byte_8102F0C[alliance];
    u32 required = flags->unk_00;
    u32 forbidden = flags->unk_04;
    u32 column = BACK_COLUMN + alliance * BACK_COLUMN_SPACING;
    u32 row = MIDDLE_ROW;

    if (!test_panel_with_checked_index(column, row, required, forbidden, checked_index).check.result) {
        column = 0;
    }

    return (PanelFlagCheckResult){column, row};
}

Next battle_checkObjectPanelFlags(void) {
    PanelFlagCheckResult check = check_object_panel_flags(G(BattleObject, R5), &R3);
    R0 = check.column;
    R1 = check.row;
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnObjectBBResult spawn_object_bb_and_init(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler);
typedef struct {
    u32 spawnZ;
    u32 spawnParams;
    u32 relatedObject;
    u32 damageCounterDisabler;
} call_battle_spawnObjectBBAndInit_result;
/* generated wrapper: battle_spawnObjectBBAndInit calls its typed function spawn_object_bb_and_init directly (C values, no guest registers) */
static inline call_battle_spawnObjectBBAndInit_result call_battle_spawnObjectBBAndInit(
    u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, u32 relatedObject, u32 damageCounterDisabler) {
    SpawnObjectBBResult result = spawn_object_bb_and_init(panelX, panelY, element, spawnZ, spawnParams,
                                                          G(BattleObject, relatedObject), damageCounterDisabler);
    return (call_battle_spawnObjectBBAndInit_result){result.r3, spawnParams, result.r5, damageCounterDisabler};
}

enum {
    ALLIANCE_COLUMN_BASE = 1,   /* spawn column for alliance 0 */
    ALLIANCE_COLUMN_STRIDE = 5, /* columns between the two alliances' spawn columns */
    TOP_ROW = 1,
    BOTTOM_ROW = 3
};

/* Spawn a pair on the alliance's outer column, in the top and bottom rows. */
void spawn_attack_pair(u32 spawnZ, BattleObject *attacker, AIAttackVars *attackVars) {
    u32 column = attacker->Alliance * ALLIANCE_COLUMN_STRIDE + ALLIANCE_COLUMN_BASE;
    u32 element = attackVars->HitElementFlags;
    u32 damage = attackVars->DamageAndExtraDamage;
    u32 spawnParams = attackVars->SubStepIndex << 24;

    call_battle_spawnObjectBBAndInit_result first =
        call_battle_spawnObjectBBAndInit(column, TOP_ROW, element, spawnZ, spawnParams, (uintptr_t)attacker, damage);

    /* the second spawn takes over the values the first one hands back */
    call_battle_spawnObjectBBAndInit(column, BOTTOM_ROW, element, first.spawnZ, first.spawnParams, first.relatedObject,
                                     first.damageCounterDisabler);
}

Next ai_attackSpawnPair(void) {
    u32 savedR4 = R4, savedR6 = R6;
    spawn_attack_pair(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── object_getFirstFrontPanelInDirectionFiltered ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX);

enum {
    BACK_COLUMN_SPACING_object_getFirstFrontPanelInDirectionFiltered =
        5 /* columns between the two alliances' back columns */
};

typedef struct {
    PanelSearch_object_getFirstPanelInDirectionFiltered search;
    u32 direction; /* facing step used for the search: +1 or -1 */
} FrontPanelSearch;

/* Search forward from the alliance's back column on the supplied object's row. */
static FrontPanelSearch get_first_front_panel_filtered(BattleObject *row_object, BattleObject *object) {
    u32 row = row_object->PanelY;
    u32 start_column = 1 + BACK_COLUMN_SPACING_object_getFirstFrontPanelInDirectionFiltered * object->Alliance;
    u32 direction = front_direction_of(object).facing_multiplier;

    /* Each alliance has its own pair of panel filter masks. */
    const Rec_byte_8102F84 *filters = &byte_8102F84[object->Alliance];
    u32 required_flags = filters->unk_00;
    u32 excluded_flags = filters->unk_04;

    FrontPanelSearch result;
    result.search = find_first_panel_in_direction(start_column, row, required_flags, excluded_flags, direction);
    result.direction = direction;
    return result;
}

Next object_getFirstFrontPanelInDirectionFiltered(void) {
    SET_FLAGS_CMP(0, 1); /* carry and overflow clear, as the facing lookup leaves them */
    FrontPanelSearch res = get_first_front_panel_filtered(G(BattleObject, R0), G(BattleObject, R5));
    R0 = res.search.panelX;
    R1 = res.search.panelY;
    R2 = res.search.requiredFlags, R3 = res.search.forbiddenFlags;
    R4 = res.direction;
    SET_FLAGS_NZ(res.search.flagValue);
    RETURN_TO_CALLER();
}

/* ── battle_checkFrontPanelFlags ── */
PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
FrontDirection front_direction_of(BattleObject *obj);

enum {
    ALLIANCE_0_START_COLUMN = 6, /* far edge as seen by alliance 0 */
    START_COLUMN_SPAN = 5,       /* distance between the two edge columns */
    MIDDLE_ROW_battle_checkFrontPanelFlags = 2,
    TARGET_REQUIRED_FLAGS = 0x10,
    TARGET_FORBIDDEN_FLAGS = 0x0F880080
};

typedef struct {
    u32 x; /* column of the accepted panel, or 0 if none */
    u32 y; /* row searched */
} FrontPanelResult;

/* Search the middle row from the far edge toward the object's side.
 * Keep the panel's row even if the additional flag check fails.
 * lastForbiddenFlags receives the forbidden mask of each panel test before
 * any later call, so that a later callee may replace it. */
static FrontPanelResult check_front_panel_flags(BattleObject *object, u32 *lastForbiddenFlags) {
    u32 startColumn = ALLIANCE_0_START_COLUMN - START_COLUMN_SPAN * object->Alliance;
    u32 stepX = -front_direction_of(object).facing_multiplier;
    const Rec_byte_8102FDC *filter = &byte_8102FDC[object->Alliance];
    u32 requiredFlags = filter->unk_00;
    u32 forbiddenFlags = filter->unk_04;

    PanelSearch_object_getFirstPanelInDirectionFiltered search = find_first_panel_in_direction(
        startColumn, MIDDLE_ROW_battle_checkFrontPanelFlags, requiredFlags, forbiddenFlags, stepX);

    FrontPanelResult result = {search.panelX, search.panelY};
    *lastForbiddenFlags = search.forbiddenFlags;

    if (result.x != 0) {
        *lastForbiddenFlags = TARGET_FORBIDDEN_FLAGS;
        if (!test_panel_with_checked_index(result.x, result.y, TARGET_REQUIRED_FLAGS, TARGET_FORBIDDEN_FLAGS,
                                           lastForbiddenFlags)
                 .check.result) {
            result.x = 0;
        }
    }

    return result;
}

Next battle_checkFrontPanelFlags(void) {
    FrontPanelResult result = check_front_panel_flags(G(BattleObject, R5), &R3);
    R0 = result.x;
    R1 = result.y;
    RETURN_TO_CALLER();
}

/* ── aiAttack_findFirstFrontPanel_8102FF4 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX);

enum {
    ALLIANCE_0_START_COLUMN_aiAttack_findFirstFrontPanel_8102FF4 = 6, /* column where alliance 0 begins its search */
    START_COLUMN_SPACING_aiAttack_findFirstFrontPanel_8102FF4 = 5     /* alliance 1 begins this many columns lower */
};

/* aiAttack_findFirstFrontPanel_8102FF4 (0x08102FF4): search one row for the first panel
 * that passes the alliance's flag filter.
 * row_object: its PanelY is the row searched.
 * object: the searching object; its alliance picks the start column and the filter,
 * and the search walks against its front direction. */
static PanelSearch_object_getFirstPanelInDirectionFiltered find_first_front_panel(BattleObject *row_object,
                                                                                  BattleObject *object) {
    u32 start_column = ALLIANCE_0_START_COLUMN_aiAttack_findFirstFrontPanel_8102FF4 -
                       object->Alliance * START_COLUMN_SPACING_aiAttack_findFirstFrontPanel_8102FF4;
    u32 step_x = -front_direction_of(object).facing_multiplier;
    u8 alliance = object->Alliance;
    u32 required_flags = byte_8103024[alliance].unk_00;
    u32 forbidden_flags = byte_8103024[alliance].unk_04;
    PanelSearch_object_getFirstPanelInDirectionFiltered result;

    result = find_first_panel_in_direction(start_column, row_object->PanelY, required_flags, forbidden_flags, step_x);
    return result;
}

/* aiAttack_findFirstFrontPanel_8102FF4(r0 = row object, r5 = object) */
Next aiAttack_findFirstFrontPanel_8102FF4(void) {
    PanelSearch_object_getFirstPanelInDirectionFiltered found =
        find_first_front_panel(G(BattleObject, R0), G(BattleObject, R5));
    R0 = found.panelX;
    R1 = found.panelY;
    R3 = found.forbiddenFlags;
    RETURN_TO_CALLER();
}

/* ── battle_findStopColumnInRow2_8103038 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
OtherAlliancePanels scan_column_panels(u32 panel_x, u32 alliance, u32 *checked_index);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

enum {
    ALLIANCE_0_START_COLUMN_sub_8103038 = 6,
    START_COLUMN_SPACING = 5, /* alliance 1 starts this many columns lower, at column 1 */
    SEARCH_ROW = 2
};

/* Start at the column for the object's alliance and step against its front direction. Stop at
 * the first column that is not a valid panel or that has adjacent panels of the other alliance.
 * Then run the panel-parameter check on the column reached, with the parameters of the
 * object's alliance (one table entry per alliance).
 * checked_index is set from the last count_column_panels_of_other_alliance call; it stays as it is when there is none. */
PanelSearchResult find_front_panel_sub_8103038(BattleObject *battleObject,
                                               const Rec_find_front_panel_sub_8103038_entry *panelParams,
                                               u32 *checked_index) {
    PanelSearchResult out;
    u32 step = 0u - front_direction_of(battleObject).facing_multiplier;
    u32 column = ALLIANCE_0_START_COLUMN_sub_8103038 - battleObject->Alliance * START_COLUMN_SPACING;
    const Rec_find_front_panel_sub_8103038_entry *entry;
    PanelCheckResult_object_checkPanelParameters check;

    while (panel_on_grid(column, SEARCH_ROW).valid != 0) {
        u32 otherAlliance = 1 ^ battleObject->Alliance;
        if (scan_column_panels(column, otherAlliance, checked_index).count != 0) {
            break;
        }
        column += step;
    }

    entry = &panelParams[battleObject->Alliance];
    check = test_panel_with_checked_index(column, SEARCH_ROW, entry->unk_00, entry->unk_04, checked_index).check;

    out.row = SEARCH_ROW;
    if (check.result != 0) {
        out.column = column;
    } else {
        out.column = 0;
    }
    return out;
}

/* battle_findStopColumnInRow2_8103038(r5 = battle object) -> r0 = column or 0, r1 = row */
Next battle_findStopColumnInRow2_8103038(void) {
    PanelSearchResult found = find_front_panel_sub_8103038(
        G(BattleObject, R5), G(Rec_find_front_panel_sub_8103038_entry, A_byte_810308C), &R3);
    R0 = found.column;
    R1 = found.row;
    RETURN_TO_CALLER();
}
