/*
 * overworld/map_events.c
 * Checks each frame if the player may move, jack in or start a cutscene, and spawns the objects of a map.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── cutscene_8034BB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull_cutscene_8034BB8(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

typedef struct {
    u32 r2, r8, r9, r10, r11;
} call_RunContinuousMapScript_result;
void run_continuous_script_loop(void);
/* register form: generated wrapper: RunContinuousMapScript runs its typed function run_continuous_script_loop directly (the adapter's statements, no GUEST_CALL) */
static inline call_RunContinuousMapScript_result call_RunContinuousMapScript(u32 r2, u32 r8, u32 r9, u32 r11) {
    R2 = r2;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    run_continuous_script_loop();
    return (call_RunContinuousMapScript_result){R2, R8, R9, R10, R11};
}

typedef struct {
    u32 r2, r10;
} call_overworldCoordInteractionUpdate_809C968_result;
u32 overworld_coord_interaction_update(u32 r2);
/* register form: generated wrapper: overworldCoordInteractionUpdate_809C968 runs its typed function overworld_coord_interaction_update directly (the adapter's statements, no GUEST_CALL) */
static inline call_overworldCoordInteractionUpdate_809C968_result call_overworldCoordInteractionUpdate_809C968(void) {
    R2 = overworld_coord_interaction_update(R2);
    return (call_overworldCoordInteractionUpdate_809C968_result){R2, R10};
}

u32 can_player_advance_forward(void);
/* generated wrapper: playerAdvanceForwardCheck_8034C6E calls its typed function can_player_advance_forward directly (C values, no guest registers) */
static inline bool call_playerAdvanceForwardCheck_8034C6E(void) {
    u32 result = can_player_advance_forward();
    return result == 0;
}

typedef struct {
    u32 r2;
} call_HandleCoordinateInteractionCutscene_result;
void handle_coordinate_interaction_cutscene(void);
/* register form: generated wrapper: HandleCoordinateInteractionCutscene runs its typed function handle_coordinate_interaction_cutscene directly (the adapter's statements, no GUEST_CALL) */
static inline call_HandleCoordinateInteractionCutscene_result call_HandleCoordinateInteractionCutscene(void) {
    handle_coordinate_interaction_cutscene();
    return (call_HandleCoordinateInteractionCutscene_result){R2};
}

typedef struct {
    u32 r2, r8, r9, r10, r11;
} call_maybeStartEntranceCutscene_8034F68_result;
/* register form: generated wrapper: maybeStartEntranceCutscene_8034F68 has no typed C interface yet */
static inline call_maybeStartEntranceCutscene_8034F68_result call_maybeStartEntranceCutscene_8034F68(void) {
    GUEST_CALL(maybeStartEntranceCutscene_8034F68);
    return (call_maybeStartEntranceCutscene_8034F68_result){R2, R8, R9, R10, R11};
}

typedef struct {
    u32 r2;
} call_npc_80350BC_result;
void npc_trigger_cutscenes(void);
/* register form: generated wrapper: npc_80350BC runs its typed function npc_trigger_cutscenes directly (the adapter's statements, no GUEST_CALL) */
static inline call_npc_80350BC_result call_npc_80350BC(void) {
    npc_trigger_cutscenes();
    return (call_npc_80350BC_result){R2};
}

typedef struct {
    u32 r2;
} call_cutscene_runTriggeredOverworldCutscene_8034DB0_result;
/* register form: generated wrapper: cutscene_runTriggeredOverworldCutscene_8034DB0 has no typed C interface yet */
static inline call_cutscene_runTriggeredOverworldCutscene_8034DB0_result
call_cutscene_runTriggeredOverworldCutscene_8034DB0(void) {
    GUEST_CALL(cutscene_runTriggeredOverworldCutscene_8034DB0);
    return (call_cutscene_runTriggeredOverworldCutscene_8034DB0_result){R2};
}

typedef struct {
    u32 r2, r8, r9, r10, r11;
} call_cutscene_tryJackInOrJackOut_8034CB6_result;
/* register form: generated wrapper: cutscene_tryJackInOrJackOut_8034CB6 has no typed C interface yet */
static inline call_cutscene_tryJackInOrJackOut_8034CB6_result call_cutscene_tryJackInOrJackOut_8034CB6(void) {
    GUEST_CALL(cutscene_tryJackInOrJackOut_8034CB6);
    return (call_cutscene_tryJackInOrJackOut_8034CB6_result){R2, R8, R9, R10, R11};
}

u32 try_start_l_message_cutscene(void);
/* generated wrapper: cutscene_tryStartLMessageCutscene_8034D7C calls its typed function try_start_l_message_cutscene directly (C values, no guest registers) */
static inline u32 call_cutscene_tryStartLMessageCutscene_8034D7C(void) {
    return try_start_l_message_cutscene();
}

typedef struct {
    u32 r2, r8, r9, r10, r11;
} call_ghostNaviCheck_8035274_result;
void ghost_navi_check(void);
/* register form: generated wrapper: ghostNaviCheck_8035274 runs its typed function ghost_navi_check directly (the adapter's statements, no GUEST_CALL) */
static inline call_ghostNaviCheck_8035274_result call_ghostNaviCheck_8035274(void) {
    ghost_navi_check();
    return (call_ghostNaviCheck_8035274_result){R2, R8, R9, R10, R11};
}

typedef struct {
    u32 r2;
} call_tryStartNotificationCutscene_8035054_result;
/* register form: generated wrapper: tryStartNotificationCutscene_8035054 has no typed C interface yet */
static inline call_tryStartNotificationCutscene_8035054_result call_tryStartNotificationCutscene_8035054(void) {
    GUEST_CALL(tryStartNotificationCutscene_8035054);
    return (call_tryStartNotificationCutscene_8035054_result){R2};
}

typedef struct {
    u32 r2;
} call_cutscene_TryStartNotification_8035084_result;
/* register form: generated wrapper: cutscene_TryStartNotification_8035084 has no typed C interface yet */
static inline call_cutscene_TryStartNotification_8035084_result call_cutscene_TryStartNotification_8035084(void) {
    GUEST_CALL(cutscene_TryStartNotification_8035084);
    return (call_cutscene_TryStartNotification_8035084_result){R2};
}

typedef struct {
    u32 r1, r2, r3;
} call_tryStartBbsGuiCutscene_809CF2C_result;
/* register form: generated wrapper: tryStartBbsGuiCutscene_809CF2C has no typed C interface yet */
static inline call_tryStartBbsGuiCutscene_809CF2C_result call_tryStartBbsGuiCutscene_809CF2C(void) {
    GUEST_CALL(tryStartBbsGuiCutscene_809CF2C);
    return (call_tryStartBbsGuiCutscene_809CF2C_result){R1, R2, R3};
}

typedef struct {
    u32 r1, r2, r3, r9, r10, r11;
} call_RunSecondaryContinuousMapScript_result;
void run_secondary_continuous_map_script_body(void);
/* register form: generated wrapper: RunSecondaryContinuousMapScript runs its typed function run_secondary_continuous_map_script_body directly (the adapter's statements, no GUEST_CALL) */
static inline call_RunSecondaryContinuousMapScript_result call_RunSecondaryContinuousMapScript(u32 r2, u32 r8, u32 r9,
                                                                                               u32 r11) {
    R2 = r2;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    run_secondary_continuous_map_script_body();
    return (call_RunSecondaryContinuousMapScript_result){R1, R2, R3, R9, R10, R11};
}

