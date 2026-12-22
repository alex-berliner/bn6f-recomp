/*
 * dat26.c: readable functions of bn6f dat26.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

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
static u32 run_player_state(u32 playerState) {
    u32 stateOffset = LD8(playerState);
    u32 handler = off_8092E90[stateOffset / sizeof(*off_8092E90)];

    return call_player_state_handler(handler, A_off_8092E90, playerState + 0x70);
}

/* ow_player_dispatchStateHandler_8092E78(r5 = player state data) -> N/Z of the state handler's result */
Next ow_player_dispatchStateHandler_8092E78(void) {
    u32 result = run_player_state(R5);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── sub_8092EC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r7; } call_sub_8143DEA_result;
/* register form: generated wrapper: ow_groundmanMinigameGetFacingGridCell_8143DEA has no typed C interface yet */
static inline call_sub_8143DEA_result call_sub_8143DEA(void) {
    GUEST_CALL(ow_groundmanMinigameGetFacingGridCell_8143DEA);
    return (call_sub_8143DEA_result){ R0, R5, R7 };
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

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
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
    ST32(setup.r7, setup.r0);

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
    ST8(sound.r5, NEXT_STATE);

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

/* ── sub_8092F64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_state_fields(void);
/* generated wrapper: e_resetStateFields calls its typed function reset_state_fields directly (C values, no guest registers) */
static inline void call_e_resetStateFields(void) {
    reset_state_fields();
}

typedef struct { u32 r1, r2, r5; } call_sub_8093212_result;
/* register form: generated wrapper: battle_initAIChipQueueSlots_8093212 has no typed C interface yet */
static inline call_sub_8093212_result call_sub_8093212(void) {
    GUEST_CALL(battle_initAIChipQueueSlots_8093212);
    return (call_sub_8093212_result){ R1, R2, R5 };
}

/* Offset 0 of the state block that battle_initAIChipQueueSlots_8093212 leaves in r5 holds the current state number. */
enum { NEXT_STATE_sub_8092F64 = 0x0C };

/* Reset the state fields, then move the state block selected by battle_initAIChipQueueSlots_8093212 to state 0x0C.
 * Always returns 1. r1 and r2 stay as battle_initAIChipQueueSlots_8093212 leaves them. */
static u32 reset_and_enter_state_0c(void) {
    call_e_resetStateFields();
    u32 state_block = call_sub_8093212().r5;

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

/* ── e_countdownExpired ── */
/* Countdown timer field used by this object (r5 + 0x18). */
#define COUNTDOWN_OFFSET 0x18

/* Result of one countdown tick: the flag value and the timer as it was read. */
typedef struct {
    u32 result;  /* 1 if the countdown had already run out, else 0 */
    u32 before;  /* halfword read before the tick */
} CountdownStep;

/* Ticks a 16-bit countdown down by one. An already-zero timer is left alone
 * and reports expired; otherwise it is stored decremented and reports not expired. */
static CountdownStep tick_countdown(u32 timer_addr) {
    CountdownStep step;
    step.before = LD16(timer_addr);
    if (step.before == 0) {
        step.result = 1;
    } else {
        ST16(timer_addr, step.before - 1);
        step.result = 0;
    }
    return step;
}

/* e_countdownExpired: r5 = object. Returns r0 = 1 if expired, else 0.
 * Flags: C and V come from the decrement (r0 - 1); N and Z come from the final
 * MOV of the result. */
Next e_countdownExpired(void) {
    CountdownStep step = tick_countdown(R5 + COUNTDOWN_OFFSET);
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
u32 clear_entry_and_make_unscalable(u32 index, u32 caller_context);
/* register form: generated wrapper: battle_clearEntryFlagAndMakeUnscalable_80468EC runs its typed function clear_entry_and_make_unscalable directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result call_battle_clearEntryFlagAndMakeUnscalable_80468EC(u32 r0) {
    R0 = r0;
    R5 = clear_entry_and_make_unscalable(R0, R5);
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
    u32 saved_context = R5;
    clear_groundman_minigame_entries_3_and_4();
    R5 = saved_context;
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
                                u32 steps, u32 r5, u32 motion) {
    u32 velocity_x = bios_div(target_x - start_x, steps, start_x);
    ST32(motion + 4, velocity_x);

    u32 velocity_y = bios_div(target_y - start_y, steps, start_y);
    ST32(motion + 8, velocity_y);

    call_sub_80931FA(steps, r5);
}

/* sub_809323A(r0 = target X, r1 = target Y, r2 = start X, r3 = start Y,
 *             r4 = step count, r5 = passed to sub_80931FA, r7 = motion data) */
Next sub_809323A(void) {
    SET_FLAGS_ADD(R4, 0);   /* C = V = 0, unless sub_80931FA changes them */
    setup_linear_motion(R0, R1, R2, R3, R4, R5, R7);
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
static void offset_ow_player_coords(u32 params) {
    call_ReadOWPlayerObjectCoords_result_sub_8093258 pos = call_ReadOWPlayerObjectCoords_sub_8093258();
    u32 x = pos.r0 + LD32(params + 4);
    u32 y = pos.r1 + LD32(params + 8);

    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(x, y, pos.r2);
}

/* sub_8093258(r7 = offset parameters); r1-r3 are left as the coordinate setter returns them */
Next sub_8093258(void) {
    offset_ow_player_coords(R7);
    RETURN_TO_CALLER();
}
