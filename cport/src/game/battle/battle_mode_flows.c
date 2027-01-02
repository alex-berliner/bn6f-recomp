/*
 * battle/battle_mode_flows.c
 * The phase tables of the single battle modes: normal, virus battle, tutorial and mode 9.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_runBattlePhase_8009158 ── */
/* Battle state machine tick: runs the current state's phase handler (chosen through the
 * jump table at off_80091BC), then keeps the low-HP warning siren in step with the
 * player's HP: it starts when HP falls to a quarter of max or below and stops again
 * once HP climbs back above that. */

/* GetBattleEffects() bit that enables the low-HP warning check */
#define BATTLE_EFFECTS_LOW_HP_WARNING 0x8

/* Sound ids used by the warning (both sound calls take 0x1F as their first argument) */
#define SOUND_LOW_HP_WARNING 0x11A /* looping low-HP siren          */
#define SOUND_LOW_HP_OFF     0x100 /* stops the siren               */

/* register form: calls one of the battle state phase handlers from the jump table at
 * off_80091BC outside this file, which have no typed C interface yet. The index field
 * holds a byte offset into the table (4 * state number), and the original passes it in
 * r0 before branching through the table entry. */
static void run_state_phase_handler(u32 table_offset) {
    R0 = table_offset;
    switch (table_offset) {
    case 0x00:
        GUEST_CALL(battle_runBattleIntroSpawnStep_80091F0);
        break;
    case 0x04:
        GUEST_CALL(battle_dispatchStatePhase_80092A0);
        break;
    case 0x08:
        GUEST_CALL(battle_endSequenceTickAndAdvance_8009338);
        break;
    case 0x0C:
        GUEST_CALL(battle_stepRunAndDecideResult_800938A);
        break;
    case 0x10:
        GUEST_CALL(battle_DispatchStatePhase_800945C);
        break;
    case 0x14:
        GUEST_CALL(battle_initFadeToBattleResult_80094DA);
        break;
    case 0x18:
        GUEST_CALL(battle_tutFullSynchroTextStep);
        break;
    case 0x1C:
        GUEST_CALL(battle_dadCybeastTutStep_8009552);
        break;
    case 0x20:
        GUEST_CALL(battle_playShukoTutorialThenAdvance_8009594);
        break;
    case 0x24:
        GUEST_CALL(battle_stateNaviCommErrorMsg);
        break;
    default:
        break; /* out of range: never happens, the index is always 0..9 * 4 */
    }
}

/* register form: calls GetBattleEffects outside this file, which has no typed C interface yet */
static u32 get_battle_effects(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

/* register form: calls battle_preUpdateAndGetPlayerObject_80103EC outside this file, which has no typed C interface yet */
static BattleObject *preupdate_and_get_player_object(void) {
    GUEST_CALL(battle_preUpdateAndGetPlayerObject_80103EC);
    return G(BattleObject, R0);
}

/* register form: calls sound_800065A outside this file, which has no typed C interface yet */
static void sound_setup_800065A(u32 channel, u32 param, u32 pitch) {
    R0 = channel;
    R1 = param;
    R2 = pitch;
    GUEST_CALL(sound_800065A);
}

/* register form: calls sound_dispatchSmashHandler_8000672 outside this file, which has no typed C interface yet */
static void sound_play_8000672(u32 channel, u32 sound_id) {
    R0 = channel;
    R1 = sound_id;
    GUEST_CALL(sound_dispatchSmashHandler_8000672);
}

/* register form: the battle state pointer is carried in r5 and the guest callees above
 * (the phase handler in particular) may leave an updated pointer there; the original
 * addresses the low-HP flag through r5, so the current value can only be had from the
 * register itself */
static BattleState *battle_state_in_r5(void) {
    return G(BattleState, R5);
}

static void battle_state_update(BattleState *battle_state) {
    run_state_phase_handler(battle_state->PhaseIndex);

    if ((get_battle_effects() & BATTLE_EFFECTS_LOW_HP_WARNING) == 0) {
        return;
    }

    BattleObject *player = preupdate_and_get_player_object();
    u16 hp = player->HP;
    u16 quarter_max = player->MaxHP / 4;

    battle_state = battle_state_in_r5();
    u16 warning_active = battle_state->LowHPAlertTimers; /* 1 while the siren plays */

    if (hp > quarter_max) {
        if (warning_active == 0) {
            return; /* warning not playing, nothing to stop */
        }
        battle_state->LowHPAlertTimers = 0;
        sound_setup_800065A(0x1F, 0xFFFF, 0); /* release the warning tone */
        sound_play_8000672(0x1F, SOUND_LOW_HP_OFF);
    } else {
        if (warning_active != 0) {
            return; /* warning already playing */
        }
        battle_state->LowHPAlertTimers = 1;
        sound_setup_800065A(0x1F, 0xFFFF, 0x100); /* arm the warning tone */
        sound_play_8000672(0x1F, SOUND_LOW_HP_WARNING);
    }
}

/* battle_runBattlePhase_8009158(r5 = battle state) -> no computed outputs: r2..r6 and r8..r12 carry
 * whatever the phase handler and the sound calls left in them */
Next battle_runBattlePhase_8009158(void) {
    battle_state_update(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runBattleIntroSpawnStep_80091F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_runBattleIntroSpawnStep_80091F0(void) {
    return get_battle_effects_GetBattleEffects();
}

void spawn_type4_with_active_flag(u32 x, u32 y, u32 z, u32 params);
HeldChipRollResult spawn_enemy_objects(BattleState *battle_state);

PauseBattleResult pause_battle(void);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle_battle_runBattleIntroSpawnStep_80091F0(void) {
    pause_battle();
}

void apply_navi_stat_table_entry(void);
/* generated wrapper: battle_applyNaviStatTableEntry_8014178 calls its typed function apply_navi_stat_table_entry directly (C values, no guest registers) */
static inline void call_battle_applyNaviStatTableEntry_8014178_battle_runBattleIntroSpawnStep_80091F0(void) {
    apply_navi_stat_table_entry();
}

play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);
void run_task484_frame(void);

u32 read_alliance_permission_flags(void);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A_battle_runBattleIntroSpawnStep_80091F0(void) {
    return read_alliance_permission_flags();
}

void run_selected_routines(u32 mask);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

/* bn6f battle_runBattleIntroSpawnStep_80091F0 (0x080091F0). */

#define BATTLE_EFFECT_BIT_400                            0x400u /* GetBattleEffects bit: advance the stage 4 event counter */
#define BATTLE_EFFECT_BIT_8                              0x8u  /* GetBattleEffects bit: use the fixed intro song */
#define SONG_BATTLE_INTRO                                0x15u /* song used when BATTLE_EFFECT_BIT_8 is set */
#define SONG_NONE_battle_runBattleIntroSpawnStep_80091F0 0x63u /* sentinel: skip PlayMusic entirely */
#define BATTLE_INTRO_PHASE_DONE                          4u    /* StatePhase value once the intro task has run */
#define BATTLE_INTRO_INDEX_DEFAULT                       4u
#define BATTLE_INTRO_INDEX_EVENT                         0x24u /* phase index used when event flag 0x1735 is set */
#define INTRO_FINISHED_BIT                               0x2u  /* battle state flag: the intro is over */
#define INTRO_SKIP_FLAG_HIGH                             0x17u /* event flag 0x1735, high byte */
#define INTRO_SKIP_FLAG_LOW                              0x35u /* event flag 0x1735, low byte */

/* Runs one step of the battle intro. Frame 1 spawns the battle objects and starts the intro
 * music. Later frames wait for the intro state, then pick the next battle phase.
 * The two offsets are updated by the enemy spawn on the first frame, and by the request and
 * event flag calls once the intro is over; otherwise they stay as they are. */
void battle_intro_spawn_step(u32 spawn_y, u32 spawn_z, u32 spawn_params, BattleState *battle, u32 setup_value,
                             u32 *seed_or_ai_offset, u32 *sign_or_version_offset) {
    if (battle->SubPhaseInitFlag != 0) {
        /* Later frames: wait for the intro state, then move on. */
        if (battle->StatePhase == 0) {
            run_task484_frame();
            battle->StatePhase = BATTLE_INTRO_PHASE_DONE;
        }

        if ((call_battle_getStateUnk5c_800139A_battle_runBattleIntroSpawnStep_80091F0() & INTRO_FINISHED_BIT) == 0) {
            return;
        }

        run_selected_routines(1);
        SetRequestBitsResult request = set_request_bits_eStruct2035280_SetRequestBits_801BECC(1);
        *seed_or_ai_offset = request.bits;

        EventFlagByte event_flag = story_flag_test_from_immediate(INTRO_SKIP_FLAG_HIGH, INTRO_SKIP_FLAG_LOW);
        *sign_or_version_offset = event_flag.address;

        u32 next_index = BATTLE_INTRO_INDEX_DEFAULT;
        if ((event_flag.value & event_flag.mask) != 0) {
            next_index = BATTLE_INTRO_INDEX_EVENT;
        }

        battle->PhaseIndex = next_index;
        battle->StatePhaseAndInitFlag = 0;
        return;
    }

    /* First frame: spawn the battle objects and start the intro music. */
    u32 effects = call_GetBattleEffects_battle_runBattleIntroSpawnStep_80091F0();
    u32 event_count;

    if (effects & BATTLE_EFFECT_BIT_400) {
        event_count = battle->State4EventCount + 1;
        battle->State4EventCount = event_count;
    } else {
        event_count = battle->BattleSettings->EventCount;
        battle->State4EventCount = event_count;
    }

    spawn_type4_with_active_flag(event_count, spawn_y, spawn_z, spawn_params);

    HeldChipRollResult roll = spawn_enemy_objects(battle);
    *sign_or_version_offset = roll.sign_or_version_offset;
    *seed_or_ai_offset = roll.seed_or_ai_offset;

    call_PauseBattle_battle_runBattleIntroSpawnStep_80091F0();
    call_battle_applyNaviStatTableEntry_8014178_battle_runBattleIntroSpawnStep_80091F0();

    u32 effects_after = call_GetBattleEffects_battle_runBattleIntroSpawnStep_80091F0();
    u32 song;
    if (effects_after & BATTLE_EFFECT_BIT_8) {
        song = SONG_BATTLE_INTRO;
    } else {
        song = battle->BattleSettings->Song;
    }

    if (song != SONG_NONE_battle_runBattleIntroSpawnStep_80091F0) {
        play_music_result music =
            play_music_PlayMusic(song, roll.seed_or_ai_offset, 0, roll.seed_or_ai_offset, roll.sign_or_version_offset);
        *seed_or_ai_offset = music.preserved_2;
        *sign_or_version_offset = music.preserved_3;
    }

    battle->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
}

/* Entry point: r2 r3 r4 r5 are the arguments. r4, r6 and r7 are restored to their entry values. */
Next battle_runBattleIntroSpawnStep_80091F0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    battle_intro_spawn_step(R2, R3, R4, G(BattleState, R5), R7, &R2, &R3);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── task484_RunFrame_800927C ── */
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);

void init_battle_scene_battle_initSceneStart_801E5F8(void);
/* generated wrapper: battle_initSceneStart_801E5F8 calls its typed function init_battle_scene_battle_initSceneStart_801E5F8 directly (C values, no guest registers) */
static inline void call_battle_initSceneStart_801E5F8(void) {
    init_battle_scene_battle_initSceneStart_801E5F8();
}

void battle_setupSceneFrame(void);
/* generated wrapper: battle_sceneFrameSetup_801DA24 calls its typed function battle_setupSceneFrame directly (C values, no guest registers) */
static inline void call_battle_sceneFrameSetup_801DA24_task484_RunFrame_800927C(void) {
    battle_setupSceneFrame();
}

void post_battle_event(u32 event_kind, u32 event_arg);
/* generated wrapper: battle_eStruct2035280_postEvent_801E0A0 calls its typed function post_battle_event directly (C values, no guest registers) */
static inline void call_battle_eStruct2035280_postEvent_801E0A0_task484_RunFrame_800927C(u32 event_kind,
                                                                                         u32 event_arg) {
    post_battle_event(event_kind, event_arg);
}

enum {
    /* battle scene request bits that this frame function raises and dispatches */
    RUN_FRAME_REQUEST_BITS = 0x484
};

/* Runs one frame of task 0x484: raises its battle scene request bits, runs the
 * setup routines they select, starts the battle scene, does the per-frame scene
 * setup, then posts a battle event with arguments (0, 0). */
void run_task484_frame(void) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(RUN_FRAME_REQUEST_BITS);
    run_selected_routines(RUN_FRAME_REQUEST_BITS);
    call_battle_initSceneStart_801E5F8();
    call_battle_sceneFrameSetup_801DA24_task484_RunFrame_800927C();
    call_battle_eStruct2035280_postEvent_801E0A0_task484_RunFrame_800927C(0, 0);
}

Next task484_RunFrame_800927C(void) {
    run_task484_frame();
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStatePhase_80092A0 ── */
/* the handlers of off_80092B4 (typed functions, called directly) */
void battle_countdownOrAdvance(BattleState *battle);
void battle_stateIntroEffectWait_body(BattleState *state, u32 effectArg2, u32 effectArg3);
void phase_delay_to_state8(BattleState *state);
/* Selectors of off_80092B4 (a byte offset; the ROM words, in order: 0x080092c1, 0x080092f1, 0x08009315). */
enum {
    RUN_BATTLE_RUN_STATE4_COUNTDOWN_OR_ADVANCE_80092C0 = 0,
    RUN_BATTLE_STATE_INTRO_EFFECT_WAIT = 4,
    RUN_BATTLE_PHASE_DELAY_TO_STATE8 = 8,
};

/* Looks up the handler for the battle's current state phase in the phase table and runs it.
 * The table is indexed by the raw phase byte, so each entry is 4 bytes at table + phase. */
void dispatch_state_phase(BattleState *battle_state, u32 effectArg2, u32 effectArg3) {
    u32 phase = battle_state->StatePhase;
    switch (phase) {
    case RUN_BATTLE_RUN_STATE4_COUNTDOWN_OR_ADVANCE_80092C0:
        battle_countdownOrAdvance(battle_state);
        break;
    case RUN_BATTLE_STATE_INTRO_EFFECT_WAIT:
        battle_stateIntroEffectWait_body(battle_state, effectArg2, effectArg3);
        break;
    case RUN_BATTLE_PHASE_DELAY_TO_STATE8:
        phase_delay_to_state8(battle_state);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x78e8b500) */
        break;
    }
}

/* Starting the intro effect leaves its last argument behind; the other steps keep the value from before. */
static u32 intro_effect_argument_or(u32 kept_value, const BattleState *battle, u32 effect_argument) {
    bool starts_effect = battle->StatePhase == RUN_BATTLE_STATE_INTRO_EFFECT_WAIT && battle->SubPhaseInitFlag == 0;
    return starts_effect ? effect_argument : kept_value;
}

/* battle_dispatchStatePhase_80092A0 (0x080092A0): dispatch on the battle's state phase.
 * The handler's results are not returned here; the registers it leaves behind are the outputs. */
