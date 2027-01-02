/*
 * battle/battle_phases.c
 * The phases of a battle one by one: intro, main step, turn change, win, loss and the wait for a link partner.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_runMainStep_800801C ── */
void update_record_flag_state(BattleObject *obj, u32 *soundParam, u32 *entryAddress);
void update_main_flow(Rec_update_main_flow_flow *flow, u32 *side_or_mask, u32 *state_address, u32 *alliance);
KindEffectResult update_battle_end_wait(Rec_update_battle_end_wait_controller *controller, u32 *effect_side,
                                        u32 *effect_detail);
void step_end_countdown_to_result(Rec_step_end_countdown_to_result_obj *obj, u32 *flags_or_count, u32 effect_arg,
                                  KindEffectResult *kind_effect);
void run_victory_sequence(Rec_winner_countdown_obj *obj);
StoryStepResult run_per_frame_story_step(NaviStats *stats, u32 *buttons_or_status);
void dispatch_object_state(NaviStats *object, u32 *damageComparison);
void battle_stepIntroPhase_body(Rec_battle_stepIntroPhase_body_obj *intro, Rec_tick_state_base *state_machine,
                                u32 *beast_out_lockout, u32 *ai_data_address);
void battle_controller_tick(BattleIntroController *controller, const u32 *first_descriptor_block,
                            const u32 *second_descriptor_block, u32 *player_version, u32 *copy_status);
void battle_advanceStateTimer(BattleObject *obj);
void run_ai_script_if_flagged_with_shuffle_value(u32 *shuffle_value, u32 *unmet_cost);

/* What the battle's main step does now (byte offsets into off_8008038) */
enum {
    MAIN_STEP_INTRO = 0,
    MAIN_STEP_STORY = 4,
    MAIN_STEP_MAIN_FLOW = 8,
    MAIN_STEP_VICTORY = 12,
    MAIN_STEP_DEFEAT = 16,
    MAIN_STEP_END_COUNTDOWN = 20,
    MAIN_STEP_OBJECT_STATE = 24,
    MAIN_STEP_RECORD_FLAG = 28,
    MAIN_STEP_INTRO_PHASE = 32,
    MAIN_STEP_STATE_TIMER = 36
};

/* One frame of the battle's main step; its state is at 0x203CA70, and each step has its own view of it. Returns the
 * outcome, 0 while the battle goes on.
 * shuffle_value and unmet_cost: what the steps and the chips' scripts set last, for the caller's hand check. */
u32 dispatch_battle_object_state_battle_runMainStep_800801C(u32 *shuffle_value, u32 *unmet_cost) {
    u8 *state = dword_203CA70;
    KindEffectResult kind_effect = {.effect_arg3 = *shuffle_value};
    u32 alliance;

    switch (*state) {
    case MAIN_STEP_INTRO:
        battle_controller_tick((BattleIntroController *)state, (const u32 *)(uintptr_t)A_byte_203F558,
                               (const u32 *)(uintptr_t)A_byte_203F658, unmet_cost, shuffle_value);
        break;
    case MAIN_STEP_STORY:
        *shuffle_value = run_per_frame_story_step((NaviStats *)state, unmet_cost).effect.effect_arg3;
        break;
    case MAIN_STEP_MAIN_FLOW:
        update_main_flow((Rec_update_main_flow_flow *)state, unmet_cost, shuffle_value, &alliance);
        break;
    case MAIN_STEP_VICTORY:
        run_victory_sequence((Rec_winner_countdown_obj *)state);
        break;
    case MAIN_STEP_DEFEAT:
        *shuffle_value =
            update_battle_end_wait((Rec_update_battle_end_wait_controller *)state, unmet_cost, shuffle_value)
                .effect_arg3;
        break;
    case MAIN_STEP_END_COUNTDOWN:
        step_end_countdown_to_result((Rec_step_end_countdown_to_result_obj *)state, unmet_cost, *shuffle_value,
                                     &kind_effect);
        *shuffle_value = kind_effect.effect_arg3;
        break;
    case MAIN_STEP_OBJECT_STATE:
        dispatch_object_state((NaviStats *)state, unmet_cost);
        break;
    case MAIN_STEP_RECORD_FLAG:
        update_record_flag_state((BattleObject *)state, unmet_cost, shuffle_value);
        break;
    case MAIN_STEP_INTRO_PHASE:
        battle_stepIntroPhase_body((Rec_battle_stepIntroPhase_body_obj *)state,
                                   (Rec_tick_state_base *)(uintptr_t)A_dword_203C970, unmet_cost, shuffle_value);
        break;
    case MAIN_STEP_STATE_TIMER:
        battle_advanceStateTimer((BattleObject *)state);
        break;
    default: /* past the handler table */
        break;
    }

    run_ai_script_if_flagged_with_shuffle_value(shuffle_value, unmet_cost);
    return byte_203CA74;
}

/* battle_runMainStep_800801C() -> r0 = outcome */
Next battle_runMainStep_800801C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = dispatch_battle_object_state_battle_runMainStep_800801C(&R3, &R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runPerFrameStoryStep_8008064 ── */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_runPerFrameStoryStep_8008064(void) {
    return get_battle_effects_GetBattleEffects();
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_runPerFrameStoryStep_8008064(void) {
    return check_cross_net_battle_ready(false).status;
}

void set_struct2035280_field26(u16 value);
/* generated wrapper: setStruct2035280Field26_801E0C8 calls its typed function set_struct2035280_field26 directly (C values, no guest registers) */
static inline void call_setStruct2035280Field26_801E0C8(u32 value) {
    set_struct2035280_field26((u16)value);
}

JoypadResult update_navi_ai_joypad(u32 alliance);
BattleEndingCheck check_battle_ending(u32 carried_value);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);
u8 set_navi_gfx_and_status(u8 gfx_idx, u8 status);

enum {
    STEP_TIMER_FRAMES = 30,
    STEP_STARTED_MARK = 4,
    STEP_STATE_NEXT = 8,
    BATTLE_ENDING_STEP_ARG = 0x293,
    KIND_EFFECT_NONE = 0,
    KIND_EFFECT_PHASE = 0xC,
    KIND_EFFECT_BATTLE_ENDING = 0x10,
    PHASE_EFFECT_BATTLE_FLAG = 0x8,
    NAVI_STATUS_NO_GFX = 0xFF,
    NAVI_STATUS_CLEARED = 0,
    STRUCT2035280_FIELD26_NONE = 0xFFFF
};

/* Parts of the step's block that NaviStats does not describe, layout as this function uses it. */
typedef struct {
    u32 State; /* state word of this step */
    u8 pad_04[4];
    u16 Timer;
    u16 EndingArg; /* set only when the battle is already ending */
} StoryStepState;

/* Run one frame of this story step: update both navis' AI input, dispatch the
 * battle effect on the first frame, then advance once the cross-net check returns 0.
 * The block's Charge byte is nonzero once the effect has been dispatched.
 * buttons_or_status receives the second navi's previous held buttons, and later the recorded
 * status graphics value if the step advances. The effect dispatch may replace it in between,
 * so it is stored as soon as it is known. */
StoryStepResult run_per_frame_story_step(NaviStats *stats, u32 *buttons_or_status) {
    StoryStepState *step = (StoryStepState *)stats;

    update_navi_ai_joypad(0);
    JoypadResult joypad = update_navi_ai_joypad(1);
    *buttons_or_status = joypad.previousHeld;
    StoryStepResult result = {{0, joypad.buttonsOrState}, joypad.alliance};

    if (stats->Charge == 0) {
        step->Timer = STEP_TIMER_FRAMES;
        stats->Charge = STEP_STARTED_MARK;

        BattleEndingCheck ending = check_battle_ending(joypad.buttonsOrState);

        u32 effectKind = KIND_EFFECT_NONE;
        u32 effectArg = 0;
        if (ending.is_ending != 0) {
            step->EndingArg = BATTLE_ENDING_STEP_ARG;
            effectKind = KIND_EFFECT_BATTLE_ENDING;
        } else if (call_GetBattleEffects_battle_runPerFrameStoryStep_8008064() & PHASE_EFFECT_BATTLE_FLAG) {
            BattleState *battleState = eToolkit.BattleStatePtr;
            effectKind = KIND_EFFECT_PHASE;
            effectArg = battleState->BattlePhase;
        }

        /* the incoming overflow only shapes the flags of the dispatch, which are discarded here */
        result.effect = dispatch_kind_effect(effectKind, effectArg, joypad.previousHeld, ending.state_address, false);
    }

    if (call_comm_checkCrossNetBattleReady_801E754_battle_runPerFrameStoryStep_8008064() == 0) {
        *buttons_or_status = set_navi_gfx_and_status(NAVI_STATUS_NO_GFX, NAVI_STATUS_CLEARED);
        call_setStruct2035280Field26_801E0C8(STRUCT2035280_FIELD26_NONE);
        step->State = STEP_STATE_NEXT;
    }

    return result;
}

/* battle_runPerFrameStoryStep_8008064(r5 = step state) */
Next battle_runPerFrameStoryStep_8008064(void) {
    u32 stepAddress = R5, savedValue = R6;
    StoryStepResult result = run_per_frame_story_step(G(NaviStats, R5), &R2);
    R3 = result.effect.effect_arg3;
    R5 = stepAddress;
    R6 = savedValue;
    R7 = result.alliance;
    RETURN_TO_CALLER();
}

/* ── battle_updateMainFlow_80080D2 ── */
void clear_battle_paused(void);
/* generated wrapper: UnpauseBattle calls its typed function clear_battle_paused directly (C values, no guest registers) */
static inline void call_UnpauseBattle_battle_updateMainFlow_80080D2(void) {
    clear_battle_paused();
}

BattleFlagsResult set_battle_flags(u32 flagBits);
/* generated wrapper: battle_setFlags calls its typed function set_battle_flags directly (C values, no guest registers) */
static inline void call_battle_setFlags_battle_updateMainFlow_80080D2(u32 flagBits) {
    set_battle_flags(flagBits);
}

void update_phase_state_battle_updatePhaseState_800AE0C(void);
/* generated wrapper: battle_updatePhaseState_800AE0C calls its typed function update_phase_state_battle_updatePhaseState_800AE0C directly (C values, no guest registers) */
static inline void call_battle_updatePhaseState_800AE0C_battle_updateMainFlow_80080D2(void) {
    update_phase_state_battle_updatePhaseState_800AE0C();
}

ChipUseFrameStep step_chip_use_frame_counter(u32 frame_limit, u32 battle_state_address);
/* generated wrapper: battle_advanceUnk40IfFlagSet_800A6A6 calls its typed function advance_chip_use_frame_counter directly (C values, no guest registers) */
static inline void call_battle_advanceUnk40IfFlagSet_800A6A6_battle_updateMainFlow_80080D2(u32 *battle_state_address) {
    *battle_state_address = step_chip_use_frame_counter(0, *battle_state_address).battle_state_address;
}

void tick_time_limit_countdown(void);
/* generated wrapper: battle_tickTimeLimitCountdown_800AB7C calls its typed function tick_time_limit_countdown directly (C values, no guest registers) */
static inline void call_battle_tickTimeLimitCountdown_800AB7C_battle_updateMainFlow_80080D2(void) {
    tick_time_limit_countdown();
}

void end_battle_escaped(void);
/* generated wrapper: battle_endBattleEscaped calls its typed function end_battle_escaped directly (C values, no guest registers) */
static inline void call_battle_endBattleEscaped(void) {
    end_battle_escaped();
}

PauseBattleResult pause_battle(void);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle_battle_updateMainFlow_80080D2(void) {
    pause_battle();
}

u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline u32 call_battle_testFlag0x40_800A8F8_battle_updateMainFlow_80080D2(void) {
    return is_battle_flag_0x40_set();
}

JoypadResult update_navi_ai_joypad(u32 alliance);
BattleEndingCheck check_battle_ending(u32 carried_value);
BattlePhaseModeInfo get_battle_phase_mode(u32 incoming_side);
FlowAdvanceResult check_flow_advance_flags(u32 closed_gate_value);
u32 play_beast_out_sequence(void);
struct FreezeResult check_navi_freeze(u32 *battle_state_address);
GatedFlagsResult check_gated_flags(u32 tested_flags, BattleState *battle_state);
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);

/* Values written to the flow state word (the main battle flow's next step) */
enum {
    MAIN_FLOW_PHASE_DONE = 0x0C,
    MAIN_FLOW_CUST_GAUGE = 0x10,
    MAIN_FLOW_PHASE_MODE_7 = 0x18,
    MAIN_FLOW_ADVANCE_FLAGGED = 0x1C,
    MAIN_FLOW_INTERRUPTED = 0x20,
};

/* Battle phase modes that move the main flow on */
enum {
    PHASE_MODE_ROUND_WON_battle_updateMainFlow_80080D2 = 1,
    PHASE_MODE_CUST_GAUGE = 2,
    PHASE_MODE_SEVEN = 7,
};

enum {
    FLOW_ADVANCE_NONE = 0xFF, /* no flow advance was flagged */
    GATED_SIDE_0_BIT = 1,
    GATED_SIDE_1_BIT = 2,
    ENTRY_FIELD_28_PENALTY = 0x2900, /* amount taken from halfword +0x28 of a side's entry */
};

/* Take the penalty from the entry of the given side (0 or 1). */
static void penalize_side_entry(u32 side) {
    BattleAllianceEntry *slot = entry_slot_address(side, (u8 *)&unk_2036120).sum;
    Rec_penalize_side_entry_entry *entry = (Rec_penalize_side_entry_entry *)slot;

    entry->unk_28 -= ENTRY_FIELD_28_PENALTY;
}

/* One frame of the running battle: update both navis' AI joypads and the battle
 * phase, then decide whether the main flow moves on to another step.
 * flow is the flow state: word 0 is the current step, byte 5 the advance reason.
 * side_or_mask receives the last side, mask or penalty value the frame worked with,
 * state_address the last battle state or work address, alliance the navi side updated last. */
void update_main_flow(Rec_update_main_flow_flow *flow, u32 *side_or_mask, u32 *state_address, u32 *alliance) {
    JoypadResult joypad = update_navi_ai_joypad(0);
    *side_or_mask = joypad.previousHeld;
    *state_address = joypad.buttonsOrState;
    *alliance = joypad.alliance;
    joypad = update_navi_ai_joypad(1);
    *side_or_mask = joypad.previousHeld;
    *state_address = joypad.buttonsOrState;
    *alliance = joypad.alliance;

    call_UnpauseBattle_battle_updateMainFlow_80080D2();
    call_battle_setFlags_battle_updateMainFlow_80080D2(1);
    call_battle_updatePhaseState_800AE0C_battle_updateMainFlow_80080D2();
    call_battle_advanceUnk40IfFlagSet_800A6A6_battle_updateMainFlow_80080D2(state_address);
    BattleEndingCheck ending = check_battle_ending(*state_address);
    *state_address = ending.state_address;
    if (ending.is_ending != 0) {
        call_battle_tickTimeLimitCountdown_800AB7C_battle_updateMainFlow_80080D2();
    }

    BattlePhaseModeInfo phase = get_battle_phase_mode(*side_or_mask);
    *side_or_mask = phase.player_side;

    if (phase.mode == PHASE_MODE_ROUND_WON_battle_updateMainFlow_80080D2) {
        BattleState *battle = eToolkit.BattleStatePtr;
        if (battle->EscapeRequested != 0) {
            call_battle_endBattleEscaped();
        } else {
            battle->RoundsWon++;
            flow->unk_00 = MAIN_FLOW_PHASE_DONE;
        }
        *side_or_mask = phase.player_side;
        return;
    }
    if (phase.mode == PHASE_MODE_CUST_GAUGE) {
        BattleState *battle = eToolkit.BattleStatePtr;
        battle->CustGaugeChargeLevel++;
        flow->unk_00 = MAIN_FLOW_CUST_GAUGE;
        return;
    }
    if (phase.mode == PHASE_MODE_SEVEN) {
        flow->unk_00 = MAIN_FLOW_PHASE_MODE_7;
        return;
    }

    FlowAdvanceResult advance = check_flow_advance_flags(*side_or_mask);
    *side_or_mask = advance.FlagBit;
    *state_address = advance.WorkAddr;
    if (advance.Value != FLOW_ADVANCE_NONE) {
        flow->unk_05 = advance.Value;
        call_PauseBattle_battle_updateMainFlow_80080D2();
        flow->unk_00 = MAIN_FLOW_ADVANCE_FLAGGED;
        *state_address = play_beast_out_sequence();
        return;
    }

    u32 last_value = advance.FlagBit;
    if (call_battle_testFlag0x40_800A8F8_battle_updateMainFlow_80080D2() == 0) {
        u32 freeze_state_address = *state_address;
        struct FreezeResult freeze = check_navi_freeze(&freeze_state_address);
        *state_address = freeze_state_address;
        if (freeze.active == 0) {
            *side_or_mask = last_value;
            return;
        }
    } else {
        /* with no flow advance, the work address is the battle state's */
        GatedFlagsResult sides = check_gated_flags(*side_or_mask, eToolkit.BattleStatePtr);
        *state_address = (uintptr_t)sides.battle_state;
        last_value = sides.tested_flags;
        if (sides.flags == 0) {
            *side_or_mask = last_value;
            return;
        }
        /* bits 0 and 1 select which side's entry is penalized */
        if (sides.flags & GATED_SIDE_0_BIT) {
            penalize_side_entry(0);
            last_value = ENTRY_FIELD_28_PENALTY;
        }
        if (sides.flags & GATED_SIDE_1_BIT) {
            penalize_side_entry(1);
            last_value = ENTRY_FIELD_28_PENALTY;
        }
    }

    call_PauseBattle_battle_updateMainFlow_80080D2();
    flow->unk_00 = MAIN_FLOW_INTERRUPTED;
    *side_or_mask = last_value;
}

/* battle_updateMainFlow_80080D2(r5 = flow state) -> r2, r3, r7 */
Next battle_updateMainFlow_80080D2(void) {
    update_main_flow(G(Rec_update_main_flow_flow, R5), &R2, &R3, &R7);
    RETURN_TO_CALLER();
}

/* ── battle_runVictorySequence_80081A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

typedef struct {
    u32 r2;
} call_flags_clearBits_eStruct2035280_801BED6_result;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result call_flags_clearBits_eStruct2035280_801BED6(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result){R2};
}

u32 battle_player_side(void);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_battle_runVictorySequence_80081A4(void) {
    return battle_player_side();
}

typedef struct {
    u32 r5, r6, r7, r10;
} call_battle_playerHPRegenTick_8014040_result;
/* register form: generated wrapper: battle_playerHPRegenTick_8014040 has no typed C interface yet */
static inline call_battle_playerHPRegenTick_8014040_result call_battle_playerHPRegenTick_8014040(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_playerHPRegenTick_8014040);
    return (call_battle_playerHPRegenTick_8014040_result){R5, R6, R7, R10};
}

