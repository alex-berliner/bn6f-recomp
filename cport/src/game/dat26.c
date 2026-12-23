/*
 * dat26.c: readable functions of bn6f dat26.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_8092E44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_minigame_flag_word(void);
/* generated wrapper: sub_8143F72 calls its typed function get_minigame_flag_word directly (C values, no guest registers) */
static inline u32 call_sub_8143F72(void) {
    return get_minigame_flag_word();
}

void set_struct2001010_enable(u32 enable);
/* generated wrapper: e_setFieldC calls its typed function set_struct2001010_enable directly (C values, no guest registers) */
static inline void call_e_setFieldC(u32 enable) {
    set_struct2001010_enable(enable);
}

#define STEP_PHASE_OFFSET 0xA   /* object byte: phase of this step */
#define STEP_COUNT_OFFSET 0xB   /* object byte: number of passes done */

enum {
    PHASE_DRAINING = 0x80,
    PHASE_DRAIN_DONE = 0x81,
    DRAIN_THRESHOLD = 0x96,
    DRAIN_PASSES = 3
};

/* While in the draining phase, pass whatever sub_8143F72 reports above the
 * threshold to e_setFieldC, for up to three passes. If nothing is above the
 * threshold, pass 0 and finish at once.
 * Returns 0 on the call that finishes the phase, otherwise 1. */
static u32 update_drain_phase(Rec_update_drain_phase_object *object) {
    if (object->unk_0A != PHASE_DRAINING)
        return 1;

    s32 value = call_sub_8143F72();
    if (value > DRAIN_THRESHOLD) {
        call_e_setFieldC(value - DRAIN_THRESHOLD);

        u32 passes = object->unk_0B + 1;
        object->unk_0B = passes;
        if (passes != DRAIN_PASSES)
            return 1;
    } else {
        call_e_setFieldC(0);
    }

    object->unk_0A = PHASE_DRAIN_DONE;
    return 0;
}

/* sub_8092E44(r5 = object) -> r0, flags */
Next sub_8092E44(void) {
    R0 = update_drain_phase(G(Rec_update_drain_phase_object, R5));
    SET_FLAGS_ADD(R0, 0);   /* mov r0, r4 clears C and V */
    SET_FLAGS_NZ(R0);       /* tst r0, r0 */
    RETURN_TO_CALLER();
}

/* ── ow_player_dispatchStateHandler_8092E78 ── */
/* register form: the handler is reached through a code address, takes r7 as an implicit
 * argument, and may change r4-r7 and lr, which this function must hand back unchanged
 * (the original's push/pop). */
static u32 call_player_state_handler(u32 handler, u32 table, u32 workspace) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    u32 savedLR = LR;

    R0 = handler;
    R1 = table;
    R7 = workspace;
    GUEST_CALL_ADDR(handler);

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    LR = savedLR;
    return R0;
}

/* Run the overworld player's current state handler and return its result.
 * The first byte of the player state data is the state, already scaled to a
 * byte offset into the handler table. Handlers get the area at +0x70 in r7. */
static u32 run_player_state(u8 *playerState) {
    u32 stateOffset = *playerState;
    u32 handler = off_8092E90[stateOffset / sizeof(*off_8092E90)];

    return call_player_state_handler(handler, A_off_8092E90, (u32)(uintptr_t)playerState + 0x70);
}

/* ow_player_dispatchStateHandler_8092E78(r5 = player state data) -> N/Z of the state handler's result */
Next ow_player_dispatchStateHandler_8092E78(void) {
    u32 result = run_player_state(G(u8, R5));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── sub_8092EC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; u32 *r7; } call_sub_8143DEA_result;
/* register form: generated wrapper: ow_groundmanMinigameGetFacingGridCell_8143DEA has no typed C interface yet */
static inline call_sub_8143DEA_result call_sub_8143DEA(void) {
    GUEST_CALL(ow_groundmanMinigameGetFacingGridCell_8143DEA);
    return (call_sub_8143DEA_result){ R0, R5, G(u32, R7) };
}

typedef struct { u32 r0, r1; } call_ReadOWPlayerObjectCoords_result;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result call_ReadOWPlayerObjectCoords(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result){ R0, R1 };
}

typedef struct { u32 r0, r2, r5, r7; } call_groundmanMinigameGetPlayerGridIndex_result;
/* register form: generated wrapper: groundmanMinigameGetPlayerGridIndex has no typed C interface yet */
static inline call_groundmanMinigameGetPlayerGridIndex_result call_groundmanMinigameGetPlayerGridIndex(void) {
    GUEST_CALL(groundmanMinigameGetPlayerGridIndex);
    return (call_groundmanMinigameGetPlayerGridIndex_result){ R0, R2, R5, R7 };
}

typedef struct { u32 r0, r1, r4, r5, r6, r7; } call_ConvertGroundmanMinigameGridCoordsToMapCoords_result;
/* register form: generated wrapper: ConvertGroundmanMinigameGridCoordsToMapCoords has no typed C interface yet */
static inline call_ConvertGroundmanMinigameGridCoordsToMapCoords_result call_ConvertGroundmanMinigameGridCoordsToMapCoords(u32 r0) {
    R0 = r0;
    GUEST_CALL(ConvertGroundmanMinigameGridCoordsToMapCoords);
    return (call_ConvertGroundmanMinigameGridCoordsToMapCoords_result){ R0, R1, R4, R5, R6, R7 };
}

typedef struct { u32 r5; bool c, v; } call_sub_809323A_result;
/* register form: generated wrapper: sub_809323A has no typed C interface yet */
static inline call_sub_809323A_result call_sub_809323A(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_809323A);
    return (call_sub_809323A_result){ R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2; } call_calcAngle_800117C_result;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result call_calcAngle_800117C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result){ R0, R2 };
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

typedef struct { u32 r1, r2, r3; u8 *r5; u32 r10; bool c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, G(u8, R5), R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Groundman minigame: act on the grid panel the overworld player is on.
 * - calls sub_809323A with the panel's map position and the player's position
 * - turns the player according to the angle between the two, using a fixed animation
 * - plays the select sound and moves the minigame object to state 4
 * Always returns 1. */
static u32 groundman_minigame_act_on_player_panel(void) {
    enum {
        EFFECT_PARAM = 0x10,
        NEXT_STATE = 4,
        FIXED_ANIM_BASE = 8
    };

    /* ow_groundmanMinigameGetFacingGridCell_8143DEA supplies a value and the word it is to be stored in */
    call_sub_8143DEA_result setup = call_sub_8143DEA();
    *setup.r7 = setup.r0;

    call_ReadOWPlayerObjectCoords_result player = call_ReadOWPlayerObjectCoords();
    call_groundmanMinigameGetPlayerGridIndex_result grid =
        call_groundmanMinigameGetPlayerGridIndex();
    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result panel =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords(grid.r0);
    call_sub_809323A(panel.r0, panel.r1, player.r0, player.r1,
                     EFFECT_PARAM, panel.r5, panel.r7);

    /* Read the positions again to work out which way the player should face */
    player = call_ReadOWPlayerObjectCoords();
    grid = call_groundmanMinigameGetPlayerGridIndex();
    panel = call_ConvertGroundmanMinigameGridCoordsToMapCoords(grid.r0);

    u32 dx = panel.r0 - player.r0;
    u32 dy = player.r1 - panel.r1;
    call_calcAngle_800117C_result angle = call_calcAngle_800117C(dx, dy);

    /* Round the angle to one of 16 steps, then reduce it to one of 8 facings */
    u32 step = ((angle.r0 + 0x10) >> 4) & 0xF;
    u32 facing = ((step >> 1) - 1) & 7;
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(FIXED_ANIM_BASE + facing);

    call_PlaySoundEffect_result sound = call_PlaySoundEffect(SOUND_MENU_SELECT, angle.r2);
    *sound.r5 = NEXT_STATE;

    return 1;
}

/* sub_8092EC4() -> r0 = 1 (r1-r3 are left as the last callees set them; r4-r7 are preserved) */
Next sub_8092EC4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = groundman_minigame_act_on_player_panel();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8092F1E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7; } call_sub_8093258_result;
/* register form: generated wrapper: sub_8093258 has no typed C interface yet */
static inline call_sub_8093258_result call_sub_8093258(u32 r7) {
    R7 = r7;
    GUEST_CALL(sub_8093258);
    return (call_sub_8093258_result){ R1, R2, R3, R5, R7 };
}