/* register form: generated wrapper: RunCutscene has no typed C interface yet */
static inline void call_RunCutscene(u32 r1, u32 r2, u32 r3, u32 r9, u32 r11) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R9 = r9;
    R11 = r11;
    GUEST_CALL(RunCutscene);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_cutscene_8034BB8(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* Cutscene step, run once per frame by the overworld loop.
 * While no script is active, map triggers are checked first. A running
 * secondary map script and an active cutscene are always advanced.
 * ctx8, ctx9 and ctx11 hold the map-script context values; last_r2 holds
 * the most recent r2 result. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void cutscene_frame(u32 ctx8, u32 ctx9, u32 ctx11, u32 entry_r1, u32 entry_r8, u32 entry_r9) {
    u32 kept_r8 = R8, kept_r9 = R9;
    /* the guest calls below take these registers from here */
    R1 = entry_r1;
    R8 = entry_r8;
    R9 = entry_r9;
    R11 = ctx11;
    u32 last_r2 = ctx8;

    /* No script active: check for triggers. */
    if (call_IsCutsceneScriptNonNull_cutscene_8034BB8()) {
        call_RunContinuousMapScript_result map = call_RunContinuousMapScript(last_r2, ctx8, ctx9, ctx11);
        last_r2 = map.r2;
        ctx8 = map.r8;
        ctx9 = map.r9;
        ctx11 = map.r11;

        last_r2 = call_overworldCoordInteractionUpdate_809C968().r2;

        /* Skip the trigger chain while the player is advancing forward. */
        if (!call_playerAdvanceForwardCheck_8034C6E()) {
            last_r2 = call_HandleCoordinateInteractionCutscene().r2;

            call_maybeStartEntranceCutscene_8034F68_result entrance = call_maybeStartEntranceCutscene_8034F68();
            last_r2 = entrance.r2;
            ctx8 = entrance.r8;
            ctx9 = entrance.r9;
            ctx11 = entrance.r11;

            last_r2 = call_npc_80350BC().r2;
            last_r2 = call_cutscene_runTriggeredOverworldCutscene_8034DB0().r2;

            call_cutscene_tryJackInOrJackOut_8034CB6_result jack_in_out = call_cutscene_tryJackInOrJackOut_8034CB6();
            last_r2 = jack_in_out.r2;
            ctx8 = jack_in_out.r8;
            ctx9 = jack_in_out.r9;
            ctx11 = jack_in_out.r11;

            last_r2 = call_cutscene_tryStartLMessageCutscene_8034D7C();

            call_ghostNaviCheck_8035274_result ghost = call_ghostNaviCheck_8035274();
            last_r2 = ghost.r2;
            ctx8 = ghost.r8;
            ctx9 = ghost.r9;
            ctx11 = ghost.r11;

            last_r2 = call_tryStartNotificationCutscene_8035054().r2;
            last_r2 = call_cutscene_TryStartNotification_8035084().r2;
            last_r2 = call_tryStartBbsGuiCutscene_809CF2C().r2;
        }
    }

    /* The secondary map script always runs. */
    call_RunSecondaryContinuousMapScript_result secondary =
        call_RunSecondaryContinuousMapScript(last_r2, ctx8, ctx9, ctx11);

    /* If a cutscene is now active, run it and clear its one-shot flags. */
    if (!call_IsCutsceneScriptNonNull_cutscene_8034BB8()) {
        call_RunCutscene(secondary.r1, secondary.r2, secondary.r3, secondary.r9, secondary.r11);
        call_ClearEventFlagFromImmediate_cutscene_8034BB8(0x07, 0x42); /* EVENT_742 */
        call_ClearEventFlagFromImmediate_cutscene_8034BB8(0x07, 0x43); /* EVENT_743 */
        call_ClearEventFlagFromImmediate_cutscene_8034BB8(0x09, 0x62); /* EVENT_962 */
        call_ClearEventFlagFromImmediate_cutscene_8034BB8(0x09, 0x63); /* EVENT_963 */
    }
    R8 = kept_r8;
    R9 = kept_r9;
}

/* Thin entry point. The original pops its saved r8, r9 and r12 copies back
 * on return, so r2, r8 and r9 are restored to their entry values here. */
Next cutscene_8034BB8(void) {
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;
    cutscene_frame(saved_r8, saved_r9, R11, R1, R8, R9);
    R2 = saved_r8;
    R8 = saved_r8;
    R9 = saved_r9;
    RETURN_TO_CALLER();
}

/* ── check_playerCanAdvanceForward_8034C36 ── */
u32 screen_fade_active_flag(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
OwBusyQuery owPlayer_queryBusy(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 cutscene_script_position(void);

/* Event flags tested by the gate (group and flag number) and the chatbox mask bit. */
enum {
    SCREEN_FADE_RUNNING = 1,
    EVENT_GROUP_PLAYER_MOVEMENT = 0x17,
    EVENT_FLAG_PLAYER_ADVANCE_FORWARD = 0x17,
    EVENT_FLAG_IN_SLIPRUN_STATE = 0x3D,
    CHATBOX_MASK_BLOCKS_ADVANCE = 0x80
};

s32 chatbox_mask_flag(s32 flag) {
    return chatbox_mask_eFlags(flag);
}

/* Gate check for player movement: passes only when the first screen fade slot is not
 * reporting 1, neither the advance-forward nor sliprun event flags are set, the overworld
 * player is not busy, the chatbox mask bit is clear, and no cutscene script is loaded. */
PlayerAdvanceCheck check_player_advance(void) {
    PlayerAdvanceCheck check = {false, SCREEN_FADE_RUNNING, 0};

    if (screen_fade_active_flag() == SCREEN_FADE_RUNNING) {
        return check;
    }

    EventFlagByte advance_flag =
        story_flag_test_from_immediate(EVENT_GROUP_PLAYER_MOVEMENT, EVENT_FLAG_PLAYER_ADVANCE_FORWARD);
    check.compared_with = advance_flag.mask;
    check.flag_address = advance_flag.address;
    if ((advance_flag.value & advance_flag.mask) != 0) {
        return check;
    }

    EventFlagByte sliprun_flag =
        story_flag_test_from_immediate(EVENT_GROUP_PLAYER_MOVEMENT, EVENT_FLAG_IN_SLIPRUN_STATE);
    check.compared_with = sliprun_flag.mask;
    check.flag_address = sliprun_flag.address;
    if ((sliprun_flag.value & sliprun_flag.mask) != 0) {
        return check;
    }

    OwBusyQuery query = owPlayer_queryBusy();
    check.compared_with = (uintptr_t)query.game_state;
    if (query.busy != 0) {
        return check;
    }
    if (chatbox_mask_flag(CHATBOX_MASK_BLOCKS_ADVANCE) != 0) {
        return check;
    }
    if (cutscene_script_position() != 0) {
        return check;
    }

    check.allowed = true;
    return check;
}

bool player_advance_allowed(void) {
    return check_player_advance().allowed;
}

/* check_playerCanAdvanceForward_8034C36() -> r0 (0 or 1), flags from final MOV */
Next check_playerCanAdvanceForward_8034C36(void) {
    PlayerAdvanceCheck check = check_player_advance();
    R0 = check.allowed;
    R1 = check.compared_with;
    R3 = check.flag_address;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── playerAdvanceForwardCheck_8034C6E ── */
u32 screen_fade_active_flag(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
OwBusyQuery owPlayer_queryBusy(void);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_active(u32 flag) {
    u32 result = chatbox_mask_eFlags(flag);
    return !(result == 0);
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_cutscene_script_present(void) {
    u32 result = cutscene_script_position();
    return !(result == 0);
}

/* Event flag (page, bit) that is set once the player has been allowed to advance forward. */
enum { EVENT_PLAYER_ADVANCE_FORWARD_PAGE = 0x17, EVENT_PLAYER_ADVANCE_FORWARD_BIT = 0x17 };

/* Chatbox/cutscene flag bit that blocks automatic forward advance. */
#define CHATBOX_ADVANCE_BLOCK_FLAG 0x80

/* The verdict, plus the leftover values of the last checks that the original hands back. */
typedef struct {
    u32 allowed;      /* 1 if the player may advance, else 0 */
    u32 last_detail;  /* fade compare value, event flag bit, or game state address */
    u32 flag_address; /* 0 from the fade check, or the address of the event flag's byte */
} AdvanceForwardCheck;

/* The player may advance if the first screen fade is not running, the advance event flag
 * is clear, and neither the player, the chatbox nor a cutscene script is blocking. */
static AdvanceForwardCheck check_player_advance_forward(void) {
    AdvanceForwardCheck check;
    check.allowed = 0;

    u32 fade_active = screen_fade_active_flag();
    check.last_detail = 1;
    check.flag_address = 0;
    if (fade_active == 1) {
        return check;
    }

    EventFlagByte advance_flag =
        story_flag_test_from_immediate(EVENT_PLAYER_ADVANCE_FORWARD_PAGE, EVENT_PLAYER_ADVANCE_FORWARD_BIT);
    check.last_detail = advance_flag.mask;
    check.flag_address = advance_flag.address;
    if ((advance_flag.value & advance_flag.mask) != 0) {
        return check;
    }

    OwBusyQuery query = owPlayer_queryBusy();
    check.last_detail = (uintptr_t)query.game_state;
    if (query.busy != 0) {
        return check;
    }

    if (call_chatbox_mask_active(CHATBOX_ADVANCE_BLOCK_FLAG)) {
        return check;
    }
    if (call_cutscene_script_present()) {
        return check;
    }

    check.allowed = 1;
    return check;
}

/* Return 1 if all conditions for player forward-advance are met, else 0. */
u32 can_player_advance_forward(void) {
    return check_player_advance_forward().allowed;
}

/* playerAdvanceForwardCheck_8034C6E() -> r0 (1 or 0), r1, r3, flags nz */
Next playerAdvanceForwardCheck_8034C6E(void) {
    AdvanceForwardCheck check = check_player_advance_forward();
    R0 = check.allowed;
    R1 = check.last_detail;
    R3 = check.flag_address;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── IsNotSlipRunningAndNotInCutscene ── */
enum {
    /* the slip-run state event flag, as the two bytes the flag test takes */
    EVENT_IN_SLIPRUN_STATE_HIGH = 0x17,
    EVENT_IN_SLIPRUN_STATE_LOW = 0x3D
};

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_cutscene_script_non_null(void) {
    u32 result = cutscene_script_position();
    return !(result == 0);
}

/* Allowed unless the slip-run state flag is active or a cutscene is running. */
SlipRunCutsceneCheck check_slip_run_and_cutscene(void) {
    EventFlagByte sliprun = story_flag_test_from_immediate(EVENT_IN_SLIPRUN_STATE_HIGH, EVENT_IN_SLIPRUN_STATE_LOW);
    SlipRunCutsceneCheck check = {false, sliprun.mask};

    if (sliprun.value & sliprun.mask) {
        return check;
    }
    if (call_cutscene_script_non_null()) {
        return check;
    }

    check.allowed = true;
    return check;
}

/* Returns true unless the slip-run state flag is active or a cutscene is running. */
bool is_not_slip_running_and_not_in_cutscene(void) {
    return check_slip_run_and_cutscene().allowed;
}

/* IsNotSlipRunningAndNotInCutscene() -> r0 (TRUE=1/FALSE=0), r1 (slip-run flag mask), nz */
Next IsNotSlipRunningAndNotInCutscene(void) {
    SlipRunCutsceneCheck check = check_slip_run_and_cutscene();
    R0 = check.allowed;
    R1 = check.sliprun_mask;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_tryJackInOrJackOut_8034CB6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SlipRunCutsceneCheck check_slip_run_and_cutscene(void);
/* generated wrapper: IsNotSlipRunningAndNotInCutscene calls its typed function check_slip_run_and_cutscene directly (C values, no guest registers) */
static inline bool call_IsNotSlipRunningAndNotInCutscene(void) {
    SlipRunCutsceneCheck result = check_slip_run_and_cutscene();
    return result.allowed == 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct {
    u32 mask;
    bool z;
} call_TestEventFlagFromImmediate_result_cutscene_tryJackInOrJackOut_8034CB6;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_cutscene_tryJackInOrJackOut_8034CB6
call_TestEventFlagFromImmediate_cutscene_tryJackInOrJackOut_8034CB6(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_cutscene_tryJackInOrJackOut_8034CB6){
        result.mask, (result.value & result.mask) == 0};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_checkCoordinateTrigger_8031a7a_result;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result call_checkCoordinateTrigger_8031a7a(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result){R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_cutscene_tryJackInOrJackOut_8034CB6(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_cutscene_tryJackInOrJackOut_8034CB6(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_cutscene_tryJackInOrJackOut_8034CB6(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

/* cutscene_tryJackInOrJackOut_8034CB6: 08034CB6-08034D7C THUMB, bn6f asm03_1_0.s:2198
 *
 * Tries to start a jack-in or jack-out cutscene. Returns 1 when nothing was
 * started (the original's r0 = 1 path) and 0 after a jack-in cutscene starts.
 * r2 is tracked explicitly: some exits leave the joypad halfword or the
 * 0x16D0 flag base in r2, and the rest take it from the last callee. */

/* Return value of the jack-in check, plus the value r2 holds on exit. */
typedef struct {
    u32 r0;
    u32 r2;
} jack_in_result;

/* Result of checkCoordinateTrigger: its r0 value and the r2 it leaves. */
typedef struct {
    u32 value;
    u32 r2;
} coord_trigger_result;

/* Table at dword_8034D6C: 8-byte entries { map key, offset }, ended by key 0xFF.
 * Returns the offset for map_key, or 0 when the map is not listed. */
static u32 find_jack_in_offset(u16 map_key) {
    const Rec_dword_8034D6C *entry = dword_8034D6C;
    while (entry->unk_00 != 0xFF) {
        if (entry->unk_00 == map_key) {
            return entry->unk_04;
        }
        entry += 1;
    }
    return 0;
}

/* Checks the player's position against the jack-in tiles.
 * register form: checkCoordinateTrigger takes the guest address of a 3-word
 * block, so the block is built in guest stack memory. The address must match
 * the original's (below its 0x14 bytes of saved registers), and r2 holds z
 * at the call. */
static coord_trigger_result check_player_coordinate(u32 x, u32 y, u32 z) {
    SP -= 0x14 + 0xC;
    ST32(SP, x);
    ST32(SP + 4, y);
    ST32(SP + 8, z);
    R2 = z;
    call_checkCoordinateTrigger_8031a7a_result check = call_checkCoordinateTrigger_8031a7a(SP);
    SP += 0x14 + 0xC;
    return (coord_trigger_result){check.r0, check.r2};
}

/* Starts a cutscene and returns the r2 it leaves.
 * register form: StartCutscene saves and restores r2, so r2 must hold the
 * original's value at the call, and that value is still there afterwards. */
static u32 start_cutscene_keeping_r2(u32 script, u32 param, u32 r2) {
    call_StartCutscene_cutscene_tryJackInOrJackOut_8034CB6(script, param);
    return r2;
}

/* Plays the "can't jack in" sound and refuses the request (r0 = 1). */
static jack_in_result refuse_jack_in(u32 r2) {
    u32 r2_after_sound = call_PlaySoundEffect_cutscene_tryJackInOrJackOut_8034CB6(SOUND_CANT_JACK_IN, r2);
    return (jack_in_result){1, r2_after_sound};
}

static jack_in_result try_jack_in_or_jack_out(u32 r2_entry) {
    /* Nothing happens while a slip is running or a cutscene is playing. */
    if (call_IsNotSlipRunningAndNotInCutscene()) {
        return (jack_in_result){1, r2_entry};
    }

    /* Bit 0x100 of the joypad halfword (offset 2) must be set. */
    u32 buttons = eToolkit.JoypadPtr->Pressed;
    if ((buttons & 0x100) == 0) {
        return (jack_in_result){1, buttons};
    }

    /* movflag EVENT_1727 is passed as r0 = 0x17, r1 = 0x27.
     * Z clear means the flag is set, and then we do nothing. */
    call_TestEventFlagFromImmediate_result_cutscene_tryJackInOrJackOut_8034CB6 immediate =
        call_TestEventFlagFromImmediate_cutscene_tryJackInOrJackOut_8034CB6(0x17, 0x27);
    if (!immediate.z) {
        return (jack_in_result){1, buttons};
    }

    GameState *game_state = eToolkit.GameStatePtr;
    u16 map_key = game_state->MapId;
    u8 map_group = game_state->MapGroup;

    /* High map groups (0x80 and up) offer a jack-out instead.
     * The original passes r1 from the flag check unchanged. */
    if (map_group >= MAP_GROUP_REAL_WORLD_START) {
        u32 r2_after_ask = start_cutscene_keeping_r2(A_CutsceneScriptAskJackOut_80988E4, immediate.mask, buttons);
        return (jack_in_result){1, r2_after_ask};
    }

    /* Find the map's offset, then check the player's Z position with it. */
    u32 map_offset = find_jack_in_offset(map_key);
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    coord_trigger_result trigger = check_player_coordinate(player->X, player->Y, player->Z + map_offset);

    /* The tile index is trigger.value - 0x40 and must be in 0..0x17. */
    if ((s32)trigger.value < 0x40 || (s32)trigger.value >= 0x58) {
        return refuse_jack_in(trigger.r2);
    }

    u32 index = trigger.value - 0x40;

    /* Flag 0x16D0 + index set means this tile is already used. */
    bool blocked = call_TestEventFlag_cutscene_tryJackInOrJackOut_8034CB6(0x16D0 + index);
    if (!blocked) {
        return refuse_jack_in(0x16D0);
    }

    /* The tile table entry must be valid (not 0xFF). */
    u8 *tile_table = G(u8, game_state->Unk_64);
    u8 tile_value = tile_table[index];
    if (tile_value == 0xFF) {
        return refuse_jack_in(0x16D0);
    }

    /* Start the jack-in cutscene with (index << 8) | tile_value. */
    u32 r2_after_jack_in = start_cutscene_keeping_r2(A_CutsceneScriptJackIn_8098824, tile_value | (index << 8), 0x16D0);
    return (jack_in_result){0, r2_after_jack_in};
}

/* Thin adapter: r10 is the toolkit pointer, r2 is passed in so it can be returned unchanged. */
Next cutscene_tryJackInOrJackOut_8034CB6(void) {
    jack_in_result result = try_jack_in_or_jack_out(R2);
    R0 = result.r0;
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── cutscene_tryStartLMessageCutscene_8034D7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SlipRunCutsceneCheck check_slip_run_and_cutscene(void);

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct {
    u32 mask;
    bool z;
} call_TestEventFlagFromImmediate_result_cutscene_tryStartLMessageCutscene_8034D7C;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_cutscene_tryStartLMessageCutscene_8034D7C
call_TestEventFlagFromImmediate_cutscene_tryStartLMessageCutscene_8034D7C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_cutscene_tryStartLMessageCutscene_8034D7C){
        result.mask, (result.value & result.mask) == 0};
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_cutscene_tryStartLMessageCutscene_8034D7C(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

enum {
    L_MESSAGE_BUTTON_MASK = 0x200,    /* L shoulder button in the joypad halfword */
    L_MESSAGE_EVENT_FLAG_HIGH = 0x17, /* EVENT_L_MESSAGE_ACTIVE, as the two bytes */
    L_MESSAGE_EVENT_FLAG_LOW = 0x28,  /* the flag test takes */
};

/* cutscene_tryStartLMessageCutscene_8034D7C (08034D7C-08034DB0 THUMB, bn6f asm03_1_0.s:2298)
 *
 * Starts the L-message cutscene when the player may start one: not slipping and not
 * already in a cutscene, L held on the joypad, and the L-message event flag clear.
 *
 * Returns the joypad halfword once it has been read; if slip-running or a cutscene
 * blocks the check before that, returns the value passed in unchanged. Whether the
 * cutscene started is not returned: no caller uses it.
 */
static u32 try_start_l_message_cutscene_keeping_held(u32 previous_held) {
    if (!check_slip_run_and_cutscene().allowed) {
        return previous_held;
    }

    /* Read the joypad's buttons halfword and check for L */
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 held = joypad->Pressed;
    if ((held & L_MESSAGE_BUTTON_MASK) == 0) {
        return held;
    }

    /* If the L-message flag is already set, do not start the cutscene. */
    call_TestEventFlagFromImmediate_result_cutscene_tryStartLMessageCutscene_8034D7C flag =
        call_TestEventFlagFromImmediate_cutscene_tryStartLMessageCutscene_8034D7C(L_MESSAGE_EVENT_FLAG_HIGH,
                                                                                  L_MESSAGE_EVENT_FLAG_LOW);
    if (!flag.z) {
        return held;
    }

    /* Start the L-message cutscene script; its param is the mask left by the flag test. */
    call_StartCutscene_cutscene_tryStartLMessageCutscene_8034D7C(A_CutsceneScriptLMessage_80991F4, flag.mask);
    return held;
}

/* Entry for direct C callers, which have no earlier joypad value to keep. */
u32 try_start_l_message_cutscene(void) {
    return try_start_l_message_cutscene_keeping_held(0);
}

/* 08034D7C: entry point. Inputs: r10 (toolkit), r2 (kept on the first early exit). Outputs: r2. */
Next cutscene_tryStartLMessageCutscene_8034D7C(void) {
    R2 = try_start_l_message_cutscene_keeping_held(R2);
    RETURN_TO_CALLER();
}

/* ── cutscene_runTriggeredOverworldCutscene_8034DB0 ── */
SlipRunCutsceneCheck check_slip_run_and_cutscene(void);
u32 start_cutscene_StartCutscene(u32 script, u32 param);
SearchResult find_list_entry(u32 table_index, GameState *state);
EntryCheckResult check_entry_selectable(u32 entry, u32 category, u32 alliance);

enum { TRIGGER_LIST_COUNT = 3 };

/* The cutscene that each trigger list starts. */
static const u32 sTriggerListScripts[TRIGGER_LIST_COUNT] = {
    A_byte_8099EA0,
    A_byte_809AA34,
    A_byte_809CAD8,
};

/* Start the cutscene that is due, if any: a pending one first, else the one whose trigger list names the map that the
 * player interacts in. Nothing starts during a slip run or another cutscene. */
static void start_due_overworld_cutscene(void) {
    SlipRunCutsceneCheck gate = check_slip_run_and_cutscene();
    if (!gate.allowed) {
        return;
    }
    if (eS200AC80.unk_04 != 0) {
        start_cutscene_StartCutscene(A_byte_809A8A8, gate.sliprun_mask);
        return;
    }
    GameState *gameState = eToolkit.GameStatePtr;
    u32 interaction = gameState->CoordInteractionValue;
    if (interaction == 0) {
        return;
    }
    for (u32 list = 0; list < TRIGGER_LIST_COUNT; list++) {
        SearchResult entry = find_list_entry(list, gameState);
        if (entry.hit_terminator != 0) {
            continue;
        }
        EntryCheckResult check = check_entry_selectable(entry.offset, list, interaction);
        if (check.result == check.compare_value) {
            start_cutscene_StartCutscene(sTriggerListScripts[list], check.result);
            return;
        }
    }
}

/* cutscene_runTriggeredOverworldCutscene_8034DB0(r10 = toolkit) */
Next cutscene_runTriggeredOverworldCutscene_8034DB0(void) {
    start_due_overworld_cutscene();
    RETURN_TO_CALLER();
}

/* ── cutscene_findTriggerListEntryOffset_8034E3C ── */
/* The trigger lists are u16 values ending with a terminator. */
enum {
    LIST_TERMINATOR = 0xFFFF, /* end marker of a list */
};

/* Scan the list selected by table_index for the current map id of the game state. */
SearchResult find_list_entry(u32 table_index, GameState *state) {

    const u16 *list = off_8034E64[table_index];
    u16 wanted = state->MapId;
    u32 index = 0;

    for (;;) {
        u16 entry = list[index];
        if (entry == wanted) {
            SearchResult found = {index * sizeof(u16), 0};
            return found;
        }
        index++;
        if (entry == LIST_TERMINATOR) {
            SearchResult end = {index * sizeof(u16), 1};
            return end;
        }
    }
}

/* cutscene_findTriggerListEntryOffset_8034E3C(r1 = table index, r7 = game state) -> r0 = r2 = offset.
 * r4 is not written: the original pushes and pops it, so it returns with its
 * entry value (the terminator flag only lives in a local there).
 * Flags: the original's tst r4, r4 sets Z when no terminator was hit. */
Next cutscene_findTriggerListEntryOffset_8034E3C(void) {
    SearchResult result = find_list_entry(R1, G(GameState, R7));
    R0 = result.offset;
    R2 = result.offset;
    SET_FLAGS_NZ(result.hit_terminator);
    RETURN_TO_CALLER();
}

/* ── story_checkEntryAlliance_8034E88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_8034E88(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Event flags the menu checks, as the (high, low) pair TestEventFlagFromImmediate takes. */
enum {
    FLAG_E00_HIGH = 0xE,
    FLAG_E00_LOW = 0,
    FLAG_0084_HIGH = 0,
    FLAG_0084_LOW = 0x84,
};

/* Menu entry numbers that have their own flag rules. */
enum {
    ENTRY_E00_GATED = 6,     /* category 0: selectable while flag E00 is clear */
    ENTRY_ALWAYS_OPEN = 0xA, /* category 0: selectable with no check */
    ENTRY_FLAG84_GATED = 8,  /* selectable while flag 0084 is clear, if the alliance matches */
};

EntryCheckResult check_entry_selectable(u32 entry, u32 category, u32 alliance) {
    u8 *byte_table = off_8034EDC[category];

    /* Category 0 has special shortcut checks before the byte-table lookup. */
    if (category == 0) {
        if (entry == ENTRY_E00_GATED) {
            /* Selectable while flag E00 is not set. */
            if (call_TestEventFlagFromImmediate_sub_8034E88(FLAG_E00_HIGH, FLAG_E00_LOW)) {
                return (EntryCheckResult){1, (uintptr_t)byte_table, 0};
            }
        }
        if (entry == ENTRY_ALWAYS_OPEN) {
            return (EntryCheckResult){1, (uintptr_t)byte_table, 0};
        }
    }

    /* General path: look up the required alliance byte for this entry. */
    u8 required_alliance = byte_table[(entry >> 1)];
    if (required_alliance != alliance) {
        return (EntryCheckResult){required_alliance, (uintptr_t)byte_table, alliance};
    }

    /* Alliance matches; entry 8 additionally requires flag 0084 to be clear. */
    if (entry == ENTRY_FLAG84_GATED) {
        if (!call_TestEventFlagFromImmediate_sub_8034E88(FLAG_0084_HIGH, FLAG_0084_LOW)) {
            return (EntryCheckResult){0, (uintptr_t)byte_table, 0};
        }
        return (EntryCheckResult){1, (uintptr_t)byte_table, 0};
    }

    return (EntryCheckResult){0, (uintptr_t)byte_table, 0};
}

/* story_checkEntryAlliance_8034E88(r0 = entry, r1 = category, r4 = alliance) -> r1 = result, r2 = table ptr */
Next story_checkEntryAlliance_8034E88(void) {
    EntryCheckResult res = check_entry_selectable(R0, R1, R4);
    R1 = res.result;
    R2 = res.table_ptr;
    SET_FLAGS_CMP(res.result, res.compare_value);
    RETURN_TO_CALLER();
}

/* ── HandleCoordinateInteractionCutscene ── */
bool is_not_slip_running_and_not_in_cutscene(void);
/* generated wrapper: IsNotSlipRunningAndNotInCutscene calls its typed function is_not_slip_running_and_not_in_cutscene directly (C values, no guest registers) */
static inline bool call_not_slipping_and_not_in_cutscene(void) {
    bool result = is_not_slip_running_and_not_in_cutscene();
    return !(result == 0);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set_HandleCoordinateInteractionCutscene(u16 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_start_cutscene_HandleCoordinateInteractionCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

enum {
    GRAVEYARD2_EXTRA_FIRST = 0x60,      /* first of Graveyard 2's extra interaction values */
    GRAVEYARD2_EXTRA_LAST = 0x6F,       /* last of Graveyard 2's extra interaction values */
    GRAVEYARD2_EXTRA_FIRST_SLOT = 0x10, /* table slot of the first extra interaction */
    ORDINARY_INTERACTION_FIRST = 0xF0,  /* interaction value of ordinary slot 0 */
    NO_INTERACTION_TEXT = 0xFF          /* table entry: nothing to show for this slot */
};

/* One map group's table: for each map, its list of text indices by interaction slot. */
typedef const u8 *const *MapGroupTextTables;

/* Start the object-interaction cutscene for the coordinate interaction the player is
 * standing on.  Interaction value 0 means "none"; 0xF0-0xFF are the sixteen ordinary
 * slots of the current map (each guarded by a one-shot event flag), and Graveyard 2
 * additionally has sixteen extra slots at 0x60-0x6F. */
void handle_coordinate_interaction_cutscene(void) {
    if (!call_not_slipping_and_not_in_cutscene()) {
        return;
    }

    GameState *gameState = eToolkit.GameStatePtr;
    u8 interaction = gameState->CoordInteractionValue;
    if (interaction == 0) {
        return;
    }

    u8 mapGroup = gameState->MapGroup;
    u8 mapNumber = gameState->MapNumber;

    const MapGroupTextTables *tableBase; /* one entry per map group */
    u32 groupIndex;                      /* index into tableBase */
    u32 slot;                            /* index into the selected map's text-index table */

    if (mapGroup == GROUP_GRAVEYARD_IMMORTAL_AREA && mapNumber == MAP_GRAVEYARD2 &&
        interaction >= GRAVEYARD2_EXTRA_FIRST && interaction <= GRAVEYARD2_EXTRA_LAST) {
        /* Graveyard 2's extra interactions are listed in the internet-area table,
         * in the slots right after the ordinary ones. */
        tableBase = (const MapGroupTextTables *)off_8034728;
        groupIndex = mapGroup - INTERNET_MAP_GROUP_START;
        slot = interaction - GRAVEYARD2_EXTRA_FIRST + GRAVEYARD2_EXTRA_FIRST_SLOT;
    } else {
        if (interaction < ORDINARY_INTERACTION_FIRST) {
            return; /* not an ordinary interaction slot */
        }
        slot = interaction - ORDINARY_INTERACTION_FIRST;
        if (call_event_flag_set_HandleCoordinateInteractionCutscene(EVENT_16C0 + slot)) {
            return; /* one-shot interaction, already triggered */
        }

        if (mapGroup >= INTERNET_MAP_GROUP_START) {
            tableBase = (const MapGroupTextTables *)off_8034728;
            groupIndex = mapGroup - INTERNET_MAP_GROUP_START;
        } else {
            tableBase = (const MapGroupTextTables *)off_803461C;
            groupIndex = mapGroup;
        }
    }

    MapGroupTextTables groupTables = tableBase[groupIndex];
    const u8 *mapTexts = groupTables[mapNumber];
    u8 textIndex = mapTexts[slot];
    if (textIndex == NO_INTERACTION_TEXT) {
        return;
    }

    call_start_cutscene_HandleCoordinateInteractionCutscene(A_CutsceneScriptObjectInteract_8098358, textIndex);
}

/* HandleCoordinateInteractionCutscene(r10 = toolkit) -> r2 unchanged */
Next HandleCoordinateInteractionCutscene(void) {
    handle_coordinate_interaction_cutscene();
    RETURN_TO_CALLER();
}

/* ── maybeStartEntranceCutscene_8034F68 ── */
u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_cutscene_script_non_null_sub_8034F68(void) {
    u32 result = cutscene_script_position();
    return !(result == 0);
}

CoordinateTrigger find_coordinate_trigger(Rec_check_player_interaction_coords *coords);

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_start_cutscene_sub_8034F68(u32 script_addr, u32 param) {
    start_cutscene_StartCutscene(script_addr, param);
}

enum { FIRST_DOOR_TRIGGER = 1, LAST_DOOR_TRIGGER = 15 };

/* Door-entrance cutscene trigger: when the player's overworld position sits on a door,
 * if the per-door event flag is set and the door's slot is enabled, start the entrance
 * cutscene script for that door.
 * Returns the shape type of the trigger lookup, or the value passed in if no lookup ran. */
static u32 maybe_start_entrance_cutscene(u32 trigger_type) {
    if (call_cutscene_script_non_null_sub_8034F68()) {
        return trigger_type;
    }

    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    CoordinateTrigger trigger = find_coordinate_trigger((Rec_check_player_interaction_coords *)&player->X);

    s32 door = trigger.result; /* the door triggers' test returns the door number (r1 in the original) */
    if (door < FIRST_DOOR_TRIGGER || door > LAST_DOOR_TRIGGER) {
        return trigger.type;
    }

    if (!call_event_flag_set(EVENT_16F0 + door)) {
        return trigger.type;
    }

    /* the low byte of the door's slot says whether it is enabled */
    if (*(u8 *)&unk_2011EA0[door] == 0) {
        return trigger.type;
    }

    call_start_cutscene_sub_8034F68(A_CutsceneScriptEntranceInteract_8098384, unk_2011EA0[door]);
    return trigger.type;
}

Next maybeStartEntranceCutscene_8034F68(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    R2 = maybe_start_entrance_cutscene(R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct {
    u32 mask;
    bool z;
} call_TestEventFlagFromImmediate_result_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8
call_TestEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8){
        result.mask, (result.value & result.mask) == 0};
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* Story flags are addressed as a high byte and a low byte. */
enum {
    MAP_ENTER_CUTSCENE_FLAG_HIGH = 0x17, /* EVENT_1703: blocks the start while set */
    MAP_ENTER_CUTSCENE_FLAG_LOW = 0x03,
    AFTER_JACK_IN_EXTRA_FLAG_HIGH = 0x17, /* EVENT_1724: cleared when nothing starts */
    AFTER_JACK_IN_EXTRA_FLAG_LOW = 0x24,
    ALT_SCRIPT_FLAG_HIGH = 0x01, /* EVENT_127: selects the alternate script */
    ALT_SCRIPT_FLAG_LOW = 0x27
};

/* True when the game state's current map or map group differs from the last one,
 * i.e. the player just arrived on a new map. */
static bool map_changed_since_last(GameState *game_state_addr) {
    GameState *game_state = game_state_addr;
    if (game_state->MapNumber != game_state->LastMapNumber) {
        return true;
    }
    return game_state->MapGroup != game_state->LastMapGroup;
}

/* Starts the on-map-enter cutscene after a jack-in, if conditions allow.
 * The trigger flags are cleared whether or not it starts. */
void try_start_cutscene_on_map_enter_after_jack_in(void) {
    GameState *game_state = eToolkit.GameStatePtr;

    /* Start only if the map changed, EVENT_1703 is clear and no cutscene is running. */
    bool may_start = map_changed_since_last(game_state) &&
                     call_TestEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(
                         MAP_ENTER_CUTSCENE_FLAG_HIGH, MAP_ENTER_CUTSCENE_FLAG_LOW)
                         .z &&
                     call_IsCutsceneScriptNonNull_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8();

    if (!may_start) {
        call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(MAP_ENTER_CUTSCENE_FLAG_HIGH,
                                                                                        MAP_ENTER_CUTSCENE_FLAG_LOW);
        call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(AFTER_JACK_IN_EXTRA_FLAG_HIGH,
                                                                                        AFTER_JACK_IN_EXTRA_FLAG_LOW);
        call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(ALT_SCRIPT_FLAG_HIGH,
                                                                                        ALT_SCRIPT_FLAG_LOW);
        return;
    }

    /* EVENT_127 selects the alternate script. The tested flag's bit mask is
     * passed on to StartCutscene as the script's parameter. */
    u32 script = A_CutsceneScriptOnMapEnterAfterJackIn_809895C;
    call_TestEventFlagFromImmediate_result_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 alt_flag =
        call_TestEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(ALT_SCRIPT_FLAG_HIGH,
                                                                                       ALT_SCRIPT_FLAG_LOW);
    if (!alt_flag.z) {
        script = A_cutsceneAfterJackInAltScript_80989C1;
    }

    call_StartCutscene(script, alt_flag.mask);
    call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(MAP_ENTER_CUTSCENE_FLAG_HIGH,
                                                                                    MAP_ENTER_CUTSCENE_FLAG_LOW);
    call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(ALT_SCRIPT_FLAG_HIGH,
                                                                                    ALT_SCRIPT_FLAG_LOW);
}

/* cutscene_TryStartOnMapEnterAfterJackIn_8034FB8: r10 = toolkit -> (no outputs) */
Next cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
    RETURN_TO_CALLER();
}

/* ── map_dispatchInternetGroupHook ── */
/* map_dispatchInternetGroupHook: 08035028-08035054 THUMB (bn6f asm03_1_0.s:2677).
 * Calls the per-group hook from the internet map group jump table, if the
 * current map group has one. r1 and r2 are the results; r4-r7 are preserved. */

/* Calls the hook with the registers the original sets up. Returns r1 and r2 as the
 * callee leaves them, and restores r4-r7 to their entry values as the original's
 * pop does. */
/* register form: the hook is a guest code address reached through a jump table,
 * and the original's push/pop restores r4-r7 after the call, so they are saved and
 * restored here. */
static struct internet_hook_regs call_internet_group_hook(u32 hook, u32 map_index, u32 map_number, u32 game_state,
                                                          u32 table_offset) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    struct internet_hook_regs out;

    R0 = map_index;
    R1 = map_number;
    R2 = 0xFF;
    R5 = game_state;
    R6 = hook;
    R7 = table_offset;
    GUEST_CALL_ADDR(hook);

    out.r1 = R1;
    out.r2 = R2;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return out;
}

/* Runs the hook of the current internet map group, passing it the two bytes of the
 * saved real-world map id. Without a hook, the results are the id's upper byte and
 * the byte mask used to split the id. */
struct internet_hook_regs dispatch_internet_group_hook(void) {
    enum { MAP_ID_BYTE_MASK = 0xFF };

    GameState *game_state = eToolkit.GameStatePtr;
    u32 saved_map_id = game_state->SavedRealWorldMapId;
    u32 map_number = saved_map_id >> 8;
    u32 map_index = saved_map_id & MAP_ID_BYTE_MASK;
    u32 map_group = game_state->MapGroup;
    struct internet_hook_regs no_hook = {map_number, MAP_ID_BYTE_MASK};
    u32 table_offset;
    u32 hook;

    /* Only map groups at or above INTERNET_MAP_GROUP_START have a hook. */
    if (map_group < INTERNET_MAP_GROUP_START) {
        return no_hook;
    }

    table_offset = (map_group - INTERNET_MAP_GROUP_START) << 2;
    hook = UnkInternetMapGroupJumptable_8034784[table_offset / sizeof(*UnkInternetMapGroupJumptable_8034784)];
    if (hook == 0) {
        return no_hook;
    }

    return call_internet_group_hook(hook, map_index, map_number, (uintptr_t)game_state, table_offset);
}

/* map_dispatchInternetGroupHook: r1, r2 are written back. */
Next map_dispatchInternetGroupHook(void) {
    struct internet_hook_regs out = dispatch_internet_group_hook();
    R1 = out.r1;
    R2 = out.r2;
    RETURN_TO_CALLER();
}

/* ── tryStartNotificationCutscene_8035054 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SlipRunCutsceneCheck check_slip_run_and_cutscene(void);

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct {
    u32 cutscene_param;
    bool z;
} call_TestEventFlagFromImmediate_result_tryStartNotificationCutscene_8035054;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_tryStartNotificationCutscene_8035054
call_TestEventFlagFromImmediate_tryStartNotificationCutscene_8035054(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_tryStartNotificationCutscene_8035054){
        result.mask, (result.value & result.mask) == 0};
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_tryStartNotificationCutscene_8035054(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Notification event flag 0x171A, passed to TestEventFlagFromImmediate as two bytes. */
#define NOTIFICATION_FLAG_HIGH_BYTE 0x17u
#define NOTIFICATION_FLAG_LOW_BYTE  0x1Au

/* Map-change counter value meaning that no map change is pending. */
#define MAP_CHANGE_COUNTER_NONE 0xFFu

/* Start the notification cutscene if the player is free to move, the map has changed
 * since the last check, and the notification event flag is set. */
void try_start_notification_cutscene(void) {
    /* Bail out if a slip is running or a cutscene is already active. */
    if (!check_slip_run_and_cutscene().allowed) {
        return;
    }

    /* Bail out if the map-change counter is MAP_CHANGE_COUNTER_NONE (no map change pending). */
    GameState *state = eToolkit.GameStatePtr;
    if (state->CopyBotSpotIndex == MAP_CHANGE_COUNTER_NONE) {
        return;
    }

    /* Bail out unless the notification event flag is set. The flag test also returns the
     * cutscene parameter, which is passed on to StartCutscene. */
    call_TestEventFlagFromImmediate_result_tryStartNotificationCutscene_8035054 flag =
        call_TestEventFlagFromImmediate_tryStartNotificationCutscene_8035054(NOTIFICATION_FLAG_HIGH_BYTE,
                                                                             NOTIFICATION_FLAG_LOW_BYTE);
    if (flag.z) {
        return;
    }

    call_StartCutscene_tryStartNotificationCutscene_8035054(A_CutsceneScriptNotification_809AE68, flag.cutscene_param);
}

/* tryStartNotificationCutscene_8035054: takes no arguments (the Toolkit is the global eToolkit).
 * Returns nothing. */
Next tryStartNotificationCutscene_8035054(void) {
    try_start_notification_cutscene();
    RETURN_TO_CALLER();
}

/* ── cutscene_TryStartNotification_8035084 ── */
/* Slip/cutscene check: the game's Z flag is set when a slip is running or a
 * cutscene is active, so the field is free when Z is clear. */
bool is_not_slip_running_and_not_in_cutscene(void);
/* generated wrapper: IsNotSlipRunningAndNotInCutscene calls its typed function is_not_slip_running_and_not_in_cutscene directly (C values, no guest registers) */
static inline bool call_is_not_slip_running_and_not_in_cutscene_cutscene_TryStartNotification_8035084(void) {
    bool result = is_not_slip_running_and_not_in_cutscene();
    return !(result == 0);
}

/* Takes the next pending notification request from the queue; returns 0 if none is available. */
u32 claim_pending_request(void);
/* generated wrapper: claimNextPendingRequest_8035756 calls its typed function claim_pending_request directly (C values, no guest registers) */
static inline u32 call_claim_pending_request_cutscene_TryStartNotification_8035084(void) {
    return claim_pending_request();
}

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_cutscene_TryStartNotification_8035084(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* cutscene_TryStartNotification_8035084: if the field is free and a notification is pending, start its
 * cutscene. The result left behind by the StartCutscene call is not written here. */
void try_start_notification(void) {
    /* Bail out if a slip is running or a cutscene is already active. */
    if (!call_is_not_slip_running_and_not_in_cutscene_cutscene_TryStartNotification_8035084()) {
        return;
    }

    /* Take the next pending request; bail out if there is none. */
    u32 claimed_request = call_claim_pending_request_cutscene_TryStartNotification_8035084();
    if (claimed_request == 0) {
        return;
    }

    call_StartCutscene_cutscene_TryStartNotification_8035084(A_CutsceneScriptNotification_8098BB8, claimed_request);
}

/* Entry point: returns 0 in R0 if a cutscene was started, else 1. */
Next cutscene_TryStartNotification_8035084(void) {
    try_start_notification();
    RETURN_TO_CALLER();
}

/* ── owPlayer_80350a8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerObject *spawn_ow_player_for_enter_map(u32 x, u32 y, u32 z, bool overflow_in);
/* generated wrapper: spawnOWPlayerObjectForEnterMap_809e064 calls its typed function spawn_ow_player_for_enter_map directly (C values, no guest registers) */
static inline u32 call_spawnOWPlayerObjectForEnterMap_809e064(u32 x, u32 y, u32 z) {
    OWPlayerObject *result = spawn_ow_player_for_enter_map(x, y, z, false != 0);
    return (u32)(uintptr_t)result;
}

Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
/* generated wrapper: camera_writeUnk03_14_80301b2 calls its typed function set_camera_shake_and_source directly (C values, no guest registers) */
static inline void call_camera_writeUnk03_14_80301b2(u32 shakeEffectIndex, u32 positionSrcPtr) {
    set_camera_shake_and_source((u8)shakeEffectIndex, positionSrcPtr);
}

/* Spawn the overworld player object for a map entry, then point the camera at
 * its coordinates. Hands back the caller's current object unchanged. */
static u32 spawn_and_focus_owplayer(u32 x, u32 y, u32 z, u32 caller_object) {
    OWPlayerObject *player = spawn_ow_player_for_enter_map(x, y, z, false);

    /* Camera target is the player object's coordinates block. */
    call_camera_writeUnk03_14_80301b2(1, (uintptr_t)&player->Coords);

    return caller_object;
}

/* owPlayer_80350a8: 080350A8-080350BC THUMB, bn6f asm03_1_0.s:2762
 * inputs: r1 r2 r3 r10 lr; outputs: -; preserved: r3 r4 r5 r6 r7 */
Next owPlayer_80350a8(void) {
    R5 = spawn_and_focus_owplayer(R1, R2, R3, R5);
    RETURN_TO_CALLER();
}

/* ── npc_80350BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SlipRunCutsceneCheck check_slip_run_and_cutscene(void);

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct {
    u32 mask;
    bool z;
} call_TestEventFlagFromImmediate_result_npc_80350BC;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_npc_80350BC call_TestEventFlagFromImmediate_npc_80350BC(u32 high,
                                                                                                             u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_npc_80350BC){result.mask, (result.value & result.mask) == 0};
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_npc_80350BC(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

enum {
    FIRST_INTERNET_MAP_GROUP = 0x80,

    /* event flags, as bank and index within the bank */
    ITEM_EVENT_BANK = 0x17,
    FORCED_CUTSCENE_EVENT = 0x08,
    SNEAKRUN_ACTIVE_EVENT = 0x0A,
    LOCENEMY_ACTIVE_EVENT = 0x0B,

    /* params of the "item just expired" cutscene: which item ran out */
    EXPIRED_SNEAKRUN = 1,
    EXPIRED_LOCENEMY = 0
};

/* Runs the "item just expired" cutscene when SneakRun or LocEnemy is on and has no steps left,
 * or the forced cutscene when its event flag is set.
 * Only acts on Internet maps while no slip-run or cutscene is running. */
void npc_trigger_cutscenes(void) {
    u8 map_group = eToolkit.GameStatePtr->MapGroup;
    if (map_group < FIRST_INTERNET_MAP_GROUP) {
        return;
    }
    if (!check_slip_run_and_cutscene().allowed) {
        return;
    }

    /* forced cutscene: its param is the flag's bit mask, as left by the flag test */
    call_TestEventFlagFromImmediate_result_npc_80350BC forced =
        call_TestEventFlagFromImmediate_npc_80350BC(ITEM_EVENT_BANK, FORCED_CUTSCENE_EVENT);
    if (!forced.z) {
        call_StartCutscene_npc_80350BC(A_byte_8099E04, forced.mask);
        return;
    }

    /* SneakRun: once its steps are used up, turn it off and announce it */
    S2001c04 *s2001c04 = eToolkit.S2001c04_Ptr;
    call_TestEventFlagFromImmediate_result_npc_80350BC sneakrun =
        call_TestEventFlagFromImmediate_npc_80350BC(ITEM_EVENT_BANK, SNEAKRUN_ACTIVE_EVENT);
    if (!sneakrun.z) {
        if (s2001c04->SneakRunStepsLeft == 0) {
            call_ClearEventFlagFromImmediate(ITEM_EVENT_BANK, SNEAKRUN_ACTIVE_EVENT);
            call_StartCutscene_npc_80350BC(A_byte_8099DC0, EXPIRED_SNEAKRUN);
            return;
        }
    }

    /* LocEnemy: same pattern with its own step count */
    call_TestEventFlagFromImmediate_result_npc_80350BC locenemy =
        call_TestEventFlagFromImmediate_npc_80350BC(ITEM_EVENT_BANK, LOCENEMY_ACTIVE_EVENT);
    if (locenemy.z) {
        return;
    }
    if (s2001c04->EncounterGateFlag != 0) {
        return;
    }
    call_ClearEventFlagFromImmediate(ITEM_EVENT_BANK, LOCENEMY_ACTIVE_EVENT);
    call_StartCutscene_npc_80350BC(A_byte_8099DC0, EXPIRED_LOCENEMY);
}

/* npc_80350BC(r10 = toolkit) */
Next npc_80350BC(void) {
    npc_trigger_cutscenes();
    RETURN_TO_CALLER();
}

/* ── npc_spawnOverworldNPCObjectsForMap ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
NpcListResult switch_npc_list(const u32 *list, u32 entry_script, u32 *bitfield_entry);

/* Spawn overworld NPC objects for the current map, unless EVENT_1721 is set.
 * Indexes into the per-group NPC list table (real-world or internet) using
 * MapGroup and MapNumber from the game state, then switches to that list.
 * `script` is returned unchanged when the event flag blocks the spawn. */
MapNpcSpawn spawn_map_npcs(u32 script) {
    MapNpcSpawn spawn;

    EventFlagByte flag = story_flag_test_from_immediate(EVENT_1721 >> 8, EVENT_1721 & 0xFF);
    if (flag.value & flag.mask) {
        spawn.script = script;
        spawn.bitfield_entry = flag.address;
        return spawn;
    }

    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;

    const u32 *group_table;
    if (map_group >= INTERNET_MAP_GROUP_START) {
        group_table = NPCList_maps80;
        map_group -= INTERNET_MAP_GROUP_START;
    } else {
        group_table = NPCList_maps00;
    }

    u32 area_lists = group_table[map_group];
    /* the group table's entries are still u32 */
    const u32 *npc_list = ((const u32 *const *)(uintptr_t)area_lists)[map_number];

    u32 bitfield_entry = (uintptr_t)game_state;
    NpcListResult list_result = switch_npc_list(npc_list, area_lists, &bitfield_entry);

    spawn.script = list_result.script;
    spawn.bitfield_entry = bitfield_entry;
    return spawn;
}

void npc_spawn_overworld_npc_objects(void) {
    spawn_map_npcs(0);
}

/* npc_spawnOverworldNPCObjectsForMap(r10 = toolkit ptr) -> r2, r3 from callees */
Next npc_spawnOverworldNPCObjectsForMap(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    MapNpcSpawn spawn = spawn_map_npcs(R2);
    R2 = spawn.script;
    R3 = spawn.bitfield_entry;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── mapObject_spawnMapObjectsForMap ── */
void spawn_acdc_town_map_objects_with_last_z_or_pool_end(u32 object, u32 *last_z_or_pool_end);
void spawn_central_town_map_objects(u32 object);
u32 spawn_current_map_object_list(u32 object, u32 *last_z_or_pool_end);
void spawn_seaside_town_map_objects_with_last_z_or_pool_end(u32 object, u32 *last_z_or_pool_end);
void green_town_spawn_map_objects_with_last_z_or_pool_end(u32 object, u32 *last_z_or_pool_end);
void spawn_sky_town_map_objects_with_last_z_or_pool_end(u32 object_ctx, u32 *last_z_or_pool_end);
void expo_site_spawn_map_objects_with_last_z_or_pool_end(u32 object, u32 *last_z_or_pool_end);

void spawn_map_objects_for_map_RobotControlComp_SpawnMapObjectsForMap(u32 object);
void spawn_aquarium_comp_objects(u32 caller_object);
void spawn_judge_tree_map_objects(u32 object);
void spawn_weather_comp_map_objects(u32 object);
void spawn_pavilion_comp_map_objects(u32 object);
void spawn_home_page_map_objects(u32 object_context);
void comps1_spawn_map_objects_for_map(u32 object);
void spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap(u32 object);
void spawn_central_area_map_objects(u32 object);
void seaside_area_spawn_map_objects(u32 object);
void spawn_green_area_map_objects(u32 object);
void spawn_underground_map_objects(u32 spawn_context);
void sky_acdc_spawn_map_objects(u32 object);
void undernet_spawn_map_objects(u32 object);
void spawn_graveyard_map_objects(u32 object);
/* Selectors of RealWorldSpawnMapObjectJumptable (an index; the ROM words, in order: 0x0804cf85, 0x0804e721, 0x080527f1, 0x080596c9, 0x0805dff1, 0x0806044d, 0x08062bcd). */
enum {
    REAL_ACDCTOWN_SPAWN_MAP_OBJECTS_FOR_MAP = 0,
    REAL_CENTRAL_TOWN_SPAWN_MAP_OBJECTS_FOR_MAP = 1,
    REAL_CYBER_ACADEMY_SPAWN_MAP_OBJECTS_FOR_MAP = 2,
    REAL_SEASIDE_TOWN_SPAWN_MAP_OBJECTS_FOR_MAP = 3,
    REAL_GREEN_TOWN_SPAWN_MAP_OBJECTS_FOR_MAP = 4,
    REAL_SKY_TOWN_SPAWN_MAP_OBJECTS_FOR_MAP = 5,
    REAL_EXPO_SITE_SPAWN_MAP_OBJECTS_FOR_MAP = 6,
};

/* Selectors of InternetSpawnMapObjectJumptable (an index; the ROM words, in order: 0x08066541, 0x08067d47, 0x080691ff, 0x0806a1df, 0x00000000, 0x0806ad01, 0x00000000, 0x00000000, 0x0806c59d, 0x00000000, 0x00000000, 0x00000000, 0x0806dcd5, 0x0806ffdb, 0x00000000, 0x00000000, 0x08071cef, 0x080755ef, 0x08077e85, 0x0807948d, 0x0807aad7, 0x0807cffd, 0x0807ee93). */
enum {
    NET_ROBOT_CONTROL_COMP_SPAWN_MAP_OBJECTS_FOR_MAP = 0,
    NET_AQUARIUM_COMP_SPAWN_MAP_OBJECTS_FOR_MAP = 1,
    NET_JUDGE_TREE_COMP_SPAWN_MAP_OBJECTS_FOR_MAP = 2,
    NET_MR_WEATHER_COMP_SPAWN_MAP_OBJECTS_FOR_MAP = 3,
    NET_PAVILION_COMP_SPAWN_MAP_OBJECTS_FOR_MAP = 5,
    NET_HOME_PAGES_SPAWN_MAP_OBJECTS_FOR_MAP = 8,
    NET_COMPS1_SPAWN_MAP_OBJECTS_FOR_MAP = 12,
    NET_COMPS2_SPAWN_MAP_OBJECTS_FOR_MAP = 13,
    NET_CENTRAL_AREA_SPAWN_MAP_OBJECTS_FOR_MAP = 16,
    NET_SEASIDE_AREA_SPAWN_MAP_OBJECTS_FOR_MAP = 17,
    NET_GREEN_AREA_SPAWN_MAP_OBJECTS_FOR_MAP = 18,
    NET_UNDERGROUND_SPAWN_MAP_OBJECTS_FOR_MAP = 19,
    NET_SKY_ACDCAREA_SPAWN_MAP_OBJECTS_FOR_MAP = 20,
    NET_UNDERNET_SPAWN_MAP_OBJECTS_FOR_MAP = 21,
    NET_GRAVEYARD_IMMORTAL_AREA_SPAWN_MAP_OBJECTS_FOR_MAP = 22,
};

/* Spawn the map objects of the current map: each map group has its own spawner. */
void spawn_map_objects_for_map(u32 object) {
    u32 last_z_or_pool_end = 0; /* not read after the call */
    u8 group = eToolkit.GameStatePtr->MapGroup;
    if (group >= INTERNET_MAP_GROUP_START) {
        switch (group - INTERNET_MAP_GROUP_START) {
        case NET_ROBOT_CONTROL_COMP_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_map_objects_for_map_RobotControlComp_SpawnMapObjectsForMap(object);
            break;
        case NET_AQUARIUM_COMP_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_aquarium_comp_objects(object);
            break;
        case NET_JUDGE_TREE_COMP_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_judge_tree_map_objects(object);
            break;
        case NET_MR_WEATHER_COMP_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_weather_comp_map_objects(object);
            break;
        case NET_PAVILION_COMP_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_pavilion_comp_map_objects(object);
            break;
        case NET_HOME_PAGES_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_home_page_map_objects(object);
            break;
        case NET_COMPS1_SPAWN_MAP_OBJECTS_FOR_MAP:
            comps1_spawn_map_objects_for_map(object);
            break;
        case NET_COMPS2_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap(object);
            break;
        case NET_CENTRAL_AREA_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_central_area_map_objects(object);
            break;
        case NET_SEASIDE_AREA_SPAWN_MAP_OBJECTS_FOR_MAP:
            seaside_area_spawn_map_objects(object);
            break;
        case NET_GREEN_AREA_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_green_area_map_objects(object);
            break;
        case NET_UNDERGROUND_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_underground_map_objects(object);
            break;
        case NET_SKY_ACDCAREA_SPAWN_MAP_OBJECTS_FOR_MAP:
            sky_acdc_spawn_map_objects(object);
            break;
        case NET_UNDERNET_SPAWN_MAP_OBJECTS_FOR_MAP:
            undernet_spawn_map_objects(object);
            break;
        case NET_GRAVEYARD_IMMORTAL_AREA_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_graveyard_map_objects(object);
            break;
        default: /* past the handler table */
            break;
        }
    } else {
        switch (group) {
        case REAL_ACDCTOWN_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_acdc_town_map_objects_with_last_z_or_pool_end(object, &last_z_or_pool_end);
            break;
        case REAL_CENTRAL_TOWN_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_central_town_map_objects(object);
            break;
        case REAL_CYBER_ACADEMY_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_current_map_object_list(object, &last_z_or_pool_end);
            break;
        case REAL_SEASIDE_TOWN_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_seaside_town_map_objects_with_last_z_or_pool_end(object, &last_z_or_pool_end);
            break;
        case REAL_GREEN_TOWN_SPAWN_MAP_OBJECTS_FOR_MAP:
            green_town_spawn_map_objects_with_last_z_or_pool_end(object, &last_z_or_pool_end);
            break;
        case REAL_SKY_TOWN_SPAWN_MAP_OBJECTS_FOR_MAP:
            spawn_sky_town_map_objects_with_last_z_or_pool_end(object, &last_z_or_pool_end);
            break;
        case REAL_EXPO_SITE_SPAWN_MAP_OBJECTS_FOR_MAP:
            expo_site_spawn_map_objects_with_last_z_or_pool_end(object, &last_z_or_pool_end);
            break;
        default: /* past the handler table */
            break;
        }
    }
}

/* mapObject_spawnMapObjectsForMap(no arguments) */
Next mapObject_spawnMapObjectsForMap(void) {
    spawn_map_objects_for_map(R5);
    RETURN_TO_CALLER();
}

/* ── LoadBGAnimForMapGroup ── */
BGAnimLoadResult load_map_bg_anim_RobotControlComp_LoadBGAnim(u32 extra_a, u32 extra_b);
BGAnimLoadResult load_aquarium_map_background(u32 extra_a, u32 extra_b);
BGAnimLoadResult load_judge_tree_bg(u32 scroll_extra_a, u32 scroll_extra_b);
BGAnimLoadResult load_map_background(u32 extra_a, u32 extra_b);
BGAnimLoadResult load_current_pavilion_bg(u32 extra_a, u32 extra_b);
BGAnimLoadResult load_home_page_bg_anim(u32 extraA, u32 extraB);
BGAnimLoadResult load_map_bg_anim_Comps1_LoadBGAnim(u32 extra_a, u32 extra_b);
BGAnimLoadResult setup_comps2_background(u32 extra_a, u32 extra_b);
BGAnimLoadResult load_central_area_bg(u32 extraA, u32 extraB);
BGAnimLoadResult setup_seaside_area_bg(u32 extra_a, u32 extra_b);
BGAnimLoadResult load_green_area_background(u32 extra_a, u32 extra_b);
BGAnimLoadResult setup_underground_background(u32 extra_in_a, u32 extra_in_b);
BGAnimLoadResult load_map_bg_effects(u32 extra_a, u32 extra_b);
BGAnimLoadResult install_undernet_bg_anim(u32 extra_a, u32 extra_b);
BGAnimLoadResult load_map_bg_anim(u32 extra_a, u32 extra_b);

/* Byte offsets of the loaders, one per Internet map group. */
enum {
    LOADER_ROBOT_CONTROL_COMP = 0x0,
    LOADER_AQUARIUM_COMP = 0x4,
    LOADER_JUDGE_TREE_COMP = 0x8,
    LOADER_MR_WEATHER_COMP = 0xC,
    LOADER_PAVILION_COMP = 0x14,
    LOADER_HOME_PAGES = 0x20,
    LOADER_COMPS1 = 0x30,
    LOADER_COMPS2 = 0x34,
    LOADER_CENTRAL_AREA = 0x40,
    LOADER_SEASIDE_AREA = 0x44,
    LOADER_GREEN_AREA = 0x48,
    LOADER_UNDERGROUND = 0x4C,
    LOADER_SKY_ACDC_AREA = 0x50,
    LOADER_UNDERNET = 0x54,
    LOADER_GRAVEYARD_IMMORTAL_AREA = 0x58
};

/* Only Internet map groups have background animation loaders. */
BGAnimLoadResult load_internet_bg_anim(u32 load_word, u32 load_address, u32 loader_extra) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 game_state_address = (uintptr_t)game_state;
    BGAnimLoadResult anim = {.load_word = load_word, .load_address = load_address, .anim_result = game_state_address};

    if (map_group < INTERNET_MAP_GROUP_START) {
        return anim;
    }

    switch ((map_group - INTERNET_MAP_GROUP_START) << 2) {
    case LOADER_ROBOT_CONTROL_COMP:
        anim = load_map_bg_anim_RobotControlComp_LoadBGAnim(game_state_address, loader_extra);
        break;
    case LOADER_AQUARIUM_COMP:
        anim = load_aquarium_map_background(game_state_address, loader_extra);
        break;
    case LOADER_JUDGE_TREE_COMP:
        anim = load_judge_tree_bg(game_state_address, loader_extra);
        break;
    case LOADER_MR_WEATHER_COMP:
        anim = load_map_background(game_state_address, loader_extra);
        break;
    case LOADER_PAVILION_COMP:
        anim = load_current_pavilion_bg(game_state_address, loader_extra);
        break;
    case LOADER_HOME_PAGES:
        anim = load_home_page_bg_anim(game_state_address, loader_extra);
        break;
    case LOADER_COMPS1:
        anim = load_map_bg_anim_Comps1_LoadBGAnim(game_state_address, loader_extra);
        break;
    case LOADER_COMPS2:
        anim = setup_comps2_background(game_state_address, loader_extra);
        break;
    case LOADER_CENTRAL_AREA:
        anim = load_central_area_bg(game_state_address, loader_extra);
        break;
    case LOADER_SEASIDE_AREA:
        anim = setup_seaside_area_bg(game_state_address, loader_extra);
        break;
    case LOADER_GREEN_AREA:
        anim = load_green_area_background(game_state_address, loader_extra);
        break;
    case LOADER_UNDERGROUND:
        anim = setup_underground_background(game_state_address, loader_extra);
        break;
    case LOADER_SKY_ACDC_AREA:
        anim = load_map_bg_effects(game_state_address, loader_extra);
        break;
    case LOADER_UNDERNET:
        anim = install_undernet_bg_anim(game_state_address, loader_extra);
        break;
    case LOADER_GRAVEYARD_IMMORTAL_AREA:
        anim = load_map_bg_anim(game_state_address, loader_extra);
        break;
    default:
        /* no loader for this map group: out of domain */
        break;
    }

    return anim;
}

Next LoadBGAnimForMapGroup(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    BGAnimLoadResult anim = load_internet_bg_anim(R1, R2, saved_r4);
    R1 = anim.load_word;
    R2 = anim.load_address;
    R3 = anim.anim_result;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── npc_freeAllObjectsIfDifferentMap_80351b4 ── */
NpcListResult switch_npc_list(const u32 *list, u32 entry_script, u32 *bitfield_entry);

/* Free every overworld NPC object and make the given list the active one. The caller passes
 * a list holding only the terminator, so no NPC is spawned. The script and the three context
 * values are passed through to the loader unchanged.
 * bitfield_entry is set from the last load_npc_list call; it stays as it is when there is none. */
NpcListResult reset_npc_objects_from_list_with_bitfield_entry(const u32 *empty_list, u32 entry_script,
                                                              u32 free_context_a, u32 free_context_b,
                                                              u32 free_context_c, u32 *bitfield_entry) {
    return switch_npc_list(empty_list, entry_script, bitfield_entry);
}

/* The same for callers that do not need bitfield_entry. */
NpcListResult reset_npc_objects_from_list(const u32 *empty_list, u32 entry_script, u32 free_context_a,
                                          u32 free_context_b, u32 free_context_c) {
    u32 bitfield_entry = 0;
    return reset_npc_objects_from_list_with_bitfield_entry(empty_list, entry_script, free_context_a, free_context_b,
                                                           free_context_c, &bitfield_entry);
}

/* npc_freeAllObjectsIfDifferentMap_80351b4: the list is the single 0xFF word at dword_80351C4. */
Next npc_freeAllObjectsIfDifferentMap_80351b4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    NpcListResult result =
        reset_npc_objects_from_list_with_bitfield_entry(G(u32, A_dword_80351C4), R2, R5, R6, R7, &R3);
    R2 = result.script;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── enableGhostNavi_80351C8 ── */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_test_event_flag(u16 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_set_event_flag_enableGhostNavi_80351C8(u16 flag) {
    story_flag_set(flag);
}

/* Enable ghost navi events: for each (condition, target) pair in the table,
 * if the condition event flag is already set, set the target event flag.
 * Table is terminated by a 0x0000 condition entry. */
void enable_ghost_navi(void) {
    const Rec_word_80351EC *table = word_80351EC;
    u16 condition;

    while ((condition = table->unk_00) != 0) {
        if (call_test_event_flag(condition)) {
            call_set_event_flag_enableGhostNavi_80351C8(table->unk_02);
        }
        table += 1; /* one (condition, target) pair = 4 bytes */
    }
}

/* enableGhostNavi_80351C8: r4-r7 preserved, clobbers r0-r3/lr/nz/c/v */
Next enableGhostNavi_80351C8(void) {
    enable_ghost_navi();
    RETURN_TO_CALLER();
}

/* ── handleDriveOutEvents_803522E ── */
EventFlagByte story_flag_set(u32 flag);

enum {
    DRIVE_OUT_TABLE_END = 0xFF, /* trigger that ends the drive-out event table */
};

/* Scan the drive-out event table of {trigger, flag} pairs and set the story
 * flag of every entry whose trigger matches `event`. */
DriveOutScan scan_drive_out_events(u32 event, u32 flag_address) {
    const Rec_word_8035250 *entry = word_8035250;
    DriveOutScan scan;
    u16 trigger;

    for (;;) {
        trigger = entry->unk_00;
        if (trigger == DRIVE_OUT_TABLE_END) {
            break;
        }
        if (event == trigger) {
            flag_address = story_flag_set(entry->unk_02).address;
        }
        entry++;
    }

    scan.end_trigger = trigger;
    scan.flag_address = flag_address;
    return scan;
}

u16 handle_drive_out_events(u32 event) {
    return scan_drive_out_events(event, 0).end_trigger;
}

Next handleDriveOutEvents_803522E(void) {
    DriveOutScan scan = scan_drive_out_events(R0, R3);
    RETURN_TO_CALLER();
}

/* ── ghostNaviCheck_8035274 ── */
/* ------------------------------------------------------------------ */
/* Local constants (not defined in the shared headers of this build)  */
/* ------------------------------------------------------------------ */

/* One-shot gate flag: once set, ghost Navi encounters are disabled.
 * movflag EVENT_1700 loads it as group 0x17 / index 0x00. */
#define EVENT_1700 0x1700

/* Range of coordinate trigger ids that belong to ghost Navis. */
enum { FIRST_GHOST_NAVI_TRIGGER = 0xD0, LAST_GHOST_NAVI_TRIGGER = 0xEF };

/* ------------------------------------------------------------------ */
/* Callees                                                            */
/* ------------------------------------------------------------------ */

bool is_not_slip_running_and_not_in_cutscene(void);
/* generated wrapper: IsNotSlipRunningAndNotInCutscene calls its typed function is_not_slip_running_and_not_in_cutscene directly (C values, no guest registers) */
static inline u32 call_no_slip_or_cutscene_running(void) {
    bool result = is_not_slip_running_and_not_in_cutscene();
    return !(result == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline u32 call_immediate_flag_set(u16 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline u32 call_event_flag_set_ghostNaviCheck_8035274(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

CoordinateTrigger find_coordinate_trigger(Rec_check_player_interaction_coords *coords);

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_start_cutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* ------------------------------------------------------------------ */
/* Ghost Navi encounter check                                         */
/* ------------------------------------------------------------------ */

/* word_80352DC: table over the ghost Navi coordinate triggers (map groups
 * 0xD0..0xD6), one entry per map: { trigger id, required flag, cleared flag },
 * terminated by a trigger id of 0. */

/* Cutscene parameter words, one per table entry above. */
#define GHOST_NAVI_PARAMS byte_803530C

/* Shared cutscene script run for every ghost Navi encounter. */
#define GHOST_NAVI_SCRIPT A_byte_80990B8

/* If the player stands on a ghost Navi coordinate trigger in a high map
 * group (>= 0x80), that ghost's encounter flag is set and its "already
 * beaten" flag is clear, start the ghost Navi cutscene for that map.
 * Returns the shape type of the trigger lookup, or the value passed in when
 * no lookup was made. */
static u32 check_ghost_navi_trigger(u32 shape_type) {
    /* Only act while the player has normal overworld control. */
    if (!call_no_slip_or_cutscene_running()) {
        return shape_type;
    }
    /* One-shot gate: once this event flag is set, the check is disabled. */
    if (call_immediate_flag_set(EVENT_1700)) {
        return shape_type;
    }

    GameState *game_state = eToolkit.GameStatePtr;
    if (game_state->MapGroup < MAP_GROUP_REAL_WORLD_START) {
        return shape_type;
    }

    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    CoordinateTrigger trigger = find_coordinate_trigger((Rec_check_player_interaction_coords *)&player->X);
    if (trigger.id < FIRST_GHOST_NAVI_TRIGGER || trigger.id > LAST_GHOST_NAVI_TRIGGER) {
        return trigger.type; /* not on a ghost Navi trigger */
    }

    for (u32 i = 0;; i++) {
        u16 id = word_80352DC[i].unk_00;
        if (id == 0) {
            break; /* end of table */
        }
        if (id != trigger.id) {
            continue; /* different map's ghost */
        }
        if (!call_event_flag_set_ghostNaviCheck_8035274(word_80352DC[i].unk_02)) {
            continue; /* this ghost hasn't appeared yet */
        }
        if (call_event_flag_set_ghostNaviCheck_8035274(word_80352DC[i].unk_04)) {
            continue; /* this ghost was already deleted */
        }

        call_start_cutscene(GHOST_NAVI_SCRIPT, GHOST_NAVI_PARAMS[i]);
        break;
    }
    return trigger.type;
}

void ghost_navi_check(void) {
    check_ghost_navi_trigger(0);
}

/* ghostNaviCheck_8035274: the only computed register result is the trigger's
 * shape type when a lookup was made; callers do not branch on the flags.
 * The trigger lookup can disturb saved registers, so they are put back. */
Next ghostNaviCheck_8035274(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    R2 = check_ghost_navi_trigger(R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── initGameProgressBuffer_803532c ── */
enum {
    GAME_PROGRESS_ENTRY_COUNT = 25 /* bytes filled from the default progress table */
};

/* Copy the default game-progress table into gameProgressBuffer,
 * then reset the current game's progress byte to 0.
 * The table is read at 2-byte stride: only the first byte of each pair is used. */
void init_game_progress_buffer(void) {
    const Rec_byte_8037694 *src = byte_8037694;
    u8 *dst = gameProgressBuffer_20010f0;

    for (s32 i = 0; i < GAME_PROGRESS_ENTRY_COUNT; i++) {
        *dst = src->unk_00;
        src += 1;
        dst += 1;
    }

    GameState *game_state = eToolkit.GameStatePtr;
    game_state->GameProgress = 0;
}

/* initGameProgressBuffer_803532c: no arguments and no results. */
Next initGameProgressBuffer_803532c(void) {
    init_game_progress_buffer();
    RETURN_TO_CALLER();
}

/* ── loadGameProgressFromGameProgressBuffer_8035354 ── */
/* Copy one byte of game-progress data from the save buffer into the live GameState.
 * save_offset selects the byte within gameProgressBuffer. */
void copy_game_progress_byte(u32 save_offset) {
    u8 *src = &gameProgressBuffer_20010f0[save_offset];
    GameState *gameState = eToolkit.GameStatePtr;

    gameState->GameProgress = *src;
}

/* Load one byte of game-progress data from the save buffer into the live game state.
 * The callee-saved registers are never written, so they pass through unchanged. */
Next loadGameProgressFromGameProgressBuffer_8035354(void) {
    copy_game_progress_byte(R0);
    RETURN_TO_CALLER();
}

/* ── storeGameProgressToGameProgressBuffer_8035364 ── */
enum { NO_PROGRESS_TO_SAVE = 0xFF };

/* Archive the current progress and prevent it from being saved twice. */
void store_game_progress(u32 slot) {
    GameState *state = eToolkit.GameStatePtr;

    gameProgressBuffer_20010f0[slot] = state->GameProgress;
    state->GameProgress = NO_PROGRESS_TO_SAVE;
}

Next storeGameProgressToGameProgressBuffer_8035364(void) {
    store_game_progress(R0);
    RETURN_TO_CALLER();
}

/* ── map_rearmEvent28ByMapGroup_803537C ── */
/* Table of (map_group, event_flag) pairs used to auto-fire EVENT_28 when the player
 * enters a matching map. Terminated by an entry with map_group == 0. */
struct autoinc_entry {
    u16 map_group;
    u16 event_flag;
};

enum {
    MAP_GROUP_REARM_EVENT_FLAG = 0x28 /* EVENT_28: re-armed when a table entry matches the map */
};

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_clear_event_flag_immediate(u32 flag) {
    story_flag_clear_from_immediate(0, flag);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_test_event_flag_sub_803537C(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_set_event_flag_immediate(u32 flag) {
    story_flag_set_from_immediate(0, flag);
}

/* Clear EVENT_28, then scan the auto-increment table: if an entry for the current map
 * group has its event flag set, set EVENT_28 again. */
void apply_autoinc_event_28(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u16 map_group = game_state->MapId;

    call_clear_event_flag_immediate(MAP_GROUP_REARM_EVENT_FLAG);

    const struct autoinc_entry *tbl = (const struct autoinc_entry *)A_word_80353B8;
    for (;;) {
        if (tbl->map_group == 0) {
            break;
        }
        if (tbl->map_group == map_group && call_test_event_flag_sub_803537C(tbl->event_flag)) {
            call_set_event_flag_immediate(MAP_GROUP_REARM_EVENT_FLAG);
            break;
        }
        tbl++;
    }
}

Next map_rearmEvent28ByMapGroup_803537C(void) {
    apply_autoinc_event_28();
    RETURN_TO_CALLER();
}

/* ── ow_loadEventGfxAnims ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 load_gfx_anim_list(u32 *gfxAnimList);

/* Story progress flag that gates the overworld event graphics. */
#define OW_EVENT_FLAG_28 0x28

/* Load the GFX animation scripts of the overworld event graphics from their ROM list.
 * Also entered on its own, without the flag test. Always returns 0. */
u32 load_event_gfx_anims(void) {
    load_gfx_anim_list(event_gfx_anim_scripts);
    return 0;
}

/* Load the event GFX animations only when EVENT_28 is set. Returns whether it is. */
bool ow_load_event_gfx_anims_if_flagged(void) {
    EventFlagByte flag = story_flag_test_from_immediate(0, OW_EVENT_FLAG_28);

    if ((flag.value & flag.mask) != 0) {
        load_event_gfx_anims();
        return true;
    }
    return false;
}

/* ow_loadEventGfxAnims(r10, lr) -> r0 = 0 */
Next ow_loadEventGfxAnims(void) {
    bool loaded = ow_load_event_gfx_anims_if_flagged();
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = set_or_kept(loaded, R8, R1);
    R2 = set_or_kept(loaded, R9, R2);
    R3 = set_or_kept(loaded, R12, R3);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* loc_80353EA: entered at the second push, so the frame is pushed here and popped
 * on return. No frame exists beforehand, so the plain return is correct. */
Next loc_80353EA(void) {
    R0 = load_event_gfx_anims();
    R1 = R8, R2 = R9, R3 = R12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_loadBeastSpAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_sprite_loadBeastSpAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* sprite_loadBeastSpAnims: 08035408-08035424 THUMB, bn6f asm03_1_0.s:3241
 * Registers the two GFX animation scripts of the Beast-SP scenario sprites.
 * The callee's register results are left in place by the wrapper call; only
 * the 0 result is returned here. */
u32 load_beast_sp_anims(void) {
    /* NULL/negative-terminated list of GFX animation script pointers */
    call_LoadGFXAnims_sprite_loadBeastSpAnims(off_8035418);
    return 0;
}

Next sprite_loadBeastSpAnims(void) {
    load_beast_sp_anims();
    RETURN_TO_CALLER();
}

/* ── battle_loadDeathAnims_8035424 ── */
/* Battle-effects bitmask bit that blocks the alternate death-animation load. */
enum { BATTLE_EFFECT_FLAG_BIT3 = 0x8 };

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_28_active(void) {
    EventFlagByte result = story_flag_test_from_immediate(0, 0x28);
    return !((result.value & result.mask) == 0);
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline s32 call_get_battle_effects_sub_8035424(void) {
    u32 result = get_battle_effects_GetBattleEffects();
    return (s32)result;
}

u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_load_gfx_anims(u32 *gfx_anim_data) {
    load_gfx_anim_list(gfx_anim_data);
}

/* Load death-animation GFX scripts only when EVENT_28 is active
 * and no battle-effect flag bit 3 (value 8) is set. */
void gate_load_death_gfx_anims(void) {
    if (!call_event_28_active()) {
        return;
    }
    if (call_get_battle_effects_sub_8035424() & BATTLE_EFFECT_FLAG_BIT3) {
        return;
    }
    call_load_gfx_anims(off_8035448);
}

Next battle_loadDeathAnims_8035424(void) {
    gate_load_death_gfx_anims();
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectListByIndex_8035450 ── */
SpawnListResult spawn_listed_objects(Rec_spawner_entry *entry, u32 object, u32 last_y_or_neighbor,
                                     u32 last_z_or_pool_end);

enum {
    OBJECT_LIST_END_TYPE = 0xFF /* type byte that ends a spawn list; the spawner leaves it behind */
};

/* Battle-setup object spawner: picks one of the predefined object spawn lists
 * by index from the pointer table at off_8035464 and spawns every object in it,
 * forwarding the caller's spawn argument to the spawner.
 * last_y_or_neighbor is set from the last spawn_objects_from_list call; it stays as it is when there is none.
 * last_z_or_pool_end is set from the last spawn_listed_objects call. */
void spawn_selected_object_list_with_last_y_or_neighbor(u32 list_index, u32 spawn_arg, u32 *last_y_or_neighbor,
                                                        u32 *last_z_or_pool_end) {
    Rec_spawner_entry *object_list = off_8035464[list_index];
    SpawnListResult list_result = spawn_listed_objects(object_list, spawn_arg, *last_y_or_neighbor, 0);
    *last_z_or_pool_end = list_result.last_z_or_pool_end;
    *last_y_or_neighbor = list_result.last_y_or_neighbor;
}

/* The same for callers that do not need last_y_or_neighbor. */
void spawn_selected_object_list(u32 list_index, u32 spawn_arg) {
    u32 last_z_or_pool_end = 0;
    u32 last_y_or_neighbor = 0;
    spawn_selected_object_list_with_last_y_or_neighbor(list_index, spawn_arg, &last_y_or_neighbor, &last_z_or_pool_end);
}

/* battle_spawnObjectListByIndex_8035450(r0 = list index, r5 = spawn argument) -> r1, r2, r3, r8, r9, r10, r11, r12 */
Next battle_spawnObjectListByIndex_8035450(void) {
    spawn_selected_object_list_with_last_y_or_neighbor(R0, R5, &R2, &R3);
    R1 = OBJECT_LIST_END_TYPE;
    RETURN_TO_CALLER();
}

/* ── testSetClearFlags_803553c ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reset_story_event_flags(void);
/* generated wrapper: clearSetFlags_80355a8 calls its typed function reset_story_event_flags directly (C values, no guest registers) */
static inline void call_clearSetFlags_80355a8(void) {
    reset_story_event_flags();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

/* Set the derived story flag when its source flag is set. */
static void set_derived_story_flag(u32 sourceFlag, u32 derivedFlag) {
    EventFlagByte source = story_flag_test_from_immediate(sourceFlag >> 8, sourceFlag & 0xFF);

    if ((source.value & source.mask) != 0) {
        story_flag_set_from_immediate(derivedFlag >> 8, derivedFlag & 0xFF);
    }
}

/* Rebuild the derived story flags, then clear the refresh trigger.
 * Returns the trigger flag's byte, bit and address, as left by clearing it. */
EventFlagByte synchronize_story_flags(void) {
    call_clearSetFlags_80355a8();

    set_derived_story_flag(EVENT_67B, EVENT_682);
    set_derived_story_flag(EVENT_856, EVENT_85F);
    set_derived_story_flag(EVENT_A44, EVENT_ABA);
    set_derived_story_flag(EVENT_C6D, EVENT_CDC);
    set_derived_story_flag(EVENT_CA7, EVENT_CE0);

    return story_flag_clear_from_immediate(EVENT_120 >> 8, EVENT_120 & 0xFF);
}

Next testSetClearFlags_803553c(void) {
    EventFlagByte trigger = synchronize_story_flags();
    RETURN_TO_CALLER();
}

/* ── clearSetFlags_80355a8 ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

void clear_event_flag(u32 word, u32 bits) {
    story_flag_clear_from_immediate(word, bits);
}

void set_event_flag(u32 word, u32 bits) {
    story_flag_set_from_immediate(word, bits);
}

/* Reset five story flags and set EVENT_120; returns where the set flag lives. */
EventFlagByte reset_flags_and_set_event_120(void) {
    clear_event_flag(EVENT_682 >> 8, EVENT_682 & 0xFF);
    clear_event_flag(EVENT_85F >> 8, EVENT_85F & 0xFF);
    clear_event_flag(EVENT_ABA >> 8, EVENT_ABA & 0xFF);
    clear_event_flag(EVENT_CDC >> 8, EVENT_CDC & 0xFF);
    clear_event_flag(EVENT_CE0 >> 8, EVENT_CE0 & 0xFF);

    return story_flag_set_from_immediate(EVENT_120 >> 8, EVENT_120 & 0xFF);
}

/* Reset five story flags and set EVENT_120. */
u32 reset_story_event_flags(void) {
    reset_flags_and_set_event_120();
    return 0;
}

Next clearSetFlags_80355a8(void) {
    EventFlagByte set_flag = reset_flags_and_set_event_120();
    RETURN_TO_CALLER();
}

/* ── getIndexed20ByteTableEntry_80355DE ── */
/* Size in bytes of one overworld object record in overworldObjectRecordTable_80984C8. */
enum {
    OVERWORLD_OBJECT_RECORD_SIZE = 0x14,
};

/* Returns the address of entry `index` in the 20-byte-per-entry table at overworldObjectRecordTable_80984C8. */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index) {
    Indexed20ByteEntry result;
    result.table_base = A_overworldObjectRecordTable_80984C8;
    result.byte_offset = index * OVERWORLD_OBJECT_RECORD_SIZE;
    result.entry_address = result.table_base + result.byte_offset;
    return result;
}

Next getIndexed20ByteTableEntry_80355DE(void) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(R0);
    R0 = entry.entry_address;
    R2 = entry.byte_offset;
    RETURN_TO_CALLER();
}

/* ── navi_updateRealWorldMapFlag_80355EC ── */
u32 set_navi_stats_byte(u32 flag, u32 field, u8 value);

enum {
    NAVI_STATS_REAL_WORLD_MAP_FLAG = 0x22, /* NaviStats byte set on special real-world maps */
    SPECIAL_MAP_LIST_END_LOW_BYTE = 0xFF   /* low byte of the 0xFFFF entry that ends the list */
};

/* Update the "real-world map" flag in Navi 0's stats.
 * The flag is set to 1 if the real-world map ID is in the table of special
 * map IDs (ended by 0xFFFF), and cleared to 0 otherwise. */
void update_navi_stats_real_world(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;
    u32 map_id = game_state->MapId;

    /* From this map group on, use the saved real-world map ID instead of the current one. */
    if (map_group >= MAP_GROUP_REAL_WORLD_START) {
        map_id = game_state->SavedRealWorldMapId;
    }

    for (const Rec_word_803562C *entry = word_803562C; entry->unk_00_u8 != SPECIAL_MAP_LIST_END_LOW_BYTE; entry++) {
        if (entry->unk_00 == map_id) {
            set_navi_stats_byte(0, NAVI_STATS_REAL_WORLD_MAP_FLAG, 1);
            return;
        }
    }

    /* End of the list reached without a match. */
    set_navi_stats_byte(0, NAVI_STATS_REAL_WORLD_MAP_FLAG, 0);
}

/* navi_updateRealWorldMapFlag_80355EC(r10 = toolkit ptr) -> preserved r4-r7; clobbers r0-r3, lr, flags */
Next navi_updateRealWorldMapFlag_80355EC(void) {
    update_navi_stats_real_world();
    RETURN_TO_CALLER();
}

/* ── object_loadGfxAnimsIfEventFlagSet_8035640 ── */
EventFlagByte story_flag_test(u32 flag);
u32 load_gfx_anim_list(u32 *gfxAnimList);

/* Table at byte_8035670: 4-byte entries of { u16 map id, u16 event flag },
 * terminated by a zero map id. Find the entry for the current map. If that
 * entry's event flag is set, load the GFX anims from off_8035688.
 * *lastMapIdOrMask gets the map id last compared against an entry, then the
 * flag's bit mask if a flag was tested. *flagByteAddress gets the address of
 * the tested flag's byte. Neither is written if the table is empty. Returns whether it loaded the animations. */
static bool load_gfx_anims_for_map(u32 *lastMapIdOrMask, u32 *flagByteAddress) {
    GameState *state = eToolkit.GameStatePtr;
    const Rec_byte_8035670 *entry = byte_8035670;
    u16 key = entry->unk_00;

    while (key != 0) {
        *lastMapIdOrMask = state->MapId;
        if (key == *lastMapIdOrMask) {
            break;
        }
        entry++;
        key = entry->unk_00;
    }
    if (key == 0) {
        return false;
    }

    EventFlagByte flag = story_flag_test(entry->unk_02);
    *lastMapIdOrMask = flag.mask;
    *flagByteAddress = flag.address;

    if ((flag.value & flag.mask) != 0) {
        load_gfx_anim_list(off_8035688);
        return true;
    }
    return false;
}

/* object_loadGfxAnimsIfEventFlagSet_8035640() -> r1, r3 = what the map search and flag test leave */
Next object_loadGfxAnimsIfEventFlagSet_8035640(void) {
    bool loaded = load_gfx_anims_for_map(&R1, &R3);
    R1 = set_or_kept(loaded, R8, R1);
    R2 = set_or_kept(loaded, R9, R2);
    R3 = set_or_kept(loaded, R12, R3);
    RETURN_TO_CALLER();
}

/* ── applyLayerEffectToOWObject_8035694 ── */
u32 check_layer_priority(LayerPoint *position);

/* Is the object inside this region's box? Bounds are inclusive and signed.
 * A region whose X bounds are equal covers any X and Y, so only Z is tested. */
static bool layer_region_contains(const LayerPoint *object, const LayerRegion *region) {
    if (region->XLowerBound != region->XUpperBound) {
        if (object->X < region->XLowerBound || object->X > region->XUpperBound) {
            return false;
        }
        if (object->Y < region->YLowerBound || object->Y > region->YUpperBound) {
            return false;
        }
    }
    return object->Z >= region->ZLowerBound && object->Z <= region->ZUpperBound;
}

/* Find the layer effect for an overworld object: the first region of the current
 * map that contains it supplies the value. If none does, fall back to the
 * normal layer priority check. */
u32 apply_layer_effect_to_ow_object(LayerPoint *object) {
    s32 map_id = eToolkit.GameStatePtr->MapId;

    /* A negative map id ends the region table. */
    for (const LayerRegion *region = Struct8034460; region->MapId >= 0; region++) {
        if (region->MapId == map_id && layer_region_contains(object, region)) {
            return region->LayerEffect;
        }
    }
    return check_layer_priority(object);
}

/* applyLayerEffectToOWObject_8035694(r0 = object coords) -> r0 */
Next applyLayerEffectToOWObject_8035694(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    R0 = apply_layer_effect_to_ow_object(G(LayerPoint, R0));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── clearWorkBuffer_2000DC0_80356EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_clearWorkBuffer_2000DC0_80356EC(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size of the work buffer in bytes. */
enum { WORK_BUFFER_BYTES_clearWorkBuffer_2000DC0_80356EC = 0x100 };

/* Zero-fill the 256-byte work buffer at dword_2000DC0 (256 bytes = 0x100). */
void clear_work_buffer(void) {
    call_ZeroFillByWord_clearWorkBuffer_2000DC0_80356EC(A_dword_2000DC0,
                                                        WORK_BUFFER_BYTES_clearWorkBuffer_2000DC0_80356EC);
}

/* clearWorkBuffer_2000DC0_80356EC: no inputs or outputs beyond the preserved registers. */
Next clearWorkBuffer_2000DC0_80356EC(void) {
    clear_work_buffer();
    RETURN_TO_CALLER();
}

/* ── req_enqueue ── */
#define REQ_QUEUE_SLOTS 0x20 /* 32 request slots */

#define REQ_SLOT_PAYLOAD 4
/* Index of the payload word when a slot is viewed as an array of u32 words. */
#define REQ_SLOT_PAYLOAD_WORD (REQ_SLOT_PAYLOAD / sizeof(u32))

/* Store a request in the first free slot of the queue at dword_2000DC0.
 * Returns 0 if a slot was taken. Otherwise returns the head word of the last
 * slot checked, which is nonzero because the whole queue is full. */
u32 enqueue_request(u32 payload, u32 head_word) {
    Rec_dword_2000DC0 *slot = dword_2000DC0;
    u32 last_head_word = 0;

    for (u32 i = 0; i < REQ_QUEUE_SLOTS; i++) {
        last_head_word = slot->unk_00;
        if (last_head_word == 0) {
            /* The slot's payload word is written before its head word, as in the original.
             * Viewing the slot as u32 words gives a typed access to the payload word. */
            u32 *slot_words = (u32 *)slot;
            slot_words[REQ_SLOT_PAYLOAD_WORD] = payload;
            slot->unk_00 = head_word;
            return 0;
        }
        slot += 1;
    }
    return last_head_word;
}

/* req_enqueue: the adapter passes the payload and head word, then writes the result to the result register.
 * The original's push/pop restores the saved registers, so the adapter leaves them alone. */
Next req_enqueue(void) {
    R3 = enqueue_request(R0, R1);
    RETURN_TO_CALLER();
}

/* ── clearActiveEntryById ── */
/* Layout of an active-table entry as this function uses it (8 bytes). The id
 * byte lies inside the second word, which is cleared as a whole. */
typedef struct {
    u32 InUse; /* zero when the entry is free */
    union {
        u32 unk_04;
        struct {
            u8 pad_04[2];
            u8 Id;
        };
    };
} ActiveEntry;

#define ACTIVE_ENTRY_COUNT 0x20

/* Clear the active-table entry whose id byte matches entry_id.
 * Only the first matching entry in use is cleared. */
static void clear_active_entry_by_id(u32 entry_id) {
    ActiveEntry *entries = (ActiveEntry *)dword_2000DC0;

    for (u32 i = 0; i < ACTIVE_ENTRY_COUNT; i++) {
        ActiveEntry *entry = &entries[i];
        bool in_use = entry->InUse != 0;
        if (!in_use) {
            continue;
        }
        if (entry->Id != entry_id) {
            continue;
        }

        /* Free the entry and stop: only one entry is cleared. */
        entry->unk_04 = 0;
        entry->InUse = 0;
        return;
    }
}

/* clearActiveEntryById(r0 = entry id) */
Next clearActiveEntryById(void) {
    clear_active_entry_by_id(R0);
    RETURN_TO_CALLER();
}

/* ── timer_tickCountdownTable_8035738 ── */
/* timer_tickCountdownTable_8035738: 08035738-08035756 THUMB, bn6f asm03_1_0.s:3610
 * Ticks down every active slot of the 32-entry countdown table once. The scan
 * stops early at the first slot whose countdown has already run out. */

#define TIMER_SLOT_COUNT 0x20 /* slots scanned per tick */

TickResult tick_countdown_table(void) {
    u32 last_value = 0;
    Rec_dword_2000DC0 *slot = dword_2000DC0;

    for (u32 i = 0; i < TIMER_SLOT_COUNT; i++, slot += 1) {
        last_value = slot->unk_04;
        if (last_value == 0) {
            continue; /* idle slot: nothing to count down */
        }

        u32 countdown = slot->unk_00;
        last_value = countdown - 1;
        if ((s32)countdown < 1) { /* already expired: stop the whole scan, no store */
            return (TickResult){last_value, countdown, 1};
        }

        slot->unk_00 = last_value;
    }

    /* Scan finished: the original's final cmp of the loop counter against 0x20 */
    return (TickResult){last_value, TIMER_SLOT_COUNT, TIMER_SLOT_COUNT};
}

Next timer_tickCountdownTable_8035738(void) {
    TickResult result = tick_countdown_table();
    RETURN_TO_CALLER();
}

/* ── claimNextPendingRequest_8035756 ── */
/* Pending-request pool: 32 slots of 8 bytes at dword_2000DC0.
 * Each slot is two words: [slot + 0] is a busy marker, [slot + 4] is the request value. */
#define PENDING_SLOT_COUNT 0x20

/* Claims the first slot holding a request, clearing it. Returns the request value,
 * or 0 if no slot has one. Empty slots get their marker word cleared as they are scanned. */
u32 claim_pending_request(void) {
    Rec_dword_2000DC0 *slot = dword_2000DC0;
    for (s32 i = 0; i < PENDING_SLOT_COUNT; i++) {
        u32 request = slot->unk_04;
        if (request == 0) {
            slot->unk_00 = 0; /* empty slot: clear its marker word */
        } else if (slot->unk_00 == 0) {
            u32 claimed = request; /* request present and not marked busy: take it */
            slot->unk_04 = 0;
            slot->unk_00 = 0;
            return claimed;
        }
        /* request present but slot marked: leave it alone */
        slot += 1;
    }
    return 0;
}

/* claimNextPendingRequest_8035756: r0 = claimed request, or 0. Sets N/Z from r0. */
Next claimNextPendingRequest_8035756(void) {
    R0 = claim_pending_request();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── start_postFadeSceneJump ── */
enum {
    MAIN_INDEX_START_SCREEN_RENDER = 4, /* main loop entry that renders the start screen */
    POST_FADE_GAME_PROGRESS = 0x65,     /* game progress set for the scene entered after the fade */
    POST_FADE_MAP_SUB_AREA = 0x62       /* map sub-area set for the scene entered after the fade */
};

/* After the screen fade: switch the main loop to the start-screen render path and point
 * the game state at map group 0, map 0, so that EnterMap runs from a fresh subsystem. */
void jump_to_post_fade_scene(void) {

    *eToolkit.MainJumptableIndexPtr = MAIN_INDEX_START_SCREEN_RENDER;

    GameState *game_state = eToolkit.GameStatePtr;
    game_state->MapGroup = 0;
    game_state->MapNumber = 0;
    game_state->SubsystemIndex = 0;
    game_state->GameProgress = POST_FADE_GAME_PROGRESS;
    game_state->MapSubArea = POST_FADE_MAP_SUB_AREA;
}

/* start_postFadeSceneJump: the toolkit is always A_eToolkit, so no argument is passed. */
Next start_postFadeSceneJump(void) {
    jump_to_post_fade_scene();
    RETURN_TO_CALLER();
}

/* ── ow_checkCoordInteractionAllowed_80357AE ── */
MapEntryCheck check_map_entry_flag(u32 index, u32 stride_in);

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

enum {
    FIRST_FLAG_GATED_VALUE = 0x30, /* interaction values that need a map event flag and a key item */
    LAST_FLAG_GATED_VALUE = 0x33,
    GATING_KEY_ITEM = 0x2C /* key item that must be held for those values */
};

/* Interaction values that are never acted on: a zero-terminated list in ROM, which the headers do not declare. */
static bool value_in_blocked_list(u8 value) {
    for (const u8 *entry = byte_80357F0; *entry != 0; entry++) {
        if (*entry == value) {
            return true;
        }
    }
    return false;
}

/* Decides whether the current coordinate interaction may proceed (allowed is 1 or 0).
 * The flag-gated values also need the map record's event flag test to return 0 and the key item to be held. */
CoordInteractionCheck check_coord_interaction(u32 stride) {
    CoordInteractionCheck result = {0, stride};
    u8 value = eToolkit.GameStatePtr->CoordInteractionValue;

    if (value == 0) {
        return result;
    }
    if (value_in_blocked_list(value)) {
        return result;
    }
    if (value >= FIRST_FLAG_GATED_VALUE && value <= LAST_FLAG_GATED_VALUE) {
        MapEntryCheck flag_check = check_map_entry_flag(value, stride);

        result.stride = flag_check.stride;
        if (flag_check.found != 0) {
            return result;
        }
        if (call_CheckKeyItem(GATING_KEY_ITEM) == 0) {
            return result;
        }
    }
    result.allowed = 1;
    return result;
}

/* Returns 1 if the current coordinate interaction may proceed, else 0.
 * For C callers, which have no use for the record stride. */
u32 coord_interaction_allowed(void) {
    return check_coord_interaction(0).allowed;
}

/* ow_checkCoordInteractionAllowed_80357AE(r10 = toolkit) -> r0 0 or 1, flags set from r0 */
Next ow_checkCoordInteractionAllowed_80357AE(void) {
    CoordInteractionCheck check = check_coord_interaction(R2);
    R0 = check.allowed;
    R2 = check.stride;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