typedef struct {
    u32 r0, r3, r4, r5, r6, r7;
} call_battle_countOpponentActorsWithNameIdInRange_800A7A6_result_battle_runVictorySequence_80081A4;
/* register form: generated wrapper: battle_countOpponentActorsWithNameIdInRange_800A7A6 has no typed C interface yet */
static inline call_battle_countOpponentActorsWithNameIdInRange_800A7A6_result_battle_runVictorySequence_80081A4
call_battle_countOpponentActorsWithNameIdInRange_800A7A6_battle_runVictorySequence_80081A4(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_countOpponentActorsWithNameIdInRange_800A7A6);
    return (call_battle_countOpponentActorsWithNameIdInRange_800A7A6_result_battle_runVictorySequence_80081A4){
        R0, R3, R4, R5, R6, R7};
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_runVictorySequence_80081A4(void) {
    return get_battle_mode();
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_runVictorySequence_80081A4(void) {
    return get_battle_effects_GetBattleEffects();
}

typedef struct {
    u32 r2, r3, r4, r5, r7, r10;
    bool c, v;
} call_PlayMusic_result_battle_runVictorySequence_80081A4;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_runVictorySequence_80081A4 call_PlayMusic_battle_runVictorySequence_80081A4(
    u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_runVictorySequence_80081A4){R2, R3,  R4,           R5,
                                                                     R7, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

navi_table_result read_navi_table_entry(void);
typedef struct {
    u32 value;
    u32 value2;
} call_sub_800A8D4_result;
/* generated wrapper: battle_getNaviStat29TableByte_800A8D4 calls its typed function read_navi_table_entry directly (C values, no guest registers) */
static inline call_sub_800A8D4_result call_sub_800A8D4(void) {
    navi_table_result result = read_navi_table_entry();
    return (call_sub_800A8D4_result){result.r0, result.r1};
}

typedef struct {
    u32 r0, r1, r2;
} call_battle_getPhaseMode_800A152_result;
/* register form: generated wrapper: battle_getPhaseMode_800A152 has no typed C interface yet */
static inline call_battle_getPhaseMode_800A152_result call_battle_getPhaseMode_800A152(void) {
    GUEST_CALL(battle_getPhaseMode_800A152);
    return (call_battle_getPhaseMode_800A152_result){R0, R1, R2};
}

/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline void call_battle_dispatchKindEffect_801E792_battle_runVictorySequence_80081A4(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_runVictorySequence_80081A4(void) {
    return check_cross_net_battle_ready(false).status;
}

u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk02_battle_runVictorySequence_80081A4(u32 value) {
    store_ow_player_object_end_unk02((u8)value);
}

/* Frame countdown values stored at obj+8 (halfword) once the victory sequence starts. */
#define VICTORY_TIMER_SHORT 0x5E
#define VICTORY_TIMER_LONG  0x66

/* Range of opponent name IDs that skip the victory jingle. */
#define VICTORY_NAMEID_MIN 0x173
#define VICTORY_NAMEID_MAX 0x17E

#define VICTORY_FLAGS 0xE4C53

/* First frame of the victory sequence: stop the battle, mark the loser side,
 * pick and play the winner jingle, arm the countdown and dispatch the
 * win-kind effect. */
static void start_victory_sequence(Rec_winner_countdown_obj *obj) {
    call_dispatch_801DACC(VICTORY_FLAGS);
    call_flags_clearBits_eStruct2035280_801BED6(VICTORY_FLAGS);
    call_battle_playerHPRegenTick_8014040(call_battle_getStateByte0d_800A7E2_battle_runVictorySequence_80081A4());

    /* The player's opponent lost: loser side = player side value. */
    BattleState *battleState = eToolkit.BattleStatePtr;
    battleState->LoserSide = battleState->PlayerSide;
    ST8((u32)(uintptr_t)obj + 3, 4);

    /* Certain opponents: no jingle, just the long countdown. */
    if (call_battle_countOpponentActorsWithNameIdInRange_800A7A6_battle_runVictorySequence_80081A4(VICTORY_NAMEID_MIN,
                                                                                                   VICTORY_NAMEID_MAX)
            .r0 != 0) {
        ST16((u32)(uintptr_t)obj + 8, VICTORY_TIMER_LONG);
        return;
    }

    u32 song;
    u32 timer;
    u32 mode = call_GetBattleMode_battle_runVictorySequence_80081A4();
    if (mode == 4 || mode == 5 || mode == 8) {
        song = SONG_WINNER_0;
        timer = VICTORY_TIMER_SHORT;
    } else if (call_GetBattleEffects_battle_runVictorySequence_80081A4() & 2) {
        song = 0x19;
        timer = VICTORY_TIMER_SHORT;
    } else {
        song = SONG_WINNER_1;
        timer = VICTORY_TIMER_LONG;
    }

    call_PlayMusic_result_battle_runVictorySequence_80081A4 music =
        call_PlayMusic_battle_runVictorySequence_80081A4(song, song);
    ST16((u32)(uintptr_t)obj + 8, timer);

    /* Choose the effect kind; r1/r2 reaching the dispatcher are whatever the
     * last callee left there, as in the original. */
    u32 kind = 4;
    u32 argR1;
    u32 argR2;
    if (call_GetBattleEffects_battle_runVictorySequence_80081A4() & 8) {
        call_sub_800A8D4_result sub = call_sub_800A8D4();
        kind = sub.value;
        argR1 = sub.value2;
        argR2 = music.r2;
    } else {
        call_battle_getPhaseMode_800A152_result phase = call_battle_getPhaseMode_800A152();
        if (phase.r0 == 7) {
            kind = 0x14;
        }
        argR1 = phase.r1;
        argR2 = phase.r2;
    }

    call_battle_dispatchKindEffect_801E792_battle_runVictorySequence_80081A4(kind, argR1, argR2, music.r3, music.r4,
                                                                             obj, kind, music.r7);
}

/* Per-frame victory handler: start the sequence on the first frame, then
 * count down; when the timer runs out (and no CrossNet sync is pending)
 * end the battle. */
void run_victory_sequence(Rec_winner_countdown_obj *obj) {
    if (LD8((u32)(uintptr_t)obj + 3) == 0) {
        start_victory_sequence(obj);
    }

    ST16((u32)(uintptr_t)obj + 8, LD16((u32)(uintptr_t)obj + 8) - 1);

    if (call_comm_checkCrossNetBattleReady_801E754_battle_runVictorySequence_80081A4() != 0) {
        return;
    }
    if ((s32)LDS16((u32)(uintptr_t)obj + 8) > 0) {
        return;
    }

    ST8((u32)(uintptr_t)obj + 4, 1);
    eToolkit.GameStatePtr->BattleEndSubState = 1;
    call_eStruct200A008_setUnk02_battle_runVictorySequence_80081A4(0);
}

/* battle_runVictorySequence_80081A4(r5 = battle object, r10 = toolkit).
 * The original saves and restores r4/r6 (push/pop), so the adapter does too. */
Next battle_runVictorySequence_80081A4(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    run_victory_sequence(G(Rec_winner_countdown_obj, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_runLoserSequence_800825A ── */
/* battle_runLoserSequence_800825A: once-per-frame update of the post-battle wait state.
 * The first call wraps the finished fight up (flag bookkeeping, outcome copy,
 * loser jingle, link message); every call ticks the countdown and ends the
 * wait once the comm side releases the fight and the countdown has run out. */

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
u32 get_battle_effects_GetBattleEffects(void);
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);
BattlePhaseModeInfo get_battle_phase_mode(u32 incoming_side);
u32 loser_effect_timer(void);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
u32 store_ow_player_object_end_unk02(u8 value);

enum {
    END_OF_BATTLE_FLAGS = 0xE4C53, /* screen updates run once, then cleared */
    EFFECT_SHORT_WAIT = 0x2,       /* battle effects bit: shorter wait */
    EFFECT_LOSER_JINGLE = 0x8,     /* battle effects bit: play the loser song */
    SHORT_WAIT_FRAMES = 0x5E,
    NORMAL_WAIT_FRAMES = 0x66,
    PHASE_MODE_FIXED_KIND = 7, /* phase mode that overrides the effect kind */
    FIXED_EFFECT_KIND = 0x18,
    STEP_WRAP_UP_DONE = 4,
    HANDOVER_WAIT_OVER = 2,
    BATTLE_END_SUB_STATE_WAIT_OVER = 2
};

/* effect_side and effect_detail are the live values that the kind effect takes
 * as its third and fourth arguments; the screen update handlers may change the
 * detail value, so it is read only after they have run. The result is that of
 * the kind effect; when none is started it holds the detail value unchanged. */
KindEffectResult update_battle_end_wait(Rec_update_battle_end_wait_controller *controller, u32 *effect_side,
                                        u32 *effect_detail) {
    /* status, detail value, then the two compare operands */
    KindEffectResult effect = {0, *effect_detail, 0, 0};

    if (controller->unk_03 == 0) {
        /* one-time wrap-up of the finished fight */
        run_update_handlers_dispatch_801DACC(END_OF_BATTLE_FLAGS, false);
        flags_clear_bits_eStruct2035280(END_OF_BATTLE_FLAGS);

        /* store the flipped outcome flag (win <-> lose) in the battle state */
        BattleState *battle = eToolkit.BattleStatePtr;
        battle->LoserSide = battle->PlayerSide ^ 1;

        if (get_battle_effects_GetBattleEffects() & EFFECT_LOSER_JINGLE) {
            play_music_result music = play_music_PlayMusic(SONG_LOSER, 1, EFFECT_LOSER_JINGLE, 1, *effect_detail);
            *effect_detail = music.preserved_3;
        }

        u16 wait;
        if (get_battle_effects_GetBattleEffects() & EFFECT_SHORT_WAIT) {
            wait = SHORT_WAIT_FRAMES;
        } else {
            wait = NORMAL_WAIT_FRAMES;
        }
        controller->unk_08 = wait;

        /* tell the link layer how the fight ended */
        BattlePhaseModeInfo phase = get_battle_phase_mode(1);
        u32 effect_kind = loser_effect_timer();
        if (phase.mode == PHASE_MODE_FIXED_KIND) {
            effect_kind = FIXED_EFFECT_KIND;
        }
        *effect_side = phase.player_side;
        effect = dispatch_kind_effect(effect_kind, A_byte_800A8C8, phase.player_side, *effect_detail, false);

        controller->unk_03 = STEP_WRAP_UP_DONE;
    }

    /* tick the countdown one frame */
    --controller->unk_08;

    if (check_cross_net_battle_ready(false).status != 0) {
        return effect; /* link side still in control: don't end the wait locally */
    }

    if ((s16)controller->unk_08 > 0) {
        return effect; /* countdown not finished yet */
    }

    /* wait is over: hand the controller and the game state to the follow-up */
    controller->unk_04 = HANDOVER_WAIT_OVER;
    eToolkit.GameStatePtr->BattleEndSubState = BATTLE_END_SUB_STATE_WAIT_OVER;
    store_ow_player_object_end_unk02(1);
    return effect;
}

/* battle_runLoserSequence_800825A(r5 = controller, r10 = toolkit); r4-r7 leave as the caller passed them */
Next battle_runLoserSequence_800825A(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    KindEffectResult effect = update_battle_end_wait(G(Rec_update_battle_end_wait_controller, R5), &R2, &R3);
    R3 = effect.effect_arg3;
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_stepEndCountdownToResult ── */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_stepEndCountdownToResult(void) {
    return check_cross_net_battle_ready(false).status;
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_stepEndCountdownToResult(void) {
    return get_battle_effects_GetBattleEffects();
}

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_stepEndCountdownToResult(u32 battle_result) {
    store_battle_result(battle_result);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);
CustChargeCompare compare_phase_to_cust_charge(void);

/* battle_stepEndCountdownToResult: 080082DC-0800834A THUMB, bn6f asm00_1.s:11646. Countdown after a
 * battle ends. On the first frame (phase byte 0) it clears the battle flag and starts the timer. Each
 * frame it counts the timer down and waits while the link is busy. Otherwise it picks the result from
 * the battle effects and the phase check, or finishes the battle end in the game state. */

#define END_COUNTDOWN_FLAG            0xE4C53u
#define END_COUNTDOWN_KIND_EFFECT     0x1Cu
#define END_COUNTDOWN_TIMER_START     0x66u
#define END_COUNTDOWN_PHASE_STARTED   4u
#define END_COUNTDOWN_EFFECT_BIT      0x400u
#define END_COUNTDOWN_RESULT_PHASE_OK 3u
#define END_COUNTDOWN_RESULT_WIN_ID   0xCu
#define END_COUNTDOWN_RESULT_OTHER_ID 0x10u
#define END_COUNTDOWN_COMPARE_SPECIAL 2u /* phase check's special value */

/* flags_or_count and kind_effect hold values left behind for the caller: they change only where this
 * step or one of its callees produces a new one. */
void step_end_countdown_to_result(Rec_step_end_countdown_to_result_obj *obj, u32 *flags_or_count, u32 effect_arg,
                                  KindEffectResult *kind_effect) {
    /* First frame: clear the battle flag and start the countdown timer. */
    if (obj->unk_03 == 0) {
        run_update_handlers_dispatch_801DACC(END_COUNTDOWN_FLAG, false);
        FlagsClearResult cleared = flags_clear_bits_eStruct2035280(END_COUNTDOWN_FLAG);

        obj->unk_08 = END_COUNTDOWN_TIMER_START;
        obj->unk_03 = END_COUNTDOWN_PHASE_STARTED;

        /* The updated flags word is left behind unless the phase check replaces it. */
        *flags_or_count = cleared.new_flags;
        *kind_effect =
            dispatch_kind_effect(END_COUNTDOWN_KIND_EFFECT, cleared.struct_addr, cleared.new_flags, effect_arg, false);
    }

    /* Count down one frame. */
    obj->unk_08--;

    /* Wait while the link is still busy. */
    u32 link = call_comm_checkCrossNetBattleReady_801E754_battle_stepEndCountdownToResult();
    if (link != 0) {
        return;
    }

    /* The original's blt tests N of a zero-extended halfword, so it never fires. */

    /* If the effect bit is set, the phase check picks the result. */
    if ((call_GetBattleEffects_battle_stepEndCountdownToResult() & END_COUNTDOWN_EFFECT_BIT) != 0) {
        CustChargeCompare compare = compare_phase_to_cust_charge();
        *flags_or_count = compare.event_count;

        if (compare.result == 1) {
            obj->unk_00 = END_COUNTDOWN_RESULT_WIN_ID;
            return;
        }
        if (compare.result != 0 && compare.result != END_COUNTDOWN_COMPARE_SPECIAL) {
            obj->unk_00 = END_COUNTDOWN_RESULT_OTHER_ID;
            return;
        }
        /* Phase 0 or the special value falls through to the final branch. */
    }

    /* Final branch: finish the battle end in the game state. */
    call_setTwoStructs_800A840_battle_stepEndCountdownToResult(END_COUNTDOWN_RESULT_PHASE_OK);
    GameState *gameState = eToolkit.GameStatePtr;
    gameState->BattleEndSubState = END_COUNTDOWN_RESULT_PHASE_OK;
    obj->unk_04 = END_COUNTDOWN_RESULT_PHASE_OK;
}

Next battle_stepEndCountdownToResult(void) {
    u32 object = R5, saved6 = R6, saved7 = R7;
    KindEffectResult kind_effect = {.effect_arg3 = R3};
    step_end_countdown_to_result(G(Rec_step_end_countdown_to_result_obj, R5), &R2, R3, &kind_effect);
    R3 = kind_effect.effect_arg3;
    R5 = object, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── object_dispatchByState ── */
enum { STATE_WAIT_THEN_DISPATCH_EVENT = 0, STATE_SHOW_DAMAGE_TOTALS = 4 };

WaitResult_object_wait60FramesThenDispatchEvent wait_60_frames_then_dispatch_event(
    Rec_wait_60_frames_then_dispatch_event_object *object);
void show_damage_totals_prompt(Rec_show_damage_totals_prompt_obj *obj, u32 *damageComparison);

/* Run the handler for the object's current state. The state is the byte that NaviStats
 * calls Speed: here it is the byte offset of the handler in the handler table. */
void dispatch_object_state(NaviStats *object, u32 *damageComparison) {
    switch (object->Speed) {
    case STATE_WAIT_THEN_DISPATCH_EVENT:
        wait_60_frames_then_dispatch_event((Rec_wait_60_frames_then_dispatch_event_object *)object);
        break;
    case STATE_SHOW_DAMAGE_TOTALS:
        show_damage_totals_prompt((Rec_show_damage_totals_prompt_obj *)object, damageComparison);
        break;
    default:
        break; /* past the handler table: never happens */
    }
}

/* object_dispatchByState: 0800834A-08008364 THUMB, bn6f asm00_1.s:11706
 * Object is in r5. Results and flags are whatever the state handler leaves behind. */
Next object_dispatchByState(void) {
    u32 saved_r5 = R5;
    dispatch_object_state(G(NaviStats, R5), &R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_wait60FramesThenDispatchEvent ── */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);

enum {
    STEP_WAITING = 4,     /* the timer has been set up */
    PHASE_AFTER_WAIT = 4, /* object phase once the wait is over */
    WAIT_FRAMES_object_wait60FramesThenDispatchEvent = 60,
    WAIT_DONE_UPDATES = 0x800 /* battle screen updates requested after the wait */
};

/* Count 60 frames on a battle object, then request a battle screen update and advance the object's phase.
 * The result holds the value left over, the value that gives N/Z, and the operand pair that gives C/V. */
WaitResult_object_wait60FramesThenDispatchEvent wait_60_frames_then_dispatch_event(
    Rec_wait_60_frames_then_dispatch_event_object *object) {
    s32 frames;

    /* first frame: start the timer */
    if (object->unk_03 == 0) {
        object->unk_08 = 0;
        object->unk_03 = STEP_WAITING;
    }

    frames = object->unk_08 + 1;
    object->unk_08 = frames;

    if (frames < WAIT_FRAMES_object_wait60FramesThenDispatchEvent) {
        /* still waiting: neither carry nor overflow */
        return (WaitResult_object_wait60FramesThenDispatchEvent){
            frames, frames - WAIT_FRAMES_object_wait60FramesThenDispatchEvent, 0, 0};
    }

    /* the timer compare cannot overflow */
    DispatchResult_dispatch_801DACC updates = run_update_handlers_dispatch_801DACC(WAIT_DONE_UPDATES, false);

    object->unk_02 = PHASE_AFTER_WAIT;
    /* carry and overflow are whatever the update dispatch left */
    return (WaitResult_object_wait60FramesThenDispatchEvent){PHASE_AFTER_WAIT, PHASE_AFTER_WAIT, updates.overflow_seed,
                                                             updates.overflow_seed & 1};
}

Next object_wait60FramesThenDispatchEvent(void) {
    wait_60_frames_then_dispatch_event(G(Rec_wait_60_frames_then_dispatch_event_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_showDamageTotalsPrompt ── */
u32 get_player_total_damage_taken(u32 alliance);
u32 set_damage_taken_comparison(u32 damageA, u32 damageB, Rec_set_damage_taken_comparison_recordAddr *recordAddr);
PhaseUpdateResult update_phase_state(u32 substate_value);

/* The first word of the prompt object, as this function writes it (layout as this function uses it). */
typedef struct {
    u32 State;
} DamageTotalsPromptObject;

enum {
    PROMPT_SUBSTATE_SHOWN = 4,        /* sub-state once the totals are shown */
    PHASE_STEP_ROUND_WON = 1,         /* phase update asks to count a won round */
    PHASE_STEP_GAUGE_CHARGE = 2,      /* phase update asks to raise the custom gauge charge */
    PROMPT_STATE_AFTER_ROUND = 0x0C,  /* next object state after counting the round */
    PROMPT_STATE_AFTER_CHARGE = 0x10, /* next object state after raising the gauge charge */
    PROMPT_STATE_DEFAULT = 0x14       /* next object state otherwise */
};

/* Shows the damage totals once, then advances the battle phase.
 * The first pass also hands back the value of the damage comparison. */
void show_damage_totals_prompt(Rec_show_damage_totals_prompt_obj *obj, u32 *damageComparison) {
    if (obj->unk_03 == 0) {
        /* First pass: total the damage taken by each side and set up the comparison. */
        u32 firstDamage = get_player_total_damage_taken(1);
        u32 secondDamage = get_player_total_damage_taken(0);
        *damageComparison =
            set_damage_taken_comparison(firstDamage, secondDamage, (Rec_set_damage_taken_comparison_recordAddr *)obj);
        obj->unk_03 = PROMPT_SUBSTATE_SHOWN;
        return;
    }

    /* Later passes: advance the battle phase and act on the step it reports. */
    PhaseUpdateResult phase = update_phase_state(0);
    if (phase.pending != 0) {
        return;
    }

    DamageTotalsPromptObject *prompt = (DamageTotalsPromptObject *)obj;
    if (phase.outcome == PHASE_STEP_ROUND_WON) {
        eToolkit.BattleStatePtr->RoundsWon++;
        prompt->State = PROMPT_STATE_AFTER_ROUND;
    } else if (phase.outcome == PHASE_STEP_GAUGE_CHARGE) {
        eToolkit.BattleStatePtr->CustGaugeChargeLevel++;
        prompt->State = PROMPT_STATE_AFTER_CHARGE;
    } else {
        prompt->State = PROMPT_STATE_DEFAULT;
    }
}

Next battle_showDamageTotalsPrompt(void) {
    u32 saved_r5 = R5;
    show_damage_totals_prompt(G(Rec_show_damage_totals_prompt_obj, R5), &R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_checkRecordFlag3TriggerSfx_80083E4 ── */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_sub_80083E4(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

RecordFlagRead read_record_flag(u32 index);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    RECORD_FLAG_TRIGGER_SOUND = 0x9F,
    RECORD_FLAG_TRIGGER_SOUND_PARAM = 8, /* the flag bit mask the record lookup leaves behind */
    RECORD_FLAG_TRIGGERED_STATE = 8,
    RECORD_FLAG_SCREEN_UPDATE_MASK = 0x200
};

/* Trigger the sound and screen update when the selected record has bit 3 set.
 * The sound parameter and record entry address are handed out before those calls,
 * because the screen update handlers may replace them. */
void update_record_flag_state(BattleObject *obj, u32 *soundParam, u32 *entryAddress) {
    RecordFlagRead record = read_record_flag(obj->Param2);
    *soundParam = RECORD_FLAG_TRIGGER_SOUND_PARAM;
    *entryAddress = (uintptr_t)record.entry;
    if (!record.bit3_set) {
        return;
    }

    play_sound_effect(RECORD_FLAG_TRIGGER_SOUND, RECORD_FLAG_TRIGGER_SOUND_PARAM);

    /* Replace the entire object header in one word. */
    const u32 triggeredState = RECORD_FLAG_TRIGGERED_STATE;
    __builtin_memcpy(obj, &triggeredState, sizeof triggeredState);

    call_dispatch_801DACC_sub_80083E4(RECORD_FLAG_SCREEN_UPDATE_MASK);
}

Next battle_checkRecordFlag3TriggerSfx_80083E4(void) {
    update_record_flag_state(G(BattleObject, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_introControllerTick_800840C ── */
void timer_reset_and_start(void);
/* generated wrapper: timer_resetAndStart_801482C calls its typed function timer_reset_and_start directly (C values, no guest registers) */
static inline void call_timer_resetAndStart_801482C(void) {
    timer_reset_and_start();
}

PlayerSearch search_player_actor(u32 alliance, u32 version);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer(u32 alliance, u32 *version) {
    PlayerSearch player_search = search_player_actor(alliance, *version);
    *version = player_search.version;
    return player_search.found.actor;
}

void install_descriptor_blocks(const u32 *src0, const u32 *src1);
u32 run_controller_step(void);
u32 tick_navi_countdown_timer(BattleObject *battle_object, u32 untouched_value);

enum { INTRO_SETUP_DONE = 4, INTRO_TIMER_STARTED = 4, INTRO_STATE_FINISHED = 4, DESCRIPTOR_BLOCK_BYTES = 0x10 };

/* Per-frame driver of the battle intro controller.
 * The two descriptor blocks are installed once. The controller step must report idle
 * before the intro goes on. The timer is started on the first idle frame. Afterwards
 * the navi countdown timer of each player is ticked and the controller is marked finished.
 * player_version follows the value that the calls made here hand on to each other;
 * copy_status is a value that installing the descriptor blocks must not change. */
void battle_controller_tick(BattleIntroController *controller, const u32 *first_descriptor_block,
                            const u32 *second_descriptor_block, u32 *player_version, u32 *copy_status) {
    /* One-time setup. */
    if (controller->SetupStep == 0) {
        u32 status_before_copy = *copy_status;
        install_descriptor_blocks(first_descriptor_block, second_descriptor_block);
        *player_version = DESCRIPTOR_BLOCK_BYTES;
        *copy_status = status_before_copy;
        controller->SetupStep = INTRO_SETUP_DONE;
    }

    /* Advance the controller; wait until it reports idle. */
    if (run_controller_step() != 0) {
        return;
    }

    /* First idle frame: start the timer. */
    if (controller->TimerStep == 0) {
        call_timer_resetAndStart_801482C();
        controller->TimerStep = INTRO_TIMER_STARTED;
        return;
    }

    /* Later frames: tick each player's navi countdown timer, then mark the intro finished. */
    BattleObject *player = call_battle_findPlayer(0, player_version);
    *player_version = tick_navi_countdown_timer(player, *player_version);
    BattleObject *opponent = call_battle_findPlayer(1, player_version);
    *player_version = tick_navi_countdown_timer(opponent, *player_version);
    controller->State = INTRO_STATE_FINISHED;
}

Next battle_introControllerTick_800840C(void) {
    battle_controller_tick(G(BattleIntroController, R5), G(const u32, A_byte_203F558), G(const u32, A_byte_203F658),
                           &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_stepIntroPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_stepIntroPhase(void) {
    return get_battle_mode();
}

FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline bool call_TestBattleFlag_0x40_battle_stepIntroPhase(void) {
    FlagTestResult result = test_battle_flag_mask(0x40u);
    return result.masked == 0;
}

void init_player_tracker_with_version(u32 *version);
PlayerSearch search_player_actor(u32 alliance, u32 version);
u32 tick_beast_out_lockout(BattleObject *battle_object, u32 unread_value);
TwoSlotTick tick_two_slots(Rec_tick_state_base *base, u32 ai_flag_copy, u32 ai_data_address);

/* battle_stepIntroPhase: 08008452-08008492 THUMB, bn6f asm00_1.s:11708
 *
 * Runs one step of the battle intro.
 *   - Unless battle mode is 5, the intro ends at once if TestBattleFlag_0x40 is set.
 *   - On the first step, the player tracker is initialised, both players' AI timers
 *     are ticked and the intro's sub-state byte (+3) is set to INTRO_SUBSTATE_SETUP_DONE.
 *   - Every step then ticks the two-slot state machine; when it returns 0, the intro is marked done. */

enum {
    BATTLE_MODE_IGNORES_END_FLAG = 5, /* in this mode the battle flag does not end the intro */
    INTRO_STATE_DONE = 0x24,          /* written to the state word when the intro ends */
    INTRO_SUBSTATE_SETUP_DONE = 4     /* byte at +3 once the player AI timers are started */
};

/* Looks up the player on `alliance` and ticks its AI timer. */
static void tick_player_ai_timer(u32 alliance, u32 *beast_out_lockout) {
    PlayerSearch search = search_player_actor(alliance, *beast_out_lockout);
    *beast_out_lockout = tick_beast_out_lockout(search.found.actor, search.version);
}

/* beast_out_lockout is set from the last tick_beast_out_lockout call; it stays as it is when there is none.
 * ai_data_address is set from the last tick_two_slots call; it stays as it is when there is none. */
void battle_stepIntroPhase_body(Rec_battle_stepIntroPhase_body_obj *intro, Rec_tick_state_base *state_machine,
                                u32 *beast_out_lockout, u32 *ai_data_address) {
    /* Unless the mode is 5, end the intro right away if the battle flag is set.
     * The flag is only checked when the mode is not 5. */
    if (call_GetBattleMode_battle_stepIntroPhase() != BATTLE_MODE_IGNORES_END_FLAG &&
        !call_TestBattleFlag_0x40_battle_stepIntroPhase()) {
        intro->unk_00 = INTRO_STATE_DONE;
        return;
    }

    /* First step: start both players' AI timers, then record that setup is done. */
    if (intro->unk_03 == 0) {
        init_player_tracker_with_version(beast_out_lockout);
        tick_player_ai_timer(0, beast_out_lockout);
        tick_player_ai_timer(1, beast_out_lockout);
        intro->unk_03 = INTRO_SUBSTATE_SETUP_DONE;
    }

    /* Every step: the intro finishes once the state machine reports zero. */
    TwoSlotTick slot_tick = tick_two_slots(state_machine, *beast_out_lockout, *ai_data_address);
    *ai_data_address = slot_tick.ai_data_address;
    *beast_out_lockout = slot_tick.ai_flag_copy;
    if (slot_tick.state == 0) {
        intro->unk_00 = INTRO_STATE_DONE;
    }
}

/* Thin entry point: the intro object pointer arrives in r5. */
Next battle_stepIntroPhase(void) {
    u32 object = R5, saved_r6 = R6, saved_r7 = R7;
    battle_stepIntroPhase_body(G(Rec_battle_stepIntroPhase_body_obj, R5), G(Rec_tick_state_base, A_dword_203C970), &R2,
                               &R3);
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objAdvanceStateTimer_8008492 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_objAdvanceStateTimer_8008492(void) {
    return get_battle_mode();
}

FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline bool call_TestBattleFlag_0x40(void) {
    FlagTestResult result = test_battle_flag_mask(0x40u);
    return result.masked == 0;
}

u32 run_controller_step(void);
/* generated wrapper: battle_runControllerStep_801483C calls its typed function run_controller_step directly (C values, no guest registers) */
static inline u32 call_runControllerStep(void) {
    return run_controller_step();
}

void timer_reset_and_start(void);
/* generated wrapper: timer_resetAndStart_801482C calls its typed function timer_reset_and_start directly (C values, no guest registers) */
static inline void call_timer_resetAndStart_801482C_battle_objAdvanceStateTimer_8008492(void) {
    timer_reset_and_start();
}

#define BATTLE_MODE_CHECK   5
#define STATE_TIMING_DONE   6
#define STATE_TIMER_STARTED 4

/* Advances the object's state timer. */
void battle_advanceStateTimer(BattleObject *obj) {
    /* Outside battle mode 5, a set battle flag sends the object straight to state 6. */
    if (call_GetBattleMode_battle_objAdvanceStateTimer_8008492() != BATTLE_MODE_CHECK) {
        if (!call_TestBattleFlag_0x40()) {
            obj->Param1 = STATE_TIMING_DONE;
            return;
        }
    }

    /* Let the battle controller run one step; a nonzero result ends this call early. */
    u32 step_result = call_runControllerStep();
    if (step_result != 0) {
        return;
    }

    /* If the timer was already started, move on to state 6. */
    if (obj->Type != 0) {
        obj->Param1 = STATE_TIMING_DONE;
        return;
    }

    /* Otherwise start the timer and mark the object as timing. */
    call_timer_resetAndStart_801482C_battle_objAdvanceStateTimer_8008492();
    obj->Type = STATE_TIMER_STARTED;
}

/* battle_objAdvanceStateTimer_8008492(battle object) */
Next battle_objAdvanceStateTimer_8008492(void) {
    battle_advanceStateTimer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── clearDword_203CA70Record_80084C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Clear the 12-byte dword record at dword_203CA70 (bn6f: ZeroFillByWord(dword_203CA70, 0xC)). */
#define DWORD_203CA70_RECORD_BYTES 0xC

void clear_dword_203CA70_record(void) {
    call_ZeroFillByWord(A_dword_203CA70, DWORD_203CA70_RECORD_BYTES);
}

/* clearDword_203CA70Record_80084C0: clears the record, returns to caller.
 * Outputs r2 r3 r5 are left as the callee and the preserved-register rules leave them. */
Next clearDword_203CA70Record_80084C0(void) {
    clear_dword_203CA70_record();
    RETURN_TO_CALLER();
}

/* ── battle_runStepHandler203CA70_80084F0 ── */
u32 update_joypads_and_check_cross_net(Rec_update_joypads_and_check_cross_net_state *state, u32 *heldButtons,
                                       KindEffectResult *effect, bool entryOverflow);
void dispatch_next_phase(Rec_dispatch_next_phase_flowState *flowState, u32 *latest_battle_value,
                         u32 *latest_battle_address, u32 *joypad_alliance);
bool dispatch_update_by_state(Rec_dispatch_update_by_state_object *object, CrossNetIntroState *object_address,
                              u32 carried_a, u32 carried_b, u32 carried_c);
u32 battle_end_loser_step(Rec_battle_end_loser_step_seq *seq, u32 effect_data, u32 *effect_setting);
EffectWaitArgs battle_effectWait_tick(EffectWaitRecord *wait, EffectWaitArgs args, bool overflow);
void battle_introStepDispatch_typed(Rec_battle_introStepDispatch_typed_stepState *stepState,
                                    Rec_winner_countdown_obj *battle, u32 effectY, u32 effectZ, u32 effectParam,
                                    u32 effectExtraA, u32 effectExtraB);
void check_record_flag_finish(Rec_check_record_flag_finish_npc *npc, u32 *flag_mask_out, u32 *entry_address_out);

/* Selectors of off_8008508 (a byte offset; the ROM words, in order: 0x08008529, 0x0800855f, 0x08008665, 0x08008765, 0x080087d9, 0x08008841, 0x08008901). */
enum {
    RUN_BATTLE_STEP_INIT_AND_CHECK_CROSS_NET = 0,
    RUN_BATTLE_DISPATCH_NEXT_PHASE = 4,
    RUN_E_DISPATCH_UPDATE_BY_STATE = 8,
    RUN_BATTLE_END_SEQUENCE_LOSER_STEP = 12,
    RUN_BATTLE_EFFECT_WAIT_DISPATCH = 16,
    RUN_BATTLE_INTRO_STEP_DISPATCH = 20,
    RUN_NPC_CHECK_RECORD_FLAG_FINISH = 24,
};

/* Run the current step of the cross-net intro or ending and report whether it is over. */
static u32 run_battle_phase(u32 carried_a, u32 carried_b, u32 carried_c, u32 effectExtraA, u32 effectExtraB) {
    /* what the handlers leave in these is not read after the call */
    u32 heldButtons = carried_a;
    u32 latest_battle_address = carried_b;
    u32 joypad_alliance = effectExtraB;
    KindEffectResult effect = {0};
    CrossNetIntroState *state = (CrossNetIntroState *)dword_203CA70;
    switch (dword_203CA70[0]) {
    case RUN_BATTLE_STEP_INIT_AND_CHECK_CROSS_NET:
        update_joypads_and_check_cross_net((Rec_update_joypads_and_check_cross_net_state *)state, &heldButtons, &effect,
                                           false);
        break;
    case RUN_BATTLE_DISPATCH_NEXT_PHASE:
        dispatch_next_phase((Rec_dispatch_next_phase_flowState *)state, &heldButtons, &latest_battle_address,
                            &joypad_alliance);
        break;
    case RUN_E_DISPATCH_UPDATE_BY_STATE:
        dispatch_update_by_state((Rec_dispatch_update_by_state_object *)state, state, carried_a, carried_b, carried_c);
        break;
    case RUN_BATTLE_END_SEQUENCE_LOSER_STEP:
        battle_end_loser_step((Rec_battle_end_loser_step_seq *)state, carried_b, &heldButtons);
        break;
    case RUN_BATTLE_EFFECT_WAIT_DISPATCH:
        battle_effectWait_tick((EffectWaitRecord *)state, (EffectWaitArgs){carried_a, carried_b}, false);
        break;
    case RUN_BATTLE_INTRO_STEP_DISPATCH:
        battle_introStepDispatch_typed((Rec_battle_introStepDispatch_typed_stepState *)state,
                                       (Rec_winner_countdown_obj *)state, carried_a, carried_b, carried_c, effectExtraA,
                                       effectExtraB);
        break;
    case RUN_NPC_CHECK_RECORD_FLAG_FINISH:
        check_record_flag_finish((Rec_check_record_flag_finish_npc *)state, &heldButtons, &latest_battle_address);
        break;
    default: /* past the handler table */
        break;
    }
    return byte_203CA74;
}

/* battle_runStepHandler203CA70_80084F0(no arguments) */
Next battle_runStepHandler203CA70_80084F0(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = run_battle_phase(R2, R3, R4, R6, R7);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stepInitAndCheckCrossNet_8008528 ── */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_sub_8008528(void) {
    return check_cross_net_battle_ready(false).status;
}

JoypadResult update_navi_ai_joypad(u32 alliance);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

enum {
    SETUP_TIMER_FRAMES = 30,
    STEP_SETUP_DONE = 4,        /* any nonzero step skips the one-time setup */
    STATE_WORD_NEXT_HANDLER = 4 /* whole state word: selects the next table handler */
};

/* Update both navis' joypads, run the one-time step setup, and advance to the
 * next handler once the cross-net ready check returns 0.
 * The held buttons of navi 1 are handed out, and `effect` receives the result of
 * the effect dispatch; without a dispatch it carries navi 1's new buttons in its
 * second member. Returns the alliance of the last joypad update. */
u32 update_joypads_and_check_cross_net(Rec_update_joypads_and_check_cross_net_state *state, u32 *heldButtons,
                                       KindEffectResult *effect, bool entryOverflow) {
    update_navi_ai_joypad(0);
    JoypadResult pad = update_navi_ai_joypad(1);
    *heldButtons = pad.previousHeld;
    *effect = (KindEffectResult){0, pad.buttonsOrState, 0, 0};

    if (state->unk_03 == 0) {
        state->unk_04 = 0;
        state->unk_08 = SETUP_TIMER_FRAMES;
        state->unk_03 = STEP_SETUP_DONE;
        /* the second joypad update's values are passed on to the effect */
        *effect = dispatch_kind_effect(0, 0, pad.previousHeld, pad.buttonsOrState, entryOverflow);
    }

    if (call_comm_checkCrossNetBattleReady_801E754_sub_8008528() == 0) {
        state->unk_00 = STATE_WORD_NEXT_HANDLER;
    }
    return pad.alliance;
}

Next battle_stepInitAndCheckCrossNet_8008528(void) {
    u32 stateAddress = R5, saved6 = R6;
    KindEffectResult effect;
    u32 alliance = update_joypads_and_check_cross_net(G(Rec_update_joypads_and_check_cross_net_state, R5), &R2, &effect,
                                                      OVERFLOW_FLAG());
    R3 = effect.effect_arg3;
    R5 = stateAddress;
    R6 = saved6;
    R7 = alliance;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchNextPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JoypadResult update_navi_ai_joypad(u32 alliance);
BattleFlagsResult set_battle_flags(u32 flagBits);
ChipUseFrameStep step_chip_use_frame_counter(u32 frame_limit, u32 battle_state_address);
BattleEndingCheck check_battle_ending(u32 carried_value);
BattlePhaseModeInfo get_battle_phase_mode(u32 incoming_side);
FlowAdvanceResult check_flow_advance_flags(u32 closed_gate_value);
u32 play_beast_out_sequence(void);
u32 add_cust_gauge(u32 amount);

void for_each_alive_actor(void);
/* generated wrapper: battle_forEachAliveActor calls its typed function for_each_alive_actor directly (C values, no guest registers) */
static inline void call_battle_forEachAliveActor(void) {
    for_each_alive_actor();
}

void clear_battle_paused(void);
/* generated wrapper: UnpauseBattle calls its typed function clear_battle_paused directly (C values, no guest registers) */
static inline void call_UnpauseBattle_battle_dispatchNextPhase(void) {
    clear_battle_paused();
}

void update_phase_state_battle_updatePhaseState_800AE0C(void);
/* generated wrapper: battle_updatePhaseState_800AE0C calls its typed function update_phase_state_battle_updatePhaseState_800AE0C directly (C values, no guest registers) */
static inline void call_battle_updatePhaseState_800AE0C_battle_dispatchNextPhase(void) {
    update_phase_state_battle_updatePhaseState_800AE0C();
}

void tick_time_limit_countdown(void);
/* generated wrapper: battle_tickTimeLimitCountdown_800AB7C calls its typed function tick_time_limit_countdown directly (C values, no guest registers) */
static inline void call_battle_tickTimeLimitCountdown_800AB7C_battle_dispatchNextPhase(void) {
    tick_time_limit_countdown();
}

PauseBattleResult pause_battle(void);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline u32 call_PauseBattle_battle_dispatchNextPhase(void) {
    return pause_battle().r1;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battle_dispatchNextPhase(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

CustGaugeReport report_cust_gauge(u32 battleStateAddress);
typedef struct {
    u32 isFull;
    u32 gaugeValue;
} call_battle_isCustGaugeFull_800A21C_result_battle_dispatchNextPhase;
/* generated wrapper: battle_isCustGaugeFull_800A21C calls its typed function check_cust_gauge_full directly (C values, no guest registers) */
static inline call_battle_isCustGaugeFull_800A21C_result_battle_dispatchNextPhase
call_battle_isCustGaugeFull_800A21C_battle_dispatchNextPhase(u32 *battle_state_address) {
    CustGaugeReport gauge_report = report_cust_gauge(*battle_state_address);
    *battle_state_address = gauge_report.battleStateAddress;
    cust_gauge_check result = gauge_report.check;
    return (call_battle_isCustGaugeFull_800A21C_result_battle_dispatchNextPhase){result.isFull, result.gaugeValue};
}

/* Values the battle flow handler stores in the first word of its state block. */
enum {
    FLOW_STATE_PHASE_STEP = 0x08,   /* phase mode 1 */
    FLOW_STATE_GAUGE_CHARGE = 0x0C, /* phase mode 2 */
    FLOW_STATE_CUSTOM = 0x14,       /* phase mode 7, or the player opened the full cust gauge */
    FLOW_STATE_FLOW_EVENT = 0x18    /* a flow-advance flag was raised */
};

enum { PHASE_MODE_STEP = 1, PHASE_MODE_GAUGE_CHARGE = 2, PHASE_MODE_CUSTOM = 7 };

enum {
    NO_FLOW_EVENT = 0xFF,
    CUST_GAUGE_PER_TICK = 0x0D,
    CUST_GAUGE_OPEN_CUSTOM = 1 /* full gauge and the custom screen was requested */
};

/* Run one frame of the live battle, then decide which flow state comes next.
 * The latest battle value, battle address and joypad alliance are updated as each step reports them;
 * the Beast Out sequence may change the first two after that. */
void dispatch_next_phase(Rec_dispatch_next_phase_flowState *flowState, u32 *latest_battle_value,
                         u32 *latest_battle_address, u32 *joypad_alliance) {
    call_battle_forEachAliveActor();

    /* advance both sides' virtual joypads */
    JoypadResult joypad = update_navi_ai_joypad(0);
    *latest_battle_value = joypad.previousHeld;
    *latest_battle_address = joypad.buttonsOrState;
    *joypad_alliance = joypad.alliance;
    joypad = update_navi_ai_joypad(1);
    *latest_battle_value = joypad.previousHeld;
    *latest_battle_address = joypad.buttonsOrState;
    *joypad_alliance = joypad.alliance;

    call_UnpauseBattle_battle_dispatchNextPhase();
    *latest_battle_value = set_battle_flags(1).flags;
    call_battle_updatePhaseState_800AE0C_battle_dispatchNextPhase();

    ChipUseFrameStep chipUse = step_chip_use_frame_counter(*latest_battle_value, *latest_battle_address);
    *latest_battle_value = chipUse.advance.frame_limit;
    *latest_battle_address = chipUse.battle_state_address;

    BattleEndingCheck ending = check_battle_ending(*latest_battle_address);
    *latest_battle_address = ending.state_address;
    /* the time limit only counts down while this check is nonzero */
    if (ending.is_ending != 0) {
        call_battle_tickTimeLimitCountdown_800AB7C_battle_dispatchNextPhase();
    }

    BattlePhaseModeInfo phase = get_battle_phase_mode(*latest_battle_value);
    *latest_battle_value = phase.player_side;

    if (phase.mode == PHASE_MODE_STEP) {
        eToolkit.BattleStatePtr->RoundsWon++;
        flowState->unk_00 = FLOW_STATE_PHASE_STEP;
        return;
    }

    if (phase.mode == PHASE_MODE_GAUGE_CHARGE) {
        eToolkit.BattleStatePtr->CustGaugeChargeLevel++;
        flowState->unk_00 = FLOW_STATE_GAUGE_CHARGE;
        return;
    }

    if (phase.mode == PHASE_MODE_CUSTOM) {
        flowState->unk_00 = FLOW_STATE_CUSTOM;
        return;
    }

    FlowAdvanceResult flow = check_flow_advance_flags(*latest_battle_value);
    *latest_battle_value = flow.FlagBit;
    *latest_battle_address = flow.WorkAddr;
    if (flow.Value != NO_FLOW_EVENT) {
        flowState->unk_05 = flow.Value;
        call_PauseBattle_battle_dispatchNextPhase();
        flowState->unk_00 = FLOW_STATE_FLOW_EVENT;
        *latest_battle_address = play_beast_out_sequence();
        return;
    }

    /* the cust gauge fills unless time is stopped */
    if (call_battle_isTimeStop_battle_dispatchNextPhase()) {
        *latest_battle_value = add_cust_gauge(CUST_GAUGE_PER_TICK);
    }

    call_battle_isCustGaugeFull_800A21C_result_battle_dispatchNextPhase gauge =
        call_battle_isCustGaugeFull_800A21C_battle_dispatchNextPhase(latest_battle_address);
    if (gauge.isFull == CUST_GAUGE_OPEN_CUSTOM) {
        call_PauseBattle_battle_dispatchNextPhase();
        flowState->unk_00 = FLOW_STATE_CUSTOM;
    }
}

/* battle_dispatchNextPhase(r5 = battle flow state block) */
Next battle_dispatchNextPhase(void) {
    dispatch_next_phase(G(Rec_dispatch_next_phase_flowState, R5), &R2, &R3, &R7);
    RETURN_TO_CALLER();
}

/* ── battle_forEachAliveActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void sync_field24_to_min_or_reset(BattleObject *first_object, BattleObject *second_object, s32 mode);
/* generated wrapper: object_syncField24ToMinOrReset calls its typed function sync_field24_to_min_or_reset directly (C values, no guest registers) */
static inline void call_object_syncField24ToMinOrReset(u32 first_object, u32 second_object, u32 r2) {
    sync_field24_to_min_or_reset(G(BattleObject, first_object), G(BattleObject, second_object), (s32)r2);
}

/* Sync one side's first two alive actors, passing the side's mode value.
 * The list holds two 32-bit actor pointers in a row. The header declares the
 * list as bytes, so it is viewed as an array of 32-bit words, first actor
 * then second actor. */
static void sync_alive_side(u8 *alive_list, s32 mode) {
    const u32 *actor_words = (const u32 *)alive_list;
    u32 first_actor = actor_words[0];
    u32 second_actor = actor_words[1];
    call_object_syncField24ToMinOrReset(first_actor, second_actor, mode);
}

/* Run object_syncField24ToMinOrReset over both sides' alive actors:
 * first the player's side, passing the current turn index, then the
 * opponent's side, passing the number of opponents still alive. */
void for_each_alive_actor(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;

    sync_alive_side(battle_state->AlivePlayerActors, battle_state->AliveActorTurnIndex);

    sync_alive_side(battle_state->AliveOpponentActors, battle_state->OpponentAliveCount);
}

/* battle_forEachAliveActor(r10 = toolkit) */
Next battle_forEachAliveActor(void) {
    for_each_alive_actor();
    RETURN_TO_CALLER();
}

/* ── object_syncField24ToMinOrReset ── */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_run_update_handlers(u32 handler_bits) {
    run_update_handlers_dispatch_801DACC(handler_bits, false);
}

FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_clear_flag_bits_object_syncField24ToMinOrReset(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

#define SYNC_RESET_FLAGS 0x820080 /* flags handled when the shared value resets */
#define SYNC_PAIRED_MODE 2        /* modes from here on keep a pair in step */

/* Write the shared HP value to whichever of the two objects exist. */
static void store_synced_field(BattleObject *first_object, BattleObject *second_object, u16 value) {
    if (first_object != NULL) {
        first_object->HP = value;
    }
    if (second_object != NULL) {
        second_object->HP = value;
    }
}

/* Bring the shared HP of two linked objects to the lower of the two values.
 * If the pair is incomplete, reset it to 0 instead.
 * Below the paired mode, nothing happens while the first object exists. */
void sync_field24_to_min_or_reset(BattleObject *first_object, BattleObject *second_object, s32 mode) {
    if (mode < SYNC_PAIRED_MODE) {
        if (first_object != NULL) {
            return;
        }
    } else if (first_object != NULL && second_object != NULL) {
        u16 first_hp = first_object->HP;
        u16 second_hp = second_object->HP;
        u16 lowest_hp = first_hp < second_hp ? first_hp : second_hp;

        store_synced_field(first_object, second_object, lowest_hp);
        return;
    }

    call_run_update_handlers(SYNC_RESET_FLAGS);
    call_clear_flag_bits_object_syncField24ToMinOrReset(SYNC_RESET_FLAGS);
    store_synced_field(first_object, second_object, 0);
}

/* object_syncField24ToMinOrReset(r0 = first object, r1 = second object, r2 = mode) */
Next object_syncField24ToMinOrReset(void) {
    u32 first = R0;
    u32 second = R1;
    sync_field24_to_min_or_reset(G(BattleObject, first), G(BattleObject, second), (s32)R2);
    /* The helpers' calls overwrite R0 and R1, and R0 and R1 are preserved.
     * The flags word left by the clear call is not an output of this part, so R0 is not set to it. */
    R0 = first;
    R1 = second;
    RETURN_TO_CALLER();
}

/* ── e_dispatchUpdateByState ── */
u32 winner_announce_state(u32 obj);
TimerStepResult step_timer(Rec_step_timer_obj *obj_addr);
u32 cross_net_intro_wait_tick(CrossNetIntroState *state, u32 r1, u32 r2, u32 r3, u32 r4);
void battle_end_countdown(Rec_battle_end_countdown_obj *obj);

/* Update states, as byte offsets into the handler table at A_off_8008678. */
enum { STATE_WINNER_ANNOUNCE = 0, STATE_TIMED_WAIT = 4, STATE_CROSS_NET_INTRO_WAIT = 8, STATE_BATTLE_END_WAIT = 12 };

/* Run the update routine for the object's current state.
 * The carried values are only handed on to the Cross net intro tick.
 * Returns true when the winner announcement ran (the caller's value must
 * then be kept across it). */
bool dispatch_update_by_state(Rec_dispatch_update_by_state_object *object, CrossNetIntroState *object_address,
                              u32 carried_a, u32 carried_b, u32 carried_c) {
    switch (object->unk_02) {
    case STATE_WINNER_ANNOUNCE:
        winner_announce_state((uintptr_t)object_address);
        return true;
    case STATE_TIMED_WAIT:
        step_timer((Rec_step_timer_obj *)object);
        break;
    case STATE_CROSS_NET_INTRO_WAIT:
        /* the intro tick is also handed its own table entry */
        cross_net_intro_wait_tick(object_address, off_8008678[STATE_CROSS_NET_INTRO_WAIT / sizeof(*off_8008678)],
                                  carried_a, carried_b, carried_c);
        break;
    case STATE_BATTLE_END_WAIT:
        battle_end_countdown((Rec_battle_end_countdown_obj *)object);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
    return false;
}

/* e_dispatchUpdateByState: 08008664-08008688 THUMB, bn6f asm00_1.s:12177
 * inputs:  r5 (object); outputs: unchanged, as the handler leaves them */
Next e_dispatchUpdateByState(void) {
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    bool winner_ran =
        dispatch_update_by_state(G(Rec_dispatch_update_by_state_object, R5), G(CrossNetIntroState, R5), R2, R3, R4);
    R4 ^= (R4 ^ entry_r4) & -(u32)winner_ran;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battle_winnerAnnounceState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_getPhase_impl(void);
/* generated wrapper: battle_getPhase calls its typed function battle_getPhase_impl directly (C values, no guest registers) */
static inline u32 call_battle_getPhase_battle_winnerAnnounceState(void) {
    return battle_getPhase_impl();
}

typedef struct {
    u32 r3, r4;
    Rec_winner_countdown_obj *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_dispatch_801DACC_result_battle_winnerAnnounceState;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_winnerAnnounceState call_dispatch_801DACC_battle_winnerAnnounceState(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_winnerAnnounceState){
        R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2;
} call_flags_clearBits_eStruct2035280_801BED6_result_battle_winnerAnnounceState;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_winnerAnnounceState
call_flags_clearBits_eStruct2035280_801BED6_battle_winnerAnnounceState(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_winnerAnnounceState){R2};
}

u32 battle_player_side(void);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_battle_winnerAnnounceState(void) {
    return battle_player_side();
}

typedef struct {
    u32 r3;
    Rec_winner_countdown_obj *r5;
    u32 r6, r7, r10;
} call_battle_playerHPRegenTick_8014040_result_battle_winnerAnnounceState;
/* register form: generated wrapper: battle_playerHPRegenTick_8014040 has no typed C interface yet */
static inline call_battle_playerHPRegenTick_8014040_result_battle_winnerAnnounceState
call_battle_playerHPRegenTick_8014040_battle_winnerAnnounceState(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_playerHPRegenTick_8014040);
    return (call_battle_playerHPRegenTick_8014040_result_battle_winnerAnnounceState){
        R3, G(Rec_winner_countdown_obj, R5), R6, R7, R10};
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_winnerAnnounceState(void) {
    return get_battle_effects_GetBattleEffects();
}

typedef struct {
    u32 r1, r2, r3, r4;
    Rec_winner_countdown_obj *r5;
    u32 r6, r7, r10;
    bool v;
} call_PlayMusic_result_battle_winnerAnnounceState;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_winnerAnnounceState call_PlayMusic_battle_winnerAnnounceState(u32 r0,
                                                                                                         u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_winnerAnnounceState){
        R1, R2, R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R10, OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2, r3, r4;
    Rec_winner_countdown_obj *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
} call_battle_dispatchKindEffect_801E792_result_battle_winnerAnnounceState;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_winnerAnnounceState
call_battle_dispatchKindEffect_801E792_battle_winnerAnnounceState(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                  Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_winnerAnnounceState){
        R1, R2, R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12};
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_winnerAnnounceState(void) {
    return check_cross_net_battle_ready(false).status;
}

/* battle_winnerAnnounceState: 08008688-080086F8 THUMB, bn6f asm00_1.s:12200
 * Winner announcement: on the first frame (phase byte +3 == 0) it fixes the loser,
 * starts the victory song, and sets the countdown. Every frame it counts the timer
 * (+8) down and leaves the state (+2 = 0xC) once the countdown runs out. */

#define WINNER_ANNOUNCE_FLAGS 0x824C43

/* Count the countdown timer down, wait for the cross-net check, and end the announcement once the
 * timer has run out. */
static u32 winner_countdown(Rec_winner_countdown_obj *obj) {
    obj->unk_08 = (u16)((u32)obj->unk_08 - 1);

    u32 crossNetStatus = call_comm_checkCrossNetBattleReady_801E754_battle_winnerAnnounceState();
    if (crossNetStatus != 0) {
        return crossNetStatus;
    }

    s32 timer = (s16)obj->unk_08;
    if (timer > 0) {
        return (u32)timer;
    }

    obj->unk_02 = 0xC; /* move the battle state on */
    return 0xC;
}

/* obj is the battle object (r5). */
u32 winner_announce_state(u32 obj) {
    if (LD8(obj + 3) != 0) { /* already announcing: just count down */
        return winner_countdown(G(Rec_winner_countdown_obj, obj));
    }

    u32 phase = call_battle_getPhase_battle_winnerAnnounceState(); /* 1 = special win, plays the ACDC Town theme */

    call_dispatch_801DACC_battle_winnerAnnounceState(WINNER_ANNOUNCE_FLAGS);
    call_flags_clearBits_eStruct2035280_801BED6_battle_winnerAnnounceState(WINNER_ANNOUNCE_FLAGS);

    u32 stateByte = call_battle_getStateByte0d_800A7E2_battle_winnerAnnounceState();
    call_battle_playerHPRegenTick_8014040_battle_winnerAnnounceState(stateByte);

    /* The loser is the side that did not win. */
    BattleState *battleState = eToolkit.BattleStatePtr;
    battleState->LoserSide = battleState->PlayerSide;

    ST8(obj + 3, 4); /* announcement started */

    /* Song and countdown length. Bit 1 of the battle effects picks the default track. */
    u32 effects = call_GetBattleEffects_battle_winnerAnnounceState();
    u32 song = 0x19;
    u32 timer = 0x41;
    if ((effects & 2) == 0) {
        song = SONG_WINNER_1;
        timer = 0x66;
    }
    if (phase == 1) {
        song = SONG_ACDC_TOWN;
    }

    call_PlayMusic_result_battle_winnerAnnounceState music = call_PlayMusic_battle_winnerAnnounceState(song, song);
    ST16(obj + 8, timer);

    call_battle_dispatchKindEffect_801E792_battle_winnerAnnounceState(
        0x14, music.r1, music.r2, music.r3, timer, G(Rec_winner_countdown_obj, obj), phase, music.r7);

    return winner_countdown(G(Rec_winner_countdown_obj, obj));
}

Next battle_winnerAnnounceState(void) {
    /* The original pushes and pops r4 and r6, so its exit values are its entry values.
     * The callees above may leave them changed, so restore them here. */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 result = winner_announce_state(R5);
    R4 = savedR4;
    R6 = savedR6;
    /* Every path ends with C=1 and V=0 from the cmp in winner_countdown. */
    RETURN_TO_CALLER();
}

/* ── e_count30CallsThenWrite8At2_80086F8 ── */
enum {
    TIMER_CYCLE_FRAMES = 30,            /* calls in one countdown cycle */
    PHASE_IDLE = 0,                     /* no cycle running: the next step starts one */
    PHASE_COUNTING_sub_80086F8 = 4,     /* a countdown cycle is running */
    TIMER_EXPIRED_STATE_sub_80086F8 = 8 /* halfword written over the state and phase bytes on expiry */
};

/* Advance the object's countdown by one call, starting a new cycle if none is running. */
TimerStepResult step_timer(Rec_step_timer_obj *obj_addr) {
    u32 timer;
    u32 remaining;

    if (obj_addr->unk_03 == PHASE_IDLE) {
        obj_addr->unk_08 = TIMER_CYCLE_FRAMES;
        obj_addr->unk_03 = PHASE_COUNTING_sub_80086F8;
    }

    timer = obj_addr->unk_08;
    remaining = timer - 1;
    obj_addr->unk_08 = remaining;

    if ((s32)remaining > 0) {
        /* Still running: the flags are those of timer - 1. */
        return (TimerStepResult){remaining, timer, 1};
    }

    /* Expired. The halfword store also covers the phase byte, leaving it idle. */
    obj_addr->unk_02 = TIMER_EXPIRED_STATE_sub_80086F8;

    if (timer == 0) {
        return (TimerStepResult){TIMER_EXPIRED_STATE_sub_80086F8, 0, -TIMER_EXPIRED_STATE_sub_80086F8};
    }
    return (TimerStepResult){TIMER_EXPIRED_STATE_sub_80086F8, TIMER_EXPIRED_STATE_sub_80086F8, 0};
}

Next e_count30CallsThenWrite8At2_80086F8(void) {
    TimerStepResult res = step_timer(G(Rec_step_timer_obj, R5));
    RETURN_TO_CALLER();
}

/* ── e_crossNetIntroWaitTick_8008716 ── */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_e_crossNetIntroWaitTick_8008716(void) {
    return check_cross_net_battle_ready(false).status;
}

KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

enum {
    INTRO_PHASE_BYTE = 1,      /* the phase is the high byte of the screen state halfword */
    INTRO_PHASE_START = 0,     /* first tick: the intro effect has not been started */
    INTRO_PHASE_WAIT_LINK = 4, /* effect started, waiting on the CrossNet link */
    INTRO_EFFECT_KIND_e_crossNetIntroWaitTick_8008716 = 0x58, /* effect kind played when the intro starts */
    STATE_AFTER_INTRO = 0xC /* screen state entered once the link check returns zero */
};

typedef struct {
    u32 status;              /* link check result, or the next state when that was zero */
    KindEffectResult effect; /* what the effect dispatch leaves behind, else the third effect argument */
} CrossNetIntroResult;

/* Intro-wait tick for the CrossNet battle link. */
static CrossNetIntroResult tick_cross_net_intro(CrossNetIntroState *intro, u32 effectArg1, u32 effectArg2,
                                                u32 effectArg3) {
    CrossNetIntroResult result = {0, {0, effectArg3}};

    if (intro->ScreenStateBytes[INTRO_PHASE_BYTE] == INTRO_PHASE_START) {
        /* First tick: play the intro effect, reset the timer, start waiting. */
        result.effect = dispatch_kind_effect(INTRO_EFFECT_KIND_e_crossNetIntroWaitTick_8008716, effectArg1, effectArg2,
                                             effectArg3, false);
        intro->Timer = 0;
        intro->ScreenStateBytes[INTRO_PHASE_BYTE] = INTRO_PHASE_WAIT_LINK;
    }

    /* Keep reporting the link status while it is nonzero; otherwise move on to the next state. */
    result.status = call_comm_checkCrossNetBattleReady_801E754_e_crossNetIntroWaitTick_8008716();
    if (result.status == 0) {
        intro->ScreenState = STATE_AFTER_INTRO;
        result.status = STATE_AFTER_INTRO;
    }
    return result;
}

/* Entry used by other C code: returns only the tick's status. */
u32 cross_net_intro_wait_tick(CrossNetIntroState *state, u32 effectArg1, u32 effectArg2, u32 effectArg3, u32 carried) {

    return tick_cross_net_intro(state, effectArg1, effectArg2, effectArg3).status;
}

/* Thin adapter: r5 = intro state, r0 = result. */
Next e_crossNetIntroWaitTick_8008716(void) {
    u32 saved5 = R5, saved6 = R6, saved7 = R7;
    CrossNetIntroResult result = tick_cross_net_intro(G(CrossNetIntroState, R5), R1, R2, R3);
    R0 = result.status;
    R3 = result.effect.effect_arg3;
    R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── e_battleEndWaitCountdown ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_setUnk02_e_battleEndWaitCountdown(u32 value) {
    return store_ow_player_object_end_unk02((u8)value);
}

/* e_battleEndWaitCountdown: battle-end countdown. On its first tick the countdown is armed (30 frames,
 * phase 4). Each call decrements it. When it reaches zero, the battle-end sub-state becomes 1 and
 * setUnk02 is called with 0. */
#define BATTLE_END_COUNTDOWN_FRAMES                       0x1E
#define BATTLE_END_ARMED_PHASE                            4
#define BATTLE_END_SUBSTATE_DONE_e_battleEndWaitCountdown 1

void battle_end_countdown(Rec_battle_end_countdown_obj *obj) {
    u32 before;
    u32 ticks;

    /* Arm the countdown on its first tick. */
    if (obj->unk_03 == 0) {
        obj->unk_08 = BATTLE_END_COUNTDOWN_FRAMES;
        obj->unk_03 = BATTLE_END_ARMED_PHASE;
    }

    /* Tick down. The halfword store keeps only the low 16 bits. */
    before = obj->unk_08;
    ticks = before - 1;
    obj->unk_08 = ticks;

    if ((s32)ticks > 0) {
        return;
    }

    /* Countdown finished: enter the done sub-state and notify the battle-end handler. */
    obj->unk_04 = 1;
    eToolkit.GameStatePtr->BattleEndSubState = BATTLE_END_SUBSTATE_DONE_e_battleEndWaitCountdown;

    call_eStruct200A008_setUnk02_e_battleEndWaitCountdown(0);
}

/* e_battleEndWaitCountdown(r5 = battle object, r1 = input, r10 = toolkit) */
Next e_battleEndWaitCountdown(void) {
    battle_end_countdown(G(Rec_battle_end_countdown_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_endSequenceLoserStep_8008764 ── */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_8008764(void) {
    return get_battle_effects_GetBattleEffects();
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_sub_8008764(void) {
    return check_cross_net_battle_ready(false).status;
}

u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk02_sub_8008764(u32 value) {
    store_ow_player_object_end_unk02((u8)value);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

enum {
    BATTLE_END_FLAGS = 0x824C43,  /* flag set passed to the two HUD routines */
    OPPOSITE_SIDE_MASK = 1,       /* flips the player's side to get the other one */
    EFFECT_LOSER_MUSIC = 0x8,     /* battle effect bit: play the losing song */
    EFFECT_SHORT_COUNTDOWN = 0x2, /* battle effect bit: use the shorter wait */
    SHORT_COUNTDOWN_FRAMES = 0x41,
    LONG_COUNTDOWN_FRAMES = 0x66,
    LOSER_EFFECT_KIND = 0x18, /* battle sub-effect started for the loser */
    LOSER_EFFECT_PARAM = 2,
    LOSER_EFFECT_SETTING = 1, /* second value handed to the loser effect */
    SEQUENCE_INITIALISED = 4,
    NEXT_END_STATE = 2
};

/* Losing-side step of the end-of-battle sequence. seq: sequence state (+3 = initialised, +4 = state,
 * +8 = s16 countdown). effect_data is handed to the loser effect on the first frame and replaced by what
 * the effect leaves; it is returned unchanged once the step is initialised. */
u32 battle_end_loser_step(Rec_battle_end_loser_step_seq *seq, u32 effect_data, u32 *effect_setting) {
    if (seq->unk_03 == 0) {
        /* First frame: set up the HUD and record which side lost */
        run_update_handlers_dispatch_801DACC(BATTLE_END_FLAGS, false);
        flags_clear_bits_eStruct2035280(BATTLE_END_FLAGS);

        BattleState *battle = eToolkit.BattleStatePtr;
        battle->LoserSide = battle->PlayerSide ^ OPPOSITE_SIDE_MASK;

        if (call_GetBattleEffects_sub_8008764() & EFFECT_LOSER_MUSIC) {
            play_music_PlayMusic(SONG_LOSER, LOSER_EFFECT_SETTING, EFFECT_LOSER_MUSIC, LOSER_EFFECT_SETTING,
                                 effect_data);
        }

        u32 duration = (call_GetBattleEffects_sub_8008764() & EFFECT_SHORT_COUNTDOWN) ? SHORT_COUNTDOWN_FRAMES
                                                                                      : LONG_COUNTDOWN_FRAMES;
        seq->unk_08 = duration;
        KindEffectResult effect =
            dispatch_kind_effect(LOSER_EFFECT_KIND, LOSER_EFFECT_PARAM, LOSER_EFFECT_SETTING, effect_data, false);
        effect_data = effect.effect_arg3;
        *effect_setting = effect.effect_arg2;
        seq->unk_03 = SEQUENCE_INITIALISED;
    }

    seq->unk_08--;

    /* Wait for the cross-network side to be ready */
    u32 waiting = call_comm_checkCrossNetBattleReady_801E754_sub_8008764();
    if (waiting != 0) {
        return effect_data;
    }

    /* Wait for the countdown to finish */
    s32 timer = (s16)seq->unk_08;
    if (timer > 0) {
        return effect_data;
    }

    /* Advance to the next end-of-battle state */
    seq->unk_04 = NEXT_END_STATE;
    eToolkit.GameStatePtr->BattleEndSubState = NEXT_END_STATE;
    call_eStruct200A008_setUnk02_sub_8008764(1);
    return effect_data;
}

Next battle_endSequenceLoserStep_8008764(void) {
    /* callees overwrite these; the original keeps them */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R3 = battle_end_loser_step(G(Rec_battle_end_loser_step_seq, R5), R3, &R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_effectWaitDispatch ── */
/* battle_effectWaitDispatch: 080087D8-08008840 THUMB, bn6f asm00_1.s:12397 */

u32 get_battle_effects_GetBattleEffects(void);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
CustChargeCompare compare_phase_to_cust_charge(void);

enum {
    EFFECT_WAIT_UPDATE_FLAGS = 0x824C43, /* screen updates to run, then clear */
    EFFECT_WAIT_EFFECT_KIND = 0x1C,      /* battle sub-effect started on entry */
    EFFECT_WAIT_FRAMES = 0x66,
    EFFECT_WAIT_STEP_ARMED = 4,
    EFFECT_WAIT_BATTLE_EFFECT = 0x400, /* battle-effects bit that picks a next state */
    CUST_COMPARE_EQUAL = 0,
    CUST_COMPARE_GREATER = 1,
    CUST_COMPARE_SPECIAL = 2,
    NEXT_STATE_CUST_GREATER = 8,
    NEXT_STATE_CUST_OTHER = 0xC,
    PHASE_BATTLE_END = 3,
    BATTLE_END_SUBSTATE_EFFECT_WAIT = 3
};

/* First-time setup: run the screen updates, arm the countdown and start the effect. */
static EffectWaitArgs battle_effectWait_begin(EffectWaitRecord *wait, u32 effect_arg3, bool overflow) {
    run_update_handlers_dispatch_801DACC(EFFECT_WAIT_UPDATE_FLAGS, overflow);
    FlagsClearResult flags = flags_clear_bits_eStruct2035280(EFFECT_WAIT_UPDATE_FLAGS);
    wait->Timer = EFFECT_WAIT_FRAMES;
    wait->Step = EFFECT_WAIT_STEP_ARMED;
    KindEffectResult effect =
        dispatch_kind_effect(EFFECT_WAIT_EFFECT_KIND, flags.struct_addr, flags.new_flags, effect_arg3, overflow);
    return (EffectWaitArgs){effect.effect_arg2, effect.effect_arg3};
}

/* Battle-end hand-off: mark the battle object and the game state as ending. */
static void battle_effectWait_finish(EffectWaitRecord *wait) {
    wait->Phase = PHASE_BATTLE_END;
    eToolkit.GameStatePtr->BattleEndSubState = BATTLE_END_SUBSTATE_EFFECT_WAIT;
}

EffectWaitArgs battle_effectWait_tick(EffectWaitRecord *wait, EffectWaitArgs args, bool overflow) {
    if (wait->Step == 0) {
        args = battle_effectWait_begin(wait, args.effect_arg3, overflow);
    }

    /* Count down. The original then tests the sign bit of the zero-extended
     * halfword, which is never set, so that branch is omitted. */
    wait->Timer--;

    /* Wait while the cross-network battle is not ready. */
    CrossNetCheck link = check_cross_net_battle_ready(overflow);
    if (link.status != 0) {
        return args;
    }

    /* Only compare against the custom gauge when the effect flag is set. */
    if ((get_battle_effects_GetBattleEffects() & EFFECT_WAIT_BATTLE_EFFECT) == 0) {
        battle_effectWait_finish(wait);
        return args;
    }

    CustChargeCompare compare = compare_phase_to_cust_charge();
    args.effect_arg2 = compare.event_count;
    if (compare.result == CUST_COMPARE_EQUAL || compare.result == CUST_COMPARE_SPECIAL) {
        battle_effectWait_finish(wait);
    } else if (compare.result == CUST_COMPARE_GREATER) {
        wait->NextState = NEXT_STATE_CUST_GREATER;
    } else {
        wait->NextState = NEXT_STATE_CUST_OTHER;
    }
    return args;
}

Next battle_effectWaitDispatch(void) {
    u32 object = R5, saved6 = R6, saved7 = R7;
    EffectWaitArgs args =
        battle_effectWait_tick(G(EffectWaitRecord, object), (EffectWaitArgs){R2, R3}, OVERFLOW_FLAG());
    R2 = args.effect_arg2;
    R3 = args.effect_arg3;
    R5 = object;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_introStepDispatch ── */
/* battle_introStepDispatch: 08008840-08008864 THUMB, bn6f asm00_1.s:12455
 * Runs the current step of the battle intro/end sequence. The byte at offset 2
 * of the step state is the handler's byte offset into the step table. */

void cross_net_intro_step(Rec_cross_net_intro_step_state *state);
void countdown_state(Rec_countdown_state_obj *obj);
void intro_wait_cross_net_ready(u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *battle, u32 r6, u32 r7);
void battle_end_countdown_tick(Rec_battle_end_countdown_tick_state *state);

/* Byte offsets of the handlers in the step table. */
enum {
    STEP_CROSS_NET_INTRO = 0,
    STEP_WAIT_THEN_ADVANCE = 4,
    STEP_WAIT_CROSS_NET_READY_battle_introStepDispatch = 8,
    STEP_BATTLE_END_COUNTDOWN = 0xC
};

/* Run the handler for the current step. The values besides the step state and its
 * address are only handed on to the cross-net ready wait. */
void battle_introStepDispatch_typed(Rec_battle_introStepDispatch_typed_stepState *stepState,
                                    Rec_winner_countdown_obj *battle, u32 effectY, u32 effectZ, u32 effectParam,
                                    u32 effectExtraA, u32 effectExtraB) {
    u32 stepOffset = stepState->unk_02;

    switch (stepOffset) {
    case STEP_CROSS_NET_INTRO:
        cross_net_intro_step((Rec_cross_net_intro_step_state *)stepState);
        break;
    case STEP_WAIT_THEN_ADVANCE:
        countdown_state((Rec_countdown_state_obj *)stepState);
        break;
    case STEP_WAIT_CROSS_NET_READY_battle_introStepDispatch:
        /* the first value is the handler's own address, as the step table holds it */
        intro_wait_cross_net_ready(off_8008854[stepOffset / sizeof(*off_8008854)], effectY, effectZ, effectParam,
                                   battle, effectExtraA, effectExtraB);
        break;
    case STEP_BATTLE_END_COUNTDOWN:
        battle_end_countdown_tick((Rec_battle_end_countdown_tick_state *)stepState);
        break;
    default:
        break; /* past the step table: never selected by the game */
    }
}

Next battle_introStepDispatch(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_introStepDispatch_typed(G(Rec_battle_introStepDispatch_typed_stepState, R5), G(Rec_winner_countdown_obj, R5),
                                   R2, R3, R4, R6, R7);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_crossNetIntroStep ── */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_crossNetIntroStep(void) {
    return check_cross_net_battle_ready(false).status;
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

enum {
    CROSS_NET_INTRO_FLAGS = 0x824C43, /* screen update handlers run, then cleared, by the intro */
    CROSS_NET_INTRO_EFFECT = 0x54,    /* battle sub-effect kind of the cross-net intro */
    CROSS_NET_INTRO_STARTED = 4,      /* started byte: the intro effect has been fired */
    CROSS_NET_NEXT_STEP = 4           /* step halfword once the link is ready */
};

/* Cross-network battle intro step. On the first pass, dispatch the intro effect and clear its flags.
 * Then wait for the cross-network battle link to be ready, and once it is, move the intro on to the
 * next step. Returns the value handed back by the effect dispatch, or effectValue unchanged on passes
 * that do not fire the effect. */
static u32 run_cross_net_intro_step(Rec_cross_net_intro_step_state *state, u32 effectValue, u32 *effectFlags) {
    if (state->unk_03 == 0) {
        /* First pass: start the intro effect. */
        run_update_handlers_dispatch_801DACC(CROSS_NET_INTRO_FLAGS, false);
        FlagsClearResult cleared = flags_clear_bits_eStruct2035280(CROSS_NET_INTRO_FLAGS);
        KindEffectResult effect =
            dispatch_kind_effect(CROSS_NET_INTRO_EFFECT, cleared.struct_addr, cleared.new_flags, effectValue, false);

        effectValue = effect.effect_arg3;
        *effectFlags = effect.effect_arg2;

        state->unk_08 = 0;
        state->unk_03 = CROSS_NET_INTRO_STARTED;
    }

    /* Every pass: check whether the cross-network link is ready. */
    if (call_comm_checkCrossNetBattleReady_801E754_battle_crossNetIntroStep() == 0) {
        state->unk_02 = CROSS_NET_NEXT_STEP; /* halfword write: also resets the started byte */
    }

    return effectValue;
}

void cross_net_intro_step(Rec_cross_net_intro_step_state *state) {
    u32 effectFlags = 0;
    run_cross_net_intro_step(state, 0, &effectFlags);
}

/* battle_crossNetIntroStep: r5 = state. */
Next battle_crossNetIntroStep(void) {
    u32 saved5 = R5, saved6 = R6, saved7 = R7;
    u32 effectValue = run_cross_net_intro_step(G(Rec_cross_net_intro_step_state, R5), R3, &R2);
    R3 = effectValue;
    R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_introWait30CallsThenSetStep8_8008894 ── */

enum {
    PHASE_START = 0,     /* countdown not started yet */
    PHASE_COUNTING = 4,  /* countdown running */
    WAIT_CALLS = 30,     /* length of the wait, in calls */
    STATE_AFTER_WAIT = 8 /* state halfword once the wait is over; also resets the phase */
};

/* Step handler that waits WAIT_CALLS calls. The first call starts the countdown
 * and also ticks it. Once the countdown is 0 or less, the object moves on to
 * the next state. */
void countdown_state(Rec_countdown_state_obj *obj) {
    s32 timer;

    if (obj->unk_03 == PHASE_START) {
        obj->unk_08 = WAIT_CALLS;
        obj->unk_03 = PHASE_COUNTING;
    }

    timer = obj->unk_08 - 1;
    obj->unk_08 = timer;

    if (timer <= 0) {
        obj->unk_02 = STATE_AFTER_WAIT;
    }
}

Next battle_introWait30CallsThenSetStep8_8008894(void) {
    countdown_state(G(Rec_countdown_state_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_introWaitCrossNetReady ── */
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_introWaitCrossNetReady(void) {
    return check_cross_net_battle_ready(false).status;
}

enum {
    INTRO_STEP_NOT_STARTED = 0,
    INTRO_STEP_WAITING = 4,
    INTRO_EFFECT_KIND = 0x1C,       /* effect started when the intro wait begins */
    NEXT_STATE_ON_CHECK_CLEAR = 0xC /* battle state queued when the cross-net check returns 0 */
};

/* values the intro wait leaves behind for its caller */

/* Wait for the cross-network peer during battle intro. On the first call the intro effect is
 * dispatched and the step advances. */
static KindEffectResult run_intro_wait(u32 effectArg1, u32 effectArg2, u32 effectArg3,
                                       Rec_winner_countdown_obj *battle) {
    KindEffectResult result = {0, effectArg3};
    /* the intro step is the high byte of the next-state halfword */
    u8 *step = &((u8 *)&battle->unk_02)[1];

    if (*step == INTRO_STEP_NOT_STARTED) {
        result = dispatch_kind_effect(INTRO_EFFECT_KIND, effectArg1, effectArg2, effectArg3, false);
        battle->unk_08 = 0;
        *step = INTRO_STEP_WAITING;
    }

    if (call_comm_checkCrossNetBattleReady_801E754_battle_introWaitCrossNetReady() == 0) {
        battle->unk_02 = NEXT_STATE_ON_CHECK_CLEAR;
    }

    return result;
}

void intro_wait_cross_net_ready(u32 effectArg1, u32 effectArg2, u32 effectArg3, u32 entryHeld,
                                Rec_winner_countdown_obj *battle, u32 unused_a, u32 unused_b) {
    run_intro_wait(effectArg1, effectArg2, effectArg3, battle);
}

Next battle_introWaitCrossNetReady(void) {
    u32 saved5 = R5, saved6 = R6, saved7 = R7;
    KindEffectResult result = run_intro_wait(R1, R2, R3, G(Rec_winner_countdown_obj, R5));
    R3 = result.effect_arg3;
    R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_battleEndCountdownTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_setUnk02_battle_battleEndCountdownTick(u32 value) {
    return store_ow_player_object_end_unk02((u8)value);
}

enum {
    BATTLE_END_COUNTDOWN_FRAMES_battle_battleEndCountdownTick = 30,
    COUNTDOWN_ARMED = 4,          /* non-zero marker: the countdown has been started */
    BATTLE_END_STATE_EXPIRED = 7, /* battle-end sequence step taken when the countdown runs out */
};

/* battle_battleEndCountdownTick: 080088D6-08008900 THUMB, bn6f asm00_1.s:12557
 *
 * Ticks the battle-end countdown kept in the battle-end state struct. The first
 * tick arms it for 30 frames, and each tick counts one frame down. When it runs
 * out, the local sub-state and the game state's BattleEndSubState both advance,
 * and the overworld player struct is flagged.
 */
void battle_end_countdown_tick(Rec_battle_end_countdown_tick_state *state) {
    s32 remaining;

    /* First tick: arm the countdown. */
    if (state->unk_03 == 0) {
        state->unk_08 = BATTLE_END_COUNTDOWN_FRAMES_battle_battleEndCountdownTick;
        state->unk_03 = COUNTDOWN_ARMED;
    }

    remaining = state->unk_08 - 1;
    state->unk_08 = remaining;

    /* Still counting down. */
    if (remaining > 0) {
        return;
    }

    /* Countdown finished: advance the battle-end sequence and flag the overworld player. */
    state->unk_04 = BATTLE_END_STATE_EXPIRED;
    eToolkit.GameStatePtr->BattleEndSubState = BATTLE_END_STATE_EXPIRED;

    call_eStruct200A008_setUnk02_battle_battleEndCountdownTick(1);
}

Next battle_battleEndCountdownTick(void) {
    battle_end_countdown_tick(G(Rec_battle_end_countdown_tick_state, R5));
    RETURN_TO_CALLER();
}

/* ── npc_checkRecordFlagFinish ── */
RecordFlagRead read_record_flag(u32 index);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_npc_checkRecordFlagFinish(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

enum {
    NPC_STATE_FINISHED = 4,
    SOUND_RECORD_FINISH = 0x9F,
    /* the flag bit mask of the record read, also the second argument of the sound call */
    RECORD_FINISH_FLAG_MASK = 8,
    UPDATE_REQUEST_RECORD_FINISH = 0x200
};

/* If the NPC's record flag is set: play the sound, mark the NPC as finished
 * and run the requested update handlers. Otherwise do nothing more.
 * The flag mask and the record entry's address are handed out right after the
 * read, so that the update handlers run after them and may replace them. */
void check_record_flag_finish(Rec_check_record_flag_finish_npc *npc, u32 *flag_mask_out, u32 *entry_address_out) {
    RecordFlagRead record = read_record_flag(npc->unk_05);

    *flag_mask_out = RECORD_FINISH_FLAG_MASK;
    *entry_address_out = (uintptr_t)record.entry;

    if (record.bit3_set == 0) {
        return;
    }

    play_sound_effect(SOUND_RECORD_FINISH, RECORD_FINISH_FLAG_MASK);
    npc->unk_00 = NPC_STATE_FINISHED;

    call_dispatch_801DACC_npc_checkRecordFlagFinish(UPDATE_REQUEST_RECORD_FINISH);
}

/* npc_checkRecordFlagFinish(r5 = NPC object) */
Next npc_checkRecordFlagFinish(void) {
    check_record_flag_finish(G(Rec_check_record_flag_finish_npc, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_clearResultStateBlock_8008928 ── */
void zero_fill_by_word(u32 dest, u32 size);

enum { RESULT_STATE_BLOCK_SIZE = 0xC };

/* Zero the 12-byte battle result state block. */
void clear_block_203CA70(void) {
    zero_fill_by_word(A_dword_203CA70, RESULT_STATE_BLOCK_SIZE);
}

/* battle_clearResultStateBlock_8008928() -> C and V as ZeroFillByWord leaves them; r2, r3 unchanged */
Next battle_clearResultStateBlock_8008928(void) {
    clear_block_203CA70();
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchPostMoveSubstate_8008950 ── */
CrossNetStartResult start_crossnet_battle(CrossNetBattleControl *battle);
u32 advance_post_move_phase(Rec_advance_post_move_phase_phaseState *phaseState, u32 *check_detail, u32 *battle_address);
void battle_state_dispatch_battle_dispatchStateStep_8008A7C(Rec_battle_state_dispatch_state_ptr *state, u32 effectArg2,
                                                            u32 effectArg3);
u32 battle_runLoseSequence(LoseSequenceState *seq, u32 effectValue, u32 *effectOption);
void battle_end_tick(Rec_battle_end_tick_obj *obj, bool entry_overflow, u32 *carried_value, const u32 *handler_value,
                     KindEffectResult *effect);
void step_battle_effect(Rec_step_battle_effect_effect *effect, CrossNetWaitRecord *effect_addr, u32 wait_arg2,
                        u32 *wait_arg3, u32 wait_arg4);
void play_record_flag_sound(Rec_play_record_flag_sound_record *record, u32 *flag_mask_out, u32 *entry_out);
void run_ai_script_if_flagged_with_shuffle_value(u32 *shuffle_value, u32 *unmet_cost);

/* Selectors of off_800896C (a byte offset; the ROM words, in order: 0x0800898d, 0x080089cd, 0x08008a7d, 0x08008b7d, 0x08008bf1, 0x08008c59, 0x08008d19). */
enum {
    RUN_BATTLE_START_CROSS_NET = 0,
    RUN_BATTLE_ADVANCE_POST_MOVE_PHASE = 4,
    RUN_BATTLE_DISPATCH_STATE_STEP = 8,
    RUN_BATTLE_UPDATE_LOSE_SEQUENCE = 12,
    RUN_BATTLE_POST_MOVE_START_EFFECT_AND_ROUTE = 16,
    RUN_BATTLE_EFFECT_STEP_BY_TYPE = 20,
    RUN_BATTLE_SET_STATE_WORD4_ON_RECORD_FLAG_BIT3 = 24,
};

/* Run the current step after a move of the cross-net battle, then the AI script. Returns the outcome. */
u32 dispatch_post_move_substate(u32 effectArg2, u32 effectArg3, u32 wait_arg4) {
    /* what the handlers leave in these is not read after the call */
    u32 check_detail = effectArg2;
    u32 battle_address = effectArg3;
    KindEffectResult effect = {0};
    u32 shuffleValue = 0; /* what the AI script leaves in these is not read after the call */
    u32 unmetCost = 0;
    switch (dword_203CA70[0]) {
    case RUN_BATTLE_START_CROSS_NET:
        start_crossnet_battle((CrossNetBattleControl *)dword_203CA70);
        break;
    case RUN_BATTLE_ADVANCE_POST_MOVE_PHASE:
        advance_post_move_phase((Rec_advance_post_move_phase_phaseState *)dword_203CA70, &check_detail,
                                &battle_address);
        break;
    case RUN_BATTLE_DISPATCH_STATE_STEP:
        battle_state_dispatch_battle_dispatchStateStep_8008A7C((Rec_battle_state_dispatch_state_ptr *)dword_203CA70,
                                                               effectArg2, effectArg3);
        break;
    case RUN_BATTLE_UPDATE_LOSE_SEQUENCE:
        battle_runLoseSequence((LoseSequenceState *)dword_203CA70, effectArg3, &check_detail);
        break;
    case RUN_BATTLE_POST_MOVE_START_EFFECT_AND_ROUTE:
        battle_end_tick((Rec_battle_end_tick_obj *)dword_203CA70, false, &check_detail, &battle_address, &effect);
        break;
    case RUN_BATTLE_EFFECT_STEP_BY_TYPE:
        step_battle_effect((Rec_step_battle_effect_effect *)dword_203CA70, (CrossNetWaitRecord *)dword_203CA70,
                           effectArg2, &battle_address, wait_arg4);
        break;
    case RUN_BATTLE_SET_STATE_WORD4_ON_RECORD_FLAG_BIT3:
        play_record_flag_sound((Rec_play_record_flag_sound_record *)dword_203CA70, &check_detail, &battle_address);
        break;
    default: /* past the handler table */
        break;
    }
    run_ai_script_if_flagged_with_shuffle_value(&shuffleValue, &unmetCost);
    return byte_203CA74;
}

/* battle_dispatchPostMoveSubstate_8008950(no arguments) */
Next battle_dispatchPostMoveSubstate_8008950(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = dispatch_post_move_substate(R2, R3, R4);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_startCrossNet_800898C ── */
SetCustGaugeResult set_cust_gauge(u32 requested);
/* generated wrapper: SetCustGauge calls its typed function set_cust_gauge directly (C values, no guest registers) */
static inline void call_SetCustGauge_battle_startCrossNet_800898C(u32 requested) {
    set_cust_gauge(requested);
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_startCrossNet_800898C(void) {
    return check_cross_net_battle_ready(false).status;
}

JoypadResult update_navi_ai_joypad(u32 alliance);
void reset_custom_gauge_for_new_turn(void);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

enum { CROSSNET_SETUP_DONE = 4, CROSSNET_START_TIMER = 30, CROSSNET_NEXT_STATE = 4 };

/* Start a CrossNet battle: update both navis' AI joypads, do the one-time
 * turn setup, and move to the next state once the link check returns 0. */
CrossNetStartResult start_crossnet_battle(CrossNetBattleControl *battle) {
    CrossNetStartResult start;
    JoypadResult joypad;

    update_navi_ai_joypad(0);
    joypad = update_navi_ai_joypad(1);

    start.previousHeld = joypad.previousHeld;
    start.buttonsOrState = joypad.buttonsOrState;
    start.alliance = joypad.alliance;

    if (battle->SetupStep == 0) {
        KindEffectResult effect;

        battle->SubStep = 0;
        battle->Timer = CROSSNET_START_TIMER;
        battle->SetupStep = CROSSNET_SETUP_DONE;

        /* reset and empty the custom gauge for the first turn */
        reset_custom_gauge_for_new_turn();
        call_SetCustGauge_battle_startCrossNet_800898C(0);

        effect = dispatch_kind_effect(0, 0, eStruct2035280.UnkFlags_44, 0, false);
        start.previousHeld = effect.effect_arg2;
        start.buttonsOrState = effect.effect_arg3;
    }

    if (call_comm_checkCrossNetBattleReady_801E754_battle_startCrossNet_800898C() == 0) {
        battle->State = CROSSNET_NEXT_STATE;
    }
    return start;
}

/* battle_startCrossNet_800898C(r5 = battle control block) */
Next battle_startCrossNet_800898C(void) {
    u32 control = R5, saved6 = R6;
    CrossNetStartResult start = start_crossnet_battle(G(CrossNetBattleControl, control));
    R2 = start.previousHeld;
    R3 = start.buttonsOrState, R5 = control, R6 = saved6, R7 = start.alliance;
    RETURN_TO_CALLER();
}

/* ── battle_advancePostMovePhase_80089CC ── */
JoypadResult update_navi_ai_joypad(u32 alliance);
BattleFlagsResult set_battle_flags(u32 flagBits);
ChipUseFrameStep step_chip_use_frame_counter(u32 frame_limit, u32 battle_state_address);
BattleEndingCheck check_battle_ending(u32 carried_value);
BattlePhaseModeInfo get_battle_phase_mode(u32 incoming_side);
FlowAdvanceResult check_flow_advance_flags(u32 closed_gate_value);

void clear_battle_paused(void);
/* generated wrapper: UnpauseBattle calls its typed function clear_battle_paused directly (C values, no guest registers) */
static inline void call_UnpauseBattle(void) {
    clear_battle_paused();
}

void update_phase_state_battle_updatePhaseState_800AE0C(void);
/* generated wrapper: battle_updatePhaseState_800AE0C calls its typed function update_phase_state_battle_updatePhaseState_800AE0C directly (C values, no guest registers) */
static inline void call_battle_updatePhaseState_800AE0C(void) {
    update_phase_state_battle_updatePhaseState_800AE0C();
}

void tick_time_limit_countdown(void);
/* generated wrapper: battle_tickTimeLimitCountdown_800AB7C calls its typed function tick_time_limit_countdown directly (C values, no guest registers) */
static inline void call_battle_tickTimeLimitCountdown_800AB7C(void) {
    tick_time_limit_countdown();
}

SetCustGaugeResult set_cust_gauge(u32 requested);
/* generated wrapper: SetCustGauge calls its typed function set_cust_gauge directly (C values, no guest registers) */
static inline void call_SetCustGauge_battle_advancePostMovePhase_80089CC(u32 requested) {
    set_cust_gauge(requested);
}

PauseBattleResult pause_battle(void);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle_battle_advancePostMovePhase_80089CC(void) {
    pause_battle();
}

u32 play_beast_out_sequence(void);
/* generated wrapper: battle_playBeastOutSequence_801E15C calls its typed function play_beast_out_sequence directly (C values, no guest registers) */
static inline u32 call_battle_playBeastOutSequence_801E15C(void) {
    return play_beast_out_sequence();
}

CustGaugeReport report_cust_gauge(u32 battleStateAddress);
/* generated wrapper: battle_isCustGaugeFull_800A21C calls its typed function check_cust_gauge_full directly (C values, no guest registers) */
static inline u32 call_battle_isCustGaugeFull_800A21C(u32 *battle_state_address) {
    CustGaugeReport gauge_report = report_cust_gauge(*battle_state_address);
    *battle_state_address = gauge_report.battleStateAddress;
    return gauge_report.check.isFull;
}

/* Values written to the battle phase's state word: the phase's next step. */
enum {
    PHASE_STEP_AFTER_ROUND_WON = 0x08,
    PHASE_STEP_AFTER_GAUGE_CHARGE = 0x0C,
    PHASE_STEP_PAUSED = 0x14,
    PHASE_STEP_FLOW_ADVANCE = 0x18,
};

/* Phase modes that end the current step, and other values of this step. */
enum {
    PHASE_MODE_ROUND_WON_battle_advancePostMovePhase_80089CC = 1,
    PHASE_MODE_GAUGE_CHARGE_battle_advancePostMovePhase_80089CC = 2,
    PHASE_MODE_PAUSE = 7,
    NO_FLOW_ADVANCE = 0xFF,
    CUST_GAUGE_ROUND_WON = 0x4000,
};

/* Run one frame of the battle after movement: update both navi joypads and the battle
 * timers, then choose the phase's next step, if anything ends the current one.
 * check_detail receives the side or flag bit of the latest phase-mode or flow check, and
 * battle_address the battle state or battle work address of the latest check. Both are stored
 * before the following calls, which may replace them.
 * Returns the side reported by the second joypad update. */
u32 advance_post_move_phase(Rec_advance_post_move_phase_phaseState *phaseState, u32 *check_detail,
                            u32 *battle_address) {
    update_navi_ai_joypad(0);
    JoypadResult joypad = update_navi_ai_joypad(1);
    call_UnpauseBattle();
    BattleFlagsResult battleFlags = set_battle_flags(1);
    call_battle_updatePhaseState_800AE0C();
    ChipUseFrameStep chipUseStep = step_chip_use_frame_counter(battleFlags.flags, joypad.buttonsOrState);
    *check_detail = chipUseStep.advance.frame_limit;

    BattleEndingCheck ending = check_battle_ending(chipUseStep.battle_state_address);
    *battle_address = ending.state_address;
    if (ending.is_ending != 0) {
        call_battle_tickTimeLimitCountdown_800AB7C();
    }

    BattlePhaseModeInfo phaseInfo = get_battle_phase_mode(chipUseStep.advance.frame_limit);
    *check_detail = phaseInfo.player_side;

    if (phaseInfo.mode == PHASE_MODE_ROUND_WON_battle_advancePostMovePhase_80089CC) {
        eToolkit.BattleStatePtr->RoundsWon++;
        call_SetCustGauge_battle_advancePostMovePhase_80089CC(CUST_GAUGE_ROUND_WON);
        phaseState->unk_00 = PHASE_STEP_AFTER_ROUND_WON;
    } else if (phaseInfo.mode == PHASE_MODE_GAUGE_CHARGE_battle_advancePostMovePhase_80089CC) {
        eToolkit.BattleStatePtr->CustGaugeChargeLevel++;
        phaseState->unk_00 = PHASE_STEP_AFTER_GAUGE_CHARGE;
    } else if (phaseInfo.mode == PHASE_MODE_PAUSE) {
        phaseState->unk_00 = PHASE_STEP_PAUSED;
    } else {
        FlowAdvanceResult flow = check_flow_advance_flags(phaseInfo.player_side);
        *check_detail = flow.FlagBit;
        *battle_address = flow.WorkAddr;

        if (flow.Value != NO_FLOW_ADVANCE) {
            /* A flow flag ends the phase: record which one and start the Beast Out sequence. */
            phaseState->unk_05 = flow.Value;
            call_PauseBattle_battle_advancePostMovePhase_80089CC();
            phaseState->unk_00 = PHASE_STEP_FLOW_ADVANCE;
            *battle_address = call_battle_playBeastOutSequence_801E15C();
        } else if (call_battle_isCustGaugeFull_800A21C(battle_address) == 1) {
            call_PauseBattle_battle_advancePostMovePhase_80089CC();
            phaseState->unk_00 = PHASE_STEP_PAUSED;
        }
    }

    return joypad.alliance;
}

/* battle_advancePostMovePhase_80089CC(r5 = phase state) */
Next battle_advancePostMovePhase_80089CC(void) {
    R7 = advance_post_move_phase(G(Rec_advance_post_move_phase_phaseState, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStateStep_8008A7C ── */
void tick_pre_battle_init(Rec_winner_countdown_obj *state);
void tick_countdown(S2008450 *obj);
KindEffectResult cross_net_ready_step(CrossNetWaitObject *obj, u32 effectArg1, u32 effectArg2, u32 effectArg3,
                                      bool entryOverflow);
void battle_battleEndDelayStep_impl(Rec_battle_battleEndDelayStep_impl_battleObj *battleObj);

/* Selectors of off_8008A90 (a byte offset; the ROM words, in order: 0x08008aa1, 0x08008b11, 0x08008b2f, 0x08008b53). */
enum {
    RUN_BATTLE_TICK_PRE_BATTLE_INIT = 0,
    RUN_BATTLE_WAIT30_CALLS_THEN_SET_STATE8 = 4,
    RUN_BATTLE_WAIT_CROSS_NET_READY_STEP = 8,
    RUN_BATTLE_BATTLE_END_DELAY_STEP = 12,
};

/* Run the handler of the current step of the cross-net battle's end. The selector is a byte offset into the handler table. */
void battle_state_dispatch_battle_dispatchStateStep_8008A7C(Rec_battle_state_dispatch_state_ptr *state, u32 effectArg2,
                                                            u32 effectArg3) {
    switch (state->unk_02) {
    case RUN_BATTLE_TICK_PRE_BATTLE_INIT:
        tick_pre_battle_init((Rec_winner_countdown_obj *)state);
        break;
    case RUN_BATTLE_WAIT30_CALLS_THEN_SET_STATE8:
        tick_countdown((S2008450 *)state);
        break;
    case RUN_BATTLE_WAIT_CROSS_NET_READY_STEP:
        cross_net_ready_step((CrossNetWaitObject *)state, 0, effectArg2, effectArg3, false);
        break;
    case RUN_BATTLE_BATTLE_END_DELAY_STEP:
        battle_battleEndDelayStep_impl((Rec_battle_battleEndDelayStep_impl_battleObj *)state);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_dispatchStateStep_8008A7C(r5 = the object) */
Next battle_dispatchStateStep_8008A7C(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_state_dispatch_battle_dispatchStateStep_8008A7C(G(Rec_battle_state_dispatch_state_ptr, R5), R2, R3);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_tickPreBattleInit_8008AA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_getPhase_impl(void);
/* generated wrapper: battle_getPhase calls its typed function battle_getPhase_impl directly (C values, no guest registers) */
static inline u32 call_battle_getPhase_battle_tickPreBattleInit_8008AA0(void) {
    return battle_getPhase_impl();
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_battle_tickPreBattleInit_8008AA0(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

typedef struct {
    u32 r2;
} call_flags_clearBits_eStruct2035280_801BED6_result_battle_tickPreBattleInit_8008AA0;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_tickPreBattleInit_8008AA0
call_flags_clearBits_eStruct2035280_801BED6_battle_tickPreBattleInit_8008AA0(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_tickPreBattleInit_8008AA0){R2};
}

u32 battle_player_side(void);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_battle_tickPreBattleInit_8008AA0(void) {
    return battle_player_side();
}

typedef struct {
    u32 r3, r5, r6, r7, r10;
} call_battle_playerHPRegenTick_8014040_result_battle_tickPreBattleInit_8008AA0;
/* register form: generated wrapper: battle_playerHPRegenTick_8014040 has no typed C interface yet */
static inline call_battle_playerHPRegenTick_8014040_result_battle_tickPreBattleInit_8008AA0
call_battle_playerHPRegenTick_8014040_battle_tickPreBattleInit_8008AA0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_playerHPRegenTick_8014040);
    return (call_battle_playerHPRegenTick_8014040_result_battle_tickPreBattleInit_8008AA0){R3, R5, R6, R7, R10};
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_tickPreBattleInit_8008AA0(void) {
    return get_battle_effects_GetBattleEffects();
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r10;
    bool v;
} call_PlayMusic_result_battle_tickPreBattleInit_8008AA0;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_tickPreBattleInit_8008AA0 call_PlayMusic_battle_tickPreBattleInit_8008AA0(
    u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_tickPreBattleInit_8008AA0){R1, R2, R3, R4, R5, R6, R7, R10, OVERFLOW_FLAG()};
}

/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline void call_battle_dispatchKindEffect_801E792_battle_tickPreBattleInit_8008AA0(u32 r0, u32 r1, u32 r2,
                                                                                           u32 r3, u32 r4,
                                                                                           Rec_winner_countdown_obj *r5,
                                                                                           u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_tickPreBattleInit_8008AA0(void) {
    return check_cross_net_battle_ready(false).status;
}

void tick_pre_battle_init(Rec_winner_countdown_obj *state) {
    if (LD8((u32)(uintptr_t)state + 3) == 0) {
        const u32 flags = 0x4C43;
        u32 phase = call_battle_getPhase_battle_tickPreBattleInit_8008AA0();

        call_dispatch_801DACC_battle_tickPreBattleInit_8008AA0(flags);
        call_flags_clearBits_eStruct2035280_801BED6_battle_tickPreBattleInit_8008AA0(flags);
        call_battle_playerHPRegenTick_8014040_battle_tickPreBattleInit_8008AA0(
            call_battle_getStateByte0d_800A7E2_battle_tickPreBattleInit_8008AA0());

        BattleState *battle = G(BattleState, LD32(A_eToolkit + oToolkit_BattleStatePtr));
        ST8((u32)(uintptr_t)battle + oBattleState_LoserSide, LD8((u32)(uintptr_t)battle + oBattleState_PlayerSide));
        ST8((u32)(uintptr_t)state + 3, 4);

        /* Select the music and countdown for this battle effect. */
        u32 song;
        u32 delay;
        if (call_GetBattleEffects_battle_tickPreBattleInit_8008AA0() & 2) {
            song = 0x19;
            delay = 0x41;
        } else {
            song = SONG_WINNER_1;
            delay = 0x66;
        }

        if (phase == 1) {
            song = SONG_ACDC_TOWN;
        }

        /* register form: PlayMusic can pass through the effect mask in R1
         * to the battle effect dispatcher, but its wrapper has no R1 input. */
        R1 = 2;
        call_PlayMusic_result_battle_tickPreBattleInit_8008AA0 music =
            call_PlayMusic_battle_tickPreBattleInit_8008AA0(song, song);

        ST16((u32)(uintptr_t)state + 8, delay);
        call_battle_dispatchKindEffect_801E792_battle_tickPreBattleInit_8008AA0(0x14, music.r1, music.r2, music.r3,
                                                                                delay, state, phase, music.r7);
    }

    /* Keep counting down while waiting for the network battle. */
    ST16((u32)(uintptr_t)state + 8, LD16((u32)(uintptr_t)state + 8) - 1);
    if (call_comm_checkCrossNetBattleReady_801E754_battle_tickPreBattleInit_8008AA0() == 0 &&
        (s32)LDS16((u32)(uintptr_t)state + 8) <= 0) {
        ST16((u32)(uintptr_t)state + 2, 0xC);
    }
}

Next battle_tickPreBattleInit_8008AA0(void) {
    u32 saved4 = R4, saved6 = R6;
    tick_pre_battle_init(G(Rec_winner_countdown_obj, R5));
    R4 = saved4;
    R6 = saved6;
    RETURN_TO_CALLER();
}

/* ── battle_wait30CallsThenSetState8_8008B10 ── */
enum {
    WAIT_PHASE_START = 0, /* a new countdown has to be set up */
    WAIT_PHASE_RUNNING = 4,
    WAIT_DURATION_FRAMES = 30,
    WAIT_DONE_STATE = 8 /* state entered when the countdown runs out */
};

/* Halfwords of the battle state step data, layout as this function uses it: the
 * state and its phase byte are replaced together by one halfword write. */
typedef struct {
    u8 pad_00[2];
    u16 StateAndPhase;
    u8 pad_04[4];
    u16 Timer; /* remaining frames */
} WaitStep;

/* Wait step of the battle state: the first call starts the countdown, and every
 * call (the first included) counts it down. Once it reaches zero or below, move
 * on to the next state, which also resets the phase. */
void tick_countdown(S2008450 *obj) {
    WaitStep *step = (WaitStep *)obj;

    if (obj->ListIndex == WAIT_PHASE_START) {
        step->Timer = WAIT_DURATION_FRAMES;
        obj->ListIndex = WAIT_PHASE_RUNNING;
    }

    s32 remaining = step->Timer - 1;
    step->Timer = remaining;

    if (remaining <= 0) {
        step->StateAndPhase = WAIT_DONE_STATE;
    }
}

Next battle_wait30CallsThenSetState8_8008B10(void) {
    tick_countdown(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_waitCrossNetReadyStep ── */
enum { CROSS_NET_WAIT_EFFECT_KIND = 0x58, PHASE_POLLING = 4, STEP_NOT_READY = 0xC };

KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_waitCrossNetReadyStep(void) {
    return check_cross_net_battle_ready(false).status;
}

/* battle_waitCrossNetReadyStep (0x08008B2E): battle step that waits for the cross-network
 * battle-ready check. The first visit starts effect kind 0x58, clears the timer and enters the
 * polling phase. Every call then polls readiness; on a status of 0 (not ready) it sets the step
 * to 0xC. Returns the effect dispatch result, which only carries a meaningful leftover value
 * (the third effect argument, unchanged, when no effect was started on this visit). */
KindEffectResult cross_net_ready_step(CrossNetWaitObject *obj, u32 effectArg1, u32 effectArg2, u32 effectArg3,
                                      bool entryOverflow) {
    /* status, leftover value, compare operands */
    KindEffectResult effect = {0, effectArg3, 0, 0};

    if (obj->Phase == 0) {
        effect = dispatch_kind_effect(CROSS_NET_WAIT_EFFECT_KIND, effectArg1, effectArg2, effectArg3, entryOverflow);
        obj->Timer = 0;
        obj->Phase = PHASE_POLLING;
    }

    if (call_comm_checkCrossNetBattleReady_801E754_battle_waitCrossNetReadyStep() == 0) {
        obj->StepAndPhase = STEP_NOT_READY;
    }

    return effect;
}

/* battle_waitCrossNetReadyStep: 08008B2E-08008B52 THUMB */
Next battle_waitCrossNetReadyStep(void) {
    u32 object = R5, saved6 = R6, saved7 = R7;
    KindEffectResult effect = cross_net_ready_step(G(CrossNetWaitObject, object), R1, R2, R3, OVERFLOW_FLAG());
    R3 = effect.effect_arg3;
    R5 = object, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_battleEndDelayStep ── */
u32 store_ow_player_object_end_unk02(u8 value);

enum { BATTLE_END_DELAY_FRAMES_battle_battleEndDelayStep = 30, STATE_BATTLE_END_DELAY = 4 };

/* Battle end delay stepper (part of the battle object update loop).
 * On the first call (state byte still 0) it starts the countdown and moves the
 * object to the delay state. Each call then ticks the countdown down; when it
 * reaches zero it raises the battle-end flag on the object, tells the game
 * state that the battle end substate has begun, and clears the unk02 byte of
 * the overworld player struct. */
void battle_battleEndDelayStep_impl(Rec_battle_battleEndDelayStep_impl_battleObj *battleObj) {
    /* First entry: initialize the countdown and enter the delay state. */
    if (battleObj->unk_03 == 0) {
        battleObj->unk_08 = BATTLE_END_DELAY_FRAMES_battle_battleEndDelayStep;
        battleObj->unk_03 = STATE_BATTLE_END_DELAY;
    }

    /* Tick the countdown; stay in this state while it is still positive. */
    s32 timer = battleObj->unk_08 - 1;
    battleObj->unk_08 = timer;
    if (timer > 0) {
        return;
    }

    /* Countdown finished: mark the object's battle-end flag. */
    battleObj->unk_04 = 1;

    /* Tell the game state the battle end sequence has started. */
    eToolkit.GameStatePtr->BattleEndSubState = 1;

    /* Clear the overworld player struct's unk02 byte. */
    store_ow_player_object_end_unk02(0);
}

Next battle_battleEndDelayStep(void) {
    battle_battleEndDelayStep_impl(G(Rec_battle_battleEndDelayStep_impl_battleObj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateLoseSequence ── */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_updateLoseSequence(void) {
    return get_battle_effects_GetBattleEffects();
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_updateLoseSequence(void) {
    return check_cross_net_battle_ready(false).status;
}

u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk02_battle_updateLoseSequence(u32 value) {
    store_ow_player_object_end_unk02((u8)value);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

enum {
    LOSE_SEQ_HUD_UPDATES = 0x4C43, /* screen update handlers run, then cleared, at setup */
    LOSE_SEQ_SIDE_TOGGLE = 1,      /* flips the player side to the other side */
    LOSE_SEQ_EFFECT_KIND = 0x18,   /* battle sub-effect shown on defeat */
    LOSE_SEQ_EFFECT_OPTION = 1,    /* second option given to the sub-effect */
    LOSE_SEQ_SHORT_FRAMES = 0x41,
    LOSE_SEQ_LONG_FRAMES = 0x66,
    LOSE_SEQ_STEP_RUNNING = 4,   /* one-time setup has run */
    LOSE_SEQ_RESULT_FINISHED = 2 /* written to the sequence state and the battle-end substate */
};

/* Battle effect bits tested here */
#define LOSE_EFFECT_SHORT_SEQUENCE 0x02
#define LOSE_EFFECT_LOSER_MUSIC    0x08

/* One-time setup of the lose sequence: mark the losing side, start the jingle
 * if this battle has one, set the countdown and show the effect.
 * Returns the value the effect dispatcher hands back. */
static u32 battle_startLoseSequence(LoseSequenceState *seq, u32 effectValue, u32 *effectOption) {
    run_update_handlers_dispatch_801DACC(LOSE_SEQ_HUD_UPDATES, false);
    flags_clear_bits_eStruct2035280(LOSE_SEQ_HUD_UPDATES);

    BattleState *battleState = eToolkit.BattleStatePtr;
    battleState->LoserSide = battleState->PlayerSide ^ LOSE_SEQ_SIDE_TOGGLE;

    if (call_GetBattleEffects_battle_updateLoseSequence() & LOSE_EFFECT_LOSER_MUSIC) {
        play_music_PlayMusic(SONG_LOSER, LOSE_SEQ_EFFECT_OPTION, LOSE_EFFECT_LOSER_MUSIC, LOSE_SEQ_EFFECT_OPTION,
                             effectValue);
    }

    seq->Timer = (call_GetBattleEffects_battle_updateLoseSequence() & LOSE_EFFECT_SHORT_SEQUENCE)
                     ? LOSE_SEQ_SHORT_FRAMES
                     : LOSE_SEQ_LONG_FRAMES;
    KindEffectResult effect = dispatch_kind_effect(LOSE_SEQ_EFFECT_KIND, LOSE_EFFECT_SHORT_SEQUENCE,
                                                   LOSE_SEQ_EFFECT_OPTION, effectValue, false);
    *effectOption = effect.effect_arg2;
    seq->Step = LOSE_SEQ_STEP_RUNNING;

    return effect.effect_arg3;
}

/* Per-frame update of the lose sequence. */
u32 battle_runLoseSequence(LoseSequenceState *seq, u32 effectValue, u32 *effectOption) {
    if (seq->Step == 0) {
        effectValue = battle_startLoseSequence(seq, effectValue, effectOption);
    }

    seq->Timer--;

    u32 netStatus = call_comm_checkCrossNetBattleReady_801E754_battle_updateLoseSequence();
    if (netStatus != 0) {
        return effectValue;
    }

    if (seq->SignedTimer > 0) {
        return effectValue;
    }

    seq->State = LOSE_SEQ_RESULT_FINISHED;
    GameState *gameState = eToolkit.GameStatePtr;
    gameState->BattleEndSubState = LOSE_SEQ_RESULT_FINISHED;
    call_eStruct200A008_setUnk02_battle_updateLoseSequence(1);
    return effectValue;
}

Next battle_updateLoseSequence(void) {
    u32 saved4 = R4, object = R5, saved6 = R6, saved7 = R7;
    R3 = battle_runLoseSequence(G(LoseSequenceState, object), R3, &R2);
    R4 = saved4, R5 = object, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_postMoveStartEffectAndRoute_8008BF0 ── */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_8008BF0(void) {
    return get_battle_effects_GetBattleEffects();
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
CustChargeCompare compare_phase_to_cust_charge(void);

enum {
    END_SEQ_EVENT_FLAGS = 0x4C43, /* screen updates run, then cleared, when the battle-end sequence starts */
    END_SEQ_TIMER_START = 0x66,   /* frames of the end-sequence countdown */
    END_SEQ_STARTED = 4,          /* object step: the sequence has been started */
    END_SEQ_KIND = 0x1C,          /* effect kind played at the start of the sequence */
    END_SEQ_EFFECT_BIT = 0x400,   /* battle effect that gates the end-state choice */
    END_SEQ_SUBSTATE = 3,         /* BattleEndSubState value to enter */
    CHARGE_COMPARE_EVEN = 0,      /* results of the phase / custom gauge comparison */
    CHARGE_COMPARE_LEADS = 1,
    CHARGE_COMPARE_SPECIAL = 2,
    END_STATE_PHASE_LEADS = 8, /* state word written when the comparison says "leads" */
    END_STATE_OTHER = 0xC      /* state word written for any other comparison result */
};

/* Enter the end substate: store it on the object and in the game state. */
static void enter_battle_end_substate(Rec_battle_end_tick_obj *obj) {
    obj->unk_04 = END_SEQ_SUBSTATE;
    eToolkit.GameStatePtr->BattleEndSubState = END_SEQ_SUBSTATE;
}

/* One frame of the battle-end sequence for this object.
 * carried_value receives the cleared flags word or the comparison's event count.
 * handler_value is the word the screen update handlers leave behind; the effect takes it as its last argument.
 * effect receives the result of starting the end effect (first frame only). */
void battle_end_tick(Rec_battle_end_tick_obj *obj, bool entry_overflow, u32 *carried_value, const u32 *handler_value,
                     KindEffectResult *effect) {
    CustChargeCompare compare;

    if (obj->unk_03 == 0) {
        /* First tick: start the battle-end sequence. */
        DispatchResult_dispatch_801DACC updates =
            run_update_handlers_dispatch_801DACC(END_SEQ_EVENT_FLAGS, entry_overflow);
        FlagsClearResult cleared = flags_clear_bits_eStruct2035280(END_SEQ_EVENT_FLAGS);
        *carried_value = cleared.new_flags;
        obj->unk_08 = END_SEQ_TIMER_START;
        obj->unk_03 = END_SEQ_STARTED;
        /* The effect dispatcher is given the signed-overflow state left by the update handlers. */
        *effect = dispatch_kind_effect(END_SEQ_KIND, cleared.struct_addr, cleared.new_flags, *handler_value,
                                       updates.overflow_seed == INT32_MAX);
    }

    /* Count the timer down, then check the link. */
    obj->unk_08--;
    if (check_cross_net_battle_ready(entry_overflow).status != 0) {
        return;
    }

    /* Timer ran below zero (as a signed halfword): nothing more to do. */
    if ((s16)obj->unk_08 < 0) {
        return;
    }

    if ((call_GetBattleEffects_sub_8008BF0() & END_SEQ_EFFECT_BIT) == 0) {
        enter_battle_end_substate(obj);
        return;
    }

    /* The phase comparison picks the next state word. */
    compare = compare_phase_to_cust_charge();
    *carried_value = compare.event_count;
    if (compare.result == CHARGE_COMPARE_EVEN || compare.result == CHARGE_COMPARE_SPECIAL) {
        enter_battle_end_substate(obj);
    } else if (compare.result == CHARGE_COMPARE_LEADS) {
        obj->unk_00 = END_STATE_PHASE_LEADS;
    } else {
        obj->unk_00 = END_STATE_OTHER;
    }
}

/* battle_postMoveStartEffectAndRoute_8008BF0(r5 = battle object) */
Next battle_postMoveStartEffectAndRoute_8008BF0(void) {
    u32 object = R5, saved6 = R6, saved7 = R7;
    KindEffectResult effect = {.effect_arg3 = R3};
    battle_end_tick(G(Rec_battle_end_tick_obj, object), OVERFLOW_FLAG(), &R2, &R3, &effect);
    R3 = effect.effect_arg3;
    R5 = object;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_effectStepByType ── */
u32 cross_net_battle_start_step(Rec_winner_countdown_obj *state, u32 effect_param);
void tick_state_timer_sub_8008CAC(Rec_tick_state_timer_obj *obj);
void wait_cross_net_ready_battle_effectWaitCrossNetReady(u32 a1, u32 a2, u32 a3, u32 a4, CrossNetWaitRecord *obj);
void battle_end_countdown_sub_8008CEE(Rec_battle_end_countdown_sub_8008CEE_obj *obj);

/* The effect's step is a byte offset into the handler table. */
enum {
    STEP_CROSS_NET_BATTLE_START = 0,
    STEP_WAIT_THEN_SET_TYPE = 4,
    STEP_WAIT_CROSS_NET_READY = 8,
    STEP_WAIT_THEN_END_BATTLE = 12
};

/* Run the current step of the battle effect (cross-network battle start and wait steps).
 * The values after the effect's address are only handed on to the cross-network wait step. */
void step_battle_effect(Rec_step_battle_effect_effect *effect, CrossNetWaitRecord *effect_addr, u32 wait_arg2,
                        u32 *wait_arg3, u32 wait_arg4) {
    u32 step_offset = effect->unk_02;
    u32 handler = off_8008C6C[step_offset / sizeof(*off_8008C6C)];

    switch (step_offset) {
    case STEP_CROSS_NET_BATTLE_START:
        *wait_arg3 = cross_net_battle_start_step((Rec_winner_countdown_obj *)effect_addr, *wait_arg3);
        break;
    case STEP_WAIT_THEN_SET_TYPE:
        tick_state_timer_sub_8008CAC((Rec_tick_state_timer_obj *)effect);
        break;
    case STEP_WAIT_CROSS_NET_READY:
        /* the wait step also receives its own code address */
        wait_cross_net_ready_battle_effectWaitCrossNetReady(handler, wait_arg2, *wait_arg3, wait_arg4, effect_addr);
        break;
    case STEP_WAIT_THEN_END_BATTLE:
        battle_end_countdown_sub_8008CEE((Rec_battle_end_countdown_sub_8008CEE_obj *)effect);
        break;
    default: /* past the handler table: not a valid step */
        break;
    }
}

/* battle_effectStepByType(r5 = effect state) -> registers and flags of the step handler */
Next battle_effectStepByType(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    step_battle_effect(G(Rec_step_battle_effect_effect, R5), G(CrossNetWaitRecord, R5), R2, &R3, R4);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stepCrossNetBattleStart ── */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);

/* Values the battle sub-effect start hands back to the step's caller. */
typedef struct {
    u32 effect_value;
    u32 effect_param;
} CrossNetStartEffect;

enum {
    CROSS_NET_START_FLAGS = 0x4C43, /* screen updates to run, then to clear */
    CROSS_NET_START_EFFECT = 0x54,  /* battle sub-effect kind */
    STARTED_MARK = 4,
    PHASE_AFTER_CHECK = 4
};

/* Cross-link battle start step (bn6f battle_stepCrossNetBattleStart). On the first step it runs the
 * start screen updates, clears their flag bits, starts the sub-effect and marks the record as
 * started. Then it checks the cross-link battle; on status 0 it moves to the next phase. */
static CrossNetStartEffect run_cross_net_start(Rec_winner_countdown_obj *record, u32 effect_value, u32 effect_param,
                                               bool entry_overflow) {
    CrossNetStartEffect result = {effect_value, effect_param};
    /* The high byte of the phase halfword marks the step as started, so setting the phase clears it. */
    u8 *started = &((u8 *)&record->unk_02)[1];

    if (*started == 0) {
        DispatchResult_dispatch_801DACC dispatch =
            run_update_handlers_dispatch_801DACC(CROSS_NET_START_FLAGS, entry_overflow);
        FlagsClearResult cleared = flags_clear_bits_eStruct2035280(CROSS_NET_START_FLAGS);
        /* signed overflow left by the dispatch's final addition */
        u32 seed = dispatch.overflow_seed;
        u32 addend = seed & 1;
        bool dispatch_overflow = ((~(seed ^ addend) & (seed ^ (seed + addend))) >> 31) != 0;
        KindEffectResult effect = dispatch_kind_effect(CROSS_NET_START_EFFECT, cleared.struct_addr, cleared.new_flags,
                                                       effect_param, dispatch_overflow);

        result.effect_value = effect.effect_arg2;
        result.effect_param = effect.effect_arg3;
        record->unk_08 = 0;
        *started = STARTED_MARK;
    }

    if (check_cross_net_battle_ready(false).status == 0) {
        record->unk_02 = PHASE_AFTER_CHECK;
    }

    return result;
}

/* For C callers. Returns the effect's parameter word as the start of the sub-effect leaves it. */
u32 cross_net_battle_start_step(Rec_winner_countdown_obj *state, u32 effect_param) {
    return run_cross_net_start(state, 0, effect_param, false).effect_param;
}

Next battle_stepCrossNetBattleStart(void) {
    u32 saved5 = R5, saved6 = R6, saved7 = R7;
    CrossNetStartEffect result = run_cross_net_start(G(Rec_winner_countdown_obj, R5), R2, R3, OVERFLOW_FLAG());
    R2 = result.effect_value;
    R3 = result.effect_param;
    R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_effectWait30ThenSetType8_8008CAC ── */
/* Timer state used by battle_effectWait30ThenSetType8_8008CAC: a 30-frame countdown that restarts whenever
 * the object's phase byte is 0. When the countdown runs out, the object moves on
 * to its next state (which also clears the phase byte). */
enum {
    TIMER_RESET_FRAMES = 30,
    TIMER_PHASE_COUNTING = 4, /* phase byte value once the countdown has started */
    TIMER_NEXT_STATE = 8
};

void tick_state_timer_sub_8008CAC(Rec_tick_state_timer_obj *obj) {
    s32 frames_left;

    /* First tick of a new phase: restart the countdown. */
    if (obj->unk_03 == 0) {
        obj->unk_08 = TIMER_RESET_FRAMES;
        obj->unk_03 = TIMER_PHASE_COUNTING;
    }

    /* Count down by one frame. */
    frames_left = obj->unk_08 - 1;
    obj->unk_08 = frames_left;

    if (frames_left > 0) {
        return;
    }

    /* Countdown finished: advance the state. */
    obj->unk_02 = TIMER_NEXT_STATE;
}

Next battle_effectWait30ThenSetType8_8008CAC(void) {
    tick_state_timer_sub_8008CAC(G(Rec_tick_state_timer_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_effectWaitCrossNetReady ── */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

enum {
    CROSS_NET_WAIT_EFFECT_KIND_battle_effectWaitCrossNetReady = 0x1C, /* sub-effect started while waiting on the link */
    PHASE_STARTED = 4,              /* phase value once the sub-effect has been started */
    STEP_AFTER_CROSS_NET_WAIT = 0xC /* step taken when the link check returns 0 */
};

/* Effect state, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    union {
        u16 StepAndPhase; /* written together to change step and restart its phase */
        struct {
            u8 Step;
            u8 Phase;
        };
    };
    u8 pad_04[4];
    u16 Timer;
} CrossNetWaitState;

/* On the first pass, starts the wait sub-effect and resets the timer. Then checks the cross-net link
 * and moves to the next step when the check returns 0. Returns the effect dispatcher's result; if it
 * was not called, the result's second value is arg3 unchanged. */
static KindEffectResult step_cross_net_wait(u32 arg1, u32 arg2, u32 arg3, CrossNetWaitState *state) {
    KindEffectResult effect = {0, arg3, 0, 0};

    if (state->Phase == 0) {
        effect =
            dispatch_kind_effect(CROSS_NET_WAIT_EFFECT_KIND_battle_effectWaitCrossNetReady, arg1, arg2, arg3, false);
        state->Timer = 0;
        state->Phase = PHASE_STARTED;
    }

    if (check_cross_net_battle_ready(false).status == 0) {
        state->StepAndPhase = STEP_AFTER_CROSS_NET_WAIT;
    }

    return effect;
}

/* Entry used by the other effect handlers. */
void wait_cross_net_ready_battle_effectWaitCrossNetReady(u32 a1, u32 a2, u32 a3, u32 a4, CrossNetWaitRecord *obj) {
    /* the last values are only carried along by the original */
    (void)a4;
    step_cross_net_wait(a1, a2, a3, (CrossNetWaitState *)obj);
}

/* battle_effectWaitCrossNetReady: r5 is the effect state; r5-r7 are kept. */
Next battle_effectWaitCrossNetReady(void) {
    u32 object = R5, saved6 = R6, saved7 = R7;
    R3 = step_cross_net_wait(R1, R2, R3, G(CrossNetWaitState, object)).effect_arg3;
    R5 = object;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_effectWait30ThenSetEndSubState7_8008CEE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_setUnk02_sub_8008CEE(u32 value) {
    return store_ow_player_object_end_unk02((u8)value);
}

enum {
    END_COUNTDOWN_TICKS = 30,   /* length of the wait before the battle-end setup */
    END_PHASE_COUNTING = 4,     /* phase byte once the countdown has started */
    END_SUBSTATE_AFTER_WAIT = 7 /* battle-end sub-state entered when the wait is over */
};

/* Battle-end countdown for the battle object. Byte +3 is the phase: 0 means not started. The
 * first pass sets the counting phase and loads a 30-tick timer at +8. Each pass decrements the
 * timer. When it runs out, the battle-end sub-state advances and the setup routine runs. */

void battle_end_countdown_sub_8008CEE(Rec_battle_end_countdown_sub_8008CEE_obj *obj) {
    if (obj->unk_03 == 0) {
        obj->unk_08 = END_COUNTDOWN_TICKS;
        obj->unk_03 = END_PHASE_COUNTING;
    }

    u32 timer = obj->unk_08;
    u32 remaining = timer - 1u;
    obj->unk_08 = remaining;

    if ((s32)remaining > 0) {
        return;
    }

    /* Timer expired: enter the next battle-end sub-state and run setup. */
    obj->unk_04 = END_SUBSTATE_AFTER_WAIT;
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->BattleEndSubState = END_SUBSTATE_AFTER_WAIT;
    call_eStruct200A008_setUnk02_sub_8008CEE(1);
}

Next battle_effectWait30ThenSetEndSubState7_8008CEE(void) {
    battle_end_countdown_sub_8008CEE(G(Rec_battle_end_countdown_sub_8008CEE_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setStateWord4OnRecordFlagBit3_8008D18 ── */
RecordFlagRead read_record_flag(u32 index);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
typedef struct {
    bool z;
    bool n;
} call_dispatch_801DACC_result_sub_8008D18;
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline call_dispatch_801DACC_result_sub_8008D18 call_dispatch_801DACC_sub_8008D18(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
    return (call_dispatch_801DACC_result_sub_8008D18){true, false};
}

enum {
    RECORD_BIT3_MASK = 8,           /* the flag bit that getRecordFlagBit3 tests */
    RECORD_FLAG_SOUND = 0x9F,       /* sound played when the flag is set */
    RECORD_STATE_FLAGGED = 4,       /* state word stored when the flag is set */
    RECORD_FLAG_UPDATE_MASK = 0x200 /* battle screen update requested when the flag is set */
};

/* If flag bit 3 of the record's entry is set: play a sound, set the record's state word
 * and run the matching battle screen update.
 * The tested bit and the looked-up entry's address are handed out right after the lookup,
 * because the battle screen update may replace them. */
void play_record_flag_sound(Rec_play_record_flag_sound_record *record, u32 *flag_mask_out, u32 *entry_out) {
    RecordFlagRead flag = read_record_flag(record->unk_05);
    *flag_mask_out = RECORD_BIT3_MASK;
    *entry_out = (uintptr_t)flag.entry;

    if (flag.bit3_set == 0) {
        return;
    }

    play_sound_effect(RECORD_FLAG_SOUND, RECORD_BIT3_MASK);
    /* the state word lies in the header record's leading gap */
    *(u32 *)record = RECORD_STATE_FLAGGED;

    call_dispatch_801DACC_sub_8008D18(RECORD_FLAG_UPDATE_MASK);
}

Next battle_setStateWord4OnRecordFlagBit3_8008D18(void) {
    play_record_flag_sound(G(Rec_play_record_flag_sound_record, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── clearWorkArea_8008D40 ── */
void zero_fill_by_word(u32 dest, u32 size);

enum { WORK_AREA_SIZE_BYTES = 12 };

/* Clear all three words of the work area. */
void clear_work_area_203CA70(void) {
    zero_fill_by_word(A_dword_203CA70, WORK_AREA_SIZE_BYTES);
}

Next clearWorkArea_8008D40(void) {
    clear_work_area_203CA70();
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_stepMainState ── */
BattleIntroResult_battle_startIntro run_battle_intro(Rec_run_battle_intro_state *state);
u32 step_main_state_running(Rec_step_main_state_running_state *state, u32 *sideOrFlagBit, u32 *stateAddress);
u32 dispatch_battle_state_update(BattleState *battleState, LinkIntroState *stateAddress,
                                 Rec_timer_step_record *timerRecord, NaviStats *endStep, u32 introWork2,
                                 u32 *introWork3);
LoseStepResult battle_lose_step(Rec_winner_countdown_obj *state, u32 effect_data, u32 effect_param,
                                bool entry_overflow);
u32 battle_end_fade_wait(BattleEndStepRecord *record, u32 *work_value, u32 *work_count, const u32 *handler_value,
                         u32 *kept_effect_arg, KindEffectResult *effect, bool entry_overflow);
void dispatch_battle_main_state(Rec_dispatch_battle_main_state_battle_state *battle_state,
                                BattleStepState *battle_state_address, u32 wait_arg2, u32 wait_arg3, u32 wait_arg4,
                                u32 wait_arg6, u32 wait_arg7);
void trigger_record_flag_redraw(Rec_trigger_record_flag_redraw_record *record, u32 *flag_mask, u32 *entry_address);
void run_ai_script_if_flagged_with_shuffle_value(u32 *shuffle_value, u32 *unmet_cost);

/* Selectors of off_8008D7C (a byte offset; the ROM words, in order: 0x08008d9d, 0x08008ddd, 0x08008e7d, 0x08008f7d, 0x08008ff1, 0x08009059, 0x08009119). */
enum {
    RUN_BATTLE_START_INTRO = 0,
    RUN_BATTLE_STEP_MAIN_STATE_RUNNING = 4,
    RUN_BATTLE_DISPATCH_STATE_UPDATE = 8,
    RUN_BATTLE_STEP_LOSE_SEQUENCE = 12,
    RUN_BATTLE_STEP_END_FADE_WAIT = 16,
    RUN_BATTLE_DISPATCH_MAIN_STATE_HANDLER = 20,
    RUN_BATTLE_RECORD_FLAG_TRIGGER_SOUND_AND_REDRAW = 24,
};

/* Run the current step of the linked battle's end, then the AI script. Returns the outcome. */
u32 step_battle_main_state(u32 introWork2, u32 effect_param, u32 wait_arg4, u32 wait_arg6, u32 wait_arg7) {
    /* what the handlers leave in these is not read after the call */
    u32 sideOrFlagBit = introWork2;
    u32 stateAddress = effect_param;
    u32 work_value = 0;
    u32 kept_effect_arg = wait_arg4;
    KindEffectResult effect = {0};
    u32 shuffleValue = 0; /* what the AI script leaves in these is not read after the call */
    u32 unmetCost = 0;
    switch (dword_203CA70[0]) {
    case RUN_BATTLE_START_INTRO:
        run_battle_intro((Rec_run_battle_intro_state *)dword_203CA70);
        break;
    case RUN_BATTLE_STEP_MAIN_STATE_RUNNING:
        step_main_state_running((Rec_step_main_state_running_state *)dword_203CA70, &sideOrFlagBit, &stateAddress);
        break;
    case RUN_BATTLE_DISPATCH_STATE_UPDATE:
        dispatch_battle_state_update((BattleState *)dword_203CA70, (LinkIntroState *)dword_203CA70,
                                     (Rec_timer_step_record *)dword_203CA70, (NaviStats *)dword_203CA70, introWork2,
                                     &stateAddress);
        break;
    case RUN_BATTLE_STEP_LOSE_SEQUENCE:
        battle_lose_step((Rec_winner_countdown_obj *)dword_203CA70, introWork2, effect_param, false);
        break;
    case RUN_BATTLE_STEP_END_FADE_WAIT:
        battle_end_fade_wait((BattleEndStepRecord *)dword_203CA70, &work_value, &sideOrFlagBit, &stateAddress,
                             &kept_effect_arg, &effect, false);
        break;
    case RUN_BATTLE_DISPATCH_MAIN_STATE_HANDLER:
        dispatch_battle_main_state((Rec_dispatch_battle_main_state_battle_state *)dword_203CA70,
                                   (BattleStepState *)dword_203CA70, introWork2, effect_param, wait_arg4, wait_arg6,
                                   wait_arg7);
        break;
    case RUN_BATTLE_RECORD_FLAG_TRIGGER_SOUND_AND_REDRAW:
        trigger_record_flag_redraw((Rec_trigger_record_flag_redraw_record *)dword_203CA70, &sideOrFlagBit,
                                   &stateAddress);
        break;
    default: /* past the handler table */
        break;
    }
    run_ai_script_if_flagged_with_shuffle_value(&shuffleValue, &unmetCost);
    return byte_203CA74;
}

/* battle_stepMainState(no arguments) */
Next battle_stepMainState(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = step_battle_main_state(R2, R3, R4, R6, R7);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_startIntro ── */
JoypadResult update_navi_ai_joypad(u32 alliance);
void reset_custom_gauge_for_new_turn(void);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

SetCustGaugeResult set_cust_gauge(u32 requested);
/* generated wrapper: SetCustGauge calls its typed function set_cust_gauge directly (C values, no guest registers) */
static inline void call_SetCustGauge_battle_startIntro(u32 requested) {
    set_cust_gauge(requested);
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_startIntro(void) {
    return check_cross_net_battle_ready(false).status;
}

enum {
    INTRO_STEP_SET_UP = 4, /* step value once the one-time intro setup has run */
    INTRO_TIMER_FRAMES = 0x1E,
    INTRO_NEXT_STATE = 4 /* state word written when the link is ready */
};

/* Run one frame of the battle intro. On the first frame, set the intro timer,
 * reset the custom gauge and start effect kind 0. Once the cross-net
 * readiness check returns 0, move on to the next battle state. */
BattleIntroResult_battle_startIntro run_battle_intro(Rec_run_battle_intro_state *state) {
    update_navi_ai_joypad(0);
    JoypadResult joypad = update_navi_ai_joypad(1);
    BattleIntroResult_battle_startIntro intro = {joypad.previousHeld, joypad.buttonsOrState, joypad.alliance};

    if (state->unk_03 == 0) {
        state->unk_04 = 0;
        state->unk_08 = INTRO_TIMER_FRAMES;
        state->unk_03 = INTRO_STEP_SET_UP;

        reset_custom_gauge_for_new_turn();
        call_SetCustGauge_battle_startIntro(0);

        KindEffectResult effect = dispatch_kind_effect(0, 0, eStruct2035280.UnkFlags_44, 0, false);
        intro.heldButtons = effect.effect_arg2;
        intro.newButtons = effect.effect_arg3;
    }

    if (call_comm_checkCrossNetBattleReady_801E754_battle_startIntro() == 0) {
        state->unk_00 = INTRO_NEXT_STATE;
    }

    return intro;
}

/* battle_startIntro(r5 = battle sequence state) */
Next battle_startIntro(void) {
    u32 sequence = R5, saved6 = R6;
    BattleIntroResult_battle_startIntro intro = run_battle_intro(G(Rec_run_battle_intro_state, sequence));
    R2 = intro.heldButtons, R3 = intro.newButtons, R7 = intro.alliance;
    R5 = sequence, R6 = saved6;
    RETURN_TO_CALLER();
}

/* ── battle_stepMainStateRunning_8008DDC ── */
JoypadResult update_navi_ai_joypad(u32 alliance);
void clear_battle_paused(void);
BattleFlagsResult set_battle_flags(u32 flagBits);
void update_phase_state_battle_updatePhaseState_800AE0C(void);
ChipUseFrameStep step_chip_use_frame_counter(u32 frame_limit, u32 battle_state_address);
BattleEndingCheck check_battle_ending(u32 carried_value);
void tick_time_limit_countdown(void);
BattlePhaseModeInfo get_battle_phase_mode(u32 incoming_side);
FlowAdvanceResult check_flow_advance_flags(u32 closed_gate_value);
PauseBattleResult pause_battle(void);
u32 play_beast_out_sequence(void);
CustGaugeReport report_cust_gauge(u32 battleStateAddress);

/* Values written to the state word at the start of the battle state block:
 * which main battle state runs next. */
enum {
    MAIN_STATE_PHASE_STEP = 0x08,      /* after PHASE_MODE_ROUND_WON */
    MAIN_STATE_GAUGE_CHARGE_UP = 0x0C, /* after PHASE_MODE_GAUGE_CHARGE_battle_stepMainStateRunning_8008DDC */
    MAIN_STATE_CUSTOM_REQUEST = 0x14,  /* requested by the phase mode, or full custom gauge */
    MAIN_STATE_FLOW_ADVANCE = 0x18     /* a flow-advance flag was raised */
};

/* Battle phase modes that leave the running state. */
enum {
    PHASE_MODE_ROUND_WON = 1,
    PHASE_MODE_GAUGE_CHARGE_battle_stepMainStateRunning_8008DDC = 2,
    PHASE_MODE_CUSTOM_REQUEST = 7
};

enum {
    NO_FLOW_ADVANCE_battle_stepMainStateRunning_8008DDC = 0xFF, /* no flow-advance flag is raised */
    CUST_GAUGE_FULL_battle_stepMainStateRunning_8008DDC = 1
};

/* One frame of the running battle: update both navis' AI input, advance the
 * battle phase and timers, then decide whether to leave the running state.
 * sideOrFlagBit and stateAddress are kept up to date with what the latest check
 * looked at; the calls in between may change them, and later checks take them as input.
 * Returns the alliance from the second navi's joypad update. */
u32 step_main_state_running(Rec_step_main_state_running_state *state, u32 *sideOrFlagBit, u32 *stateAddress) {
    update_navi_ai_joypad(0);
    JoypadResult joypad = update_navi_ai_joypad(1);
    u32 alliance = joypad.alliance;
    *sideOrFlagBit = joypad.previousHeld;
    *stateAddress = joypad.buttonsOrState;

    clear_battle_paused();
    BattleFlagsResult battleFlags = set_battle_flags(1);
    *sideOrFlagBit = battleFlags.flags;
    update_phase_state_battle_updatePhaseState_800AE0C();

    ChipUseFrameStep frameStep = step_chip_use_frame_counter(*sideOrFlagBit, *stateAddress);
    *sideOrFlagBit = frameStep.advance.frame_limit;
    *stateAddress = frameStep.battle_state_address;

    BattleEndingCheck ending = check_battle_ending(*stateAddress);
    *stateAddress = ending.state_address;
    if (ending.is_ending != 0) {
        tick_time_limit_countdown();
    }

    BattlePhaseModeInfo phase = get_battle_phase_mode(*sideOrFlagBit);
    *sideOrFlagBit = phase.player_side;

    if (phase.mode == PHASE_MODE_ROUND_WON) {
        eToolkit.BattleStatePtr->RoundsWon++;
        state->unk_00 = MAIN_STATE_PHASE_STEP;
        return alliance;
    }
    if (phase.mode == PHASE_MODE_GAUGE_CHARGE_battle_stepMainStateRunning_8008DDC) {
        eToolkit.BattleStatePtr->CustGaugeChargeLevel++;
        state->unk_00 = MAIN_STATE_GAUGE_CHARGE_UP;
        return alliance;
    }
    if (phase.mode == PHASE_MODE_CUSTOM_REQUEST) {
        state->unk_00 = MAIN_STATE_CUSTOM_REQUEST;
        return alliance;
    }

    FlowAdvanceResult flow = check_flow_advance_flags(*sideOrFlagBit);
    *sideOrFlagBit = flow.FlagBit;
    *stateAddress = flow.WorkAddr;

    if (flow.Value != NO_FLOW_ADVANCE_battle_stepMainStateRunning_8008DDC) {
        state->unk_05 = flow.Value;
        pause_battle();
        state->unk_00 = MAIN_STATE_FLOW_ADVANCE;
        *stateAddress = play_beast_out_sequence();
        return alliance;
    }

    /* a full custom gauge pauses for the custom screen */
    CustGaugeReport gauge = report_cust_gauge(*stateAddress);
    *stateAddress = gauge.battleStateAddress;
    if (gauge.check.isFull == CUST_GAUGE_FULL_battle_stepMainStateRunning_8008DDC) {
        pause_battle();
        state->unk_00 = MAIN_STATE_CUSTOM_REQUEST;
    }
    return alliance;
}

/* battle_stepMainStateRunning_8008DDC(r5 = battle state block) */
Next battle_stepMainStateRunning_8008DDC(void) {
    R7 = step_main_state_running(G(Rec_step_main_state_running_state, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStateUpdate ── */
void step_defeat_sequence(u32 sequence);
TimerStepResult_sub_8008F10 timer_step_sub_8008F10(Rec_timer_step_record *record);
u32 battle_linkIntroWaitStep(LinkIntroState *obj, u32 effectArg1, u32 effectArg2, u32 effectArg3);
void wait_then_end_battle(NaviStats *step);

/* The state phase is a byte offset into the state handler table. */
enum {
    STATE_PHASE_DEFEAT_SEQUENCE = 0,
    STATE_PHASE_TIMER_STEP = 4,
    STATE_PHASE_LINK_INTRO_WAIT = 8,
    STATE_PHASE_WAIT_END_BATTLE = 12
};

/* Run this frame's update for the current battle state (defeat sequence,
 * timed step, link battle intro wait, or the wait before the battle ends).
 * The state record is also given as its address and as the views that the
 * handlers work on; the remaining values are handed on to the link intro wait.
 * Returns the mask of the saved work value that must be put back afterwards:
 * all ones after the defeat sequence, which must leave it as it was. */
u32 dispatch_battle_state_update(BattleState *battleState, LinkIntroState *stateAddress,
                                 Rec_timer_step_record *timerRecord, NaviStats *endStep, u32 introWork2,
                                 u32 *introWork3) {
    u32 stateOffset = battleState->StatePhase;
    u32 handler = off_8008E90[stateOffset / sizeof(*off_8008E90)]; /* State handler table of code addresses */

    switch (stateOffset) {
    case STATE_PHASE_DEFEAT_SEQUENCE:
        step_defeat_sequence((uintptr_t)stateAddress);
        return -1;
    case STATE_PHASE_TIMER_STEP:
        timer_step_sub_8008F10(timerRecord);
        break;
    case STATE_PHASE_LINK_INTRO_WAIT:
        /* the link intro wait also receives its own handler address */
        *introWork3 = battle_linkIntroWaitStep(stateAddress, handler, introWork2, *introWork3);
        break;
    case STATE_PHASE_WAIT_END_BATTLE:
        wait_then_end_battle(endStep);
        break;
    default: /* past the table: never happens */
        break;
    }
    return 0;
}

/* battle_dispatchStateUpdate(r5 = battle state) */
Next battle_dispatchStateUpdate(void) {
    u32 savedR4 = R4, saved_r5 = R5;
    u32 savedR6 = R6;
    u32 restoreMask = dispatch_battle_state_update(G(BattleState, R5), G(LinkIntroState, R5),
                                                   G(Rec_timer_step_record, R5), G(NaviStats, R5), R2, &R3);
    R4 ^= (R4 ^ savedR4) & restoreMask;
    R6 = savedR6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_stepDefeatSequence ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_getPhase_impl(void);
/* generated wrapper: battle_getPhase calls its typed function battle_getPhase_impl directly (C values, no guest registers) */
static inline u32 call_battle_getPhase(void) {
    return battle_getPhase_impl();
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_battle_stepDefeatSequence(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

typedef struct {
    u32 r2;
} call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepDefeatSequence;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepDefeatSequence
call_flags_clearBits_eStruct2035280_801BED6_battle_stepDefeatSequence(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepDefeatSequence){R2};
}

u32 battle_player_side(void);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_battle_stepDefeatSequence(void) {
    return battle_player_side();
}

typedef struct {
    u32 r3, r5, r6, r7, r10;
} call_battle_playerHPRegenTick_8014040_result_battle_stepDefeatSequence;
/* register form: generated wrapper: battle_playerHPRegenTick_8014040 has no typed C interface yet */
static inline call_battle_playerHPRegenTick_8014040_result_battle_stepDefeatSequence
call_battle_playerHPRegenTick_8014040_battle_stepDefeatSequence(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_playerHPRegenTick_8014040);
    return (call_battle_playerHPRegenTick_8014040_result_battle_stepDefeatSequence){R3, R5, R6, R7, R10};
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_stepDefeatSequence(void) {
    return get_battle_effects_GetBattleEffects();
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r10;
    bool v;
} call_PlayMusic_result_battle_stepDefeatSequence;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_stepDefeatSequence call_PlayMusic_battle_stepDefeatSequence(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_stepDefeatSequence){R1, R2, R3, R4, R5, R6, R7, R10, OVERFLOW_FLAG()};
}

/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline void call_battle_dispatchKindEffect_801E792_battle_stepDefeatSequence(u32 r0, u32 r1, u32 r2, u32 r3,
                                                                                    u32 r4,
                                                                                    Rec_winner_countdown_obj *r5,
                                                                                    u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_stepDefeatSequence(void) {
    return check_cross_net_battle_ready(false).status;
}

void step_defeat_sequence(u32 sequence) {
    if (LD8(sequence + 3) == 0) {
        u32 phase = call_battle_getPhase();
        call_dispatch_801DACC_battle_stepDefeatSequence(0x4C43);
        call_flags_clearBits_eStruct2035280_801BED6_battle_stepDefeatSequence(0x4C43);
        call_battle_playerHPRegenTick_8014040_battle_stepDefeatSequence(
            call_battle_getStateByte0d_800A7E2_battle_stepDefeatSequence());

        /* Record the player's side as the loser. */
        BattleState *battle = eToolkit.BattleStatePtr;
        battle->LoserSide = battle->PlayerSide;
        ST8(sequence + 3, 4);

        /* Select the defeat music and countdown duration. */
        bool shortSequence = (call_GetBattleEffects_battle_stepDefeatSequence() & 2) != 0;
        u32 duration = shortSequence ? 0x41 : 0x66;
        u32 song = shortSequence ? 0x19 : 0x1F;
        if (phase == 1) {
            song = 0x24;
        }

        call_PlayMusic_result_battle_stepDefeatSequence music = call_PlayMusic_battle_stepDefeatSequence(song, song);
        ST16(sequence + 8, duration);
        call_battle_dispatchKindEffect_801E792_battle_stepDefeatSequence(
            0x14, 2, music.r2, music.r3, duration, G(Rec_winner_countdown_obj, sequence), phase, music.r7);
    }

    /* Keep counting down while waiting for the network battle. */
    ST16(sequence + 8, LD16(sequence + 8) - 1);
    if (call_comm_checkCrossNetBattleReady_801E754_battle_stepDefeatSequence() == 0 && (s32)LDS16(sequence + 8) <= 0) {
        ST16(sequence + 2, 0x0C);
    }
}

Next battle_stepDefeatSequence(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    step_defeat_sequence(R5);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_wait30FramesThenSetState8_8008F10 ── */
/* Frame countdown for a timer record: the first call arms the timer, each call
 * counts it down by one, and once it runs out the record is switched to the
 * next state. */
enum {
    TIMER_ARM_FRAMES = 30,  /* length of the wait */
    TIMER_PHASE_ACTIVE = 4, /* phase: timer armed */
    TIMER_EXPIRED_STATE = 8 /* state written when the wait ends */
};

TimerStepResult_sub_8008F10 timer_step_sub_8008F10(Rec_timer_step_record *record) {
    /* First entry: arm the countdown. */
    if (record->unk_03 == 0) {
        record->unk_08 = TIMER_ARM_FRAMES;
        record->unk_03 = TIMER_PHASE_ACTIVE;
    }

    /* Count down one frame. */
    u32 before = record->unk_08;
    u32 after = before - 1;
    record->unk_08 = after;

    /* Still running: the flags are those of the decrement. */
    if ((s32)after > 0) {
        return (TimerStepResult_sub_8008F10){after, before, 1};
    }

    /* Expired: switch state. */
    record->unk_02 = TIMER_EXPIRED_STATE;
    if (before >= 1) {
        return (TimerStepResult_sub_8008F10){TIMER_EXPIRED_STATE, 1, 0}; /* 1 - 0: C set */
    }
    return (TimerStepResult_sub_8008F10){TIMER_EXPIRED_STATE, 0, -1}; /* 0 - (-1): C clear */
}

Next battle_wait30FramesThenSetState8_8008F10(void) {
    TimerStepResult_sub_8008F10 res = timer_step_sub_8008F10(G(Rec_timer_step_record, R5));
    RETURN_TO_CALLER();
}

/* ── battle_linkBattleIntroWaitUpdate ── */
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);

enum {
    LINK_INTRO_EFFECT_KIND = 0x58, /* battle effect started on entering the wait */
    LINK_INTRO_INITIALIZED = 4,    /* phase init flag once the effect has been requested */
    PHASE_AFTER_LINK_WAIT = 0xC    /* phase entered once the link battle is ready */
};

/* layout as this function uses it */
typedef struct {
    u8 pad_00[2]; /* 0x00 */
    union {
        u16 PhaseAndInitFlag; /* 0x02 */
        struct {
            u8 Phase;         /* 0x02 */
            u8 PhaseInitFlag; /* 0x03 */
        };
    };
    u8 pad_04[4]; /* 0x04 */
    u16 Timer;    /* 0x08 */
} LinkIntroWaitRecord;

/* Link-battle intro wait step. On first entry, start the intro effect, clear the timer and mark
 * the phase initialized. Then advance the phase once the cross-network battle is ready.
 * Returns the last effect argument, or what the effect dispatch left in its place. */
static u32 link_intro_wait(LinkIntroWaitRecord *wait, u32 effectArg1, u32 effectArg2, u32 effectArg3) {
    if (wait->PhaseInitFlag == 0) {
        KindEffectResult effect =
            dispatch_kind_effect(LINK_INTRO_EFFECT_KIND, effectArg1, effectArg2, effectArg3, false);
        effectArg3 = effect.effect_arg3;
        wait->Timer = 0;
        wait->PhaseInitFlag = LINK_INTRO_INITIALIZED;
    }

    /* Status 0: the link battle is ready, so move on (this also clears the init flag). */
    if (check_cross_net_battle_ready(false).status == 0) {
        wait->PhaseAndInitFlag = PHASE_AFTER_LINK_WAIT;
    }

    return effectArg3;
}

u32 battle_linkIntroWaitStep(LinkIntroState *obj, u32 effectArg1, u32 effectArg2, u32 effectArg3) {
    return link_intro_wait((LinkIntroWaitRecord *)obj, effectArg1, effectArg2, effectArg3);
}

/* Returns the value the effect dispatch leaves behind in R3. */
Next battle_linkBattleIntroWaitUpdate(void) {
    u32 object = R5, saved6 = R6, saved7 = R7;
    R3 = link_intro_wait(G(LinkIntroWaitRecord, object), R1, R2, R3);
    R5 = object;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_waitFramesThenEndBattle_8008F52 ── */
u32 store_ow_player_object_end_unk02(u8 value);

enum {
    END_WAIT_FRAMES = 30,
    END_WAIT_STARTED = 4,
};

/* Countdown of the battle end step, in a gap of NaviStats; layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u16 Timer;
} BattleEndCountdown;

/* Battle-end delay: wait 30 frames (counting the first call), then flag this step
 * as done and move the game state's battle end sub-state to 1.
 * The step keeps its phase in the Charge byte and its done flag in the BButton byte. */
void wait_then_end_battle(NaviStats *step) {
    BattleEndCountdown *countdown = (BattleEndCountdown *)step;

    /* first call: start the countdown */
    if (step->Charge == 0) {
        countdown->Timer = END_WAIT_FRAMES;
        step->Charge = END_WAIT_STARTED;
    }

    s32 frames_left = countdown->Timer - 1;
    countdown->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }

    step->BButton = 1;
    eToolkit.GameStatePtr->BattleEndSubState = 1;
    store_ow_player_object_end_unk02(0);
}

/* battle_waitFramesThenEndBattle_8008F52(r5 = battle end step state) */
Next battle_waitFramesThenEndBattle_8008F52(void) {
    wait_then_end_battle(G(NaviStats, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepLoseSequence ── */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_stepLoseSequence(void) {
    return get_battle_effects_GetBattleEffects();
}

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_stepLoseSequence(void) {
    return check_cross_net_battle_ready(false).status;
}

u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk02_battle_stepLoseSequence(u32 value) {
    store_ow_player_object_end_unk02((u8)value);
}

enum {
    /* The screen updates run on the first frame, and cleared afterwards. */
    LOSE_SEQUENCE_FLAGS = 0x4C43,

    /* Battle effect bits. */
    EFFECT_SHORT_LOSE_SEQUENCE = 2,
    EFFECT_PLAY_LOSS_JINGLE = 8,

    /* Flips a battle side to the opposing one. */
    SIDE_FLIP = 1,

    /* Length of the lose sequence. */
    LOSE_FRAMES = 0x66,
    SHORT_LOSE_FRAMES = 0x41,

    /* The sub-effect started for a defeat. */
    LOSE_EFFECT_KIND = 0x18,
    LOSE_EFFECT_ARG = 2,

    PHASE_COUNTING_DOWN = 4,
    STATE_SEQUENCE_DONE = 2,
    BATTLE_END_SUBSTATE_AFTER_LOSS = 2
};

/* First frame of the lose sequence: mark the loser, play the loss jingle if the
 * battle effect asks for it, set the countdown and start the defeat effect. */
static LoseStepResult begin_lose_sequence(Rec_winner_countdown_obj *state, u32 effect_param, bool entry_overflow) {
    run_update_handlers_dispatch_801DACC(LOSE_SEQUENCE_FLAGS, entry_overflow);
    FlagsClearResult cleared = flags_clear_bits_eStruct2035280(LOSE_SEQUENCE_FLAGS);

    /* The loser is the side opposite the player. */
    BattleState *battle_state = eToolkit.BattleStatePtr;
    battle_state->LoserSide = battle_state->PlayerSide ^ SIDE_FLIP;

    u32 effect_data = SIDE_FLIP;
    if (call_GetBattleEffects_battle_stepLoseSequence() & EFFECT_PLAY_LOSS_JINGLE) {
        play_music_result music =
            play_music_PlayMusic(SONG_LOSER, effect_data, cleared.struct_addr, effect_data, effect_param);
        effect_data = music.preserved_2;
        effect_param = music.preserved_3;
    }

    u32 effects = call_GetBattleEffects_battle_stepLoseSequence();
    state->unk_08 = (effects & EFFECT_SHORT_LOSE_SEQUENCE) ? SHORT_LOSE_FRAMES : LOSE_FRAMES;

    KindEffectResult effect =
        dispatch_kind_effect(LOSE_EFFECT_KIND, LOSE_EFFECT_ARG, effect_data, effect_param, entry_overflow);
    /* The sequence's phase byte, at the offset of the Charge member. */
    ((NaviStats *)state)->Charge = PHASE_COUNTING_DOWN;

    return (LoseStepResult){effect.effect_arg2, effect.effect_arg3};
}

/* One step of the lose sequence. */
LoseStepResult battle_lose_step(Rec_winner_countdown_obj *state, u32 effect_data, u32 effect_param,
                                bool entry_overflow) {
    LoseStepResult result = {effect_data, effect_param};
    /* The phase byte is 0 until the first frame has run. */
    if (((NaviStats *)state)->Charge == 0) {
        result = begin_lose_sequence(state, effect_param, entry_overflow);
    }

    /* Count the timer down. */
    state->unk_08--;

    /* Wait while the cross-net battle is not ready, then wait for the timer to run out. */
    if (call_comm_checkCrossNetBattleReady_801E754_battle_stepLoseSequence() != 0) {
        return result;
    }
    if ((s16)state->unk_08 > 0) {
        return result;
    }

    /* Lose sequence done (state byte, at the offset of the BButton member):
     * hand off to the battle-end substate. */
    ((NaviStats *)state)->BButton = STATE_SEQUENCE_DONE;
    eToolkit.GameStatePtr->BattleEndSubState = BATTLE_END_SUBSTATE_AFTER_LOSS;
    call_eStruct200A008_setUnk02_battle_stepLoseSequence(1);
    return result;
}

/* battle_stepLoseSequence: r5 = sequence state. */
Next battle_stepLoseSequence(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    LoseStepResult result = battle_lose_step(G(Rec_winner_countdown_obj, R5), R2, R3, OVERFLOW_FLAG());
    R2 = result.effect_data;
    R3 = result.effect_param;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_stepEndFadeWait ── */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
u32 get_battle_effects_GetBattleEffects(void);
CustChargeCompare compare_phase_to_cust_charge(void);

enum {
    BATTLE_END_FADE_UPDATES = 0x4C43,  /* screen updates run, then cleared, when the fade begins */
    BATTLE_END_FADE_EFFECT = 0x1C,     /* kind effect started when the fade begins */
    BATTLE_END_FADE_FRAMES = 0x66,     /* fade timer value when the fade begins */
    FADE_STARTED = 4,                  /* marks the fade as already begun */
    BATTLE_EFFECT_CUST_PHASES = 0x400, /* battle effect that enables the custom-charge test */
    PHASE_COMPARE_EVEN = 0,
    PHASE_COMPARE_AHEAD = 1,
    PHASE_COMPARE_SPECIAL = 2,
    NEXT_STATE_PHASE_AHEAD = 8,
    NEXT_STATE_PHASE_OTHER = 0xC,
    BATTLE_END_SUBSTATE_DONE = 3 /* battle-end sub-state written on exit */
};

/* Battle end, fade wait step: start the fade once, count its timer down, wait for
 * the link partner, then advance the battle-end sequence. Returns the step's status.
 * The other outputs are values the step leaves behind for its caller; each is only
 * written on the paths that produce it. handler_value is read after the screen
 * update handlers have run: what they leave there is passed on to the fade effect. */
u32 battle_end_fade_wait(BattleEndStepRecord *record, u32 *work_value, u32 *work_count, const u32 *handler_value,
                         u32 *kept_effect_arg, KindEffectResult *effect, bool entry_overflow) {
    /* First entry only: start the fade. */
    if (record->FadeStarted == 0) {
        DispatchResult_dispatch_801DACC fade =
            run_update_handlers_dispatch_801DACC(BATTLE_END_FADE_UPDATES, entry_overflow);
        FlagsClearResult cleared = flags_clear_bits_eStruct2035280(BATTLE_END_FADE_UPDATES);
        u32 seed = fade.overflow_seed;
        u32 addend = seed & 1;
        bool fade_overflow = ((~(seed ^ addend) & (seed ^ (seed + addend))) >> 31) != 0;
        u32 effect_arg;

        record->FadeTimer = BATTLE_END_FADE_FRAMES;
        record->FadeStarted = FADE_STARTED;

        *work_value = cleared.struct_addr;
        *work_count = cleared.new_flags;
        effect_arg = *handler_value;
        *effect = dispatch_kind_effect(BATTLE_END_FADE_EFFECT, cleared.struct_addr, cleared.new_flags, effect_arg,
                                       fade_overflow);
        *kept_effect_arg = effect_arg;
    }

    /* Count the fade timer down by one each step. */
    record->FadeTimer--;

    /* Wait while the cross-network battle is not ready. The timer decrement
     * above never overflows, so the check starts with overflow clear. */
    CrossNetCheck net = check_cross_net_battle_ready(false);
    if (net.status != 0) {
        return net.status;
    }

    /* The original also returns here if the timer is negative, which a
     * zero-extended halfword never is. */

    /* With the custom-charge effect active, the comparison may pick another state. */
    u32 effects = get_battle_effects_GetBattleEffects();
    if ((effects & BATTLE_EFFECT_CUST_PHASES) != 0) {
        CustChargeCompare phase = compare_phase_to_cust_charge();

        *work_value = phase.cust_charge;
        *work_count = phase.event_count;
        if (phase.result != PHASE_COMPARE_EVEN && phase.result != PHASE_COMPARE_SPECIAL) {
            if (phase.result == PHASE_COMPARE_AHEAD) {
                record->NextState = NEXT_STATE_PHASE_AHEAD;
                return NEXT_STATE_PHASE_AHEAD;
            }
            record->NextState = NEXT_STATE_PHASE_OTHER;
            return NEXT_STATE_PHASE_OTHER;
        }
    }

    /* Finish: set the battle-end sub-state in both records. */
    record->SubState = BATTLE_END_SUBSTATE_DONE;
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->BattleEndSubState = BATTLE_END_SUBSTATE_DONE;
    *work_value = (uintptr_t)game_state;
    return BATTLE_END_SUBSTATE_DONE;
}

Next battle_stepEndFadeWait(void) {
    u32 record = R5, saved6 = R6, saved7 = R7;
    KindEffectResult effect = {.effect_arg3 = R3};
    u32 status = battle_end_fade_wait(G(BattleEndStepRecord, record), &R1, &R2, &R3, &R4, &effect, OVERFLOW_FLAG());
    R3 = effect.effect_arg3;
    R5 = record, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchMainStateHandler_8009058 ── */
/* Byte offsets into the main-state handler table, as stored in the battle state. */
enum {
    MAIN_STATE_SETUP = 0,          /* start the opening effect and wait for the cross-net */
    MAIN_STATE_DELAY = 4,          /* wait a fixed number of frames */
    MAIN_STATE_WAIT_CROSS_NET = 8, /* launch an effect and wait for the linked battle */
    MAIN_STATE_END_BATTLE = 0xC    /* count down, then end the battle */
};

void setup_and_wait_cross_net(Rec_setup_and_wait_cross_net_state *state);
u32 step_phase_timer(Rec_step_phase_timer_obj *obj);
void step_wait_cross_net_ready(u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleStepState *obj, u32 arg6, u32 arg7);
BattleEndTimerResult tick_battle_end_timer(Rec_battle_timer_tick_battle *battle, u32 passed_address);

/* Run this frame's handler for the battle's current main state. The extra values are
 * handed on unchanged to the cross-net wait step. */
void dispatch_battle_main_state(Rec_dispatch_battle_main_state_battle_state *battle_state,
                                BattleStepState *battle_state_address, u32 wait_arg2, u32 wait_arg3, u32 wait_arg4,
                                u32 wait_arg6, u32 wait_arg7) {
    u32 state_offset = battle_state->unk_02;
    u32 handler = off_800906C[state_offset / sizeof(*off_800906C)];

    switch (state_offset) {
    case MAIN_STATE_SETUP:
        setup_and_wait_cross_net((Rec_setup_and_wait_cross_net_state *)battle_state);
        break;
    case MAIN_STATE_DELAY:
        step_phase_timer((Rec_step_phase_timer_obj *)battle_state);
        break;
    case MAIN_STATE_WAIT_CROSS_NET:
        /* the step also receives its own code address */
        step_wait_cross_net_ready(handler, wait_arg2, wait_arg3, wait_arg4, battle_state_address, wait_arg6, wait_arg7);
        break;
    case MAIN_STATE_END_BATTLE:
        tick_battle_end_timer((Rec_battle_timer_tick_battle *)battle_state, handler);
        break;
    default:
        break; /* past the end of the table: not a valid state */
    }
}

/* battle_dispatchMainStateHandler_8009058(r5 = battle state) */
Next battle_dispatchMainStateHandler_8009058(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_battle_main_state(G(Rec_dispatch_battle_main_state_battle_state, R5), G(BattleStepState, R5), R2, R3, R4,
                               R6, R7);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_startEffect54ThenWaitCrossNetCheckZero_800907C ── */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_sub_800907C(void) {
    return check_cross_net_battle_ready(false).status;
}

enum {
    SETUP_FLAGS = 0x4C43, /* screen updates to run, then to clear */
    SETUP_EFFECT_KIND = 0x54,
    SEQ_STEP_SETUP_DONE = 4, /* step byte once the one-time setup has run */
    SEQ_CROSS_NET_PASSED = 4 /* halfword at offset 2 once the cross-net check returns 0 */
};

/* Values the setup leaves behind for the code that follows. */
typedef struct {
    u32 flags_word;   /* flags word after the setup */
    u32 effect_value; /* passed to the effect start, replaced by what it leaves */
} CrossNetSetupValues;

/* On the first pass, run the one-time setup (screen updates, clear their flags, start effect 0x54).
 * Then, on every pass, advance once the cross-net check returns 0. */
static CrossNetSetupValues start_effect_then_check_cross_net(Rec_setup_and_wait_cross_net_state *state,
                                                             CrossNetSetupValues values) {
    if (state->unk_03 == 0) {
        DispatchResult_dispatch_801DACC dispatched = run_update_handlers_dispatch_801DACC(SETUP_FLAGS, false);
        FlagsClearResult cleared = flags_clear_bits_eStruct2035280(SETUP_FLAGS);

        /* The effect takes its arguments from what the two calls above left behind. */
        KindEffectResult effect = dispatch_kind_effect(SETUP_EFFECT_KIND, cleared.struct_addr, cleared.new_flags,
                                                       values.effect_value, dispatched.overflow_seed == INT32_MAX);
        values.flags_word = effect.effect_arg2;
        values.effect_value = effect.effect_arg3;

        state->unk_08 = 0;
        state->unk_03 = SEQ_STEP_SETUP_DONE;
    }

    if (call_comm_checkCrossNetBattleReady_801E754_sub_800907C() == 0) {
        state->unk_02 = SEQ_CROSS_NET_PASSED;
    }

    return values;
}

void setup_and_wait_cross_net(Rec_setup_and_wait_cross_net_state *state) {
    start_effect_then_check_cross_net(state, (CrossNetSetupValues){0, 0});
}

Next battle_startEffect54ThenWaitCrossNetCheckZero_800907C(void) {
    u32 object = R5, saved6 = R6, saved7 = R7;
    CrossNetSetupValues values =
        start_effect_then_check_cross_net(G(Rec_setup_and_wait_cross_net_state, object), (CrossNetSetupValues){R2, R3});
    R2 = values.flags_word;
    R3 = values.effect_value;
    R5 = object, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_waitThirtyFramesThenSetState8_80090AC ── */
/* Timer offsets within the object at r5 (names are descriptive, not from the original source). */
#define TIMER_START_FRAMES  30 /* 0x1E */
#define TIMER_PHASE_RUNNING 4
#define TIMER_NEXT_EXPIRED  8

/* Result of one timer step. */

/* Advance the phase timer of the object at obj. If the phase byte is 0, start a
 * 30-frame countdown and switch to the running phase. Count the timer down by one;
 * once it has run out, set the next-state halfword to 8. */
u32 step_phase_timer(Rec_step_phase_timer_obj *obj) {
    u32 step;

    if (obj->unk_03 == 0) {
        obj->unk_08 = TIMER_START_FRAMES;
        obj->unk_03 = TIMER_PHASE_RUNNING;
    }

    step = obj->unk_08;
    u32 remaining = step - 1;
    obj->unk_08 = remaining;

    /* Signed "greater than zero" on the 32-bit result: keep going while it is positive. */
    if ((s32)remaining <= 0) {
        obj->unk_02 = TIMER_NEXT_EXPIRED;
        remaining = TIMER_NEXT_EXPIRED;
    }

    return step;
}

Next battle_waitThirtyFramesThenSetState8_80090AC(void) {
    u32 step = step_phase_timer(G(Rec_step_phase_timer_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepKindEffectWaitCrossNetReady ── */
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_battle_stepKindEffectWaitCrossNetReady(void) {
    return check_cross_net_battle_ready(false).status;
}

/* Battle step object, layout as this function uses it. The sub-phase byte is the high byte of the state halfword. */
typedef struct {
    u8 pad_00[2];
    union {
        u16 State;
        struct {
            u8 unk_02;
            u8 SubPhase;
        };
    };
    u8 pad_04[4];
    u16 Timer;
} WaitStepRecord;

enum {
    KIND_EFFECT_WAIT = 0x1C,     /* effect kind played while waiting for the link */
    SUBPHASE_START = 0,          /* the kind effect has not been started yet */
    SUBPHASE_EFFECT_RUNNING = 4, /* the kind effect has been started */
    LINK_READY = 0,              /* link check status once the partner is ready */
    STATE_NET_READY = 0xC        /* battle state entered when the link is ready */
};

/* Start the wait effect on the first visit, then advance the step once the cross-network link is ready.
 * Returns the effect value: the one the kind effect leaves if it was started now, else the one passed in. */
static u32 wait_for_cross_net_link(u32 effect_source, u32 effect_param, u32 effect_value, BattleStepState *obj) {
    WaitStepRecord *step = (WaitStepRecord *)obj;

    if (step->SubPhase == SUBPHASE_START) {
        effect_value =
            dispatch_kind_effect(KIND_EFFECT_WAIT, effect_source, effect_param, effect_value, false).effect_arg3;
        step->Timer = 0;
        step->SubPhase = SUBPHASE_EFFECT_RUNNING;
    }

    if (call_comm_checkCrossNetBattleReady_801E754_battle_stepKindEffectWaitCrossNetReady() == LINK_READY) {
        step->State = STATE_NET_READY;
    }
    return effect_value;
}

/* Kind-effect step that waits for the cross-network battle link. */
void step_wait_cross_net_ready(u32 effect_source, u32 effect_param, u32 effect_value, u32 handler_data,
                               BattleStepState *obj, u32 handler_mask, u32 handler_flag) {
    wait_for_cross_net_link(effect_source, effect_param, effect_value, obj);
}

/* battle_stepKindEffectWaitCrossNetReady: r1-r3 (kind effect values), r5 (step object) in; r3 out; r5-r7 kept. */
Next battle_stepKindEffectWaitCrossNetReady(void) {
    u32 object = R5, saved_mask = R6, saved_flag = R7;
    R3 = wait_for_cross_net_link(R1, R2, R3, G(BattleStepState, R5));
    R5 = object;
    R6 = saved_mask;
    R7 = saved_flag;
    RETURN_TO_CALLER();
}

/* ── battle_timerToEndBattle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_setUnk02_battle_timerToEndBattle(u32 value) {
    return store_ow_player_object_end_unk02((u8)value);
}

/* battle_timerToEndBattle: 080090EE-08009118 THUMB, bn6f asm00_1.s:13761
 *
 * Counts down the battle-end timer stored in the battle object.
 * On the first tick the timer is armed at 30 frames and the object's phase byte
 * is set to "counting". Each call decrements the 16-bit timer. When it runs out,
 * the phase byte and the game state's battle-end sub-state are advanced, and
 * eStruct200A008_setUnk02 is called with 1.
 */

enum {
    BATTLE_END_DELAY_FRAMES = 30,
    END_TIMER_PHASE_COUNTING = 4,
    END_TIMER_PHASE_EXPIRED = 7,
    BATTLE_END_SUB_STATE_FINISH = 7
};

BattleEndTimerResult tick_battle_end_timer(Rec_battle_timer_tick_battle *battle, u32 passed_address) {
    BattleEndTimerResult result;
    result.player_struct_address = passed_address;

    /* Arm the timer on the first tick (phase byte was 0). */
    if (battle->unk_03 == 0) {
        battle->unk_08 = BATTLE_END_DELAY_FRAMES;
        battle->unk_03 = END_TIMER_PHASE_COUNTING;
    }

    /* Count down the 16-bit timer. */
    u16 timer = battle->unk_08;
    s32 remaining = timer - 1;
    battle->unk_08 = remaining;
    result.timer_before = timer;
    result.value = remaining;

    /* Still running: nothing more to do. */
    if (remaining > 0) {
        return result;
    }

    /* Timer expired: move to the end-of-battle phase. */
    battle->unk_04 = END_TIMER_PHASE_EXPIRED;
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->BattleEndSubState = BATTLE_END_SUB_STATE_FINISH;

    /* Flag the overworld player struct; the 1 passed to it is also the result. */
    result.value = 1;
    result.player_struct_address = call_eStruct200A008_setUnk02_battle_timerToEndBattle(1);
    return result;
}

Next battle_timerToEndBattle(void) {
    BattleEndTimerResult res = tick_battle_end_timer(G(Rec_battle_timer_tick_battle, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_recordFlagTriggerSoundAndRedraw_8009118 ── */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_battle_recordFlagTriggerSoundAndRedraw_8009118(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

RecordFlagRead read_record_flag(u32 index);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* battle_recordFlagTriggerSoundAndRedraw_8009118: 08009118-08009140 THUMB. If the record flag at
 * [record+5] is set, play sound 0x9F, mark the record as triggered (state 4), and redraw via
 * dispatch_801DACC(0x200). */

enum {
    SFX_RECORD_FLAG_TRIGGER = 0x9F,
    RECORD_STATE_TRIGGERED = 4,
    REDRAW_FLAGS = 0x200,
    TRIGGER_FLAG_MASK = 8, /* bit 3 of the record's flag halfword */
};

/* The flag test's mask and record entry address are handed to the caller before the redraw,
 * which may replace them. */
void trigger_record_flag_redraw(Rec_trigger_record_flag_redraw_record *record, u32 *flag_mask, u32 *entry_address) {
    RecordFlagRead flag = read_record_flag(record->unk_05);
    *flag_mask = TRIGGER_FLAG_MASK;
    *entry_address = (uintptr_t)flag.entry;

    if (flag.bit3_set == 0) {
        return;
    }

    play_sound_effect(SFX_RECORD_FLAG_TRIGGER, TRIGGER_FLAG_MASK);
    record->unk_00 = RECORD_STATE_TRIGGERED;

    call_dispatch_801DACC_battle_recordFlagTriggerSoundAndRedraw_8009118(REDRAW_FLAGS);
}

Next battle_recordFlagTriggerSoundAndRedraw_8009118(void) {
    trigger_record_flag_redraw(G(Rec_trigger_record_flag_redraw_record, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_clearWorkBlock_8009140 ── */
void zero_fill_by_word(u32 dest, u32 size);

/* Size in bytes of the work block at dword_203CA70. */
enum { BLOCK_203CA70_SIZE = 0xC };

/* Reset the 12-byte work block at dword_203CA70 to all zeroes. */
void clear_block_203CA70_sub_8009140(void) {
    zero_fill_by_word(A_dword_203CA70, BLOCK_203CA70_SIZE);
}

/* battle_clearWorkBlock_8009140(): leaves the block's address and size in r0/r1 and the flags
 * as ZeroFillByWord sets them. */
Next battle_clearWorkBlock_8009140(void) {
    clear_block_203CA70_sub_8009140();
    R0 = A_dword_203CA70;
    R1 = BLOCK_203CA70_SIZE;
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}