CountdownStep_e_countdownExpired tick_countdown_e_countdownExpired(u16 *timer_addr);
/* generated wrapper: e_countdownExpired calls its typed function tick_countdown_e_countdownExpired directly (C values, no guest registers) */
static inline bool call_e_countdownExpired(CutsceneState *r5) {
    CountdownStep_e_countdownExpired result = tick_countdown_e_countdownExpired(G(u16, (u32)(uintptr_t)r5 + 0x18));
    return result.result == 0;
}

typedef struct { u32 r0, r2, r5; u32 *r7; } call_groundmanMinigameGetPlayerGridIndex_result_sub_8092F1E;
/* register form: generated wrapper: groundmanMinigameGetPlayerGridIndex has no typed C interface yet */
static inline call_groundmanMinigameGetPlayerGridIndex_result_sub_8092F1E call_groundmanMinigameGetPlayerGridIndex_sub_8092F1E(void) {
    GUEST_CALL(groundmanMinigameGetPlayerGridIndex);
    return (call_groundmanMinigameGetPlayerGridIndex_result_sub_8092F1E){ R0, R2, R5, G(u32, R7) };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; } call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8092F1E;
/* register form: generated wrapper: ConvertGroundmanMinigameGridCoordsToMapCoords has no typed C interface yet */
static inline call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8092F1E call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_8092F1E(u32 r0) {
    R0 = r0;
    GUEST_CALL(ConvertGroundmanMinigameGridCoordsToMapCoords);
    return (call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8092F1E){ R0, R1, R2, R4, R5, R6, R7 };
}

/* register form: generated wrapper: owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 has no typed C interface yet */
static inline void call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_sub_8092F1E(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4);
}

typedef struct { u32 r0, r2; u8 *r5; } call_groundmanMinigameGridDirBetween_result;
/* register form: generated wrapper: groundmanMinigameGridDirBetween has no typed C interface yet */
static inline call_groundmanMinigameGridDirBetween_result call_groundmanMinigameGridDirBetween(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(groundmanMinigameGridDirBetween);
    return (call_groundmanMinigameGridDirBetween_result){ R0, R2, G(u8, R5) };
}