Next battle_dispatchStatePhase_80092A0(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 left_r4 = intro_effect_argument_or(R4, G(BattleState, R5), R3);
    dispatch_state_phase(G(BattleState, R5), R2, R3);
    R4 = left_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runState4CountdownOrAdvance_80092C0 ── */
/* Battle state 4 countdown/advance step. */

/* Frames the battle state 4 countdown runs before it advances. */
enum { STATE4_COUNTDOWN_FRAMES = 10 };

/* Battle phase written when the countdown finishes. */
enum { BATTLE_PHASE_STATE4_COUNTDOWN_DONE = 4 };

/* Battle state index the flow moves to when nothing is pending. */
enum { BATTLE_STATE_INDEX_ADVANCE = 8 };

/* While SubPhaseInitFlag is set, count CountdownTimer down; when it runs out,
 * move StatePhaseAndInitFlag to the countdown-done phase. Otherwise, if
 * State4EventCount is nonzero, start the countdown; if it is zero, advance to
 * state index 8. */
void battle_countdownOrAdvance(BattleState *battle) {
    if (battle->SubPhaseInitFlag != 0) {
        /* Count down one tick; the timer is still running while it was nonzero. */
        if (battle->CountdownTimer-- != 0) {
            return;
        }
        battle->StatePhaseAndInitFlag = BATTLE_PHASE_STATE4_COUNTDOWN_DONE;
        return;
    }

    if (battle->State4EventCount != 0) {
        battle->CountdownTimer = STATE4_COUNTDOWN_FRAMES;
        battle->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
    } else {
        battle->PhaseIndex = BATTLE_STATE_INDEX_ADVANCE;
        battle->StatePhaseAndInitFlag = 0;
    }
}

/* battle_runState4CountdownOrAdvance_80092C0(r5 = battle state) */
Next battle_runState4CountdownOrAdvance_80092C0(void) {
    battle_countdownOrAdvance(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateIntroEffectWait ── */
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

CrossNetCheck check_cross_net_battle_ready(bool overflow_in);

enum {
    /* Phase the battle state moves to once the intro effect has finished waiting. */
    BATTLE_PHASE_AFTER_INTRO_EFFECT = 8,
    /* Kind of effect the intro asks the dispatcher to start. */
    STATE_INTRO_EFFECT_KIND = 0
};

/* Values the effect dispatch hands on; both stay as they were on frames without a dispatch. */
typedef struct {
    u32 dispatchValue;  /* value the dispatch produces alongside its status */
    u32 dispatchSource; /* last argument the dispatch was given */
} StateIntroEffectResult;

/* Intro-effect wait state. On the first visit, plays the kind-effect dispatch for
 * the state's event count and moves the sub-phase to 4. On later visits it waits
 * until the cross-net battle is ready, then advances the state to the phase above.
 * The effectArg values are forwarded unchanged to the dispatch. */
static StateIntroEffectResult run_intro_effect_wait(BattleState *state, u32 effectArg2, u32 effectArg3,
                                                    u32 previousSource) {
    StateIntroEffectResult result = {effectArg3, previousSource};
    u8 subPhaseInit = state->SubPhaseInitFlag;

    if (subPhaseInit == 0) {
        /* First visit: dispatch the intro effect for this event count. */
        u8 eventCount = state->State4EventCount;
        KindEffectResult effect =
            dispatch_kind_effect(STATE_INTRO_EFFECT_KIND, eventCount, effectArg2, effectArg3, false);
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        result.dispatchValue = effect.effect_arg3;
        result.dispatchSource = effectArg3;
        return result;
    }

    /* Later visits: wait for the cross-net battle to become ready. */
    if (check_cross_net_battle_ready(false).status != 0) {
        return result;
    }

    state->StatePhaseAndInitFlag = BATTLE_PHASE_AFTER_INTRO_EFFECT;
    return result;
}

void battle_stateIntroEffectWait_body(BattleState *state, u32 effectArg2, u32 effectArg3) {
    run_intro_effect_wait(state, effectArg2, effectArg3, 0);
}

/* battle_stateIntroEffectWait: the state's guest address and the effect dispatch values are the inputs.
 * The dispatch can disturb the preserved registers, so they are held across the call. */
Next battle_stateIntroEffectWait(void) {
    u32 stateAddress = R5, saved6 = R6, saved7 = R7;
    StateIntroEffectResult result = run_intro_effect_wait(G(BattleState, stateAddress), R2, R3, R4);
    R3 = result.dispatchValue;
    R4 = result.dispatchSource;
    R5 = stateAddress, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_phaseDelayToState8 ── */
/* battle_phaseDelayToState8 (0x08009314), bn6f.
 * Counts down a delay. On the first call it arms a 10-frame countdown and
 * sets the sub-phase init flag to 4. Each later call decrements the timer.
 * When the timer goes below zero, it moves the battle state to index 8 and
 * clears the phase/init word. */

#define DELAY_FRAMES_INITIAL 10
#define NEXT_STATE_INDEX     8

void phase_delay_to_state8(BattleState *state) {
    if (state->SubPhaseInitFlag == 0) {
        /* First call: arm the countdown and mark the sub-phase as counting. */
        state->CountdownTimer = DELAY_FRAMES_INITIAL;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    /* Later calls: tick the countdown. The check for expiry is a sign test on
     * the decremented value, so it must be done on a signed value. */
    s32 remaining = state->CountdownTimer - 1;
    state->CountdownTimer = remaining;
    if (remaining >= 0) {
        return;
    }

    /* Countdown expired: advance to state index 8 and clear the phase word. */
    state->PhaseIndex = NEXT_STATE_INDEX;
    state->StatePhaseAndInitFlag = 0;
}

/* battle_phaseDelayToState8: the battle state pointer is passed in. No outputs. */
Next battle_phaseDelayToState8(void) {
    phase_delay_to_state8(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_endSequenceTickAndAdvance_8009338 ── */
BattleState *set_battle_state_flags(u32 flags);
u32 init_custom_screen(BattleState *actor);
u32 step_custom_screen(u32 caller_value, u32 *second, u32 *third);
u32 battle_state_goto_phase14(void);
PlayerSearch search_player_actor(u32 alliance, u32 version);

enum {
    CUSTOM_SCREEN_BATTLE_FLAG = 4,
    CUSTOM_SCREEN_SET_UP = 1,
    /* what the custom screen's step answers */
    CUSTOM_SCREEN_OPEN = 0,
    CUSTOM_SCREEN_GOTO_PHASE_14 = 2,
    PHASE_AFTER_CUSTOM_SCREEN = 12
};

/* One frame of the phase that shows the custom screen: the first one sets it up. When it closes, both sides' players
 * may not use Beast Out for a moment, and the battle goes on. */
void battle_sub_phase_step(BattleState *state) {
    u32 row, tile; /* what drawing the screen leaves: nobody needs it here */

    if (state->SubPhaseInitFlag == 0) {
        set_battle_state_flags(CUSTOM_SCREEN_BATTLE_FLAG);
        state->SubPhaseInitFlag = CUSTOM_SCREEN_SET_UP;
        init_custom_screen(state);
    }

    switch (step_custom_screen((uintptr_t)state, &row, &tile)) {
    case CUSTOM_SCREEN_OPEN:
        return;
    case CUSTOM_SCREEN_GOTO_PHASE_14:
        battle_state_goto_phase14();
        return;
    default:
        break;
    }

    for (u32 alliance = 0; alliance <= 1; alliance++) {
        BattleObject *player = search_player_actor(alliance, 0).found.actor;
        if (player != NULL) {
            player->AIDataPtr->BeastOutLockoutTimer = 1;
        }
    }
    state->PhaseIndex = PHASE_AFTER_CUSTOM_SCREEN;
    state->StatePhaseAndInitFlag = 0;
}

/* battle_endSequenceTickAndAdvance_8009338(r5 = battle state) */
Next battle_endSequenceTickAndAdvance_8009338(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_sub_phase_step(G(BattleState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stepRunAndDecideResult_800938A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_dword_203CA70_record(void);

u32 dispatch_battle_object_state_battle_runMainStep_800801C(u32 *shuffle_value, u32 *unmet_cost);

CallerRegs_someChipHandValidationHappensHere_800B090 validate_hand_chip(u32 firstKept, u32 secondKept, u32 thirdKept);

u32 set_player_object_end_byte(u8 value);
/* generated wrapper: eStruct200A008_setUnk03 calls its typed function set_player_object_end_byte directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk03(u32 value) {
    set_player_object_end_byte((u8)value);
}

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840(u32 battle_result) {
    store_battle_result(battle_result);
}

BattleScoreResult battle_bustingLevelCategoryForEffect(void);

void set_ow_player_object_end(u8 value);
/* generated wrapper: eStruct200A008_setUnk00 calls its typed function set_ow_player_object_end directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk00(u32 value) {
    set_ow_player_object_end((u8)value);
}

u32 scan_pending_event_flags(u32 *flag_address);

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_stepRunAndDecideResult_800938A(void) {
    return get_battle_mode();
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_stepRunAndDecideResult_800938A(void) {
    return get_battle_effects_GetBattleEffects();
}

CustChargeCompare compare_phase_to_cust_charge(void);
/* generated wrapper: battle_comparePhaseToCustCharge calls its typed function compare_phase_to_cust_charge directly (C values, no guest registers) */
static inline u32 call_battle_comparePhaseToCustCharge_battle_stepRunAndDecideResult_800938A(void) {
    return compare_phase_to_cust_charge().result;
}

/* Values written to oBattleState_PhaseIndex when the battle step ends */
#define BATTLE_INDEX_CHIP_HAND_RESULT 0x08 /* the main step reported the chip-hand outcome */
#define BATTLE_INDEX_FULL_SYNCHRO     0x10
#define BATTLE_INDEX_DEFAULT_RESULT   0x14
#define BATTLE_INDEX_MODE_4_RESULT    0x18
#define BATTLE_INDEX_MODE_5_RESULT    0x1C
#define BATTLE_INDEX_MODE_8_RESULT    0x20

enum {
    /* outcome reported by the battle main step */
    BATTLE_OUTCOME_UNDECIDED = 0,
    BATTLE_OUTCOME_WON = 1,
    BATTLE_OUTCOME_LOST = 2,
    BATTLE_OUTCOME_CHIP_HAND = 6,

    /* battle modes that have a result state of their own */
    BATTLE_MODE_FIRST_SPECIAL = 4,
    BATTLE_MODE_SECOND_SPECIAL = 5,
    BATTLE_MODE_THIRD_SPECIAL = 8,

    /* battle-effect bits */
    EFFECT_ALLOWS_SYNCHRO_RESULT = 0x2,
    EFFECT_ALLOWS_LOSS_SYNCHRO_RESULT = 0x8,
    EFFECT_CHECKS_CUST_CHARGE = 0x400,

    /* gauge comparisons that fall back to the default result */
    CUST_COMPARE_DEFAULT_FIRST = 0,
    CUST_COMPARE_DEFAULT_SECOND = 2
};

/* Leave the battle step: set the next state index and reset phase + init flag. */
static void leave_battle_step(BattleState *state, u32 next_index) {
    state->PhaseIndex = next_index;
    state->StatePhaseAndInitFlag = 0;
}

/* With the cust-charge effect set, the result depends on the custom gauge. */
static u32 index_after_cust_charge_check(u32 effects) {
    if ((effects & EFFECT_CHECKS_CUST_CHARGE) == 0) {
        return BATTLE_INDEX_FULL_SYNCHRO;
    }
    u32 cmp = call_battle_comparePhaseToCustCharge_battle_stepRunAndDecideResult_800938A();
    if (cmp == CUST_COMPARE_DEFAULT_FIRST || cmp == CUST_COMPARE_DEFAULT_SECOND) {
        return BATTLE_INDEX_DEFAULT_RESULT;
    }
    return BATTLE_INDEX_FULL_SYNCHRO;
}

/* Record the busting level category for this outcome (won or lost). */
static void record_busting_level(BattleState *state, u32 outcome) {
    call_setTwoStructs_800A840(outcome);
    u32 category = battle_bustingLevelCategoryForEffect().score;
    state->BustingLevelCategory = category;
    call_eStruct200A008_setUnk00(category);
}

/* Battle won: pick the next state index from the battle mode and effects.
 * flag_address receives the address of the last pending event flag raised; left alone when there is none. */
static u32 next_index_won(u32 *flag_address) {
    scan_pending_event_flags(flag_address);
    u32 mode = call_GetBattleMode_battle_stepRunAndDecideResult_800938A();
    if (mode == BATTLE_MODE_FIRST_SPECIAL) {
        return BATTLE_INDEX_MODE_4_RESULT;
    }
    if (mode == BATTLE_MODE_SECOND_SPECIAL) {
        return BATTLE_INDEX_MODE_5_RESULT;
    }
    if (mode == BATTLE_MODE_THIRD_SPECIAL) {
        return BATTLE_INDEX_MODE_8_RESULT;
    }
    if ((call_GetBattleEffects_battle_stepRunAndDecideResult_800938A() & EFFECT_ALLOWS_SYNCHRO_RESULT) == 0) {
        return BATTLE_INDEX_DEFAULT_RESULT;
    }
    return index_after_cust_charge_check(call_GetBattleEffects_battle_stepRunAndDecideResult_800938A());
}

/* Battle lost: needs two battle effects for anything but the default result. */
static u32 next_index_lost(void) {
    u32 effects = call_GetBattleEffects_battle_stepRunAndDecideResult_800938A();
    if ((effects & EFFECT_ALLOWS_LOSS_SYNCHRO_RESULT) == 0 || (effects & EFFECT_ALLOWS_SYNCHRO_RESULT) == 0) {
        return BATTLE_INDEX_DEFAULT_RESULT;
    }
    return index_after_cust_charge_check(effects);
}

/* Run one main battle step and, once it reports an outcome, decide the next
 * battle state. next_state receives the chosen state index when one is decided
 * here; otherwise it holds what the main step left there.
 * flag_address: also used by the main step; see next_index_won. */
static void step_run_and_decide_result(BattleState *state, u32 *flag_address, u32 *next_state) {
    if (state->SubPhaseInitFlag == 0) {
        clear_dword_203CA70_record();
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
    }

    u32 outcome = dispatch_battle_object_state_battle_runMainStep_800801C(flag_address, next_state);
    /* the hand check leaves the outcome as the main step reported it */
    validate_hand_chip(outcome, 0, *next_state);

    if (outcome == BATTLE_OUTCOME_CHIP_HAND) {
        leave_battle_step(state, BATTLE_INDEX_CHIP_HAND_RESULT);
        return;
    }
    if (outcome == BATTLE_OUTCOME_UNDECIDED) {
        return; /* battle still running */
    }

    call_eStruct200A008_setUnk03(state->BattlePhase);

    u32 next_index;
    if (outcome == BATTLE_OUTCOME_WON) {
        record_busting_level(state, BATTLE_OUTCOME_WON);
        next_index = next_index_won(flag_address);
    } else if (outcome == BATTLE_OUTCOME_LOST) {
        record_busting_level(state, BATTLE_OUTCOME_LOST);
        next_index = next_index_lost();
    } else {
        next_index = BATTLE_INDEX_DEFAULT_RESULT;
    }

    leave_battle_step(state, next_index);
    *next_state = next_index;
}

/* battle_stepRunAndDecideResult_800938A(r5 = battle state, r2 r3 r4 r6 passed on) -> r2 r3 */
Next battle_stepRunAndDecideResult_800938A(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* the original pushes/pops r4 around its calls */
    u32 battle_state = R5;
    step_run_and_decide_result(G(BattleState, battle_state), &R3, &R2);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    R5 = battle_state;
    RETURN_TO_CALLER();
}

/* ── battle_DispatchStatePhase_800945C ── */
void battle_waitLinkSyncStep(BattleState *battle, Rec_busting_update_base *result_record, u32 *sync_value, u32 *sync_id,
                             u32 *surviving_value);
u32 run_chip_select_battle_phase(BattleState *battle);

/* Selectors of off_8009470 (a byte offset; the ROM words, in order: 0x08009479, 0x080094b7). */
enum {
    RUN_BATTLE_WAIT_LINK_SYNC = 0,
    RUN_BATTLE_UPDATE_CHIP_SELECT_INIT = 4,
};

/* Run the handler of the current chip select phase. The selector is a byte offset into the handler table. */
static void battle_dispatch_state_phase(BattleState *battleState) {
    /* what the handlers leave in these is not read after the call */
    u32 sync_value = 0;
    u32 sync_id = 0;
    u32 surviving_value = 0;
    switch (battleState->StatePhase) {
    case RUN_BATTLE_WAIT_LINK_SYNC:
        battle_waitLinkSyncStep(battleState, dword_203CBE4, &sync_value, &sync_id, &surviving_value);
        break;
    case RUN_BATTLE_UPDATE_CHIP_SELECT_INIT:
        run_chip_select_battle_phase(battleState);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_DispatchStatePhase_800945C(r5 = the object) */
Next battle_DispatchStatePhase_800945C(void) {
    u32 saved_r5 = R5;
    battle_dispatch_state_phase(G(BattleState, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_waitLinkSync_8009478 ── */
u32 prepare_and_request_battle_mode(Rec_busting_update_base *result_record);
TrackedIdMatch match_tracked_ids(u32 id);

void battle_resetLinkSyncFlags(void);
/* generated wrapper: battle_resetLinkSyncFlags_800B460 calls its typed function battle_resetLinkSyncFlags directly (C values, no guest registers) */
static inline void call_battle_resetLinkSyncFlags_800B460(void) {
    battle_resetLinkSyncFlags();
}

EffectSlotSync restore_records_and_sync_slot(u32 class_count, u32 *source_address, u32 *dest_address, bool overflow_in);
/* generated wrapper: battle_restoreLinkResultRecords_800B444 calls its typed function copy_link_packets_and_sync_effects directly (C values, no guest registers) */
static inline void call_sub_800B444(u32 *restore_records_and_sync_slot_value) {
    u32 source_address = 0;
    u32 dest_address = 0;
    *restore_records_and_sync_slot_value =
        restore_records_and_sync_slot(0, &source_address, &dest_address, false).picker.r2;
}

/* Battle link-sync wait step. The first pass prepares the sync and resets the
 * countdown. Later passes wait for both sides to report the sync token. On a
 * match, the link flags are reset and the phase advances. Without a match, a
 * frame counter runs, and after the timeout the battle moves to run-frame. */
#define LINK_SYNC_TOKEN          0x1F2F3F4Fu
#define LINK_SYNC_TIMEOUT_FRAMES 0xB4
#define BATTLE_PHASE_LINK_DONE   4
#define BATTLE_STATE_RUN_FRAME   0xC

/* sync_value and sync_id receive the values this step hands back to its caller.
 * surviving_value is preserved across the result record refill. */
void battle_waitLinkSyncStep(BattleState *battle, Rec_busting_update_base *result_record, u32 *sync_value, u32 *sync_id,
                             u32 *surviving_value) {
    if (battle->SubPhaseInitFlag == 0) {
        /* First entry: prepare the link and reset the countdown. */
        u32 value_before_refill = *surviving_value;
        u32 filled = prepare_and_request_battle_mode(result_record);
        *surviving_value = value_before_refill;
        *sync_id = A_eStruct203F7D8;
        *sync_value = filled;
        battle->CountdownTimer = 0;
        battle->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    TrackedIdMatch match = match_tracked_ids(LINK_SYNC_TOKEN);
    *sync_value = match.tracked_id;
    *sync_id = LINK_SYNC_TOKEN;
    if (match.matched != 0) {
        /* Both sides agree: clear the link flags and advance the phase. */
        call_battle_resetLinkSyncFlags_800B460();
        call_sub_800B444(sync_value);
        battle->StatePhaseAndInitFlag = BATTLE_PHASE_LINK_DONE;
        return;
    }

    /* No match yet: count frames until the timeout. */
    u32 timer = battle->CountdownTimer + 1;
    battle->CountdownTimer = timer;
    if (timer > LINK_SYNC_TIMEOUT_FRAMES) {
        /* Timed out: hand control to battle_runFrame (battle_main_8007800).
         * This is a full word store: it sets the state index and also clears
         * the three bytes that follow it. */
        *(u32 *)&battle->StateIndex = BATTLE_STATE_RUN_FRAME;
    }
}

/* battle_waitLinkSync_8009478(battle state) */
Next battle_waitLinkSync_8009478(void) {
    u32 battle_address = R5, return_lr = LR;
    battle_waitLinkSyncStep(G(BattleState, R5), G(Rec_busting_update_base, A_dword_203CBE4), &R2, &R3, &R6);
    R5 = battle_address;
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── battle_updateChipSelectInit_80094B6 ── */
enum {
    BATTLE_PHASE_AFTER_CHIP_SELECT = 0x14 /* PhaseIndex */
};

/* Battle phase of the chip select (Custom screen): set up the navi's picture on its first frame, run the screen, and go
 * on to the next phase when it is over. Returns 0 then. */
u32 run_chip_select_battle_phase(BattleState *battle) {
    if (battle->SubPhaseInitFlag == 0) {
        setup_navi_display((Rec_setup_navi_display_entry *)&unk_2035260, (NaviDisplay *)&eS20364C0, &off_802C3FC);
        battle->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
    }

    u32 running = update_chip_select_screen();
    if (running == 0) {
        battle->PhaseIndex = BATTLE_PHASE_AFTER_CHIP_SELECT;
        battle->StatePhaseAndInitFlag = 0;
    }
    return running;
}

/* battle_updateChipSelectInit_80094B6(r5 = battle state) */
Next battle_updateChipSelectInit_80094B6(void) {
    run_chip_select_battle_phase(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initFadeToBattleResult_80094DA ── */
u32 count_opponent_actors_in_range(s32 min_id, s32 max_id);
BattleResultNibbles get_battle_result_nibbles(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 screen_fade_active_flag(void);
u32 music_game_state_tick(u32 r0_in, u32 r2_in);
u32 free_object_types(u32 type_mask);

enum {
    FADE_CHECK_FIRST_NAME_ID = 0x173, /* opponent NameID range that can change the fade */
    FADE_CHECK_LAST_NAME_ID = 0x17E,
    FADE_CHECK_RESULT_NIBBLE = 1, /* low battle result nibble that picks the special fade */
    FADE_TYPE_SPECIAL = 4,
    FADE_TYPE_DEFAULT = 0xC,
    FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET_battle_initFadeToBattleResult_80094DA = 0,
    FADE_STILL_RUNNING = 1,
    TEARDOWN_OBJECT_TYPES_MASK = 0x1A,
    BATTLE_STATE_AFTER_FADE = 8
};

/* Values the sub-phase hands back to its caller: what the last callee on the path left behind. */

/* Battle init sub-phase: while SubPhaseInitFlag is 0, pick a fade style from
 * the opponent-actor check, start the fade, and set the flag to 4. Once the
 * flag is set, wait for the fade to finish, run the music and object
 * teardown, then advance the battle state to 8. */
FadeToResultLeftovers battle_initFadeToBattleResult_logic(BattleState *battle_state, u32 incoming_data) {
    FadeToResultLeftovers leftovers;

    if (battle_state->SubPhaseInitFlag == 0) {
        u32 fade_style = FADE_TYPE_DEFAULT;
        u32 carried_data = FADE_CHECK_LAST_NAME_ID;
        ScreenFadeResult fade;

        if (count_opponent_actors_in_range(FADE_CHECK_FIRST_NAME_ID, FADE_CHECK_LAST_NAME_ID) != 0) {
            BattleResultNibbles nibbles = get_battle_result_nibbles();
            carried_data = nibbles.mask;
            if (nibbles.low == FADE_CHECK_RESULT_NIBBLE) {
                fade_style = FADE_TYPE_SPECIAL;
            }
        }

        fade = set_screen_fade(fade_style, FADE_STEP, FIRST_FADE_SLOT_OFFSET_battle_initFadeToBattleResult_80094DA);
        battle_state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        leftovers.data_address = fade.fade_params;
        leftovers.slot = fade.slot_offset;
    } else {
        u32 fade_flag = screen_fade_active_flag();
        u32 freed_slot;

        leftovers.data_address = incoming_data;
        leftovers.slot = 0;
        if (fade_flag == FADE_STILL_RUNNING) {
            return leftovers; /* fade not finished yet */
        }

        music_game_state_tick(fade_flag, incoming_data);
        freed_slot = free_object_types(TEARDOWN_OBJECT_TYPES_MASK);
        /* word-wide store: sets StateIndex and clears the three bytes after it, SubPhaseInitFlag included */
        *(u32 *)battle_state = BATTLE_STATE_AFTER_FADE;
        leftovers.data_address = A_ObjectMemoryPointers + freed_slot;
        leftovers.slot = A_ActiveObjectBitfieldPointers + freed_slot;
    }
    return leftovers;
}

/* r5 = battle state pointer, r2 is passed through to musicGameState. */
Next battle_initFadeToBattleResult_80094DA(void) {
    u32 caller_lr = LR;
    FadeToResultLeftovers leftovers = battle_initFadeToBattleResult_logic(G(BattleState, R5), R2);
    R2 = leftovers.data_address;
    R3 = leftovers.slot;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_tutFullSynchroTextStep ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
/* Constants used by this part. */
enum {
    CHATBOX_BUSY_BIT_battle_tutFullSynchroTextStep = 0x80, /* chatbox flag: set while the chatbox is still busy */
    BATTLE_EFFECT_FULL_SYNCHRO = 0x2,                      /* battle-effects bit: set when Full Synchro was achieved */
    TUTORIAL_SCRIPT_FULL_SYNCHRO = 10,                     /* text script index: battle tutorial, Full Synchro */
    BATTLE_INDEX_FULL_SYNCHRO_ACHIEVED = 0x10,             /* battle state index: Full Synchro achieved */
    BATTLE_INDEX_FULL_SYNCHRO_MISSED = 0x14,               /* battle state index: Full Synchro not achieved */
};

u32 chatbox_mask_eFlags(u32 flag_mask);
u32 get_battle_effects_GetBattleEffects(void);

/* battle_tutFullSynchroTextStep: 0800951E-08009552 THUMB, bn6f asm00_1.s:14236 */

/* First visit (SubPhaseInitFlag == 0): show the full-synchro tutorial text and
 * mark the sub-phase as started. Later visits: once the chatbox is free,
 * pick the next battle index from the battle effects and reset the phase.
 * phaseIndex is written only when a new index is picked.
 * and_run_chatbox_script_value is set from the last reset_and_run_chatbox_script call; it stays as it is when there is none. */
void tutFullSynchroTextStep_impl(BattleState *battleState, u16 *tutorialArchive, u32 *phaseIndex,
                                 u32 *and_run_chatbox_script_value) {
    if (battleState->SubPhaseInitFlag == 0) {
        CopyByEightWordsResult words_result =
            reset_and_run_chatbox_script(tutorialArchive, TUTORIAL_SCRIPT_FULL_SYNCHRO);
        *and_run_chatbox_script_value = words_result.carried_word;
        *phaseIndex = words_result.size;
        battleState->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    if (chatbox_mask_eFlags(CHATBOX_BUSY_BIT_battle_tutFullSynchroTextStep) != 0) {
        return; /* chatbox still busy */
    }

    u32 effects = get_battle_effects_GetBattleEffects();
    u8 nextIndex =
        (effects & BATTLE_EFFECT_FULL_SYNCHRO) ? BATTLE_INDEX_FULL_SYNCHRO_ACHIEVED : BATTLE_INDEX_FULL_SYNCHRO_MISSED;
    battleState->PhaseIndex = nextIndex;
    battleState->StatePhaseAndInitFlag = 0;
    *phaseIndex = nextIndex;
}

/* Adapter: battle state pointer in, phase index updated in place; the saved
 * registers are put back after the calls. */
Next battle_tutFullSynchroTextStep(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    tutFullSynchroTextStep_impl(G(BattleState, R5), G(u16, A_TextScriptBattleTutFullSynchro), &R2, &R3);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_dadCybeastTutStep_8009552 ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

enum {
    LAST_EARLY_BATTLE_PHASE = 1,        /* later phases use the other textbox script */
    SCRIPT_TUTORIAL_EARLY_PHASE = 0x10, /* script index up to that phase */
    SCRIPT_TUTORIAL_LATE_PHASE = 0x20,  /* script index past that phase */
    TEXTBOX_BUSY_FLAG = 0x80,           /* chatbox flag: set while the step has to wait */
    TUTORIAL_EFFECT_FLAG = 2,           /* battle effect bit that picks the next tutorial step */
    NEXT_INDEX_WITH_EFFECT = 0x10,
    NEXT_INDEX_WITHOUT_EFFECT = 0x14
};

/* Advance the dad's Cybeast tutorial one step:
 *  - first pass (SubPhaseInitFlag clear): start the tutorial textbox script
 *    for the current battle phase and mark the step as started;
 *  - afterwards: wait until the textbox flag clears, then store the next
 *    tutorial index (chosen by a battle effect bit) and clear the
 *    state/phase word. The chosen index is also reported in *next_index,
 *    which is left alone on every other path.
 * and_run_chatbox_script_value is set from the last reset_and_run_chatbox_script call; it stays as it is when there is none. */
void dad_cybeast_tutorial_step(BattleState *battle_state, u16 *tutorial_script, u32 *next_index,
                               u32 *and_run_chatbox_script_value) {
    if (battle_state->SubPhaseInitFlag == 0) {
        /* First pass: run the intro script for the current battle phase. */
        u32 script = (eToolkit.BattleStatePtr->BattlePhase > LAST_EARLY_BATTLE_PHASE) ? SCRIPT_TUTORIAL_LATE_PHASE
                                                                                      : SCRIPT_TUTORIAL_EARLY_PHASE;

        CopyByEightWordsResult words_result = reset_and_run_chatbox_script(tutorial_script, script);
        *and_run_chatbox_script_value = words_result.carried_word;
        *next_index = words_result.size;
        battle_state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    /* Script already started: wait while the textbox flag is still set. */
    if (!call_chatbox_mask_eFlags2009F38(TEXTBOX_BUSY_FLAG)) {
        return;
    }

    /* Textbox closed: pick the next index from the battle effects and move on. */
    u32 effects = call_GetBattleEffects();
    u32 index = (effects & TUTORIAL_EFFECT_FLAG) ? NEXT_INDEX_WITH_EFFECT : NEXT_INDEX_WITHOUT_EFFECT;
    battle_state->PhaseIndex = index;
    battle_state->StatePhaseAndInitFlag = 0;
    *next_index = index;
}

/* battle_dadCybeastTutStep_8009552(r5 = battle state, r10 = toolkit) -> r2 r3 r4 r5 r6 */
Next battle_dadCybeastTutStep_8009552(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    dad_cybeast_tutorial_step(G(BattleState, R5), G(u16, A_TextScriptDadCybeastTut), &R2, &R3);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_playShukoTutorialThenAdvance_8009594 ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
/* Local constants for this tutorial step. */
enum {
    SHUKO_TUTORIAL_SCRIPT_INDEX = 3,   /* script entry of the Shuko cross tutorial */
    CHATBOX_BUSY_BIT = 0x80,           /* chatbox event flag: set while text is on screen */
    BATTLE_EFFECT_BIT_1 = 2,           /* battle effects bit 1 */
    PHASE_IF_EFFECT_BIT1_SET = 0x10,   /* next battle phase when effect bit 1 is set */
    PHASE_IF_EFFECT_BIT1_CLEAR = 0x14, /* next battle phase when effect bit 1 is clear */
};

u32 chatbox_mask_eFlags(u32 flag_mask);
u32 get_battle_effects_GetBattleEffects(void);

/* Battle sub-phase step for the Shuko cross tutorial.
 * First call: start the tutorial text and mark the sub-phase as done.
 * Later calls: wait until the chatbox is free, then choose the next phase from the
 * battle effects and reset the phase/init halfword.
 * chosen_phase is written only when a next phase is chosen.
 * and_run_chatbox_script_value is set from the last reset_and_run_chatbox_script call; it stays as it is when there is none. */
void battle_sub_phase_init(BattleState *battle, u16 *tutorial_script, u32 *chosen_phase,
                           u32 *and_run_chatbox_script_value) {
    if (battle->SubPhaseInitFlag == 0) {
        CopyByEightWordsResult words_result =
            reset_and_run_chatbox_script(tutorial_script, SHUKO_TUTORIAL_SCRIPT_INDEX);
        *and_run_chatbox_script_value = words_result.carried_word;
        *chosen_phase = words_result.size;
        battle->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    /* Chatbox still busy: leave the state alone. */
    if (chatbox_mask_eFlags(CHATBOX_BUSY_BIT) != 0) {
        return;
    }

    u32 effects = get_battle_effects_GetBattleEffects();
    u32 next_phase = (effects & BATTLE_EFFECT_BIT_1) ? PHASE_IF_EFFECT_BIT1_SET : PHASE_IF_EFFECT_BIT1_CLEAR;
    battle->PhaseIndex = next_phase;
    battle->StatePhaseAndInitFlag = 0;
    *chosen_phase = next_phase;
}

Next battle_playShukoTutorialThenAdvance_8009594(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    battle_sub_phase_init(G(BattleState, R5), G(u16, A_TextScriptShukoCrossTut), &R2, &R3);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_stateNaviCommErrorMsg ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_battle_stateNaviCommErrorMsg;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_battle_stateNaviCommErrorMsg
call_chatbox_mask_eFlags2009F38_battle_stateNaviCommErrorMsg(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_battle_stateNaviCommErrorMsg){result, result == 0, (s32)result < 0};
}

CurPETNaviInfo read_cur_pet_navi(void);

enum {
    COMM_ERROR_SCRIPT_FIRST_NAVI = 0x73, /* script of navi 0; the other navis' scripts follow */
    CHATBOX_FLAG_MESSAGE_SHOWN = 0x80,   /* chatbox event flag: the message window is still up */
    BATTLE_STATE_AFTER_COMM_ERROR = 4    /* battle state entered once the message has closed */
};

/* Show the navi communication error text once, then wait for the message window to close.
 * size is set from the last chatbox_runScript_impl call; it stays as it is when there is none.
 * and_run_chatbox_script_value is set from the last reset_and_run_chatbox_script call; it stays as it is when there is none. */
u32 navi_comm_error_msg(Rec_navi_comm_error_msg_battle_state *battle_state, u16 *error_scripts, u32 *size,
                        u32 *and_run_chatbox_script_value) {
    if (battle_state->SubPhaseInitFlag == 0) {
        /* First pass: open the error script for the current PET navi and mark it as shown. */
        u32 navi = read_cur_pet_navi().navi;
        CopyByEightWordsResult words_result =
            reset_and_run_chatbox_script(error_scripts, COMM_ERROR_SCRIPT_FIRST_NAVI + navi);
        *and_run_chatbox_script_value = words_result.carried_word;
        *size = words_result.size;
        battle_state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return BATTLE_SUBPHASE_INITIALIZED;
    }

    /* Later passes: wait until the message window is no longer shown. */
    call_chatbox_mask_eFlags2009F38_result_battle_stateNaviCommErrorMsg mask =
        call_chatbox_mask_eFlags2009F38_battle_stateNaviCommErrorMsg(CHATBOX_FLAG_MESSAGE_SHOWN);
    if (!mask.z) {
        /* Still busy: the result is the flag check's value. */
        return mask.result;
    }

    /* Window closed: advance the state machine and clear the state's phase/init flags. */
    battle_state->Index_01 = BATTLE_STATE_AFTER_COMM_ERROR;
    battle_state->StatePhaseAndInitFlag = 0;
    return 0;
}

Next battle_stateNaviCommErrorMsg(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    navi_comm_error_msg(G(Rec_navi_comm_error_msg_battle_state, R5), G(u16, A_TextScriptCommError87370C0), &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runStateHandler_800961C ── */
BattleIntroResult step_battle_intro(BattleState *battle_state, u32 object_y, u32 object_z, u32 object_params,
                                    u32 spawn_index);
void run_battle_state4_phase(BattleState *battle_state, const u32 *handlers, u32 effect_a, u32 effect_b, bool carry,
                             bool overflow);
void battle_state_wait_finish_phase(BattleState *battleState, u32 *total, u32 *added);
ResultPhaseRegs process_battle_result_phase(BattleState *state, u32 r2, u32 r3, u32 r4);
void dispatch_state_phase_battle_dispatchStatePhaseHandler_80098BC(BattleState *battle_state,
                                                                   Rec_wait_for_result_screen_sync_state *state,
                                                                   u32 *count_or_tracked_id,
                                                                   u32 *record_or_token_value);
BattleFadeOutResult update_battle_fade_out(BattleState *battleState, u32 lookupAddress);
void show_navi_message_step(BattleState *battle, u16 *message_scripts, u32 *size, u32 *and_run_chatbox_script_value);

/* Selectors of off_8009630 (a byte offset; the ROM words, in order: 0x08009659, 0x08009735, 0x080097cd, 0x0800980f, 0x080098bd, 0x0800993b, 0x00000000, 0x00000000, 0x00000000, 0x08009967). */
enum {
    RUN_BATTLE_START_BATTLE_INTRO = 0,
    RUN_BATTLE_RUN_STATE_PHASE_HANDLER_800961C = 4,
    RUN_BATTLE_STATE_WAIT_FINISH_PHASE = 8,
    RUN_BATTLE_PROCESS_BATTLE_RESULT_PHASE = 12,
    RUN_BATTLE_DISPATCH_STATE_PHASE_HANDLER = 16,
    RUN_BATTLE_FADE_OUT_AND_FREE_OBJECTS_STEP = 20,
    RUN_BATTLE_SHOW_NAVI_MESSAGE_STEP = 36,
};

/* Run the handler of the current battle phase. The selector is a byte offset into the handler table. */
static void run_battle_state(BattleState *battleState, u32 object_y, u32 object_z, u32 object_params, u32 spawn_index) {
    /* what the handlers leave in these is not read after the call */
    u32 total = object_y;
    u32 added = object_z;
    switch (battleState->PhaseIndex) {
    case RUN_BATTLE_START_BATTLE_INTRO:
        step_battle_intro(battleState, object_y, object_z, object_params, spawn_index);
        break;
    case RUN_BATTLE_RUN_STATE_PHASE_HANDLER_800961C:
        run_battle_state4_phase(battleState, (u32 *)(uintptr_t)A_off_8009748, object_y, object_z, false, false);
        break;
    case RUN_BATTLE_STATE_WAIT_FINISH_PHASE:
        battle_state_wait_finish_phase(battleState, &total, &added);
        break;
    case RUN_BATTLE_PROCESS_BATTLE_RESULT_PHASE:
        process_battle_result_phase(battleState, object_y, object_z, object_params);
        break;
    case RUN_BATTLE_DISPATCH_STATE_PHASE_HANDLER:
        dispatch_state_phase_battle_dispatchStatePhaseHandler_80098BC(
            battleState, (Rec_wait_for_result_screen_sync_state *)battleState, &total, &added);
        break;
    case RUN_BATTLE_FADE_OUT_AND_FREE_OBJECTS_STEP:
        update_battle_fade_out(battleState, object_y);
        break;
    case RUN_BATTLE_SHOW_NAVI_MESSAGE_STEP:
        show_navi_message_step(battleState, (u16 *)(uintptr_t)A_TextScriptCommError87370C0, &total, &added);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_runStateHandler_800961C(r5 = the object) */
Next battle_runStateHandler_800961C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_sp = SP;
    run_battle_state(G(BattleState, R5), R2, R3, R4, R7);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, SP = saved_sp;
    RETURN_TO_CALLER();
}

/* ── battle_startBattleIntro ── */
u32 get_battle_effects_GetBattleEffects(void);
void spawn_type4_with_active_flag(u32 x, u32 y, u32 z, u32 params);
HeldChipRollResult spawn_enemy_objects(BattleState *battle_state);
PauseBattleResult pause_battle(void);
void apply_navi_stat_table_entry(void);
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);
SetCustGaugeResult start_battle_battle_stateBattleStart(void);
u32 read_alliance_permission_flags(void);
void run_selected_routines(u32 mask);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

#define EVENT_1735_ARG0          0x17 /* movflag EVENT_1735 */
#define EVENT_1735_ARG1          0x35
#define BATTLE_EFFECT_KEEP_COUNT 0x400 /* continue the event count instead of reloading it */
#define BATTLE_EFFECT_FIXED_SONG 0x8

enum {
    INTRO_FIXED_SONG = 0x15,
    NO_SONG = 0x63,
    STATE_PHASE_STARTED = 4, /* the battle-start step has run */
    BATTLE_READY_BIT = 0x2,  /* in the word read by battle_getStateUnk5c */
    NEXT_PHASE_NORMAL = 4,
    NEXT_PHASE_EVENT_1735 = 0x24,
    READY_SETUP_ROUTINES = 1,
    READY_REQUEST_BITS = 1
};

/* First frame of the intro: spawn the battle objects, pause and start the music. */
static BattleIntroResult init_battle_intro(BattleState *battle_state, u32 object_y, u32 object_z, u32 object_params,
                                           u32 spawn_index) {
    u32 event_count;

    if (!(get_battle_effects_GetBattleEffects() & BATTLE_EFFECT_KEEP_COUNT)) {
        event_count = battle_state->BattleSettings->EventCount;
    } else {
        event_count = battle_state->State4EventCount + 1;
    }
    battle_state->State4EventCount = event_count;

    spawn_type4_with_active_flag(event_count, object_y, object_z, object_params);
    HeldChipRollResult roll = spawn_enemy_objects(battle_state);
    pause_battle();
    apply_navi_stat_table_entry();

    u32 song;
    if (get_battle_effects_GetBattleEffects() & BATTLE_EFFECT_FIXED_SONG) {
        song = INTRO_FIXED_SONG;
    } else {
        song = battle_state->BattleSettings->Song;
    }

    if (song != NO_SONG) {
        play_music_PlayMusic(song, roll.seed_or_ai_offset, BATTLE_EFFECT_FIXED_SONG, roll.seed_or_ai_offset,
                             roll.sign_or_version_offset);
    }

    battle_state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;

    return (BattleIntroResult){roll.seed_or_ai_offset, roll.sign_or_version_offset};
}

/* Later frames: wait for the ready bit, then move on to the next battle state. The result is set only then. */
static void update_battle_intro(BattleState *battle_state, BattleIntroResult *result) {
    if (battle_state->StatePhase == 0) {
        start_battle_battle_stateBattleStart();
        result->value_word = eStruct2035280.UnkFlags_44;    /* the gauge's setup routine just set its bit there */
        result->address_word = A_hudFixedTileBlock_801EDFC; /* the tiles that routine drew */
        battle_state->StatePhase = STATE_PHASE_STARTED;
    }

    if (!(read_alliance_permission_flags() & BATTLE_READY_BIT)) {
        return;
    }

    run_selected_routines(READY_SETUP_ROUTINES);
    result->value_word = set_request_bits_eStruct2035280_SetRequestBits_801BECC(READY_REQUEST_BITS).bits;

    u32 next_phase = NEXT_PHASE_NORMAL;
    EventFlagByte flag = story_flag_test_from_immediate(EVENT_1735_ARG0, EVENT_1735_ARG1);
    if (flag.value & flag.mask) {
        next_phase = NEXT_PHASE_EVENT_1735;
    }
    result->address_word = flag.address;
    battle_state->PhaseIndex = next_phase;
    battle_state->StatePhaseAndInitFlag = 0;
}

/* The first frame sets the intro up, the later ones wait for it. */
BattleIntroResult step_battle_intro(BattleState *battle_state, u32 object_y, u32 object_z, u32 object_params,
                                    u32 spawn_index) {
    if (battle_state->SubPhaseInitFlag == 0) {
        return init_battle_intro(battle_state, object_y, object_z, object_params, spawn_index);
    }
    BattleIntroResult result = {object_y, object_z};
    update_battle_intro(battle_state, &result);
    return result;
}

/* battle_startBattleIntro(r5 = battle state) */
Next battle_startBattleIntro(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    BattleIntroResult result = step_battle_intro(G(BattleState, R5), R2, R3, R4, R7);
    R2 = result.value_word, R3 = result.address_word;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stateBattleStart ── */
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);
void reset_custom_gauge_for_new_turn(void);
SetCustGaugeResult set_cust_gauge(u32 requested);

void battle_setupSceneFrame(void);
/* generated wrapper: battle_sceneFrameSetup_801DA24 calls its typed function battle_setupSceneFrame directly (C values, no guest registers) */
static inline void call_battle_sceneFrameSetup_801DA24_battle_stateBattleStart(void) {
    battle_setupSceneFrame();
}

/* Request bits passed to both the eStruct2035280 and the 801DA48 dispatcher
 * when a battle begins. */
#define BATTLE_START_REQUEST_BITS 0x404

/* Battle state "start": set up the battle scene and begin the first turn with
 * an empty Custom gauge. Returns the result of emptying it. */
SetCustGaugeResult start_battle_battle_stateBattleStart(void) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(BATTLE_START_REQUEST_BITS);
    run_selected_routines(BATTLE_START_REQUEST_BITS);
    call_battle_sceneFrameSetup_801DA24_battle_stateBattleStart();
    reset_custom_gauge_for_new_turn();
    return set_cust_gauge(0);
}

/* The overflow flag comes from the gauge's cap comparison. */
Next battle_stateBattleStart(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SetCustGaugeResult result = start_battle_battle_stateBattleStart();
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_CMP(result.comparedValue, result.comparedLimit);
    RETURN_TO_CALLER();
}

/* ── battleObject_mergeHitPointPairs_8009704 ── */
PooledHP pool_object_hp(BattleObject *first, BattleObject *second, u32 totalIn, u32 addedIn);

/* Merge the HP of the first two alive player actors, then of the first two alive opponent actors.
 * Each merge gives both battle objects of the pair their combined HP total.
 * The opponent slots are read only after the player merge has returned.
 * Returns the pooled HP words as the opponent merge leaves them; the values passed in go through the merges. */
PooledHP pool_hit_points_of_both_sides(BattleState *battle, u32 total_before, u32 added_before) {
    /* the actor slots hold the addresses of battle objects */
    BattleObject *const *player_actors = (BattleObject *const *)battle->AlivePlayerActors;
    BattleObject *const *opponent_actors = (BattleObject *const *)battle->AliveOpponentActors;

    PooledHP players = pool_object_hp(player_actors[0], player_actors[1], total_before, added_before);

    return pool_object_hp(opponent_actors[0], opponent_actors[1], players.total, players.added);
}

/* Merge the HP of both sides' actor pairs, for callers that need no pooled HP words back. */
void merge_hit_points_of_both_sides(BattleState *battle) {
    pool_hit_points_of_both_sides(battle, 0, 0);
}

/* battleObject_mergeHitPointPairs_8009704(battle state holding the two actor pairs) */
Next battleObject_mergeHitPointPairs_8009704(void) {
    PooledHP pooled = pool_hit_points_of_both_sides(G(BattleState, R5), R2, R3);
    R2 = pooled.total;
    R3 = pooled.added;
    RETURN_TO_CALLER();
}

/* ── battleObject_mergeHitPoints_8009720 ── */
/* Results of the HP merge, plus the two addends of its last flag-setting operation. */

/* Merge the HP of two battle objects: sum their HP words and give both the total.
 * Does nothing if either object is missing; the incoming totals are then returned unchanged. */
PooledHP pool_object_hp(BattleObject *first, BattleObject *second, u32 totalIn, u32 addedIn) {
    PooledHP result = {totalIn, addedIn, -1, 1};

    if (first == NULL || second == NULL) {
        return result;
    }

    /* The original accesses a whole word starting at HP, so the halfword following it is summed too. */
    u32 *firstHPWord = (u32 *)&first->HP;
    u32 *secondHPWord = (u32 *)&second->HP;

    u32 firstHP = *firstHPWord;
    u32 secondHP = *secondHPWord;

    result.total = firstHP + secondHP;
    result.added = secondHP;
    result.flagLhs = firstHP;
    result.flagRhs = secondHP;

    *firstHPWord = result.total;
    *secondHPWord = result.total;
    return result;
}

/* battleObject_mergeHitPoints_8009720(first object, second object) -> total, added, flags */
Next battleObject_mergeHitPoints_8009720(void) {
    PooledHP result = pool_object_hp(G(BattleObject, R0), G(BattleObject, R1), R2, R3);
    R2 = result.total;
    R3 = result.added;
    RETURN_TO_CALLER();
}

/* ── battle_runStatePhaseHandler_8009734 ── */
EventWaitResult state4_event_wait(BattleState *battleState, u32 r1);
void wait_link_ready(BattleState *battle_state, u32 effect_a, u32 effect_b);
PhaseWaitResult wait_then_set_phase8(BattleState *battleState, bool carry, bool overflow);

/* Byte offsets into the battle state 4 handler table. */
enum { PHASE_EVENT_WAIT = 0, PHASE_WAIT_LINK_READY = 4, PHASE_WAIT_THEN_SET_PHASE8 = 8 };

/* Run the handler for the current phase of battle state 4.
 * The effect values and the carry and overflow flags are only handed on to the handlers. */
void run_battle_state4_phase(BattleState *battle_state, const u32 *handlers, u32 effect_a, u32 effect_b, bool carry,
                             bool overflow) {
    u32 phase = battle_state->StatePhase;
    u32 handler = handlers[phase / sizeof(*handlers)];

    switch (phase) {
    case PHASE_EVENT_WAIT:
        state4_event_wait(battle_state, handler);
        break;
    case PHASE_WAIT_LINK_READY:
        wait_link_ready(battle_state, effect_a, effect_b);
        break;
    case PHASE_WAIT_THEN_SET_PHASE8:
        wait_then_set_phase8(battle_state, carry, overflow);
        break;
    default:
        break; /* past the end of the table: never happens */
    }
}

/* The original's handlers keep r5 to r7; the typed ones do not. */
Next battle_runStatePhaseHandler_8009734(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_battle_state4_phase(G(BattleState, R5), G(u32, A_off_8009748), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_state4EventWaitHandler ── */
enum {
    EVENT_WAIT_FRAMES = 10,
    EVENT_WAIT_ARMED = 4,      /* SubPhaseInitFlag once the countdown runs */
    EVENT_WAIT_NEXT_PHASE = 4, /* state phase after the countdown */
    NO_EVENT_PHASE_INDEX = 8   /* battle state taken at once when no event is pending */
};

/* Battle state 4: if events are pending, hold for a short countdown before advancing the state
 * phase; with no events, leave this state right away. */
EventWaitResult state4_event_wait(BattleState *battleState, u32 entry_count) {
    EventWaitResult result = {.event_count = entry_count};

    if (battleState->SubPhaseInitFlag != 0) {
        result.ticked = true;
        result.timer = battleState->CountdownTimer;
        result.value = result.timer - 1;
        battleState->CountdownTimer = result.value;

        if (result.timer == 0) {
            /* Expired: move on (this also clears the phase's init flag) */
            result.value = EVENT_WAIT_NEXT_PHASE;
            battleState->StatePhaseAndInitFlag = result.value;
        }
        return result;
    }

    result.event_count = battleState->State4EventCount;
    if (result.event_count != 0) {
        /* Events pending: start the countdown */
        battleState->CountdownTimer = EVENT_WAIT_FRAMES;
        result.value = EVENT_WAIT_ARMED;
        battleState->SubPhaseInitFlag = result.value;
    } else {
        /* Nothing to wait for: switch to the next battle state and restart its phases */
        battleState->PhaseIndex = NO_EVENT_PHASE_INDEX;
        result.value = 0;
        battleState->StatePhaseAndInitFlag = result.value;
    }
    return result;
}

/* battle_state4EventWaitHandler(r5 = battle state) -> r0, r1, flags: C and V only change when the countdown ticks */
Next battle_state4EventWaitHandler(void) {
    EventWaitResult wait = state4_event_wait(G(BattleState, R5), R1);
    R0 = wait.value;
    R1 = wait.event_count;
    SET_FLAGS_CMP_IF(wait.ticked, wait.timer, 1);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_state4WaitLinkReady ── */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

enum {
    WAIT_LINK_EFFECT_KIND = 0, /* effect kind started on entering the wait */
    WAIT_LINK_NEXT_PHASE = 8   /* state phase entered when the link is ready (init flag cleared) */
};

/* The two effect arguments as the phase leaves them for its caller. */
typedef struct {
    u32 effect_b;
    u32 effect_c;
} WaitLinkEffectArgs;

/* First pass: start the wait effect. Later passes: move on once the linked partner is ready. */
static WaitLinkEffectArgs run_wait_link_phase(BattleState *battle_state, u32 effect_a, u32 effect_b, u32 effect_c) {
    WaitLinkEffectArgs args = {effect_b, effect_c};

    if (battle_state->SubPhaseInitFlag == 0) {
        /* the dispatcher's final flags are not used, so no incoming overflow is needed */
        KindEffectResult effect =
            dispatch_kind_effect(WAIT_LINK_EFFECT_KIND, battle_state->State4EventCount, effect_a, effect_b, false);
        args.effect_b = effect.effect_arg3;
        args.effect_c = effect_b;
        battle_state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return args;
    }

    if (check_cross_net_battle_ready(false).status == 0) {
        battle_state->StatePhaseAndInitFlag = WAIT_LINK_NEXT_PHASE;
    }

    return args;
}

/* effect_a and effect_b go to the effect dispatcher; the other effect arguments are not read here. */
void wait_link_ready(BattleState *battle_state, u32 effect_a, u32 effect_b) {
    /* the last argument is only handed back in the result, which is not used here */
    run_wait_link_phase(battle_state, effect_a, effect_b, 0);
}

/* battle_state4WaitLinkReady: the battle state pointer comes from the object in the state slot,
 * the other arguments are passed to the effect dispatch. */
Next battle_state4WaitLinkReady(void) {
    u32 saved5 = R5, saved6 = R6, saved7 = R7;
    WaitLinkEffectArgs args = run_wait_link_phase(G(BattleState, R5), R2, R3, R4);
    R3 = args.effect_b;
    R4 = args.effect_c;
    R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_phaseWait10framesThenSetPhase8 ── */
#define WAIT_FRAMES       10
#define SUBPHASE_STARTED  4
#define NEXT_BATTLE_PHASE 8

#define FLAG_ADD_TOP_BIT     0x80000000u /* only the sign bit set */
#define FLAG_ADD_ALL_BITS    0xFFFFFFFFu /* all bits set: adding 1 carries out */
#define FLAG_ADD_ALL_BUT_TOP 0x7FFFFFFFu /* largest positive s32: adding 1 overflows */

/* Build the result, encoding the wanted carry/overflow as addition operands. */
static PhaseWaitResult phase_wait_result(u32 value, bool carry, bool overflow) {
    PhaseWaitResult result;

    result.lastValue = value;
    if (carry && overflow) {
        result.flagAddLhs = FLAG_ADD_TOP_BIT;
        result.flagAddRhs = FLAG_ADD_TOP_BIT;
    } else if (carry) {
        result.flagAddLhs = FLAG_ADD_ALL_BITS;
        result.flagAddRhs = 1;
    } else if (overflow) {
        result.flagAddLhs = FLAG_ADD_ALL_BUT_TOP;
        result.flagAddRhs = 1;
    } else {
        result.flagAddLhs = 0;
        result.flagAddRhs = 0;
    }
    return result;
}

/* Battle phase: wait 10 frames, then switch to battle phase 8. */
PhaseWaitResult wait_then_set_phase8(BattleState *battleState, bool carry, bool overflow) {
    u32 timer;

    /* First frame: start the countdown. */
    if (battleState->SubPhaseInitFlag == 0) {
        battleState->CountdownTimer = WAIT_FRAMES;
        battleState->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return phase_wait_result(SUBPHASE_STARTED, carry, overflow);
    }

    timer = battleState->CountdownTimer;
    battleState->CountdownTimer = timer - 1;

    /* Still counting down (the decrement did not borrow). */
    if (timer != 0) {
        return phase_wait_result(timer - 1, true, false);
    }

    /* Time is up: advance the phase and reset its sub-state. */
    battleState->PhaseIndex = NEXT_BATTLE_PHASE;
    battleState->StatePhaseAndInitFlag = 0;
    return phase_wait_result(0, false, false);
}

Next battle_phaseWait10framesThenSetPhase8(void) {
    PhaseWaitResult result = wait_then_set_phase8(G(BattleState, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_stateWaitFinishPhase ── */
u32 battle_state_goto_phase14(void);
BattleState *set_battle_state_flags(u32 flags);
void reset_battle_state(void);
BattleFlagsResult set_battle_flags(u32 flagBits);
u32 run_battle_state_battle_runStateHandlerReadFlag_802A87C(void);
BattleState *clear_battle_state_flags(u32 clear_mask);
PooledHP pool_hit_points_of_both_sides(BattleState *battle, u32 total_before, u32 added_before);

enum {
    WAIT_FINISH_STATE_FLAG = 4, /* state flag held while the finishing sequence runs */
    FINISH_STILL_WAITING = 0,
    FINISH_GOTO_PHASE14 = 2,
    PHASE_INDEX_AFTER_FINISH = 0xC
};

/* Battle state: wait for the finish phase to end, then move on to the next state.
 * total is set by the last of these calls: set_battle_flags, merge_hit_points_of_both_sides; it stays as it is when there is none.
 * added is set by the last of these calls: set_battle_state_flags, clear_battle_state_flags, pool_hit_points_of_both_sides; it stays as it is when there is none. */
void battle_state_wait_finish_phase(BattleState *battleState, u32 *total, u32 *added) {
    /* One-time setup on entering this sub-phase. */
    if (battleState->SubPhaseInitFlag == 0) {
        *added = (uintptr_t)set_battle_state_flags(WAIT_FINISH_STATE_FLAG);
        battleState->SubPhaseInitFlag = 1;
        reset_battle_state();
        *total = set_battle_flags(1).flags;
    }

    u32 status = run_battle_state_battle_runStateHandlerReadFlag_802A87C();

    if (status == FINISH_STILL_WAITING) {
        return;
    }

    if (status == FINISH_GOTO_PHASE14) {
        battle_state_goto_phase14();
        return;
    }

    /* The finish phase is over: merge the paired hit points and advance. */
    *added = (uintptr_t)clear_battle_state_flags(WAIT_FINISH_STATE_FLAG);
    PooledHP pooled_hp = pool_hit_points_of_both_sides(battleState, *total, *added);
    *added = pooled_hp.added;
    *total = pooled_hp.total;
    battleState->PhaseIndex = PHASE_INDEX_AFTER_FINISH;
    battleState->StatePhaseAndInitFlag = 0;
}

/* battle_stateWaitFinishPhase(r5 = battle state) */
Next battle_stateWaitFinishPhase(void) {
    u32 saved_r5 = R5;
    battle_state_wait_finish_phase(G(BattleState, R5), &R2, &R3);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_processBattleResultPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3;
    bool c, v;
} call_battle_clearResultStateBlock_8008928_result;
/* register form: generated wrapper: battle_clearResultStateBlock_8008928 has no typed C interface yet */
static inline call_battle_clearResultStateBlock_8008928_result call_battle_clearResultStateBlock_8008928(void) {
    GUEST_CALL(battle_clearResultStateBlock_8008928);
    return (call_battle_clearResultStateBlock_8008928_result){R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: battle_runStepHandler203CA70_80084F0 has no typed C interface yet */
static inline void call_sub_80084F0(u32 r2, u32 r3) {
    R2 = r2;
    R3 = r3;
    GUEST_CALL(battle_runStepHandler203CA70_80084F0);
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9;
} call_someChipHandValidationHappensHere_800B090_result_battle_processBattleResultPhase;
/* register form: generated wrapper: someChipHandValidationHappensHere_800B090 has no typed C interface yet */
static inline call_someChipHandValidationHappensHere_800B090_result_battle_processBattleResultPhase
call_someChipHandValidationHappensHere_800B090_battle_processBattleResultPhase(void) {
    GUEST_CALL(someChipHandValidationHappensHere_800B090);
    return (call_someChipHandValidationHappensHere_800B090_result_battle_processBattleResultPhase){R0, R1, R2, R3, R4,
                                                                                                   R5, R6, R7, R8, R9};
}

u32 set_player_object_end_byte(u8 value);
/* generated wrapper: eStruct200A008_setUnk03 calls its typed function set_player_object_end_byte directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_setUnk03_battle_processBattleResultPhase(u32 value) {
    return set_player_object_end_byte((u8)value);
}

typedef struct {
    u32 r1;
} call_setTwoStructs_800A840_result;
/* register form: generated wrapper: setTwoStructs_800A840 has no typed C interface yet */
static inline call_setTwoStructs_800A840_result call_setTwoStructs_800A840_battle_processBattleResultPhase(u32 r0) {
    R0 = r0;
    GUEST_CALL(setTwoStructs_800A840);
    return (call_setTwoStructs_800A840_result){R1};
}

typedef struct {
    u32 r0, r2, r3, r5;
    bool c, v;
} call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_processBattleResultPhase;
/* register form: generated wrapper: battle_bustingLevelCategoryForEffect_800AF84 has no typed C interface yet */
static inline call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_processBattleResultPhase
call_battle_bustingLevelCategoryForEffect_800AF84_battle_processBattleResultPhase(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_bustingLevelCategoryForEffect_800AF84);
    return (call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_processBattleResultPhase){
        R0, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG()};
}

void set_ow_player_object_end(u8 value);
/* generated wrapper: eStruct200A008_setUnk00 calls its typed function set_ow_player_object_end directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk00_battle_processBattleResultPhase(u32 value) {
    set_ow_player_object_end((u8)value);
}

u32 scan_battle_event_table(void);
typedef struct {
    bool c;
    bool v;
} call_battle_scanPendingEventFlags_800B6F2_result;
/* generated wrapper: battle_scanPendingEventFlags_800B6F2 calls its typed function scan_battle_event_table directly (C values, no guest registers) */
static inline call_battle_scanPendingEventFlags_800B6F2_result call_battle_scanPendingEventFlags_800B6F2(void) {
    u32 result = scan_battle_event_table();
    return (call_battle_scanPendingEventFlags_800B6F2_result){
        (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0};
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_processBattleResultPhase(void) {
    return get_battle_effects_GetBattleEffects();
}

CustChargeCompare compare_phase_to_cust_charge(void);
typedef struct {
    u32 result;
    u32 cust_charge;
    bool c;
    bool v;
} call_battle_comparePhaseToCustCharge_result;
/* generated wrapper: battle_comparePhaseToCustCharge calls its typed function compare_phase_to_cust_charge directly (C values, no guest registers) */
static inline call_battle_comparePhaseToCustCharge_result call_battle_comparePhaseToCustCharge(void) {
    CustChargeCompare result = compare_phase_to_cust_charge();
    return (call_battle_comparePhaseToCustCharge_result){
        result.result, result.cust_charge, (u32)result.cmp_lhs >= (u32)result.cmp_rhs,
        ((((u32)result.cmp_lhs ^ (u32)result.cmp_rhs) &
          ((u32)result.cmp_lhs ^ ((u32)result.cmp_lhs - (u32)result.cmp_rhs))) >>
         31) != 0};
}

/* Test status: the last run compared nothing, because all 10 captured calls were
 * reported out of domain. It showed no difference and no compile error, but it does not
 * confirm equivalence either. Rechecking against the assembly found no mismatch, so
 * the logic is unchanged. The harness's domain check or the snapshots need a look. */

/* Verdict returned by the chip hand validation; 0 means keep waiting. */
enum {
    RESULT_PENDING = 0,
    RESULT_OUTCOME_1 = 1,
    RESULT_OUTCOME_2 = 2,
    RESULT_OUTCOME_7 = 7,
};

#define BATTLE_STATE_INDEX_AFTER_OUTCOME_1 0x10
#define BATTLE_STATE_INDEX_DEFAULT         0x14

/* Once the battle has a result, record it (busting level etc.) and pick the
 * next battle state. */
ResultPhaseRegs process_battle_result_phase(BattleState *state, u32 r2, u32 r3, u32 r4) {
    ResultPhaseRegs out;
    u32 verdict, next_index;
    bool carry, overflow;

    out.saved_r4 = r4;

    /* one-time setup on entering this phase */
    if (state->SubPhaseInitFlag == 0) {
        call_battle_clearResultStateBlock_8008928_result init = call_battle_clearResultStateBlock_8008928();
        r2 = init.r2;
        r3 = init.r3;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
    }

    call_sub_80084F0(r2, r3);

    call_someChipHandValidationHappensHere_800B090_result_battle_processBattleResultPhase hand =
        call_someChipHandValidationHappensHere_800B090_battle_processBattleResultPhase();
    verdict = hand.r0;

    if (verdict == RESULT_PENDING) {
        out.r2 = hand.r2;
        /* C set, V clear (from comparing the verdict with 0) */
        return out;
    }

    call_eStruct200A008_setUnk03_battle_processBattleResultPhase(state->BattlePhase);
    next_index = BATTLE_STATE_INDEX_DEFAULT;

    if (verdict == RESULT_OUTCOME_1) {
        call_setTwoStructs_800A840_battle_processBattleResultPhase(RESULT_OUTCOME_1);

        call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_processBattleResultPhase busting =
            call_battle_bustingLevelCategoryForEffect_800AF84_battle_processBattleResultPhase(hand.r4, hand.r6,
                                                                                              hand.r7);
        state->BustingLevelCategory = busting.r0;
        call_eStruct200A008_setUnk00_battle_processBattleResultPhase(busting.r0);

        call_battle_scanPendingEventFlags_800B6F2_result scan = call_battle_scanPendingEventFlags_800B6F2();
        carry = scan.c;
        overflow = scan.v;

        if (call_GetBattleEffects_battle_processBattleResultPhase() & 2) {
            u32 effects = call_GetBattleEffects_battle_processBattleResultPhase();
            if (effects & 0x400) {
                call_battle_comparePhaseToCustCharge_result charge = call_battle_comparePhaseToCustCharge();
                carry = charge.c;
                overflow = charge.v;
                if (charge.result != 0) {
                    next_index = BATTLE_STATE_INDEX_AFTER_OUTCOME_1;
                }
            } else {
                next_index = BATTLE_STATE_INDEX_AFTER_OUTCOME_1;
            }
        }
    } else if (verdict == RESULT_OUTCOME_2) {
        call_setTwoStructs_800A840_battle_processBattleResultPhase(RESULT_OUTCOME_2);

        call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_processBattleResultPhase busting =
            call_battle_bustingLevelCategoryForEffect_800AF84_battle_processBattleResultPhase(hand.r4, hand.r6,
                                                                                              hand.r7);
        state->BustingLevelCategory = busting.r0;
        call_eStruct200A008_setUnk00_battle_processBattleResultPhase(busting.r0);
        carry = busting.c;
        overflow = busting.v;

        u32 effects = call_GetBattleEffects_battle_processBattleResultPhase();
        if (effects & 8) {
            if (effects & 2) {
                if (effects & 0x400) {
                    call_battle_comparePhaseToCustCharge_result charge = call_battle_comparePhaseToCustCharge();
                    carry = charge.c;
                    overflow = charge.v;
                    if (charge.result != 0) {
                        next_index = busting.r2;
                    }
                } else {
                    /* the original keeps the r2 left by the busting level routine */
                    next_index = busting.r2;
                }
            }
        }
    } else {
        if (verdict == RESULT_OUTCOME_7) {
            call_setTwoStructs_800A840_battle_processBattleResultPhase(RESULT_OUTCOME_7);
        }
        carry = verdict >= RESULT_OUTCOME_7;
        overflow = verdict < 0 && (verdict - RESULT_OUTCOME_7) >= 0;
    }

    state->PhaseIndex = next_index;
    state->StatePhaseAndInitFlag = 0;
    out.r2 = next_index;

    return out;
}

/* battle_processBattleResultPhase(r5 = battle state) */
Next battle_processBattleResultPhase(void) {
    ResultPhaseRegs out = process_battle_result_phase(G(BattleState, R5), R2, R3, R4);
    R2 = out.r2;
    R4 = out.saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStatePhaseHandler_80098BC ── */
void step_navi_display_then_chip_select(BattleState *battle);

/* the handlers of off_80098D0 (typed functions, called directly) */
void step_result_screen_sync(Rec_wait_for_result_screen_sync_state *state, u32 *count_or_tracked_id,
                             u32 *record_or_token, u32 *source_address, u32 *dest_address);
/* Selectors of off_80098D0 (a byte offset; the ROM words, in order: 0x080098d9, 0x08009917). */
enum {
    RUN_BATTLE_WAIT_FOR_RESULT_SCREEN_SYNC = 0,
    RUN_BATTLE_STEP_NAVI_DISPLAY_THEN_CHIP_SELECT = 4,
};

/* Look up the handler for the battle's current state phase in the jump table
 * and run it. The table is indexed by the phase byte (not scaled).
 * count_or_tracked_id is set from the last wait_for_result_screen_sync call; it stays as it is when there is none.
 * record_or_token_value is set from the last step_result_screen_sync call; it stays as it is when there is none. */
void dispatch_state_phase_battle_dispatchStatePhaseHandler_80098BC(BattleState *battle_state,
                                                                   Rec_wait_for_result_screen_sync_state *state,
                                                                   u32 *count_or_tracked_id,
                                                                   u32 *record_or_token_value) {
    u8 phase = battle_state->StatePhase;
    switch (phase) {
    case RUN_BATTLE_WAIT_FOR_RESULT_SCREEN_SYNC:
        u32 record_or_token = 0;
        u32 source_address = 0;
        u32 dest_address = 0;
        step_result_screen_sync(state, count_or_tracked_id, record_or_token_value, &source_address, &dest_address);
        break;
    case RUN_BATTLE_STEP_NAVI_DISPLAY_THEN_CHIP_SELECT:
        step_navi_display_then_chip_select(battle_state);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x78e8b500) */
        break;
    }
}

/* battle_dispatchStatePhaseHandler_80098BC: 080098BC-080098D8 THUMB
 *   inputs:  nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   clobbers: -
 *   preserved: - */
Next battle_dispatchStatePhaseHandler_80098BC(void) {
    dispatch_state_phase_battle_dispatchStatePhaseHandler_80098BC(
        G(BattleState, R5), G(Rec_wait_for_result_screen_sync_state, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_waitForResultScreenSync ── */
u32 prepare_and_request_battle_mode(Rec_busting_update_base *result_record);
TrackedIdMatch match_tracked_ids(u32 id);
EffectSlotSync restore_records_and_sync_slot(u32 class_count, u32 *source_address, u32 *dest_address, bool overflow_in);

void battle_resetLinkSyncFlags(void);
/* generated wrapper: battle_resetLinkSyncFlags_800B460 calls its typed function battle_resetLinkSyncFlags directly (C values, no guest registers) */
static inline void call_battle_resetLinkSyncFlags_800B460_battle_waitForResultScreenSync(void) {
    battle_resetLinkSyncFlags();
}

/* battle_waitForResultScreenSync: 080098D8-08009916 THUMB, bn6f asm00_1.s:14985. Result-screen wait
 * state. The first entry runs the screen setup and marks the sub-phase as initialized. Later entries
 * wait until both link sides report the same sync token, then reset the link flags, restore the result
 * records and advance the phase. Until then, a countdown runs and switches the state to 0xC after more
 * than 0xB4 frames. */

enum {
    RESULT_SCREEN_SYNC_TOKEN = 0x1F2F3F4F,
    RESULT_WAIT_FRAMES = 0xB4,
    RESULT_PHASE_SYNCED = 4,
    RESULT_STATE_TIMED_OUT = 0xC
};

/* One frame of the wait. The pointed-to values are scratch values that the callees leave behind;
 * each one is written or kept only on the paths where the game does so. */
void step_result_screen_sync(Rec_wait_for_result_screen_sync_state *state, u32 *count_or_tracked_id,
                             u32 *record_or_token, u32 *source_address, u32 *dest_address) {
    if (state->SubPhaseInitFlag == 0) {
        /* First entry: run the screen setup and start the countdown from zero. */
        u32 filled = prepare_and_request_battle_mode(dword_203CBE4);
        *count_or_tracked_id = filled;
        *record_or_token = A_eStruct203F7D8;

        state->CountdownTimer = 0;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    TrackedIdMatch match = match_tracked_ids(RESULT_SCREEN_SYNC_TOKEN);
    if (match.matched != 0) {
        /* Both sides are in sync: finish the link handshake and move on. */
        call_battle_resetLinkSyncFlags_800B460_battle_waitForResultScreenSync();
        EffectSlotSync sync =
            restore_records_and_sync_slot(RESULT_SCREEN_SYNC_TOKEN, source_address, dest_address, false);
        *count_or_tracked_id = sync.picker.picker_word2;
        *record_or_token = sync.picker.picker_word3;
        state->StatePhaseAndInitFlag = RESULT_PHASE_SYNCED;
        return;
    }

    *count_or_tracked_id = match.tracked_id;
    *record_or_token = RESULT_SCREEN_SYNC_TOKEN;

    /* Still waiting: count one more frame. The timeout test uses the count before it is cut to 16 bits. */
    u32 frames = state->CountdownTimer + 1;
    state->CountdownTimer = frames;
    if (frames > RESULT_WAIT_FRAMES) {
        state->Index_00 = RESULT_STATE_TIMED_OUT;
    }
}

SyncWaitResult wait_for_result_screen_sync(Rec_wait_for_result_screen_sync_state *state) {
    u32 count_or_tracked_id = 0;
    u32 record_or_token = 0;
    u32 source_address = 0;
    u32 dest_address = 0;

    step_result_screen_sync(state, &count_or_tracked_id, &record_or_token, &source_address, &dest_address);
    return (SyncWaitResult){0}; /* the state dispatcher ignores the result */
}

Next battle_waitForResultScreenSync(void) {
    u32 object = R5;
    u32 source_address = R6, dest_address = R7, return_lr = LR;
    step_result_screen_sync(G(Rec_wait_for_result_screen_sync_state, R5), &R2, &R3, &source_address, &dest_address);
    R6 = source_address, R7 = dest_address;
    R5 = object;
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── battle_stepNaviDisplayThenChipSelect ── */
u32 run_chip_select_battle_phase(BattleState *battle);

/* The chip select of a link battle, after the result screens are in step. */
void step_navi_display_then_chip_select(BattleState *battle) {
    run_chip_select_battle_phase(battle);
}

Next battle_stepNaviDisplayThenChipSelect(void) {
    step_navi_display_then_chip_select(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_fadeOutAndFreeObjectsStep_800993A ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 screen_fade_active_flag(void);
u32 music_game_state_tick(u32 r0_in, u32 r2_in);
u32 free_object_types(u32 type_mask);

enum {
    EXIT_FADE_TYPE = 0xC,
    EXIT_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET_battle_fadeOutAndFreeObjectsStep_800993A = 0,
    FADE_STILL_ACTIVE = 1,
    BATTLE_EXIT_OBJECT_TYPES = 0x1A, /* mask of the object types to free */
    BATTLE_STATE_AFTER_FADE_OUT_battle_fadeOutAndFreeObjectsStep_800993A = 8
};

/* Battle exit step: fade the screen out, then free the battle objects and
 * move the battle state machine on to state 8. */
BattleFadeOutResult update_battle_fade_out(BattleState *battleState, u32 lookupAddress) {
    BattleFadeOutResult result;

    /* First frame: start the fade */
    if (battleState->SubPhaseInitFlag == 0) {
        ScreenFadeResult started = set_screen_fade(EXIT_FADE_TYPE, EXIT_FADE_STEP,
                                                   FIRST_FADE_SLOT_OFFSET_battle_fadeOutAndFreeObjectsStep_800993A);
        battleState->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        result.lookupAddress = started.fade_params;
        result.lookupCursor = started.slot_offset;
        return result;
    }

    /* Wait for the fade */
    u32 fadeActive = screen_fade_active_flag();
    if (fadeActive == FADE_STILL_ACTIVE) {
        result.lookupAddress = lookupAddress;
        result.lookupCursor = 0;
        return result;
    }

    music_game_state_tick(fadeActive, lookupAddress);
    u32 objectTypeSlot = free_object_types(BATTLE_EXIT_OBJECT_TYPES);

    /* Hands over to battle_dispatchStateHandler_8007B80 via battle_main_8007800.
     * A word store: it also clears the three bytes after the state index. */
    *(u32 *)&battleState->StateIndex = BATTLE_STATE_AFTER_FADE_OUT_battle_fadeOutAndFreeObjectsStep_800993A;

    result.lookupAddress = A_ObjectMemoryPointers + objectTypeSlot;
    result.lookupCursor = A_ActiveObjectBitfieldPointers + objectTypeSlot;
    return result;
}

/* battle_fadeOutAndFreeObjectsStep_800993A(r5 = battle state */
Next battle_fadeOutAndFreeObjectsStep_800993A(void) {
    u32 return_address = LR;
    BattleFadeOutResult result = update_battle_fade_out(G(BattleState, R5), R2);
    R2 = result.lookupAddress;
    R3 = result.lookupCursor;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_showNaviMessageStep_8009966 ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
CurPETNaviInfo read_cur_pet_navi(void);

u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38_battle_showNaviMessageStep_8009966(
    u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result){result, result == 0, (s32)result < 0};
}

/* battle_showNaviMessageStep_8009966: 08009966-080099A4 THUMB, bn6f asm00_1.s:15079 */

enum {
    NAVI_MESSAGE_SCRIPT_BASE = 0x73, /* script index = base + current PET navi */
    NAVI_MESSAGE_WAIT_FLAG = 0x80,   /* chatbox event flag polled while the message is up */
    NAVI_MESSAGE_STEP_DONE = 4       /* value that marks a step as done and advances the state */
};

/* Show the current PET navi's message once, then wait for the chatbox before moving on.
 * size is set from the last chatbox_runScript_impl call; it stays as it is when there is none.
 * and_run_chatbox_script_value is set from the last reset_and_run_chatbox_script call; it stays as it is when there is none. */
void show_navi_message_step(BattleState *battle, u16 *message_scripts, u32 *size, u32 *and_run_chatbox_script_value) {
    /* First frame: run the navi's text script and mark it as started. */
    if (battle->SubPhaseInitFlag == 0) {
        u32 navi = read_cur_pet_navi().navi;
        CopyByEightWordsResult words_result =
            reset_and_run_chatbox_script(message_scripts, NAVI_MESSAGE_SCRIPT_BASE + navi);
        *and_run_chatbox_script_value = words_result.carried_word;
        *size = words_result.size;
        battle->SubPhaseInitFlag = NAVI_MESSAGE_STEP_DONE;
        return;
    }

    /* Later frames: keep waiting while the chatbox wait flag is set. */
    if (!call_chatbox_mask_eFlags2009F38_battle_showNaviMessageStep_8009966(NAVI_MESSAGE_WAIT_FLAG).z) {
        return;
    }

    /* Wait finished: advance the battle state and restart its phase. */
    battle->PhaseIndex = NAVI_MESSAGE_STEP_DONE;
    battle->StatePhaseAndInitFlag = 0;
}

Next battle_showNaviMessageStep_8009966(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    show_navi_message_step(G(BattleState, R5), G(u16, A_TextScriptCommError87370C0), &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchByIndex_80099A4 ── */
void advance_index_from_pause_intro(u32 spawn_y, u32 spawn_z, u32 spawn_params, u32 spawn_index, BattleState *state,
                                    u32 *seed_or_request, u32 *offset_or_flag_address);
void battle_state_dispatch_step(u32 intro_first, u32 intro_second, BattleState *battle_state);
void run_battle_step(BattleState *state, u32 dispatch_arg, u32 dispatch_kept, u32 dispatch_extra, u32 *carried_value,
                     const u32 *score_context, const u32 *kept_value);
void run_state_phase_handler_sub_8009BAC(BattleState *battleState, u32 *last_count_or_id, u32 *last_address_or_id);
FadeOutLeftovers run_fade_out(BattleState *state, u32 inherited_value);
void rfu_step_show_navi_comm_error(BattleState *comm_state, u16 *comm_error_archive, u32 *size,
                                   u32 *and_run_chatbox_script_value);

/* Selectors of off_80099B8 (a byte offset; the ROM words, in order: 0x080099e1, 0x08009a89, 0x00000000, 0x08009b21, 0x08009bad, 0x08009c2b, 0x00000000, 0x00000000, 0x00000000, 0x08009c57). */
enum {
    RUN_BATTLE_ADVANCE_INDEX_FROM_PAUSE_INTRO = 0,
    RUN_BATTLE_STATE_DISPATCH_STEP = 4,
    RUN_BATTLE_RUN_BATTLE_STEP = 12,
    RUN_BATTLE_RUN_RESULT_PHASE_HANDLER = 16,
    RUN_BATTLE_SUBPHASE_FADE_OUT = 20,
    RUN_RFU_STEP_SHOW_NAVI_COMM_ERROR = 36,
};

/* Run the handler of the current battle phase. The selector is a byte offset into the handler table. */
static void run_battle_phase_handler(BattleState *battleState, u32 spawn_y, u32 spawn_z, u32 spawn_params,
                                     u32 dispatch_kept, u32 spawn_index) {
    /* what the handlers leave in these is not read after the call */
    u32 seed_or_request = spawn_y;
    u32 offset_or_flag_address = spawn_z;
    u32 score_context = spawn_params;
    u32 kept_value = dispatch_kept;
    switch (battleState->PhaseIndex) {
    case RUN_BATTLE_ADVANCE_INDEX_FROM_PAUSE_INTRO:
        advance_index_from_pause_intro(spawn_y, spawn_z, spawn_params, spawn_index, battleState, &seed_or_request,
                                       &offset_or_flag_address);
        break;
    case RUN_BATTLE_STATE_DISPATCH_STEP:
        battle_state_dispatch_step(spawn_y, spawn_z, battleState);
        break;
    case RUN_BATTLE_RUN_BATTLE_STEP:
        run_battle_step(battleState, spawn_z, dispatch_kept, spawn_index, &seed_or_request, &score_context,
                        &kept_value);
        break;
    case RUN_BATTLE_RUN_RESULT_PHASE_HANDLER:
        run_state_phase_handler_sub_8009BAC(battleState, &seed_or_request, &offset_or_flag_address);
        break;
    case RUN_BATTLE_SUBPHASE_FADE_OUT:
        run_fade_out(battleState, spawn_y);
        break;
    case RUN_RFU_STEP_SHOW_NAVI_COMM_ERROR:
        rfu_step_show_navi_comm_error(battleState, (u16 *)(uintptr_t)A_TextScriptCommError87370C0, &seed_or_request,
                                      &offset_or_flag_address);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_dispatchByIndex_80099A4(r5 = battle state) */
Next battle_dispatchByIndex_80099A4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_sp = SP;
    run_battle_phase_handler(G(BattleState, R5), R2, R3, R4, R6, R7);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, SP = saved_sp;
    RETURN_TO_CALLER();
}

/* ── battle_advanceIndexFromPauseIntro_80099E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_advanceIndexFromPauseIntro_80099E0(void) {
    return get_battle_effects_GetBattleEffects();
}

PauseBattleResult pause_battle(void);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle(void) {
    pause_battle();
}

void apply_navi_stat_table_entry(void);
/* generated wrapper: battle_applyNaviStatTableEntry_8014178 calls its typed function apply_navi_stat_table_entry directly (C values, no guest registers) */
static inline void call_battle_applyNaviStatTableEntry_8014178(void) {
    apply_navi_stat_table_entry();
}

u32 read_alliance_permission_flags(void);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A(void) {
    return read_alliance_permission_flags();
}

void spawn_type4_with_active_flag(u32 x, u32 y, u32 z, u32 params);
HeldChipRollResult spawn_enemy_objects(BattleState *battle_state);
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);
void pause_intro_resume(void);
void run_selected_routines(u32 mask);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

/* battle_advanceIndexFromPauseIntro_80099E0: 080099E0-08009A68 (THUMB)
 * Advances the pause-intro state machine. The first pass (SubPhaseInitFlag == 0)
 * spawns the intro objects and starts the music. Later passes wait for the pause
 * to resume, then set the next battle index. */

#define SONG_NONE        0x63 /* PlayMusic is skipped for this song id */
#define SONG_PAUSE_INTRO 0x15 /* song used when the intro song effect is set */

enum {
    EFFECT_INTRO_SONG = 0x8,      /* battle effect: use the pause-intro song */
    EFFECT_COUNT_EVENTS = 0x400,  /* battle effect: count up instead of reloading the count */
    RESUME_STEP_DONE = 4,         /* StatePhase once the resume step has run */
    WAIT_FLAG_RESUMED = 1 << 1,   /* wait flag that lets the battle move on */
    INTRO_EVENT_FLAG_HIGH = 0x17, /* event flag 0x1735, high byte */
    INTRO_EVENT_FLAG_LOW = 0x35,  /* event flag 0x1735, low byte */
    NEXT_PHASE_DEFAULT = 4,       /* PhaseIndex when the event flag is clear */
    NEXT_PHASE_EVENT_SET = 0x24   /* PhaseIndex when the event flag is set */
};

/* Battle settings, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 Song;
    u8 pad_03[2];
    u8 EventCount;
} PauseIntroSettings;

/* First pass: spawn the intro objects, then start the intro music.
 * Returns the result of the held chip roll that ends the enemy spawn. */
static HeldChipRollResult pause_intro_init(u32 spawn_y, u32 spawn_z, u32 spawn_params, u32 spawn_index,
                                           BattleState *state) {
    u32 effects = call_GetBattleEffects_battle_advanceIndexFromPauseIntro_80099E0();
    u32 event_count;

    /* Either count up the events or reload the count from the settings. */
    if (effects & EFFECT_COUNT_EVENTS) {
        event_count = state->State4EventCount + 1;
    } else {
        event_count = (state->BattleSettings)->EventCount;
    }
    state->State4EventCount = event_count;

    spawn_type4_with_active_flag(event_count, spawn_y, spawn_z, spawn_params);
    HeldChipRollResult chip_roll = spawn_enemy_objects(state);

    call_PauseBattle();
    call_battle_applyNaviStatTableEntry_8014178();

    /* The intro song effect overrides the song of the battle settings. */
    u32 song;
    if (call_GetBattleEffects_battle_advanceIndexFromPauseIntro_80099E0() & EFFECT_INTRO_SONG) {
        song = SONG_PAUSE_INTRO;
    } else {
        song = (state->BattleSettings)->Song;
    }

    if (song != SONG_NONE) {
        play_music_PlayMusic(song, chip_roll.seed_or_ai_offset, 0, 0, 0);
    }

    state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
    return chip_roll;
}

/* Later passes: once the pause has resumed, set the next battle index.
 * The request word and the event flag byte's address are stored only when the battle moves on. */
static void pause_intro_resume_battle_advanceIndexFromPauseIntro_80099E0(BattleState *state, u32 *request_word,
                                                                         u32 *flag_address) {
    if (state->StatePhase == 0) {
        pause_intro_resume();
        state->StatePhase = RESUME_STEP_DONE;
    }

    /* Wait for the next pass until the resumed flag is set. */
    if ((call_battle_getStateUnk5c_800139A() & WAIT_FLAG_RESUMED) == 0) {
        return;
    }

    run_selected_routines(1);
    SetRequestBitsResult request = set_request_bits_eStruct2035280_SetRequestBits_801BECC(1);

    /* The event flag picks the next phase. */
    u32 next_phase = NEXT_PHASE_DEFAULT;
    EventFlagByte flag = story_flag_test_from_immediate(INTRO_EVENT_FLAG_HIGH, INTRO_EVENT_FLAG_LOW);
    if (flag.value & flag.mask) {
        next_phase = NEXT_PHASE_EVENT_SET;
    }

    state->PhaseIndex = next_phase;
    state->StatePhaseAndInitFlag = 0;

    *request_word = request.bits;
    *flag_address = flag.address;
}

void advance_index_from_pause_intro(u32 spawn_y, u32 spawn_z, u32 spawn_params, u32 spawn_index, BattleState *state,
                                    u32 *seed_or_request, u32 *offset_or_flag_address) {
    if (state->SubPhaseInitFlag == 0) {
        HeldChipRollResult chip_roll = pause_intro_init(spawn_y, spawn_z, spawn_params, spawn_index, state);
        *seed_or_request = chip_roll.seed_or_ai_offset;
        *offset_or_flag_address = chip_roll.sign_or_version_offset;
    } else {
        pause_intro_resume_battle_advanceIndexFromPauseIntro_80099E0(state, seed_or_request, offset_or_flag_address);
    }
}

Next battle_advanceIndexFromPauseIntro_80099E0(void) {
    /* register form: the original pops r4, r6, r7 on exit, so the callees' writes to them are undone here */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    advance_index_from_pause_intro(R2, R3, R4, R7, G(BattleState, R5), &R2, &R3);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pauseIntroResumeStateStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48_battle_pauseIntroResumeStateStep(u32 mask) {
    run_selected_routines(mask);
}

void battle_setupSceneFrame(void);
/* generated wrapper: battle_sceneFrameSetup_801DA24 calls its typed function battle_setupSceneFrame directly (C values, no guest registers) */
static inline void call_battle_sceneFrameSetup_801DA24(void) {
    battle_setupSceneFrame();
}

void post_battle_event(u32 event_kind, u32 event_arg);
/* generated wrapper: battle_eStruct2035280_postEvent_801E0A0 calls its typed function post_battle_event directly (C values, no guest registers) */
static inline void call_battle_eStruct2035280_postEvent_801E0A0(u32 event_kind, u32 event_arg) {
    post_battle_event(event_kind, event_arg);
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

enum { BATTLE_INTRO_RESUME_REQUEST_BITS = 0x404 };

/* Resume the battle intro and signal completion after refreshing the scene. */
void pause_intro_resume(void) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(BATTLE_INTRO_RESUME_REQUEST_BITS);
    call_dispatch_801DA48_battle_pauseIntroResumeStateStep(BATTLE_INTRO_RESUME_REQUEST_BITS);
    call_battle_sceneFrameSetup_801DA24();
    call_battle_eStruct2035280_postEvent_801E0A0(0, 0);
}

Next battle_pauseIntroResumeStateStep(void) {
    pause_intro_resume();
    RETURN_TO_CALLER();
}

/* ── battle_stateDispatchStep_8009A88 ── */
void battle_state4_event_wait_or_skip(BattleState *state);
void cross_net_battle_intro_step(u32 r2, u32 r3, BattleState *battle_state);
void wait10_then_goto_phase_c(BattleState *state);

/* The battle phase is a byte offset into the step handler table. */
enum { PHASE_EVENT_WAIT_OR_SKIP = 0, PHASE_CROSS_NET_INTRO = 4, PHASE_WAIT_THEN_GOTO_PHASE_C = 8 };

/* Run the step handler of the current battle phase. The intro values are only
 * handed on to the cross-net battle intro step. */
void battle_state_dispatch_step(u32 intro_first, u32 intro_second, BattleState *battle_state) {
    switch (battle_state->StatePhase) {
    case PHASE_EVENT_WAIT_OR_SKIP:
        battle_state4_event_wait_or_skip(battle_state);
        break;
    case PHASE_CROSS_NET_INTRO:
        cross_net_battle_intro_step(intro_first, intro_second, battle_state);
        break;
    case PHASE_WAIT_THEN_GOTO_PHASE_C:
        wait10_then_goto_phase_c(battle_state);
        break;
    default:
        break; /* no such phase in the handler table */
    }
}

Next battle_stateDispatchStep_8009A88(void) {
    bool starts_intro =
        G(BattleState, R5)->StatePhase == PHASE_CROSS_NET_INTRO && G(BattleState, R5)->SubPhaseInitFlag == 0;
    R4 = set_or_kept(starts_intro, R3, R4); /* the effect dispatch of the intro hands its last argument back there */
    battle_state_dispatch_step(R2, R3, G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battleState4EventWaitOrSkip ── */
/* Frames the state-4 event countdown runs before the battle moves on. */
#define STATE4_EVENT_COUNTDOWN_FRAMES 0xA
/* Battle state phase that leaves the event wait. */
#define BATTLE_STATE_PHASE_LEAVE_EVENT_WAIT 4
/* Battle state index entered when no state-4 events are pending. */
#define BATTLE_STATE_INDEX_NO_EVENTS 0xC

/* battleState4EventWaitOrSkip (0x08009AA8): state 4 event handling.
 * With a sub-phase active, count the countdown down and leave the state once it
 * goes negative. Otherwise start the countdown if there are state-4 events to show,
 * or move straight to state 0xC when there are none. */
void battle_state4_event_wait_or_skip(BattleState *state) {
    if (state->SubPhaseInitFlag != 0) {
        s32 timer = state->CountdownTimer - 1;
        state->CountdownTimer = timer;
        if (timer >= 0) {
            return;
        }
        state->StatePhaseAndInitFlag = BATTLE_STATE_PHASE_LEAVE_EVENT_WAIT;
        return;
    }

    if (state->State4EventCount != 0) {
        state->CountdownTimer = STATE4_EVENT_COUNTDOWN_FRAMES;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    /* no state-4 events: skip to the next state */
    state->PhaseIndex = BATTLE_STATE_INDEX_NO_EVENTS;
    state->StatePhaseAndInitFlag = 0;
}

/* battleState4EventWaitOrSkip(battle state pointer) */
Next battleState4EventWaitOrSkip(void) {
    battle_state4_event_wait_or_skip(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateCrossNetBattleIntroStep ── */
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
enum { CROSS_NET_PHASE_READY = 8 };

/* battle_stateCrossNetBattleIntroStep (0x08009AD8): intro step of a cross-net battle. If the sub-phase
 * init flag is clear, run the intro event dispatch and set the flag to 4. Otherwise wait for the
 * cross-net link to be ready; once it is, advance the state to 8. */
void cross_net_battle_intro_step(u32 effect_arg2, u32 effect_arg3, BattleState *battle_state) {
    u8 sub_phase_init = battle_state->SubPhaseInitFlag;

    if (sub_phase_init == 0) {
        /* First pass: dispatch the intro events, then mark the sub-phase as started. */
        u8 event_count = battle_state->State4EventCount;
        dispatch_kind_effect(0, event_count, effect_arg2, effect_arg3, false);
        battle_state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    /* Later passes: keep waiting while the cross-net link is not ready. */
    u32 link_ready = check_cross_net_battle_ready(false).status;
    if (link_ready != 0) {
        return;
    }

    /* Link is ready: move the battle state on to phase 8. */
    battle_state->StatePhaseAndInitFlag = CROSS_NET_PHASE_READY;
}

Next battle_stateCrossNetBattleIntroStep(void) {
    /* the effect dispatch hands its last argument back in r4 */
    R4 = set_or_kept(G(BattleState, R5)->SubPhaseInitFlag == 0, R3, R4);
    cross_net_battle_intro_step(R2, R3, G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateWait10FramesThenGotoPhaseC ── */
/* battle_stateWait10FramesThenGotoPhaseC: 08009AFC-08009B20 THUMB, bn6f asm00_1.s:15326. Countdown
 * step for a battle sub-phase. On the first call it arms a 10-frame countdown and sets the sub-phase
 * init flag to 4. On later calls it ticks the countdown down. When the countdown has run out, it moves
 * the battle state to phase 0xC and clears the state's phase/init word. */
enum {
    WAIT_FRAMES_battle_stateWait10FramesThenGotoPhaseC = 10,
    BATTLE_PHASE_AFTER_WAIT = 0xC,
};

void wait10_then_goto_phase_c(BattleState *state) {
    /* First call: arm the countdown and mark the sub-phase as initialised. */
    if (state->SubPhaseInitFlag == 0) {
        state->CountdownTimer = WAIT_FRAMES_battle_stateWait10FramesThenGotoPhaseC;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    /* Later calls: tick down by one; still running while there was time left before this tick. */
    if (state->CountdownTimer-- != 0) {
        return;
    }

    /* Countdown finished: go to the next phase and clear the phase/init word. */
    state->PhaseIndex = BATTLE_PHASE_AFTER_WAIT;
    state->StatePhaseAndInitFlag = 0;
}

/* Thin adapter: no branches. */
Next battle_stateWait10FramesThenGotoPhaseC(void) {
    wait10_then_goto_phase_c(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runBattleStep_8009B20 ── */
void clear_work_area_203CA70(void);
u32 dispatch_post_move_substate(u32 effectArg2, u32 effectArg3, u32 wait_arg4);
CallerRegs_someChipHandValidationHappensHere_800B090 validate_hand_chip(u32 r0In, u32 r1In, u32 r2In);
BattleScoreResult battle_bustingLevelCategoryForEffect(void);

typedef struct {
    u32 score, leftover_value;
} call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20;
/* generated wrapper: battle_bustingLevelCategoryForEffect_800AF84 calls its typed function battle_bustingLevelCategoryForEffect directly (C values, no guest registers) */
static inline call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20
call_battle_bustingLevelCategoryForEffect_800AF84_battle_runBattleStep_8009B20(u32 kept_value, u32 score_context) {
    BattleScoreResult result = battle_bustingLevelCategoryForEffect();
    return (call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20){
        result.score, result.last_score_factor_value};
}

u32 set_player_object_end_byte(u8 value);
/* generated wrapper: eStruct200A008_setUnk03 calls its typed function set_player_object_end_byte directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk03_battle_runBattleStep_8009B20(u32 value) {
    set_player_object_end_byte((u8)value);
}

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_runBattleStep_8009B20(u32 battle_result) {
    store_battle_result(battle_result);
}

void set_ow_player_object_end(u8 value);
/* generated wrapper: eStruct200A008_setUnk00 calls its typed function set_ow_player_object_end directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk00_battle_runBattleStep_8009B20(u32 value) {
    set_ow_player_object_end((u8)value);
}

u32 scan_battle_event_table(void);
/* generated wrapper: battle_scanPendingEventFlags_800B6F2 calls its typed function scan_battle_event_table directly (C values, no guest registers) */
static inline void call_battle_scanPendingEventFlags_800B6F2_battle_runBattleStep_8009B20(void) {
    scan_battle_event_table();
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_runBattleStep_8009B20(void) {
    return get_battle_effects_GetBattleEffects();
}

CustChargeCompare compare_phase_to_cust_charge(void);
/* generated wrapper: battle_comparePhaseToCustCharge calls its typed function compare_phase_to_cust_charge directly (C values, no guest registers) */
static inline u32 call_battle_comparePhaseToCustCharge_battle_runBattleStep_8009B20(void) {
    return compare_phase_to_cust_charge().result;
}

enum {
    /* battle outcomes reported by the sub-state dispatcher */
    OUTCOME_PENDING = 0,
    OUTCOME_SCORED_WITH_EVENTS = 1,
    OUTCOME_SCORED_BY_EFFECTS = 2,
    OUTCOME_RESULT_ONLY = 7,

    /* battle effect bits that decide the next phase after an effect-scored outcome */
    EFFECT_SCORE_PHASE_ENABLE = 0x8,
    EFFECT_SCORE_PHASE_MODE = 0x2,
    EFFECT_SCORE_PHASE_CHECKS_CHARGE = 0x400,

    /* phase index that normally follows this step */
    PHASE_INDEX_AFTER_OUTCOME = 0x14
};

/* Store the battle result, then record the busting level category. */
static call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20
record_busting_level_battle_runBattleStep_8009B20(BattleState *state, u32 outcome, u32 kept_value, u32 score_context) {
    call_setTwoStructs_800A840_battle_runBattleStep_8009B20(outcome);
    call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20 busting =
        call_battle_bustingLevelCategoryForEffect_800AF84_battle_runBattleStep_8009B20(kept_value, score_context);
    state->BustingLevelCategory = busting.score;
    call_eStruct200A008_setUnk00_battle_runBattleStep_8009B20(busting.score);
    return busting;
}

/* Run one step of the battle. Once an outcome is reported, move the battle state on to its next
 * phase index. The pointed-to values are live: the sub-state dispatcher can change them, so each
 * is read only when it is needed. carried_value receives the new phase index when there is one,
 * and otherwise keeps what the dispatcher left there. */
void run_battle_step(BattleState *state, u32 dispatch_arg, u32 dispatch_kept, u32 dispatch_extra, u32 *carried_value,
                     const u32 *score_context, const u32 *kept_value) {
    /* first frame of this sub-phase: clear the work area */
    if (state->SubPhaseInitFlag == 0) {
        clear_work_area_203CA70();
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
    }

    u32 outcome = dispatch_post_move_substate(0, dispatch_arg, 0);

    /* The hand check preserves the outcome and the carried value. Its second argument is only
     * handed back to the caller, and this step has no use for it. */
    u32 carried = *carried_value;
    validate_hand_chip(outcome, 0, carried);
    *carried_value = carried;

    if (outcome == OUTCOME_PENDING) {
        return;
    }

    call_eStruct200A008_setUnk03_battle_runBattleStep_8009B20(state->BattlePhase);

    u32 next_index = PHASE_INDEX_AFTER_OUTCOME;
    if (outcome == OUTCOME_SCORED_WITH_EVENTS) {
        record_busting_level_battle_runBattleStep_8009B20(state, OUTCOME_SCORED_WITH_EVENTS, *kept_value,
                                                          *score_context);
        call_battle_scanPendingEventFlags_800B6F2_battle_runBattleStep_8009B20();
    } else if (outcome == OUTCOME_SCORED_BY_EFFECTS) {
        call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20 busting =
            record_busting_level_battle_runBattleStep_8009B20(state, OUTCOME_SCORED_BY_EFFECTS, *kept_value,
                                                              *score_context);
        u32 effects = call_GetBattleEffects_battle_runBattleStep_8009B20();
        if ((effects & EFFECT_SCORE_PHASE_ENABLE) && (effects & EFFECT_SCORE_PHASE_MODE)) {
            /* in these cases the index is the value the busting level computation left behind */
            if (!(effects & EFFECT_SCORE_PHASE_CHECKS_CHARGE) ||
                call_battle_comparePhaseToCustCharge_battle_runBattleStep_8009B20() != 0) {
                next_index = busting.leftover_value;
            }
        }
    } else if (outcome == OUTCOME_RESULT_ONLY) {
        call_setTwoStructs_800A840_battle_runBattleStep_8009B20(OUTCOME_RESULT_ONLY);
    }

    state->PhaseIndex = next_index;
    state->StatePhaseAndInitFlag = 0;
    *carried_value = next_index;
}

/* battle_runBattleStep_8009B20(r3, r5 = battle state, r6, r7) -> r2; r4 and r5 are kept */
Next battle_runBattleStep_8009B20(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_lr = LR;
    run_battle_step(G(BattleState, R5), R3, R6, R7, &R2, &R4, &R6);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_runResultPhaseHandler_8009BAC ── */
void run_result_screen_state(BattleState *battle);
void battle_wait_link_sync_tick(Rec_battle_wait_link_sync_tick_battle *battle, u32 *last_count_or_id,
                                u32 *last_address_or_id);

/* The battle state's phase byte is a byte offset into the handler table. */
enum { PHASE_WAIT_LINK_RESULT_SYNC = 0, PHASE_RESULT_SCREEN = 4 };

/* Runs the handler for the current result phase of the battle: the link result
 * sync wait or the result screen. The two words receive what the sync wait last read. */
void run_state_phase_handler_sub_8009BAC(BattleState *battleState, u32 *last_count_or_id, u32 *last_address_or_id) {
    switch (battleState->StatePhase) {
    case PHASE_WAIT_LINK_RESULT_SYNC:
        battle_wait_link_sync_tick((Rec_battle_wait_link_sync_tick_battle *)battleState, last_count_or_id,
                                   last_address_or_id);
        break;
    case PHASE_RESULT_SCREEN:
        run_result_screen_state(battleState);
        break;
    default:
        break; /* no handler: the table has only two entries */
    }
}

/* battle_runResultPhaseHandler_8009BAC: runs the state phase handler for the battle state, then returns
 * to the caller. */
Next battle_runResultPhaseHandler_8009BAC(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = G(BattleState, R5)->StatePhase;
    R1 = off_8009BC0[R0 / sizeof(u32)];
    run_state_phase_handler_sub_8009BAC(G(BattleState, R5), &R2, &R3);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitLinkResultSyncTick_8009BC8 ── */
void battle_resetLinkSyncFlags(void);

u32 prepare_and_request_battle_mode(Rec_busting_update_base *result_record);
TrackedIdMatch match_tracked_ids(u32 id);
void copy_link_packets_and_sync_effects(void);

enum {
    LINK_RESULT_SYNC_ID = 0x1F2F3F4F,  /* id both link sides post when their results are ready */
    SYNCED_RECORD_BYTES = 0xC,         /* size of one copied link record */
    RESULT_SYNC_TIMEOUT_FRAMES = 0xB4, /* frames to wait for the partner */
    RESULT_SYNC_TIMEOUT_STATE = 0xC,   /* battle state entered when the partner never answers */
    RESULT_SYNC_DONE_PHASE = 4         /* phase (with its init flag cleared) after the results arrive */
};

/* One tick of the wait for the link result sync. last_count_or_id and last_address_or_id receive
 * what the last callee read: the filled result's count and the link block's address, later the partner's id or
 * the size of the copied link record, and the id it was compared with. */
void battle_wait_link_sync_tick(Rec_battle_wait_link_sync_tick_battle *battle, u32 *last_count_or_id,
                                u32 *last_address_or_id) {
    if (battle->SubPhaseInitFlag == 0) {
        /* First tick: run the link setup and move to the next sub-phase. */
        u32 filled = prepare_and_request_battle_mode(dword_203CBE4);
        battle->CountdownTimer = 0;
        battle->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        *last_count_or_id = filled;
        *last_address_or_id = A_eStruct203F7D8;
        return;
    }

    /* Later ticks: wait until both sides have matching tracked IDs. */
    TrackedIdMatch match = match_tracked_ids(LINK_RESULT_SYNC_ID);
    *last_address_or_id = LINK_RESULT_SYNC_ID;
    if (match.matched != 0) {
        battle_resetLinkSyncFlags();
        copy_link_packets_and_sync_effects();
        *last_count_or_id = SYNCED_RECORD_BYTES;
        battle->StatePhaseAndInitFlag = RESULT_SYNC_DONE_PHASE;
        return;
    }

    *last_count_or_id = match.tracked_id;

    /* Not matched yet: count the frame, and after the timeout hand off to the frame runner. */
    u32 newTimer = (u32)battle->CountdownTimer + 1;
    battle->CountdownTimer = newTimer;
    if (newTimer > RESULT_SYNC_TIMEOUT_FRAMES) {
        battle->Index_00 = RESULT_SYNC_TIMEOUT_STATE;
    }
}

Next battle_waitLinkResultSyncTick_8009BC8(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_wait_link_sync_tick(G(Rec_battle_wait_link_sync_tick_battle, R5), &R2, &R3);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stateResultScreenHandler ── */
u32 run_chip_select_battle_phase(BattleState *battle);

/* The chip select after the result screen. */
void run_result_screen_state(BattleState *battle) {
    run_chip_select_battle_phase(battle);
}

Next battle_stateResultScreenHandler(void) {
    run_result_screen_state(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_subphaseFadeOut ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 screen_fade_active_flag(void);
u32 music_game_state_tick(u32 r0_in, u32 r2_in);
u32 free_object_types(u32 type_mask);

enum {
    BATTLE_FADE_OUT_ID = 0x0C, /* screen fade used to leave the battle */
    BATTLE_FADE_OUT_SPEED = 0x10,
    BATTLE_FADE_OUT_FREED_TYPES = 0x1A, /* mask of object type bits to free */
    BATTLE_MAIN_STATE_AFTER_FADE = 8
};

/* Fade-out subphase of the battle transition (0x08009C2A).
 *
 * First entry into the subphase: start a screen fade and mark the subphase
 * initialised so this only happens once.
 * Every later entry: wait until the fade has finished, then stop the battle
 * music, free the battle objects and switch battle main to its next state.
 *
 * The inherited value carries no data used here; it is passed on to the fade
 * and music calls, and handed back while the fade is still running.
 */
FadeOutLeftovers run_fade_out(BattleState *state, u32 inherited_value) {
    if (state->SubPhaseInitFlag == 0) {
        /* One-time setup: start the fade in the first fade slot. */
        ScreenFadeResult started = set_screen_fade(BATTLE_FADE_OUT_ID, BATTLE_FADE_OUT_SPEED, 0);
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return (FadeOutLeftovers){started.fade_params, started.slot_offset};
    }

    u32 active_flag = screen_fade_active_flag();
    if (active_flag == 1) { /* fade still in progress */
        return (FadeOutLeftovers){inherited_value, 0};
    }

    /* Fade finished: silence the battle music, then free the objects. */
    music_game_state_tick(active_flag, inherited_value);
    u32 table_offset = free_object_types(BATTLE_FADE_OUT_FREED_TYPES);

    /* Hand control back to battle main in its next state. This is a word
     * store: it also clears the bytes that follow the state index. */
    *(u32 *)&state->StateIndex = BATTLE_MAIN_STATE_AFTER_FADE;

    return (FadeOutLeftovers){A_ObjectMemoryPointers + table_offset, A_ActiveObjectBitfieldPointers + table_offset};
}

Next battle_subphaseFadeOut(void) {
    FadeOutLeftovers leftovers = run_fade_out(G(BattleState, R5), R2);
    R2 = leftovers.data_addr;
    R3 = leftovers.table_pos;
    RETURN_TO_CALLER();
}

/* ── rfu_stepShowNaviCommError ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_rfu_stepShowNaviCommError;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_rfu_stepShowNaviCommError
call_chatbox_mask_eFlags2009F38_rfu_stepShowNaviCommError(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_rfu_stepShowNaviCommError){result, result == 0, (s32)result < 0};
}

CurPETNaviInfo read_cur_pet_navi(void);

enum {
    COMM_ERROR_SCRIPT_BASE = 0x73, /* script index of the error text for navi 0 */
    COMM_ERROR_TEXT_SHOWN = 4,     /* the error text has been started */
    CHATBOX_BUSY_FLAG = 0x80,      /* chatbox event flag that stays set while the text is up */
    COMM_STATE_AFTER_ERROR = 4     /* state to advance to once the chatbox is done */
};

/* Shows the current PET navi's comm-error text once, then waits for the chatbox
 * flag to clear before advancing the enclosing state.
 * size is set from the last chatbox_runScript_impl call; it stays as it is when there is none.
 * and_run_chatbox_script_value is set from the last reset_and_run_chatbox_script call; it stays as it is when there is none. */
void rfu_step_show_navi_comm_error(BattleState *comm_state, u16 *comm_error_archive, u32 *size,
                                   u32 *and_run_chatbox_script_value) {
    if (comm_state->SubPhaseInitFlag == 0) {
        /* First call: show the error text for the current PET navi. */
        u32 navi = read_cur_pet_navi().navi;
        CopyByEightWordsResult words_result =
            reset_and_run_chatbox_script(comm_error_archive, COMM_ERROR_SCRIPT_BASE + navi);
        *and_run_chatbox_script_value = words_result.carried_word;
        *size = words_result.size;
        comm_state->SubPhaseInitFlag = COMM_ERROR_TEXT_SHOWN;
        return;
    }

    /* Text is already shown: wait until the chatbox flag is clear. */
    call_chatbox_mask_eFlags2009F38_result_rfu_stepShowNaviCommError mask =
        call_chatbox_mask_eFlags2009F38_rfu_stepShowNaviCommError(CHATBOX_BUSY_FLAG);
    if (!mask.z) {
        return;
    }

    /* Chatbox done: advance the state and clear the halfword at +2 (including the shown marker). */
    comm_state->PhaseIndex = COMM_STATE_AFTER_ERROR;
    comm_state->StatePhaseAndInitFlag = 0;
}

/* rfu_stepShowNaviCommError: 08009C56-08009C94 */
Next rfu_stepShowNaviCommError(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    rfu_step_show_navi_comm_error(G(BattleState, R5), G(u16, A_TextScriptCommError87370C0), &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchPhaseByStateIndex_8009C94 ── */
void init_battle_phase(BattleState *state, u32 *y_or_request, u32 *z_or_flags, u32 spawn_params, u32 enemy_setup_word);
void run_battle_state_phase(BattleState *battle_state, u32 dispatch_arg2, u32 dispatch_arg3, u32 last_dispatch_arg,
                            bool entry_overflow, SubPhaseStepResult *step);
void dispatch_battle_phase_battle_dispatchPhaseHandler(
    BattleState *battle_state, Rec_run_dust_man_undernet_tutorial_text_battle_state *battle_state_2, u32 *copied_size,
    u32 *carried_word);
BattleOutcomeResult resolve_battle_outcome(BattleState *battleState, u32 stepArg, u32 scoreContext, u32 keptValue,
                                           u32 stepContext, BattleScoreResult *busting, const u32 *alternatePhase);
void dispatch_state_phase_battle_dispatchStatePhase(BattleState *battle_state,
                                                    Rec_battle_waitLinkResultsSyncPhaseStep_state *state,
                                                    u32 *last_count_or_id, u32 *last_address_or_id);
ScreenFadeResult fade_out_phase(BattleState *state, u32 callerData);
void show_navi_text_script_then_advance(BattleState *state, u16 *comm_error_scripts, u32 *size,
                                        u32 *and_run_chatbox_script_value);

/* Selectors of off_8009CA8 (a byte offset; the ROM words, in order: 0x08009cd1, 0x08009d79, 0x08009e11, 0x08009e57, 0x08009ee3, 0x08009f5f, 0x00000000, 0x00000000, 0x00000000, 0x08009f8b). */
enum {
    RUN_BATTLE_INIT_BATTLE_PHASE = 0,
    RUN_BATTLE_RUN_STATE_PHASE_HANDLER = 4,
    RUN_BATTLE_DISPATCH_PHASE_HANDLER = 8,
    RUN_BATTLE_RESOLVE_BATTLE_OUTCOME = 12,
    RUN_BATTLE_DISPATCH_STATE_PHASE = 16,
    RUN_BATTLE_FADE_OUT_PHASE = 20,
    RUN_BATTLE_SHOW_NAVI_TEXT_SCRIPT_THEN_ADVANCE = 36,
};

/* Run the handler of the current battle phase. The selector is a byte offset into the handler table. */
static void dispatch_battle_phase_battle_dispatchPhaseByStateIndex_8009C94(BattleState *battleState, u32 dispatch_arg2,
                                                                           u32 dispatch_arg3, u32 spawn_params,
                                                                           u32 keptValue, u32 enemy_setup_word) {
    /* what the handlers leave in these is not read after the call */
    u32 y_or_request = dispatch_arg2;
    u32 z_or_flags = dispatch_arg3;
    SubPhaseStepResult step = {0};
    BattleScoreResult busting = {0};
    switch (battleState->PhaseIndex) {
    case RUN_BATTLE_INIT_BATTLE_PHASE:
        init_battle_phase(battleState, &y_or_request, &z_or_flags, spawn_params, enemy_setup_word);
        break;
    case RUN_BATTLE_RUN_STATE_PHASE_HANDLER:
        run_battle_state_phase(battleState, dispatch_arg2, dispatch_arg3, spawn_params, false, &step);
        break;
    case RUN_BATTLE_DISPATCH_PHASE_HANDLER:
        dispatch_battle_phase_battle_dispatchPhaseHandler(
            battleState, (Rec_run_dust_man_undernet_tutorial_text_battle_state *)battleState, &y_or_request,
            &z_or_flags);
        break;
    case RUN_BATTLE_RESOLVE_BATTLE_OUTCOME:
        resolve_battle_outcome(battleState, dispatch_arg3, spawn_params, keptValue, enemy_setup_word, &busting,
                               &busting.last_score_factor_value);
        break;
    case RUN_BATTLE_DISPATCH_STATE_PHASE:
        dispatch_state_phase_battle_dispatchStatePhase(
            battleState, (Rec_battle_waitLinkResultsSyncPhaseStep_state *)battleState, &y_or_request, &z_or_flags);
        break;
    case RUN_BATTLE_FADE_OUT_PHASE:
        fade_out_phase(battleState, dispatch_arg2);
        break;
    case RUN_BATTLE_SHOW_NAVI_TEXT_SCRIPT_THEN_ADVANCE:
        show_navi_text_script_then_advance(battleState, (u16 *)(uintptr_t)A_TextScriptCommError87370C0, &y_or_request,
                                           &z_or_flags);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_dispatchPhaseByStateIndex_8009C94(r5 = battle state) */
Next battle_dispatchPhaseByStateIndex_8009C94(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_sp = SP;
    dispatch_battle_phase_battle_dispatchPhaseByStateIndex_8009C94(G(BattleState, R5), R2, R3, R4, R6, R7);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, SP = saved_sp;
    RETURN_TO_CALLER();
}

/* ── battle_initBattlePhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_initBattlePhase(void) {
    return get_battle_effects_GetBattleEffects();
}

PauseBattleResult pause_battle(void);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle_battle_initBattlePhase(void) {
    pause_battle();
}

void apply_navi_stat_table_entry(void);
/* generated wrapper: battle_applyNaviStatTableEntry_8014178 calls its typed function apply_navi_stat_table_entry directly (C values, no guest registers) */
static inline void call_battle_applyNaviStatTableEntry_8014178_battle_initBattlePhase(void) {
    apply_navi_stat_table_entry();
}

u32 read_alliance_permission_flags(void);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A_battle_initBattlePhase(void) {
    return read_alliance_permission_flags();
}

void spawn_type4_with_active_flag(u32 x, u32 y, u32 z, u32 params);
HeldChipRollResult spawn_enemy_objects(BattleState *battle_state);
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);
void run_transition_frame(void);
void run_selected_routines(u32 mask);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

/* GetBattleEffects bits tested here */
#define EFFECT_KEEPS_EVENT_COUNT 0x400 /* count up instead of reloading from the settings */
#define EFFECT_FIXED_SONG        0x8   /* play FIXED_BATTLE_SONG instead of the settings' song */

enum {
    FIXED_BATTLE_SONG = 0x15,
    NO_SONG_CHANGE = 0x63,
    STATE_PHASE_TRANSITION_STARTED = 4,
    WAIT_FLAG_TRANSITION_DONE = 2,
    SCENE_SETUP_MASK = 1,
    SCENE_REQUEST_BITS = 1,
    INTRO_EVENT_FLAG_HIGH_battle_initBattlePhase = 0x17, /* EVENT_1735 */
    INTRO_EVENT_FLAG_LOW_battle_initBattlePhase = 0x35,
    NEXT_PHASE_DEFAULT_battle_initBattlePhase = 4,
    NEXT_PHASE_EVENT_FLAG_SET = 0x24
};

/* First frame: set up the battlefield, spawn the objects, pause and start the music.
 * y_or_request and z_or_flags start as the spawner's y and z; the held chip roll replaces both, and they are
 * handed back to the caller. */
static void set_up_battle(BattleState *state, u32 *y_or_request, u32 *z_or_flags, u32 spawn_params,
                          u32 enemy_setup_word) {
    u32 event_count;

    if (call_GetBattleEffects_battle_initBattlePhase() & EFFECT_KEEPS_EVENT_COUNT) {
        event_count = state->State4EventCount + 1;
    } else {
        event_count = state->BattleSettings->EventCount;
    }
    state->State4EventCount = event_count;

    spawn_type4_with_active_flag(event_count, *y_or_request, *z_or_flags, spawn_params);
    HeldChipRollResult chip_roll = spawn_enemy_objects(state);
    *y_or_request = chip_roll.seed_or_ai_offset;
    *z_or_flags = chip_roll.sign_or_version_offset;

    call_PauseBattle_battle_initBattlePhase();
    call_battle_applyNaviStatTableEntry_8014178_battle_initBattlePhase();

    u32 song;
    if (call_GetBattleEffects_battle_initBattlePhase() & EFFECT_FIXED_SONG) {
        song = FIXED_BATTLE_SONG;
    } else {
        song = state->BattleSettings->Song;
    }
    if (song != NO_SONG_CHANGE) {
        /* starting the music keeps both handed-back words */
        play_music_result music = play_music_PlayMusic(song, *y_or_request, 0, *y_or_request, *z_or_flags);
        *y_or_request = music.preserved_2;
        *z_or_flags = music.preserved_3;
    }

    state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
}

/* Later frames: run the screen transition, then move on to the next battle state. */
static void run_battle_transition(BattleState *state, u32 *y_or_request, u32 *z_or_flags) {
    if (state->StatePhase == 0) {
        run_transition_frame();
        state->StatePhase = STATE_PHASE_TRANSITION_STARTED;
    }

    /* wait until the transition's wait flag is set */
    if (!(call_battle_getStateUnk5c_800139A_battle_initBattlePhase() & WAIT_FLAG_TRANSITION_DONE)) {
        return;
    }

    run_selected_routines(SCENE_SETUP_MASK);
    *y_or_request = set_request_bits_eStruct2035280_SetRequestBits_801BECC(SCENE_REQUEST_BITS).bits;

    u32 next_phase = NEXT_PHASE_DEFAULT_battle_initBattlePhase;
    EventFlagByte intro_flag = story_flag_test_from_immediate(INTRO_EVENT_FLAG_HIGH_battle_initBattlePhase,
                                                              INTRO_EVENT_FLAG_LOW_battle_initBattlePhase);
    *z_or_flags = intro_flag.address;
    if (intro_flag.value & intro_flag.mask) {
        next_phase = NEXT_PHASE_EVENT_FLAG_SET;
    }
    state->PhaseIndex = next_phase;
    state->StatePhaseAndInitFlag = 0;
}

void init_battle_phase(BattleState *state, u32 *y_or_request, u32 *z_or_flags, u32 spawn_params, u32 enemy_setup_word) {
    if (state->SubPhaseInitFlag == 0) {
        set_up_battle(state, y_or_request, z_or_flags, spawn_params, enemy_setup_word);
    } else {
        run_battle_transition(state, y_or_request, z_or_flags);
    }
}

/* battle_initBattlePhase(r5 = battle state; r2, r3, r4, r7 used by the spawners); r4, r6, r7 preserved */
Next battle_initBattlePhase(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    init_battle_phase(G(BattleState, R5), &R2, &R3, R4, R7);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_transitionFrameStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

void run_selected_routines(u32 mask);

void battle_setupSceneFrame(void);
/* generated wrapper: battle_sceneFrameSetup_801DA24 calls its typed function battle_setupSceneFrame directly (C values, no guest registers) */
static inline void call_battle_sceneFrameSetup_801DA24_battle_transitionFrameStep(void) {
    battle_setupSceneFrame();
}

void post_battle_event(u32 event_kind, u32 event_arg);
/* generated wrapper: battle_eStruct2035280_postEvent_801E0A0 calls its typed function post_battle_event directly (C values, no guest registers) */
static inline void call_battle_eStruct2035280_postEvent_801E0A0_battle_transitionFrameStep(u32 event_kind,
                                                                                           u32 event_arg) {
    post_battle_event(event_kind, event_arg);
}

/* HUD / scene elements refreshed on every frame of a battle transition. */
#define TRANSITION_REQUEST_BITS 0x404

/* Per-frame update while a battle transition is running: request and dispatch
 * the transition's elements, set up the battle scene for this frame, then post
 * event 0 to the eStruct2035280 handler. */
void run_transition_frame(void) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(TRANSITION_REQUEST_BITS);
    run_selected_routines(TRANSITION_REQUEST_BITS);
    call_battle_sceneFrameSetup_801DA24_battle_transitionFrameStep();
    call_battle_eStruct2035280_postEvent_801E0A0_battle_transitionFrameStep(0, 0);
}

/* battle_transitionFrameStep() */
Next battle_transitionFrameStep(void) {
    run_transition_frame();
    RETURN_TO_CALLER();
}

/* ── battle_runStatePhaseHandler_8009D78 ── */
enum {
    /* byte offsets of the phase handlers */
    PHASE_STATE4_WAIT = 0,
    PHASE_DISPATCH_THEN_WAIT_CROSS_NET = 4,
    PHASE_COUNTDOWN_THEN_ADVANCE = 8,
};

void update_state4_wait(BattleState *battle_state);
SubPhaseStepResult battle_sub_phase_step_sub_8009DC8(BattleState *battleState, u32 dispatchArg2, u32 dispatchArg3,
                                                     u32 carriedValue, bool entryOverflow);
EventWaitResult battle_wait_then_advance(BattleState *battle_state);

/* Run the handler for the battle state's current phase. Only the dispatch-then-wait phase
 * replaces the step result; the other phases leave it as it was passed in. */
void run_battle_state_phase(BattleState *battle_state, u32 dispatch_arg2, u32 dispatch_arg3, u32 last_dispatch_arg,
                            bool entry_overflow, SubPhaseStepResult *step) {
    switch (battle_state->StatePhase) {
    case PHASE_STATE4_WAIT:
        update_state4_wait(battle_state);
        break;
    case PHASE_DISPATCH_THEN_WAIT_CROSS_NET:
        *step = battle_sub_phase_step_sub_8009DC8(battle_state, dispatch_arg2, dispatch_arg3, last_dispatch_arg,
                                                  entry_overflow);
        break;
    case PHASE_COUNTDOWN_THEN_ADVANCE:
        battle_wait_then_advance(battle_state);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
}

/* battle_runStatePhaseHandler_8009D78(r5 = battle state) */
Next battle_runStatePhaseHandler_8009D78(void) {
    u32 saved5 = R5, saved6 = R6;
    SubPhaseStepResult step = {.effect.effect_arg3 = R3, .carriedValue = R4};
    run_battle_state_phase(G(BattleState, R5), R2, R3, R4, OVERFLOW_FLAG(), &step);
    R3 = step.effect.effect_arg3;
    R4 = step.carriedValue;
    R5 = saved5;
    R6 = saved6;
    RETURN_TO_CALLER();
}

/* ── battle_state4WaitCountdownTick_8009D98 ── */
/* Values written by this sub-state of the battle state machine. */
enum {
    WAIT_FRAMES_sub_8009D98 = 10,    /* delay before moving on when events are pending */
    NEXT_STATE_PHASE = 4,            /* state phase entered when the countdown expires */
    NEXT_STATE_INDEX_sub_8009D98 = 8 /* state entered at once when no events are pending */
};

/* If any State4 events were counted, wait a short countdown and then advance
 * the state phase; otherwise switch straight to the next battle state. */
void update_state4_wait(BattleState *battle_state) {
    if (battle_state->SubPhaseInitFlag != 0) {
        /* countdown running: tick it, and advance once it goes below zero */
        s32 timer = battle_state->CountdownTimer - 1;

        battle_state->CountdownTimer = timer;
        if (timer < 0) {
            battle_state->StatePhaseAndInitFlag = NEXT_STATE_PHASE;
        }
    } else if (battle_state->State4EventCount != 0) {
        /* first frame with events pending: start the countdown */
        battle_state->CountdownTimer = WAIT_FRAMES_sub_8009D98;
        battle_state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
    } else {
        /* nothing to wait for */
        battle_state->PhaseIndex = NEXT_STATE_INDEX_sub_8009D98;
        battle_state->StatePhaseAndInitFlag = 0;
    }
}

/* battle_state4WaitCountdownTick_8009D98: the battle state is passed in the register R5 */
Next battle_state4WaitCountdownTick_8009D98(void) {
    update_state4_wait(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateDispatchKind0ThenWaitCrossNet_8009DC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_sub_8009DC8(void) {
    return check_cross_net_battle_ready(false).status;
}

KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

enum {
    STATE_PHASE_AFTER_CROSS_NET_WAIT = 8 /* state phase entered once the cross-net wait is over */
};

/* Two-step battle phase handler. First visit: start the kind-0 battle effect, passing the
 * state-4 event count, and mark the sub-phase as initialised. Later visits: wait until the
 * cross-net check returns 0, then move on to the next state phase. */
SubPhaseStepResult battle_sub_phase_step_sub_8009DC8(BattleState *battleState, u32 dispatchArg2, u32 dispatchArg3,
                                                     u32 carriedValue, bool entryOverflow) {
    /* Without a dispatch, the last argument and the carried value come back unchanged. */
    SubPhaseStepResult result = {{0, dispatchArg3, 0, 0}, carriedValue};

    if (battleState->SubPhaseInitFlag == 0) {
        result.effect =
            dispatch_kind_effect(0, battleState->State4EventCount, dispatchArg2, dispatchArg3, entryOverflow);
        battleState->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        result.carriedValue = dispatchArg3;
    } else if (call_comm_checkCrossNetBattleReady_801E754_sub_8009DC8() == 0) {
        battleState->StatePhaseAndInitFlag = STATE_PHASE_AFTER_CROSS_NET_WAIT;
    }

    return result;
}

/* battle_stateDispatchKind0ThenWaitCrossNet_8009DC8: r5 = battle state, r2 r3 forwarded to the dispatch call. */
Next battle_stateDispatchKind0ThenWaitCrossNet_8009DC8(void) {
    u32 saved5 = R5, saved6 = R6, saved7 = R7;
    SubPhaseStepResult result = battle_sub_phase_step_sub_8009DC8(G(BattleState, R5), R2, R3, R4, OVERFLOW_FLAG());
    R3 = result.effect.effect_arg3;
    R4 = result.carriedValue;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_countdown10ThenSetIndex0C_8009DEC ── */
enum {
    TIMER_ARMED = 4, /* SubPhaseInitFlag value once the timer is running */
    WAIT_FRAMES_sub_8009DEC = 10,
    NEXT_STATE_INDEX_sub_8009DEC = 0xC
};

/* Battle sub-phase: wait for a short countdown, then switch to the next battle state. */
EventWaitResult battle_wait_then_advance(BattleState *battle_state) {
    EventWaitResult result = {0};

    if (battle_state->SubPhaseInitFlag == 0) {
        /* first frame: arm the timer */
        battle_state->CountdownTimer = WAIT_FRAMES_sub_8009DEC;
        result.value = TIMER_ARMED;
        battle_state->SubPhaseInitFlag = result.value;
        return result;
    }

    result.ticked = true;
    result.timer = battle_state->CountdownTimer;
    result.value = result.timer - 1;
    battle_state->CountdownTimer = result.value;
    if (result.timer == 0) {
        /* timer ran out: move on and restart the phase bookkeeping */
        battle_state->PhaseIndex = NEXT_STATE_INDEX_sub_8009DEC;
        result.value = 0;
        battle_state->StatePhaseAndInitFlag = result.value;
    }
    return result;
}

/* battle_countdown10ThenSetIndex0C_8009DEC(r5 = battle state) -> r0, flags: C and V only change when the timer ticks */
Next battle_countdown10ThenSetIndex0C_8009DEC(void) {
    EventWaitResult wait = battle_wait_then_advance(G(BattleState, R5));
    R0 = wait.value;
    SET_FLAGS_CMP_IF(wait.ticked, wait.timer, 1);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchPhaseHandler ── */
/* the handlers of off_8009E24 (typed functions, called directly) */
CopyByEightWordsResult run_dust_man_undernet_tutorial_text(
    Rec_run_dust_man_undernet_tutorial_text_battle_state *battle_state);
void force_state_c_if_flag80_clear(BattleState *battle_state);
/* Selectors of off_8009E24 (a byte offset; the ROM words, in order: 0x08009e2d, 0x08009e41). */
enum {
    RUN_RUN_TEXT_SCRIPT_DUST_MAN_UNDERNET_TUT_8009E2C = 0,
    RUN_BATTLE_FORCE_STATE_CIF_FLAG80_CLEAR = 4,
};

/* Run the handler for the battle's current state phase.
 * The phase is a byte offset into the handler table (0 or 4).
 * copied_size and carried_word are set from the tutorial text's last palette copy; they stay as they are without it. */
void dispatch_battle_phase_battle_dispatchPhaseHandler(
    BattleState *battle_state, Rec_run_dust_man_undernet_tutorial_text_battle_state *battle_state_2, u32 *copied_size,
    u32 *carried_word) {
    u32 phase = battle_state->StatePhase;

    switch (phase) {
    case RUN_RUN_TEXT_SCRIPT_DUST_MAN_UNDERNET_TUT_8009E2C: {
        CopyByEightWordsResult last_copy = run_dust_man_undernet_tutorial_text(battle_state_2);
        *copied_size = last_copy.size;
        *carried_word = last_copy.carried_word;
        break;
    }
    case RUN_BATTLE_FORCE_STATE_CIF_FLAG80_CLEAR:
        force_state_c_if_flag80_clear(battle_state);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2090b500) */
        break;
    }
}

/* battle_dispatchPhaseHandler(r5 = battle state) */
Next battle_dispatchPhaseHandler(void) {
    dispatch_battle_phase_battle_dispatchPhaseHandler(
        G(BattleState, R5), G(Rec_run_dust_man_undernet_tutorial_text_battle_state, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── RunTextScriptDustManUndernetTut_8009E2C ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);

enum {
    TUTORIAL_NEXT_PHASE = 4 /* battle state phase that follows the dialogue start */
};

/* Start Dust Man's Undernet tutorial dialogue and advance the battle state.
 * Returns the result of reset_and_run_chatbox_script(). */
CopyByEightWordsResult run_dust_man_undernet_tutorial_text(
    Rec_run_dust_man_undernet_tutorial_text_battle_state *battle_state) {
    Rec_run_dust_man_undernet_tutorial_text_owner *owner = battle_state->unk_90;
    u32 script_idx = owner->unk_04; /* entry of the tutorial text archive */

    /* the text archive is ROM data that the headers give only as an address */
    CopyByEightWordsResult words_result = reset_and_run_chatbox_script(TextScriptDustManUndernetTut, script_idx);

    ((BattleState *)battle_state)->StatePhaseAndInitFlag = TUTORIAL_NEXT_PHASE;
    return words_result;
}

/* RunTextScriptDustManUndernetTut_8009E2C(r5 = battle state) */
Next RunTextScriptDustManUndernetTut_8009E2C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    CopyByEightWordsResult words_result =
        run_dust_man_undernet_tutorial_text(G(Rec_run_dust_man_undernet_tutorial_text_battle_state, R5));
    R2 = words_result.size, R3 = words_result.carried_word;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_forceStateCIfFlag80Clear ── */
u32 chatbox_mask_eFlags(u32 flag_mask);

enum { CHATBOX_FLAG_BLOCK_BATTLE_TRANSITION = 0x80, BATTLE_STATE_AFTER_CHATBOX = 0xC };

/* Restart the target battle state once the chatbox permits the transition. */
void force_state_c_if_flag80_clear(BattleState *battle_state) {
    if (chatbox_mask_eFlags(CHATBOX_FLAG_BLOCK_BATTLE_TRANSITION) != 0) {
        return;
    }

    battle_state->PhaseIndex = BATTLE_STATE_AFTER_CHATBOX;
    battle_state->StatePhaseAndInitFlag = 0;
}

/* battle_forceStateCIfFlag80Clear(r5 = battle state) */
Next battle_forceStateCIfFlag80Clear(void) {
    force_state_c_if_flag80_clear(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_resolveBattleOutcome ── */
void clear_block_203CA70_sub_8009140(void);
u32 step_battle_main_state(u32 introWork2, u32 effect_param, u32 wait_arg4, u32 wait_arg6, u32 wait_arg7);
CallerRegs_someChipHandValidationHappensHere_800B090 validate_hand_chip(u32 r0In, u32 r1In, u32 r2In);
u32 set_player_object_end_byte(u8 value);
void store_battle_result(u32 battle_result);
BattleScoreResult battle_bustingLevelCategoryForEffect(void);
void set_ow_player_object_end(u8 value);
u32 scan_battle_event_table(void);
u32 get_battle_effects_GetBattleEffects(void);
CustChargeCompare compare_phase_to_cust_charge(void);

enum {
    OUTCOME_UNDECIDED = 0,
    OUTCOME_SCORED_WITH_EVENTS_battle_resolveBattleOutcome = 1,
    OUTCOME_SCORED_WITH_EFFECT_CHECK = 2,
    OUTCOME_RECORD_ONLY = 7,

    EFFECT_ENABLE_ALTERNATE_PHASE = 0x008,
    EFFECT_ALLOW_ALTERNATE_PHASE = 0x002,
    EFFECT_REQUIRE_CHARGE_COMPARISON = 0x400,

    NEXT_STATE_AFTER_OUTCOME = 0x14,
    KEEP_MAIN_STEP_RESULT = -1
};

/* Run one battle frame and advance the phase once an outcome is known. */
BattleOutcomeResult resolve_battle_outcome(BattleState *battleState, u32 stepArg, u32 scoreContext, u32 keptValue,
                                           u32 stepContext, BattleScoreResult *busting, const u32 *alternatePhase) {
    /* Clear the work block on the first frame of this sub-phase. */
    if (battleState->SubPhaseInitFlag == 0) {
        clear_block_203CA70_sub_8009140();
        battleState->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
    }

    u32 outcome = step_battle_main_state(0, stepArg, 0, keptValue, stepContext);

    /* Hand validation preserves the outcome reported by the main battle step. */
    validate_hand_chip(outcome, 0, 0);
    if (outcome == OUTCOME_UNDECIDED) {
        return (BattleOutcomeResult){KEEP_MAIN_STEP_RESULT, 0};
    }

    set_player_object_end_byte(battleState->BattlePhase);

    u32 nextState = NEXT_STATE_AFTER_OUTCOME;

    if (outcome == OUTCOME_SCORED_WITH_EVENTS_battle_resolveBattleOutcome) {
        store_battle_result(OUTCOME_SCORED_WITH_EVENTS_battle_resolveBattleOutcome);
        *busting = battle_bustingLevelCategoryForEffect();
        battleState->BustingLevelCategory = busting->score;
        set_ow_player_object_end(busting->score);
        scan_battle_event_table();
    } else if (outcome == OUTCOME_SCORED_WITH_EFFECT_CHECK) {
        store_battle_result(OUTCOME_SCORED_WITH_EFFECT_CHECK);
        *busting = battle_bustingLevelCategoryForEffect();
        battleState->BustingLevelCategory = busting->score;
        set_ow_player_object_end(busting->score);

        u32 effects = get_battle_effects_GetBattleEffects();
        if ((effects & EFFECT_ENABLE_ALTERNATE_PHASE) && (effects & EFFECT_ALLOW_ALTERNATE_PHASE)) {
            /* Scoring supplies the alternate phase when these effects apply. */
            if (!(effects & EFFECT_REQUIRE_CHARGE_COMPARISON) || compare_phase_to_cust_charge().result != 0) {
                nextState = *alternatePhase;
            }
        }
    } else if (outcome == OUTCOME_RECORD_ONLY) {
        store_battle_result(OUTCOME_RECORD_ONLY);
    }

    battleState->PhaseIndex = nextState;
    battleState->StatePhaseAndInitFlag = 0;
    return (BattleOutcomeResult){0, nextState};
}

Next battle_resolveBattleOutcome(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_lr = LR;
    BattleScoreResult busting;
    BattleOutcomeResult result =
        resolve_battle_outcome(G(BattleState, R5), R3, R4, R6, R7, &busting, &busting.last_score_factor_value);
    R2 = (R2 & result.leftoverMask) | result.phaseIndex;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStatePhase ── */
void chip_select_open_step(BattleState *battle);

/* the handlers of off_8009EF4 (typed functions, called directly) */
void battle_waitLinkResultsSyncPhaseStep(Rec_battle_waitLinkResultsSyncPhaseStep_state *state, u32 *last_count_or_id,
                                         u32 *last_address_or_id);
/* Selectors of off_8009EF4 (a byte offset; the ROM words, in order: 0x08009efd, 0x08009f3b). */
enum {
    RUN_BATTLE_WAIT_LINK_RESULTS_SYNC_PHASE = 0,
    RUN_BATTLE_STATE_CHIP_SELECT_OPEN = 4,
};

/* battle_dispatchStatePhase: run the handler for the current battle state phase.
 * The jump table at A_off_8009EF4 is indexed by the raw phase byte, with no
 * scaling, exactly as the original's `ldr r1, [r1, r0]` does. The two words receive what the sync wait last read. */
void dispatch_state_phase_battle_dispatchStatePhase(BattleState *battle_state,
                                                    Rec_battle_waitLinkResultsSyncPhaseStep_state *state,
                                                    u32 *last_count_or_id, u32 *last_address_or_id) {
    u8 phase = battle_state->StatePhase;
    switch (phase) {
    case RUN_BATTLE_WAIT_LINK_RESULTS_SYNC_PHASE:
        battle_waitLinkResultsSyncPhaseStep(state, last_count_or_id, last_address_or_id);
        break;
    case RUN_BATTLE_STATE_CHIP_SELECT_OPEN:
        chip_select_open_step(battle_state);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x78e8b500) */
        break;
    }
}

/* battle_dispatchStatePhase(r5 = battle state) -> no results of its own */
Next battle_dispatchStatePhase(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_state_phase_battle_dispatchStatePhase(G(BattleState, R5),
                                                   G(Rec_battle_waitLinkResultsSyncPhaseStep_state, R5), &R2, &R3);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitLinkResultsSyncPhase ── */
void battle_resetLinkSyncFlags(void);

u32 prepare_and_request_battle_mode(Rec_busting_update_base *result_record);
TrackedIdMatch match_tracked_ids(u32 id);
void copy_link_packets_and_sync_effects(void);

enum {
    RESULTS_SYNC_ID = 0x1F2F3F4F,                                /* tracked id both link sides must echo */
    LINK_RECORD_COPY_BYTES = 0xC,                                /* size of one copied link record */
    RESULTS_SYNC_TIMEOUT_FRAMES = 180,                           /* frames to wait before resuming the battle frame */
    STATE_PHASE_RESULTS_SYNCED = 4,                              /* phase entered once both sides agree */
    BATTLE_STATE_RUN_FRAME_battle_waitLinkResultsSyncPhase = 0xC /* battle state index that runs battle_runFrame */
};

/* One frame of the link results sync phase. last_count_or_id and
 * last_address_or_id receive what the last check read: the filled result's count and the link block's
 * address, later the partner's id and the id it is compared with. After a match the first word is the size of the
 * copied link record. */
void battle_waitLinkResultsSyncPhaseStep(Rec_battle_waitLinkResultsSyncPhaseStep_state *state, u32 *last_count_or_id,
                                         u32 *last_address_or_id) {
    if (state->SubPhaseInitFlag == 0) {
        /* First frame: refill the result record, request the link mode and arm the wait. */
        u32 filled = prepare_and_request_battle_mode(dword_203CBE4);

        *last_count_or_id = filled;
        *last_address_or_id = A_eStruct203F7D8;

        state->CountdownTimer = 0;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return;
    }

    TrackedIdMatch match = match_tracked_ids(RESULTS_SYNC_ID);
    *last_address_or_id = RESULTS_SYNC_ID;

    if (match.matched != 0) {
        /* Both sides agree: reset the sync flags, restore the results, and finish. */
        battle_resetLinkSyncFlags();
        copy_link_packets_and_sync_effects();
        *last_count_or_id = LINK_RECORD_COPY_BYTES;
        state->StatePhaseAndInitFlag = STATE_PHASE_RESULTS_SYNCED;
        return;
    }

    *last_count_or_id = match.tracked_id;

    /* Still waiting: count this frame. Past the timeout, hand over to battle_runFrame. */
    s32 frames_waited = state->CountdownTimer + 1;
    state->CountdownTimer = frames_waited;

    if (frames_waited > RESULTS_SYNC_TIMEOUT_FRAMES) {
        state->Index_00 = BATTLE_STATE_RUN_FRAME_battle_waitLinkResultsSyncPhase;
    }
}

Next battle_waitLinkResultsSyncPhase(void) {
    u32 state = R5, saved_r6 = R6, saved_r7 = R7;
    battle_waitLinkResultsSyncPhaseStep(G(Rec_battle_waitLinkResultsSyncPhaseStep_state, R5), &R2, &R3);
    R5 = state, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stateChipSelectOpen ── */
u32 run_chip_select_battle_phase(BattleState *battle);

/* The chip select after the link results are in step. */
void chip_select_open_step(BattleState *battle) {
    run_chip_select_battle_phase(battle);
}

Next battle_stateChipSelectOpen(void) {
    chip_select_open_step(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_fadeOutPhase ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 screen_fade_active_flag(void);
u32 music_game_state_tick(u32 r0_in, u32 r2_in);
u32 free_object_types(u32 type_mask);

enum {
    FADE_OUT_TYPE = 0xC, /* screen fade type used to leave the battle */
    FADE_OUT_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET = 0,
    BATTLE_OBJECT_TYPES_MASK = 0x1A, /* object types freed once the screen has faded */
    BATTLE_STATE_AFTER_FADE_OUT = 8  /* battle_dispatchStateHandler_8007B80, via battle_main_8007800 */
};

/* Battle fade-out phase: start the screen fade, wait for it to finish, then
 * free the battle objects and advance the battle state machine.
 * callerData is only forwarded to the fade and music calls.
 * The result has the shape of the fade call's result; callers can see only its
 * third value (a data address) and fourth value (a slot offset or address). */
ScreenFadeResult fade_out_phase(BattleState *state, u32 callerData) {
    if (state->SubPhaseInitFlag == 0) {
        /* first frame: start the fade */
        ScreenFadeResult fade = set_screen_fade(FADE_OUT_TYPE, FADE_OUT_STEP, FIRST_FADE_SLOT_OFFSET);
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
        return fade;
    }

    u32 fadeFlag = screen_fade_active_flag();
    if (fadeFlag == 1) {
        return (ScreenFadeResult){0, 0, callerData, 0, 0, 0, 0}; /* keep waiting */
    }

    music_game_state_tick(fadeFlag, callerData);
    u32 tableOffset = free_object_types(BATTLE_OBJECT_TYPES_MASK);

    /* the original stores a whole word over the state index and the bytes after it */
    *(u32 *)&state->StateIndex = BATTLE_STATE_AFTER_FADE_OUT;

    /* left behind by the object freeing: its object memory and active bitfield table entries */
    return (ScreenFadeResult){
        0, 0, A_ObjectMemoryPointers + tableOffset, A_ActiveObjectBitfieldPointers + tableOffset, 0, 0, 0, 0};
}

/* battle_fadeOutPhase(r5 = battle state, r2) -> r2, r3 */
Next battle_fadeOutPhase(void) {
    ScreenFadeResult left = fade_out_phase(G(BattleState, R5), R2);
    R2 = left.fade_params;
    R3 = left.slot_offset;
    RETURN_TO_CALLER();
}

/* ── battle_showNaviTextScriptThenAdvance_8009F8A ── */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);

u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_battle_showNaviTextScriptThenAdvance_8009F8A;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_battle_showNaviTextScriptThenAdvance_8009F8A
call_chatbox_mask_eFlags2009F38_battle_showNaviTextScriptThenAdvance_8009F8A(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_battle_showNaviTextScriptThenAdvance_8009F8A){result, result == 0,
                                                                                                 (s32)result < 0};
}

enum {
    COMM_ERROR_SCRIPT_FIRST_NAVI_battle_showNaviTextScriptThenAdvance_8009F8A =
        0x73, /* script index for navi 0; one script per navi follows */
    STEP_WAIT_FOR_MESSAGE = 4,
    MESSAGE_EVENT_FLAG = 0x80, /* chatbox event flag that is set while the message is up */
    NEXT_PHASE_STATE = 4,
};

/* First step: start the current navi's comm-error script and move to the wait step.
 * Wait step: once the message event flag is clear, set the next phase state and
 * clear the phase halfword.
 * size is set from the last chatbox_runScript_impl call; it stays as it is when there is none.
 * and_run_chatbox_script_value is set from the last reset_and_run_chatbox_script call; it stays as it is when there is none. */
void show_navi_text_script_then_advance(BattleState *state, u16 *comm_error_scripts, u32 *size,
                                        u32 *and_run_chatbox_script_value) {
    if (state->SubPhaseInitFlag == 0) {
        u32 navi_index = read_cur_pet_navi().navi;
        CopyByEightWordsResult words_result = reset_and_run_chatbox_script(
            comm_error_scripts, COMM_ERROR_SCRIPT_FIRST_NAVI_battle_showNaviTextScriptThenAdvance_8009F8A + navi_index);
        *and_run_chatbox_script_value = words_result.carried_word;
        *size = words_result.size;
        state->SubPhaseInitFlag = STEP_WAIT_FOR_MESSAGE;
        return;
    }

    call_chatbox_mask_eFlags2009F38_result_battle_showNaviTextScriptThenAdvance_8009F8A mask =
        call_chatbox_mask_eFlags2009F38_battle_showNaviTextScriptThenAdvance_8009F8A(MESSAGE_EVENT_FLAG);

    if (!mask.z) {
        /* the message is still up */
        return;
    }

    state->PhaseIndex = NEXT_PHASE_STATE;
    state->StatePhaseAndInitFlag = 0;
}

/* battle_showNaviTextScriptThenAdvance_8009F8A: 08009F8A-08009FCC THUMB inputs: r5 r10 lr */
Next battle_showNaviTextScriptThenAdvance_8009F8A(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    show_navi_text_script_then_advance(G(BattleState, R5), G(u16, A_TextScriptCommError87370C0), &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_queueAllOamEntries_8009FCC ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* One requested sprite of the table at dword_3002180. */
typedef struct {
    u32 attr01;
    u32 attr2;
    u32 layer;
    u32 order;
} OamRequest;

/* Queue every OAM request in the table at dword_3002180 (count in byte_3000EA8).
 * Returns the address of the last record processed, or the table start if none. */
u32 queue_all_oam_records(void) {
    const OamRequest *first = (const OamRequest *)dword_3002180;
    const OamRequest *last = first;
    u32 count = byte_3000EA8;

    for (u32 i = 0; i < count; i++) {
        last = &first[i];
        queue_sprite_oam_entry(last->attr01, last->attr2, last->layer, last->order);
    }
    return (uintptr_t)last;
}

/* battle_queueAllOamEntries_8009FCC(): the step past the last record sets C and V. With an empty
 * table the original keeps the caller's, and here they come from the table start instead. */
Next battle_queueAllOamEntries_8009FCC(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 last_record = queue_all_oam_records();
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_ADD(last_record, sizeof(OamRequest));
    RETURN_TO_CALLER();
}

/* ── fifo_pushRecord16_8009FF8 ── */
/* Words in one FIFO record (16 bytes). */
#define FIFO_RECORD_WORDS 4
/* Only the low 28 bits of the stored word hold the record count. */
#define FIFO_COUNT_MASK 0x0FFFFFFF

/* Word offsets within one record, in the order they are stored. */
enum { FIFO_RECORD_WORD0 = 0, FIFO_RECORD_WORD1 = 1, FIFO_RECORD_WORD2 = 2, FIFO_RECORD_WORD3 = 3 };

/* Append one 16-byte record (four words) to the FIFO at dword_3002180.
 * The record count lives in the word at byte_3000EA8 and is stored in
 * units of 16 bytes, so only the low 28 bits hold the count.
 * Returns the old count with its top 4 bits cleared, so the caller can
 * set flags from count + 1. */
u32 fifo_push_record16(u32 word0, u32 word1, u32 word2, u32 word3) {
    u32 *count_addr = &byte_3000EA8;
    u32 count = *count_addr & FIFO_COUNT_MASK;
    /* Index of the record's first word: one record is FIFO_RECORD_WORDS words. */
    u32 first = count * FIFO_RECORD_WORDS;

    dword_3002180[first + FIFO_RECORD_WORD0] = word0;
    dword_3002180[first + FIFO_RECORD_WORD1] = word1;
    dword_3002180[first + FIFO_RECORD_WORD2] = word2;
    dword_3002180[first + FIFO_RECORD_WORD3] = word3;

    *count_addr = count + 1;
    return count;
}

/* fifo_pushRecord16_8009FF8(record words in r0..r3).
 * The other registers are unchanged. */
Next fifo_pushRecord16_8009FF8(void) {
    u32 count = fifo_push_record16(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}
