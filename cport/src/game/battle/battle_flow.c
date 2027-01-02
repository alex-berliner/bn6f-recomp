/*
 * battle/battle_flow.c
 * The main battle routine and its phase state machines, shared by the battle modes.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_main_8007800 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_updateCustomGauge_801FE6C_result;
/* register form: generated wrapper: battle_updateCustomGauge_801FE6C has no typed C interface yet */
static inline call_battle_updateCustomGauge_801FE6C_result call_battle_updateCustomGauge_801FE6C(u32 r5, u32 r8, u32 r9,
                                                                                                 u32 r11, u32 r12) {
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_updateCustomGauge_801FE6C);
    return (call_battle_updateCustomGauge_801FE6C_result){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: battleObject_checkTerminateFlagAndDispatch_8020140 has no typed C interface yet */
static inline void call_battleObject_checkTerminateFlagAndDispatch_8020140(u32 r4, u32 r5, u32 r6, u32 r8, u32 r9,
                                                                           u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battleObject_checkTerminateFlagAndDispatch_8020140);
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_main_8007800(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct {
    u32 r0, r1;
} call_battle_getStateByteNibbles_800A832_result_battle_main_8007800;
/* register form: generated wrapper: battle_getStateByteNibbles_800A832 has no typed C interface yet */
static inline call_battle_getStateByteNibbles_800A832_result_battle_main_8007800
call_battle_getStateByteNibbles_800A832_battle_main_8007800(void) {
    GUEST_CALL(battle_getStateByteNibbles_800A832);
    return (call_battle_getStateByteNibbles_800A832_result_battle_main_8007800){R0, R1};
}

/* battle_main_8007800: per-frame battle dispatcher.
 * Runs two pre-frame hooks, dispatches to the active battle-state handler
 * via a jump table (indexed by a byte stored at offset 0 of the BattleState),
 * then performs post-state bookkeeping: increment frame counter, query
 * battle effects, extract state-byte nibbles.
 *
 * Preserved: r4, r5 (saved/restored via push/pop in original).
 * Flags on return: N,Z from TST(R0,R0); C=0; V=0. */

/* Call a battle-state handler through its jump table address (self in r5).
 * Returns r5 as the handler leaves it, which the bookkeeping afterwards uses. */
static u32 run_state_handler(
    u32 stateByte, u32 handler,
    u32 battleState) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = stateByte;
    R1 = handler;
    R5 = battleState;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
BattleMainResult battle_main(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12, u32 entry_r2, u32 entry_r4, u32 entry_r6,
                             u32 entry_r7) {
    u32 kept_r4 = R4;
    /* the guest calls below take these registers from here */
    R2 = entry_r2;
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    BattleMainResult result;

    /* Pre-frame global state updates */
    call_battle_updateCustomGauge_801FE6C_result gauge = call_battle_updateCustomGauge_801FE6C(r5, r8, r9, r11, r12);
    call_battleObject_checkTerminateFlagAndDispatch_8020140(gauge.r4, gauge.r5, gauge.r6, gauge.r8, gauge.r9, gauge.r11,
                                                            gauge.r12);

    /* Fetch BattleState pointer from Toolkit */
    BattleState *battleState = eToolkit.BattleStatePtr;

    /* Dispatch to the handler selected by the state-byte jump table.
     * The byte at offset 0 is used directly as a table byte-offset
     * (entries at 0x00, 0x04, 0x08, 0x0C, 0x10, 0x14). */
    u32 stateByte = battleState->StateIndex;
    battleState = G(BattleState, run_state_handler(stateByte, JumpTable8007838[stateByte / sizeof(*JumpTable8007838)],
                                                   (uintptr_t)battleState));

    /* Increment the per-frame battle counter */
    battleState->FrameCounter = battleState->FrameCounter + 1;

    /* Query how many battle effects are currently active */
    result.effectsCount = call_GetBattleEffects_battle_main_8007800();

    /* Get low byte and upper nibble of the current state byte */
    call_battle_getStateByteNibbles_800A832_result_battle_main_8007800 nibbles =
        call_battle_getStateByteNibbles_800A832_battle_main_8007800();
    result.nibbleLo = nibbles.r0;
    result.nibbleHi = nibbles.r1;

    /* Raw state byte at offset 0x0A */
    result.pauseFlag = battleState->PauseFlag;
    BattleMainResult closed_result = result;
    R4 = kept_r4;
    return closed_result;
}

Next battle_main_8007800(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    BattleMainResult result = battle_main(R5, R8, R9, R11, R12, R2, R4, R6, R7);
    /* Rearrange for caller: R2 = nibble_hi, R1 = nibble_lo,
     * R0 = raw state byte at offset 0x0A, R3 = effects count */
    R0 = result.pauseFlag, R1 = result.nibbleLo;
    R2 = result.nibbleHi, R3 = result.effectsCount;
    /* N, Z from R0 (TST R0, R0); C and V cleared by the preceding MOV R3, R4 */
    SET_FLAGS_ADD(R0, 0);
    /* Restore preserved registers */
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_finishBattle_8007850 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_eStruct203F7D8_unk01(void);
/* generated wrapper: eStruct203F7D8_getUnk01 calls its typed function get_eStruct203F7D8_unk01 directly (C values, no guest registers) */
static inline u32 call_eStruct203F7D8_getUnk01(void) {
    return get_eStruct203F7D8_unk01();
}

typedef struct {
    u32 r0, r1;
} call_eStruct200BC30_getJumpOffset00_result_battle_finishBattle_8007850;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_battle_finishBattle_8007850
call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_battle_finishBattle_8007850){R0, R1};
}

typedef struct {
    u32 r2, r3, r4, r5;
    bool c, v;
} call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_finishBattle_8007850;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_finishBattle_8007850
call_link_resetHardwareAndClearLinkBuffers_81440D8_battle_finishBattle_8007850(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_finishBattle_8007850){
        R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: battle_clearSubstateFlag_801FE64 has no typed C interface yet */
static inline void call_sub_801FE64_battle_finishBattle_8007850(void) {
    GUEST_CALL(battle_clearSubstateFlag_801FE64);
}

/* register form: generated wrapper: eStruct200BC30_getRef has no typed C interface yet */
static inline Rec_eStruct200BC30 *call_eStruct200BC30_getRef(void) {
    GUEST_CALL(eStruct200BC30_getRef);
    return G(Rec_eStruct200BC30, R0);
}

/* register form: generated wrapper: eStruct200FE00_setUnk04To15h has no typed C interface yet */
static inline void call_eStruct200FE00_setUnk04To15h(void) {
    GUEST_CALL(eStruct200FE00_setUnk04To15h);
}

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840(u32 battle_result) {
    store_battle_result(battle_result);
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_finishBattle_8007850(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
}

/* register form: generated wrapper: eStruct2038160_getBattleTerminate01 has no typed C interface yet */
static inline u32 call_eStruct2038160_getBattleTerminate01(void) {
    GUEST_CALL(eStruct2038160_getBattleTerminate01);
    return R0;
}

/* register form: generated wrapper: eStruct200BC30_dispatchStateHandler_801FEEE has no typed C interface yet */
static inline void call_eStruct200BC30_dispatchStateHandler_801FEEE(u32 r0) {
    R0 = r0;
    R4 = r0; /* the original has the step in r4 too */
    GUEST_CALL(eStruct200BC30_dispatchStateHandler_801FEEE);
}

/* battle_finishBattle_8007850: 08007850-0800794C THUMB, bn6f asm00_1.s:10032 */

/* Calls the battle phase handler at off_8007940[Index_01]. The original enters it with
 * R0 = index, R1 = handler, R4 = 0, and restores the entry R4 on return (pop {r4,pc}). */
static void call_phase_handler_battle_finishBattle_8007850(u32 handler, u32 index) {
    u32 saved_r4 = R4; /* register form: the handler runs with R4 = 0, then R4 is restored */
    R0 = index;
    R1 = handler;
    R4 = 0;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
}

/* Runs the handler selected by BattleState.Index_01. */
static void run_selected_phase(BattleState *battle_state) {
    u32 index = battle_state->PhaseIndex;
    u32 handler = off_8007940[index / sizeof(*off_8007940)];
    call_phase_handler_battle_finishBattle_8007850(handler, index);
}

/* Sets the next battle state and clears the phase/init flag. */
static void begin_finish_transition(BattleState *battle_state, u32 set_two_structs_arg) {
    call_setTwoStructs_800A840(set_two_structs_arg);
    battle_state->StateIndex = 8;
    battle_state->PhaseIndex = 4;
    battle_state->StatePhaseAndInitFlag = 0;
}

/* Original loc_8007862: reset the link if needed, pick the transition target,
 * then set the event flags unless the battle effects bit 3 is set. */
static void finish_battle_sequence(BattleState *battle_state) {
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0;
    if (jump_offset != 4 && jump_offset != 8) {
        call_link_resetHardwareAndClearLinkBuffers_81440D8_battle_finishBattle_8007850();
    }

    call_sub_801FE64_battle_finishBattle_8007850();

    u32 next = 5;
    jump_offset = call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0;
    if (jump_offset == 4 || jump_offset == 8) {
        u32 ref = (uintptr_t)call_eStruct200BC30_getRef();
        u32 mode = LD8(ref + 0xE);
        if (mode == 8 || mode == 2) {
            call_eStruct200FE00_setUnk04To15h();
            next = 9;
        }
    }

    begin_finish_transition(battle_state, next);

    if (call_GetBattleEffects_battle_finishBattle_8007850() & 8) {
        return;
    }

    call_SetEventFlagFromImmediate(0x17, 0x33); /* EVENT_1733 */
    call_SetEventFlagFromImmediate(0x17, 0x35); /* EVENT_1735 */
}

/* Original loc_8007918: count the low-HP alert timer; after 0xB4 ticks, end the battle with result 0xEE. */
static void low_hp_alert_tick(BattleState *battle_state) {
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0;
    if (jump_offset == 4 || jump_offset == 8) {
        return;
    }

    u32 timer = (u32)battle_state->LowHPAlertTimers + 1;
    battle_state->LowHPAlertTimers = timer;
    if (timer < 0xB4) {
        return;
    }

    eBattleResult = 0xEE;
    finish_battle_sequence(battle_state);
}

/* Original loc_80078D6: check the terminate status. If the battle is not terminating,
 * dispatch the state handler and run the phase; otherwise start the matching transition. */
static void battle_terminate_path(BattleState *battle_state, u32 unk) {
    u32 terminate = call_eStruct2038160_getBattleTerminate01();
    if (terminate == 0) {
        call_eStruct200BC30_dispatchStateHandler_801FEEE(unk);
        if ((unk & 8) != 0) {
            return;
        }
        run_selected_phase(battle_state);
        return;
    }

    u32 next = (terminate == 1) ? 9 : 10;
    begin_finish_transition(battle_state, next);
}

/* Battle finish entry: result 0xFF when unk == 4, otherwise the terminate or alert paths. */
static void battle_finish(BattleState *battle_state) {
    u32 unk = call_eStruct203F7D8_getUnk01();
    if (unk == 4) {
        eBattleResult = 0xFF;
        finish_battle_sequence(battle_state);
        return;
    }

    if (unk == 2 || (call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0 & 0xC) != 0) {
        battle_terminate_path(battle_state, unk);
    } else {
        low_hp_alert_tick(battle_state);
    }
}

Next battle_finishBattle_8007850(void) {
    u32 saved_r4 = R4;
    battle_finish(G(BattleState, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_initForMatchStart_0800794C ── */
/* Battle state index that makes the battle dispatch phase run next. */
enum { BATTLE_STATE_DISPATCH = 4 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_battle_object_linked_lists(void);
/* generated wrapper: clearBattleObjectLinkedLists_800318C calls its typed function clear_battle_object_linked_lists directly (C values, no guest registers) */
static inline void call_clearBattleObjectLinkedLists_800318C(void) {
    clear_battle_object_linked_lists();
}

void initialize_t1_battle_objects(void);
/* generated wrapper: InitializeT1BattleObjectStructs calls its typed function initialize_t1_battle_objects directly (C values, no guest registers) */
static inline void call_InitializeT1BattleObjectStructs(void) {
    initialize_t1_battle_objects();
}

void init_t3_battle_object_structs(void);
/* generated wrapper: InitializeT3BattleObjectStructs calls its typed function init_t3_battle_object_structs directly (C values, no guest registers) */
static inline void call_InitializeT3BattleObjectStructs(void) {
    init_t3_battle_object_structs();
}

void init_t4_battle_object_structs(void);
/* generated wrapper: InitializeT4BattleObjectStructs calls its typed function init_t4_battle_object_structs directly (C values, no guest registers) */
static inline void call_InitializeT4BattleObjectStructs(void) {
    init_t4_battle_object_structs();
}

void maybe_set_battle_flag_0x40(void);
/* generated wrapper: battle_setBeastLinkFlag_0802E112 calls its typed function maybe_set_battle_flag_0x40 directly (C values, no guest registers) */
static inline void call_battle_setBeastLinkFlag_0802E112(void) {
    maybe_set_battle_flag_0x40();
}

void camera_reset_to_origin(void);
/* generated wrapper: camera_resetToOrigin_8007338 calls its typed function camera_reset_to_origin directly (C values, no guest registers) */
static inline void call_camera_resetToOrigin_8007338(void) {
    camera_reset_to_origin();
}

void clear_battle_counters(void);
/* generated wrapper: clearBattleCounters_800A0C6 calls its typed function clear_battle_counters directly (C values, no guest registers) */
static inline void call_clearBattleCounters_800A0C6(void) {
    clear_battle_counters();
}

void reset_battle_buffers(void);
/* generated wrapper: resetBattleBuffers_801BE70 calls its typed function reset_battle_buffers directly (C values, no guest registers) */
static inline void call_resetBattleBuffers_801BE70(void) {
    reset_battle_buffers();
}

void copy_chatbox_blocks(void);

/* Reset the battle subsystems for a match start, then set the battle state
 * index so the battle dispatch phase runs next. */
void battle_initForMatchStart(BattleState *battleState) {
    call_clearBattleObjectLinkedLists_800318C();
    call_InitializeT1BattleObjectStructs();
    call_InitializeT3BattleObjectStructs();
    call_InitializeT4BattleObjectStructs();
    call_battle_setBeastLinkFlag_0802E112();
    call_camera_resetToOrigin_8007338();
    call_clearBattleCounters_800A0C6();
    call_resetBattleBuffers_801BE70();
    copy_chatbox_blocks();
    battleState->PhaseIndex = BATTLE_STATE_DISPATCH;
}

/* Entry point: the argument is the battle state pointer. */
Next battle_initForMatchStart_0800794C(void) {
    battle_initForMatchStart(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchPhase_8007978 ── */
/* Battle phase dispatch: the StatePhase byte of the battle state is a byte offset
 * (0x00, 0x04, 0x08, 0x0C) that selects the handler of the current phase. */

enum { PHASE_CUE = 0x00, PHASE_END_WITH_EFFECT = 0x04, PHASE_FINISH_BATTLE = 0x08, PHASE_REVEAL_FIELD_COLUMNS = 0x0C };

void cue_then_set_state4(BattleState *state, u32 battle_state_address, u32 buffer_a, u32 buffer_b);
void end_phase_with_effect(BattleState *battle_state);
void battle_finish_phase(void);
void reveal_field_columns(BattleState *battle_state);

/* Runs the handler of the current battle phase. The address of the battle state and
 * the two buffer values are only handed on to the cue phase. */
void dispatch_battle_phase_battle_dispatchPhase_8007978(BattleState *battle_state, u32 battle_state_address,
                                                        u32 buffer_a, u32 buffer_b) {
    switch (battle_state->StatePhase) {
    case PHASE_CUE:
        cue_then_set_state4(battle_state, battle_state_address, buffer_a, buffer_b);
        break;
    case PHASE_END_WITH_EFFECT:
        end_phase_with_effect(battle_state);
        break;
    case PHASE_FINISH_BATTLE:
        battle_finish_phase();
        break;
    case PHASE_REVEAL_FIELD_COLUMNS:
        reveal_field_columns(battle_state);
        break;
    default:
        break; /* past the handler table: not a battle phase */
    }
}

/* battle_dispatchPhase_8007978: r5 = battle state; r6 and r7 are passed through to the cue phase. */
Next battle_dispatchPhase_8007978(void) {
    u32 saved_r4 = R4;
    dispatch_battle_phase_battle_dispatchPhase_8007978(G(BattleState, R5), R5, R6, R7);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_cueThenSetState4_800799C ── */
SessionState start_link_session(u32 camera_state, u32 buffer_a, u32 buffer_b);

/* Phase 4 of the battle state: end-phase-with-effect. */
enum { STATE_PHASE_END_WITH_EFFECT = 4 };

/* Start or restart the battle-effects overlay, then set the battle state's phase to
 * end-phase-with-effect. */
void cue_then_set_state4(BattleState *state, u32 battle_state_address, u32 buffer_a, u32 buffer_b) {
    start_link_session(battle_state_address, buffer_a, buffer_b);
    state->StatePhase = STATE_PHASE_END_WITH_EFFECT;
}

/* 0800799C: push {lr}; bl battle_startOrRestartEffectsOverlay_801FE24; mov r0,#4; strb r0,[r5,#StatePhase]; pop {pc} */
Next battle_cueThenSetState4_800799C(void) {
    cue_then_set_state4(G(BattleState, R5), R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_state_endPhaseWithEffect_80079A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_state_endPhaseWithEffect_80079A8(void) {
    return get_battle_effects_GetBattleEffects();
}

ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: sub_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60(void) {
    return check_mode_or_link_state().is_set;
}

void init_battle_state_battle_initBattleStateBuffer_800B144(void);

enum { BATTLE_EFFECT_USE_LINK_SIDE = 0x8, BATTLE_PHASE_FINISH = 8 };

/* Record the player side for the battle and camera, initialize the battle state buffer,
 * then queue the finish phase. */
void end_phase_with_effect(BattleState *battle_state) {
    u32 player_side = 0;

    if (call_GetBattleEffects_battle_state_endPhaseWithEffect_80079A8() & BATTLE_EFFECT_USE_LINK_SIDE) {
        player_side = call_sub_803DD60();
    }

    battle_state->PlayerSide = player_side;
    eCamera.pad_4C[0] = player_side; /* Camera's player side. */

    init_battle_state_battle_initBattleStateBuffer_800B144();
    battle_state->StatePhase = BATTLE_PHASE_FINISH;
}

Next battle_state_endPhaseWithEffect_80079A8(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    end_phase_with_effect(G(BattleState, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_state_finishBattlePhase_80079d0 ── */
TrackedIdMatch match_tracked_ids(u32 id);
void battle_resetLinkSyncFlags(void);
void copy_battle_structs(void);

/* generated wrapper: battle_resetLinkSyncFlags_800B460 calls its typed function battle_resetLinkSyncFlags directly (C values, no guest registers) */
static inline void call_battle_resetLinkSyncFlags_800B460(void) {
    battle_resetLinkSyncFlags();
}

enum {
    TRACKED_ID_PAIR = 0x12345678, /* value both link tracking slots must hold */
    BATTLE_PHASE_REVEAL_FIELD_COLUMNS = 0x0C,
};

/* Wait for both tracked IDs before saving battle stats and revealing the field. */
void battle_finish_phase(void) {
    if (!match_tracked_ids(TRACKED_ID_PAIR).matched) {
        return;
    }

    call_battle_resetLinkSyncFlags_800B460();
    copy_battle_structs();

    eBattleState.StatePhase = BATTLE_PHASE_REVEAL_FIELD_COLUMNS;
}

Next battle_state_finishBattlePhase_80079d0(void) {
    battle_finish_phase();
    RETURN_TO_CALLER();
}

/* ── battle_RevealFieldColumnsStep_80079F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_panel_column_pattern(void);
/* generated wrapper: GetBattlePanelColumnPattern calls its typed function get_battle_panel_column_pattern directly (C values, no guest registers) */
static inline u32 call_GetBattlePanelColumnPattern(void) {
    return get_battle_panel_column_pattern();
}

void init_player_panel_tables(u32 arg0, u32 arg1);
/* generated wrapper: battle_buildPanelGridAndInitPairTable_800BF88 calls its typed function init_player_panel_tables directly (C values, no guest registers) */
static inline void call_sub_800BF88(u32 arg0, u32 arg1) {
    init_player_panel_tables(arg0, arg1);
}

void populate_battle_folder(void);
/* generated wrapper: battle_populateBattleFolder_800A3E4 calls its typed function populate_battle_folder directly (C values, no guest registers) */
static inline void call_battle_populateBattleFolder_800A3E4(void) {
    populate_battle_folder();
}

enum {
    BATTLE_STEP_AFTER_FIELD_REVEAL = 8 /* battle-state script step that follows the reveal */
};

/* battle_RevealFieldColumnsStep_80079F0 (080079F0-08007A0C THUMB)
 * Applies the panel column pattern to the battle field, builds the battle
 * folder, then advances the battle-state script and resets its phase. */
void reveal_field_columns(BattleState *battle_state) {
    /* The field byte is read after the pattern call, as in the original. */
    u32 pattern = call_GetBattlePanelColumnPattern();
    u8 battle_field = battle_state->BattleField;
    call_sub_800BF88(battle_field, pattern);

    call_battle_populateBattleFolder_800A3E4();

    /* Move to the next step and clear its phase/init flag. */
    battle_state->PhaseIndex = BATTLE_STEP_AFTER_FIELD_REVEAL;
    battle_state->StatePhaseAndInitFlag = 0;
}

Next battle_RevealFieldColumnsStep_80079F0(void) {
    reveal_field_columns(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initEntry_8007A0C ── */
void collision_reset_all_hit_data(void);
void init_refresh_panel_params(u32 entry_r6, u32 entry_r7);
void clear_battle_object_linked_lists(void);
void update_battle_panels(void);
void init_uncomp_sprite_state(u32 slot_value);
u32 get_battle_effects_GetBattleEffects(void);
bool decompress_listed_sprites(const SpriteListEntry *list);
void clear_enemy_fadein_list(void);

enum {
    BATTLE_EFFECT_SKIP_SPRITE_LOAD = 0x8, /* battle-effects bit: no extra sprites to decompress */
    BATTLE_STATE_UPDATE = 4               /* battle state index of the per-frame battle update */
};

/* Perform all one-time setup when entering a new battle.
 * Clears hit data, resets object/panel lists, initialises the logo-sprite
 * decompressor, optionally loads extra sprite data, empties the enemy fade-in
 * queue, and advances the battle state so the main loop runs the battle update. */
void setup_battle_entry(BattleState *battle_state, u32 panel_update_value, u32 panel_refresh_arg) {
    collision_reset_all_hit_data();
    init_refresh_panel_params(panel_update_value, panel_refresh_arg);
    clear_battle_object_linked_lists();
    update_battle_panels();
    init_uncomp_sprite_state(A_eLogoScreenState);

    u32 effects = get_battle_effects_GetBattleEffects();
    if (!(effects & BATTLE_EFFECT_SKIP_SPRITE_LOAD)) {
        Rec_setup_battle_entry_battle_settings *battle_settings =
            (Rec_setup_battle_entry_battle_settings *)battle_state->BattleSettings;
        decompress_listed_sprites((const SpriteListEntry *)battle_settings->unk_0C);
    }

    clear_enemy_fadein_list();

    /* word-wide store: sets the state index and clears the three bytes after it */
    *(u32 *)&battle_state->StateIndex = BATTLE_STATE_UPDATE;
}

Next battle_initEntry_8007A0C(void) {
    u32 held_r4 = R4, held_r5 = R5, held_r6 = R6, held_r7 = R7;
    setup_battle_entry(G(BattleState, R5), R6, R7);
    R4 = held_r4;
    R5 = held_r5;
    R6 = held_r6;
    R7 = held_r7;
    RETURN_TO_CALLER();
}

/* ── battle_update_8007A44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_eStruct203F7D8_unk01(void);
/* generated wrapper: eStruct203F7D8_getUnk01 calls its typed function get_eStruct203F7D8_unk01 directly (C values, no guest registers) */
static inline u32 call_eStruct203F7D8_getUnk01_battle_update_8007A44(void) {
    return get_eStruct203F7D8_unk01();
}

/* register form: generated wrapper: eStruct200BC30_getRef has no typed C interface yet */
static inline Rec_eStruct200BC30 *call_eStruct200BC30_getRef_battle_update_8007A44(void) {
    GUEST_CALL(eStruct200BC30_getRef);
    return G(Rec_eStruct200BC30, R0);
}

/* register form: generated wrapper: eStruct200FE00_setUnk04To15h has no typed C interface yet */
static inline void call_eStruct200FE00_setUnk04To15h_battle_update_8007A44(void) {
    GUEST_CALL(eStruct200FE00_setUnk04To15h);
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44;
/* register form: generated wrapper: eStruct200BC30_dispatchStateHandler_801FEEE has no typed C interface yet */
static inline call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44
call_eStruct200BC30_dispatchStateHandler_801FEEE_battle_update_8007A44(u32 r0) {
    R0 = r0;
    R4 = r0; /* the original has the step in r4 too */
    GUEST_CALL(eStruct200BC30_dispatchStateHandler_801FEEE);
    return (call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44){R2, R3, R4,  R5,  R6, R7,
                                                                                           R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: eStruct2038160_getBattleTerminate01 has no typed C interface yet */
static inline u32 call_eStruct2038160_getBattleTerminate01_battle_update_8007A44(void) {
    GUEST_CALL(eStruct2038160_getBattleTerminate01);
    return R0;
}

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_update_8007A44(u32 battle_result) {
    store_battle_result(battle_result);
}

u32 fifo_clearWriteCounter(void);
/* generated wrapper: fifo_resetWriteCounter_800A01C calls its typed function fifo_clearWriteCounter directly (C values, no guest registers) */
static inline void call_fifo_resetWriteCounter_800A01C_battle_update_8007A44(void) {
    fifo_clearWriteCounter();
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_RunBattleObjectLogic_result_battle_update_8007A44;
void run_battle_object_logic(void);
/* register form: generated wrapper: RunBattleObjectLogic runs its typed function run_battle_object_logic directly (the adapter's statements, no GUEST_CALL) */
static inline call_RunBattleObjectLogic_result_battle_update_8007A44 call_RunBattleObjectLogic_battle_update_8007A44(
    u32 r2, u32 r3, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    run_battle_object_logic();
    return (call_RunBattleObjectLogic_result_battle_update_8007A44){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4;
    GameState *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
} call_camera_802FFF4_result;
/* register form: generated wrapper: camera_802FFF4 has no typed C interface yet */
static inline call_camera_802FFF4_result call_camera_802FFF4(void) {
    GUEST_CALL(camera_802FFF4);
    return (call_camera_802FFF4_result){R4, G(GameState, R5), R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4;
    BattleState *r5;
    u32 r6, r7, r10;
} call_panel_800BFC4_result_battle_update_8007A44;
/* register form: generated wrapper: panel_800BFC4 has no typed C interface yet */
static inline call_panel_800BFC4_result_battle_update_8007A44 call_panel_800BFC4_battle_update_8007A44(u32 r6) {
    R6 = r6;
    GUEST_CALL(panel_800BFC4);
    return (call_panel_800BFC4_result_battle_update_8007A44){R4, G(BattleState, R5), R6, R7, R10};
}

typedef struct {
    u32 r4;
    BattleState *r5;
    u32 r6;
} call_setChipsForPlayerObjects_800FDC0_result;
/* register form: generated wrapper: setChipsForPlayerObjects_800FDC0 has no typed C interface yet */
static inline call_setChipsForPlayerObjects_800FDC0_result call_setChipsForPlayerObjects_800FDC0(void) {
    GUEST_CALL(setChipsForPlayerObjects_800FDC0);
    return (call_setChipsForPlayerObjects_800FDC0_result){R4, G(BattleState, R5), R6};
}

typedef struct {
    u32 r5, r6, r8, r9, r10, r11, r12;
} call_battle_dispatchFlaggedUpdates_801BEE0_result;
void dispatch_flagged_updates(void);
/* register form: generated wrapper: battle_dispatchFlaggedUpdates_801BEE0 runs its typed function dispatch_flagged_updates directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_dispatchFlaggedUpdates_801BEE0_result call_battle_dispatchFlaggedUpdates_801BEE0(u32 r4) {
    R4 = r4;
    dispatch_flagged_updates();
    return (call_battle_dispatchFlaggedUpdates_801BEE0_result){R5, R6, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4;
} call_runPendingHandlerForEntryPair_802CEC8_result;
/* register form: generated wrapper: runPendingHandlerForEntryPair_802CEC8 has no typed C interface yet */
static inline call_runPendingHandlerForEntryPair_802CEC8_result call_runPendingHandlerForEntryPair_802CEC8(void) {
    GUEST_CALL(runPendingHandlerForEntryPair_802CEC8);
    return (call_runPendingHandlerForEntryPair_802CEC8_result){R4};
}

typedef struct {
    u32 r4;
    BattleState *r5;
    u32 r6, r8, r9, r10, r11, r12;
} call_handleVariableDamageChip_800AEE8_result;
/* register form: generated wrapper: handleVariableDamageChip_800AEE8 has no typed C interface yet */
static inline call_handleVariableDamageChip_800AEE8_result call_handleVariableDamageChip_800AEE8(void) {
    GUEST_CALL(handleVariableDamageChip_800AEE8);
    return (call_handleVariableDamageChip_800AEE8_result){R4, G(BattleState, R5), R6, R8, R9, R10, R11, R12};
}

typedef struct {
    bool z, n;
} call_battle_isTimeStop_result;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result call_battle_isTimeStop(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result){ZERO_FLAG(), NEGATIVE_FLAG()};
}

void wrap_counters_to_u16(void);
/* generated wrapper: wrapCountersAt203CFB0ToU16_802CDFE calls its typed function wrap_counters_to_u16 directly (C values, no guest registers) */
static inline void call_wrapCountersAt203CFB0ToU16_802CDFE(void) {
    wrap_counters_to_u16();
}

typedef struct {
    u32 r2, r3, r4;
    BattleState *r5;
    u32 r6;
    bool c, v;
} call_handleCustHPBug_80102AC_result;
/* register form: generated wrapper: handleCustHPBug_80102AC has no typed C interface yet */
static inline call_handleCustHPBug_80102AC_result call_handleCustHPBug_80102AC(u32 r0) {
    R0 = r0;
    GUEST_CALL(handleCustHPBug_80102AC);
    return (call_handleCustHPBug_80102AC_result){R2, R3, R4, G(BattleState, R5), R6, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_update_8007A44(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_battle_update_8007A44(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_battle_update_8007A44(void) {
    sprite_resetPaletteCount();
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battleObject_projectAndQueueSprites_8003E18_result;
void update_sprites(void);
/* register form: generated wrapper: battleObject_projectAndQueueSprites_8003E18 runs its typed function update_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_projectAndQueueSprites_8003E18_result call_battleObject_projectAndQueueSprites_8003E18(
    void) {
    update_sprites();
    return (call_battleObject_projectAndQueueSprites_8003E18_result){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_renderObjectSprites_8004218_result;
void render_object_sprites(void);
/* register form: generated wrapper: battle_renderObjectSprites_8004218 runs its typed function render_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_renderObjectSprites_8004218_result call_battle_renderObjectSprites_8004218(void) {
    render_object_sprites();
    return (call_battle_renderObjectSprites_8004218_result){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_updateSprites_8004510_result;
void update_battle_sprites(void);
/* register form: generated wrapper: battle_updateSprites_8004510 runs its typed function update_battle_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_updateSprites_8004510_result call_battle_updateSprites_8004510(void) {
    update_battle_sprites();
    return (call_battle_updateSprites_8004510_result){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7;
    bool v;
} call_updateBattlePanels_800C5E0_result;
/* register form: generated wrapper: updateBattlePanels_800C5E0 has no typed C interface yet */
static inline call_updateBattlePanels_800C5E0_result call_updateBattlePanels_800C5E0(void) {
    GUEST_CALL(updateBattlePanels_800C5E0);
    return (call_updateBattlePanels_800C5E0_result){R3, R4, R5, R6, R7, OVERFLOW_FLAG()};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_runFlaggedCallbacks_801BF64_result;
/* register form: generated wrapper: runFlaggedCallbacks_801BF64 has no typed C interface yet */
static inline call_runFlaggedCallbacks_801BF64_result call_runFlaggedCallbacks_801BF64(u32 r4) {
    R4 = r4;
    GUEST_CALL(runFlaggedCallbacks_801BF64);
    return (call_runFlaggedCallbacks_801BF64_result){R3, R4,  R5,  R6,  R7,           R8,
                                                     R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r4;
    bool c, v;
} call_battle_updateCustGaugeFromAI_802E156_result;
void update_cust_gauge_from_ai(void);
/* register form: generated wrapper: battle_updateCustGaugeFromAI_802E156 runs its typed function update_cust_gauge_from_ai directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_updateCustGaugeFromAI_802E156_result call_battle_updateCustGaugeFromAI_802E156(void) {
    update_cust_gauge_from_ai();
    return (call_battle_updateCustGaugeFromAI_802E156_result){R4, CARRY_FLAG(), OVERFLOW_FLAG()};
}

void reset_sprite_palette_count(void);
/* generated wrapper: battle_resetSpritePaletteCount_8003C70 calls its typed function reset_sprite_palette_count directly (C values, no guest registers) */
static inline void call_battle_resetSpritePaletteCount_8003C70(void) {
    reset_sprite_palette_count();
}

void switch_to_mode2(void);
/* generated wrapper: gameMode_switchToMode2_80046F8 calls its typed function switch_to_mode2 directly (C values, no guest registers) */
static inline void call_gameMode_switchToMode2_80046F8(void) {
    switch_to_mode2();
}

void finish_queued_sprite_group(void);
/* generated wrapper: battleObject_finishQueuedSpriteGroup_80049B0 calls its typed function finish_queued_sprite_group directly (C values, no guest registers) */
static inline void call_battleObject_finishQueuedSpriteGroup_80049B0(void) {
    finish_queued_sprite_group();
}

typedef struct {
    u32 r2, r3, r4;
    BattleState *r5;
    u32 r6, r7;
} call_battle_queueAllOamEntries_8009FCC_result;
/* register form: generated wrapper: battle_queueAllOamEntries_8009FCC has no typed C interface yet */
static inline call_battle_queueAllOamEntries_8009FCC_result call_battle_queueAllOamEntries_8009FCC(void) {
    GUEST_CALL(battle_queueAllOamEntries_8009FCC);
    return (call_battle_queueAllOamEntries_8009FCC_result){R2, R3, R4, G(BattleState, R5), R6, R7};
}

typedef struct {
    u32 r2, r3, r5, r6, r7;
    bool z, n, c, v;
} call_battleObject_setupCustomChipCursorState_803C59C_result;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result
call_battleObject_setupCustomChipCursorState_803C59C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result){
        R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* battle_update_8007A44: battle state tick, typed port.
 * r5 = BattleState pointer, r10 = toolkit pointer (read by most callees).
 * Callees return the guest registers they leave behind; the typed code threads them
 * through BattleRegs. Entry r4 is restored on exit, as the original's pop does. */

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9;
    Toolkit *r10;
    u32 r11, r12;
} BattleRegs;

#define BATTLE_INDEX_RUN_FRAME   0x0C /* battle_main_8007800: battle_runFrame */
#define BATTLE_INDEX_SUB_8007F4E 0x10 /* battle_main_8007800: battle_runPhaseHandlerAndDraw_8007F4E */
#define BATTLE_MODE_PRIMARY      0x09
#define BATTLE_MODE_SECONDARY    0x0A
#define PANEL_TURN_COUNT_LIMIT   0x14
#define PANEL_TURN_STEP_LIMIT    0xB4
#define STATUS_SKIP_MASK         0x08 /* getUnk01 status bit that skips the frame */
#define BATTLE_EFFECT_HP_BUG     0x08 /* GetBattleEffects bit that re-runs handleCustHPBug */

/* register form: the battle-mode handler is entered through the jump table (mov lr, pc; bx rN)
 * with r0 = handler and r1 = table address. It reads r2..r12 and leaves them in states no
 * typed signature can name, so the whole register file goes in and comes back out. */
static BattleRegs call_battle_mode_handler(BattleRegs regs, u32 handler) {
    R2 = regs.r2;
    R3 = regs.r3;
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
    R8 = regs.r8;
    R9 = regs.r9;
    R10 = (u32)(uintptr_t)regs.r10;
    R11 = regs.r11;
    R12 = regs.r12;
    R0 = handler;
    R1 = A_off_8007B50;
    GUEST_CALL_ADDR(handler);
    regs.r2 = R2;
    regs.r3 = R3;
    regs.r4 = R4;
    regs.r5 = R5;
    regs.r6 = R6;
    regs.r7 = R7;
    regs.r8 = R8;
    regs.r9 = R9;
    regs.r10 = G(Toolkit, R10);
    regs.r11 = R11;
    regs.r12 = R12;
    return regs;
}

/* register form: battleObject_setupCustomChipCursorState and the other callees that pass r7
 * through take it from the guest register file (their wrappers do not take it as a
 * parameter), so the game-state pointer the original loads into r7 must be placed there
 * before they run. */
static void load_r7_for_callees(u32 game_state) {
    R7 = game_state;
}

/* Paused-free frames: advance the panel turn and step counters, wrapping at their limits. */
static void advance_panel_counters(BattleState *battle_state) {
    u32 turn = (u32)battle_state->PanelEffectTimer + 1;
    battle_state->PanelEffectTimer = turn < PANEL_TURN_COUNT_LIMIT ? turn : 0;

    u32 step = (u32)battle_state->PanelTurnStepCounter + 1;
    battle_state->PanelTurnStepCounter = step < PANEL_TURN_STEP_LIMIT ? step : 0;
}

/* Hand the mode to setTwoStructs, then arm the battle_runPhaseHandlerAndDraw_8007F4E index. */
static BattleRegs battle_submit_mode(BattleRegs regs, u32 mode) {
    call_setTwoStructs_800A840_battle_update_8007A44(mode);
    ST32(regs.r5 + oBattleState_StateIndex, BATTLE_INDEX_SUB_8007F4E);
    return regs;
}

/* Sprite, panel and callback pass that ends every tick. */
static BattleRegs battle_end_of_frame(BattleRegs regs) {
    call_sprite_setRenderFlushState_80027B4_battle_update_8007A44();
    call_sprite_resetPaletteCount_800286C_battle_update_8007A44();

    call_battleObject_projectAndQueueSprites_8003E18_result sprites =
        call_battleObject_projectAndQueueSprites_8003E18();
    regs.r4 = sprites.r4;
    regs.r5 = sprites.r5;
    regs.r6 = sprites.r6;
    regs.r7 = sprites.r7;
    regs.r8 = sprites.r8;
    regs.r9 = sprites.r9;
    regs.r10 = G(Toolkit, sprites.r10);
    regs.r11 = sprites.r11;
    regs.r12 = sprites.r12;

    call_battle_renderObjectSprites_8004218_result rendered = call_battle_renderObjectSprites_8004218();
    regs.r4 = rendered.r4;
    regs.r5 = rendered.r5;
    regs.r6 = rendered.r6;
    regs.r7 = rendered.r7;
    regs.r8 = rendered.r8;
    regs.r9 = rendered.r9;
    regs.r10 = G(Toolkit, rendered.r10);
    regs.r11 = rendered.r11;
    regs.r12 = rendered.r12;

    call_battle_updateSprites_8004510_result updated = call_battle_updateSprites_8004510();
    regs.r4 = updated.r4;
    regs.r5 = updated.r5;
    regs.r6 = updated.r6;
    regs.r7 = updated.r7;
    regs.r8 = updated.r8;
    regs.r9 = updated.r9;
    regs.r10 = G(Toolkit, updated.r10);
    regs.r11 = updated.r11;
    regs.r12 = updated.r12;

    call_updateBattlePanels_800C5E0_result panels = call_updateBattlePanels_800C5E0();
    regs.r4 = panels.r4;
    regs.r5 = panels.r5;
    regs.r6 = panels.r6;
    regs.r7 = panels.r7;

    call_runFlaggedCallbacks_801BF64_result callbacks = call_runFlaggedCallbacks_801BF64(regs.r4);
    regs.r4 = callbacks.r4;
    regs.r5 = callbacks.r5;
    regs.r6 = callbacks.r6;
    regs.r7 = callbacks.r7;
    regs.r8 = callbacks.r8;
    regs.r9 = callbacks.r9;
    regs.r10 = G(Toolkit, callbacks.r10);
    regs.r11 = callbacks.r11;
    regs.r12 = callbacks.r12;

    call_battle_updateCustGaugeFromAI_802E156_result gauge = call_battle_updateCustGaugeFromAI_802E156();
    regs.r4 = gauge.r4;

    call_battle_resetSpritePaletteCount_8003C70();
    call_gameMode_switchToMode2_80046F8();
    call_battleObject_finishQueuedSpriteGroup_80049B0();

    call_battle_queueAllOamEntries_8009FCC_result oam = call_battle_queueAllOamEntries_8009FCC();
    regs.r4 = oam.r4;
    regs.r5 = (u32)(uintptr_t)oam.r5;
    regs.r6 = oam.r6;
    regs.r7 = oam.r7;

    call_battleObject_setupCustomChipCursorState_803C59C_result cursor =
        call_battleObject_setupCustomChipCursorState_803C59C(0xE0, 0x90);
    regs.r5 = cursor.r5;
    regs.r6 = cursor.r6;
    regs.r7 = cursor.r7;

    return regs;
}

/* Run the battle-mode handler for this tick, the object/camera/panel passes,
 * the paused-only panel counters, then the HP-bug step and the frame counter. */
static BattleRegs battle_run_frame_battle_update_8007A44(BattleRegs regs) {
    call_fifo_resetWriteCounter_800A01C_battle_update_8007A44();

    u32 mode = call_GetBattleMode();
    regs = call_battle_mode_handler(regs, off_8007B50[mode]);

    call_RunBattleObjectLogic_result_battle_update_8007A44 objects =
        call_RunBattleObjectLogic_battle_update_8007A44(regs.r2, regs.r3, regs.r8, regs.r9, regs.r11, regs.r12);
    regs.r4 = objects.r4;
    regs.r5 = objects.r5;
    regs.r6 = objects.r6;
    regs.r7 = objects.r7;
    regs.r8 = objects.r8;
    regs.r9 = objects.r9;
    regs.r10 = G(Toolkit, objects.r10);
    regs.r11 = objects.r11;
    regs.r12 = objects.r12;

    call_camera_802FFF4_result camera = call_camera_802FFF4();
    regs.r4 = camera.r4;
    regs.r5 = (u32)(uintptr_t)camera.r5;
    regs.r6 = camera.r6;
    regs.r7 = camera.r7;
    regs.r8 = camera.r8;
    regs.r9 = camera.r9;
    regs.r10 = G(Toolkit, camera.r10);
    regs.r11 = camera.r11;
    regs.r12 = camera.r12;

    call_panel_800BFC4_result_battle_update_8007A44 panel = call_panel_800BFC4_battle_update_8007A44(regs.r6);
    regs.r4 = panel.r4;
    regs.r5 = (u32)(uintptr_t)panel.r5;
    regs.r6 = panel.r6;
    regs.r7 = panel.r7;
    regs.r10 = G(Toolkit, panel.r10);

    call_setChipsForPlayerObjects_800FDC0_result chips = call_setChipsForPlayerObjects_800FDC0();
    regs.r4 = chips.r4;
    regs.r5 = (u32)(uintptr_t)chips.r5;
    regs.r6 = chips.r6;

    call_battle_dispatchFlaggedUpdates_801BEE0_result flagged = call_battle_dispatchFlaggedUpdates_801BEE0(regs.r4);
    regs.r5 = flagged.r5;
    regs.r6 = flagged.r6;
    regs.r8 = flagged.r8;
    regs.r9 = flagged.r9;
    regs.r10 = G(Toolkit, flagged.r10);
    regs.r11 = flagged.r11;
    regs.r12 = flagged.r12;

    call_runPendingHandlerForEntryPair_802CEC8_result pending = call_runPendingHandlerForEntryPair_802CEC8();
    regs.r4 = pending.r4;

    call_handleVariableDamageChip_800AEE8_result damage = call_handleVariableDamageChip_800AEE8();
    regs.r4 = damage.r4;
    regs.r5 = (u32)(uintptr_t)damage.r5;
    regs.r6 = damage.r6;
    regs.r8 = damage.r8;
    regs.r9 = damage.r9;
    regs.r10 = G(Toolkit, damage.r10);
    regs.r11 = damage.r11;
    regs.r12 = damage.r12;

    /* The original loads the game state into r7 whether or not the game is paused. */
    GameState *game_state = regs.r10->GameStatePtr;
    regs.r7 = (u32)(uintptr_t)game_state;
    load_r7_for_callees((u32)(uintptr_t)game_state);

    /* A paused game skips the panel counters and the wrap. */
    if (game_state->BattlePaused == 0) {
        call_battle_isTimeStop_result time_stop = call_battle_isTimeStop();
        if (time_stop.z) {
            advance_panel_counters(G(BattleState, regs.r5));
        }
        call_wrapCountersAt203CFB0ToU16_802CDFE();
    }

    call_handleCustHPBug_80102AC_result hp = call_handleCustHPBug_80102AC(0);
    regs.r2 = hp.r2;
    regs.r3 = hp.r3;
    regs.r4 = hp.r4;
    regs.r5 = (u32)(uintptr_t)hp.r5;
    regs.r6 = hp.r6;

    if ((call_GetBattleEffects_battle_update_8007A44() & BATTLE_EFFECT_HP_BUG) != 0) {
        hp = call_handleCustHPBug_80102AC(1);
        regs.r2 = hp.r2;
        regs.r3 = hp.r3;
        regs.r4 = hp.r4;
        regs.r5 = (u32)(uintptr_t)hp.r5;
        regs.r6 = hp.r6;
    }

    ST32(regs.r5 + oBattleState_SpriteRenderFrameCounter, LD32(regs.r5 + oBattleState_SpriteRenderFrameCounter) + 1);
    return regs;
}

/* The whole tick. Returns the registers the original leaves in r5..r12. */
static BattleRegs battle_update_core(BattleRegs regs) {
    u32 status = call_eStruct203F7D8_getUnk01_battle_update_8007A44();

    if (status == 4) {
        u32 ref = (u32)(uintptr_t)call_eStruct200BC30_getRef_battle_update_8007A44();
        u8 kind = LD8(ref + 0xE);
        if (kind == 8) {
            call_eStruct200FE00_setUnk04To15h_battle_update_8007A44();
            return battle_end_of_frame(battle_submit_mode(regs, BATTLE_MODE_PRIMARY));
        }
        if (kind == 2) {
            return battle_end_of_frame(battle_submit_mode(regs, BATTLE_MODE_PRIMARY));
        }

        ST32(regs.r5 + oBattleState_StateIndex, BATTLE_INDEX_RUN_FRAME);
        return battle_end_of_frame(regs);
    }

    call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44 d =
        call_eStruct200BC30_dispatchStateHandler_801FEEE_battle_update_8007A44(status);
    regs.r2 = d.r2;
    regs.r3 = d.r3;
    regs.r4 = d.r4;
    regs.r5 = d.r5;
    regs.r6 = d.r6;
    regs.r7 = d.r7;
    regs.r8 = d.r8;
    regs.r9 = d.r9;
    regs.r10 = G(Toolkit, d.r10);
    regs.r11 = d.r11;
    regs.r12 = d.r12;

    /* The original tests the status value saved before the dispatch call. */
    if ((status & STATUS_SKIP_MASK) != 0) {
        return battle_end_of_frame(regs);
    }

    u32 terminate = call_eStruct2038160_getBattleTerminate01_battle_update_8007A44();
    if (terminate == 0) {
        return battle_end_of_frame(battle_run_frame_battle_update_8007A44(regs));
    }

    u32 mode = (terminate == 1) ? BATTLE_MODE_PRIMARY : BATTLE_MODE_SECONDARY;
    return battle_end_of_frame(battle_submit_mode(regs, mode));
}

/* Entry point. r2 is not an input: the dispatch call sets it before anything reads it.
 * r4 is preserved, so its entry value is restored on exit. */
Next battle_update_8007A44(void) {
    u32 entry_r4 = R4;
    BattleRegs in = {0, R3, entry_r4, R5, R6, R7, R8, R9, G(Toolkit, R10), R11, R12};
    BattleRegs out = battle_update_core(in);
    (R4 = entry_r4, R5 = out.r5, R6 = out.r6, R7 = out.r7, R8 = out.r8, R9 = out.r9, R10 = (u32)(uintptr_t)out.r10,
     R11 = out.r11, R12 = out.r12);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStateHandler_8007B80 ── */
void battle_run_frame(BattleState *battle_state, u32 logic_r2, u32 logic_r3, u32 logic_r8, u32 logic_r9, u32 logic_r12,
                      S200BC50 *wait_arg);
void battle_state_tick(BattleState *battle_state, u32 r9, u32 r11, u32 r12);

/* Selectors of off_8007B94 (a byte offset; the ROM words, in order: 0x08007b9d, 0x08007ca1). */
enum {
    RUN_BATTLE_RUN_FRAME = 0,
    RUN_BATTLE_STATE_TICK = 4,
};

/* Run the handler of the current battle phase. The selector is a byte offset into the handler table. */
static void battle_state_dispatch(BattleState *battleState, S200BC50 *link, u32 logic_r2, u32 logic_r3, u32 logic_r8,
                                  u32 logic_r9, u32 logic_r11, u32 logic_r12) {
    switch (battleState->PhaseIndex) {
    case RUN_BATTLE_RUN_FRAME:
        battle_run_frame(battleState, logic_r2, logic_r3, logic_r8, logic_r9, logic_r12, link);
        break;
    case RUN_BATTLE_STATE_TICK:
        battle_state_tick(battleState, logic_r9, logic_r11, logic_r12);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_dispatchStateHandler_8007B80(r5 = the object) */
Next battle_dispatchStateHandler_8007B80(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_state_dispatch(G(BattleState, R5), G(S200BC50, R7), R2, R3, R8, R9, R11, R12);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runFrame_8007B9C ── */
/* the handlers of off_8007BC8 (typed functions, called directly) */
void battle_countdown_tick_frame(BattleState *state);
void dispatch_jump_offset00(BattleState *battleState, BattleState *battle_state, S200BC50 *wait_arg);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fifo_clearWriteCounter(void);
/* generated wrapper: fifo_resetWriteCounter_800A01C calls its typed function fifo_clearWriteCounter directly (C values, no guest registers) */
static inline void call_fifo_resetWriteCounter_800A01C(void) {
    fifo_clearWriteCounter();
}

typedef struct {
    u32 r4, r5, r6, r7, r10;
} call_RunBattleObjectLogic_result;
/* register form: generated wrapper: RunBattleObjectLogic has no typed C interface yet */
static inline call_RunBattleObjectLogic_result call_RunBattleObjectLogic(u32 r2, u32 r3, u32 r8, u32 r9, u32 r12) {
    R2 = r2;
    R3 = r3;
    R8 = r8;
    R9 = r9;
    R12 = r12;
    GUEST_CALL(RunBattleObjectLogic);
    return (call_RunBattleObjectLogic_result){R4, R5, R6, R7, R10};
}

/* register form: generated wrapper: panel_800BFC4 has no typed C interface yet */
static inline void call_panel_800BFC4(u32 r6) {
    R6 = r6;
    GUEST_CALL(panel_800BFC4);
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C(void) {
    sprite_resetPaletteCount();
}

/* battle_runFrame_8007B9C: 08007B9C-08007BD0 THUMB, bn6f asm00_1.s:10531
 * One battle frame: reset the FIFO write counter, run the handler for the current
 * StatePhase, run battle object logic, panels and sprite setup, reset the FIFO again.
 * Assumes the state handler leaves r2 r3 r8 r9 r11 r12 as they were on entry; the
 * adapter passes those values in. If the test shows otherwise, the handler's
 * register effects need to be modeled. */

/* Selectors of off_8007BC8 (a byte offset; the ROM words, in order: 0x08007bd1, 0x08007bf1). */
enum {
    RUN_BATTLE_STATE_COUNTDOWN_TICK_8007BD0 = 0,
    RUN_E_STRUCT200BC30_DISPATCH_JUMP_OFFSET00_8007BF0 = 4,
};

void battle_run_frame(BattleState *battle_state, u32 logic_r2, u32 logic_r3, u32 logic_r8, u32 logic_r9, u32 logic_r12,
                      S200BC50 *wait_arg) {
    call_fifo_resetWriteCounter_800A01C();

    /* The handler table is indexed by the state phase byte. */
    u32 phase = battle_state->StatePhase;
    switch (phase) {
    case RUN_BATTLE_STATE_COUNTDOWN_TICK_8007BD0:
        battle_countdown_tick_frame(battle_state);
        break;
    case RUN_E_STRUCT200BC30_DISPATCH_JUMP_OFFSET00_8007BF0:
        dispatch_jump_offset00(battle_state, battle_state, wait_arg);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x78e8b500) */
        break;
    }

    /* Object logic returns the r6 value that the panel step needs. */
    call_RunBattleObjectLogic_result logic =
        call_RunBattleObjectLogic(logic_r2, logic_r3, logic_r8, logic_r9, logic_r12);
    call_panel_800BFC4(logic.r6);

    call_sprite_setRenderFlushState_80027B4();
    call_sprite_resetPaletteCount_800286C();
    call_fifo_resetWriteCounter_800A01C();
}

/* Thin adapter: r5 is the battle state pointer. Outputs are left by the callees. */
Next battle_runFrame_8007B9C(void) {
    battle_run_frame(G(BattleState, R5), R2, R3, R8, R9, R12, G(S200BC50, R7));
    RETURN_TO_CALLER();
}

/* ── battle_stateCountdownTick_8007BD0 ── */
/* Countdown timer values used by the countdown tick. */
#define COUNTDOWN_FRAMES      10
#define PHASE_AFTER_COUNTDOWN 4

/* Runs one frame of the countdown on the battle state.
 * First frame (sub-phase init flag clear): arm the countdown and set the flag.
 * Later frames: decrement the timer; once it runs past zero, advance the state phase. */
void battle_countdown_tick_frame(BattleState *state) {
    if (state->SubPhaseInitFlag == 0) {
        state->CountdownTimer = COUNTDOWN_FRAMES;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    /* The timer is a u16. Decrement in signed 32-bit so that going below zero is visible. */
    s32 timer = state->CountdownTimer - 1;
    state->CountdownTimer = timer;
    if (timer < 0) {
        state->StatePhaseAndInitFlag = PHASE_AFTER_COUNTDOWN;
    }
}

/* battle_stateCountdownTick_8007BD0: r5 = battle state. No register outputs; clobbers r0 only. */
Next battle_stateCountdownTick_8007BD0(void) {
    battle_countdown_tick_frame(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_dispatchJumpOffset00_8007BF0 ── */
/* the handlers of off_8007C04 (typed functions, called directly) */
void battle_stepSubstateToState4(BattleState *battleState);
phase_check_result battle_phase_check(BattleState *battle_state, S200BC50 *wait_arg);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00(void) {
    return read_jump_offset00().offset_byte;
}

/* Mirrors the original's push/pop of the return address: the adapter's RETURN_TO_CALLER returns to the caller, so no stack handling is needed. */

/* Selectors of off_8007C04 (a byte offset; the ROM words, in order: 0x08007c15, 0x08007c51, 0x08007c51, 0x08007c15). */
enum {
    RUN_BATTLE_STEP_SUBSTATE_TO_STATE4_8007C14 = 0,
    RUN_SUB_8007C50 = 4,
    RUN_SUB_8007C50_AT_8 = 8,
    RUN_BATTLE_STEP_SUBSTATE_TO_STATE4_8007C14_AT_12 = 12,
};

/* Looks up the handler for the jump offset from eStruct200BC30_getJumpOffset00 and calls it.
 * The table holds byte offsets, so the offset is added to the table base unscaled.
 * Entries 0 and 3 point to battle_stepSubstateToState4_8007C14; entries 1 and 2 point to battle_optionalWaitThenSetStateIndex4_8007C50.
 * Handlers may change the other guest state; the wrapper call leaves those values in place. */
void dispatch_jump_offset00(BattleState *battleState, BattleState *battle_state, S200BC50 *wait_arg) {
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00();
    /* Jump table of handler code addresses (read must stay, no header type covers it) */
    switch (jump_offset) {
    case RUN_BATTLE_STEP_SUBSTATE_TO_STATE4_8007C14:
    case RUN_BATTLE_STEP_SUBSTATE_TO_STATE4_8007C14_AT_12:
        battle_stepSubstateToState4(battleState);
        break;
    case RUN_SUB_8007C50:
    case RUN_SUB_8007C50_AT_8:
        battle_phase_check(battle_state, wait_arg);
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf018b500) */
        break;
    }
}

/* eStruct200BC30_dispatchJumpOffset00_8007BF0: no register inputs read; returns to the caller. */
Next eStruct200BC30_dispatchJumpOffset00_8007BF0(void) {
    dispatch_jump_offset00(G(BattleState, R5), G(BattleState, R5), G(S200BC50, R7));
    RETURN_TO_CALLER();
}

/* ── battle_stepSubstateToState4_8007C14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r3;
} call_battle_getSubstateFinishedFlag_801FE5E_result;
/* register form: generated wrapper: battle_getSubstateFinishedFlag_801FE5E has no typed C interface yet */
static inline call_battle_getSubstateFinishedFlag_801FE5E_result call_battle_getSubstateFinishedFlag_801FE5E(void) {
    GUEST_CALL(battle_getSubstateFinishedFlag_801FE5E);
    return (call_battle_getSubstateFinishedFlag_801FE5E_result){R0, R3};
}

void init_link_state(void);
/* generated wrapper: initLinkState calls its typed function init_link_state directly (C values, no guest registers) */
static inline void call_initLinkState(void) {
    init_link_state();
}

typedef struct {
    u32 r0, r1;
    Rec_rfu_isLinkBusy_result_r4 *r4;
    u32 r5, r6, r7;
} call_rfu_isLinkBusy_result;
/* register form: generated wrapper: rfu_isLinkBusy has no typed C interface yet */
static inline call_rfu_isLinkBusy_result call_rfu_isLinkBusy(void) {
    GUEST_CALL(rfu_isLinkBusy);
    return (call_rfu_isLinkBusy_result){R0, R1, G(Rec_rfu_isLinkBusy_result_r4, R4), R5, R6, R7};
}

typedef struct {
    u32 r2, r3, r4;
    BattleState *r5;
    bool c, v;
} call_link_resetHardwareAndClearLinkBuffers_81440D8_result;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result
call_link_resetHardwareAndClearLinkBuffers_81440D8(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result){
        R2, R3, R4, G(BattleState, R5), CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 clear_substate_flag(void);
/* generated wrapper: battle_clearSubstateFlag_801FE64 calls its typed function clear_substate_flag directly (C values, no guest registers) */
static inline void call_sub_801FE64(void) {
    clear_substate_flag();
}

/* Set the battle state index to 4 and clear the phase/init halfword. */
static void enter_state4(BattleState *battleState) {
    battleState->PhaseIndex = 4;
    battleState->StatePhaseAndInitFlag = 0;
}

/* Wait for the link sub-phase to finish, then move the battle state on to state 4.
 * battleState is the guest address of the battle state struct (r5 on entry). */
void battle_stepSubstateToState4(BattleState *battleState) {
    /* Sub-phase not finished yet: just advance to state 4. */
    if (call_battle_getSubstateFinishedFlag_801FE5E().r0 == 0) {
        enter_state4(battleState);
        return;
    }

    /* First time through: start the link and mark the init as done. */
    if (battleState->SubPhaseInitFlag == 0) {
        call_initLinkState();
        battleState->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    /* Link is busy and its status byte (at r4+1) is 2: keep waiting. */
    call_rfu_isLinkBusy_result link = call_rfu_isLinkBusy();
    if (link.r0 != 0) {
        if (link.r4->unk_01 == 2) {
            return;
        }
    }

    /* Otherwise reset the link hardware and buffers, then advance to state 4.
     * The reset returns the battle state pointer in r5, which the rest of the path uses. */
    call_link_resetHardwareAndClearLinkBuffers_81440D8_result reset =
        call_link_resetHardwareAndClearLinkBuffers_81440D8();
    BattleState *resetBattleState = reset.r5;
    call_sub_801FE64();
    enter_state4(resetBattleState);
}

/* battle_stepSubstateToState4_8007C14: r5 = battle state pointer.
 * inputs: r4 r5 lr; outputs: r2 r3 r5 r6 r7 */
Next battle_stepSubstateToState4_8007C14(void) {
    battle_stepSubstateToState4(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_optionalWaitThenSetStateIndex4_8007C50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_8007C50(void) {
    return get_battle_effects_GetBattleEffects();
}

BattleResultNibbles get_battle_result_nibbles(void);
CustChargeCompare compare_phase_to_cust_charge(void);

u32 init_wait_timer(S200BC50 *self, u32 *status);
typedef struct {
    u32 result;
    u32 value;
    bool z;
    bool n;
} call_battle_initWaitTimer_result;
/* generated wrapper: battle_initWaitTimer calls its typed function init_wait_timer directly (C values, no guest registers) */
static inline call_battle_initWaitTimer_result call_battle_initWaitTimer(S200BC50 *self) {
    u32 status;
    u32 result = init_wait_timer(self, &status);
    return (call_battle_initWaitTimer_result){result, status, status == 0, (s32)status < 0};
}

FlagByteRead read_eS200BC50_flag_byte(void);
typedef struct {
    u32 value;
    u32 block;
} call_test0x200bc50_0x5_813D60C_result_sub_8007C50;
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline call_test0x200bc50_0x5_813D60C_result_sub_8007C50 call_test0x200bc50_0x5_813D60C_sub_8007C50(void) {
    FlagByteRead result = read_eS200BC50_flag_byte();
    return (call_test0x200bc50_0x5_813D60C_result_sub_8007C50){result.value, result.block};
}

u32 clear_substate_flag(void);
/* generated wrapper: battle_clearSubstateFlag_801FE64 calls its typed function clear_substate_flag directly (C values, no guest registers) */
static inline u32 call_battle_clearSubstateFlag_801FE64_sub_8007C50(void) {
    return clear_substate_flag();
}

enum {
    EFFECT_WAIT_DEPENDS_ON_CHARGE = 0x400, /* battle effect that allows skipping the wait */
    RESULT_ALWAYS_WAITS_FIRST = 5,         /* low result nibbles that never skip the wait */
    RESULT_ALWAYS_WAITS_SECOND = 9,
    RESULT_ALWAYS_WAITS_THIRD = 10,
    PHASE_INDEX_AFTER_WAIT = 4 /* phase index set once this step is over */
};

/* End the battle sub-phase. */
static void reset_phase(Rec_reset_phase_state *state) {
    state->Index_01 = PHASE_INDEX_AFTER_WAIT;
    state->StatePhaseAndInitFlag = 0;
}

/* Battle step: move to the next phase, either at once or after a timed wait.
 * scratch is a value the callers find afterwards: the last one left by the result
 * and charge checks, else the one passed in. */
static u32 run_phase_check(BattleState *state, S200BC50 *wait_arg, u32 scratch) {
    if ((call_GetBattleEffects_sub_8007C50() & EFFECT_WAIT_DEPENDS_ON_CHARGE) != 0) {
        BattleResultNibbles nibbles = get_battle_result_nibbles();
        scratch = nibbles.mask;
        if (nibbles.low != RESULT_ALWAYS_WAITS_FIRST && nibbles.low != RESULT_ALWAYS_WAITS_SECOND &&
            nibbles.low != RESULT_ALWAYS_WAITS_THIRD) {
            CustChargeCompare charge = compare_phase_to_cust_charge();
            scratch = charge.event_count;
            if (charge.result == 0) {
                reset_phase((Rec_reset_phase_state *)state);
                return scratch;
            }
        }
    }

    /* Start the wait on first entry, otherwise check whether it is over. */
    if (state->SubPhaseInitFlag == 0) {
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        call_battle_initWaitTimer(wait_arg);
        return scratch;
    }

    if (call_test0x200bc50_0x5_813D60C_sub_8007C50().value != 0) {
        return scratch;
    }

    call_battle_clearSubstateFlag_801FE64_sub_8007C50();
    reset_phase((Rec_reset_phase_state *)state);
    return scratch;
}

/* The phase step for C callers, which use nothing from the returned struct. */
phase_check_result battle_phase_check(BattleState *battle_state, S200BC50 *wait_arg) {
    phase_check_result unused = {0};

    run_phase_check(battle_state, wait_arg, 0);
    return unused;
}

Next battle_optionalWaitThenSetStateIndex4_8007C50(void) {
    R2 = run_phase_check(G(BattleState, R5), G(S200BC50, R7), R2);
    RETURN_TO_CALLER();
}

/* ── battle_state_tick_8007CA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r5;
    Toolkit *r10;
    bool c, v;
} call_musicGameState_8000784_result;
/* register form: generated wrapper: musicGameState_8000784 has no typed C interface yet */
static inline call_musicGameState_8000784_result call_musicGameState_8000784(void) {
    GUEST_CALL(musicGameState_8000784);
    return (call_musicGameState_8000784_result){R3, R5, G(Toolkit, R10), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_state_tick_8007CA0(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct {
    u32 r0, r1, r2;
} call_battle_getStateByteNibbles_800A832_result;
/* register form: generated wrapper: battle_getStateByteNibbles_800A832 has no typed C interface yet */
static inline call_battle_getStateByteNibbles_800A832_result call_battle_getStateByteNibbles_800A832(void) {
    GUEST_CALL(battle_getStateByteNibbles_800A832);
    return (call_battle_getStateByteNibbles_800A832_result){R0, R1, R2};
}

typedef struct {
    u32 r0, r2, r4, r5;
    bool c, v;
} call_battle_comparePhaseToCustCharge_result;
/* register form: generated wrapper: battle_comparePhaseToCustCharge has no typed C interface yet */
static inline call_battle_comparePhaseToCustCharge_result call_battle_comparePhaseToCustCharge(void) {
    GUEST_CALL(battle_comparePhaseToCustCharge);
    return (call_battle_comparePhaseToCustCharge_result){R0, R2, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 install_dummy_bg_scroll_callbacks(void);
/* generated wrapper: SetDummyBGScrollCallbacks calls its typed function install_dummy_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetDummyBGScrollCallbacks_battle_state_tick_8007CA0(void) {
    install_dummy_bg_scroll_callbacks();
}

void clear_egfx_anim_states(void);
/* generated wrapper: zeroFill_e20094C0 calls its typed function clear_egfx_anim_states directly (C values, no guest registers) */
static inline void call_zeroFill_e20094C0_battle_state_tick_8007CA0(void) {
    clear_egfx_anim_states();
}

void clear_ePalette20097a0(void);
/* generated wrapper: palette_clearEPalette20097a0_80023A8 calls its typed function clear_ePalette20097a0 directly (C values, no guest registers) */
static inline void call_palette_clearEPalette20097a0_80023A8_battle_state_tick_8007CA0(void) {
    clear_ePalette20097a0();
}

/* register form: generated wrapper: battleSettings_802D2B2 has no typed C interface yet */
static inline u32 call_battleSettings_802D2B2(void) {
    GUEST_CALL(battleSettings_802D2B2);
    return R0;
}

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_state_tick_8007CA0(u32 battle_result) {
    store_battle_result(battle_result);
}

/* register form: generated wrapper: setByte_200AD04_803F4EC has no typed C interface yet */
static inline void call_setByte_200AD04_803F4EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(setByte_200AD04_803F4EC);
}

typedef struct {
    u32 r3;
    bool z, n, c, v;
} call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r4, r5, r6;
} call_battle_snapshotPlayerHP_800FAE0_result;
/* register form: generated wrapper: battle_snapshotPlayerHP_800FAE0 has no typed C interface yet */
static inline call_battle_snapshotPlayerHP_800FAE0_result call_battle_snapshotPlayerHP_800FAE0(void) {
    GUEST_CALL(battle_snapshotPlayerHP_800FAE0);
    return (call_battle_snapshotPlayerHP_800FAE0_result){R4, R5, R6};
}

void scan_alive_battle_actors(void);
/* generated wrapper: battle_scanAliveActorsNoWrite_800A86E calls its typed function scan_alive_battle_actors directly (C values, no guest registers) */
static inline void call_sub_800A86E(void) {
    scan_alive_battle_actors();
}

typedef struct {
    u32 r0, r3;
} call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){R0, R3};
}

/* register form: generated wrapper: SetCurPETNaviStatsHword has no typed C interface yet */
static inline void call_SetCurPETNaviStatsHword(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsHword);
}

typedef struct {
    u32 r1, r2, r4, r5, r6;
} call_callPossiblyGetBattleEmotion_8015B54_result;
BattleEmotion forward_battle_emotion(u32 alliance);
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 runs its typed function forward_battle_emotion directly; r4 to r6 are the values the callee leaves alone */
static inline call_callPossiblyGetBattleEmotion_8015B54_result call_callPossiblyGetBattleEmotion_8015B54(u32 r0) {
    BattleEmotion emotion = forward_battle_emotion(r0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result){emotion.transformation, emotion.mood, R4, R5, R6};
}

typedef struct {
    u32 r2, r3;
    bool c, v;
} call_SetCurPETNaviStatsByte_result;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result call_SetCurPETNaviStatsByte(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result){R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_result;
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* register form: generated wrapper: GetBattleNaviStatsByte runs its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (the adapter's statements, no GUEST_CALL) */
static inline call_GetBattleNaviStatsByte_result call_GetBattleNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    R0 = get_navi_stats_byte_GetBattleNaviStatsByte(R0, R1);
    return (call_GetBattleNaviStatsByte_result){R0, R6};
}

typedef struct {
    u32 r0;
} call_table_GetByte16Row_203EAE0_800AB3A_result;
/* register form: generated wrapper: table_GetByte16Row_203EAE0_800AB3A has no typed C interface yet */
static inline call_table_GetByte16Row_203EAE0_800AB3A_result call_table_GetByte16Row_203EAE0_800AB3A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(table_GetByte16Row_203EAE0_800AB3A);
    return (call_table_GetByte16Row_203EAE0_800AB3A_result){R0};
}

void update_slot_best_records(void);
/* generated wrapper: battle_updateSlotBestRecords_802C9B8 calls its typed function update_slot_best_records directly (C values, no guest registers) */
static inline void call_battle_updateSlotBestRecords_802C9B8(void) {
    update_slot_best_records();
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
    bool c, v;
} call_SetCurNaviHPToFull_result;
/* register form: generated wrapper: SetCurNaviHPToFull has no typed C interface yet */
static inline call_SetCurNaviHPToFull_result call_SetCurNaviHPToFull(void) {
    GUEST_CALL(SetCurNaviHPToFull);
    return (call_SetCurNaviHPToFull_result){R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_eStruct200A008_redrawOnDirtyFlags_802CA82_result;
/* register form: generated wrapper: eStruct200A008_redrawOnDirtyFlags_802CA82 has no typed C interface yet */
static inline call_eStruct200A008_redrawOnDirtyFlags_802CA82_result call_eStruct200A008_redrawOnDirtyFlags_802CA82(
    u32 r2) {
    R2 = r2;
    GUEST_CALL(eStruct200A008_redrawOnDirtyFlags_802CA82);
    return (call_eStruct200A008_redrawOnDirtyFlags_802CA82_result){R4, R5, R6, R7};
}

void zero_fill_palette_buffer(void);
/* generated wrapper: zeroFill_e20097A0 calls its typed function zero_fill_palette_buffer directly (C values, no guest registers) */
static inline void call_zeroFill_e20097A0(void) {
    zero_fill_palette_buffer();
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

/* register form: generated wrapper: battle_tickCustomScreenEffect_800A892 has no typed C interface yet */
static inline void call_battle_tickCustomScreenEffect_800A892(u32 r4, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_tickCustomScreenEffect_800A892);
}

void clear_flags32(u32 mask);
/* generated wrapper: clear_flags32_20093A4 calls its typed function clear_flags32 directly (C values, no guest registers) */
static inline void call_clear_flags32_20093A4(u32 mask) {
    clear_flags32(mask);
}

typedef struct {
    u32 r3;
    bool v;
} call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){R3, OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r10;
    bool z, n, c;
} call_SetPrimaryToolkitPointers_result_battle_state_tick_8007CA0;
/* register form: generated wrapper: SetPrimaryToolkitPointers has no typed C interface yet */
static inline call_SetPrimaryToolkitPointers_result_battle_state_tick_8007CA0
call_SetPrimaryToolkitPointers_battle_state_tick_8007CA0(void) {
    GUEST_CALL(SetPrimaryToolkitPointers);
    return (call_SetPrimaryToolkitPointers_result_battle_state_tick_8007CA0){
        R0, R1, R2, R3, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG()};
}

#define BATTLE_EFFECT_PLAYER_HP_SNAPSHOT 0x40
#define BATTLE_EFFECT_SKIP_NAVI_UPDATE   0x08
#define BATTLE_EFFECT_FULL_HP            0x10
#define BATTLE_EFFECT_CUSTOM_RESTART     0x400
#define BATTLE_EFFECT_KEEP_EMOTION       0x10000
#define BATTLE_EFFECT_FULL_HP_ON_LOSE    0x800000
#define BATTLE_EFFECT_FULL_FORM_ON_LOSE  0x1000
#define BATTLE_EFFECT_EMOTION_ON_LOSE    0x40000
#define BATTLE_EFFECT_FIXED_FORM_LEVEL   0x400000

#define BATTLE_RESULT_WIN      1
#define BATTLE_RESULT_LOSE     2
#define BATTLE_RESULT_ESCAPE   5
#define BATTLE_RESULT_STATE_9  9
#define BATTLE_RESULT_STATE_10 10

#define NAVI_STAT_HP_HWORD   0x40
#define NAVI_STAT_EMOTION    0x0E
#define NAVI_STAT_FORM_LEVEL 0x21
#define EMOTION_DEFAULT      0x80
#define MAX_FORM_LEVEL       3
#define BATTLE_COUNTER_MAX   0x11

void init_battle(BattleSettingsRecord *settings, bool keep_event_1735);

/* Clear the screen layers used by the battle before restarting it. */
static void clear_battle_screen(void) {
    call_SetDummyBGScrollCallbacks_battle_state_tick_8007CA0();
    call_zeroFill_e20094C0_battle_state_tick_8007CA0();
    call_palette_clearEPalette20097a0_80023A8_battle_state_tick_8007CA0();
}

/* Per-frame end-of-battle tick: handles custom-screen restarts, escape, and
 * writes the battle results (HP, emotion, form level) back to the PET navi. */
void battle_state_tick(BattleState *battle_state, u32 r9, u32 r11, u32 r12) {
    Toolkit *toolkit = call_musicGameState_8000784().r10;

    S2001c04 *s2001c04 = G(Toolkit, toolkit)->S2001c04_Ptr;
    u32 main_jumptable = (u32)(uintptr_t)toolkit->MainJumptableIndexPtr;
    GameState *game_state = G(Toolkit, toolkit)->GameStatePtr;

    /* Custom-screen restart handling */
    if (call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_CUSTOM_RESTART) {
        u32 state = call_battle_getStateByteNibbles_800A832().r0;
        if (state != BATTLE_RESULT_ESCAPE && state != BATTLE_RESULT_STATE_9 && state != BATTLE_RESULT_STATE_10) {
            u32 phase = call_battle_comparePhaseToCustCharge().r0;
            if (phase == 0) {
                /* Restart the battle, keeping the current phase step */
                clear_battle_screen();
                u32 step = LD32((u32)(uintptr_t)battle_state + oBattleState_RoundsWon);
                u32 settings = call_battleSettings_802D2B2();
                init_battle(G(BattleSettingsRecord, settings), false);
                ST32((u32)(uintptr_t)battle_state + oBattleState_RoundsWon, step);
                return;
            }
            u32 mode;
            if (phase == 2) {
                mode = 3;
            } else if (phase == 1) {
                mode = 1;
            } else {
                mode = 2;
            }
            call_setTwoStructs_800A840_battle_state_tick_8007CA0(mode);
        }
    }

    u32 result = call_battle_getStateByteNibbles_800A832().r0;
    if (result == BATTLE_RESULT_WIN) {
        u32 count = dword_2000B30.unk_00_u16;
        if (count < BATTLE_COUNTER_MAX) {
            dword_2000B30.unk_00_u16 = count + 1;
        }
    }

    if (result == BATTLE_RESULT_ESCAPE) {
        if (!(call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_SKIP_NAVI_UPDATE)) {
            call_setByte_200AD04_803F4EC(0);
            if (!call_TestEventFlagFromImmediate(0x17, 0x33).z) { /* EVENT_1733 set */
                clear_battle_screen();
                init_battle(battle_state->BattleSettings, true);
                return;
            }
        }
    } else {
        u32 redraw_arg; /* the r2 the last callee left behind, passed to the redraw */

        call_battle_snapshotPlayerHP_800FAE0();
        call_sub_800A86E();

        if (call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_PLAYER_HP_SNAPSHOT) {
            u32 navi = call_GetCurPETNavi().r0;
            u32 hp = battle_state->PlayerHPSnapshot;
            if (hp == 0) {
                hp = 1;
            }
            call_SetCurPETNaviStatsHword(navi, NAVI_STAT_HP_HWORD, hp);
        }

        u32 effects = call_GetBattleEffects_battle_state_tick_8007CA0();
        if (!(effects & BATTLE_EFFECT_SKIP_NAVI_UPDATE)) {
            /* Carry the battle emotion over to the PET navi */
            u32 emotion = EMOTION_DEFAULT;
            if (!(effects & BATTLE_EFFECT_KEEP_EMOTION)) {
                emotion = call_callPossiblyGetBattleEmotion_8015B54(battle_state->PlayerSide).r2;
            }
            call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0, NAVI_STAT_EMOTION, emotion);

            /* Form level: fixed at max, or raised by one if the table allows it */
            u32 level = MAX_FORM_LEVEL;
            if (!(call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_FIXED_FORM_LEVEL)) {
                u32 side = battle_state->PlayerSide;
                level = call_GetBattleNaviStatsByte(side, NAVI_STAT_FORM_LEVEL).r0;
                u32 row = call_table_GetByte16Row_203EAE0_800AB3A(battle_state->PlayerSide, 2).r0;
                if (row == 0 && (s32)level < MAX_FORM_LEVEL) {
                    level += 1;
                }
            }
            call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0, NAVI_STAT_FORM_LEVEL, level);

            if (call_battle_getStateByteNibbles_800A832().r0 == BATTLE_RESULT_WIN) {
                call_battle_updateSlotBestRecords_802C9B8();
            }

            s2001c04->EncounterStepAccumulator = 0;
            s2001c04->LastEncounterCheckSteps = 0;
        }

        call_battle_getStateByteNibbles_800A832_result nibbles = call_battle_getStateByteNibbles_800A832();
        redraw_arg = nibbles.r2;
        if (nibbles.r0 == BATTLE_RESULT_LOSE) {
            u32 lose_effects = call_GetBattleEffects_battle_state_tick_8007CA0();
            if (lose_effects & BATTLE_EFFECT_FULL_HP_ON_LOSE) {
                redraw_arg = call_SetCurNaviHPToFull().r2;
            }
            if (lose_effects & BATTLE_EFFECT_FULL_FORM_ON_LOSE) {
                redraw_arg =
                    call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0, NAVI_STAT_FORM_LEVEL, MAX_FORM_LEVEL).r2;
            }
            if (lose_effects & BATTLE_EFFECT_EMOTION_ON_LOSE) {
                redraw_arg =
                    call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0, NAVI_STAT_EMOTION, EMOTION_DEFAULT).r2;
            }
        }

        if (call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_FULL_HP) {
            redraw_arg = call_SetCurNaviHPToFull().r2;
        }

        call_eStruct200A008_redrawOnDirtyFlags_802CA82(redraw_arg);
    }

    /* Common end of tick: unpause and refresh the screen */
    game_state->BattlePaused = 0;
    call_zeroFill_e20097A0();
    call_SetRenderInfoLCDControl(0x40);
    call_battle_tickCustomScreenEffect_800A892((u32)(uintptr_t)s2001c04, main_jumptable, (u32)(uintptr_t)game_state, r9,
                                               r11, r12);
    call_clear_flags32_20093A4(1);
    call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, 0x22); /* EVENT_1722_BEAST_LINK_GATE_RELATED */
    battle_state->PauseFlag = 0;
    call_SetPrimaryToolkitPointers_battle_state_tick_8007CA0();
}

/* battle_state_tick_8007CA0(r5 = BattleState*, r10 = toolkit); r4..r7 restored as by the
 * original's push/pop, r8..r12 left by the callees. */
Next battle_state_tick_8007CA0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_state_tick(G(BattleState, R5), R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runFrame ── */
void sprite_set_render_flush_state(void);
void sprite_resetPaletteCount(void);
void update_sprites(void);
void render_object_sprites(void);
void update_battle_sprites(void);
void update_panels(void);
void run_flagged_callbacks(u32 entry_r4);
void update_cust_gauge_from_ai(void);
void reset_sprite_palette_count(void);
void switch_to_mode2(void);
void finish_queued_sprite_group(void);
u32 queue_all_oam_records(void);
u32 show_comm_error(BattleState *state, u16 *script_archive);
u32 fade_when_chatbox_idle(BattleState *state, u32 *fadeTimer, u32 *fadeParams, u32 *fadeSlot,
                           ChatFadeConditions *conditions);
void battle_init_next_state(Rec_battle_init_next_state_battleState *battleState, u32 musicArg);

enum {
    /* byte offsets into the state handler table */
    STEP_COMM_ERROR = 0,
    STEP_START_FADE = 4,
    STEP_NEXT_STATE = 8,
    /* frame-status byte value written at the end of every battle frame */
    BATTLE_FRAME_STATUS_DONE = 2
};

/* Runs the current state's handler, then the frame's sprite, panel, and OAM updates in order.
 * Returns the battle state address, which the comm-error handler may replace. */
static u32 run_battle_frame(Rec_run_battle_frame_state *state, u32 state_address, u16 *comm_error_script, u32 music_arg,
                            u32 fade_slot, u32 callback_arg, ChatFadeConditions *conditions) {
    /* The table index is a raw byte offset into the handler table (not scaled). */
    u32 state_index = state->Index_01;
    u32 handler_address = off_8007EAC[state_index / sizeof(*off_8007EAC)];

    switch (state_index) {
    case STEP_COMM_ERROR:
        state_address = show_comm_error((BattleState *)state, comm_error_script);
        break;
    case STEP_START_FADE: {
        u32 fade_timer = handler_address;
        u32 fade_params = music_arg;
        fade_when_chatbox_idle((BattleState *)state, &fade_timer, &fade_params, &fade_slot, conditions);
        break;
    }
    case STEP_NEXT_STATE:
        battle_init_next_state((Rec_battle_init_next_state_battleState *)state, music_arg);
        break;
    default: /* past the handler table: out of domain */
        break;
    }

    sprite_set_render_flush_state();
    sprite_resetPaletteCount();
    update_sprites();
    render_object_sprites();
    update_battle_sprites();
    update_panels();
    run_flagged_callbacks(callback_arg);
    update_cust_gauge_from_ai();
    reset_sprite_palette_count();
    switch_to_mode2();
    finish_queued_sprite_group();
    queue_all_oam_records();

    /* Mark the frame as done in the battle status byte. */
    eStruct203F7D8.Unk_01 = BATTLE_FRAME_STATUS_DONE;
    return state_address;
}

Next battle_runFrame(void) {
    u32 saved_r6 = R6, saved_r7 = R7;
    ChatFadeConditions conditions = {CARRY_FLAG(), OVERFLOW_FLAG()};
    R5 = run_battle_frame(G(Rec_run_battle_frame_state, R5), R5, G(u16, A_TextScriptCommError87370C0), R2, R3, R4,
                          &conditions);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_showCommError ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_substate_flag(void);
/* generated wrapper: battle_clearSubstateFlag_801FE64 calls its typed function clear_substate_flag directly (C values, no guest registers) */
static inline void call_battle_clearSubstateFlag_801FE64_battle_showCommError(void) {
    clear_substate_flag();
}

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_showCommError(u32 battle_result) {
    store_battle_result(battle_result);
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_showCommError(void) {
    return get_battle_effects_GetBattleEffects();
}

PauseBattleResult pause_battle(void);
void reset_comm_hardware(void);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
sub_80062EC_result run_sub_80062EC(u32 slot);
CurPETNaviInfo read_cur_pet_navi(void);

/* battle_showCommError (0x08007EB8): shows the comm-error text box and moves the
 * battle state to index 4. The script depends on the pet navi and battle effect bits. */

#define COMM_ERROR_FLAG_BITS       0x280000u
#define BATTLE_EFFECT_SUPPRESS_PET 0x200000u /* effect bit 21: pet navi ignored */
#define BATTLE_EFFECT_ALT_SCRIPT   0x8u      /* effect bit 3: use the 0x5C script range */
#define BATTLE_EFFECT_SLOT_BONUS   0x20u     /* effect bit 5: no +3 script offset */

enum {
    COMM_ERROR_SCRIPT_BASE = 0x5C,
    SCRIPTS_PER_PET_NAVI = 4,
    DEFAULT_SCRIPT_OFFSET = 3, /* added within a navi's scripts without the effect bit 5 */
    BATTLE_RESULT_COMM_ERROR = 5,
    BATTLE_STATE_AFTER_COMM_ERROR = 4
};

/* Pick the text script number from the effect bits and the current pet navi. */
static u32 comm_error_script_index(u32 effects, u32 petNavi) {
    u32 pet = petNavi;
    if ((effects & BATTLE_EFFECT_SUPPRESS_PET) != 0) {
        pet = 0;
    }
    if ((effects & BATTLE_EFFECT_ALT_SCRIPT) != 0) {
        return COMM_ERROR_SCRIPT_BASE + pet;
    }
    pet *= SCRIPTS_PER_PET_NAVI;
    if ((effects & BATTLE_EFFECT_SLOT_BONUS) == 0) {
        pet += DEFAULT_SCRIPT_OFFSET;
    }
    return pet;
}

/* Abort the battle with the comm-error message.
 * Returns the value the screen fade reset hands back for the battle state address. */
u32 show_comm_error(BattleState *state, u16 *script_archive) {
    pause_battle();
    reset_comm_hardware();
    call_battle_clearSubstateFlag_801FE64_battle_showCommError();
    flags_clear_bits_eStruct2035280(COMM_ERROR_FLAG_BITS);
    /* The hardware reset leaves the overflow flag clear. */
    run_update_handlers_dispatch_801DACC(COMM_ERROR_FLAG_BITS, false);
    call_setTwoStructs_800A840_battle_showCommError(BATTLE_RESULT_COMM_ERROR);
    sub_80062EC_result fade = run_sub_80062EC((uintptr_t)state);

    u32 petNavi = read_cur_pet_navi().navi;
    u32 effects = call_GetBattleEffects_battle_showCommError();
    u32 scriptIndex = comm_error_script_index(effects, petNavi);

    chatbox_runScript_impl(script_archive, scriptIndex);
    state->PhaseIndex = BATTLE_STATE_AFTER_COMM_ERROR;
    return fade.slot;
}

Next battle_showCommError(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = show_comm_error(G(BattleState, R5), G(u16, A_TextScriptCommError87370C0));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_startFadeWhenChatFlag80Clear_8007F14 ── */
/* The chatbox/cutscene flag that holds back the fade, the fade to start, and the battle phase that follows. */
enum {
    CHATBOX_FLAG_HOLDS_FADE = 0x80,
    BATTLE_END_FADE_TYPE = 0xC,
    BATTLE_END_FADE_STEP = 0x10,
    FIRST_FADE_SLOT = 0,
    PHASE_AFTER_FADE_START = 8
};

u32 chatbox_mask_eFlags(u32 flag_mask);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

/* The carry and overflow conditions the battle step leaves behind for its caller. */

/* While the chatbox flag is set, do nothing. Otherwise start a screen fade and advance the battle phase.
 * Returns the held chatbox flag, or the new phase. The fade values and the carry/overflow conditions are
 * left unchanged when no fade is started. */
u32 fade_when_chatbox_idle(BattleState *state, u32 *fadeTimer, u32 *fadeParams, u32 *fadeSlot,
                           ChatFadeConditions *conditions) {
    u32 heldFlags = chatbox_mask_eFlags(CHATBOX_FLAG_HOLDS_FADE);

    if (heldFlags != 0) {
        return heldFlags;
    }

    ScreenFadeResult fade = set_screen_fade(BATTLE_END_FADE_TYPE, BATTLE_END_FADE_STEP, FIRST_FADE_SLOT);
    state->PhaseIndex = PHASE_AFTER_FADE_START;

    *fadeTimer = fade.timer;
    *fadeParams = fade.fade_params;
    *fadeSlot = fade.slot_offset;

    /* Carry and overflow are those of the fade routine's last compare. */
    conditions->carry = fade.cmpLhs >= fade.cmpRhs;
    conditions->overflow = (((fade.cmpLhs ^ fade.cmpRhs) & (fade.cmpLhs ^ (fade.cmpLhs - fade.cmpRhs))) >> 31) != 0;

    return PHASE_AFTER_FADE_START;
}

/* battle_startFadeWhenChatFlag80Clear_8007F14(r5 = battle state) -> r0..r3, nz, c, v */
Next battle_startFadeWhenChatFlag80Clear_8007F14(void) {
    ChatFadeConditions conditions = {CARRY_FLAG(), OVERFLOW_FLAG()};
    R0 = fade_when_chatbox_idle(G(BattleState, R5), &R1, &R2, &R3, &conditions);
    cpu.c = conditions.carry;
    cpu.v = conditions.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_initNextState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_IsScreenFadeActive(void) {
    return screen_fade_active_flag();
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784_battle_initNextState(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in);
}

u32 free_object_types(u32 type_mask);
/* generated wrapper: FreeAllObjectsOfSpecifiedTypes calls its typed function free_object_types directly (C values, no guest registers) */
static inline void call_FreeAllObjectsOfSpecifiedTypes_battle_initNextState(u32 type_mask) {
    free_object_types(type_mask);
}

enum {
    STAGE_OBJECT_TYPES_MASK = 0x1A, /* object type bits freed when leaving this state */
    NEXT_BATTLE_STATE_INDEX = 8,    /* battle state machine: state to run next */
    NEXT_BATTLE_PHASE_INDEX = 4     /* phase within that state */
};

/* battle_initNextState: once the screen fade has finished, run the battle transition. Tears down the
 * stage objects, then moves the battle state machine on to its next state and resets the state phase. */
void battle_init_next_state(Rec_battle_init_next_state_battleState *battleState, u32 musicArg) {
    u32 fadeActive = call_IsScreenFadeActive();

    if (fadeActive != 0) {
        return;
    }

    call_musicGameState_8000784_battle_initNextState(0, musicArg);
    call_FreeAllObjectsOfSpecifiedTypes_battle_initNextState(STAGE_OBJECT_TYPES_MASK);

    /* Schedule the next battle state (battle_main -> dispatch -> state tick). */
    battleState->Index_00 = NEXT_BATTLE_STATE_INDEX;
    battleState->Index_01 = NEXT_BATTLE_PHASE_INDEX;
    battleState->StatePhaseAndInitFlag = 0;
}

Next battle_initNextState(void) {
    battle_init_next_state(G(Rec_battle_init_next_state_battleState, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_runPhaseHandlerAndDraw_8007F4E ── */
u32 fifo_clearWriteCounter(void);
void pause_and_fade_out(BattleState *battle_state);
void battle_request_state_transition(BattleState *battleState);
void sprite_set_render_flush_state(void);
void sprite_resetPaletteCount(void);
void update_sprites(void);
void render_object_sprites(void);
void update_battle_sprites(void);
void update_panels(void);
void run_flagged_callbacks(u32 entry_r4);
void update_cust_gauge_from_ai(void);
void reset_sprite_palette_count(void);
void switch_to_mode2(void);
void finish_queued_sprite_group(void);
u32 queue_all_oam_records(void);

enum {
    /* byte offsets of the state phase handlers */
    PHASE_PAUSE_AND_FADE_OUT = 0,
    PHASE_REQUEST_STATE_TRANSITION = 4,
    /* stored in byte 1 of eStruct203F7D8 once the frame has been drawn and queued */
    FRAME_FINISHED = 2
};

/* Run one frame of the battle state machine: reset the FIFO, run the handler for the
 * current state phase, then draw and queue all sprites and OAM entries. */
static void run_battle_state_frame(BattleState *battleState, u32 callbackArg) {
    fifo_clearWriteCounter();

    /* The phase is a byte offset into the handler table, not a scaled index. */
    switch (battleState->StatePhase) {
    case PHASE_PAUSE_AND_FADE_OUT:
        pause_and_fade_out(battleState);
        break;
    case PHASE_REQUEST_STATE_TRANSITION:
        battle_request_state_transition(battleState);
        break;
    default: /* no handler: outside the table */
        break;
    }

    sprite_set_render_flush_state();
    sprite_resetPaletteCount();
    update_sprites();
    render_object_sprites();
    update_battle_sprites();
    update_panels();
    run_flagged_callbacks(callbackArg);
    update_cust_gauge_from_ai();
    reset_sprite_palette_count();
    switch_to_mode2();
    finish_queued_sprite_group();
    queue_all_oam_records();

    /* Mark the frame as finished. */
    eStruct203F7D8.Unk_01 = FRAME_FINISHED;
}

Next battle_runPhaseHandlerAndDraw_8007F4E(void) {
    u32 state_address = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    run_battle_state_frame(G(BattleState, R5), R4);
    R5 = state_address;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pauseAndFadeOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PauseBattleResult pause_battle(void);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle(void) {
    pause_battle();
}

u32 clear_substate_flag(void);
/* generated wrapper: battle_clearSubstateFlag_801FE64 calls its typed function clear_substate_flag directly (C values, no guest registers) */
static inline void call_battle_clearSubstateFlag_801FE64(void) {
    clear_substate_flag();
}

sub_80062EC_result run_sub_80062EC(u32 slot);

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_IsScreenFadeActive_battle_pauseAndFadeOut(void) {
    return screen_fade_active_flag();
}

enum {
    PAUSE_FADE_OUT_ID = 0x0C,    /* screen fade used when the battle pauses */
    PAUSE_FADE_OUT_TIMER = 0x10, /* timer value given to that fade */
    FIRST_FADE_SLOT_OFFSET = 0,  /* the slot that IsScreenFadeActive checks */
    BATTLE_PHASE_AFTER_FADE = 4  /* battle phase entered once the fade is done */
};

/* Pause the battle and start the screen fade-out the first time through. Each later call waits for the
 * fade to finish, then moves the battle to its next phase. */
void pause_and_fade_out(BattleState *battle_state) {
    if (battle_state->SubPhaseInitFlag == 0) {
        /* First call: pause the battle, clear the substate, and start the fade-out. */
        call_PauseBattle();
        call_battle_clearSubstateFlag_801FE64();
        u32 state_address = (uintptr_t)battle_state;
        sub_80062EC_result reset = run_sub_80062EC(state_address);
        set_screen_fade(PAUSE_FADE_OUT_ID, PAUSE_FADE_OUT_TIMER, FIRST_FADE_SLOT_OFFSET);
        battle_state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
    }

    /* Wait until the fade is no longer active, then advance the battle phase. */
    if (call_IsScreenFadeActive_battle_pauseAndFadeOut() == 0) {
        battle_state->StatePhaseAndInitFlag = BATTLE_PHASE_AFTER_FADE;
    }
}

Next battle_pauseAndFadeOut(void) {
    u32 state_address = R5;
    pause_and_fade_out(G(BattleState, R5));
    R5 = state_address;
    RETURN_TO_CALLER();
}

/* ── battle_requestStateTransition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagByteRead read_eS200BC50_flag_byte(void);
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline u32 call_test0x200bc50_0x5_813D60C(void) {
    return read_eS200BC50_flag_byte().value;
}

enum {
    REQUESTED_BATTLE_STATE = 8,     /* main dispatcher index of the state being switched to */
    REQUESTED_BATTLE_STATE_TICK = 4 /* state tick handler index to start that state with */
};

/* Switch the battle engine to the requested state, unless the eS200BC50 flag byte is set. */
void battle_request_state_transition(BattleState *battleState) {
    u32 gateResult = call_test0x200bc50_0x5_813D60C();
    if (gateResult != 0) {
        return;
    }

    battleState->StateIndex = REQUESTED_BATTLE_STATE;      /* main dispatcher: state handler */
    battleState->PhaseIndex = REQUESTED_BATTLE_STATE_TICK; /* state tick handler */
    battleState->StatePhaseAndInitFlag = 0;
}

Next battle_requestStateTransition(void) {
    battle_request_state_transition(G(BattleState, R5));
    RETURN_TO_CALLER();
}