typedef struct { u32 r3; } call_SetOWPlayerFacingDirection_result_sub_8092F1E;
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline call_SetOWPlayerFacingDirection_result_sub_8092F1E call_SetOWPlayerFacingDirection(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return (call_SetOWPlayerFacingDirection_result_sub_8092F1E){ R3 };
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_sub_8092F1E(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_8092F1E(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

/* Turn the overworld player toward the groundman minigame's goal cell and play the matching
 * facing animation. Does nothing while the countdown is still running. The byte at state_addr
 * is set to 8 once the player has been moved. */
static void face_player_toward_goal(CutsceneState *state_addr, u32 goal_addr) {
    /* Advances the countdown; the callee also moves r5 and r7, so track its outputs. */
    call_sub_8093258_result step = call_sub_8093258(goal_addr);
    state_addr = G(CutsceneState, step.r5);
    goal_addr = step.r7;

    /* Z set means the countdown has not expired yet: skip the whole move. */
    if (call_e_countdownExpired(state_addr))
        return;

    /* Place the player on the map at the cell they are standing on. */
    call_groundmanMinigameGetPlayerGridIndex_result_sub_8092F1E grid_before = call_groundmanMinigameGetPlayerGridIndex_sub_8092F1E();
    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8092F1E map_pos =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_8092F1E(grid_before.r0);
    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_sub_8092F1E(map_pos.r0, map_pos.r1, map_pos.r2);

    /* Work out which way to face: from the player's cell toward the goal cell stored at goal_addr. */
    call_groundmanMinigameGetPlayerGridIndex_result_sub_8092F1E grid_after = call_groundmanMinigameGetPlayerGridIndex_sub_8092F1E();
    u32 goal_cell = *grid_after.r7;
    call_groundmanMinigameGridDirBetween_result dir =
        call_groundmanMinigameGridDirBetween(grid_after.r0, goal_cell);
    call_SetOWPlayerFacingDirection(dir.r0);

    /* Look up the animation ID for the current facing direction and play it. */
    u32 facing = call_GetOWPlayerFacingDirection_sub_8092F1E();
    u32 anim_id = byte_8092F5C[facing];
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_8092F1E(anim_id);

    *dir.r5 = 8;
}

/* sub_8092F1E(r5 = state addr, r7 = goal addr) -> r0 = 1 */
Next sub_8092F1E(void) {
    u32 entry_r5 = R5;
    u32 entry_r7 = R7;
    face_player_toward_goal(G(CutsceneState, R5), R7);
    R5 = entry_r5;   /* the original pops r5 and r7 back to their entry values */
    R7 = entry_r7;
    R0 = 1;          /* both paths return 1 */
    RETURN_TO_CALLER();
}

/* ── sub_8092F64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_state_fields(void);
/* generated wrapper: e_resetStateFields calls its typed function reset_state_fields directly (C values, no guest registers) */
static inline void call_e_resetStateFields(void) {
    reset_state_fields();
}

typedef struct { u32 r1, r2; CutsceneState *r5; } call_sub_8093212_result;
/* register form: generated wrapper: battle_initAIChipQueueSlots_8093212 has no typed C interface yet */
static inline call_sub_8093212_result call_sub_8093212(void) {
    GUEST_CALL(battle_initAIChipQueueSlots_8093212);
    return (call_sub_8093212_result){ R1, R2, G(CutsceneState, R5) };
}

/* Offset 0 of the state block that battle_initAIChipQueueSlots_8093212 leaves in r5 holds the current state number. */
enum { NEXT_STATE_sub_8092F64 = 0x0C };

/* Reset the state fields, then move the state block selected by battle_initAIChipQueueSlots_8093212 to state 0x0C.
 * Always returns 1. r1 and r2 stay as battle_initAIChipQueueSlots_8093212 leaves them. */
static u32 reset_and_enter_state_0c(void) {
    call_e_resetStateFields();
    u32 state_block = (u32)(uintptr_t)call_sub_8093212().r5;

    ST8(state_block, NEXT_STATE_sub_8092F64);
    return 1;
}

/* sub_8092F64() -> r0 = 1, r1/r2 from battle_initAIChipQueueSlots_8093212; r5 is preserved */
Next sub_8092F64(void) {
    u32 caller_r5 = R5;   /* the callees repoint r5 */
    R0 = reset_and_enter_state_0c();
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── sub_8092F76 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7; } call_battle_clearGroundmanMinigameEntries3and4_result;
/* register form: generated wrapper: battle_clearGroundmanMinigameEntries3and4 has no typed C interface yet */
static inline call_battle_clearGroundmanMinigameEntries3and4_result call_battle_clearGroundmanMinigameEntries3and4(void) {
    GUEST_CALL(battle_clearGroundmanMinigameEntries3and4);
    return (call_battle_clearGroundmanMinigameEntries3and4_result){ R1, R2, R3, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_8092F76;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8092F76 call_PlaySoundEffect_sub_8092F76(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8092F76){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 setMinigameCountdown(Rec_handle_confirm_cancel_input_state *state, u32 value);
/* generated wrapper: sub_80931FA calls its typed function setMinigameCountdown directly (C values, no guest registers) */
static inline void call_sub_80931FA_sub_8092F76(u32 value, Rec_handle_confirm_cancel_input_state *state) {
    setMinigameCountdown(state, value);
}

typedef struct { u32 r1, r2, r3, r10; } call_e_bounceValue_result;
/* register form: generated wrapper: e_bounceValue has no typed C interface yet */
static inline call_e_bounceValue_result call_e_bounceValue(u32 r2) {
    R2 = r2;
    GUEST_CALL(e_bounceValue);
    return (call_e_bounceValue_result){ R1, R2, R3, R10 };
}

/* Joypad access: toolkit +4 is the joypad pointer, joypad +2 the newly pressed buttons */
#define TOOLKIT_JOYPAD_PTR_OFFSET 4
#define JOYPAD_PRESSED_OFFSET     2
#define PRESSED_A                 0x0001
#define PRESSED_B                 0x0002

#define SOUND_CONFIRM_CHOICE      0x182

/* Handle A/B input on this screen: B backs out, A confirms, otherwise keep bouncing.
 * `state` points to the screen's state byte. Always returns 1. */
static u32 handle_confirm_cancel_input(u32 r2, Rec_handle_confirm_cancel_input_state *state) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->Pressed;

    if (pressed & PRESSED_B) {
        /* the clear routine hands back new r2 and r5 values, which the following calls use */
        call_battle_clearGroundmanMinigameEntries3and4_result cleared =
            call_battle_clearGroundmanMinigameEntries3and4();
        call_PlaySoundEffect_sub_8092F76(SOUND_EXIT_SUBMENU, cleared.r2);
        call_sub_80931FA_sub_8092F76(0xA, G(Rec_handle_confirm_cancel_input_state, cleared.r5));
        ST8(cleared.r5, 0x10);
    } else if (pressed & PRESSED_A) {
        call_sub_80931FA_sub_8092F76(0x1E, state);
        call_PlaySoundEffect_sub_8092F76(SOUND_CONFIRM_CHOICE, r2);
        state->unk_00 = 0x14;
    } else {
        call_e_bounceValue(r2);
    }
    return 1;
}

/* sub_8092F76(r2, r5 = state byte pointer) -> r0 = 1; r1-r3 as left by the callees */
Next sub_8092F76(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = handle_confirm_cancel_input(R2, G(Rec_handle_confirm_cancel_input_state, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8092FBE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_e_countdownExpired_result_sub_8092FBE;
/* register form: generated wrapper: e_countdownExpired has no typed C interface yet */
static inline call_e_countdownExpired_result_sub_8092FBE call_e_countdownExpired_sub_8092FBE(u32 r5) {
    R5 = r5;
    GUEST_CALL(e_countdownExpired);
    return (call_e_countdownExpired_result_sub_8092FBE){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Returns 1 when e_countdownExpired sets Z (the original's beq path).
 * Otherwise marks the object's byte at +8 as 1 and returns 0.
 * The C and V flags are left as e_countdownExpired set them. */
static u32 try_mark_countdown(Rec_handle_confirm_cancel_input_state *object) {
    call_e_countdownExpired_result_sub_8092FBE countdown = call_e_countdownExpired_sub_8092FBE((u32)(uintptr_t)object);
    if (countdown.z)
        return 1;
    object->unk_08 = 1;     /* byte flag at +8 of the object */
    return 0;
}

/* sub_8092FBE(r5 = object) -> r0 = 1 if the countdown check hit the Z path, else 0 */
Next sub_8092FBE(void) {
    R0 = try_mark_countdown(G(Rec_handle_confirm_cancel_input_state, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8092FD2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_e_countdownExpired_result_sub_8092FD2;
/* register form: generated wrapper: e_countdownExpired has no typed C interface yet */
static inline call_e_countdownExpired_result_sub_8092FD2 call_e_countdownExpired_sub_8092FD2(u32 r5) {
    R5 = r5;
    GUEST_CALL(e_countdownExpired);
    return (call_e_countdownExpired_result_sub_8092FD2){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5; u32 *r7; } call_battle_clearGroundmanMinigameEntries3and4_result_sub_8092FD2;
/* register form: generated wrapper: battle_clearGroundmanMinigameEntries3and4 has no typed C interface yet */
static inline call_battle_clearGroundmanMinigameEntries3and4_result_sub_8092FD2 call_battle_clearGroundmanMinigameEntries3and4_sub_8092FD2(void) {
    GUEST_CALL(battle_clearGroundmanMinigameEntries3and4);
    return (call_battle_clearGroundmanMinigameEntries3and4_result_sub_8092FD2){ R2, R3, R5, G(u32, R7) };
}

typedef struct { u32 r0, r1, r4, r5, r6, r7; } call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8092FD2;
/* register form: generated wrapper: ConvertGroundmanMinigameGridCoordsToMapCoords has no typed C interface yet */
static inline call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8092FD2 call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_8092FD2(u32 r0) {
    R0 = r0;
    GUEST_CALL(ConvertGroundmanMinigameGridCoordsToMapCoords);
    return (call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8092FD2){ R0, R1, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r5, r7; } call_groundmanMinigameGetPlayerGridIndex_result_sub_8092FD2;
/* register form: generated wrapper: groundmanMinigameGetPlayerGridIndex has no typed C interface yet */
static inline call_groundmanMinigameGetPlayerGridIndex_result_sub_8092FD2 call_groundmanMinigameGetPlayerGridIndex_sub_8092FD2(void) {
    GUEST_CALL(groundmanMinigameGetPlayerGridIndex);
    return (call_groundmanMinigameGetPlayerGridIndex_result_sub_8092FD2){ R0, R2, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_sub_809323A_result_sub_8092FD2;
/* register form: generated wrapper: sub_809323A has no typed C interface yet */
static inline call_sub_809323A_result_sub_8092FD2 call_sub_809323A_sub_8092FD2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_809323A);
    return (call_sub_809323A_result_sub_8092FD2){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: sub_80931FA has no typed C interface yet */
static inline void call_sub_80931FA_sub_8092FD2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_80931FA);
}

typedef struct { u32 r1, r2, r3; Rec_sub_8144010_result_r5 *r5; } call_sub_8144010_result;
/* register form: generated wrapper: sub_8144010 has no typed C interface yet */
static inline call_sub_8144010_result call_sub_8144010(void) {
    GUEST_CALL(sub_8144010);
    return (call_sub_8144010_result){ R1, R2, R3, G(Rec_sub_8144010_result_r5, R5) };
}

typedef struct { u32 r1, r2, r3; u8 *r5; u32 r10; bool c, v; } call_PlaySoundEffect_result_sub_8092FD2;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8092FD2 call_PlaySoundEffect_sub_8092FD2(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8092FD2){ R1, R2, R3, G(u8, R5), R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the routine: r0 is its return value. r4-r7 are the caller's values, which the
 * original restores from its frame on return. */
typedef struct {
    u32 r0;
    u32 r4, r5, r6, r7;
} GroundmanRoutineResult;

/* Shared exit (loc_809300E): the routine reports success with 1. */
static u32 groundman_done(void) {
    return 1;
}

/* Body of sub_8092FD2. Does nothing once the countdown has expired. Otherwise it clears
 * the minigame entries and updates the grid and map positions. */
static GroundmanRoutineResult groundman_update(u32 r4, u32 r5, u32 r6, u32 r7) {
    GroundmanRoutineResult result;
    result.r4 = r4;
    result.r5 = r5;
    result.r6 = r6;
    result.r7 = r7;

    call_e_countdownExpired_result_sub_8092FD2 countdown = call_e_countdownExpired_sub_8092FD2(r5);
    if (!countdown.z) {
        call_battle_clearGroundmanMinigameEntries3and4_result_sub_8092FD2 cleared =
            call_battle_clearGroundmanMinigameEntries3and4_sub_8092FD2();

        call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8092FD2 storedMap =
            call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_8092FD2(*cleared.r7);

        call_groundmanMinigameGetPlayerGridIndex_result_sub_8092FD2 playerIndex =
            call_groundmanMinigameGetPlayerGridIndex_sub_8092FD2();
        call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8092FD2 playerMap =
            call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_8092FD2(playerIndex.r0);

        call_sub_809323A_result_sub_8092FD2 placed = call_sub_809323A_sub_8092FD2(
            playerMap.r0, playerMap.r1,
            storedMap.r0, storedMap.r1,
            0x40,
            playerMap.r5, playerMap.r7);

        call_sub_80931FA_sub_8092FD2(8, placed.r5);

        call_sub_8144010_result menu = call_sub_8144010();
        menu.r5->unk_09 = menu.r1;

        call_PlaySoundEffect_result_sub_8092FD2 sound = call_PlaySoundEffect_sub_8092FD2(0xC1 + 0xFF, menu.r2);
        *sound.r5 = 0x18;
    }

    result.r0 = groundman_done();
    return result;
}

/* sub_8092FD2: entered with its frame pushed by the head, so the exit restores r4-r7 from
 * the caller's values. */
Next sub_8092FD2(void) {
    GroundmanRoutineResult result = groundman_update(R4, R5, R6, R7);
    R0 = result.r0;
    R4 = result.r4;
    R5 = result.r5;
    R6 = result.r6;
    R7 = result.r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* loc_809300E: the frame is already on the guest stack. Pop r4-r7 and return to lr. */
Next loc_809300E(void) {
    R0 = groundman_done();
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(0xF0);
}

/* ── sub_8093012 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7; } call_sub_8093258_result_sub_8093012;
/* register form: generated wrapper: sub_8093258 has no typed C interface yet */
static inline call_sub_8093258_result_sub_8093012 call_sub_8093258_sub_8093012(u32 r7) {
    R7 = r7;
    GUEST_CALL(sub_8093258);
    return (call_sub_8093258_result_sub_8093012){ R1, R2, R3, R5, R7 };
}

CountdownStep_e_countdownExpired tick_countdown_e_countdownExpired(u16 *timer_addr);
/* generated wrapper: e_countdownExpired calls its typed function tick_countdown_e_countdownExpired directly (C values, no guest registers) */
static inline bool call_e_countdownExpired_sub_8093012(u32 r5) {
    CountdownStep_e_countdownExpired result = tick_countdown_e_countdownExpired(G(u16, r5 + 0x18));
    return result.result == 0;
}

/* sub_8093012: if the countdown has not expired, write 0x1C to the byte at the
 * pointer that sub_8093258 leaves in r5. The pointer is the post-call r5, which
 * the original passes to e_countdownExpired and then stores through. */
static void mark_countdown_if_running(u32 r7_value) {
    u32 slot = call_sub_8093258_sub_8093012(r7_value).r5;
    if (!call_e_countdownExpired_sub_8093012(slot))
        ST8(slot, 0x1C);
}

/* sub_8093012: r0 = 1 on return, always. */
Next sub_8093012(void) {
    mark_countdown_if_running(R7);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── sub_8093026 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CountdownStep_e_countdownExpired tick_countdown_e_countdownExpired(u16 *timer_addr);
/* generated wrapper: e_countdownExpired calls its typed function tick_countdown_e_countdownExpired directly (C values, no guest registers) */
static inline bool call_e_countdownExpired_sub_8093026(Rec_handle_confirm_cancel_input_state *r5) {
    CountdownStep_e_countdownExpired result = tick_countdown_e_countdownExpired(G(u16, (u32)(uintptr_t)r5 + 0x18));
    return result.result == 0;
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_sub_8093026(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_8093026(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

u32 setMinigameCountdown(Rec_handle_confirm_cancel_input_state *state, u32 value);
/* generated wrapper: sub_80931FA calls its typed function setMinigameCountdown directly (C values, no guest registers) */
static inline void call_sub_80931FA_sub_8093026(u32 value, Rec_handle_confirm_cancel_input_state *state) {
    setMinigameCountdown(state, value);
}

/* Start the facing-dependent overworld player animation.
 * Does nothing (beyond returning 1) if the countdown has expired. Otherwise it
 * picks the animation ID from the facing-indexed table, sets the timer to 0x3C,
 * and marks the state byte at state_addr as active (0x20). The original falls
 * through to "return 1" on both paths. */
#define OW_ANIM_TIMER_FRAMES 0x3C
#define OW_STATE_ACTIVE      0x20

static u32 start_facing_animation(Rec_handle_confirm_cancel_input_state *state_addr) {
    if (!call_e_countdownExpired_sub_8093026(state_addr)) {
        u32 facing = call_GetOWPlayerFacingDirection_sub_8093026();
        u32 anim_id = byte_809304C[facing];
        call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_8093026(anim_id);
        call_sub_80931FA_sub_8093026(OW_ANIM_TIMER_FRAMES, state_addr);
        state_addr->unk_00 = OW_STATE_ACTIVE;
    }
    return 1;
}

/* sub_8093026(r5 = state address) -> r0 = 1 */
Next sub_8093026(void) {
    R0 = start_facing_animation(G(Rec_handle_confirm_cancel_input_state, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8093054 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CountdownStep_e_countdownExpired tick_countdown_e_countdownExpired(u16 *timer_addr);
/* generated wrapper: e_countdownExpired calls its typed function tick_countdown_e_countdownExpired directly (C values, no guest registers) */
static inline bool call_e_countdownExpired_sub_8093054(CutsceneState *r5) {
    CountdownStep_e_countdownExpired result = tick_countdown_e_countdownExpired(G(u16, (u32)(uintptr_t)r5 + 0x18));
    return result.result == 0;
}

typedef struct { u32 r1, r2, r5, r7; } call_sub_8093074_result;
/* register form: generated wrapper: sub_8093074 has no typed C interface yet */
static inline call_sub_8093074_result call_sub_8093074(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_8093074);
    return (call_sub_8093074_result){ R1, R2, R5, R7 };
}

typedef struct { u32 r3; } call_owPlayer_disableWallCollision_809e254_result;
/* register form: generated wrapper: owPlayer_disableWallCollision_809e254 has no typed C interface yet */
static inline call_owPlayer_disableWallCollision_809e254_result call_owPlayer_disableWallCollision_809e254(void) {
    GUEST_CALL(owPlayer_disableWallCollision_809e254);
    return (call_owPlayer_disableWallCollision_809e254_result){ R3 };
}

typedef struct { u32 r1, r2, r3; u8 *r5; u32 r10; bool c, v; } call_PlaySoundEffect_result_sub_8093054;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8093054 call_PlaySoundEffect_sub_8093054(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8093054){ R1, R2, R3, G(u8, R5), R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SOUND_8093054 (0xC8 + 0xFF)   /* sound effect 0x1C7 */
#define NEXT_STATE_8093054 0x24       /* value written to the state byte at r5 */

/* Once the countdown check passes (Z clear): run sub_8093074, turn off the overworld
 * player's wall collision, play a sound and advance the state byte. Always returns 1. */
static u32 advance_state_after_countdown(CutsceneState *state, u32 r7) {
    if (!call_e_countdownExpired_sub_8093054(state)) {
        call_sub_8093074_result step = call_sub_8093074((u32)(uintptr_t)state, r7);
        call_owPlayer_disableWallCollision_809e254();
        /* The state pointer used for the store is r5 as left by the calls. */
        call_PlaySoundEffect_result_sub_8093054 sound = call_PlaySoundEffect_sub_8093054(SOUND_8093054, step.r2);
        *sound.r5 = NEXT_STATE_8093054;
    }
    return 1;
}

/* sub_8093054(r5 = state pointer, r7) -> r0 = 1; r1-r3 and r10 are as the callees leave them */
Next sub_8093054(void) {
    CutsceneState *entry_r5 = G(CutsceneState, R5);
    u32 entry_r7 = R7;
    R0 = advance_state_after_countdown(entry_r5, entry_r7);
    R5 = (u32)(uintptr_t)entry_r5;   /* sub_8093074 may change r5/r7; the original restores both */
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8093074 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 packedTile, gridOffset, object, destination;
} call_groundmanMinigameGetPlayerGridIndex_result_sub_8093074;

/* register form: generated wrapper: groundmanMinigameGetPlayerGridIndex has no typed C interface yet */
static inline call_groundmanMinigameGetPlayerGridIndex_result_sub_8093074 call_groundmanMinigameGetPlayerGridIndex_sub_8093074(void) {
    GUEST_CALL(groundmanMinigameGetPlayerGridIndex);
    return (call_groundmanMinigameGetPlayerGridIndex_result_sub_8093074){ R0, R2, R5, R7 };
}

typedef struct {
    u32 mapX, mapY, gridOffset, object, gridBase, destination;
} call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8093074;

/* register form: generated wrapper: ConvertGroundmanMinigameGridCoordsToMapCoords has no typed C interface yet */
static inline call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8093074 call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_8093074(u32 r0) {
    R0 = r0;
    GUEST_CALL(ConvertGroundmanMinigameGridCoordsToMapCoords);
    return (call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8093074){ R0, R1, R4, R5, R6, R7 };
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

typedef struct {
    u32 packedTile, stepCount, tileDelta, object, gridBase, destination;
} call_grid_stepPackedTileCoordsInDirection_result;

/* register form: generated wrapper: grid_stepPackedTileCoordsInDirection has no typed C interface yet */
static inline call_grid_stepPackedTileCoordsInDirection_result call_grid_stepPackedTileCoordsInDirection(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(grid_stepPackedTileCoordsInDirection);
    return (call_grid_stepPackedTileCoordsInDirection_result){ R0, R2, R4, R5, R6, R7 };
}

typedef struct {
    u32 motionY, motionDelta;
    bool carry, overflow;
} call_sub_809323A_result_sub_8093074;

/* register form: generated wrapper: sub_809323A has no typed C interface yet */
static inline call_sub_809323A_result_sub_8093074 call_sub_809323A_sub_8093074(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_809323A);
    return (call_sub_809323A_result_sub_8093074){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum { GROUNDMAN_STEP_DURATION_FRAMES = 10 };

/* Record the tile ahead and start moving toward its center. */
static void groundman_start_motion_to_tile_ahead(u32 *destinationTile) {
    u32 currentTile = call_groundmanMinigameGetPlayerGridIndex_sub_8093074().packedTile;
    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8093074 playerPos =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_8093074(currentTile);

    u32 playerTile = call_groundmanMinigameGetPlayerGridIndex_sub_8093074().packedTile;
    u32 facing = call_GetOWPlayerFacingDirection();
    call_grid_stepPackedTileCoordsInDirection_result ahead =
        call_grid_stepPackedTileCoordsInDirection(playerTile, facing, 1);

    *destinationTile = ahead.packedTile;

    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8093074 targetPos =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_8093074(ahead.packedTile);

    call_sub_809323A_sub_8093074(targetPos.mapX, targetPos.mapY,
                                  playerPos.mapX, playerPos.mapY,
                                  GROUNDMAN_STEP_DURATION_FRAMES,
                                  targetPos.object, targetPos.destination);
}

/* Preserve the caller's context and leave the motion setup results in place. */
Next sub_8093074(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    groundman_start_motion_to_tile_ahead(G(u32, R7));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_80930A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7; } call_sub_8093258_result_sub_80930A4;
/* register form: generated wrapper: sub_8093258 has no typed C interface yet */
static inline call_sub_8093258_result_sub_80930A4 call_sub_8093258_sub_80930A4(u32 r7) {
    R7 = r7;
    GUEST_CALL(sub_8093258);
    return (call_sub_8093258_result_sub_80930A4){ R1, R2, R3, R5, R7 };
}

typedef struct { u32 r3, r5, r7; bool z, n; } call_sub_8143BB0_result;
/* register form: generated wrapper: sub_8143BB0 has no typed C interface yet */
static inline call_sub_8143BB0_result call_sub_8143BB0(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8143BB0);
    return (call_sub_8143BB0_result){ R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r3, r5, r7; bool z, n; } call_groundmanMinigameFindActiveEntry_result;
/* register form: generated wrapper: groundmanMinigameFindActiveEntry has no typed C interface yet */
static inline call_groundmanMinigameFindActiveEntry_result call_groundmanMinigameFindActiveEntry(u32 r0) {
    R0 = r0;
    GUEST_CALL(groundmanMinigameFindActiveEntry);
    return (call_groundmanMinigameFindActiveEntry_result){ R1, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r5, r6, r7; } call_groundmanMinigame_getEntryFlagPair_8143B5E_result;
/* register form: generated wrapper: groundmanMinigame_getEntryFlagPair_8143B5E has no typed C interface yet */
static inline call_groundmanMinigame_getEntryFlagPair_8143B5E_result call_groundmanMinigame_getEntryFlagPair_8143B5E(u32 r0) {
    R0 = r0;
    GUEST_CALL(groundmanMinigame_getEntryFlagPair_8143B5E);
    return (call_groundmanMinigame_getEntryFlagPair_8143B5E_result){ R0, R1, R5, R6, R7 };
}

typedef struct { u32 r1, r3; } call_SetEventFlag_result_sub_80930A4;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result_sub_80930A4 call_SetEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result_sub_80930A4){ R1, R3 };
}

typedef struct { bool z, n, c, v; } call_e_countdownExpired_result_sub_80930A4;
/* register form: generated wrapper: e_countdownExpired has no typed C interface yet */
static inline call_e_countdownExpired_result_sub_80930A4 call_e_countdownExpired_sub_80930A4(u32 r5) {
    R5 = r5;
    GUEST_CALL(e_countdownExpired);
    return (call_e_countdownExpired_result_sub_80930A4){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r5, r7; } call_sub_8093074_result_sub_80930A4;
/* register form: generated wrapper: sub_8093074 has no typed C interface yet */
static inline call_sub_8093074_result_sub_80930A4 call_sub_8093074_sub_80930A4(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_8093074);
    return (call_sub_8093074_result_sub_80930A4){ R1, R2, R5, R7 };
}

typedef struct { u32 r3; } call_owPlayer_disableWallCollision_809e254_result_sub_80930A4;
/* register form: generated wrapper: owPlayer_disableWallCollision_809e254 has no typed C interface yet */
static inline call_owPlayer_disableWallCollision_809e254_result_sub_80930A4 call_owPlayer_disableWallCollision_809e254_sub_80930A4(void) {
    GUEST_CALL(owPlayer_disableWallCollision_809e254);
    return (call_owPlayer_disableWallCollision_809e254_result_sub_80930A4){ R3 };
}

typedef struct { u32 r3; } call_owPlayer_enableWallCollision_809e248_result;
/* register form: generated wrapper: owPlayer_enableWallCollision_809e248 has no typed C interface yet */
static inline call_owPlayer_enableWallCollision_809e248_result call_owPlayer_enableWallCollision_809e248(void) {
    GUEST_CALL(owPlayer_enableWallCollision_809e248);
    return (call_owPlayer_enableWallCollision_809e248_result){ R3 };
}

typedef struct { u32 r0, r2, r5, r7; } call_groundmanMinigameGetPlayerGridIndex_result_sub_80930A4;
/* register form: generated wrapper: groundmanMinigameGetPlayerGridIndex has no typed C interface yet */
static inline call_groundmanMinigameGetPlayerGridIndex_result_sub_80930A4 call_groundmanMinigameGetPlayerGridIndex_sub_80930A4(void) {
    GUEST_CALL(groundmanMinigameGetPlayerGridIndex);
    return (call_groundmanMinigameGetPlayerGridIndex_result_sub_80930A4){ R0, R2, R5, R7 };
}

typedef struct { u32 r0, r1, r4, r5, r6, r7; } call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_80930A4;
/* register form: generated wrapper: ConvertGroundmanMinigameGridCoordsToMapCoords has no typed C interface yet */
static inline call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_80930A4 call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_80930A4(u32 r0) {
    R0 = r0;
    GUEST_CALL(ConvertGroundmanMinigameGridCoordsToMapCoords);
    return (call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_80930A4){ R0, R1, R4, R5, R6, R7 };
}

/* register form: generated wrapper: GetOWPlayerFacingDirection has no typed C interface yet */
static inline u32 call_GetOWPlayerFacingDirection_sub_80930A4(void) {
    GUEST_CALL(GetOWPlayerFacingDirection);
    return R0;
}

typedef struct { u32 r0, r2, r4, r5, r6, r7; } call_grid_stepPackedTileCoordsInDirection_result_sub_80930A4;
/* register form: generated wrapper: grid_stepPackedTileCoordsInDirection has no typed C interface yet */
static inline call_grid_stepPackedTileCoordsInDirection_result_sub_80930A4 call_grid_stepPackedTileCoordsInDirection_sub_80930A4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(grid_stepPackedTileCoordsInDirection);
    return (call_grid_stepPackedTileCoordsInDirection_result_sub_80930A4){ R0, R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_sub_809323A_result_sub_80930A4;
/* register form: generated wrapper: sub_809323A has no typed C interface yet */
static inline call_sub_809323A_result_sub_80930A4 call_sub_809323A_sub_80930A4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_809323A);
    return (call_sub_809323A_result_sub_80930A4){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: sub_80931FA has no typed C interface yet */
static inline u32 call_sub_80931FA_sub_80930A4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_80931FA);
    return R0;
}

typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result_sub_80930A4;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result_sub_80930A4 call_camera_initShakeEffect_80302a8_sub_80930A4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result_sub_80930A4){ R2 };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result_sub_80930A4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80930A4 call_PlaySoundEffect_sub_80930A4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80930A4){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool c, v; } call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result_sub_80930A4;
/* register form: generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c has no typed C interface yet */
static inline call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result_sub_80930A4 call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_80930A4(u32 r0) {
    R0 = r0;
    GUEST_CALL(owPlayer_setS200ace0_fixedAnimationSelect_809e13c);
    return (call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result_sub_80930A4){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the minigame state block (r5); names are inferred from how this routine uses them. */
#define MINIGAME_PHASE      0   /* u8: current phase of the minigame */
#define MINIGAME_ACTIVE     8   /* u8: cleared when this routine finishes */
#define MINIGAME_STEPS_LEFT 9   /* u8: moves remaining */

enum {
    PHASE_STEP_ONTO_TILE = 0x28,
    PHASE_OUT_OF_STEPS   = 0x2C,
};

/* register form: minigameCountdownExpired_80931FE has no generated wrapper */
static u32 minigame_countdown_value(void) {
    GUEST_CALL(minigameCountdownExpired_80931FE);
    return R0;
}

/* One update of the Groundman minigame while the player is being moved.
 * Returns 0 once the goal is reached and this state is finished, else 1. */
static u32 update_groundman_minigame_move(Rec_handle_confirm_cancel_input_state *state, Rec_offset_ow_player_coords_params *work) {
    call_sub_8093258_sub_80930A4((uintptr_t)work);

    if (minigame_countdown_value() == 5) {
        if (state->unk_09 == 0) {
            /* No moves left: shake the screen, play a sound and switch phase. */
            call_camera_initShakeEffect_80302a8_result_sub_80930A4 shake =
                call_camera_initShakeEffect_80302a8_sub_80930A4(2, 0x14);
            call_sub_80931FA_sub_80930A4(0x1E, (uintptr_t)state);
            call_PlaySoundEffect_sub_80930A4(0xC0, shake.r2);
            state->unk_00 = PHASE_OUT_OF_STEPS;
            return 1;
        }

        if (!call_sub_8143BB0(work->unk_00).z) {
            /* Finished: hold the facing animation and restore wall collision. */
            u32 facing = call_GetOWPlayerFacingDirection_sub_80930A4();
            call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_80930A4(facing);
            call_owPlayer_enableWallCollision_809e248();
            state->unk_08 = 0;
            return 0;
        }

        /* Standing on an active entry: set its pair of event flags. */
        call_groundmanMinigameFindActiveEntry_result entry =
            call_groundmanMinigameFindActiveEntry(work->unk_00);
        if (!entry.z) {
            call_groundmanMinigame_getEntryFlagPair_8143B5E_result flags =
                call_groundmanMinigame_getEntryFlagPair_8143B5E(entry.r1);
            call_SetEventFlag(flags.r0);
            call_SetEventFlag(flags.r1);
        }
    }

    if (call_e_countdownExpired_sub_80930A4((uintptr_t)state).z)
        return 1;

    s32 steps_left = state->unk_09 - 1;
    state->unk_09 = steps_left;

    if (steps_left > 0) {
        /* Wall collision stays off only while the player is on an active entry. */
        call_sub_8093074_sub_80930A4((uintptr_t)state, (uintptr_t)work);
        call_owPlayer_disableWallCollision_809e254_sub_80930A4();
        if (call_groundmanMinigameFindActiveEntry(work->unk_00).z)
            call_owPlayer_enableWallCollision_809e248();
        return 1;
    }

    /* Last move used: set up the step from the current tile to the one the player faces. */
    u32 here_index = call_groundmanMinigameGetPlayerGridIndex_sub_80930A4().r0;
    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_80930A4 here =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_80930A4(here_index);

    u32 player_index = call_groundmanMinigameGetPlayerGridIndex_sub_80930A4().r0;
    u32 facing = call_GetOWPlayerFacingDirection_sub_80930A4();
    u32 ahead_index = call_grid_stepPackedTileCoordsInDirection_sub_80930A4(player_index, facing, 1).r0;
    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_80930A4 ahead =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_80930A4(ahead_index);

    call_sub_809323A_sub_80930A4(ahead.r0, ahead.r1, here.r0, here.r1, 0x40, (uintptr_t)state, (uintptr_t)work);
    call_sub_80931FA_sub_80930A4(0x10, (uintptr_t)state);
    call_owPlayer_enableWallCollision_809e248();
    state->unk_00 = PHASE_STEP_ONTO_TILE;
    return 1;
}

/* sub_80930A4(r5 = minigame state, r7 = work pointer) -> r0 */
Next sub_80930A4(void) {
    u32 saved_r4 = R4;   /* the calls made along the way overwrite r4 */
    R0 = update_groundman_minigame_move(G(Rec_handle_confirm_cancel_input_state, R5), G(Rec_offset_ow_player_coords_params, R7));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sub_809316C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7; } call_sub_8093258_result_sub_809316C;
/* register form: generated wrapper: sub_8093258 has no typed C interface yet */
static inline call_sub_8093258_result_sub_809316C call_sub_8093258_sub_809316C(u32 r7) {
    R7 = r7;
    GUEST_CALL(sub_8093258);
    return (call_sub_8093258_result_sub_809316C){ R1, R2, R3, R5, R7 };
}

CountdownStep_e_countdownExpired tick_countdown_e_countdownExpired(u16 *timer_addr);
/* generated wrapper: e_countdownExpired calls its typed function tick_countdown_e_countdownExpired directly (C values, no guest registers) */
static inline bool call_e_countdownExpired_sub_809316C(u32 r5) {
    CountdownStep_e_countdownExpired result = tick_countdown_e_countdownExpired(G(u16, r5 + 0x18));
    return result.result == 0;
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_sub_809316C(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_809316C(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

typedef struct { u32 r3; } call_owPlayer_enableWallCollision_809e248_result_sub_809316C;
/* register form: generated wrapper: owPlayer_enableWallCollision_809e248 has no typed C interface yet */
static inline call_owPlayer_enableWallCollision_809e248_result_sub_809316C call_owPlayer_enableWallCollision_809e248_sub_809316C(void) {
    GUEST_CALL(owPlayer_enableWallCollision_809e248);
    return (call_owPlayer_enableWallCollision_809e248_result_sub_809316C){ R3 };
}

/* Runs one frame of the overworld player's countdown-driven freeze.
 * Returns 1 once the countdown has expired. Otherwise it fixes the facing
 * animation, disables wall collision, sets the state byte at +8 to 1, and returns 0.
 * arg is passed through to sub_8093258 as r7. */
static u32 owPlayer_countdownFreezeStep(u32 arg) {
    /* The callee returns r5 (the state pointer); later code uses that value. */
    call_sub_8093258_result_sub_809316C pre = call_sub_8093258_sub_809316C(arg);
    u32 anim_state = pre.r5;

    /* e_countdownExpired sets Z when the countdown has expired. */
    if (call_e_countdownExpired_sub_809316C(anim_state))
        return 1;

    u32 facing = call_GetOWPlayerFacingDirection_sub_809316C();
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_809316C(facing);
    call_owPlayer_enableWallCollision_809e248_sub_809316C();

    ST8(anim_state + 8, 1);
    return 0;
}

/* sub_809316C(r7 = arg) -> r0 (1 if the countdown expired, else 0) */
Next sub_809316C(void) {
    R0 = owPlayer_countdownFreezeStep(R7);
    RETURN_TO_CALLER();
}

/* ── sub_809319C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_e_countdownExpired_result_sub_809319C;
/* register form: generated wrapper: e_countdownExpired has no typed C interface yet */
static inline call_e_countdownExpired_result_sub_809319C call_e_countdownExpired_sub_809319C(u32 r5) {
    R5 = r5;
    GUEST_CALL(e_countdownExpired);
    return (call_e_countdownExpired_result_sub_809319C){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r4, r5, r6, r7; } call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_809319C;
/* register form: generated wrapper: ConvertGroundmanMinigameGridCoordsToMapCoords has no typed C interface yet */
static inline call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_809319C call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_809319C(u32 r0) {
    R0 = r0;
    GUEST_CALL(ConvertGroundmanMinigameGridCoordsToMapCoords);
    return (call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_809319C){ R0, R1, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r5, r7; } call_groundmanMinigameGetPlayerGridIndex_result_sub_809319C;
/* register form: generated wrapper: groundmanMinigameGetPlayerGridIndex has no typed C interface yet */
static inline call_groundmanMinigameGetPlayerGridIndex_result_sub_809319C call_groundmanMinigameGetPlayerGridIndex_sub_809319C(void) {
    GUEST_CALL(groundmanMinigameGetPlayerGridIndex);
    return (call_groundmanMinigameGetPlayerGridIndex_result_sub_809319C){ R0, R2, R5, R7 };
}

typedef struct { u32 r1, r2, r3; Rec_handle_confirm_cancel_input_state *r5; bool c, v; } call_sub_809323A_result_sub_809319C;
/* register form: generated wrapper: sub_809323A has no typed C interface yet */
static inline call_sub_809323A_result_sub_809319C call_sub_809323A_sub_809319C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_809323A);
    return (call_sub_809323A_result_sub_809319C){ R1, R2, R3, G(Rec_handle_confirm_cancel_input_state, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 setMinigameCountdown(Rec_handle_confirm_cancel_input_state *state, u32 value);
/* generated wrapper: sub_80931FA calls its typed function setMinigameCountdown directly (C values, no guest registers) */
static inline void call_sub_80931FA_sub_809319C(u32 value, Rec_handle_confirm_cancel_input_state *state) {
    setMinigameCountdown(state, value);
}

/* Groundman minigame, countdown check. Returns 1 on both paths (the original sets r0 = 1 last).
 * object_addr: value tested by e_countdownExpired (r5 on entry).
 * coords_addr: address of the grid coordinates word (r7 on entry). */
static u32 groundman_countdown_expired(u32 object_addr, u32 *coords_addr) {
    if (call_e_countdownExpired_sub_809319C(object_addr).z)
        return 1;

    /* Convert the coordinates at coords_addr, then the player's current grid cell. */
    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_809319C coords =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_809319C(*coords_addr);
    call_groundmanMinigameGetPlayerGridIndex_result_sub_809319C player =
        call_groundmanMinigameGetPlayerGridIndex_sub_809319C();
    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_809319C player_coords =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_809319C(player.r0);

    /* Pass the player's map position first, then the coordinates from the first conversion. */
    call_sub_809323A_result_sub_809319C result = call_sub_809323A_sub_809319C(
        player_coords.r0, player_coords.r1,
        coords.r0, coords.r1,
        0x40,
        player_coords.r5, player_coords.r7);

    call_sub_80931FA_sub_809319C(0x10, result.r5);
    result.r5->unk_00 = 0x30;
    return 1;
}

/* sub_809319C: countdown check for the groundman minigame. Returns r0 = 1.
 * The original restores r4-r7 from its stack on return, so they are restored here. */
Next sub_809319C(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = groundman_countdown_expired(entry_r5, G(u32, entry_r7));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80931CA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7; } call_sub_8093258_result_sub_80931CA;
/* register form: generated wrapper: sub_8093258 has no typed C interface yet */
static inline call_sub_8093258_result_sub_80931CA call_sub_8093258_sub_80931CA(u32 r7) {
    R7 = r7;
    GUEST_CALL(sub_8093258);
    return (call_sub_8093258_result_sub_80931CA){ R1, R2, R3, R5, R7 };
}

typedef struct { bool z, n, c, v; } call_e_countdownExpired_result_sub_80931CA;
/* register form: generated wrapper: e_countdownExpired has no typed C interface yet */
static inline call_e_countdownExpired_result_sub_80931CA call_e_countdownExpired_sub_80931CA(u32 r5) {
    R5 = r5;
    GUEST_CALL(e_countdownExpired);
    return (call_e_countdownExpired_result_sub_80931CA){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_sub_80931CA(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_80931CA(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

typedef struct { u32 r3; } call_owPlayer_enableWallCollision_809e248_result_sub_80931CA;
/* register form: generated wrapper: owPlayer_enableWallCollision_809e248 has no typed C interface yet */
static inline call_owPlayer_enableWallCollision_809e248_result_sub_80931CA call_owPlayer_enableWallCollision_809e248_sub_80931CA(void) {
    GUEST_CALL(owPlayer_enableWallCollision_809e248);
    return (call_owPlayer_enableWallCollision_809e248_result_sub_80931CA){ R3 };
}

/* Returns 1 without side effects when the countdown has expired (the original's beq path).
 * Otherwise it applies the facing animation, enables wall collision, sets the flag byte at
 * +8 of the state block to 1, and returns 0. The state block pointer comes back from
 * sub_8093258 in r5. */
static u32 owPlayer_updateCountdownAndFacing(u32 r7) {
    call_sub_8093258_result_sub_80931CA state = call_sub_8093258_sub_80931CA(r7);
    u32 playerState = state.r5;

    /* e_countdownExpired sets Z when the countdown has run out */
    if (call_e_countdownExpired_sub_80931CA(playerState).z)
        return 1;

    u32 facing = call_GetOWPlayerFacingDirection_sub_80931CA();
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_80931CA(facing);
    call_owPlayer_enableWallCollision_809e248_sub_80931CA();
    ST8(playerState + 8, 1);
    return 0;
}

/* sub_80931CA(r7) -> r0: r0 is 1 when the countdown had expired, else 0 */
Next sub_80931CA(void) {
    R0 = owPlayer_updateCountdownAndFacing(R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_runScriptByGlobalIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline void call_chatbox_runScript_chatbox_runScriptByGlobalIndex(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
}

/* Run a text script from the archive stored in the chatbox control block.
 * script_idx is the global script index; ctrl points at the chatbox state,
 * whose archive pointer lives at offset 0x30. */
static void chatbox_run_script_by_global_index(u32 script_idx, u32 ctrl) {
    u32 archive = LD32(ctrl + 0x30);
    call_chatbox_runScript_chatbox_runScriptByGlobalIndex(archive, script_idx);
}

/* chatbox_runScriptByGlobalIndex(r0 = script_idx, r5 = chatbox control block) */
Next chatbox_runScriptByGlobalIndex(void) {
    chatbox_run_script_by_global_index(R0, R5);
    RETURN_TO_CALLER();
}

/* ── sub_80931FA ── */
/* sub_80931FA: 080931FA-08093202 THUMB, bn6f dat26.s:1496
 * Head (sub_80931FA): store r0 as a halfword into the minigame state at +0x18 and return r0 unchanged.
 * Entry minigameCountdownExpired_80931FE: load that halfword and return it.
 * This code only reads and writes the counter. It does not decrement it. */

#define COUNTDOWN_OFFSET_sub_80931FA 0x18

/* Save a new countdown value in the minigame state. Returns the value unchanged,
 * as the original leaves r0 alone. */
u32 setMinigameCountdown(Rec_handle_confirm_cancel_input_state *state, u32 value) {
    state->unk_18 = value;
    return value;
}

/* Read the halfword countdown value from the minigame state. */
static u32 getMinigameCountdown(Rec_getMinigameCountdown_state *state) {
    return state->unk_18;
}

/* sub_80931FA(r0 = countdown value, r5 = minigame state) -> r0 */
Next sub_80931FA(void) {
    R0 = setMinigameCountdown(G(Rec_handle_confirm_cancel_input_state, R5), R0);
    RETURN_TO_CALLER();
}

/* minigameCountdownExpired_80931FE(r5 = minigame state) -> r0 = countdown value */
Next minigameCountdownExpired_80931FE(void) {
    R0 = getMinigameCountdown(G(Rec_getMinigameCountdown_state, R5));
    RETURN_TO_CALLER();
}

/* ── e_countdownExpired ── */
/* Countdown timer field used by this object (r5 + 0x18). */
#define COUNTDOWN_OFFSET 0x18

/* Result of one countdown tick: the flag value and the timer as it was read. */

/* Ticks a 16-bit countdown down by one. An already-zero timer is left alone
 * and reports expired; otherwise it is stored decremented and reports not expired. */
CountdownStep_e_countdownExpired tick_countdown_e_countdownExpired(u16 *timer_addr) {
    CountdownStep_e_countdownExpired step;
    step.before = *timer_addr;
    if (step.before == 0) {
        step.result = 1;
    } else {
        *timer_addr = step.before - 1;
        step.result = 0;
    }
    return step;
}

/* e_countdownExpired: r5 = object. Returns r0 = 1 if expired, else 0.
 * Flags: C and V come from the decrement (r0 - 1); N and Z come from the final
 * MOV of the result. */
Next e_countdownExpired(void) {
    CountdownStep_e_countdownExpired step = tick_countdown_e_countdownExpired(G(u16, R5 + COUNTDOWN_OFFSET));
    SET_FLAGS_CMP(step.before, 1);  /* C and V of SUBS r0, #1 */
    SET_FLAGS_NZ(step.result);      /* N and Z of MOV r0, #result */
    R0 = step.result;
    RETURN_TO_CALLER();
}

/* ── battle_initAIChipQueueSlots_8093212 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Fields: the callee's first result and the four values it leaves in the upper registers. */
typedef struct { u32 value, aux1, aux2, aux3, aux4; bool c, v; } call_battleObject_initAIChipQueueSlot_80468C6_result;
/* register form: generated wrapper: battleObject_initAIChipQueueSlot_80468C6 has no typed C interface yet */
static inline call_battleObject_initAIChipQueueSlot_80468C6_result call_battleObject_initAIChipQueueSlot_80468C6(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battleObject_initAIChipQueueSlot_80468C6);
    return (call_battleObject_initAIChipQueueSlot_80468C6_result){ R1, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Arguments for the two AI chip queue slots. The first argument is the actor slot index
 * the slot belongs to; the second is a setting whose meaning is not recorded yet. */
enum {
    AI_CHIP_QUEUE_ACTOR_SLOT_FIRST  = 0xA,
    AI_CHIP_QUEUE_ACTOR_SLOT_SECOND = 0xB,
    AI_CHIP_QUEUE_SETTING_FIRST     = 3,
    AI_CHIP_QUEUE_SETTING_SECOND    = 4,
};

/* Set up the two AI chip queue slots: first for the first actor slot, then for the second. */
static void init_ai_chip_queue_slots(void) {
    call_battleObject_initAIChipQueueSlot_80468C6(AI_CHIP_QUEUE_ACTOR_SLOT_FIRST, AI_CHIP_QUEUE_SETTING_FIRST, 0);
    call_battleObject_initAIChipQueueSlot_80468C6(AI_CHIP_QUEUE_ACTOR_SLOT_SECOND, AI_CHIP_QUEUE_SETTING_SECOND, 0);
}

/* battle_initAIChipQueueSlots_8093212() -> r1, r2 as the last callee leaves them; r4-r7 kept */
Next battle_initAIChipQueueSlots_8093212(void) {
    /* the callee changes the upper registers, which this function hands back as it received them */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_ai_chip_queue_slots();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_clearGroundmanMinigameEntries3and4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* The callee's results are not used by this part, so the fields are named by position. */
typedef struct { u32 first_result, second_result, third_result, fourth_result; } call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result;
CutsceneState *clear_entry_and_make_unscalable(u32 index, CutsceneState *caller_context);
/* register form: generated wrapper: battle_clearEntryFlagAndMakeUnscalable_80468EC runs its typed function clear_entry_and_make_unscalable directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result call_battle_clearEntryFlagAndMakeUnscalable_80468EC(u32 r0) {
    R0 = r0;
    R5 = (u32)(uintptr_t)clear_entry_and_make_unscalable(R0, G(CutsceneState, R5));
    return (call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result){ R1, R2, R3, R5 };
}

/* Groundman minigame: clear battle entries 3 and 4 and make them unscalable again. */
static void clear_groundman_minigame_entries_3_and_4(void) {
    call_battle_clearEntryFlagAndMakeUnscalable_80468EC(3);
    call_battle_clearEntryFlagAndMakeUnscalable_80468EC(4);
}

/* The result values are left as the second call sets them. The caller's context value is saved
 * and restored around the calls, as the original's push/pop does, because the callee can change it. */
Next battle_clearGroundmanMinigameEntries3and4(void) {
    CutsceneState *saved_context = G(CutsceneState, R5);
    clear_groundman_minigame_entries_3_and_4();
    R5 = (u32)(uintptr_t)saved_context;
    RETURN_TO_CALLER();
}

/* ── sub_809323A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_80931FA has no typed C interface yet */
static inline void call_sub_80931FA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_80931FA);
}

/* BIOS Div (svc 6): returns num / den, leaving the remainder in r1 and |quotient| in r3.
 * The BIOS keeps r2, which is loaded here because it can survive to the caller. */
static u32 bios_div(u32 num, u32 den, u32 r2) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = num;
    R1 = den;
    R2 = r2;
    swi_call(6);
    return R0;
}

/* Set the X/Y velocity that moves from the start point to the target in `steps` steps,
 * then hand the step count to sub_80931FA. */
static void setup_linear_motion(u32 target_x, u32 target_y, u32 start_x, u32 start_y,
                                u32 steps, u32 r5, Rec_offset_ow_player_coords_params *motion) {
    u32 velocity_x = bios_div(target_x - start_x, steps, start_x);
    motion->unk_04 = velocity_x;

    u32 velocity_y = bios_div(target_y - start_y, steps, start_y);
    motion->unk_08 = velocity_y;

    call_sub_80931FA(steps, r5);
}

/* sub_809323A(r0 = target X, r1 = target Y, r2 = start X, r3 = start Y,
 *             r4 = step count, r5 = passed to sub_80931FA, r7 = motion data) */
Next sub_809323A(void) {
    SET_FLAGS_ADD(R4, 0);   /* C = V = 0, unless sub_80931FA changes them */
    setup_linear_motion(R0, R1, R2, R3, R4, R5, G(Rec_offset_ow_player_coords_params, R7));
    RETURN_TO_CALLER();
}

/* ── sub_8093258 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_ReadOWPlayerObjectCoords_result_sub_8093258;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_8093258 call_ReadOWPlayerObjectCoords_sub_8093258(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_8093258){ R0, R1, R2 };
}

typedef struct { u32 r3; } call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result;
/* register form: generated wrapper: owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 has no typed C interface yet */
static inline call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4);
    return (call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result){ R3 };
}

/* Shift the overworld player's position by an (x, y) offset; z is unchanged.
 * `params` holds the x offset at +4 and the y offset at +8. */
static void offset_ow_player_coords(Rec_offset_ow_player_coords_params *params) {
    call_ReadOWPlayerObjectCoords_result_sub_8093258 pos = call_ReadOWPlayerObjectCoords_sub_8093258();
    u32 x = pos.r0 + params->unk_04;
    u32 y = pos.r1 + params->unk_08;

    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(x, y, pos.r2);
}

/* sub_8093258(r7 = offset parameters); r1-r3 are left as the coordinate setter returns them */
Next sub_8093258(void) {
    offset_ow_player_coords(G(Rec_offset_ow_player_coords_params, R7));
    RETURN_TO_CALLER();
}

/* ── sub_809332C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_ow_getPlayerPosition_result;
/* register form: generated wrapper: ow_getPlayerPosition has no typed C interface yet */
static inline call_ow_getPlayerPosition_result call_ow_getPlayerPosition(void) {
    GUEST_CALL(ow_getPlayerPosition);
    return (call_ow_getPlayerPosition_result){ R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6; } call_SpawnOverworldMapObject_result;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result call_SpawnOverworldMapObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result){ R1, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_sub_809332C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_809332C call_PlaySoundEffect_sub_809332C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_809332C){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Parameters of the spawned overworld object; positions are 16.16 fixed point. */
#define OW_SPAWN_OBJECT_KIND    2u
#define OW_SPAWN_OFFSET_X       (8u << 16)
#define OW_SPAWN_OFFSET_Y       (8u << 16)
#define OW_SPAWN_OFFSET_Z       (0x24u << 16)
#define OW_SPAWN_PACKED_PARAM   0x7C1C0000u
#define SFX_OW_OBJECT_SPAWN     0xA5u

typedef struct {
    u32 status;          /* always 0 */
    u32 r4, r5, r6;      /* caller's values: the spawn call overwrites these registers */
} SpawnAtPlayerResult;

/* Spawn an overworld object just off the player's position and play its sound. */
static SpawnAtPlayerResult spawn_object_at_player(u32 caller_r4, u32 caller_r5, u32 caller_r6) {
    call_ow_getPlayerPosition_result player = call_ow_getPlayerPosition();

    call_SpawnOverworldMapObject_result spawned = call_SpawnOverworldMapObject(
        OW_SPAWN_OBJECT_KIND,
        player.r1 + OW_SPAWN_OFFSET_X,
        player.r2 + OW_SPAWN_OFFSET_Y,
        player.r3 + OW_SPAWN_OFFSET_Z,
        OW_SPAWN_PACKED_PARAM);

    /* PlaySoundEffect also takes r2, still holding what the spawn left there. */
    call_PlaySoundEffect_sub_809332C(SFX_OW_OBJECT_SPAWN, spawned.r2);

    return (SpawnAtPlayerResult){ 0, caller_r4, caller_r5, caller_r6 };
}

/* sub_809332C() -> r0 = 0, N/Z from it; C and V are left as PlaySoundEffect set them */
Next sub_809332C(void) {
    SpawnAtPlayerResult result = spawn_object_at_player(R4, R5, R6);
    R0 = result.status;
    R4 = result.r4;
    R5 = result.r5;
    R6 = result.r6;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
