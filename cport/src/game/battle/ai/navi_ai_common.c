/*
 * battle/ai/navi_ai_common.c
 * The AI frame of all enemy navis, and the script steps they share.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_object_updateByState_80F2330 ── */
/* Battle object per-state update: dispatch to the handler selected by the
 * object's CurState byte, then run the shared sprite update on the object. */

void init_navi_object(u32 r4, BattleObject *obj, u32 r7, u32 r8);
void update_table_driven_ai(BattleObject *object);
u32 destroy_battle_object_battleObject_destroy_8016C4E(BattleObject *obj);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Run the handler for the object's current state, then tick its sprite.
 * The other arguments are only handed on to the state handlers. */
void run_navi_object(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_navi_object(ai_data, object, attack_vars, collision_data);
        break;
    case CUR_STATE_UPDATE:
        update_table_driven_ai(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_battle_object_battleObject_destroy_8016C4E(object);
        break;
    default: /* no such state in the handler table */
        break;
    }

    /* The carried-through sprite values are not used by any caller. */
    update_object_sprite_frame(object, 0, 0, 0);
}

/* battle_object_updateByState_80F2330(r4 r5 r6 r7 r8 r9 r10 r11 r12 lr in; r5 r8 r9 r10 r11 r12 out) */
Next battle_object_updateByState_80F2330(void) {
    u32 caller_r6 = R6, caller_r7 = R7;
    u32 object = R5, saved_r4 = R4;
    run_navi_object(G(BattleObject, R5), R4, R7, R8);
    R5 = object;
    R4 = saved_r4;
    R6 = caller_r6, R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runTableDrivenAiTick_80F2354 ── */
u32 get_battle_mode(void);
void reset_collision_state_sub_800E9FA(BattleObject *obj);
void update_ai_object(u32 *action_handlers, BattleObject *object, u32 spawn_params);
u32 present_collision_data(BattleObject *battle_object);
void process_collision_results_battleObject_processCollisionResults_801A9B8(BattleObject *object, u32 incoming_value,
                                                                            u32 carried_value);
PerFrameUpdateResult run_per_frame_update(BattleObject *object, u32 incoming_word);
CollisionResultsRegs process_collision_results(u32 preserved_value, BattleObject *object);
void handle_collision_and_status_tick(BattleObject *object, u32 effect_arg, u32 alliance_stat_value);
void nullsub_106_impl(void);
u32 check_ai_tier(BattleObject *object, u32 incomingDifficulty);
void do_nothing_battleObject_doNothingStub_80FAE5C(void);
void do_nothing_81003A8(void);
void return_immediately_ai_emptyFunc_80F2A1E(void);
void reserve_saved_panel_and_freeze_collision(BattleObject *obj);
void sync_object_panel(BattleObject *obj);

enum {
    /* AI indices whose routines differ from the common ones */
    AI_INDEX_EMPTY_POST_ATTACK = 0,
    AI_INDEX_TIER_GATED = 5, /* own update, tier check and saved panel */
    AI_INDEX_STUB_PRE_ATTACK = 10,
    AI_INDEX_BY_MODE_FIRST = 12,
    AI_INDEX_PANEL_SYNC = 13,
    AI_INDEX_NO_OP_PRE_ATTACK = 16,
    AI_INDEX_BY_MODE_LAST = 17,
    AI_INDEX_STATUS_TICK_FIRST = 20,
    AI_INDEX_STATUS_TICK_LAST = 21,
    AI_INDEX_COUNT = 25, /* entries in each per-AI table */

    BATTLE_MODE_RESETS_COLLISION = 10
};

/* First pre-attack routine of this AI: its collision and status processing. */
static void run_collision_routine(BattleObject *object, u32 ai_index, u32 effect_arg, u32 alliance_stat_value) {
    if (ai_index == AI_INDEX_TIER_GATED) {
        run_per_frame_update(object, effect_arg);
    } else if (ai_index >= AI_INDEX_BY_MODE_FIRST && ai_index <= AI_INDEX_BY_MODE_LAST) {
        /* this routine is handed the AI's byte offset into the tables */
        process_collision_results(ai_index << 2, object);
    } else if (ai_index >= AI_INDEX_STATUS_TICK_FIRST && ai_index <= AI_INDEX_STATUS_TICK_LAST) {
        handle_collision_and_status_tick(object, effect_arg, alliance_stat_value);
    } else if (ai_index < AI_INDEX_COUNT) {
        process_collision_results_battleObject_processCollisionResults_801A9B8(object, effect_arg, alliance_stat_value);
    }
    /* an index past the table is out of domain */
}

/* Second pre-attack routine of this AI; most do nothing. */
static void run_pre_attack_routine(BattleObject *object, u32 ai_index, u32 difficulty) {
    switch (ai_index) {
    case AI_INDEX_TIER_GATED:
        check_ai_tier(object, difficulty);
        break;
    case AI_INDEX_STUB_PRE_ATTACK:
        do_nothing_battleObject_doNothingStub_80FAE5C();
        break;
    case AI_INDEX_NO_OP_PRE_ATTACK:
        do_nothing_81003A8();
        break;
    default:
        if (ai_index < AI_INDEX_COUNT) {
            nullsub_106_impl();
        }
        break;
    }
}

/* Post-attack routine of this AI; most do nothing. */
static void run_post_attack_routine(BattleObject *object, u32 ai_index) {
    switch (ai_index) {
    case AI_INDEX_EMPTY_POST_ATTACK:
        return_immediately_ai_emptyFunc_80F2A1E();
        break;
    case AI_INDEX_TIER_GATED:
        reserve_saved_panel_and_freeze_collision(object);
        break;
    case AI_INDEX_PANEL_SYNC:
        sync_object_panel(object);
        break;
    default:
        if (ai_index < AI_INDEX_COUNT) {
            nullsub_106_impl();
        }
        break;
    }
}

/* Per-frame update of a table-driven enemy AI:
 * run its two pre-attack routines, the extra Battle Mode 10 step, the attack
 * driver with this AI's attack data, its post-attack routine, count down the
 * chip lockout timer, then present the collision data.
 * Returns the battle object. */
static BattleObject *run_table_driven_ai(BattleObject *object, u32 effect_arg, u32 alliance_stat_value) {
    u32 ai_index = object->AIDataPtr->AIIndex;

    run_collision_routine(object, ai_index, effect_arg, alliance_stat_value);
    run_pre_attack_routine(object, ai_index, effect_arg);

    if (get_battle_mode() == BATTLE_MODE_RESETS_COLLISION) {
        reset_collision_state_sub_800E9FA(object);
    }

    update_ai_object(ai_step_tables[ai_index], object, ai_index << 2);

    run_post_attack_routine(object, ai_index);

    /* Count the chip lockout timer down to zero. */
    AIData *ai_data = object->AIDataPtr;
    if (ai_data->ChipLockoutTimer != 0) {
        ai_data->ChipLockoutTimer--;
    }

    /* the collision presentation receives the AI data address as its flags word */
    present_collision_data(object);
    return object;
}

void update_table_driven_ai(BattleObject *object) {
    /* this entry has no effect argument or alliance stat value to hand on */
    run_table_driven_ai(object, 0, 0);
}

/* battleObject_runTableDrivenAiTick_80F2354(r5 = battle object) */
Next battleObject_runTableDrivenAiTick_80F2354(void) {
    u32 caller_r6 = R6, caller_r7 = R7;
    u32 saved_r4 = R4;
    R4 = G(BattleObject, R5)->AIDataPtr->AIIndex << 2; /* the routines find the AI's table offset here */
    BattleObject *object = run_table_driven_ai(G(BattleObject, R5), R2, R6);
    R5 = (u32)(uintptr_t)object;
    R4 = saved_r4;
    R6 = caller_r6, R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_106 ── */
/* Empty function: just returns to the caller. The typed helper exists only
 * to give the thin adapter something to call without touching registers. */
void nullsub_106_impl(void) {
    /* no-op */
}

/* nullsub_106: empty function that just returns to caller.
 * inputs: lr
 * outputs: -
 * clobbers: -
 * preserved: - */
Next nullsub_106(void) {
    nullsub_106_impl();
    RETURN_TO_CALLER();
}

/* ── ai_runScriptStepAttack ── */
void step_attack9_script(Rec_step_attack9_script_attackVars *attackVars, u8 *aiState, BattleObject *object);
void clear_ai_script_id(u8 *ai_state);
AIDataFlags read_ai_data_flags(BattleObject *battle_object);
u32 use_chip_attack(u32 chip_flags, u32 use_delay, u32 difficulty_tier, BattleObject *battle);

enum {
    /* byte offsets into the attack script handler table */
    SCRIPT_STEP_ATTACK9 = 0,
    SCRIPT_STEP_CLEAR_ID = 4,

    ATTACK_REQUEST_FLAGS = 0x600, /* AI flag bits that ask for a chip attack */
    CHIP_USE_NO_DELAY = 0,
    CHIP_USE_BASE_TIER = 0
};

/* Run the attack AI's script-step handler for the current script, then fire the
 * chip attack if the AI flags request one. */
static void run_attack_script_step(Rec_step_attack9_script_attackVars *attack_vars, BattleObject *battle,
                                   u8 *ai_state) {
    switch (*ai_state) {
    case SCRIPT_STEP_ATTACK9:
        step_attack9_script(attack_vars, ai_state, battle);
        break;
    case SCRIPT_STEP_CLEAR_ID:
        clear_ai_script_id(ai_state);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }

    AIDataFlags info = read_ai_data_flags(battle);
    if (info.flags & ATTACK_REQUEST_FLAGS) {
        use_chip_attack(info.flags, CHIP_USE_NO_DELAY, CHIP_USE_BASE_TIER, battle);
    }
}

/* ai_runScriptStepAttack: 080F29D8-080F2A04 */
Next ai_runScriptStepAttack(void) {
    u32 saved_r4 = R4, object = R5, ai_state = R6, saved_r7 = R7;
    run_attack_script_step(G(Rec_step_attack9_script_attackVars, saved_r7), G(BattleObject, object), G(u8, ai_state));
    R4 = saved_r4, R5 = object, R6 = ai_state, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_scriptStepAttack9 ── */
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    ATTACK_STEP_TIMER_INIT = 0xFF, /* step timer value set when the attack is queued */
    SCRIPT_QUEUED_ATTACK = 9,      /* attack this script step starts on the object */
    SCRIPT_STEP_AFTER_ATTACK = 4   /* AI script step that follows the queued attack */
};

/* ai_scriptStepAttack9: 080F2A04-080F2A16 THUMB, bn6f asm31.s:137082 Resets the attack script's step
 * timer, starts the script's attack on the object, then moves the AI state to the next script step. */
void step_attack9_script(Rec_step_attack9_script_attackVars *attackVars, u8 *aiState, BattleObject *object) {
    attackVars->StepTimer = ATTACK_STEP_TIMER_INIT;
    set_attack_zero(SCRIPT_QUEUED_ATTACK, object);
    *aiState = SCRIPT_STEP_AFTER_ATTACK;
}

Next ai_scriptStepAttack9(void) {
    step_attack9_script(G(Rec_step_attack9_script_attackVars, R7), G(u8, R6), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_clearScriptId_80F2A16 ── */
/* Clear the AI state's script id (a byte at oAIState_ScriptId). */
void clear_ai_script_id(u8 *ai_state) {
    *ai_state = 0;
}

Next ai_clearScriptId_80F2A16(void) {
    clear_ai_script_id(G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── ai_emptyFunc_80F2A1E ── */
/* ai_emptyFunc_80F2A1E (080F2A1E): a bare return stub. The original pushes LR and pops it
 * straight into PC, so it does nothing except return to the caller. The data
 * tables after it belong to other code and are not part of this function. */
void return_immediately_ai_emptyFunc_80F2A1E(void) {
    /* Intentionally empty: the caller's return address is already in LR. */
}

/* ai_emptyFunc_80F2A1E(lr = return address) -> nothing */
Next ai_emptyFunc_80F2A1E(void) {
    return_immediately_ai_emptyFunc_80F2A1E();
    RETURN_TO_CALLER();
}
