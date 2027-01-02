/*
 * battle/enemies/falzar_ai.c
 * The AI of Falzar.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_falzar_dispatchScript_81054B8 ── */
AttackResult_sub_81054D8 ai_choose_attack_sub_81054D8(BattleObject *battle_obj, AIState *ai_state, AIAttackVars *arg7,
                                                      u32 entry_r3);

enum {
    AI_STATE_SLOT_SIZE = 0x20,
    /* byte offsets into the script handler table */
    SCRIPT_ADVANCE_TURN_AND_ATTACK = 0
};

/* AI data of the Falzar object, layout as this function uses it */
typedef struct {
    u8 pad_00[0x80];
    union {
        AIState State;
        u8 pad_80[AI_STATE_SLOT_SIZE];
    } stateSlot;
    u8 unk_A0; /* start of the AI work area */
} FalzarAIData;

/* Run the AI script selected by this battle object's AI state.
 * passedValue goes to the script, which hands back its own version of it. */
static AttackResult_sub_81054D8 run_object_ai_script_sub_81054B8(BattleObject *battleObject, u32 passedValue) {
    FalzarAIData *aiData = (FalzarAIData *)battleObject->AIDataPtr;
    AIState *aiState = &aiData->stateSlot.State;
    AttackResult_sub_81054D8 result = {0};

    /* the script id is used directly as a byte offset into the handler table */
    switch (aiState->ScriptId) {
    case SCRIPT_ADVANCE_TURN_AND_ATTACK:
        result = ai_choose_attack_sub_81054D8(battleObject, aiState, (AIAttackVars *)&aiData->unk_A0, passedValue);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return result;
}

/* ai_falzar_dispatchScript_81054B8(r5 = battle object) */
Next ai_falzar_dispatchScript_81054B8(void) {
    u32 savedR6 = R6, savedR7 = R7;
    AttackResult_sub_81054D8 result = run_object_ai_script_sub_81054B8(G(BattleObject, R5), R3);
    R5 = result.r5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_falzar_advanceTurnAndStartAttack_81054D8 ── */
PositiveRngResult step_positive_rng(void);
AIAttackVars *start_ai_attack_battle_aiStartAttack(BattleObject *object, AIAttackVars *aiVars, u32 incomingDifficulty,
                                                   const u8 *timingTables);
void init_attack_vars_and_target_player(AIAttackVars *attack, BattleObject *object);
void start_panel_scan_attack(BattleObject *object, AIAttackVars *vars, u32 incomingDifficulty);
void init_falzar_attack0A(BattleObject *object, AIAttackVars *ai);
AIAttackVars *start_timing_attack(AIAttackVars *attackVars, BattleObject *owner, u32 incomingDifficulty);
void start_panel_choose_attack_sub_8105770(BattleObject *obj, AIAttackVars *attackVars);

enum {
    TURNS_BETWEEN_ATTACKS = 2,     /* calls that use attack 9 before another attack is picked */
    ROLLED_ATTACKS_PER_CYCLE = 2,  /* random picks before the step counter is checked */
    OPENING_ATTACKS_PER_CYCLE = 2, /* uses of attack 0xA before the HP check */
    ATTACK_ROLL_MASK_ai_falzar_advanceTurnAndStartAttack_81054D8 = 0xF, /* the roll is one of 16 values */
    TARGET_PLAYER_ROLLS = 6 /* rolls below this pick the player-targeting attack */
};

/* What the caller gets back: the passed value unchanged and the attacking object. */
static AttackResult_sub_81054D8 attack_started(BattleObject *battle_obj, u32 passed_value) {
    return (AttackResult_sub_81054D8){0, passed_value, (uintptr_t)battle_obj};
}

/* Advances Falzar's AI counters and starts exactly one attack. */
AttackResult_sub_81054D8 ai_choose_attack_sub_81054D8(BattleObject *battle_obj, AIState *ai_state, AIAttackVars *arg7,
                                                      u32 passed_value) {
    /* The callers hand over the attack variables as a number. */
    AIAttackVars *attack_vars = arg7;

    if (ai_state->TurnCounter < TURNS_BETWEEN_ATTACKS) {
        ai_state->TurnCounter++;
        start_panel_choose_attack_sub_8105770(battle_obj, attack_vars);
        return attack_started(battle_obj, passed_value);
    }
    ai_state->TurnCounter = 0;

    if (ai_state->AttackCounter < ROLLED_ATTACKS_PER_CYCLE) {
        ai_state->AttackCounter++;
        u32 roll = step_positive_rng().value & ATTACK_ROLL_MASK_ai_falzar_advanceTurnAndStartAttack_81054D8;
        if (roll < TARGET_PLAYER_ROLLS) {
            init_attack_vars_and_target_player(attack_vars, battle_obj);
        } else {
            start_panel_scan_attack(battle_obj, attack_vars, 0);
        }
        return attack_started(battle_obj, passed_value);
    }
    ai_state->AttackCounter = 0;

    if (ai_state->StepCounter < OPENING_ATTACKS_PER_CYCLE) {
        ai_state->StepCounter++;
        init_falzar_attack0A(battle_obj, attack_vars);
        return attack_started(battle_obj, passed_value);
    }
    ai_state->StepCounter = 0;

    /* Below half HP, toggle aggression; if it was already set, use the aggressive attack. */
    u32 half_max_hp = battle_obj->MaxHP >> 1;
    u32 hp = battle_obj->HP;
    if (half_max_hp > hp) {
        u32 was_aggressive = ai_state->AggressionFlag;
        ai_state->AggressionFlag = was_aggressive ^ 1;
        if (was_aggressive != 0) {
            /* The attack's timing tables are ROM data known by their label's address. */
            start_ai_attack_battle_aiStartAttack(battle_obj, attack_vars, hp, byte_8105768);
            return attack_started(battle_obj, passed_value);
        }
    }
    start_timing_attack(attack_vars, battle_obj, hp);
    return attack_started(battle_obj, passed_value);
}

Next ai_falzar_advanceTurnAndStartAttack_81054D8(void) {
    AttackResult_sub_81054D8 result =
        ai_choose_attack_sub_81054D8(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R3);
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── battle_initBigEnemyHpAndHidePanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
/* generated wrapper: battle_getAiDifficultyTier_800FE36 calls its typed function get_ai_difficulty_tier directly (C values, no guest registers) */
static inline u32 call_battle_getAiDifficultyTier_800FE36_battle_initBigEnemyHpAndHidePanels(
    BattleObject *battleObject) {
    return get_ai_difficulty_tier(battleObject, 0).tier;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 link_big_enemy_subobject(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_battle_initBigEnemyHpAndHidePanels(u32 panel_x, u32 panel_y,
                                                                               ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

u32 hide_panel(u32 panelX, u32 panelY);

/* battle_initBigEnemyHpAndHidePanels: 08105554-081055D4 THUMB
 * Big enemies: set HP from a per-difficulty table, play the init animation,
 * link the subobject, then reserve and hide the panels of the three columns
 * that this alliance uses, in all three rows. */

enum { BIG_ENEMY_INIT_ANIM = 0x14, BIG_ENEMY_PANEL_COLUMNS = 3, BIG_ENEMY_PANEL_ROWS = 3 };

/* Reserve one panel, then hide it. Returns what hiding the panel yields. */
static u32 reserve_and_hide_panel(u32 panelX, u32 panelY, ObjectHeader *battleObject) {
    call_object_reservePanel_battle_initBigEnemyHpAndHidePanels(panelX, panelY, battleObject);
    return hide_panel(panelX, panelY);
}

/* Returns the value left by hiding the last panel. */
static u32 init_big_enemy_hp_and_hide_panels(BattleObject *battleObject, u32 subobjectParams) {
    /* HP is a halfword table indexed by the AI difficulty tier. */
    u32 difficultyTier = call_battle_getAiDifficultyTier_800FE36_battle_initBigEnemyHpAndHidePanels(battleObject);
    u16 hp = byte_81055CC[difficultyTier];
    battleObject->HP = hp;
    battleObject->MaxHP = hp;

    battleObject->CurAnim = BIG_ENEMY_INIT_ANIM;
    call_sprite_setAnimation(BIG_ENEMY_INIT_ANIM, (ObjectHeader *)battleObject);
    AnimLoadResult anim = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)battleObject);

    /* The linker takes the values left by the animation load as its inputs. */
    battleObject->ExtraWord60 =
        link_big_enemy_subobject(anim.palette_row, anim.sum, anim.subframe, subobjectParams, battleObject);

    /* The panel columns come from the table part selected by the alliance. */
    u32 hideResult = 0;
    for (u32 column = 0; column < BIG_ENEMY_PANEL_COLUMNS; column++) {
        u32 panelX = byte_81055C0[battleObject->Alliance * BIG_ENEMY_PANEL_COLUMNS + column];
        for (u32 panelY = 1; panelY <= BIG_ENEMY_PANEL_ROWS; panelY++) {
            hideResult = reserve_and_hide_panel(panelX, panelY, (ObjectHeader *)battleObject);
        }
    }
    return hideResult;
}

/* battle_initBigEnemyHpAndHidePanels(r4 = subobject params, r5 = battle object) -> r3 */
Next battle_initBigEnemyHpAndHidePanels(void) {
    u32 saved_r5 = R5;
    R3 = init_big_enemy_hp_and_hide_panels(G(BattleObject, R5), R4);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_81055D4 ── */
/*
 * sub_81055D4: Proposed name: aiAttack_finishSlideInAndFreeObjects_81055D4. Ends a slide-in attack by resetting
 * collision, status, facing and timer, and freeing the attack's auxiliary objects.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (081055D4-08105618
 * THUMB, bn6f asm31.s:178593). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_81055D4_typed) */
static Next L_sub_81055D4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 081055D4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 081055D6: pop {pc} */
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
static void sub_81055D4_typed(void) {
    u32 return_address = LR;
    run(L_sub_81055D4);
    LR = return_address;
}

/*
 * sub_81055D4() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_81055D4(void) {
    sub_81055D4_typed();
    return DONE;
}

/* ── battleObject_actionFlinchAnim20 ── */
u32 update_flinch(u32 aiContext, BattleObject *object, u32 actor, u32 actorData);

enum {
    FLINCH_OVERRIDE_ANIM = 0x14 /* animation this flinch variant forces on the object */
};

/* Run the flinch action, then replace the object's animation with this variant's. */
static void set_flinch_anim20(u32 aiContext, BattleObject *object, u32 actor, u32 actorData) {
    update_flinch(aiContext, object, actor, actorData);
    object->CurAnim = FLINCH_OVERRIDE_ANIM;
}

/* battleObject_actionFlinchAnim20(r4, r5 = object, r7, r8)
 * The original pushes and pops r4, so the callee's use of r4 is undone here. */
Next battleObject_actionFlinchAnim20(void) {
    u32 saved_r4 = R4, object = R5;
    set_flinch_anim20(saved_r4, G(BattleObject, object), R7, R8);
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_actionParalyzeSetAnim14 ── */
ParalysisResult update_paralysis(u32 actorContext, BattleObject *object, u32 aiContext, u32 battleContext,
                                 u32 timerWord, u32 dataAddress, bool overflow);

enum { PARALYZE_ANIM = 0x14 };

/* Run the shared paralyze action step, then show the paralyze animation on the battle object. */
static void paralyze_and_set_anim(u32 actor_context, BattleObject *object, u32 ai_context, u32 battle_context,
                                  u32 timer_word, u32 data_address, bool overflow) {
    update_paralysis(actor_context, object, ai_context, battle_context, timer_word, data_address, overflow);

    object->CurAnim = PARALYZE_ANIM;
}

Next battleObject_actionParalyzeSetAnim14(void) {
    u32 kept_actor_context = R4;
    paralyze_and_set_anim(R4, G(BattleObject, R5), R7, R8, R2, R3, OVERFLOW_FLAG());
    R4 = kept_actor_context;
    RETURN_TO_CALLER();
}

/* ── battle_recoverToPanelSetAnim ── */
/* Runs the recover-to-panel phase: resets the object and snaps it back onto its reserved panel. */
RecoverResult recover_to_panel_phase(u32 aiArg4, BattleObject *obj, u32 aiArg7, u32 aiArg8, bool v);

enum {
    ANIM_RECOVER_TO_PANEL = 0x14, /* animation the object takes after the recovery phase */
};

/* Run the recover-to-panel phase, then set the object's animation to the
 * recover-to-panel animation. Returns what the phase handed back. */
static RecoverResult set_recover_to_panel_anim(u32 aiArg4, BattleObject *obj, u32 aiArg7, u32 aiArg8, bool overflowIn) {
    RecoverResult phase = recover_to_panel_phase(aiArg4, obj, aiArg7, aiArg8, overflowIn);

    obj->CurAnim = ANIM_RECOVER_TO_PANEL;
    return phase;
}

Next battle_recoverToPanelSetAnim(void) {
    u32 saved_r4 = R4;
    RecoverResult res = set_recover_to_panel_anim(R4, G(BattleObject, R5), R7, R8, OVERFLOW_FLAG());
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_jumpAnimStep ── */
JumpLandResult jump_land_step(u32 r4, BattleObject *object, u32 r7, u32 r8, bool overflow);

enum {
    ANIM_JUMP_LAND = 0x14, /* animation the object switches to once its jump landing has run */
};

/* Run one tick of the object's jump landing, then set its current animation.
 * Returns what the landing step produced. */
static JumpLandResult start_jump_land_anim(u32 aiData, BattleObject *object, u32 jumpData, u32 collisionData,
                                           bool overflow) {
    JumpLandResult landing = jump_land_step(aiData, object, jumpData, collisionData, overflow);
    object->CurAnim = ANIM_JUMP_LAND;
    return landing;
}

Next battle_jumpAnimStep(void) {
    u32 saved_r4 = R4;
    JumpLandResult landing = start_jump_land_anim(R4, G(BattleObject, R5), R7, R8, OVERFLOW_FLAG());
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_getTierByteAllOnes_8105648 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_8105648(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Look up a value for this object in this routine's 4-entry table (all entries are 1)
 * using ai_getTableByteByDifficultyTier_800FE28, and return what it picks. */
u32 lookup_object_value_sub_8105648(BattleObject *object) {
    return call_sub_800FE28_sub_8105648(dword_8105658, object);
}

/* ai_getTierByteAllOnes_8105648(r5 = object) -> r0 */
Next ai_getTierByteAllOnes_8105648(void) {
    R0 = lookup_object_value_sub_8105648(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_readFalzarAttackTierParams_810565C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_810565C(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

enum { FALZAR_ATTACK_PARAM_COUNT = 4, FALZAR_TIERS_PER_PARAM = 4 };

/* Read each Falzar attack parameter at the enemy's AI difficulty tier. */
struct Quad query_table_quad(BattleObject *tier_source) {
    struct Quad attack;

    for (u32 i = 0; i < FALZAR_ATTACK_PARAM_COUNT; ++i) {
        u8 *valuesByTier = &byte_8105694[i * FALZAR_TIERS_PER_PARAM];
        attack.params[i] = call_sub_800FE28_sub_810565C(valuesByTier, tier_source);
    }

    return attack;
}

/* ai_readFalzarAttackTierParams_810565C(r5) -> r0, r1, r2, r3 */
Next ai_readFalzarAttackTierParams_810565C(void) {
    struct Quad results = query_table_quad(G(BattleObject, R5));
    R0 = results.params[0];
    R1 = results.params[1];
    R2 = results.params[2];
    R3 = results.params[3];
    RETURN_TO_CALLER();
}

/* ── ai_readFalzarAttackTierParams3_81056A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* ai_getTableByteByDifficultyTier_800FE28 reads one byte of the AI difficulty tier table: tierValue is that byte. */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_81056A4(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Three tier values, returned together. */

enum {
    TIER_ENTRY_SIZE_sub_81056A4 = 4,                       /* bytes per word-spaced entry of byte_81056D0 */
    TIER_ENTRY_2_OFFSET = TIER_ENTRY_SIZE_sub_81056A4 * 2, /* offset of the third entry */
};

/* Looks up three consecutive word-spaced entries of byte_81056D0,
 * each by the attacker's AI difficulty tier. Returns the three results in order. */
Table3Values lookup_three_table_entries(BattleObject *attacker) {
    Table3Values out;
    u8 *table = byte_81056D0;

    out.tier0 = call_sub_800FE28_sub_81056A4(table, attacker);
    out.tier1 = call_sub_800FE28_sub_81056A4(&table[TIER_ENTRY_SIZE_sub_81056A4], attacker);
    out.tier2 = call_sub_800FE28_sub_81056A4(&table[TIER_ENTRY_2_OFFSET], attacker);
    return out;
}

/* ai_readFalzarAttackTierParams3_81056A4(attacking object = R5) -> three tier values in R0, R1, R2 */
Next ai_readFalzarAttackTierParams3_81056A4(void) {
    Table3Values t = lookup_three_table_entries(G(BattleObject, R5));
    R0 = t.tier0;
    R1 = t.tier1;
    R2 = t.tier2;
    RETURN_TO_CALLER();
}

/* ── battle_getAiAttackStats ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* tier_byte: the byte looked up in the AI difficulty tier table; lookup_extra: the second result (r2) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_getAiAttackStats(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* ROM table of AI attack stats, one byte per difficulty tier; layout as this function uses it. */
/* Look up the attack's duration, boost and cycle timer for the AI's difficulty tier, in that order. */
AiAttackStats load_ai_attack_stats(AiAttackStatTable *table, BattleObject *tier_source) {
    AiAttackStats stats;
    stats.duration = call_sub_800FE28_battle_getAiAttackStats(table->duration, tier_source);
    stats.boost = call_sub_800FE28_battle_getAiAttackStats(table->boost, tier_source);
    stats.cycle_timer = call_sub_800FE28_battle_getAiAttackStats(table->cycle_timer, tier_source);
    return stats;
}

/* battle_getAiAttackStats: 081056DC-08105714 THUMB
 *   inputs:  r5 lr
 *   outputs: r0 r1 r2
 *   clobbers: nz c v lr
 *   preserved: - */
Next battle_getAiAttackStats(void) {
    AiAttackStats stats = load_ai_attack_stats(G(AiAttackStatTable, A_byte_8105708), G(BattleObject, R5));
    R0 = stats.duration;
    R1 = stats.boost;
    R2 = stats.cycle_timer;
    RETURN_TO_CALLER();
}

/* ── battle_aiGetAttackTimings ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_aiGetAttackTimings(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* battle_aiGetAttackTimings: reads the three attack timing values for the AI.
 * The table at byte_8105740 holds one row of per-difficulty-tier bytes for each
 * of duration, boost and cycles; ai_getTableByteByDifficultyTier_800FE28 picks the byte of each row that
 * matches the AI's tier. Returns the three values. */

/* offsets of each timing value's row in the attack timing table */
enum {
    ATTACK_TIMING_DURATION_OFFSET = 0,
    ATTACK_TIMING_BOOST_OFFSET = 4,
    ATTACK_TIMING_CYCLES_OFFSET = 8,
};

AttackTimings get_attack_timings(BattleObject *tier_source) {
    AttackTimings timings;
    timings.duration =
        call_sub_800FE28_battle_aiGetAttackTimings(&byte_8105740[ATTACK_TIMING_DURATION_OFFSET], tier_source);
    timings.boost = call_sub_800FE28_battle_aiGetAttackTimings(&byte_8105740[ATTACK_TIMING_BOOST_OFFSET], tier_source);
    timings.cycles =
        call_sub_800FE28_battle_aiGetAttackTimings(&byte_8105740[ATTACK_TIMING_CYCLES_OFFSET], tier_source);
    return timings;
}

/* battle_aiGetAttackTimings(AI object) -> duration, boost, cycles (in the output registers) */
Next battle_aiGetAttackTimings(void) {
    AttackTimings timings = get_attack_timings(G(BattleObject, R5));
    R0 = timings.duration;
    R1 = timings.boost;
    R2 = timings.cycles;
    RETURN_TO_CALLER();
}

/* ── battle_aiGetAttack4Timing ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The timing data holds two 4-byte tier tables, one right after the other. */
#define ATTACK4_TIMING_TABLE_SIZE 4

/* Look up both timing values for the AI's fourth attack. The difficulty tier
 * lookup picks the entry of each table that applies to the battle object. */
Attack4Timing get_attack4_timing(const u8 *timing_tables, BattleObject *battle_object) {
    Attack4Timing timing;

    timing.duration = read_ai_tier_byte(timing_tables, battle_object);
    timing.boost = read_ai_tier_byte(timing_tables + ATTACK4_TIMING_TABLE_SIZE, battle_object);
    return timing;
}

/* battle_aiGetAttack4Timing(battle object) -> first result: duration, second result: boost */
Next battle_aiGetAttack4Timing(void) {
    Attack4Timing timing = get_attack4_timing(G(u8, A_byte_8105768), G(BattleObject, R5));
    R0 = timing.duration;
    R1 = timing.boost;
    RETURN_TO_CALLER();
}

/* ── ai_falzar_startAttack9WithPanelPicker_8105770 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 lookup_object_value_sub_8105648(BattleObject *object);
/* generated wrapper: ai_getTierByteAllOnes_8105648 calls its typed function lookup_object_value_sub_8105648 directly (C values, no guest registers) */
static inline u32 call_sub_8105648(BattleObject *object) {
    return lookup_object_value_sub_8105648(object);
}

void start_attack4(u32 action, u32 object);
/* generated wrapper: object_setAttack4 calls its typed function start_attack4 directly (C values, no guest registers) */
static inline void call_object_setAttack4_sub_8105770(u32 action, u32 object) {
    start_attack4(action, object);
}

enum {
    FALZAR_PANEL_ATTACK_ACTION = 9 /* attack action used with the random target panel picker */
};

/* Start this attack: install its panel-choose callback, set the attack's duration,
 * and switch the object to the Falzar panel attack action. */
void start_panel_choose_attack_sub_8105770(BattleObject *obj, AIAttackVars *attackVars) {
    attackVars->PanelChooseCallback = A_ai_pickRandomFalzarTargetPanel_8106418 + 1;
    attackVars->AttackDuration = call_sub_8105648(obj);
    call_object_setAttack4_sub_8105770(FALZAR_PANEL_ATTACK_ACTION, (uintptr_t)obj);
}

/* ai_falzar_startAttack9WithPanelPicker_8105770(r5 = battle object, r7 = AI attack vars) */
Next ai_falzar_startAttack9WithPanelPicker_8105770(void) {
    start_panel_choose_attack_sub_8105770(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_falzarInitAttack0A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
/* generated wrapper: battle_getAiDifficultyTier_800FE36 calls its typed function get_ai_difficulty_tier directly (C values, no guest registers) */
static inline u32 call_battle_getAiDifficultyTier_800FE36_battle_falzarInitAttack0A(BattleObject *battleObject) {
    return get_ai_difficulty_tier(battleObject, 0).tier;
}

AIAttackVars *battle_ai_store_attack_damage(u32 attack_index, BattleObject *battle_object);
/* generated wrapper: battle_aiLoadAttackParams calls its typed function battle_ai_store_attack_damage directly (C values, no guest registers) */
static inline void call_battle_aiLoadAttackParams_battle_falzarInitAttack0A(u32 attack_index,
                                                                            BattleObject *battle_object) {
    battle_ai_store_attack_damage(attack_index, battle_object);
}

struct Quad query_table_quad(BattleObject *tier_source);

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_battle_falzarInitAttack0A(u32 alliance) {
    return find_player_actor(alliance).actor;
}

u32 set_attack_zero(u32 attack, BattleObject *object);

/* Order of the four tier-dependent values in Falzar's attack parameter table */
enum {
    PARAM_ATTACK_DURATION = 0,
    PARAM_ATTACK_BOOST = 1,
    PARAM_TIMER_OR_CYCLES = 2,
    PARAM_SUB_STEP = 3,
};

enum {
    FALZAR_ATTACK_ACTION = 0x0A, /* action state that runs this attack */
};

/* battle_falzarInitAttack0A: sets up Falzar's AI attack variables and starts the attack.
 * object: Falzar's battle object, ai: its AI attack variables. */
void init_falzar_attack0A(BattleObject *object, AIAttackVars *ai) {
    /* Store the AI difficulty tier and clear the hit element flags */
    ai->AttackVariant = call_battle_getAiDifficultyTier_800FE36_battle_falzarInitAttack0A(object);
    ai->HitElementFlags = 0;

    /* Panel-choose callback (Thumb address with the low bit set) */
    ai->PanelChooseCallback = A_battle_getSideCenterPanel_81064C4 + 1;

    /* Load the attack parameters for attack 0 */
    call_battle_aiLoadAttackParams_battle_falzarInitAttack0A(0, object);

    /* Copy the tier's attack timing parameters into the AI variables */
    struct Quad tier_params = query_table_quad(object);
    ai->AttackDuration = tier_params.params[PARAM_ATTACK_DURATION];
    ai->AttackBoost2 = tier_params.params[PARAM_ATTACK_BOOST];
    ai->TimerOrCycles = tier_params.params[PARAM_TIMER_OR_CYCLES];
    ai->SubStepIndex = tier_params.params[PARAM_SUB_STEP];

    /* The scratch variable holds the address of the object's extra word */
    ai->ScratchVarWord = (uintptr_t)&object->ExtraWord64;

    /* Target the opposing side's player object (alliance flipped) */
    u32 opposing_alliance = object->Alliance ^ 1;
    BattleObject *target = call_battle_findPlayer_battle_falzarInitAttack0A(opposing_alliance);
    ai->TargetObjectPtr = target;

    /* Start the attack on the battle object */
    set_attack_zero(FALZAR_ATTACK_ACTION, object);
}

/* battle_falzarInitAttack0A: thin adapter. Arguments come in r5 (object) and r7 (ai). */
Next battle_falzarInitAttack0A(void) {
    init_falzar_attack0A(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_startPanelScanAttack_81057C0 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *battle_ai_store_attack_damage(u32 attack_index, BattleObject *battle_object);
Table3Values lookup_three_table_entries(BattleObject *attacker);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum { PANEL_SCAN_HIT_ELEMENT_FLAGS = 0x20, PANEL_SCAN_ATTACK_ACTION = 0xB };

/* Start the panel-scan attack for one AI object: roll its difficulty tier and
 * attack parameters, arm the panel-choice callback, and target the opposing
 * side's player object. */
void start_panel_scan_attack(BattleObject *object, AIAttackVars *vars, u32 incomingDifficulty) {
    vars->AttackVariant = get_ai_difficulty_tier(object, incomingDifficulty).tier;

    vars->HitElementFlags = PANEL_SCAN_HIT_ELEMENT_FLAGS;
    vars->PanelChooseCallback = A_battle_scanOwnRowForPanel + 1;

    battle_ai_store_attack_damage(1, object);

    Table3Values timing = lookup_three_table_entries(object);
    vars->AttackDuration = timing.tier0;
    vars->AttackBoost2 = timing.tier1;
    vars->TimerOrCycles = timing.tier2;

    /* Target the player on the opposing side. */
    vars->TargetObjectPtr = find_player_actor(object->Alliance ^ 1).actor;

    set_attack_zero(PANEL_SCAN_ATTACK_ACTION, object);
    /* Setting the action leaves the cleared attack slot value behind for callers. */
}

/* aiAttack_startPanelScanAttack_81057C0 (r5 = battle object, r7 = AI attack vars) */
Next aiAttack_startPanelScanAttack_81057C0(void) {
    start_panel_scan_attack(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initVarsAndTargetPlayer_81057F4 ── */
PlayerSearch search_player_actor(u32 alliance, u32 version);
AIAttackVars *battle_ai_store_attack_damage(u32 attack_index, BattleObject *battle_object);
AiAttackStats load_ai_attack_stats(AiAttackStatTable *table, BattleObject *tier_source);
enum { FALZAR_PANEL_ATTACK_INDEX = 2, FALZAR_PANEL_ATTACK_STATE = 0xC };

/* Set up the attack variables for Falzar's attack on the opposing player and start it. */
void init_attack_vars_and_target_player(AIAttackVars *attack, BattleObject *object) {
    attack->AttackVariant = get_ai_difficulty_tier(object, 0).tier;
    attack->HitElementFlags = 1;
    attack->PanelChooseCallback = A_battle_checkAllianceFixedPanel_810649E + 1;
    battle_ai_store_attack_damage(FALZAR_PANEL_ATTACK_INDEX, object);
    AiAttackStats stats = load_ai_attack_stats(falzar_attack_stats, object);
    attack->AttackDuration = stats.duration;
    attack->AttackBoost2 = stats.boost;
    attack->TimerOrCycles = stats.cycle_timer;
    attack->TargetObjectPtr = search_player_actor(object->Alliance ^ 1, stats.cycle_timer).found.actor;
    set_attack_zero(FALZAR_PANEL_ATTACK_STATE, object);
}

/* aiAttack_initVarsAndTargetPlayer_81057F4(r5 = battle object, r7 = attack vars) */
Next aiAttack_initVarsAndTargetPlayer_81057F4(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    init_attack_vars_and_target_player(G(AIAttackVars, R7), G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startTimingAttack_8105828 ── */
enum {
    TIMING_ATTACK_PARAMS_INDEX = 3, /* attack parameter set loaded for this attack */
    TIMING_ATTACK_ACTION = 0xD      /* action the owner is put into */
};

AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *battle_ai_store_attack_damage(u32 attack_index, BattleObject *battle_object);
AttackTimings get_attack_timings(BattleObject *tier_source);

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_aiAttack_startTimingAttack_8105828(u32 alliance) {
    return find_player_actor(alliance).actor;
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_aiAttack_startTimingAttack_8105828(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

/* Start the timing attack for an AI object: store its difficulty tier, the
 * attack timing values and the panel-choose callback, then target the
 * opposing alliance's player and set the attack action.
 * Returns the attack vars handed back by the attack parameter load. */
AIAttackVars *start_timing_attack(AIAttackVars *attackVars, BattleObject *owner, u32 incomingDifficulty) {
    attackVars->AttackVariant = get_ai_difficulty_tier(owner, incomingDifficulty).tier;
    attackVars->HitElementFlags = 0;
    attackVars->PanelChooseCallback = A_battle_getSideFrontCenterPanel_81064DC + 1;

    AIAttackVars *loadedVars = battle_ai_store_attack_damage(TIMING_ATTACK_PARAMS_INDEX, owner);

    AttackTimings timings = get_attack_timings(owner);
    attackVars->AttackDuration = timings.duration;
    attackVars->AttackBoost2 = timings.boost;
    attackVars->TimerOrCycles = timings.cycles;

    /* Target the player on the opposite alliance. */
    u32 targetAlliance = owner->Alliance ^ 1;
    BattleObject *target = call_battle_findPlayer_aiAttack_startTimingAttack_8105828(targetAlliance);
    attackVars->TargetObjectPtr = target;

    call_object_setAttack0_aiAttack_startTimingAttack_8105828(TIMING_ATTACK_ACTION, owner);
    return loadedVars;
}

/* r7 = attack vars, r5 = owner object, r2 = difficulty value handed to the tier lookup. */
Next aiAttack_startTimingAttack_8105828(void) {
    AIAttackVars *loadedVars = start_timing_attack(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_aiStartAttack ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *battle_ai_store_attack_damage(u32 attack_index, BattleObject *battle_object);
Attack4Timing get_attack4_timing(const u8 *timing_tables, BattleObject *battle_object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

/* battle_aiStartAttack: sets up the AI attack state for the attacking object,
 * then starts attack 0x0E after targeting the opposing player. */

enum {
    AI_INIT_FLAG_START = 0x20, /* HitElementFlags value that marks the attack as started */
    AI_ATTACK_PARAM_SET = 4,   /* attack parameter set loaded before timing */
    AI_ATTACK_SETUP_ID = 0xE   /* attack started by set_attack_zero */
};

/* Returns the AI attack vars slot that the attack parameters were stored in. */
AIAttackVars *start_ai_attack_battle_aiStartAttack(BattleObject *object, AIAttackVars *aiVars, u32 incomingDifficulty,
                                                   const u8 *timingTables) {
    /* Difficulty tier and init flag */
    AiTierResult difficulty = get_ai_difficulty_tier(object, incomingDifficulty);
    aiVars->AttackVariant = difficulty.tier;
    aiVars->HitElementFlags = AI_INIT_FLAG_START;

    /* Attack parameters and timing */
    AIAttackVars *paramSlot = battle_ai_store_attack_damage(AI_ATTACK_PARAM_SET, object);
    Attack4Timing timing = get_attack4_timing(timingTables, object);
    aiVars->AttackDuration = timing.duration;
    aiVars->AttackBoost2 = timing.boost;

    /* Keep a copy of the object's extra vars */
    aiVars->ScratchVarWord = object->ExtraWord60;

    /* Find the player on the opposing side */
    FindPlayerResult player = find_player_actor(object->Alliance ^ 1);
    aiVars->TargetObjectPtr = player.actor;

    set_attack_zero(AI_ATTACK_SETUP_ID, object);
    return paramSlot;
}

/* Thin adapter: r5 = object, r7 = AI attack vars. */
Next battle_aiStartAttack(void) {
    AIAttackVars *paramSlot =
        start_ai_attack_battle_aiStartAttack(G(BattleObject, R5), G(AIAttackVars, R7), R2, G(u8, A_byte_8105768));
    RETURN_TO_CALLER();
}

/* ── battle_aiLoadAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackParams(u32 table,
                                                                                         BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { ATTACK_TABLE_ROW_BYTES = 8 };

/* Pack the version-specific damage and extra damage into the AI attack variables. */
AIAttackVars *battle_ai_store_attack_damage(u32 attack_index, BattleObject *battle_object) {
    u32 row_offset = attack_index * ATTACK_TABLE_ROW_BYTES;
    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackParams(A_byte_81058F8 + row_offset,
                                                                                        battle_object);
    u32 extra_damage = call_battle_aiGetVersionedTableEntry_800FE12_battle_aiLoadAttackParams(
        A_byte_8105934 + row_offset, battle_object);

    AIAttackVars *attack_vars = (AIAttackVars *)battle_object->AIDataPtr->AttackVars;
    attack_vars->DamageAndExtraDamage = damage | (extra_damage << 16);
    return attack_vars;
}

/* battle_aiLoadAttackParams: r0 = attack index, r5 = battle object -> r3 = attack vars */
Next battle_aiLoadAttackParams(void) {
    R3 = (uintptr_t)battle_ai_store_attack_damage(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_runHitElementHandler_8105970 ── */
/* the handlers of off_8105984 (typed functions, called directly) */
void ai_attack_step_sub_8105994(BattleObject *battle_object, AIAttackVars *attack_vars, u32 sfx_r2);
void attack_step_sub_81059C0(BattleObject *object, AIAttackVars *attack_vars);
u32 run_attack_step_sub_8105A2C(BattleObject *object, AIAttackVars *attackVars, u32 collisionDataAddress,
                                CollisionPanelsResult *panels);
void attack_step_wait_cur_anim_14(BattleObject *obj, AIAttackVars *vars, ExitAttackResult *exit_result);
/* Selectors of off_8105984 (a byte offset; the ROM words, in order: 0x08105995, 0x081059c1, 0x08105a2d, 0x08105a73). */
enum {
    RUN_AI_ATTACK_RUN_WINDUP_TIMER_THEN_HIT_STEP_8105994 = 0,
    RUN_AI_ATTACK_RESERVE_PANEL_AND_WINDUP_STEP_81059C0 = 4,
    RUN_AI_ATTACK_START_MOVE_AND_ARM_HIT_TIMER_8105A2C = 8,
    RUN_AI_ATTACK_STEP_WAIT_CUR_ANIM14 = 12,
};

/* Run the current step of this attack. The step is a byte offset into a table of four
 * handlers; the last one waits for the current animation to finish. */
static void run_attack_step_sub_8105970(AIAttackVars *attack_vars, BattleObject *battle_object) {
    /* The disassembly names this field AttackStep, but here it selects the step. */
    u32 step_offset = attack_vars->AttackStep;

    switch (step_offset) {
    case RUN_AI_ATTACK_RUN_WINDUP_TIMER_THEN_HIT_STEP_8105994:
        ai_attack_step_sub_8105994(battle_object, attack_vars, 0);
        break;
    case RUN_AI_ATTACK_RESERVE_PANEL_AND_WINDUP_STEP_81059C0:
        attack_step_sub_81059C0(battle_object, attack_vars);
        break;
    case RUN_AI_ATTACK_START_MOVE_AND_ARM_HIT_TIMER_8105A2C: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        run_attack_step_sub_8105A2C(battle_object, attack_vars, 0, &panels);
        break;
    }
    case RUN_AI_ATTACK_STEP_WAIT_CUR_ANIM14: {
        ExitAttackResult result = ATTACK_FLAGS_KEPT;
        attack_step_wait_cur_anim_14(battle_object, attack_vars, &result);
        break;
    }
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* aiAttack_runHitElementHandler_8105970(AI attack vars in r7); r2, r5 and r6 pass through to the step handler.
 * r7 is preserved even if the handler changes it. */
Next aiAttack_runHitElementHandler_8105970(void) {
    u32 attack_vars_addr = R7;
    run_attack_step_sub_8105970(G(AIAttackVars, attack_vars_addr), G(BattleObject, R5));
    R7 = attack_vars_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runWindupTimerThenHitStep_8105994 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8105994(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Attack AI step for aiAttack_runWindupTimerThenHitStep_8105994 (bn6f 08105994-081059C0).
 * First step: mark the attack active, play the attack animation and sound, and arm the step timer.
 * Later steps: count the timer down and, when it runs out, set the attack step. */

#define ANIM_ATTACK_START_sub_8105994  0x17
#define SFX_ATTACK_START               0x1C3 /* 0xC4 + 0xFF */
#define ATTACK_STEP_FRAMES_sub_8105994 0x20
#define ATTACK_STEP_ACTIVE_sub_8105994 4

/* battle_object: the BattleObject (r5); attack_vars: the AIAttackVars block (r7);
 * sfx_r2: passed through to PlaySoundEffect as its r2 argument. */
void ai_attack_step_sub_8105994(BattleObject *battle_object, AIAttackVars *attack_vars, u32 sfx_r2) {
    u8 element;
    s32 timer;

    element = attack_vars->StepInitialized;
    if (element == 0) {
        /* First step: start the attack */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_object->CurAnim = ANIM_ATTACK_START_sub_8105994;
        call_PlaySoundEffect_sub_8105994(SFX_ATTACK_START, sfx_r2);
        attack_vars->StepTimer = ATTACK_STEP_FRAMES_sub_8105994;
        return;
    }

    /* Later steps: count the timer down (signed result, as the original's bgt tests it) */
    timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    /* Timer ran out: set the attack step.
     * Note: the machine translation wrote this to offset 0 of the block by mistake;
     * the disassembly stores it at oAIAttackVars_HitElement. */
    attack_vars->StepAndInitFlag = ATTACK_STEP_ACTIVE_sub_8105994;
}

/* aiAttack_runWindupTimerThenHitStep_8105994(r2 = sfx r2, r5 = battle object, r7 = attack vars) -> r1 r3 r5 r10 (unchanged or from callee) */
Next aiAttack_runWindupTimerThenHitStep_8105994(void) {
    ai_attack_step_sub_8105994(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_reservePanelAndWindupStep_81059C0 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* Attack step 0 of this AI object. Store the attack-started marker, check that the
 * object can move, then pick a panel with the chooser callback and reserve it.
 * If the object can't move or no panel is chosen, go back to the idle animation.
 * Once the attack has started, count down the step timer and, when it runs out,
 * advance to the next step of the attack. */

enum {
    ATTACK_WINDUP_FRAMES_aiAttack_reservePanelAndWindupStep_81059C0 = 4, /* StepTimer value after a panel is reserved */
    NEXT_ATTACK_STEP_aiAttack_reservePanelAndWindupStep_81059C0 = 8,     /* step value when the timer expires */
    ANIM_RESERVE_PANEL = 0x15, /* CurAnim while the reserved panel is targeted */
    ANIM_ATTACK_ABORT = 0x14   /* CurAnim when the attack is abandoned */
};

/* Ask the attack's chooser for a panel, with the panel flag words of the object's side.
 * Panel X is 0 if none was chosen. */
static AiPanelPosition choose_panel_sub_81059C0(BattleObject *object, AIAttackVars *attack_vars) {
    const Rec_byte_8105A1C *entry = &byte_8105A1C[object->Alliance];
    return choose_ai_target_panel(0, attack_vars->PanelChooseCallback, entry->unk_00, entry->unk_04, object,
                                  attack_vars);
}

void attack_step_sub_81059C0(BattleObject *object, AIAttackVars *attack_vars) {
    /* Attack already started: count the step timer down. */
    if (attack_vars->StepInitialized != 0) {
        s32 timer = attack_vars->StepTimer - 1;
        attack_vars->StepTimer = timer;
        if (timer <= 0) {
            attack_vars->StepAndInitFlag = NEXT_ATTACK_STEP_aiAttack_reservePanelAndWindupStep_81059C0;
        }
        return;
    }

    /* First step: mark the attack as started, then try to pick and reserve a panel. */
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;

    if (object_can_move(object)) {
        AiPanelPosition panel = choose_panel_sub_81059C0(object, attack_vars);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object->CurAnim = ANIM_RESERVE_PANEL;
            attack_vars->StepTimer = ATTACK_WINDUP_FRAMES_aiAttack_reservePanelAndWindupStep_81059C0;
            return;
        }
    }

    /* No move or no panel: abandon the attack and go back to idle. */
    object->CurAnim = ANIM_ATTACK_ABORT;
    exit_attack_state_object_exitAttackState_801171C(object);
}

Next aiAttack_reservePanelAndWindupStep_81059C0(void) {
    attack_step_sub_81059C0(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_startMoveAndArmHitTimer_8105A2C ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    MOVE_ATTACK_ANIMATION = 0x16,   /* animation shown while the object attacks from its new panel */
    MOVE_START_CLEARED_FLAGS = 0x40 /* ObjectFlags1 bit dropped when the move starts */
};

/* Start the attack: switch to the attack animation, snap the object onto its
 * destination panel, release the reservation on that panel, and start the step timer.
 * Returns the address of the object's collision data, as given by setting the moving flag. */
static u32 start_attack_sub_8105A2C(BattleObject *object, AIAttackVars *attackVars, CollisionPanelsResult *panels) {
    attackVars->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = MOVE_ATTACK_ANIMATION;

    u8 futurePanelX = object->FuturePanelX;
    u8 futurePanelY = object->FuturePanelY;
    object->PanelX = futurePanelX;
    object->PanelY = futurePanelY;

    remove_panel_reserve(futurePanelX, futurePanelY, (uintptr_t)object);
    set_coordinates_from_panels(object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);
    clear_object_flags(MOVE_START_CLEARED_FLAGS, object);
    SetFlagResult movingFlag = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
    return (uintptr_t)movingFlag.collisionData;
}

/* Count the step timer down. When it reaches zero, set AttackStep to 0xC.
 * The timer is a 16-bit field, but the signed-greater-than test is on the 32-bit
 * difference, so a stored 0 gives -1 and also sets AttackStep. */
static void tick_attack_timer_sub_8105A2C(AIAttackVars *attackVars) {
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return;
    }
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
}

/* First step of an attack (StepInitialized == 0) starts it; later steps tick the timer.
 * Returns the collision data address: set by the start step, passed through by a timer tick. */
u32 run_attack_step_sub_8105A2C(BattleObject *object, AIAttackVars *attackVars, u32 collisionDataAddress,
                                CollisionPanelsResult *panels) {
    if (attackVars->StepInitialized == 0) {
        collisionDataAddress = start_attack_sub_8105A2C(object, attackVars, panels);
    } else {
        tick_attack_timer_sub_8105A2C(attackVars);
    }
    return collisionDataAddress;
}

/* aiAttack_startMoveAndArmHitTimer_8105A2C(r5 = battle object, r7 = AI attack vars) -> r1;
 * output r3 is left by the calls */
Next aiAttack_startMoveAndArmHitTimer_8105A2C(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 returnAddress = LR;
    u32 callerR4 = R4;
    u32 callerR6 = R6;
    R1 = run_attack_step_sub_8105A2C(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = callerR4;
    R6 = callerR6;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWaitCurAnim14 ── */
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* Attack step: switch to animation 0x14 and wait for the attack's duration to
 * run out, then leave the attack state.
 * StepInitialized doubles as this step's "already started" marker.
 * exit_result is only written on the frame the attack state is left, with what
 * the exit routine hands back; while waiting it stays as the caller set it. */
void attack_step_wait_cur_anim_14(BattleObject *obj, AIAttackVars *vars, ExitAttackResult *exit_result) {
    if (vars->StepInitialized == 0) {
        /* first frame: start the animation and load the countdown */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_PANEL_WAIT;
        vars->StepTimer = vars->AttackDuration;
        return;
    }

    s32 time_left = vars->StepTimer - 1;
    vars->StepTimer = time_left;
    if (time_left <= 0) {
        *exit_result = exit_attack_state_object_exitAttackState_801171C(obj);
    }
}

/* ai_attackStepWaitCurAnim14(battle object, attack vars)
 * The result registers are only ever what object_exitAttackState leaves behind. */
Next ai_attackStepWaitCurAnim14(void) {
    ExitAttackResult result = {.ai_or_collision_data = R1, .keep_mask = 0xFFFFFFFF};
    attack_step_wait_cur_anim_14(G(BattleObject, R5), G(AIAttackVars, R7), &result);
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchStep ── */
void aiAttack_resetTargetPanelThenWindupStep(AIAttackVars *aiVars, BattleObject *battleObj, u32 sfxArg);
void reserve_panel_step(BattleObject *battle_object, AIAttackVars *attack_vars);
void drop_object_step(BattleObject *object, AIAttackVars *attack);
void charge_then_spawn_step(u32 sound_param, u32 spawn_z, BattleObject *obj, AIAttackVars *vars,
                            SpawnedBattleObject *spawn);
void falzar_attack_random_panel_step(BattleObject *object, AIAttackVars *attack);
void attack_tick_sub_8105C10(BattleObject *obj, AIAttackVars *vars, CollisionPanelsResult *panels);
void wait_then_exit_attack_sub_8105C72(BattleObject *obj, AIAttackVars *vars, ExitAttackResult *result);

/* AttackStep values (byte offsets into the handler table) */
enum {
    FALZAR_ATTACK_WIND_UP = 0,
    FALZAR_ATTACK_RESERVE = 4,
    FALZAR_ATTACK_DROP = 8,
    FALZAR_ATTACK_CHARGE = 0xC,
    FALZAR_ATTACK_RANDOM_PANEL = 0x10,
    FALZAR_ATTACK_MOVE = 0x14,
    FALZAR_ATTACK_HOLD = 0x18
};

/* Runs the current step of an attack of Falzar. */
static void dispatch_falzar_attack_step(BattleObject *object, AIAttackVars *vars, u32 sound_param, u32 spawn_z) {
    switch (vars->AttackStep) {
    case FALZAR_ATTACK_WIND_UP:
        aiAttack_resetTargetPanelThenWindupStep(vars, object, sound_param);
        break;
    case FALZAR_ATTACK_RESERVE:
        reserve_panel_step(object, vars);
        break;
    case FALZAR_ATTACK_DROP:
        drop_object_step(object, vars);
        break;
    case FALZAR_ATTACK_CHARGE: {
        SpawnedBattleObject spawn = {.z_or_pool_end = spawn_z};
        charge_then_spawn_step(sound_param, spawn_z, object, vars, &spawn);
        break;
    }
    case FALZAR_ATTACK_RANDOM_PANEL:
        falzar_attack_random_panel_step(object, vars);
        break;
    case FALZAR_ATTACK_MOVE: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        attack_tick_sub_8105C10(object, vars, &panels);
        break;
    }
    case FALZAR_ATTACK_HOLD: {
        ExitAttackResult left = {0};
        wait_then_exit_attack_sub_8105C72(object, vars, &left);
        break;
    }
    default: /* past the handler table */
        break;
    }
}

/* ai_attackDispatchStep(r5 = battle object), r7 = AI attack vars */
Next ai_attackDispatchStep(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    dispatch_falzar_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_resetTargetPanelThenWindupStep_8105AC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_aiAttack_resetTargetPanelThenWindupStep_8105AC4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Sound effect for resetting the target panel (0x0C4 + 0xFF in the original). */
#define SFX_PANEL_RESET 0x1C3

/* Frames the windup lasts before the attack step is marked. */
#define WINDUP_TIMER_FRAMES 0x20

/* One step of the attack AI. While the step-initialized flag is unset, reset the target
 * panel, start the windup animation and sound, and set the windup timer. Once it is
 * set, count the windup timer down; when it runs out, mark the attack step. */
void aiAttack_resetTargetPanelThenWindupStep(AIAttackVars *aiVars, BattleObject *battleObj, u32 sfxArg) {
    if (aiVars->StepInitialized == 0) {
        aiVars->StepInitialized = AI_STEP_INITIALIZED;
        aiVars->TargetPanelX = 0;
        aiVars->TargetPanelY = 0;
        battleObj->CurAnim = CUR_ANIM_RISING_SHOT;
        call_PlaySoundEffect_aiAttack_resetTargetPanelThenWindupStep_8105AC4(SFX_PANEL_RESET, sfxArg);
        aiVars->StepTimer = WINDUP_TIMER_FRAMES;
        return;
    }

    /* Signed on purpose: a timer already at 0 goes to -1 and counts as expired. */
    s32 remainingFrames = aiVars->StepTimer - 1;
    aiVars->StepTimer = remainingFrames;
    if (remainingFrames > 0) {
        return;
    }

    /* The original makes one 16-bit store: the low byte goes to AttackStep and the
     * high byte to StepInitialized. */
    aiVars->AttackStep = AI_ATTACK_STEP_START & 0xFF;
    aiVars->StepInitialized = AI_ATTACK_STEP_START >> 8;
}

/* Adapter: the sound argument, the battle object and the AI attack vars arrive in
 * registers. Nothing is returned in registers. */
Next aiAttack_resetTargetPanelThenWindupStep_8105AC4(void) {
    aiAttack_resetTargetPanelThenWindupStep(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── ai_attackReservePanelStep ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* ai_attackReservePanelStep: reserve the panel the attack wants, or exit the attack state. */
void reserve_panel_step(BattleObject *battle_object, AIAttackVars *attack_vars) {
    u8 attack_step = attack_vars->StepInitialized;

    if (attack_step != 0) {
        /* Already started: count the step timer down, and move on to the hit when it runs out. */
        s32 timer = attack_vars->StepTimer - 1;
        attack_vars->StepTimer = timer;
        if (timer > 0) {
            return;
        }
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return;
    }

    /* First step: mark the element as started. */
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(battle_object)) {
        /* Cannot move: end the attack. */
        battle_object->CurAnim = CUR_ANIM_PANEL_WAIT;
        exit_attack_state_object_exitAttackState_801171C(battle_object);
        return;
    }

    /* Ask the attack for its panel, and remember the callback's results. */
    AiPanelPosition chosen =
        choose_ai_target_panel(0, attack_vars->PanelChooseCallback, 0, 0, battle_object, attack_vars);
    attack_vars->AiAttackParamWord = chosen.x;
    attack_vars->PanelParamFlags2 = chosen.y;

    /* Reserve the current panel as the future panel. */
    u8 panel_x = battle_object->PanelX;
    u8 panel_y = battle_object->PanelY;
    battle_object->FuturePanelX = panel_x;
    battle_object->FuturePanelY = panel_y;
    reserve_panel(panel_x, panel_y, (ObjectHeader *)battle_object);
    clear_collision_region_object_clearCollisionRegion(battle_object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battle_object);

    battle_object->CurAnim = CUR_ANIM_COLUMN_ATTACK;
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
}

Next ai_attackReservePanelStep(void) {
    reserve_panel_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackDropObjectStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackDropObjectStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum { DROP_OBJECT_ANIMATION = 0x16, DROP_START_HEIGHT = 0x40 };

/* Place the attack object above its target panel, then wait for the hit. */
void drop_object_step(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        u32 panel_x = attack->AiAttackParamWord;
        u32 panel_y = attack->PanelParamFlags2;

        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = DROP_OBJECT_ANIMATION;
        object->PanelX = panel_x;
        object->PanelY = panel_y;

        call_object_setCoordinatesFromPanels_ai_attackDropObjectStep(object);
        update_collision_panels_object_updateCollisionPanels(object);

        object->ZCoord = DROP_START_HEIGHT << 16;
        attack->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
    } else {
        /* Test the signed countdown before truncating it to the timer field's width. */
        s32 remaining = attack->StepTimer - 1;
        attack->StepTimer = remaining;
        if (remaining <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        }
    }
}

/* ai_attackDropObjectStep: inputs r5 (battle object), r7 (attack vars). */
Next ai_attackDropObjectStep(void) {
    drop_object_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_chargeThenSpawnHelper_8105B84 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnedBattleObject spawn_linked_type41_object(u32 spawnZ, u32 spawnParams, BattleObject *owner);

enum {
    ANIM_CHARGE = 0x19,         /* animation while the attack winds up */
    ANIM_SPAWN_HELPER = 0x18,   /* animation when the helper is spawned */
    CHARGE_START_SOUND = 0x193, /* sound effect played when the charge starts */
    HELPER_SPAWN_PARAMS = 0
};

/* aiAttack_chargeThenSpawnHelper_8105B84 (bn6f 08105B84): one step of a charge-then-spawn attack.
 * First call (element not yet set): set the element, start the charge animation and sound, and arm the
 * wait timer. Later calls: count the timer down. When it reaches zero, spawn the linked object, store
 * its address at the scratch pointer, and move on. spawn is filled only on the spawn path. */
void charge_then_spawn_step(u32 sound_param, u32 spawn_z, BattleObject *obj, AIAttackVars *vars,
                            SpawnedBattleObject *spawn) {
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = ANIM_CHARGE;
        play_sound_effect(CHARGE_START_SOUND, sound_param);
        vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
        return;
    }

    /* Count down; a timer still above zero just returns. */
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    obj->CurAnim = ANIM_SPAWN_HELPER;
    *spawn = spawn_linked_type41_object(spawn_z, HELPER_SPAWN_PARAMS, obj);
    /* Read the scratch pointer after the spawn call, as the original does. */
    u32 *scratch = vars->ScratchWords;
    *scratch = (uintptr_t)spawn->object;
    /* Move on: one halfword store at AttackStep's offset. */
    vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
}

Next aiAttack_chargeThenSpawnHelper_8105B84(void) {
    u32 owner = R5;
    SpawnedBattleObject spawn = {.z_or_pool_end = R3};
    charge_then_spawn_step(R2, R3, G(BattleObject, R5), G(AIAttackVars, R7), &spawn);
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── ai_falzarAttackRandomPanelStep ── */
highlight_result highlight_panel(u32 panel, u32 arg1);
void launch_attack_at_target(BattleObject *attacker, AIAttackVars *attack);
ListedPanel pick_next_strike_panel(BattleObject *object, AIAttackVars *attack);

enum {
    CHARGE_BLINK_BIT_ai_falzarAttackRandomPanelStep = 4, /* charge count bit that hides the highlight */
    ATTACK_STEP_STRIKE_DONE = 0x14                       /* value stored after the last strike */
};

/* First frame: choose the target panel and reset the charge counter. */
static void start_random_panel_charge(BattleObject *object, AIAttackVars *attack) {
    attack->StepInitialized = AI_STEP_INITIALIZED;
    ListedPanel panel = pick_next_strike_panel(object, attack);
    attack->TargetPanelX = panel.column;
    attack->TargetPanelY = panel.row;
    attack->StepTimer = attack->TimerOrCycles;
    attack->ChargeCycles = 0;
}

/* Falzar's random-panel attack, one step a frame: pick a panel, blink its highlight while charging, then strike. This
 * repeats for as many strikes as the sub-step index says. */
void falzar_attack_random_panel_step(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        start_random_panel_charge(object, attack);
        return;
    }
    u32 charge = attack->ChargeCycles + 1;
    attack->ChargeCycles = charge;
    if ((charge & CHARGE_BLINK_BIT_ai_falzarAttackRandomPanelStep) == 0) {
        highlight_panel(attack->TargetPanelX, attack->TargetPanelY);
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left > 0) {
        return;
    }
    launch_attack_at_target(object, attack);
    if (--attack->SubStepIndex == 0) {
        attack->StepAndInitFlag = ATTACK_STEP_STRIKE_DONE;
    } else {
        attack->StepInitialized = 0; /* choose the next panel */
    }
}

/* ai_falzarAttackRandomPanelStep(r5 = battle object, r7 = attack vars) */
Next ai_falzarAttackRandomPanelStep(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    falzar_attack_random_panel_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToFuturePanelStep_8105C10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_8105C10(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_8105C10(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_8105C10(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_8105C10(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_sub_8105C10(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

u32 reset_entity_fields(BattleObject *entity);
/* generated wrapper: entity_resetTimerAndCounter_80E5410 calls its typed function reset_entity_fields directly (C values, no guest registers) */
static inline void call_entity_resetTimerAndCounter_80E5410_sub_8105C10(BattleObject *entity) {
    reset_entity_fields(entity);
}

enum {
    FUTURE_PANEL_MOVE_ANIM = 0x16,   /* animation shown when moving to the future panel */
    MOVE_CLEARED_OBJECT_FLAGS = 0x40 /* object flag bits dropped when the move starts */
};

/* One frame of the AI attack step that moves the object to its future panel.
 * First frame (StepInitialized == 0): arm the attack, move the object to its
 * future panel, release that panel's reservation, update collision and flags,
 * and start the step timer.
 * Later frames: count the step timer down; at expiry, enter the hit step.
 * The countdown path hands carriedValue back unchanged. */
void attack_tick_sub_8105C10(BattleObject *obj, AIAttackVars *vars, CollisionPanelsResult *panels) {
    if (vars->StepInitialized != 0) {
        /* signed result of (timer - 1): the timer expires at zero or below */
        s32 stepTimer = vars->StepTimer - 1;
        vars->StepTimer = stepTimer;
        if (stepTimer > 0) {
            return;
        }
        vars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
        return;
    }

    /* First frame: arm the attack and place the object on its target panel */
    vars->StepInitialized = AI_STEP_INITIALIZED;
    obj->CurAnim = FUTURE_PANEL_MOVE_ANIM;
    u32 panelX = obj->FuturePanelX;
    u32 panelY = obj->FuturePanelY;
    obj->PanelX = panelX;
    obj->PanelY = panelY;

    call_object_removePanelReserve_sub_8105C10(panelX, panelY, (uintptr_t)obj);
    call_object_setCoordinatesFromPanels_sub_8105C10(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);
    obj->ZCoord = 0;
    call_object_setCollisionRegion_sub_8105C10(1, obj);
    call_object_clearFlag_sub_8105C10(MOVE_CLEARED_OBJECT_FLAGS, obj);
    call_object_setFlag1_sub_8105C10(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;

    /* The scratch variable points to a slot that may hold an entity: if it does,
     * reset that entity's timer and empty the slot. */
    BattleObject **entitySlot = vars->ScratchObjects;
    BattleObject *entity = *entitySlot;
    if (entity == NULL) {
        return;
    }

    call_entity_resetTimerAndCounter_80E5410_sub_8105C10(entity);
    /* Reload the slot address: the reset call may have changed the scratch variable */
    BattleObject **slotAddress = vars->ScratchObjects;
    entitySlot = slotAddress;
    *entitySlot = NULL;
}

Next aiAttack_moveToFuturePanelStep_8105C10(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    attack_tick_sub_8105C10(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    RETURN_TO_CALLER();
}

/* ── aiAttack_holdTimerThenExitAttack_8105C72 ── */
/* Attack state: hold for AttackBoost2 frames, then switch to the attack exit animation
 * and leave the attack state.
 * StepInitialized is reused here as the "timer has been started" marker. */

enum {
    /* Animation ID the object plays when its attack ends (no bn6f name exists for it).
     * Not CUR_ANIM_PANEL_WAIT, which is the panel wait. */
    ATTACK_EXIT_ANIM = 0x14
};

ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* While the hold is running, the result is left as the caller set it up; once it ends, the
 * result is what leaving the attack state hands back. */
void wait_then_exit_attack_sub_8105C72(BattleObject *obj, AIAttackVars *vars, ExitAttackResult *result) {
    if (vars->StepInitialized == 0) {
        /* first frame: mark the timer as started and load the hold time */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = vars->AttackBoost2;
        return;
    }

    s32 frames_left = vars->StepTimer - 1;
    vars->StepTimer = frames_left;
    if (frames_left > 0) {
        return;
    }

    obj->CurAnim = ATTACK_EXIT_ANIM;
    *result = exit_attack_state_object_exitAttackState_801171C(obj);
}

/* aiAttack_holdTimerThenExitAttack_8105C72(r5 = battle object, r7 = AI attack vars)
 * The result registers are left as object_exitAttackState sets them, or unchanged. */
Next aiAttack_holdTimerThenExitAttack_8105C72(void) {
    ExitAttackResult result = {.ai_or_collision_data = R1, .keep_mask = 0xFFFFFFFF};
    wait_then_exit_attack_sub_8105C72(G(BattleObject, R5), G(AIAttackVars, R7), &result);
    RETURN_TO_CALLER();
}

/* ── ai_attackRunHitElementHandler_8105C96 ── */
/* the handlers of off_8105CA8 (typed functions, called directly) */
void ai_woodAttackCharge_step(u32 callerR2, BattleObject *battleObj, AIAttackVars *attackVars);
void attack_jump_to_target_panel(BattleObject *object, AIAttackVars *attack);
void ai_attack_step_windup_anim22_hit_c(BattleObject *battle_object, AIAttackVars *attack_vars,
                                        CollisionPanelsResult *panels);
void ai_attack_highlight_panels_countdown(BattleObject *battleObject, AIAttackVars *attackVars,
                                          u32 row_index_or_flip_mode);
void shake_ground_attack_tick(u32 shakeTime, u32 previousCollisionAddress, u32 soundParam, BattleObject *battleObj,
                              AIAttackVars *attackVars);
ExitAttackResult attack_step_duration_anim20_exit(BattleObject *battleObj, AIAttackVars *attackVars,
                                                  ExitAttackResult stillRunning);
/* Selectors of off_8105CA8 (a byte offset; the ROM words, in order: 0x08105cc1, 0x08105ced, 0x08105d5d, 0x08105da3, 0x08105de7, 0x08105e3d). */
enum {
    RUN_AI_WOOD_ATTACK_CHARGE = 0,
    RUN_AI_ATTACK_JUMP_TO_TARGET_PANEL = 4,
    RUN_AI_ATTACK_STEP_WINDUP_ANIM22_HIT_C = 8,
    RUN_AI_ATTACK_HIGHLIGHT_PANELS_COUNTDOWN_8105DA2 = 12,
    RUN_AI_SHAKE_GROUND_ATTACK_TICK = 16,
    RUN_AI_ATTACK_STEP_DURATION_ANIM20_EXIT = 20,
};

/* Run the per-tick handler for an attack, selected by its attack step.
 * The jump table is indexed by the raw byte value, not scaled by 4. */
static void run_attack_handler_sub_8105C96(AIAttackVars *attack_vars, BattleObject *battleObj) {
    u8 hit_element = attack_vars->AttackStep;
    switch (hit_element) {
    case RUN_AI_WOOD_ATTACK_CHARGE:
        ai_woodAttackCharge_step(0, battleObj, attack_vars);
        break;
    case RUN_AI_ATTACK_JUMP_TO_TARGET_PANEL:
        attack_jump_to_target_panel(battleObj, attack_vars);
        break;
    case RUN_AI_ATTACK_STEP_WINDUP_ANIM22_HIT_C: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        ai_attack_step_windup_anim22_hit_c(battleObj, attack_vars, &panels);
        break;
    }
    case RUN_AI_ATTACK_HIGHLIGHT_PANELS_COUNTDOWN_8105DA2:
        ai_attack_highlight_panels_countdown(battleObj, attack_vars, 0);
        break;
    case RUN_AI_SHAKE_GROUND_ATTACK_TICK:
        shake_ground_attack_tick(0, 0, 0, battleObj, attack_vars);
        break;
    case RUN_AI_ATTACK_STEP_DURATION_ANIM20_EXIT:
        attack_step_duration_anim20_exit(battleObj, attack_vars, ATTACK_FLAGS_KEPT);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* ai_attackRunHitElementHandler_8105C96(r7 = AIAttackVars) -> callee's registers */
Next ai_attackRunHitElementHandler_8105C96(void) {
    u32 saved_r5 = R5;
    run_attack_handler_sub_8105C96(G(AIAttackVars, (u32)R7), G(BattleObject, R5));
    R5 = saved_r5; /* a handler may work on another object; the caller goes on with its own */
    RETURN_TO_CALLER();
}

/* ── ai_woodAttackCharge ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ai_woodAttackCharge(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* ai_woodAttackCharge (0x08105CC0): the wood attack's charge step.
 * On the first step it marks the attack element as wood, starts the charge
 * animation and sound, and arms a 0x3C-frame timer. On later steps it counts
 * the timer down and, when it runs out, sets the attack step to wood.
 *
 * The translated C wrote AttackStep at [r7] with no offset. The disassembly
 * says [r7,#oAIAttackVars_HitElement], so that offset is used here. */

enum {
    WOOD_ELEMENT_ai_woodAttackCharge = 4,
    WOOD_CHARGE_ANIM = 0x19,
    WOOD_CHARGE_SOUND = 0x193, /* 0x94 + 0xFF in the original */
    WOOD_CHARGE_FRAMES = 0x3C
};

/* callerR2 is r2 as the caller left it; PlaySoundEffect receives it unchanged.
 * battleObj is r5 (the battle object) and attackVars is r7 (the AI attack vars). */
void ai_woodAttackCharge_step(u32 callerR2, BattleObject *battleObj, AIAttackVars *attackVars) {
    s32 timer;

    if (attackVars->StepInitialized == 0) {
        /* First step: start the charge. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = WOOD_CHARGE_ANIM;
        call_PlaySoundEffect_ai_woodAttackCharge(WOOD_CHARGE_SOUND, callerR2);
        attackVars->StepTimer = WOOD_CHARGE_FRAMES;
        return;
    }

    /* Later steps: count down. The count is a signed 32-bit compare on the
     * zero-extended halfword, matching the original's sub + bgt. */
    timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    /* Timer expired: the wood element hits. */
    attackVars->StepAndInitFlag = WOOD_ELEMENT_ai_woodAttackCharge;
}

/* Entry point: r2, r5 and r7 are the inputs. Nothing is written to registers
 * here; r1, r3, r5 and r10 are whatever the PlaySoundEffect wrapper left them. */
Next ai_woodAttackCharge(void) {
    ai_woodAttackCharge_step(R2, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackJumpToTargetPanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* After the jump has started: count the hit delay down; when it runs out, move on to the hit step. */
static void tick_jump_timer(AIAttackVars *attack) {
    s32 timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer > 0) {
        return;
    }
    attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
}

/* Gives up the jump: the object goes to its idle animation and the attack state exits. */
static void cancel_jump(BattleObject *object) {
    object->CurAnim = CUR_ANIM_PANEL_WAIT;
    exit_attack_state_object_exitAttackState_801171C(object);
}

/* On the first run, pick a panel near the target, reserve it and start the approach animation;
 * on later runs, count down to the hit. */
void attack_jump_to_target_panel(BattleObject *object, AIAttackVars *attack) {
    const Rec_byte_8105D4C *chooser_args;
    AiPanelPosition panel;

    if (attack->StepInitialized != 0) {
        tick_jump_timer(attack);
        return;
    }

    attack->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(object)) {
        cancel_jump(object);
        return;
    }

    /* Two words per alliance: the chooser's extra arguments. */
    chooser_args = &byte_8105D4C[object->Alliance];

    panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback,
                                   chooser_args->unk_00, chooser_args->unk_04, object, attack);
    if (panel.x == 0) {
        cancel_jump(object);
        return;
    }

    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    object->CurAnim = CUR_ANIM_COLUMN_ATTACK;
    attack->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
}

Next ai_attackJumpToTargetPanel(void) {
    attack_jump_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWindupAnim22HitC ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

enum {
    ANIM_ATTACK_HIT = 0x16,          /* animation shown for the hit */
    ATTACK_STEP_CLEARED_FLAGS = 0x40 /* object flag bit dropped before the move */
};

/* Attack step "windup, anim 0x22, hit C". First frame (StepInitialized == 0): move the object to the hit
 * animation, snap it onto its future panel, update panels and flags, and start the step timer. Later
 * frames: count the timer down, and once it runs out, write the next value to AttackStep and
 * StepInitialized. */
void ai_attack_step_windup_anim22_hit_c(BattleObject *battle_object, AIAttackVars *attack_vars,
                                        CollisionPanelsResult *panels) {
    if (attack_vars->StepInitialized != 0) {
        /* Count down the step timer and stay in this step while it is still positive. */
        s32 timer = attack_vars->StepTimer - 1;
        attack_vars->StepTimer = timer;
        if (timer <= 0) {
            attack_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        }
        return;
    }

    /* First frame of the step. */
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    battle_object->CurAnim = ANIM_ATTACK_HIT;

    /* Snap the object onto the panel it is moving to. */
    u8 future_x = battle_object->FuturePanelX;
    u8 future_y = battle_object->FuturePanelY;
    battle_object->PanelX = future_x;
    battle_object->PanelY = future_y;
    remove_panel_reserve(future_x, future_y, (uintptr_t)battle_object);

    set_coordinates_from_panels(battle_object);
    *panels = update_collision_panels_object_updateCollisionPanels(battle_object);

    /* Drop the old flag, then mark the object as currently moving. */
    clear_object_flags(ATTACK_STEP_CLEARED_FLAGS, battle_object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battle_object);

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
}

/* ai_attackStepWindupAnim22HitC: 08105D5C-08105DA2 THUMB. inputs: r5 (battle object), r7 (AI attack
 * vars). */
Next ai_attackStepWindupAnim22HitC(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    ai_attack_step_windup_anim22_hit_c(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R4 = caller_r4;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackHighlightPanelsCountdown_8105DA2 ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    HIGHLIGHT_BLINK_OFF_BIT_ai_attackHighlightPanelsCountdown_8105DA2 =
        4,                               /* the panels are not highlighted while this bit of the charge count is set */
    ATTACK_HIGHLIGHT_REGION_SHAPE = 0x28 /* shape of the panel region this attack highlights */
};

/* Countdown for the attack's highlight-panels phase. The first call (StepInitialized still 0) arms the
 * attack: the element is set to its default, the step timer loads the timer/cycle count and the charge
 * counter resets. Later calls tick the charge counter and, while its blink bit is clear, highlight the
 * panel region in front of the battle object. Each of these calls then counts the step timer down, and
 * when it runs out the attack moves to its next step. */
void ai_attack_highlight_panels_countdown(BattleObject *battleObject, AIAttackVars *attackVars,
                                          u32 row_index_or_flip_mode) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->TimerOrCycles;
        attackVars->ChargeCycles = 0;
        return;
    }

    u32 chargeCycles = attackVars->ChargeCycles + 1;
    attackVars->ChargeCycles = chargeCycles;

    if ((chargeCycles & HIGHLIGHT_BLINK_OFF_BIT_ai_attackHighlightPanelsCountdown_8105DA2) == 0) {
        u32 panelColumn = front_direction_of(battleObject).facing_multiplier + battleObject->PanelX;
        row_index_or_flip_mode =
            highlight_panel_region(panelColumn, battleObject->PanelY, ATTACK_HIGHLIGHT_REGION_SHAPE,
                                   battleObject->AllianceAndDirectionFlip)
                .row_index_or_flip_mode;
    }

    /* Count the step timer down. When it reaches zero or below, move on to the next step. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return;
    }
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
}

Next ai_attackHighlightPanelsCountdown_8105DA2(void) {
    ai_attack_highlight_panels_countdown(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── ai_shakeGroundAttackTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_ai_shakeGroundAttackTick(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
LinkedSpawnResult_battle_spawnObject81LinkedToSource ai_shakeGroundSpawnHit(BattleObject *attacker,
                                                                            AIAttackVars *attackVars);

/* Ground-shake attack tick. The first tick starts the attack: it sets the attack element and
 * animation, plays the quake sound, spawns the hit in front of the object, shakes the camera
 * and arms the step timer. Later ticks count down the charge cycles and the step timer, and
 * arm the attack step when the step timer runs out. */
enum {
    SHAKE_ANIM = 0x1A,
    SHAKE_SOUND = 0xF3,
    SHAKE_COUNTER_TIME = 6,
    SHAKE_CAMERA_MODE = 2,
    SHAKE_CAMERA_TIME = 0xA,
    SHAKE_CHARGE_CYCLES = 0xA,
    SHAKE_ATTACK_STEP = 0x14,
};

/* Values a tick hands back to its caller. */

/* First tick. Returns what the hit spawn hands back. */
static LinkedSpawnResult_battle_spawnObject81LinkedToSource start_shake_ground_attack(u32 soundParam,
                                                                                      u32 previousCollisionAddress,
                                                                                      BattleObject *battleObj,
                                                                                      AIAttackVars *attackVars) {
    attackVars->StepInitialized = AI_STEP_INITIALIZED;
    battleObj->CurAnim = SHAKE_ANIM;

    play_sound_effect(SHAKE_SOUND, soundParam);
    set_counter_time(SHAKE_COUNTER_TIME, battleObj, previousCollisionAddress);

    LinkedSpawnResult_battle_spawnObject81LinkedToSource spawn = ai_shakeGroundSpawnHit(battleObj, attackVars);

    /* Arm the step timer from the boost value. */
    attackVars->StepTimer = attackVars->AttackBoost2;
    call_camera_initShakeEffect_80302a8_ai_shakeGroundAttackTick(SHAKE_CAMERA_MODE, SHAKE_CAMERA_TIME);
    attackVars->ChargeCycles = SHAKE_CHARGE_CYCLES;
    return spawn;
}

/* Later ticks. Returns the shake time if the camera was shaken, else the value passed in. */
static u32 continue_shake_ground_attack(u32 shakeTime, AIAttackVars *attackVars) {
    /* Signed on purpose: the original compares the 32-bit result of the decrement. */
    s32 chargeCycles = attackVars->ChargeCycles - 1;
    attackVars->ChargeCycles = chargeCycles;
    if (chargeCycles <= 0) {
        call_camera_initShakeEffect_80302a8_ai_shakeGroundAttackTick(SHAKE_CAMERA_MODE, SHAKE_CAMERA_TIME);
        shakeTime = SHAKE_CAMERA_TIME;
        attackVars->ChargeCycles = SHAKE_CHARGE_CYCLES;
    }

    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer <= 0) {
        attackVars->StepAndInitFlag = SHAKE_ATTACK_STEP;
    }
    return shakeTime;
}

void shake_ground_attack_tick(u32 shakeTime, u32 previousCollisionAddress, u32 soundParam, BattleObject *battleObj,
                              AIAttackVars *attackVars) {
    /* Later ticks spawn nothing, so the collision address is handed back as it came in. */

    if (attackVars->StepInitialized == 0) {
        start_shake_ground_attack(soundParam, previousCollisionAddress, battleObj, attackVars);
    } else {
        continue_shake_ground_attack(shakeTime, attackVars);
    }
}

Next ai_shakeGroundAttackTick(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    shake_ground_attack_tick(R1, R3, R2, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepDurationAnim20Exit ── */
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* Attack step with a duration timer for the panel-wait animation (BN6 battle AI).
 * On the first step (StepInitialized == 0), arm the attack: set the element to its
 * default, play the panel-wait animation, and load the step timer from the attack
 * duration. Later steps count the timer down, and when it reaches zero, exit the
 * attack state.
 * Returns the exit routine's result when the step ends; while the step is still
 * running, returns the passed-in still-running result unchanged. */
ExitAttackResult attack_step_duration_anim20_exit(BattleObject *battleObj, AIAttackVars *attackVars,
                                                  ExitAttackResult stillRunning) {
    s32 stepTimer;

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_PANEL_WAIT;
        attackVars->StepTimer = attackVars->AttackDuration;
        return stillRunning;
    }

    /* Count down; the branch tests the full 32-bit result, not the stored halfword. */
    stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return stillRunning;
    }

    /* Timer expired: leave the attack state. */
    return exit_attack_state_object_exitAttackState_801171C(battleObj);
}

/* ai_attackStepDurationAnim20Exit: takes the battle object and its attack vars. */
Next ai_attackStepDurationAnim20Exit(void) {
    ExitAttackResult stillRunning = {.ai_or_collision_data = R1, .keep_mask = 0xFFFFFFFF};
    ExitAttackResult result = attack_step_duration_anim20_exit(G(BattleObject, R5), G(AIAttackVars, R7), stillRunning);
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchByHitElement ── */
/* the handlers of off_8105E74 (typed functions, called directly) */
void step_attack_step(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 sound_arg);
void ai_attack_choose_target_panel_step(BattleObject *battle_obj, AIAttackVars *attack_vars);
u32 wood_attack_move_step(BattleObject *obj, AIAttackVars *attack_vars, u32 collision_data_addr,
                          CollisionPanelsResult *panels);
SpawnChildResult_sub_80DD03A charge_shot_ai(BattleObject *attacker, AIAttackVars *attackVars, const u32 *passedParam,
                                            const u32 *firstLeftover, const u32 *secondLeftover);
ExitAttackResult ai_attack_wait_then_exit(BattleObject *battle_object, AIAttackVars *attack_vars,
                                          ExitAttackResult still_waiting);
/* Selectors of off_8105E74 (a byte offset; the ROM words, in order: 0x08105e89, 0x08105eb5, 0x08105f21, 0x08105f67, 0x08105fc3). */
enum {
    RUN_AI_ATTACK_TICK_TIMED_ELEMENT_STEP_8105E88 = 0,
    RUN_AI_ATTACK_CHOOSE_TARGET_PANEL_STEP = 4,
    RUN_AI_WOOD_ATTACK_MOVE_STEP = 8,
    RUN_AI_ATTACK_CHARGE_SHOT = 12,
    RUN_AI_ATTACK_WAIT_DURATION_THEN_EXIT_8105FC2 = 16,
};

/* Run the current step of an AI attack. The AttackStep byte holds a byte offset
 * into the handler table (one word per step). */
static void run_attack_step_ai_attackDispatchByHitElement(AIAttackVars *vars, BattleObject *battle_obj,
                                                          u32 passedParam) {
    u32 step_offset = vars->AttackStep;
    /* ROM table of step handler addresses at off_8105E74, indexed by byte offset */

    switch (step_offset) {
    case RUN_AI_ATTACK_TICK_TIMED_ELEMENT_STEP_8105E88:
        step_attack_step(battle_obj, vars, 0);
        break;
    case RUN_AI_ATTACK_CHOOSE_TARGET_PANEL_STEP:
        ai_attack_choose_target_panel_step(battle_obj, vars);
        break;
    case RUN_AI_WOOD_ATTACK_MOVE_STEP: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        wood_attack_move_step(battle_obj, vars, 0, &panels);
        break;
    }
    case RUN_AI_ATTACK_CHARGE_SHOT: {
        u32 firstLeftover = 0;
        u32 secondLeftover = 0;
        charge_shot_ai(battle_obj, vars, &passedParam, &firstLeftover, &secondLeftover);
        break;
    }
    case RUN_AI_ATTACK_WAIT_DURATION_THEN_EXIT_8105FC2:
        ai_attack_wait_then_exit(battle_obj, vars, ATTACK_FLAGS_KEPT);
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* ai_attackDispatchByHitElement(r7 = AI attack vars); r2, r5, r6 pass through to the handler */
Next ai_attackDispatchByHitElement(void) {
    run_attack_step_ai_attackDispatchByHitElement(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickTimedElementStep_8105E88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8105E88(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum { TIMED_ELEMENT_ATTACK_ANIMATION = 0x19, TIMED_ELEMENT_ATTACK_SOUND = 0x193 };

/* Start the attack animation and sound, then wait 60 frames before
 * setting the attack step. */
void step_attack_step(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 sound_arg) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_obj->CurAnim = TIMED_ELEMENT_ATTACK_ANIMATION;
        call_PlaySoundEffect_sub_8105E88(TIMED_ELEMENT_ATTACK_SOUND, sound_arg);
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
        return;
    }

    /* Check the countdown before it wraps in the timer field. */
    s32 remaining_frames = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining_frames;
    if (remaining_frames > 0) {
        return;
    }

    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* aiAttack_tickTimedElementStep_8105E88: r2 = sound argument, r5 = battle object, r7 = attack vars */
Next aiAttack_tickTimedElementStep_8105E88(void) {
    step_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── ai_attackChooseTargetPanelStep ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* Count the step timer down; when it runs out, move the attack on to its next step. */
static void tick_step_timer_ai_attackChooseTargetPanelStep(AIAttackVars *attack_vars) {
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
}

/* Give up on this target: set the waiting animation and leave the attack state. */
static void exit_attack_state_ai_attackChooseTargetPanelStep(BattleObject *battle_obj) {
    battle_obj->CurAnim = CUR_ANIM_PANEL_WAIT;
    exit_attack_state_object_exitAttackState_801171C(battle_obj);
}

/* Step of an AI attack: choose a target panel, reserve it and pin the object in place,
 * then count down before the attack's next step. */
void ai_attack_choose_target_panel_step(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    const Rec_byte_8105F10 *table_entry;
    AiPanelPosition panel;

    /* Already chosen: keep counting down the timer. */
    if (attack_vars->StepInitialized != 0) {
        tick_step_timer_ai_attackChooseTargetPanelStep(attack_vars);
        return;
    }

    attack_vars->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(battle_obj)) {
        exit_attack_state_ai_attackChooseTargetPanelStep(battle_obj);
        return;
    }

    /* The panel table entry is selected by the object's alliance. */
    table_entry = &byte_8105F10[battle_obj->Alliance];
    panel = choose_ai_target_panel(0, attack_vars->PanelChooseCallback, table_entry->unk_00, table_entry->unk_04,
                                   battle_obj, attack_vars);

    if (panel.x == 0) {
        exit_attack_state_ai_attackChooseTargetPanelStep(battle_obj);
        return;
    }

    /* Claim the chosen panel and lock the object in place. */
    battle_obj->FuturePanelX = panel.x;
    battle_obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)battle_obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battle_obj);
    battle_obj->CurAnim = CUR_ANIM_COLUMN_ATTACK;
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
}

/* Thin adapter: the battle object and its attack variables. */
Next ai_attackChooseTargetPanelStep(void) {
    ai_attack_choose_target_panel_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_woodAttackMoveStep ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    ANIM_WOOD_ATTACK_MOVE = 0x16,        /* animation shown while moving onto the target panel */
    WOOD_MOVE_CLEARED_OBJECT_FLAG = 0x40 /* object flag dropped when the move starts */
};

/* Wood attack, first step: claim the target panel, start the move animation,
 * and set the step timer. Returns the address of the object's collision data,
 * as given back by setting the "moving" flag. */
static u32 wood_attack_move_start(BattleObject *obj, AIAttackVars *attack_vars, CollisionPanelsResult *panels) {
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    obj->CurAnim = ANIM_WOOD_ATTACK_MOVE;

    u32 future_x = obj->FuturePanelX;
    u32 future_y = obj->FuturePanelY;
    obj->PanelX = future_x;
    obj->PanelY = future_y;

    remove_panel_reserve(future_x, future_y, (uintptr_t)obj);
    set_coordinates_from_panels(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);
    clear_object_flags(WOOD_MOVE_CLEARED_OBJECT_FLAG, obj);
    SetFlagResult moving_flag = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
    return (uintptr_t)moving_flag.collisionData;
}

/* Later steps: count the step timer down. When it reaches zero (or would go
 * below it), the attack lands on attack step 0xC. */
static void wood_attack_move_count_down(AIAttackVars *attack_vars) {
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
}

/* The collision data address is passed through unchanged on the count-down path. */
u32 wood_attack_move_step(BattleObject *obj, AIAttackVars *attack_vars, u32 collision_data_addr,
                          CollisionPanelsResult *panels) {
    if (attack_vars->StepInitialized == 0) {
        collision_data_addr = wood_attack_move_start(obj, attack_vars, panels);
    } else {
        wood_attack_move_count_down(attack_vars);
    }
    return collision_data_addr;
}

/* ai_woodAttackMoveStep (0x08105F20): r5 = battle object, r7 = AI attack vars. */
Next ai_woodAttackMoveStep(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = wood_attack_move_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeShot ── */
void target_front_column(BattleObject *attacker, AIAttackVars *attackVars, u32 spawnArg);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnChildResult_sub_80DD03A spawn_linked_front_panel(BattleObject *object, AIAttackVars *attack_vars);

/* ai_attackChargeShot: 08105F66-08105FC2 THUMB, bn6f asm31.s:178007
 * Charge-shot attack AI: starts the charge on its first run, then replays the charge sound on a
 * cycle and fires a shot each time the step timer runs out, until no shots remain. */

enum {
    CHARGING_ANIM = 0x1A,      /* animation played while charging */
    CHARGE_SOUND_CYCLE = 0x10, /* time between charge sounds */
    CHARGE_SOUND_EFFECT = 0x12B,
    ATTACK_DONE_VALUE = 0x10 /* stored once the last shot has been fired */
};

/* The pointed-to values are read only after the calls made before them, which may change them.
 * Returns the spawn's result when a shot was fired, else the two current leftover values. */
SpawnChildResult_sub_80DD03A charge_shot_ai(BattleObject *attacker, AIAttackVars *attackVars, const u32 *passedParam,
                                            const u32 *firstLeftover, const u32 *secondLeftover) {
    if (attackVars->StepInitialized == 0) {
        /* First frame of the attack: start the charge. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attacker->CurAnim = CHARGING_ANIM;
        target_front_column(attacker, attackVars, *passedParam);
        play_sound_effect(CHARGE_SOUND_EFFECT, *passedParam);
        attackVars->StepTimer = attackVars->AttackBoost2;
        attackVars->ChargeCycles = CHARGE_SOUND_CYCLE;
        return (SpawnChildResult_sub_80DD03A){*firstLeftover, *secondLeftover};
    }

    /* Charging: when the sound cycle runs out, replay the sound and restart the cycle. */
    s32 cycles = attackVars->ChargeCycles - 1;
    attackVars->ChargeCycles = cycles;
    if (cycles <= 0) {
        play_sound_effect(CHARGE_SOUND_EFFECT, *passedParam);
        attackVars->ChargeCycles = CHARGE_SOUND_CYCLE;
    }

    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return (SpawnChildResult_sub_80DD03A){*firstLeftover, *secondLeftover};
    }

    /* Step timer ran out: fire a shot and count it off. */
    SpawnChildResult_sub_80DD03A shot = spawn_linked_front_panel(attacker, attackVars);
    if (--attackVars->TimerOrCycles == 0) {
        attackVars->StepAndInitFlag = ATTACK_DONE_VALUE;
    } else {
        attackVars->StepTimer = attackVars->AttackBoost2;
    }
    return shot;
}

Next ai_attackChargeShot(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    SpawnChildResult_sub_80DD03A result = charge_shot_ai(G(BattleObject, R5), G(AIAttackVars, R7), &R2, &R1, &R3);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitDurationThenExit_8105FC2 ── */
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

enum {
    /* animation played when the attack wait ends */
    CUR_ANIM_WAIT_END = 0x14
};

/* Count down the attack's wait timer. On the first frame, arm the timer from
 * the attack's duration. When the countdown reaches zero, switch the battle
 * object to the wait-end animation and end the attack.
 * Returns `still_waiting` unchanged unless the attack ends, in which case it
 * returns the exit routine's result. */
ExitAttackResult ai_attack_wait_then_exit(BattleObject *battle_object, AIAttackVars *attack_vars,
                                          ExitAttackResult still_waiting) {
    if (attack_vars->StepInitialized == 0) {
        /* First frame: mark the wait as started and load the timer from the duration */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return still_waiting;
    }

    /* Later frames: tick the timer down */
    s32 remaining_ticks = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining_ticks;
    if (remaining_ticks > 0) {
        return still_waiting;
    }

    /* Wait is over: play the wait-end animation and leave the attack state */
    battle_object->CurAnim = CUR_ANIM_WAIT_END;
    return exit_attack_state_object_exitAttackState_801171C(battle_object);
}

Next aiAttack_waitDurationThenExit_8105FC2(void) {
    ExitAttackResult result =
        ai_attack_wait_then_exit(G(BattleObject, R5), G(AIAttackVars, R7),
                                 (ExitAttackResult){.ai_or_collision_data = R1, .keep_mask = 0xFFFFFFFF});
    RETURN_TO_CALLER();
}

/* ── aiAttack_runHitElementStepTable_8105FE6 ── */
/* aiAttack_runHitElementStepTable_8105FE6: 08105FE6-08106014 THUMB. Runs the current step of a
 * multi-step AI attack. The raw byte in oAIAttackVars_HitElement is a byte offset into the step
 * table, whose entries are 4 bytes each. */

void attack_step_sub_8106014(AIAttackVars *ai_vars, BattleObject *battle_object, u32 sound_arg);
void reserve_current_panel_step(BattleObject *object, AIAttackVars *attack);
AttackStepResult_ai_attackTeleportToPanelStep attack_teleport_to_panel_step(BattleObject *battle_object,
                                                                            AIAttackVars *attack_vars, u32 delta_y,
                                                                            u32 old_y);
void ai_attack_charge_highlight_tick(BattleObject *alliance, AIAttackVars *attackVars);
void attack_cycle_repeat_step(AIAttackVars *attackVars, BattleObject *battleObj, u32 spawnArg3, u32 spawnArg4);
u32 ai_attack_step_lunge(BattleObject *obj, AIAttackVars *attack_vars, u32 collision_data,
                         CollisionPanelsResult *panels);
ExitAttackResult update_attack_wind_down(BattleObject *object, AIAttackVars *attackVars, ExitAttackResult stillHolding);

/* Byte offsets of the steps in the step table. */
enum {
    STEP_TELEGRAPH_AND_ARM_HIT = 0x0,
    STEP_RESERVE_PANEL = 0x4,
    STEP_TELEPORT_TO_PANEL = 0x8,
    STEP_CHARGE_HIGHLIGHT = 0xC,
    STEP_REPEAT_CYCLE = 0x10,
    STEP_LUNGE = 0x14,
    STEP_HOLD_THEN_EXIT_aiAttack_runHitElementStepTable_8105FE6 = 0x18
};

/* Mask for the wind-down step's result: every bit set keeps the values from before the step. */
#define KEEP_ENTRY_VALUES 0xFFFFFFFF

/* Runs the step routine selected by the attack step stored in the attack vars. */
static void run_attack_step_aiAttack_runHitElementStepTable_8105FE6(AIAttackVars *attack_vars, BattleObject *object,
                                                                    u32 sound_arg, u32 spawn_arg3, u32 spawn_arg4) {
    u8 step = attack_vars->AttackStep;
    u32 step_address = off_8105FF8[step / sizeof(*off_8105FF8)];

    switch (step) {
    case STEP_TELEGRAPH_AND_ARM_HIT:
        attack_step_sub_8106014(attack_vars, object, sound_arg);
        break;
    case STEP_RESERVE_PANEL:
        reserve_current_panel_step(object, attack_vars);
        break;
    case STEP_TELEPORT_TO_PANEL:
        attack_teleport_to_panel_step(object, attack_vars, step_address, spawn_arg3);
        break;
    case STEP_CHARGE_HIGHLIGHT:
        ai_attack_charge_highlight_tick(object, attack_vars);
        break;
    case STEP_REPEAT_CYCLE:
        attack_cycle_repeat_step(attack_vars, object, spawn_arg3, spawn_arg4);
        break;
    case STEP_LUNGE: {
        CollisionPanelsResult panels = {0};
        ai_attack_step_lunge(object, attack_vars, step_address, &panels);
        break;
    }
    case STEP_HOLD_THEN_EXIT_aiAttack_runHitElementStepTable_8105FE6: {
        ExitAttackResult still_holding = {.ai_or_collision_data = step_address, .keep_mask = KEEP_ENTRY_VALUES};
        update_attack_wind_down(object, attack_vars, still_holding);
        break;
    }
    default:
        break; /* past the table: out of domain */
    }
}

/* The object and the attack vars stay in place for the caller, whatever the step routine did. */
Next aiAttack_runHitElementStepTable_8105FE6(void) {
    u32 object = R5;
    u32 attack_vars = R7;
    run_attack_step_aiAttack_runHitElementStepTable_8105FE6(G(AIAttackVars, attack_vars), G(BattleObject, object), R2,
                                                            R3, R4);
    R5 = object;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_telegraphWindupThenArmHit_8106014 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8106014(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* IDs used by the windup step: the windup animation on the battle object,
 * and the windup sound effect passed to PlaySoundEffect. */
enum {
    AI_ATTACK_WINDUP_ANIM_sub_8106014 = 0x19,
    AI_ATTACK_WINDUP_SFX = 0x193,
};

/* Attack state step, called once per frame.
 * First call (StepInitialized still 0): mark the element as set, start the attack
 * animation on the battle object, play the sound effect, clear the target panel,
 * copy the timer into the sub-step index and reset the step timer to 30.
 * Later calls: count the step timer down, and when it runs out set AttackStep to 4. */
void attack_step_sub_8106014(AIAttackVars *ai_vars, BattleObject *battle_object, u32 sound_arg) {
    if (ai_vars->StepInitialized == 0) {
        ai_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_object->CurAnim = AI_ATTACK_WINDUP_ANIM_sub_8106014;
        call_PlaySoundEffect_sub_8106014(AI_ATTACK_WINDUP_SFX, sound_arg);
        ai_vars->TargetPanelX = 0;
        ai_vars->TargetPanelY = 0;
        ai_vars->SubStepIndex = ai_vars->TimerOrCycles;
        ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        return;
    }

    /* Signed compare on the decremented value, as the original's bgt does. */
    s32 timer = ai_vars->StepTimer - 1;
    ai_vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    /* The original's 16-bit store at offset 0 writes AttackStep (low byte)
     * and then StepInitialized (high byte), in that order. */
    ai_vars->AttackStep = AI_ATTACK_STEP_START & 0xFF;
    ai_vars->StepInitialized = AI_ATTACK_STEP_START >> 8;
}

/* aiAttack_telegraphWindupThenArmHit_8106014(r2 = sound argument, r5 = battle object, r7 = AI attack vars) */
Next aiAttack_telegraphWindupThenArmHit_8106014(void) {
    attack_step_sub_8106014(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_reserveCurrentPanelStep_810604A ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* First step of a column attack from where the object stands. The first call asks the attack's panel chooser for the panel to
 * attack and reserves the object's own; the next calls wait for the step timer. */
void reserve_current_panel_step(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        s32 framesLeft = attack->StepTimer - 1;
        attack->StepTimer = framesLeft;
        if (framesLeft <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        }
        return;
    }
    attack->StepInitialized = AI_STEP_INITIALIZED;

    if (!object_can_move(object)) {
        object->CurAnim = CUR_ANIM_PANEL_WAIT;
        exit_attack_state_object_exitAttackState_801171C(object);
        return;
    }
    AiPanelPosition panel = choose_ai_target_panel(0, attack->PanelChooseCallback, 0, 0, object, attack);
    attack->ScratchVarWord = panel.x;
    attack->AiAttackParamWord = panel.y;
    object->FuturePanelX = object->PanelX;
    object->FuturePanelY = object->PanelY;
    reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);
    clear_collision_region_object_clearCollisionRegion(object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    object->CurAnim = CUR_ANIM_COLUMN_ATTACK;
    attack->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
}

Next aiAttack_reserveCurrentPanelStep_810604A(void) {
    reserve_current_panel_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackTeleportToPanelStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackTeleportToPanelStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum { TELEPORT_LANDING_ANIMATION = 0x16, TELEPORT_HEIGHT = 0x40 << 16 };

/* Warp to the target panel, then wait for the telegraph to finish. */
AttackStepResult_ai_attackTeleportToPanelStep attack_teleport_to_panel_step(BattleObject *battle_object,
                                                                            AIAttackVars *attack_vars, u32 delta_y,
                                                                            u32 old_y) {
    if (attack_vars->StepInitialized == 0) {
        u32 target_panel_x = attack_vars->ScratchVarWord;
        u32 target_panel_y = attack_vars->AiAttackParamWord;

        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_object->CurAnim = TELEPORT_LANDING_ANIMATION;
        battle_object->PanelX = target_panel_x;
        battle_object->PanelY = target_panel_y;

        /* Sync the attacker's position and collision panels after the warp. */
        call_object_setCoordinatesFromPanels_ai_attackTeleportToPanelStep(battle_object);
        CollisionPanelsResult collision = update_collision_panels_object_updateCollisionPanels(battle_object);
        delta_y = collision.delta_y;
        old_y = collision.old_y;

        battle_object->ZCoord = TELEPORT_HEIGHT;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
    } else {
        /* Advance to the next attack step when the telegraph expires. */
        s32 timer = attack_vars->StepTimer - 1;
        attack_vars->StepTimer = timer;
        if (timer <= 0) {
            attack_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        }
    }

    return (AttackStepResult_ai_attackTeleportToPanelStep){delta_y, old_y};
}

Next ai_attackTeleportToPanelStep(void) {
    AttackStepResult_ai_attackTeleportToPanelStep result =
        attack_teleport_to_panel_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_chargeHighlightPanelTick_81060D8 ── */
/* Bit of the charge-cycle count that gates the panel highlight: the row is re-highlighted on cycles where this bit is clear. */
#define CHARGE_CYCLE_HIGHLIGHT_BIT (1u << 2)

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void highlight_panel_by_alliance(BattleObject *obj);
/* generated wrapper: object_highlightPanelByAlliance calls its typed function highlight_panel_by_alliance directly (C values, no guest registers) */
static inline void call_object_highlightPanelByAlliance(BattleObject *obj) {
    highlight_panel_by_alliance(obj);
}

/* ai_attack_charge_highlight_tick
 * First tick (attack element not yet set): mark the attack as charging (element 4),
 * load the step timer from AttackBoost2, and reset the charge counter.
 * Later ticks: count one charge cycle. On every cycle whose count has bit 2 clear,
 * re-highlight the panel row for the alliance. Then count the step timer down; when it
 * reaches zero, set AttackStep to 0x10. */
void ai_attack_charge_highlight_tick(BattleObject *alliance, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackBoost2;
        attackVars->ChargeCycles = 0;
        return;
    }

    /* Count one charge cycle, and re-highlight the panel row when the new count has the bit clear. */
    if ((++attackVars->ChargeCycles & CHARGE_CYCLE_HIGHLIGHT_BIT) == 0) {
        call_object_highlightPanelByAlliance(alliance);
    }

    /* Count the step timer down. The count is signed, so the branch is taken only when the result is positive. */
    s32 remainingSteps = attackVars->StepTimer - 1;
    attackVars->StepTimer = remainingSteps;
    if (remainingSteps > 0) {
        return;
    }

    /* Timer expired: flag the attack step. The original writes this as one 16-bit value that
     * covers AttackStep and the byte after it (StepInitialized); that byte receives the high byte. */
    attackVars->AttackStep = AI_ATTACK_STEP_MOVE;
    attackVars->StepInitialized = AI_ATTACK_STEP_MOVE >> 8;
}

/* aiAttack_chargeHighlightPanelTick_81060D8: alliance and attack vars in; the tick updates the attack vars and highlights the panel row. */
Next aiAttack_chargeHighlightPanelTick_81060D8(void) {
    ai_attack_charge_highlight_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackCycleRepeatStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPick_sub_81065A8 pick_target_panel_sub_81065A8(BattleObject *object, AIAttackVars *vars);
typedef struct {
    u32 x;
    u32 y;
    u32 value;
    u32 object;
} call_sub_81065A8_result;
/* generated wrapper: aiAttack_pickPanelInPreferredColumns_81065A8 calls its typed function pick_target_panel_sub_81065A8 directly (C values, no guest registers) */
static inline call_sub_81065A8_result call_sub_81065A8(BattleObject *object, AIAttackVars *r7) {
    PanelPick_sub_81065A8 result = pick_target_panel_sub_81065A8(object, r7);
    return (call_sub_81065A8_result){result.x, result.y, result.r3, (u32)(uintptr_t)object};
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SpawnBDResult apply_attack_damage(AIAttackVars *attackVars, u32 spawnArg3, u32 spawnArg4, BattleObject *attacker);

enum { TELEGRAPH_SHAKE_MAGNITUDE = 1, TELEGRAPH_SHAKE_FRAMES = 5 };

/* One frame of the repeating attack: telegraph it, wait, then strike and count off a cycle. */
void attack_cycle_repeat_step(AIAttackVars *attackVars, BattleObject *battleObj, u32 spawnArg3, u32 spawnArg4) {
    s32 stepTimer;

    if (attackVars->StepInitialized == 0) {
        /* Start of a cycle: pick the animation, aim at the target panel, shake the screen. */
        call_sub_81065A8_result panel;

        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = byte_8106160[attackVars->TimerOrCycles & 1];

        panel = call_sub_81065A8(battleObj, attackVars);
        attackVars->TargetPanelX = panel.x;
        attackVars->TargetPanelY = panel.y;

        camera_initShakeEffect(TELEGRAPH_SHAKE_MAGNITUDE, TELEGRAPH_SHAKE_FRAMES);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
        return;
    }

    /* Attack in progress: count the step timer down. */
    stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return;
    }

    /* Timer expired: apply the damage, then count one cycle off. */
    apply_attack_damage(attackVars, spawnArg3, spawnArg4, battleObj);

    if (--attackVars->TimerOrCycles != 0) {
        /* More cycles to go: telegraph the next one. */
        attackVars->StepInitialized = 0;
    } else {
        /* Last cycle done: move the attack on. */
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    }
}

Next ai_attackCycleRepeatStep(void) {
    u32 object = R5;
    attack_cycle_repeat_step(G(AIAttackVars, R7), G(BattleObject, R5), R3, R4);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttackStepLunge ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_aiAttackStepLunge(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttackStepLunge(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_aiAttackStepLunge(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_aiAttackStepLunge(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_aiAttackStepLunge(u32 flagBits, BattleObject *object) {
    SetFlagResult result = object_set_flag1(flagBits, object);
    return (u32)(uintptr_t)result.collisionData;
}

enum {
    LUNGE_ANIM = 0x16,                /* animation shown while lunging */
    LUNGE_CLEARED_OBJECT_FLAGS = 0x40 /* object flag bits dropped when the lunge starts */
};

/* aiAttackStepLunge: the first step of a lunge starts the move, and later steps count down the timer.
 * Start (StepInitialized == 0): set up the lunge, move the object to its future panel, and release
 * its panel reservation. Otherwise: decrement StepTimer, and when it runs out, set AttackStep to 0x18. */

/* Start the lunge: set the animation and panel, then set up the collision region and flags.
 * Returns what object_setFlag1 gives back (the object's collision data). */
static u32 lunge_start(BattleObject *obj, AIAttackVars *attack_vars, CollisionPanelsResult *panels) {
    u32 future_x, future_y;
    u32 collision_data;

    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    obj->CurAnim = LUNGE_ANIM;

    future_x = obj->FuturePanelX;
    future_y = obj->FuturePanelY;
    obj->PanelX = future_x;
    obj->PanelY = future_y;

    call_object_removePanelReserve_aiAttackStepLunge(future_x, future_y, (uintptr_t)obj);
    call_object_setCoordinatesFromPanels_aiAttackStepLunge(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);

    obj->ZCoord = 0;
    call_object_setCollisionRegion_aiAttackStepLunge(1, obj);
    call_object_clearFlag_aiAttackStepLunge(LUNGE_CLEARED_OBJECT_FLAGS, obj);
    collision_data = call_object_setFlag1_aiAttackStepLunge(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
    return collision_data;
}

/* Count the step timer down. When it reaches zero or below, set the attack step. */
static void lunge_countdown(AIAttackVars *attack_vars) {
    u32 timer = (u32)attack_vars->StepTimer - 1;

    attack_vars->StepTimer = timer;
    if ((s32)timer > 0) {
        return;
    }
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
}

/* Run one step of the lunge. The countdown steps hand the incoming collision data value back unchanged. */
u32 ai_attack_step_lunge(BattleObject *obj, AIAttackVars *attack_vars, u32 collision_data,
                         CollisionPanelsResult *panels) {
    if (attack_vars->StepInitialized == 0) {
        return lunge_start(obj, attack_vars, panels);
    }
    lunge_countdown(attack_vars);
    return collision_data;
}

Next aiAttackStepLunge(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    ai_attack_step_lunge(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels);
    R4 = caller_r4;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_holdForDurationThenExit_81061B2 ── */
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

enum {
    /* Animation set when the attack ends. CUR_ANIM_PANEL_WAIT has this value too, but it
     * means "waiting at a target panel", which does not apply to ending an attack. */
    CUR_ANIM_ATTACK_END = 0x14,
};

/* Hold the attack for AttackDuration frames, then switch to the attack-end animation
 * and leave the attack state. StepInitialized doubles as the "countdown started" flag.
 * Returns the exit routine's result once the attack ends; until then, the result
 * passed in as stillHolding is handed back unchanged. */
ExitAttackResult update_attack_wind_down(BattleObject *object, AIAttackVars *attackVars,
                                         ExitAttackResult stillHolding) {
    if (attackVars->StepInitialized == 0) {
        /* first frame: start the countdown */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = attackVars->AttackDuration;
        return stillHolding;
    }

    s32 framesLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = framesLeft;
    if (framesLeft > 0) {
        return stillHolding;
    }

    object->CurAnim = CUR_ANIM_ATTACK_END;
    return exit_attack_state_object_exitAttackState_801171C(object);
}

/* aiAttack_holdForDurationThenExit_81061B2(battle object, AI attack vars) */
Next aiAttack_holdForDurationThenExit_81061B2(void) {
    ExitAttackResult unchanged = {.ai_or_collision_data = R1, .keep_mask = 0xFFFFFFFF};
    ExitAttackResult result = update_attack_wind_down(G(BattleObject, R5), G(AIAttackVars, R7), unchanged);
    RETURN_TO_CALLER();
}

/* ── ai_callAttackStepByHitElement ── */
/* the handlers of off_81061E8 (typed functions, called directly) */
WindupOutcome aiAttack_windup_or_tick(BattleObject *battle_obj, AIAttackVars *ai_vars, u32 sound_param);
AttackWaitResult_aiAttack_stayOnPanelAndWait_8106238 stay_on_panel_and_wait(BattleObject *obj, AIAttackVars *ai,
                                                                            bool incomingOverflow);
VanishStepResult vanish_and_strike_step(BattleObject *object, AIAttackVars *vars, bool carry, bool overflow);
void pick_panel_and_highlight_region(BattleObject *object, AIAttackVars *aiVars);
SlideResult_ai_attackSlideUpdate update_attack_slide(BattleObject *obj, AIAttackVars *vars);
void reset_to_element4(BattleObject *object, AIAttackVars *attack);
void ai_attackMoveInStep_body(BattleObject *battleObj, AIAttackVars *attackVars);
void attack_step_default_init(BattleObject *object, AIAttackVars *attack);
/* ai_callAttackStepByHitElement (0x081061D6): call the attack-step handler selected
 * by the attack's attack step. The handler table is indexed by the raw byte, as the
 * original does (ldr r1, [r1, r0] with no scaling). */

/* Selectors of off_81061E8 (a byte offset; the ROM words, in order: 0x08106209, 0x08106239, 0x08106275, 0x0810629d, 0x081062f9, 0x08106381, 0x081063a5, 0x081063f5). */
enum {
    RUN_AI_ATTACK_WINDUP_SOUND_AND_TIMER_TICK_8106208 = 0,
    RUN_AI_ATTACK_STAY_ON_PANEL_AND_WAIT_8106238 = 4,
    RUN_AI_ATTACK_STEP_VANISH_AND_STRIKE = 8,
    RUN_AI_ATTACK_PICK_PANEL_AND_HIGHLIGHT_REGION_810629C = 12,
    RUN_AI_ATTACK_SLIDE_UPDATE = 16,
    RUN_AI_ATTACK_VARS_RESET_TO_ELEMENT4 = 20,
    RUN_AI_ATTACK_MOVE_IN_STEP = 24,
    RUN_AI_ATTACK_STEP_DEFAULT_INIT = 28,
};

/* Look up the handler for this attack's attack step and call it. */
static void run_attack_step_handler_ai_callAttackStepByHitElement(AIAttackVars *attack_vars, BattleObject *battle_obj) {
    u32 hit_element = attack_vars->AttackStep;
    switch (hit_element) {
    case RUN_AI_ATTACK_WINDUP_SOUND_AND_TIMER_TICK_8106208:
        aiAttack_windup_or_tick(battle_obj, attack_vars, 0);
        break;
    case RUN_AI_ATTACK_STAY_ON_PANEL_AND_WAIT_8106238:
        stay_on_panel_and_wait(battle_obj, attack_vars, false);
        break;
    case RUN_AI_ATTACK_STEP_VANISH_AND_STRIKE:
        vanish_and_strike_step(battle_obj, attack_vars, false, false);
        break;
    case RUN_AI_ATTACK_PICK_PANEL_AND_HIGHLIGHT_REGION_810629C:
        pick_panel_and_highlight_region(battle_obj, attack_vars);
        break;
    case RUN_AI_ATTACK_SLIDE_UPDATE:
        update_attack_slide(battle_obj, attack_vars);
        break;
    case RUN_AI_ATTACK_VARS_RESET_TO_ELEMENT4:
        reset_to_element4(battle_obj, attack_vars);
        break;
    case RUN_AI_ATTACK_MOVE_IN_STEP:
        ai_attackMoveInStep_body(battle_obj, attack_vars);
        break;
    case RUN_AI_ATTACK_STEP_DEFAULT_INIT:
        attack_step_default_init(battle_obj, attack_vars);
        break;
    default: /* out of domain: byte offset 32 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* ai_callAttackStepByHitElement: the attack vars are passed in the R7 register. */
Next ai_callAttackStepByHitElement(void) {
    run_attack_step_handler_ai_callAttackStepByHitElement(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupSoundAndTimerTick_8106208 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { ATTACK_WINDUP_ANIMATION = 0x19, ATTACK_WINDUP_SOUND = 0x193 };

/* First frame: start the attack wind-up (animation, sound, step timer).
 * Later frames: count the step timer down and set the attack step when it runs out. */
WindupOutcome aiAttack_windup_or_tick(BattleObject *battle_obj, AIAttackVars *ai_vars, u32 sound_param) {
    WindupOutcome out;

    if (ai_vars->StepInitialized == 0) {
        ai_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_obj->CurAnim = ATTACK_WINDUP_ANIMATION;

        SoundQueueFlags sound = play_sound_effect(ATTACK_WINDUP_SOUND, sound_param);

        ai_vars->TimerOrCycles = 0;
        ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;

        /* Carry and overflow are those of the addition the sound call ends on. */
        u32 sum = sound.lhs + sound.rhs;
        out.carry = sum < sound.lhs;
        out.overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
    } else {
        u16 step = ai_vars->StepTimer;
        ai_vars->StepTimer = step - 1;

        if (step > 1) {
        } else {
            /* The halfword store sets AttackStep and clears StepInitialized. */
            const u16 hitStep = AI_ATTACK_STEP_START;
            __builtin_memcpy(&ai_vars->AttackStep, &hitStep, sizeof(hitStep));
        }

        /* Carry and overflow of counting the timer down by one. */
        out.carry = step >= 1;
        out.overflow = false;
    }

    return out;
}

/* Advance the attack wind-up by one frame. */
Next aiAttack_windupSoundAndTimerTick_8106208(void) {
    WindupOutcome outcome = aiAttack_windup_or_tick(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    cpu.c = outcome.carry;
    cpu.v = outcome.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_stayOnPanelAndWait_8106238 ── */
bool object_can_move(BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* aiAttack_stayOnPanelAndWait_8106238 (0x08106238): on the first frame, hold the
 * current panel for a short telegraph, or end the attack if the object cannot move.
 * Later frames count the step timer down, then move on to the next step. */

/* The incoming values are kept on the paths that do not replace them. */
AttackWaitResult_aiAttack_stayOnPanelAndWait_8106238 stay_on_panel_and_wait(BattleObject *obj, AIAttackVars *ai,
                                                                            bool incomingOverflow) {
    AttackWaitResult_aiAttack_stayOnPanelAndWait_8106238 out;

    if (ai->StepInitialized != 0) {
        /* Already attacking: count the step timer down. */
        u32 oldTimer = ai->StepTimer;
        u32 newTimer = oldTimer - 1;

        ai->StepTimer = newTimer;
        out.carry = oldTimer >= 1;
        out.overflow = false; /* a halfword timer minus one cannot overflow */

        if ((s32)newTimer > 0) {
            return out;
        }

        /* Timer expired: set the attack step to the next step. The original stores this
         * as one 16-bit value starting at AttackStep, so the high byte also lands in
         * StepInitialized. */
        ai->AttackStep = AI_ATTACK_STEP_NEXT_STEP & 0xFF;
        ai->StepInitialized = AI_ATTACK_STEP_NEXT_STEP >> 8;
        return out;
    }

    /* First frame: start the wait and check whether the object can stay here. */
    ai->StepInitialized = AI_STEP_INITIALIZED;
    if (object_can_move(obj)) {
        u32 panelX, panelY;

        obj->CurAnim = CUR_ANIM_COLUMN_ATTACK;
        panelX = obj->PanelX;
        panelY = obj->PanelY;
        obj->FuturePanelX = panelX;
        obj->FuturePanelY = panelY;
        ai->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;

        out.carry = false;
        out.overflow = false;
        return out;
    }

    /* Cannot stay on this panel: leave the attack state, which leaves a zero result. */
    obj->CurAnim = CUR_ANIM_PANEL_WAIT;
    {
        ExitAttackResult exitResult = exit_attack_state_object_exitAttackState_801171C(obj);

        out.carry = exitResult.carry;
        out.overflow = incomingOverflow;
        return out;
    }
}

Next aiAttack_stayOnPanelAndWait_8106238(void) {
    AttackWaitResult_aiAttack_stayOnPanelAndWait_8106238 res =
        stay_on_panel_and_wait(G(BattleObject, R5), G(AIAttackVars, R7), OVERFLOW_FLAG());
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepVanishAndStrike ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    VANISH_HIDDEN_Z = 0xFF, /* Z position that takes the object out of view */
    VANISH_FRAMES = 30,     /* how long it stays gone */
    STRIKE_HIT_VALUE = 0xC  /* attack step written when the wait ends, to deliver the strike */
};

/* Attack step: vanish from the field, wait, then move on to the strike. */
VanishStepResult vanish_and_strike_step(BattleObject *object, AIAttackVars *vars, bool carry, bool overflow) {
    u32 timer;
    u32 remaining;

    /* first frame: drop the collision region, hide and start the wait */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        clear_collision_region_object_clearCollisionRegion(object);
        object->Z16 = VANISH_HIDDEN_Z;
        vars->StepTimer = VANISH_FRAMES;
        return (VanishStepResult){carry, overflow};
    }

    /* later frames: count down while hidden */
    timer = vars->StepTimer;
    remaining = timer - 1;
    vars->StepTimer = remaining;
    carry = timer >= 1;
    overflow = (((timer ^ 1) & (timer ^ remaining)) >> 31) != 0;
    if ((s32)remaining > 0) {
        return (VanishStepResult){carry, overflow};
    }

    /* wait is over: advance the attack */
    vars->StepAndInitFlag = STRIKE_HIT_VALUE;
    return (VanishStepResult){carry, overflow};
}

Next ai_attackStepVanishAndStrike(void) {
    VanishStepResult result =
        vanish_and_strike_step(G(BattleObject, R5), G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickPanelAndHighlightRegion_810629C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ai_lookup_result compute_ai_lookup(u32 mode, BattleObject *battleObj, AIAttackVars *aiVars);
typedef struct {
    u32 panelX;
    u32 panelY;
} call_sub_8106718_result;
/* generated wrapper: aiAttack_lookupTargetPanelByMode_8106718 calls its typed function compute_ai_lookup directly (C values, no guest registers) */
static inline call_sub_8106718_result call_sub_8106718(u32 mode, BattleObject *battleObj, AIAttackVars *aiVars) {
    ai_lookup_result result = compute_ai_lookup(mode, battleObj, aiVars);
    return (call_sub_8106718_result){result.r0, result.r1};
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

/* aiAttack_pickPanelAndHighlightRegion_810629C: 0810629C-081062F8 THUMB */

enum {
    TARGET_HIGHLIGHT_SHAPE_aiAttack_pickPanelAndHighlightRegion_810629C =
        0x23 /* which panel offset list object_highlightPanelRegion draws */
};

/* First call: move onto the target panel and start the timer. Later calls: blink the
 * highlighted region while the timer runs, then advance the attack. */
void pick_panel_and_highlight_region(BattleObject *object, AIAttackVars *aiVars) {
    if (aiVars->StepInitialized == 0) {
        /* No element chosen yet: pick a panel, move the object there, reset the timers. */
        aiVars->StepInitialized = AI_STEP_INITIALIZED;
        call_sub_8106718_result target = call_sub_8106718(aiVars->TimerOrCycles, object, aiVars);
        object->PanelX = target.panelX;
        object->PanelY = target.panelY;
        set_coordinates_from_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);
        aiVars->StepTimer = aiVars->AttackBoost2;
        aiVars->ChargeCycles = 0;
        return;
    }

    /* Charging: count one cycle. Highlight the target region unless bit 2 of the
     * counter is set. */
    if (((++aiVars->ChargeCycles >> 2) & 1) == 0) {
        /* The table gives the row to highlight around for the object's row. */
        u32 centerRow = dword_81062F4[object->PanelY - 1];
        highlight_panel_region(0, centerRow, TARGET_HIGHLIGHT_SHAPE_aiAttack_pickPanelAndHighlightRegion_810629C, 0);
    }

    /* Count down the step timer; when it expires, move on to the next step. */
    s32 remaining = aiVars->StepTimer - 1;
    aiVars->StepTimer = remaining;
    if (remaining <= 0) {
        aiVars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    }
}

/* aiAttack_pickPanelAndHighlightRegion_810629C inputs: r5 (object), r7 (AI vars) */
Next aiAttack_pickPanelAndHighlightRegion_810629C(void) {
    pick_panel_and_highlight_region(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackSlideUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_ai_attackSlideUpdate(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

void set_attack_velocity_and_step_timer(u32 reverse, BattleObject *object, AIAttackVars *ai_vars);
/* generated wrapper: aiAttack_slideSetVelocityAndTimer_8106774 calls its typed function set_attack_velocity_and_step_timer directly (C values, no guest registers) */
static inline void call_aiAttack_slideSetVelocityAndTimer_8106774(u32 reverse, BattleObject *object,
                                                                  AIAttackVars *ai_vars) {
    set_attack_velocity_and_step_timer(reverse, object, ai_vars);
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_ai_attackSlideUpdate(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

ObjectPanelUpdate update_object_panels(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function update_object_panels directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_ai_attackSlideUpdate(BattleObject *obj) {
    update_object_panels(obj);
}

CollisionRegionResult spawn_region_ahead(BattleObject *object, AIAttackVars *attackVars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_flips_from_directions(BattleObject *object);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum {
    SLIDE_SOUND = 0x1C7,
    SLIDE_ANIM = 0x1D,
    SLIDE_SHAKE_POWER = 3,
    STEP_FIRST_PASS_DONE = 8,
    STEP_SLIDE_DONE = 0x14
};

/* Build a slide update result: the value, what N/Z come from, and the addition that gives C/V. */
static SlideResult_ai_attackSlideUpdate slide_result(u32 value, u32 nzValue, u32 addLhs, u32 addRhs) {
    return (SlideResult_ai_attackSlideUpdate){value, nzValue, addLhs, addRhs};
}

/* First frame of a slide: pose the attacker, spawn the slide's effects, shake and play the sound. */
static SlideResult_ai_attackSlideUpdate start_attack_slide(BattleObject *obj, AIAttackVars *vars) {
    vars->StepInitialized = AI_STEP_INITIALIZED; /* marks the slide as started */
    obj->CurAnim = SLIDE_ANIM;

    u32 flip = obj->Alliance ^ obj->DirectionFlip;
    flip ^= vars->TimerOrCycles;
    call_sprite_setFlip_ai_attackSlideUpdate(flip, (uintptr_t)obj);

    obj->ZCoord = 0;
    call_aiAttack_slideSetVelocityAndTimer_8106774(vars->TimerOrCycles, obj, vars);
    spawn_region_ahead(obj, vars);

    u32 shakeTime = vars->StepTimer;
    u32 shake = call_camera_initShakeEffect_80302a8_ai_attackSlideUpdate(SLIDE_SHAKE_POWER, shakeTime);
    SoundQueueFlags sound = play_sound_effect(SLIDE_SOUND, shake);

    /* On later passes, the sprite may also be turned to face the slide direction. */
    if (vars->TimerOrCycles != 0) {
        BattleObject *directions = vars->ScratchObject;
        if (directions != 0) {
            update_flips_from_directions(directions);
            return slide_result((uintptr_t)directions, (uintptr_t)directions, sound.lhs, sound.rhs);
        }
    }
    return slide_result(0, 0, sound.lhs, sound.rhs);
}

/* Later frames: move along X, update the occupied panel and count down the current pass. */
static SlideResult_ai_attackSlideUpdate continue_attack_slide(BattleObject *obj, AIAttackVars *vars) {
    u32 oldPanelX = obj->PanelX;
    obj->XCoord += obj->XVelocity;

    call_object_setPanelsFromCoordinates_ai_attackSlideUpdate(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
    if (obj->PanelX != oldPanelX) {
        spawn_region_ahead(obj, vars);
    }

    s32 timeLeft = vars->StepTimer - 1;
    vars->StepTimer = timeLeft;
    if (timeLeft > 0) {
        return slide_result(timeLeft, timeLeft, -1, 1); /* carry set, no overflow */
    }

    /* This pass is over: count it and pick the next step. */
    u32 passes = vars->TimerOrCycles + 1;
    vars->TimerOrCycles = passes;

    u32 nextStep = (passes > 1) ? STEP_SLIDE_DONE : STEP_FIRST_PASS_DONE;
    vars->StepAndInitFlag = nextStep;
    return slide_result(nextStep, nextStep, -1, 1); /* carry set, no overflow */
}

SlideResult_ai_attackSlideUpdate update_attack_slide(BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        return start_attack_slide(obj, vars);
    }
    return continue_attack_slide(obj, vars);
}

Next ai_attackSlideUpdate(void) {
    u32 object = R5;
    update_attack_slide(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttackVars_resetToElement4 ── */
enum {
    RAISED_HEIGHT = 0xFF,
    RAISED_FRAMES = 0x1E,
    RAISED_NEXT_STEP = 0x18 /* stored with StepInitialized = 0 */
};

/* Step of an attack: lift the object, wait, and go on with the next step. */
void reset_to_element4(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->Z16 = RAISED_HEIGHT;
        attack->StepTimer = RAISED_FRAMES;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        attack->StepAndInitFlag = RAISED_NEXT_STEP;
    }
}

/* aiAttackVars_resetToElement4(r5 = battle object, r7 = attack vars) */
Next aiAttackVars_resetToElement4(void) {
    reset_to_element4(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackMoveInStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_ai_attackMoveInStep(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_ai_attackMoveInStep(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_ai_attackMoveInStep(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackMoveInStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
bool sync_attack_object_flips(BattleObject *ai);

enum {
    ANIM_ATTACK_MOVE_IN = 0x16, /* animation shown while the enemy slides onto the target panel */
};

/* ai_attackMoveInStep: 081063A4-081063F4 THUMB, bn6f asm31.s:178653. Attack step 0 (StepInitialized ==
 * 0): start the attack animation, move to the target panel, and free any held attack objects. Other
 * steps count down the step timer and set the attack step to 0x1C when it runs out. */

void ai_attackMoveInStep_body(BattleObject *battleObj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* Start the attack: switch to the attack animation and move to the target panel. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = ANIM_ATTACK_MOVE_IN;

        u32 flip = call_object_getFlip_ai_attackMoveInStep(battleObj);
        call_sprite_setFlip_ai_attackMoveInStep(flip, (uintptr_t)battleObj);
        call_object_setCollisionRegion_ai_attackMoveInStep(1, battleObj);

        battleObj->PanelX = battleObj->FuturePanelX;
        battleObj->PanelY = battleObj->FuturePanelY;
        battleObj->Z16 = 0;
        call_object_setCoordinatesFromPanels_ai_attackMoveInStep(battleObj);
        update_collision_panels_object_updateCollisionPanels(battleObj);

        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;

        /* Free the attack objects if any are held. */
        if (attackVars->ScratchVarWord != 0) {
            /* pointer field ScratchVarWord is still u32 */
            sync_attack_object_flips(attackVars->ScratchObject);
        }
    } else {
        /* Count down the step timer; the attack step is set when it runs out. */
        u32 timer = attackVars->StepTimer;
        attackVars->StepTimer = timer - 1;

        if (timer < AI_ATTACK_STEP_TIMER_START_STEP) {
            attackVars->StepAndInitFlag = AI_ATTACK_STEP_PANEL_MOVE;
        }
    }
}

Next ai_attackMoveInStep(void) {
    ai_attackMoveInStep_body(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepDefaultInit ── */
enum { DEFAULT_STEP_ANIMATION = 0x14 };

/* Last step of an attack: the object plays one animation and waits for the duration of the attack. Then it leaves the attack state without a change of its animation. */
void attack_step_default_init(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = DEFAULT_STEP_ANIMATION;
        attack->StepTimer = attack->AttackDuration;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        exit_attack_state_object_exitAttackState_801171C(object);
    }
}

/* ai_attackStepDefaultInit(r5 = battle object, r7 = attack vars) */
Next ai_attackStepDefaultInit(void) {
    attack_step_default_init(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomFalzarTargetPanel_8106418 ── */
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
enum { PANEL_COLUMNS_PER_SIDE = 3 };

/* Pick a random panel of the object's own side, outside its row, that passes the flags. Column 0: none does. */
static PickedPanelWithValue pick_own_side_panel(u32 required, u32 forbidden, BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    u32 count = 0;
    for (u32 i = 1; i <= PANEL_COLUMNS_PER_SIDE; i++) {
        u32 column = object->Alliance * PANEL_COLUMNS_PER_SIDE + i;
        count += scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(column, object->PanelY, required,
                                                                             forbidden, panels + count);
    }
    if (count == 0) {
        return (PickedPanelWithValue){0, PANEL_PICK_ROWS + 1, forbidden};
    }
    return pick_listed_panel(panels, count);
}

/* ai_pickRandomFalzarTargetPanel_8106418(r2, r3 = panel flags, r5 = battle object) -> r0 = column, r1 = row, r3 */
Next ai_pickRandomFalzarTargetPanel_8106418(void) {
    PickedPanelWithValue pick = pick_own_side_panel(R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── battle_scanOwnRowForPanel ── */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_battle_scanOwnRowForPanel(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

/* Grid columns run 1..6: the player's half is columns 1..3 and the enemy's half is columns 4..6.
 * A scan starts at the column of the actor's own half that borders the other half. */
enum {
    FIRST_COLUMN_battle_scanOwnRowForPanel = 1,
    LAST_COLUMN_battle_scanOwnRowForPanel = 6,
    PLAYER_START_COLUMN = 3, /* front column of the player's half */
    ENEMY_START_COLUMN = 4,  /* front column of the enemy's half */
};

/* The scan result. column is the column whose panel passed the check (0 if none did);
 * panel_y is the scanned row, which is returned on every path. */
typedef struct {
    u32 column;
    u32 panel_y;
} ScanRowResult;

/* Along the target object's row, scan from the actor's front column towards the back of
 * its side until a panel passes the flag check or the column leaves the grid.
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
static ScanRowResult scan_own_row_for_panel(BattleObject *target, BattleObject *actor, u32 required_mask,
                                            u32 excluded_mask, u32 *checked_index) {
    u32 panel_y = target->PanelY;
    s32 column = (actor->Alliance != 0) ? ENEMY_START_COLUMN : PLAYER_START_COLUMN;

    for (;;) {
        PanelCheckResult_object_checkPanelParameters check =
            test_panel_with_checked_index(column, panel_y, required_mask, excluded_mask, checked_index).check;
        if (check.result != 0) {
            return (ScanRowResult){column, panel_y};
        }

        /* Step away from the enemy; give up once the column is outside the grid. */
        column -= call_object_getEnemyDirection_battle_scanOwnRowForPanel(actor);
        if (column < FIRST_COLUMN_battle_scanOwnRowForPanel || column > LAST_COLUMN_battle_scanOwnRowForPanel) {
            return (ScanRowResult){0, panel_y};
        }
    }
}

Next battle_scanOwnRowForPanel(void) {
    ScanRowResult found = scan_own_row_for_panel(G(BattleObject, R0), G(BattleObject, R5), R2, R3, &R3);
    R0 = found.column;
    R1 = found.panel_y;
    RETURN_TO_CALLER();
}

/* ── battle_checkAllianceFixedPanel_810649E ── */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* Fixed panel of an alliance: panelX is 0 if the panel check failed, panelY is always set. */
typedef struct {
    u32 panelX;
    u32 panelY;
} PanelLookupResult;

/* Take the fixed panel for the object's alliance and test it against the panel flags
 * that must be set and those that must be clear.
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
static PanelLookupResult lookup_panel_parameters(BattleObject *object, u32 wantedSet, u32 wantedClear,
                                                 u32 *checked_index) {
    u32 alliance = object->Alliance;
    const Rec_byte_81064C0 *entry = &byte_81064C0[alliance];
    u32 column = entry->unk_00;
    u32 row = entry->unk_01;

    PanelCheckResult_object_checkPanelParameters check =
        test_panel_with_checked_index(column, row, wantedSet, wantedClear, checked_index).check;

    PanelLookupResult out;
    out.panelY = row;
    out.panelX = (check.result != 0) ? column : 0;
    return out;
}

/* battle_checkAllianceFixedPanel_810649E(r2 = wanted set flags, r3 = wanted clear flags, r5 = object) -> r0 = panel X or 0, r1 = panel Y */
Next battle_checkAllianceFixedPanel_810649E(void) {
    PanelLookupResult res = lookup_panel_parameters(G(BattleObject, R5), R2, R3, &R3);
    R0 = res.panelX;
    R1 = res.panelY;
    RETURN_TO_CALLER();
}

/* ── battle_getSideCenterPanel_81064C4 ── */
/* Panel coordinates on the battle field. */
typedef struct {
    u32 x;
    u32 y;
} HomePanel_81064C4;

/* Look up the centre panel of the object's own side:
 * one (x, y) byte pair per alliance, (2,2) for alliance 0 and (5,2) for alliance 1. */
static HomePanel_81064C4 get_alliance_center_panel(BattleObject *object) {
    const Rec_byte_81064D8 *entry = &byte_81064D8[object->Alliance];
    HomePanel_81064C4 panel;

    panel.x = entry->unk_00;
    panel.y = entry->unk_01;
    return panel;
}

/* battle_getSideCenterPanel_81064C4(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_getSideCenterPanel_81064C4(void) {
    HomePanel_81064C4 panel = get_alliance_center_panel(G(BattleObject, R5));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── battle_getSideFrontCenterPanel_81064DC ── */
/* A battle grid position, in panel coordinates. */
typedef struct {
    u32 x;
    u32 y;
} PanelPos_sub_81064DC;

/* Look up the panel assigned to the object's side: the table at dword_81064F0 holds one
 * (x, y) byte pair per alliance, (3, 2) and (4, 2), i.e. the middle row on either side
 * of the field's centre line. */
static PanelPos_sub_81064DC get_alliance_center_panel_sub_81064DC(BattleObject *obj) {
    const Rec_dword_81064F0 *entry = &dword_81064F0[obj->Alliance];
    PanelPos_sub_81064DC pos;

    pos.x = entry->unk_00;
    pos.y = entry->unk_01;
    return pos;
}

/* battle_getSideFrontCenterPanel_81064DC(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_getSideFrontCenterPanel_81064DC(void) {
    PanelPos_sub_81064DC pos = get_alliance_center_panel_sub_81064DC(G(BattleObject, R5));
    R0 = pos.x;
    R1 = pos.y;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickRandomTargetPanel_81064F4 ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
/* Choose the next panel to strike: the target's panel if it was not the last one struck and passes its flags, or
 * else a random other panel. The last panel struck is reserved for the time of the scan, so that it is not picked.
 * If no panel passes, the result of the release stands in for a panel, as in the original. */
ListedPanel pick_next_strike_panel(BattleObject *object, AIAttackVars *attack) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    u32 last_column = attack->TargetPanelX;
    u32 last_row = attack->TargetPanelY;
    BattleObject *target = attack->TargetObjectPtr;
    ListedPanel choice = {target->PanelX, target->PanelY};

    if (choice.column != last_column || choice.row != last_row) {
        PanelParamPair flags = get_alliance_dependent_panel_param_args(strike_target_panel_filters, object);
        if (check_panel_flags(choice.column, choice.row, flags.param, flags.args).result != 0) {
            return choice;
        }
    }

    reserve_panel(last_column, last_row, (ObjectHeader *)object);
    PanelParamPair flags = get_alliance_dependent_panel_param_args(strike_other_panel_filters, object);
    u32 count = get_other_panels_filtered(flags.param, flags.args, object, panels);
    RemovePanelReserveOutcome release = release_panel_reservation(last_column, last_row, (uintptr_t)object);
    if (count == 0) {
        return (ListedPanel){release.result.released, release.result.panel_flags_or_owner};
    }
    PickedPanelWithValue pick = pick_listed_panel(panels, count);
    return (ListedPanel){pick.column, pick.row};
}

/* aiAttack_pickRandomTargetPanel_81064F4(r5 = battle object, r7 = attack vars) -> r0 = column, r1 = row */
Next aiAttack_pickRandomTargetPanel_81064F4(void) {
    ListedPanel choice = pick_next_strike_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = choice.column;
    R1 = choice.row;
    RETURN_TO_CALLER();
}

/* ── ai_falzarAttackHitTargetPanel_8106590 ── */
void spawn_child_object_bc(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                           u32 damage);

/* Spawn Falzar's hit on the target panel, with the attack's element, variant and damage. */
void launch_attack_at_target(BattleObject *attacker, AIAttackVars *attack) {
    spawn_child_object_bc(attack->TargetPanelX, attack->TargetPanelY, attack->HitElementFlags, 0, attack->AttackVariant,
                          attacker, attack->DamageAndExtraDamage);
}

/* ai_falzarAttackHitTargetPanel_8106590(r5 = attacker, r7 = attack vars) */
Next ai_falzarAttackHitTargetPanel_8106590(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    launch_attack_at_target(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickPanelInPreferredColumns_81065A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_81065A8(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);

ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
/* generated wrapper: ShuffleByteList_PrimaryRNG calls its typed function shuffle_byte_list_ShuffleByteList_PrimaryRNG directly (C values, no guest registers) */
static inline void call_ShuffleByteList_PrimaryRNG_sub_81065A8(u8 *list, u32 modulus, u32 count) {
    shuffle_byte_list_ShuffleByteList_PrimaryRNG(list, modulus, count);
}

enum {
    COLUMNS_PER_ALLIANCE = 2,
    PANEL_LIST_SIZE_aiAttack_pickPanelInPreferredColumns_81065A8 = 0x18,
    PANEL_ENTRY_COLUMN_MASK_aiAttack_pickPanelInPreferredColumns_81065A8 =
        7 /* a panel list entry is column | (row << 4) */
};

/* Choose a panel in the opposing side's two preferred columns
 * (dword_810665C: columns 6,5 for alliance 0 and 1,2 for alliance 1). */
PanelPick_sub_81065A8 pick_target_panel_sub_81065A8(BattleObject *object, AIAttackVars *vars) {
    PanelPick_sub_81065A8 pick = {0};
    u8 panels[PANEL_LIST_SIZE_aiAttack_pickPanelInPreferredColumns_81065A8];
    u32 count = 0;
    u32 i;

    /* On the matching step, keep the target object's panel if it is in a preferred column. */
    if (vars->TimerOrCycles == vars->SubStepIndex) {
        BattleObject *target = vars->TargetObjectPtr;
        u32 x = target->PanelX;
        u32 y = target->PanelY;

        if (call_object_isValidPanel_sub_81065A8(x, y) != 0) {
            for (i = 0; i < COLUMNS_PER_ALLIANCE; i++) {
                u32 alliance = object->Alliance;

                if (x == dword_810665C[alliance * COLUMNS_PER_ALLIANCE + i]) {
                    pick.x = x;
                    pick.y = y;
                    return pick;
                }
            }
        }
    }

    /* Collect the matching panels from both preferred columns. */
    for (i = 0; i < COLUMNS_PER_ALLIANCE; i++) {
        u32 alliance = object->Alliance;
        u32 column = dword_810665C[alliance * COLUMNS_PER_ALLIANCE + i];
        const Rec_byte_8106648 *filter = &byte_8106648[alliance];
        PanelColumnScan found = scan_panel_column(column, panels + count, filter->unk_00, filter->unk_04);

        count += found.count;
    }

    if (count == 0) {
        pick.x = 0;
        pick.y = (uintptr_t)vars; /* with no candidate, the row result is the AI vars address */
        return pick;
    }

    call_ShuffleByteList_PrimaryRNG_sub_81065A8(panels, count, count);

    /* Take the first shuffled panel that differs from the one currently aimed at. */
    for (i = 0; (s32)i < (s32)count; i++) {
        u32 entry = panels[i];

        pick.x = entry & PANEL_ENTRY_COLUMN_MASK_aiAttack_pickPanelInPreferredColumns_81065A8;
        pick.y = entry >> 4;
        if (pick.x != vars->TargetPanelX || pick.y != vars->TargetPanelY) {
            return pick;
        }
    }

    pick.x = 0; /* every candidate is the current panel */
    return pick;
}

/* aiAttack_pickPanelInPreferredColumns_81065A8(r5 = battle object, r7 = AI attack vars) -> r0 = panel x (0 = none), r1 = panel y */
Next aiAttack_pickPanelInPreferredColumns_81065A8(void) {
    u32 object = R5;
    u32 vars = R7;
    PanelPick_sub_81065A8 pick = pick_target_panel_sub_81065A8(G(BattleObject, object), G(AIAttackVars, vars));
    R0 = pick.x;
    R1 = pick.y;
    R5 = object;
    R7 = vars;
    RETURN_TO_CALLER();
}

/* ── ai_applyAttackDamage ── */
SpawnBDResult spawn_object_bd(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                              u32 damage);

/* Spawn the BD battle object that deals this attack's damage on the target panel.
 * spawnArg3 and spawnArg4 are passed through unchanged from the caller to the spawner.
 * The attack's init flag serves as the spawner's element argument. */
SpawnBDResult apply_attack_damage(AIAttackVars *attackVars, u32 spawnArg3, u32 spawnArg4, BattleObject *attacker) {
    return spawn_object_bd(attackVars->TargetPanelX, attackVars->TargetPanelY, attackVars->HitElementFlags, spawnArg3,
                           spawnArg4, attacker, attackVars->DamageAndExtraDamage);
}

Next ai_applyAttackDamage(void) {
    u32 attacker = R5, callerR6 = R6;
    /* the spawner also takes the damage word (Damage and ExtraDamage) in r6, outside its C parameters */
    R6 = *(const u32 *)&G(AIAttackVars, R7)->Damage;
    SpawnBDResult result = apply_attack_damage(G(AIAttackVars, R7), R3, R4, G(BattleObject, attacker));
    R5 = attacker;
    R6 = callerR6;
    RETURN_TO_CALLER();
}

/* ── object_highlightPanelByAlliance ── */
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

/* Panel region shape passed to highlight_panel_region */
#define HIGHLIGHT_REGION_BY_ALLIANCE 0x11

/* Highlight a fixed panel region whose centre panel depends on the object's alliance.
 * The table at A_dword_810668C holds one (panel X, panel Y) byte pair per alliance.
 * Returns the values the region highlight leaves behind. */
static HighlightRegionLeftovers highlight_alliance_region(BattleObject *obj) {
    const Rec_dword_810668C *centre = &dword_810668C[obj->Alliance];
    u32 panelX = centre->unk_00;
    u32 panelY = centre->unk_01;
    u32 allianceAndFlip = obj->AllianceAndDirectionFlip;

    return highlight_panel_region(panelX, panelY, HIGHLIGHT_REGION_BY_ALLIANCE, allianceAndFlip);
}

void highlight_panel_by_alliance(BattleObject *obj) {
    highlight_alliance_region(obj);
}

/* object_highlightPanelByAlliance(r5 = battle object). */
Next object_highlightPanelByAlliance(void) {
    HighlightRegionLeftovers leftovers = highlight_alliance_region(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_shakeGroundSpawnHitInFront_8106690 ── */
FrontDirection front_direction_of(BattleObject *obj);
LinkedSpawnResult_battle_spawnObject81LinkedToSource spawn_object81_linked_to_source(u32 panelX, u32 panelY,
                                                                                     u32 element, u32 spawnArg3,
                                                                                     u32 spawnParam,
                                                                                     BattleObject *source, u32 damage);

enum { GROUND_HIT_BASE_FLAGS = 1 | (0x0B << 8) | (1 << 24) };

/* Spawn a ground-shake hit one panel in front of the attacker, linked to the attacker. */
LinkedSpawnResult_battle_spawnObject81LinkedToSource ai_shakeGroundSpawnHit(BattleObject *attacker,
                                                                            AIAttackVars *attackVars) {
    u32 direction = front_direction_of(attacker).facing_multiplier;
    u32 column = attacker->PanelX + direction;
    u32 row = attacker->PanelY;
    u32 initFlag = attackVars->HitElementFlags;
    u32 attackBoost = attackVars->AttackBoost2;
    u32 spawnFlags = GROUND_HIT_BASE_FLAGS | (attackBoost << 16);

    /* Damage and ExtraDamage share the hit object's damage word. */
    u32 damageWord;
    __builtin_memcpy(&damageWord, &attackVars->Damage, sizeof(damageWord));

    return spawn_object81_linked_to_source(column, row, initFlag, 0, spawnFlags, attacker, damageWord);
}

Next ai_shakeGroundSpawnHitInFront_8106690(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR6 = R6;
    ai_shakeGroundSpawnHit(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_targetFrontPanelTwice ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_targetFrontPanelTwice(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

Sub80DCEC6Result spawn_object_be(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams, BattleObject *parent);
/* generated wrapper: ai_spawnLinkedObjectAtPanel_80DCEC6 calls its typed function spawn_object_be directly (C values, no guest registers) */
static inline u32 call_ai_spawnLinkedObjectAtPanel_80DCEC6(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ,
                                                           u32 spawnParams, BattleObject *parent) {
    return spawn_object_be(panelX, panelY, spawnY, spawnZ, spawnParams, parent).r2;
}

/* Rows 1..3 are the whole height of the battle field. */
#define FIRST_PANEL_ROW 1
#define LAST_PANEL_ROW  3

/* Flag bits passed to the linked spawn: its fourth argument and the
 * high bits of the object parameters. */
#define LINKED_SPAWN_FLAGS 0xC00

/* Spawn one linked object on each panel of the column directly in front of
 * the attacker (top row to bottom row).
 * spawnArg is the spawner's third argument. Each spawn hands its resulting
 * value on to the next one. */
void target_front_column(BattleObject *attacker, AIAttackVars *attackVars, u32 spawnArg) {
    /* the wrappers take the object's guest address */
    BattleObject *attackerAddr = attacker;

    for (u32 panelY = FIRST_PANEL_ROW; panelY <= LAST_PANEL_ROW; panelY++) {
        u32 facing = call_object_getFrontDirection_ai_targetFrontPanelTwice(attackerAddr);
        u32 panelX = attacker->PanelX + facing;

        u32 boost = attackVars->AttackBoost2;
        u32 cycles = attackVars->TimerOrCycles;
        u32 objectParams = (boost * cycles) | LINKED_SPAWN_FLAGS;

        spawnArg = call_ai_spawnLinkedObjectAtPanel_80DCEC6(panelX, panelY, spawnArg, LINKED_SPAWN_FLAGS, objectParams,
                                                            attackerAddr);
    }
}

/* ai_targetFrontPanelTwice(spawn argument, attacker, attack vars)
 * The registers the spawn call leaves behind are kept as it returns them;
 * the fourth register is preserved. */
Next ai_targetFrontPanelTwice(void) {
    u32 savedR4 = R4; /* the spawn call's wrapper overwrites R4 */
    target_front_column(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_aiSpawnShotInFrontColumn_81066EA ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
SpawnChildResult_sub_80DD03A spawn_child_object_sub_80DD03A(u32 panelX, u32 panelY, u32 element, u32 spawnArg3,
                                                            u32 spawnArg4, BattleObject *parent, u32 damage);

enum {
    FALLBACK_TARGET_ROW = 2, /* middle row of the battle grid */
};

/* Spawns a linked attack object on the panel column in front of `object`, on the
 * attack target's row, falling back to the middle row when that panel is not
 * valid. */
SpawnChildResult_sub_80DD03A spawn_linked_front_panel(BattleObject *object, AIAttackVars *attack_vars) {
    u32 front_direction = front_direction_of(object).facing_multiplier;
    u32 column = front_direction + object->PanelX;

    BattleObject *target = attack_vars->TargetObjectPtr;
    u32 row = target->PanelY;

    if (panel_on_grid(column, row).valid == 0) {
        row = FALLBACK_TARGET_ROW;
    }

    u32 element = attack_vars->HitElementFlags;
    u32 difficulty_tier = attack_vars->AttackVariant;
    u32 damage = attack_vars->DamageAndExtraDamage;

    return spawn_child_object_sub_80DD03A(column, row, element, 0, difficulty_tier, object, damage);
}

/* battle_aiSpawnShotInFrontColumn_81066EA: inputs r5 (object), r7 (attack vars). r4, r5 and r6 are
 * held across the call because the original leaves them unchanged. */
Next battle_aiSpawnShotInFrontColumn_81066EA(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    SpawnChildResult_sub_80DD03A spawned = spawn_linked_front_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_lookupTargetPanelByMode_8106718 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_sub_8106718(void) {
    return step_positive_rng().value;
}

enum {
    FIRST_PANEL_ROW_aiAttack_lookupTargetPanelByMode_8106718 = 1,
    MIDDLE_PANEL_ROW = 2,
    LAST_PANEL_ROW_aiAttack_lookupTargetPanelByMode_8106718 = 3,
    RANDOM_CHOICES_PER_ROW = 2
};

/* Pick the panel for the AI attack with two table lookups. The column comes
 * from the mode and the alliance. A nonzero mode takes the row from the
 * attacker's own row. Mode 0 takes it from the target's row and a random bit. */

ai_lookup_result compute_ai_lookup(u32 mode, BattleObject *battleObj, AIAttackVars *aiVars) {
    /* The random bit is drawn first, as in the original. */
    u32 randomBit = call_GetPositiveSignedRNG_sub_8106718() & 1;

    u32 alliance = battleObj->Alliance;
    u32 panelX = dword_810675C[mode + (alliance << 1)];
    u32 panelY;

    if (mode != 0) {
        /* Panel rows are 1-based; index the row table from 0. */
        u32 ownRowIndex = battleObj->PanelY - 1;
        panelY = dword_8106770[ownRowIndex];
    } else {
        BattleObject *target = aiVars->TargetObjectPtr;
        u32 targetRow = target->PanelY;

        /* A target outside the field's rows counts as being in the middle one. */
        u32 row;
        if (targetRow >= FIRST_PANEL_ROW_aiAttack_lookupTargetPanelByMode_8106718 &&
            targetRow <= LAST_PANEL_ROW_aiAttack_lookupTargetPanelByMode_8106718) {
            row = targetRow;
        } else {
            row = MIDDLE_PANEL_ROW;
        }

        u32 choiceIndex = (row - 1) * RANDOM_CHOICES_PER_ROW + randomBit;
        panelY = byte_8106764[choiceIndex];
    }

    ai_lookup_result panel = {panelX, panelY};
    return panel;
}

/* aiAttack_lookupTargetPanelByMode_8106718(r0 = mode, r5 = battle object, r7 = AI attack vars) -> r0, r1 */
Next aiAttack_lookupTargetPanelByMode_8106718(void) {
    ai_lookup_result res = compute_ai_lookup(R0, G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = res.r0;
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── aiAttack_slideSetVelocityAndTimer_8106774 ── */
FrontDirection front_direction_of(BattleObject *obj);

/* One panel column is 40 pixels wide, in 16.16 fixed point. */
#define PANEL_WIDTH_FIXED_aiAttack_slideSetVelocityAndTimer_8106774 (40u << 16)

/* Sets the AI attack's X velocity from facing direction and difficulty tier,
 * and the step timer from the distance to the target panel column.
 * reverse: nonzero flips the facing direction.
 * object: the attacking battle object. ai_vars: its AI attack vars. */
void set_attack_velocity_and_step_timer(u32 reverse, BattleObject *object, AIAttackVars *ai_vars) {
    s32 facing = front_direction_of(object).facing_multiplier;
    if (reverse != 0) {
        facing = -facing;
    }

    /* Speed for this difficulty tier. */
    u32 speed = byte_81067B8[ai_vars->AttackVariant];
    object->XVelocity = facing * speed;

    /* Target panel column for this alliance and direction. */
    u32 target_index = (object->Alliance << 1) + reverse;
    s32 distance = dword_81067CC[target_index] - object->PanelX;
    if (distance < 0) {
        distance = -distance;
    }

    /* Step timer = distance to travel divided by the speed. */
    ai_vars->StepTimer =
        bios_divide(distance * PANEL_WIDTH_FIXED_aiAttack_slideSetVelocityAndTimer_8106774, speed).quotient;
}

Next aiAttack_slideSetVelocityAndTimer_8106774(void) {
    set_attack_velocity_and_step_timer(R0, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnSlideCollisionRegion_81067D0 ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    SLIDE_REGION_CONFIG = 0x57050618, /* region configuration word for the spawn */
    SLIDE_REGION_COLOR_BYTES = 3      /* color bytes the spawner stores in the region's extra vars */
};

/* aiAttack_spawnSlideCollisionRegion_81067D0: spawns a collision region one panel ahead of the sliding
 * battle object, on the same row and on the side it is moving to, with the attack's element. */
CollisionRegionResult spawn_region_ahead(BattleObject *object, AIAttackVars *attackVars) {
    /* Face the direction of travel; a velocity of 0 or less faces left. */
    s32 facing = -1;
    if ((s32)object->XVelocity > 0) {
        facing = 1;
    }

    u32 panelX = object->PanelX + facing;
    u32 panelY = object->PanelY;
    u32 element = attackVars->HitElementFlags;

    /* The attacker is the template the region copies its side and flip from. */
    return spawn_collision_region_impl(panelX, panelY, element, 0, SLIDE_REGION_CONFIG, object,
                                       attackVars->DamageAndExtraDamage, SLIDE_REGION_COLOR_BYTES);
}

/* aiAttack_spawnSlideCollisionRegion_81067D0(r5 = object, r7 = attack vars) -> r1, r2, r3 */
Next aiAttack_spawnSlideCollisionRegion_81067D0(void) {
    CollisionRegionResult res = spawn_region_ahead(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = res.panel_x, R2 = res.panel_y, R3 = res.element;
    RETURN_TO_CALLER();
}
