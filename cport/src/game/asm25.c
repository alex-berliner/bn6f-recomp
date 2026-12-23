/*
 * asm25.c: readable functions of bn6f asm25.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── weatherComp_putPlayerBack_808F810 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    set_event_flag_e17_b0_f7();
}

typedef struct { u32 r4, r5, r6, r7; } call_thunk_tailLoc808FA90_r0eq0_808FA7C_result;
/* register form: generated wrapper: thunk_tailLoc808FA90_r0eq0_808FA7C has no typed C interface yet */
static inline call_thunk_tailLoc808FA90_r0eq0_808FA7C_result call_thunk_tailLoc808FA90_r0eq0_808FA7C(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(thunk_tailLoc808FA90_r0eq0_808FA7C);
    return (call_thunk_tailLoc808FA90_r0eq0_808FA7C_result){ R4, R5, R6, R7 };
}

/* register form: generated wrapper: owPlayer_disableWallCollision_809e254 has no typed C interface yet */
static inline void call_owPlayer_disableWallCollision_809e254_weatherComp_putPlayerBack_808F810(void) {
    GUEST_CALL(owPlayer_disableWallCollision_809e254);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool z, n; } call_owPlayer_stepTowardTarget_result_weatherComp_putPlayerBack_808F810;
/* register form: generated wrapper: owPlayer_stepTowardTarget has no typed C interface yet */
static inline call_owPlayer_stepTowardTarget_result_weatherComp_putPlayerBack_808F810 call_owPlayer_stepTowardTarget_weatherComp_putPlayerBack_808F810(void) {
    GUEST_CALL(owPlayer_stepTowardTarget);
    return (call_owPlayer_stepTowardTarget_result_weatherComp_putPlayerBack_808F810){ R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: owPlayer_enableWallCollision_809e248 has no typed C interface yet */
static inline void call_owPlayer_enableWallCollision_809e248_weatherComp_putPlayerBack_808F810(void) {
    GUEST_CALL(owPlayer_enableWallCollision_809e248);
}

typedef struct { u32 r7; } call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_weatherComp_putPlayerBack_808F810;
/* register form: generated wrapper: owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 has no typed C interface yet */
static inline call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_weatherComp_putPlayerBack_808F810 call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_weatherComp_putPlayerBack_808F810(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188);
    return (call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_weatherComp_putPlayerBack_808F810){ R7 };
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_weatherComp_putPlayerBack_808F810(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline void call_SetOWPlayerFacingDirection_weatherComp_putPlayerBack_808F810(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
}

typedef struct { u32 r2; } call_weatherComp_spawnPlayerAfterReset_808F8AC_result;
/* register form: generated wrapper: weatherComp_spawnPlayerAfterReset_808F8AC has no typed C interface yet */
static inline call_weatherComp_spawnPlayerAfterReset_808F8AC_result call_weatherComp_spawnPlayerAfterReset_808F8AC(void) {
    GUEST_CALL(weatherComp_spawnPlayerAfterReset_808F8AC);
    return (call_weatherComp_spawnPlayerAfterReset_808F8AC_result){ R2 };
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result_weatherComp_putPlayerBack_808F810;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_weatherComp_putPlayerBack_808F810 call_SetEventFlagFromImmediate_weatherComp_putPlayerBack_808F810(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_weatherComp_putPlayerBack_808F810){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_808FA8C_result;
/* register form: generated wrapper: sub_808FA8C has no typed C interface yet */
static inline call_sub_808FA8C_result call_sub_808FA8C(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_808FA8C);
    return (call_sub_808FA8C_result){ R4, R5, R6, R7 };
}

void request_map_params(Toolkit *toolkit_addr);
/* generated wrapper: weather_requestMapParams_808FD64 calls its typed function request_map_params directly (C values, no guest registers) */
static inline void call_weather_requestMapParams_808FD64(void) {
    request_map_params(G(Toolkit, A_eToolkit));
}

/* Weather-component state block, reached through the pointer stored at A_owPlayerStatePtr_808F5D4. */
#define PUTBACK_PHASE      (A_byte_2000312 - 0x2000310)   /* step counter of the put-back sequence */
#define PUTBACK_MARKER     (A_byte_2000321 - 0x2000310)   /* set to 0xFF when the sequence starts */
#define PUTBACK_TARGET_X   (A_word_2000322 - 0x2000310)   /* saved target X (16-bit, shown in 16.16) */
#define PUTBACK_TARGET_Y   (A_dword_2000324 - 0x2000310)  /* saved target Y (16-bit, shown in 16.16) */
#define PUTBACK_ANIM       (A_byte_200031F - 0x2000310)   /* fixed animation index */
#define PUTBACK_FACING     (A_byte_2000320 - 0x2000310)   /* facing direction for the player */

/* The original pops r4, r5 and r7 on exit, so they return to their entry values. */
typedef struct {
    u32 result;       /* becomes r0: 0 = finished, 1 = still running */
    u32 r4, r5, r7;   /* entry values, restored on exit */
} PutBackExit;

/* Move the player onto the saved target, then set its animation and facing. */
static void weatherComp_putPlayerBack_placeOnTarget(u32 state) {
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_weatherComp_putPlayerBack_808F810(
        LD16(state + PUTBACK_TARGET_X) << 16,
        LD16(state + PUTBACK_TARGET_Y) << 16,
        0x40u << 16);
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_weatherComp_putPlayerBack_808F810(LD8(state + PUTBACK_ANIM));
    call_SetOWPlayerFacingDirection_weatherComp_putPlayerBack_808F810(LD8(state + PUTBACK_FACING));
}

/* One frame of the put-back sequence. Returns 0 when finished, 1 while still running. */
static u32 weatherComp_putPlayerBack_run(u32 aux6, u32 aux7) {
    u32 state = LD32(A_owPlayerStatePtr_808F5D4);
    u32 phase;

    call_reqBBS_setFlag_e17b0f7_8140A00();
    phase = LD8(state + PUTBACK_PHASE);

    /* Phase 0: mark the sequence, run the thunk, release wall collision, advance. */
    if ((s32)phase <= 0) {
        call_thunk_tailLoc808FA90_r0eq0_808FA7C_result thunk;
        ST8(state + PUTBACK_MARKER, 0xFF);
        R0 = 0xFF;  /* register form: the original passes r0 = 0xFF to the thunk, and the wrapper has no r0 parameter */
        thunk = call_thunk_tailLoc808FA90_r0eq0_808FA7C(phase, state, aux6, aux7);
        phase = thunk.r4;
        state = thunk.r5;
        aux6 = thunk.r6;
        aux7 = thunk.r7;
        call_owPlayer_disableWallCollision_809e254_weatherComp_putPlayerBack_808F810();
        phase += 1;
        ST8(state + PUTBACK_PHASE, phase);
    }

    /* Phase 1: wait until the player has stepped to the target, then place it. */
    if ((s32)phase <= 1) {
        call_owPlayer_stepTowardTarget_result_weatherComp_putPlayerBack_808F810 step;
        R4 = phase;  /* register form: stepTowardTarget reads r4 (phase) and r5 (state) as the original left them */
        R5 = state;
        step = call_owPlayer_stepTowardTarget_weatherComp_putPlayerBack_808F810();
        phase = step.r4;
        state = step.r5;
        aux6 = step.r6;
        aux7 = step.r7;
        if (!step.z)
            return 1;
        call_owPlayer_enableWallCollision_809e248_weatherComp_putPlayerBack_808F810();
        phase += 1;
        ST8(state + PUTBACK_PHASE, phase);
        weatherComp_putPlayerBack_placeOnTarget(state);
        call_weatherComp_spawnPlayerAfterReset_808F8AC();
        call_SetEventFlagFromImmediate_weatherComp_putPlayerBack_808F810(0xB, 0xE4);   /* movflag EVENT_BE4 */
        return 1;
    }

    /* Phase 2: run the helper once and advance. */
    if ((s32)phase <= 2) {
        call_sub_808FA8C_result sub;
        sub = call_sub_808FA8C(phase, state, aux6, aux7);
        phase = sub.r4;
        state = sub.r5;
        aux6 = sub.r6;
        aux7 = sub.r7;
        phase += 1;
        ST8(state + PUTBACK_PHASE, phase);
    }

    /* Phase 3: wait for the step to finish, then place the player and request map params. */
    {
        call_owPlayer_stepTowardTarget_result_weatherComp_putPlayerBack_808F810 step;
        R4 = phase;  /* register form: see the note on the phase 1 call */
        R5 = state;
        step = call_owPlayer_stepTowardTarget_weatherComp_putPlayerBack_808F810();
        state = step.r5;
        aux6 = step.r6;
        aux7 = step.r7;
        if (!step.z)
            return 1;
    }
    ST8(state + PUTBACK_PHASE, 0);
    weatherComp_putPlayerBack_placeOnTarget(state);
    call_weather_requestMapParams_808FD64();
    return 0;
}

/* Typed entry: r4, r5 and r7 are passed in and returned unchanged, as the original pops them. */
static PutBackExit weatherComp_putPlayerBack(u32 entry_r4, u32 entry_r5, u32 aux6, u32 aux7) {
    PutBackExit out;
    out.r7 = aux7;
    out.result = weatherComp_putPlayerBack_run(aux6, aux7);
    out.r4 = entry_r4;
    out.r5 = entry_r5;
    return out;
}

/* weatherComp_putPlayerBack_808F810: r6 r7 r10 lr -> r0 (nz) r1 r2 r3 r4 r5 r7 */
Next weatherComp_putPlayerBack_808F810(void) {
    PutBackExit out = weatherComp_putPlayerBack(R4, R5, R6, R7);
    R0 = out.result;
    R4 = out.r4;
    R5 = out.r5;
    R7 = out.r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── weatherComp_spawnPlayerAfterReset_808F8AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: owPlayer_setS2000AA0Param0x4_809e314 has no typed C interface yet */
static inline void call_owPlayer_setS2000AA0Param0x4_809e314(u32 r0) {
    R0 = r0;
    GUEST_CALL(owPlayer_setS2000AA0Param0x4_809e314);
}

typedef struct { u32 r4, r5; } call_sprite_load_result_weatherComp_spawnPlayerAfterReset_808F8AC;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_weatherComp_spawnPlayerAfterReset_808F8AC call_sprite_load_weatherComp_spawnPlayerAfterReset_808F8AC(u32 r0, u32 r1, u32 r2, OWPlayerObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_weatherComp_spawnPlayerAfterReset_808F8AC){ R4, R5 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_weatherComp_spawnPlayerAfterReset_808F8AC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_weatherComp_spawnPlayerAfterReset_808F8AC;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_weatherComp_spawnPlayerAfterReset_808F8AC call_sprite_loadAnimationData_weatherComp_spawnPlayerAfterReset_808F8AC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_weatherComp_spawnPlayerAfterReset_808F8AC){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_weatherComp_spawnPlayerAfterReset_808F8AC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2, r4, r5; bool z, n, c, v; } call_sprite_update_result_weatherComp_spawnPlayerAfterReset_808F8AC;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_weatherComp_spawnPlayerAfterReset_808F8AC call_sprite_update_weatherComp_spawnPlayerAfterReset_808F8AC(OWPlayerObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_weatherComp_spawnPlayerAfterReset_808F8AC){ R2, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: SetOWPlayerNaviPaletteIndex has no typed C interface yet */
static inline void call_SetOWPlayerNaviPaletteIndex_weatherComp_spawnPlayerAfterReset_808F8AC(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerNaviPaletteIndex);
}

typedef struct { u32 r0, r1; } call_ReadOWPlayerObjectCoords_result_weatherComp_spawnPlayerAfterReset_808F8AC;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_weatherComp_spawnPlayerAfterReset_808F8AC call_ReadOWPlayerObjectCoords_weatherComp_spawnPlayerAfterReset_808F8AC(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_weatherComp_spawnPlayerAfterReset_808F8AC){ R0, R1 };
}

typedef struct { u32 r7; } call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_weatherComp_spawnPlayerAfterReset_808F8AC;
/* register form: generated wrapper: owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 has no typed C interface yet */
static inline call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_weatherComp_spawnPlayerAfterReset_808F8AC call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_weatherComp_spawnPlayerAfterReset_808F8AC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188);
    return (call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_weatherComp_spawnPlayerAfterReset_808F8AC){ R7 };
}

u32 clear_player_interaction_locked(Toolkit *toolkit);
/* generated wrapper: owPlayer_clearInteractionLocked_809e23c calls its typed function clear_player_interaction_locked directly (C values, no guest registers) */
static inline void call_owPlayer_clearInteractionLocked_809e23c(void) {
    clear_player_interaction_locked(G(Toolkit, A_eToolkit));
}

/* loc_809E306 is an alternate entry with no generated wrapper; it takes its value in r0. */
static void set_ow_player_param_809E306(u32 value) { /* register form: calls loc_809E306, which has no typed C interface yet (noted by the tool) */
    R0 = value;
    GUEST_CALL(loc_809E306);
}

/* Set the overworld player back up after a reset: reload its sprite, restore the
 * navi palette, re-apply its position and unlock interaction. */
static void spawn_player_after_reset(Toolkit *toolkit) {
    call_owPlayer_setS2000AA0Param0x4_809e314(3);

    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    /* reload the player's sprite and restart its current animation, without a shadow */
    call_sprite_load_weatherComp_spawnPlayerAfterReset_808F8AC(0x80, 0x1C, 0x6C, player);
    call_sprite_setAnimation_weatherComp_spawnPlayerAfterReset_808F8AC(player->AnimationSelect, (uintptr_t)player);
    call_sprite_loadAnimationData_weatherComp_spawnPlayerAfterReset_808F8AC((uintptr_t)player);
    call_sprite_noShadow_weatherComp_spawnPlayerAfterReset_808F8AC((uintptr_t)player);
    call_sprite_update_weatherComp_spawnPlayerAfterReset_808F8AC(player);

    Rec_spawn_player_after_reset_palette_source *palette_source = G(Rec_spawn_player_after_reset_palette_source, owPlayerStatePtr_808F5D4);
    call_SetOWPlayerNaviPaletteIndex_weatherComp_spawnPlayerAfterReset_808F8AC(palette_source->unk_1C);

    /* write the player's current coordinates back, with 0x400000 as the third argument */
    call_ReadOWPlayerObjectCoords_result_weatherComp_spawnPlayerAfterReset_808F8AC coords = call_ReadOWPlayerObjectCoords_weatherComp_spawnPlayerAfterReset_808F8AC();
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_weatherComp_spawnPlayerAfterReset_808F8AC(
        coords.r0, coords.r1, 0x40 << 16);

    call_owPlayer_clearInteractionLocked_809e23c();
    set_ow_player_param_809E306(4);
}

/* weatherComp_spawnPlayerAfterReset_808F8AC(r10 = toolkit); r2 is left as the callees leave it.
 * The sprite calls take the player object in r5, so the caller's r5 is restored afterwards. */
Next weatherComp_spawnPlayerAfterReset_808F8AC(void) {
    u32 caller_r5 = R5;
    spawn_player_after_reset(G(Toolkit, R10));
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── busStation_runBusMoveSequence_controller_808F900 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_808FA7C_result;
void tail_call_loc_808FA90(void);
/* register form: generated wrapper: thunk_tailLoc808FA90_r0eq0_808FA7C runs its typed function tail_call_loc_808FA90 directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_808FA7C_result call_sub_808FA7C(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    tail_call_loc_808FA90();
    return (call_sub_808FA7C_result){ R4, R5, R6, R7 };
}

u32 owPlayer_clearWallCollision(u32 toolkit);
/* register form: generated wrapper: owPlayer_disableWallCollision_809e254 runs its typed function owPlayer_clearWallCollision directly (the adapter's statements, no GUEST_CALL) */
static inline void call_owPlayer_disableWallCollision_809e254(void) {
    R3 = owPlayer_clearWallCollision(R10);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n; } call_owPlayer_stepTowardTarget_result;
u32 ow_player_step_toward_target(void);
/* register form: generated wrapper: owPlayer_stepTowardTarget runs its typed function ow_player_step_toward_target directly (the adapter's statements, no GUEST_CALL) */
static inline call_owPlayer_stepTowardTarget_result call_owPlayer_stepTowardTarget(void) {
    R0 = ow_player_step_toward_target();
    SET_FLAGS_NZ(R0);
    return (call_owPlayer_stepTowardTarget_result){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5; } call_sub_808FA84_result;
/* register form: generated wrapper: sub_808FA84 has no typed C interface yet */
static inline call_sub_808FA84_result call_sub_808FA84(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_808FA84);
    return (call_sub_808FA84_result){ R4, R5 };
}

u32 zero_ow_player_navi_palette_index(void);
/* register form: generated wrapper: ZeroOWPlayerNaviPaletteIndex runs its typed function zero_ow_player_navi_palette_index directly (the adapter's statements, no GUEST_CALL) */
static inline void call_ZeroOWPlayerNaviPaletteIndex(void) {
    R3 = zero_ow_player_navi_palette_index();
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_ow_spawnMapObject1b_result;
/* register form: generated wrapper: ow_spawnMapObject1b has no typed C interface yet */
static inline call_ow_spawnMapObject1b_result call_ow_spawnMapObject1b(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_spawnMapObject1b);
    return (call_ow_spawnMapObject1b_result){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5; } call_ow_seatPlayerForBusRide_result;
/* register form: generated wrapper: ow_seatPlayerForBusRide has no typed C interface yet */
static inline call_ow_seatPlayerForBusRide_result call_ow_seatPlayerForBusRide(void) {
    GUEST_CALL(ow_seatPlayerForBusRide);
    return (call_ow_seatPlayerForBusRide_result){ R2, R3, R4, R5 };
}

typedef struct { u32 r3; } call_owPlayer_enableWallCollision_809e248_result;
u32 enable_player_wall_collision(u32 toolkit);
/* register form: generated wrapper: owPlayer_enableWallCollision_809e248 runs its typed function enable_player_wall_collision directly (the adapter's statements, no GUEST_CALL) */
static inline call_owPlayer_enableWallCollision_809e248_result call_owPlayer_enableWallCollision_809e248(void) {
    R3 = enable_player_wall_collision(R10);
    return (call_owPlayer_enableWallCollision_809e248_result){ R3 };
}

void reset_struct2000aa0_state(void);
/* generated wrapper: resetStruct2000aa0State_809E3B2 calls its typed function reset_struct2000aa0_state directly (C values, no guest registers) */
static inline void call_resetStruct2000aa0State_809E3B2(void) {
    reset_struct2000aa0_state();
}

typedef struct { u32 r7; } call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result;
/* register form: generated wrapper: owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 has no typed C interface yet */
static inline call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188);
    return (call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result){ R7 };
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline void call_SetOWPlayerFacingDirection(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
}

typedef struct { u32 r1, r3; } call_reqBBS_clearFlag_8140A0C_result;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result call_reqBBS_clearFlag_8140A0C(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result){ R1, R3 };
}

/* Offsets into the bus-ride state block (the struct pointed at by owPlayerStatePtr_808F5D4). */
#define BUS_STATE       (A_byte_2000312 - 0x2000310)  /* byte: current sequence step   */
#define BUS_ANIM_SELECT (A_byte_200031F - 0x2000310)  /* byte: arrival animation       */
#define BUS_FACING      (A_byte_2000320 - 0x2000310)  /* byte: arrival facing          */
#define BUS_RIDE_DONE   (A_byte_2000321 - 0x2000310)  /* byte: ride-started marker     */
#define BUS_ARRIVE_X    (A_word_2000322  - 0x2000310) /* halfword: arrival x, 1/65536  */
#define BUS_ARRIVE_Y    (A_dword_2000324 - 0x2000310) /* halfword: arrival y, 1/65536  */

/* Result of the sequence tick: r0 is the status (0 = ride finished,
 * 1 = still running); r4-r7 are pass-through, since the original pops
 * them back to their entry values no matter which exit it takes. */
typedef struct {
    u32 r0;
    u32 r4, r5, r6, r7;
} BusRideResult;

/* Run one tick of the bus-ride cutscene state machine. */
static BusRideResult run_bus_ride_sequence(u32 r4, u32 r5, u32 r6, u32 r7) {
    BusRideResult out;
    out.r0 = 1;                 /* default exit: the ride is still in progress */
    out.r4 = r4;
    out.r5 = r5;
    out.r6 = r6;
    out.r7 = r7;

    Rec_read_map_entry_objPtr *bus   = G(Rec_read_map_entry_objPtr, owPlayerStatePtr_808F5D4);
    u32 state = LD8((u32)(uintptr_t)bus + BUS_STATE);

    /* Step 0: the ride has not started yet - mark it started, clear the
     * two gate event flags and set up the bus approach. */
    if ((s32)state <= 0) {
        ST8((u32)(uintptr_t)bus + BUS_RIDE_DONE, 0xFF);
        call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BUS_RIDE, 0xE4);    /* EVENT_BE4 */
        call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BUS_RIDE, 0xE5);    /* EVENT_BE5 */
        call_sub_808FA7C_result begin = call_sub_808FA7C(state, (u32)(uintptr_t)bus, r6, r7);
        state = begin.r4;
        bus   = G(Rec_read_map_entry_objPtr, begin.r5);
        r6    = begin.r6;
        r7    = begin.r7;
        call_owPlayer_disableWallCollision_809e254();
        state = state + 1;
        ST8((u32)(uintptr_t)bus + BUS_STATE, state);
    }

    /* Step 1: step the player towards the bus until it has reached it. */
    if ((s32)state <= 1) {
        if (!call_owPlayer_stepTowardTarget().z)
            return out;                 /* player still walking: keep riding */
        state = state + 1;
        ST8((u32)(uintptr_t)bus + BUS_STATE, state);
    }

    /* Step 2: the bus has pulled in - reset the player's navi palette,
     * spawn the bus map object and seat the player inside it. */
    if ((s32)state <= 2) {
        call_sub_808FA84_result arrive = call_sub_808FA84(state, (u32)(uintptr_t)bus, r6, r7);
        state = arrive.r4;
        bus   = G(Rec_read_map_entry_objPtr, arrive.r5);
        call_ZeroOWPlayerNaviPaletteIndex();
        call_ow_spawnMapObject1b((u32)(uintptr_t)bus);
        call_ow_seatPlayerForBusRide();
        state = state + 1;
        ST8((u32)(uintptr_t)bus + BUS_STATE, state);
        return out;
    }

    /* Step 3: ride over - walk the player off the bus, then restore wall
     * collision and place the player at the arrival coordinates. */
    if (!call_owPlayer_stepTowardTarget().z)
        return out;

    call_owPlayer_enableWallCollision_809e248();
    state = 0;
    ST8((u32)(uintptr_t)bus + BUS_STATE, state);
    call_resetStruct2000aa0State_809E3B2();

    u32 x = LD16((u32)(uintptr_t)bus + BUS_ARRIVE_X) << 16;
    u32 y = LD16((u32)(uintptr_t)bus + BUS_ARRIVE_Y) << 16;
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(
        x, y, 0x00400000);

    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(LD8((u32)(uintptr_t)bus + BUS_ANIM_SELECT));
    call_SetOWPlayerFacingDirection(LD8((u32)(uintptr_t)bus + BUS_FACING));
    call_reqBBS_clearFlag_8140A0C();

    out.r0 = 0;                 /* ride complete */
    return out;
}

/* busStation_runBusMoveSequence_controller_808F900(r4-r7 passed through) -> r0, nz */
Next busStation_runBusMoveSequence_controller_808F900(void) {
    BusRideResult res = run_bus_ride_sequence(R4, R5, R6, R7);
    R0 = res.r0;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_seatPlayerForBusRide ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 owPlayer_lockInteraction(Toolkit *toolkit);
/* generated wrapper: owPlayer_setInteractionLocked_809e230 calls its typed function owPlayer_lockInteraction directly (C values, no guest registers) */
static inline void call_owPlayer_setInteractionLocked_809e230(void) {
    owPlayer_lockInteraction(G(Toolkit, A_eToolkit));
}

void store_struct2000aa0_byte3(u8 value);
/* generated wrapper: sub_809E304 calls its typed function store_struct2000aa0_byte3 directly (C values, no guest registers) */
static inline void call_sub_809E304(void) {
    store_struct2000aa0_byte3(0);
}

u32 ow_player_clear_sprite_id(void);
/* generated wrapper: owPlayer_zeroS2000AA0Param0x4_809e312 calls its typed function ow_player_clear_sprite_id directly (C values, no guest registers) */
static inline void call_owPlayer_zeroS2000AA0Param0x4_809e312(void) {
    ow_player_clear_sprite_id();
}

typedef struct { u32 r4, r5; } call_sprite_load_result;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result call_sprite_load(u32 r0, u32 r1, u32 r2, OWPlayerObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData(u32 object) {
    load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
    return object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_seatPlayerForBusRide (0x0808F990): seat the overworld player for a bus ride.
 * Locks player interaction, resets the player's sprite to the seated animation, and
 * updates the sprite. Returns r1-r4 from sprite_update, the entry r5 (restored by the
 * original's pop), and the C/V flags that sprite_update left. */

/* SET_FLAGS_CMP operands whose subtraction leaves the given C and V flags.
 * N and Z are unused here (nz is a clobber). */
typedef struct {
    u32 a;
    u32 b;
} cmp_operands;

static cmp_operands carry_overflow_operands(bool carry, bool overflow) {
    cmp_operands op;
    if (overflow) {
        if (carry) {                      /* C=1, V=1 */
            op.a = 0x80000000u;
            op.b = 0x7FFFFFFFu;
        } else {                          /* C=0, V=1 */
            op.a = 0x7FFFFFFFu;
            op.b = 0x80000000u;
        }
    } else {
        if (carry) {                      /* C=1, V=0 */
            op.a = 1;
            op.b = 0;
        } else {                          /* C=0, V=0 */
            op.a = 0;
            op.b = 1;
        }
    }
    return op;
}

typedef struct {
    u32 r1, r2, r3, r4, r5;
    cmp_operands flags;
} seat_bus_result;

static seat_bus_result seat_player_for_bus_ride(Toolkit *toolkit, u32 entry_r5) {
    seat_bus_result out;
    OWPlayerObject *player;
    call_sprite_load_result loaded;
    u32 anim;
    call_sprite_update_result updated;
    u32 r5;

    call_owPlayer_setInteractionLocked_809e230();
    call_sub_809E304();
    call_owPlayer_zeroS2000AA0Param0x4_809e312();

    /* The overworld player object lives behind the toolkit's game state. */
    player = toolkit->GameStatePtr->OverworldPlayerObjectPtr;

    loaded = call_sprite_load(0x80, 0x18, 0x37, player);
    r5 = loaded.r5;

    /* Use the animation id stored in the player object. */
    call_sprite_setAnimation(LD8(r5 + 0x14), r5);

    anim = call_sprite_loadAnimationData(r5);
    r5 = anim;

    call_sprite_noShadow(r5);

    updated = call_sprite_update(r5);

    out.r1 = updated.r1;
    out.r2 = updated.r2;
    out.r3 = updated.r3;
    out.r4 = updated.r4;
    out.r5 = entry_r5;                    /* pop {r5,pc} restores the caller's r5 */
    out.flags = carry_overflow_operands(updated.c, updated.v);
    return out;
}

Next ow_seatPlayerForBusRide(void) {
    seat_bus_result res = seat_player_for_bus_ride(G(Toolkit, R10), R5);
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R4 = res.r4;
    R5 = res.r5;
    SET_FLAGS_CMP(res.flags.a, res.flags.b);
    RETURN_TO_CALLER();
}

/* ── owPlayer_stepTowardTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void player_turn_toward_target(void);
/* generated wrapper: owPlayer_turnTowardTarget_808FA38 calls its typed function player_turn_toward_target directly (C values, no guest registers) */
static inline void call_owPlayer_turnTowardTarget_808FA38(void) {
    player_turn_toward_target();
}

typedef struct { u32 r0, r1; } call_ReadOWPlayerObjectCoords_result_owPlayer_stepTowardTarget;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_owPlayer_stepTowardTarget call_ReadOWPlayerObjectCoords_owPlayer_stepTowardTarget(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_owPlayer_stepTowardTarget){ R0, R1 };
}

typedef struct { u32 r3; } call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_owPlayer_stepTowardTarget;
/* register form: generated wrapper: owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 has no typed C interface yet */
static inline call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_owPlayer_stepTowardTarget call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_owPlayer_stepTowardTarget(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188);
    return (call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_owPlayer_stepTowardTarget){ R3 };
}

/* One axis of owPlayer_stepTowardTarget's step. Positions and targets are 16.16 fixed
 * point, compared as signed values. Moves pos one unit (0x10000) toward target, but only
 * if at least one full unit remains. Sets *stepped when it moves. */
#define OW_STEP_UNIT 0x10000u

static u32 step_axis_toward(u32 pos, u32 target, bool *stepped) {
    if (pos == target)
        return pos;
    if ((s32)pos < (s32)target) {
        if ((s32)(target - pos) < (s32)OW_STEP_UNIT)
            return pos;
        *stepped = true;
        return pos + OW_STEP_UNIT;
    }
    if ((s32)(pos - target) < (s32)OW_STEP_UNIT)
        return pos;
    *stepped = true;
    return pos - OW_STEP_UNIT;
}

/* Steps the player's coordinates toward the target record at A_owPlayerStatePtr_808F5D4, then
 * writes them back. Returns 1 if either axis moved, else 0. */
u32 ow_player_step_toward_target(void) {
    /* The turn routine's r4/r5 results are not used: the original keeps its own
     * moved flag (starting at 0) and the object pointer loaded before the call. */
    Rec_ow_player_step_toward_target_obj *obj = G(Rec_ow_player_step_toward_target_obj, owPlayerStatePtr_808F5D4);
    bool stepped = false;

    call_owPlayer_turnTowardTarget_808FA38();

    call_ReadOWPlayerObjectCoords_result_owPlayer_stepTowardTarget coords = call_ReadOWPlayerObjectCoords_owPlayer_stepTowardTarget();
    u32 x = coords.r0;
    u32 y = coords.r1;

    /* Target X is a 16-bit field at +0x12, Y a 32-bit field at +0x14; both are
     * shifted into 16.16 form. */
    u32 target_x = (u32)obj->unk_12 << 16;
    x = step_axis_toward(x, target_x, &stepped);

    u32 target_y = obj->unk_14 << 16;
    y = step_axis_toward(y, target_y, &stepped);

    /* Second argument of the write-back is 0x40 << 16 = 0x400000. */
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_owPlayer_stepTowardTarget(x, y, 0x40u << 16);

    return stepped ? 1u : 0u;
}

/* owPlayer_stepTowardTarget: r0 = moved flag, NZ set from it.
 * r4-r7 are restored by the original's pop, so they are not written here. */
Next owPlayer_stepTowardTarget(void) {
    R0 = ow_player_step_toward_target();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_turnTowardTarget_808FA38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result call_ReadOWPlayerObjectCoords(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result){ result.x, result.y };
}

u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_808FA38(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

/*
 * owPlayer_turnTowardTarget_808FA38 -- turn the overworld player to face the map's target position.
 *
 * Reads the player's current coordinates, computes the angle octant from the
 * player toward the target position stored in the player object (+0x12/+0x14),
 * and if the player is not already walking in that direction, switches the
 * fixed walk animation (byte at +0x11) to the one the ROM table byte_808FA74
 * picks for that octant: { 0xB, 0xB, 0x9, 0xF, 0xD, 0x0, 0x0, 0x0 }.
 *
 * Octant 0 means no turn is needed. r4/r5 leave exactly as they entered.
 */

/* Angle octant (1..7) -> walk animation id (ROM table at byte_808FA74). */
#define OW_WALK_ANIM_TABLE byte_808FA74

/* Offsets within the overworld player object (base 0x2000310). */
#define OWPLAYERAnim      (A_byte_2000321   - 0x2000310)
#define OWPLAYERTargetX   (A_word_2000322   - 0x2000310)
#define OWPLAYERTargetY   (A_dword_2000324  - 0x2000310)

void player_turn_toward_target(void) {
    u32 player = owPlayerStatePtr_808F5D4;   /* overworld player object pointer */

    call_ReadOWPlayerObjectCoords_result coords = call_ReadOWPlayerObjectCoords();

    /* Target position minus player coordinates, scaled to 16.16 fixed point. */
    u32 dx = (LD16(player + OWPLAYERTargetX) << 16) - coords.x;
    u32 dy = (LD16(player + OWPLAYERTargetY) << 16) - coords.y;

    u32 octant = call_battle_calcAngleOctant_800118A(dx, dy);
    if (octant == 0)
        return;                         /* already facing the target */

    u32 anim = OW_WALK_ANIM_TABLE[octant];
    if (anim == LD8(player + OWPLAYERAnim))
        return;                         /* already playing that animation */

    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_808FA38(anim);
    ST8(player + OWPLAYERAnim, anim);
}

Next owPlayer_turnTowardTarget_808FA38(void) {
    player_turn_toward_target();
    RETURN_TO_CALLER();
}

/* ── thunk_tailLoc808FA90_r0eq0_808FA7C ── */
/*
 * thunk_tailLoc808FA90_r0eq0_808FA7C is a pure thunk: it saves the caller's
 * preserved values and return address in a stack frame, then branches to the
 * routine at 0x0808FA90 with an argument of zero. That routine unwinds the
 * frame and returns straight to the thunk's caller, so the preserved values
 * come back unchanged. The frame has to be written to the real guest stack,
 * exactly as the original push does.
 */

/* Branch target of "b loc_808FA90" (0x0808FA90). */
#define TAIL_TARGET_808FA90 0x0808FA90u

/* register form: no C form exists. The caller's r4-r7 and return address are
 * not available as C values, yet they must be written to the real guest stack
 * because the tail callee pops them with pop {r4-r7,pc}; the transfer also goes
 * through the guest code address 0x0808FA90, for which no wrapper is
 * generated. */
static void enter_loc_808FA90_with_frame(void) {
    /* push {r4-r7,lr} */
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);

    /* mov r0, #0 — the single argument of the tail call */
    R0 = 0;

    /* b loc_808FA90. The callee's pop {r4-r7,pc} loads the saved return
     * address into PC, so control goes straight back to the thunk's caller
     * with r4-r7 restored. */
    GUEST_CALL_ADDR(TAIL_TARGET_808FA90);
}

/* Run the routine at 0x0808FA90 in its "argument zero" mode, as a tail call. */
void tail_call_loc_808FA90(void) {
    enter_loc_808FA90_with_frame();
}

/* thunk_tailLoc808FA90_r0eq0_808FA7C(r4, r5, r6, r7, r10, lr) -> r4 r5 r6 r7 (restored by the callee) */
Next thunk_tailLoc808FA90_r0eq0_808FA7C(void) {
    tail_call_loc_808FA90();
    RETURN_TO_CALLER();
}

/* ── sub_808FA84 ── */
/* register form: loc_808FA90 is the shared body of this routine. It takes this function's live
 * r4-r7 and ends by popping the {r4-r7,lr} frame built here, so the frame has to be on the guest
 * stack and the registers have to pass straight through. r4 and r5 results are left by the body.
 * Assumes GUEST_CALL returns correctly when the body pops the caller's lr from that frame. */
static void run_shared_body(u32 variant) {
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);
    R0 = variant;
    GUEST_CALL(loc_808FA90);
}

/* Entry point that runs the shared routine at loc_808FA90 with variant 1. */
Next sub_808FA84(void) {
    run_shared_body(1);
    RETURN_TO_CALLER();
}

/* ── sub_808FA8C ── */
/* Copies one record from a per-map frame table into the player's display fields.
 * table_select picks the table: 0 uses the 8-byte-stride table, 1 the first 6-byte-stride
 * table, anything else the second 6-byte-stride table. The row comes from the current map
 * group (0x85 uses row 3), and the column from the player's state byte at +0xE. */
void load_player_frame_data(u32 table_select) {
    Rec_load_player_frame_data_player *player = G(Rec_load_player_frame_data_player, owPlayerStatePtr_808F5D4);
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;

    /* Row index: special map group 0x85 always uses row 3, others read byte +5 of the game state. */
    u32 row;
    if (map_group == MAP_GROUP_OVERWORLD)
        row = 3;
    else
        row = game_state->MapNumber;

    u32 frame = player->unk_0E;     /* byte_200031E */

    /* Pick the table and the size of each frame entry for this selector. */
    u32 *table_base;
    u32 entry_stride;
    if (table_select == 0) {
        table_base = off_808FAE8;
        entry_stride = 8;
    } else if (table_select == 1) {
        table_base = off_808FAF8;
        entry_stride = 6;
    } else {
        table_base = off_808FB08;
        entry_stride = 6;
    }

    /* The table holds one pointer per row; that pointer leads to the frame list. */
    Rec_load_player_frame_data_record *record = G(Rec_load_player_frame_data_record, table_base[row] + entry_stride * frame);

    /* Copy the record's two halfwords and two bytes into the player state. */
    player->unk_12 = record->unk_00;
    player->unk_14 = record->unk_02;
    player->unk_0F = record->unk_04;
    player->unk_10 = record->unk_05;
}

/* sub_808FA8C: the head sets table selector 2, then falls into the shared body. */
Next sub_808FA8C(void) {
    load_player_frame_data(2);
    RETURN_TO_CALLER();
}

/* loc_808FA90: entered with r0 as the table selector; pops the frame pushed by the caller. */
Next loc_808FA90(void) {
    load_player_frame_data(R0);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── ow_endEventResetPlayer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool c, v; } call_ClearEventFlagFromImmediate_result_ow_endEventResetPlayer;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_ow_endEventResetPlayer call_ClearEventFlagFromImmediate_ow_endEventResetPlayer(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_ow_endEventResetPlayer){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6; } call_ow_spawnObject1BAtPlayer_result;
/* register form: generated wrapper: ow_spawnObject1BAtPlayer has no typed C interface yet */
static inline call_ow_spawnObject1BAtPlayer_result call_ow_spawnObject1BAtPlayer(void) {
    GUEST_CALL(ow_spawnObject1BAtPlayer);
    return (call_ow_spawnObject1BAtPlayer_result){ R4, R5, R6 };
}

/* register form: generated wrapper: ZeroOWPlayerNaviPaletteIndex has no typed C interface yet */
static inline void call_ZeroOWPlayerNaviPaletteIndex_ow_endEventResetPlayer(void) {
    GUEST_CALL(ZeroOWPlayerNaviPaletteIndex);
}

typedef struct { u32 r1, r2, r4, r5; bool c, v; } call_ow_seatPlayerForBusRide_result_ow_endEventResetPlayer;
/* register form: generated wrapper: ow_seatPlayerForBusRide has no typed C interface yet */
static inline call_ow_seatPlayerForBusRide_result_ow_endEventResetPlayer call_ow_seatPlayerForBusRide_ow_endEventResetPlayer(void) {
    GUEST_CALL(ow_seatPlayerForBusRide);
    return (call_ow_seatPlayerForBusRide_result_ow_endEventResetPlayer){ R1, R2, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_owPlayer_clearInteractionLocked_809e23c_result;
/* register form: generated wrapper: owPlayer_clearInteractionLocked_809e23c has no typed C interface yet */
static inline call_owPlayer_clearInteractionLocked_809e23c_result call_owPlayer_clearInteractionLocked_809e23c_ow_endEventResetPlayer(void) {
    GUEST_CALL(owPlayer_clearInteractionLocked_809e23c);
    return (call_owPlayer_clearInteractionLocked_809e23c_result){ R3 };
}

/* Clear the two end-of-event flags, reset the bus/interaction state, and zero
 * the player state byte at offset 0x1C. Returns the player state pointer,
 * which the original leaves in r1. */
static u32 end_event_reset_player(void) {
    call_ClearEventFlagFromImmediate_ow_endEventResetPlayer(0xB, EVENT_BE4);
    call_ClearEventFlagFromImmediate_ow_endEventResetPlayer(0xB, EVENT_BE5);
    call_ow_spawnObject1BAtPlayer();
    call_ZeroOWPlayerNaviPaletteIndex_ow_endEventResetPlayer();
    call_ow_seatPlayerForBusRide_ow_endEventResetPlayer();
    call_owPlayer_clearInteractionLocked_809e23c_ow_endEventResetPlayer();

    Rec_end_event_reset_player_player_state *player_state = G(Rec_end_event_reset_player_player_state, owPlayerStatePtr_808F5D4);
    player_state->unk_1C = 0;
    return (u32)(uintptr_t)player_state;
}

/* ow_endEventResetPlayer: r10 lr -> nz c v r0 r1 r2 r3 r4 r5 r6 lr
 * Returns r0 = 0 (flags N/Z set from it), r1 = player state pointer. */
Next ow_endEventResetPlayer(void) {
    R1 = end_event_reset_player();
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── e_checkAndClearEventBE7 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_e_checkAndClearEventBE7;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_e_checkAndClearEventBE7 call_TestEventFlagFromImmediate_e_checkAndClearEventBE7(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_e_checkAndClearEventBE7){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlagFromImmediate_result_e_checkAndClearEventBE7;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_e_checkAndClearEventBE7 call_ClearEventFlagFromImmediate_e_checkAndClearEventBE7(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_e_checkAndClearEventBE7){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event flag BE7 is addressed as bank 0x0B, index 0xE7 (the movflag EVENT_BE7 pair). */
#define EVENT_BE7_BANK  0x0B
#define EVENT_BE7_INDEX 0xE7

/* If EVENT_BE7 is set, clear it and return 0. Otherwise return 1 and leave it alone. */
static u32 check_and_clear_event_be7(void) {
    /* TestEventFlagFromImmediate: Z is set when the flag is clear */
    if (call_TestEventFlagFromImmediate_e_checkAndClearEventBE7(EVENT_BE7_BANK, EVENT_BE7_INDEX).z)
        return 1;
    call_ClearEventFlagFromImmediate_e_checkAndClearEventBE7(EVENT_BE7_BANK, EVENT_BE7_INDEX);
    return 0;
}

/* e_checkAndClearEventBE7(void) -> r0 (1 if the flag was clear, else 0 after clearing it) */
Next e_checkAndClearEventBE7(void) {
    R0 = check_and_clear_event_be7();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_tryFallDown4Tiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_ReadOWPlayerObjectCoords_result_owPlayer_tryFallDown4Tiles;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_owPlayer_tryFallDown4Tiles call_ReadOWPlayerObjectCoords_owPlayer_tryFallDown4Tiles(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_owPlayer_tryFallDown4Tiles){ R0, R1, R2 };
}

typedef struct { u32 r3, r7; } call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_owPlayer_tryFallDown4Tiles;
/* register form: generated wrapper: owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 has no typed C interface yet */
static inline call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_owPlayer_tryFallDown4Tiles call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_owPlayer_tryFallDown4Tiles(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188);
    return (call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_owPlayer_tryFallDown4Tiles){ R3, R7 };
}

/* register form: generated wrapper: owPlayer_setInteractionLocked_809e230 has no typed C interface yet */
static inline void call_owPlayer_setInteractionLocked_809e230_owPlayer_tryFallDown4Tiles(void) {
    GUEST_CALL(owPlayer_setInteractionLocked_809e230);
}

typedef struct { u32 r1, r3, r4, r5; } call_reqBBS_clearFlag_8140A0C_result_owPlayer_tryFallDown4Tiles;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result_owPlayer_tryFallDown4Tiles call_reqBBS_clearFlag_8140A0C_owPlayer_tryFallDown4Tiles(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result_owPlayer_tryFallDown4Tiles){ R1, R3, R4, R5 };
}

void reset_struct2000aa0_state(void);
/* generated wrapper: resetStruct2000aa0State_809E3B2 calls its typed function reset_struct2000aa0_state directly (C values, no guest registers) */
static inline void call_resetStruct2000aa0State_809E3B2_owPlayer_tryFallDown4Tiles(void) {
    reset_struct2000aa0_state();
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_owPlayer_tryFallDown4Tiles;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_owPlayer_tryFallDown4Tiles call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_owPlayer_tryFallDown4Tiles){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* owPlayer_tryFallDown4Tiles: 0808FB68-0808FBA0 THUMB, bn6f asm25.s:460
 *
 * Drops the player 4 tiles (0x40000 in 16.16 fixed point). If the new Y is still
 * positive, the player only moves there. Otherwise the fall ends: the player is
 * placed at Y 0, interaction is locked, the flag is cleared, the state is reset,
 * and the fall sound plays. Returns 0 if the player fell, 1 if not.
 */

#define OW_FALL_DISTANCE (4u << 16)  /* 4 tiles, 16.16 fixed point */
#define SFX_OW_FALL      0x1AE

/* Result of the function, plus the operands of a CMP that reproduce the
 * C and V flags the original leaves behind. */
typedef struct {
    u32 result;
    u32 cmp_lhs;
    u32 cmp_rhs;
} TryFallResult;

/* Picks CMP operands (lhs - rhs) whose carry and overflow match c and v. */
static TryFallResult make_try_fall_result(u32 result, bool c, bool v) {
    TryFallResult out;
    out.result = result;
    if (c) {
        if (v) {
            out.cmp_lhs = 0x80000000u; out.cmp_rhs = 1;
        } else {
            out.cmp_lhs = 1;           out.cmp_rhs = 0;
        }
    } else {
        if (v) {
            out.cmp_lhs = 0x7FFFFFFFu; out.cmp_rhs = 0xFFFFFFFFu;
        } else {
            out.cmp_lhs = 0;           out.cmp_rhs = 1;
        }
    }
    return out;
}

static TryFallResult try_fall_down_4_tiles(void) {
    call_ReadOWPlayerObjectCoords_result_owPlayer_tryFallDown4Tiles pos = call_ReadOWPlayerObjectCoords_owPlayer_tryFallDown4Tiles();
    u32 new_y = pos.r2 - OW_FALL_DISTANCE;

    /* Still above the floor: just move the player down. */
    if ((s32)new_y > 0) {
        call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_owPlayer_tryFallDown4Tiles(
            pos.r0, pos.r1, new_y);
        /* The compare against 0 leaves C set and V clear. */
        return make_try_fall_result(1, true, false);
    }

    /* Fall finished: place the player at Y 0 and run the fall-end effects. */
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_owPlayer_tryFallDown4Tiles(
        pos.r0, pos.r1, 0);
    call_owPlayer_setInteractionLocked_809e230_owPlayer_tryFallDown4Tiles();
    call_reqBBS_clearFlag_8140A0C_owPlayer_tryFallDown4Tiles();
    call_resetStruct2000aa0State_809E3B2_owPlayer_tryFallDown4Tiles();
    call_PlaySoundEffect_result_owPlayer_tryFallDown4Tiles sfx = call_PlaySoundEffect(SFX_OW_FALL, 0);
    return make_try_fall_result(0, sfx.c, sfx.v);
}

/* owPlayer_tryFallDown4Tiles() -> r0 (0 = fell, 1 = still falling) */
Next owPlayer_tryFallDown4Tiles(void) {
    TryFallResult r = try_fall_down_4_tiles();
    R0 = r.result;
    SET_FLAGS_CMP(r.cmp_lhs, r.cmp_rhs);  /* sets C and V as the original does */
    SET_FLAGS_NZ(R0);                     /* then N and Z from the MOV of the result */
    RETURN_TO_CALLER();
}

/* ── ow_spawnObject1BAtPlayer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; u32 z; } call_ReadOWPlayerObjectCoords_result_ow_spawnObject1BAtPlayer;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_ow_spawnObject1BAtPlayer call_ReadOWPlayerObjectCoords_ow_spawnObject1BAtPlayer(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_ow_spawnObject1BAtPlayer){ result.x, result.y, result.z };
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_ow_spawnObject1BAtPlayer(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

typedef struct { u32 r1, r2, r4, r6; bool c, v; } call_SpawnOverworldMapObject_result_ow_spawnObject1BAtPlayer;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_ow_spawnObject1BAtPlayer call_SpawnOverworldMapObject_ow_spawnObject1BAtPlayer(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_ow_spawnObject1BAtPlayer){ R1, R2, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawns overworld map object 0x1B at the player's position, facing the player's direction.
 * Returns the r4 and r6 values left by SpawnOverworldMapObject. */
#define OW_SPAWN_OBJECT_ID 0x1B

typedef struct {
    u32 r4;
    u32 r6;
} spawn_at_player_result;

static spawn_at_player_result spawn_object_1B_at_player(void) {
    call_ReadOWPlayerObjectCoords_result_ow_spawnObject1BAtPlayer pos = call_ReadOWPlayerObjectCoords_ow_spawnObject1BAtPlayer();
    u32 facing = call_GetOWPlayerFacingDirection_ow_spawnObject1BAtPlayer();
    call_SpawnOverworldMapObject_result_ow_spawnObject1BAtPlayer spawn =
        call_SpawnOverworldMapObject_ow_spawnObject1BAtPlayer(OW_SPAWN_OBJECT_ID, pos.x, pos.y, pos.z, facing);

    spawn_at_player_result result;
    result.r4 = spawn.r4;
    result.r6 = spawn.r6;
    return result;
}

/* ow_spawnObject1BAtPlayer: 0808FBA0-0808FBC0 THUMB.
 * The original pushes r5 before the spawn call and pops it afterwards, so r5 is
 * saved on entry and written back on return. */
Next ow_spawnObject1BAtPlayer(void) {
    u32 saved_r5 = R5;
    spawn_at_player_result result = spawn_object_1B_at_player();
    R4 = result.r4;
    R6 = result.r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── camera_snapToIndexedTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
/* generated wrapper: camera_writeUnk03_14_80301b2 calls its typed function set_camera_shake_and_source directly (C values, no guest registers) */
static inline void call_camera_writeUnk03_14_80301b2(u32 shakeEffectIndex, u32 positionSrcPtr) {
    set_camera_shake_and_source((u8)shakeEffectIndex, positionSrcPtr);
}

typedef struct { u32 r3; } call_SetCameraXYZ_result;
/* register form: generated wrapper: SetCameraXYZ has no typed C interface yet */
static inline call_SetCameraXYZ_result call_SetCameraXYZ(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCameraXYZ);
    return (call_SetCameraXYZ_result){ R3 };
}

/* Player-state fields: a table of stored camera targets, picked by an index byte.
 * Each coordinate list holds one s16 per target. */
#define PLAYER_STATE_TARGET_INDEX 0x0C
#define PLAYER_STATE_TARGET_X     0x40
#define PLAYER_STATE_TARGET_Y     0x46

#define CAMERA_SNAP_Z (0x40 << 16)  /* fixed camera height, 16.16 */

typedef struct {
    u32 y;  /* 16.16 */
    u32 z;  /* 16.16 */
} CameraSnapPos;

/* Move the camera straight to the stored target selected in the overworld player state.
 * unk is passed through unchanged to camera_writeUnk03_14_80301b2 as its second argument. */
static CameraSnapPos snap_camera_to_indexed_target(u32 unk) {
    u32 state = owPlayerStatePtr_808F5D4;

    call_camera_writeUnk03_14_80301b2(0, unk);

    u32 entry = LD8(state + PLAYER_STATE_TARGET_INDEX) * 2;
    u32 x = LDS16(state + PLAYER_STATE_TARGET_X + entry) << 16;
    u32 y = LDS16(state + PLAYER_STATE_TARGET_Y + entry) << 16;
    CameraSnapPos pos = { y, CAMERA_SNAP_Z };

    call_SetCameraXYZ(x, pos.y, pos.z);
    return pos;
}

/* camera_snapToIndexedTarget(r1) -> r1 = camera Y, r2 = camera Z, r3 from SetCameraXYZ; Z set */
Next camera_snapToIndexedTarget(void) {
    CameraSnapPos pos = snap_camera_to_indexed_target(R1);
    R1 = pos.y;
    R2 = pos.z;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── camera_loadMapCameraPos ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline void call_camera_writeUnk03_14_80301b2_camera_loadMapCameraPos(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
}

typedef struct { u32 r3; } call_SetCameraXYZ_result_camera_loadMapCameraPos;
/* register form: generated wrapper: SetCameraXYZ has no typed C interface yet */
static inline call_SetCameraXYZ_result_camera_loadMapCameraPos call_SetCameraXYZ_camera_loadMapCameraPos(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCameraXYZ);
    return (call_SetCameraXYZ_result_camera_loadMapCameraPos){ R3 };
}

/* byte_808FC24 holds one 4-byte entry per map: u16 camera X, u16 camera Y. */
#define MAP_CAMERA_POS_SIZE 4
/* Map group 0x85 uses entry 3 for all of its maps. */
#define FIXED_CAMERA_MAP_GROUP 0x85
#define FIXED_CAMERA_ENTRY 3

/* Put the camera at the current map's starting position (Z = 0).
 * unk is handed through to camera_writeUnk03_14_80301b2. Always returns 0. */
static u32 load_map_camera_pos(u32 unk) {
    GameState *game_state; u32 entry; Rec_byte_808FC24 *pos; u32 x, y;

    call_camera_writeUnk03_14_80301b2_camera_loadMapCameraPos(0, unk);

    game_state = eToolkit.GameStatePtr;
    if (game_state->MapGroup == FIXED_CAMERA_MAP_GROUP)
        entry = FIXED_CAMERA_ENTRY;
    else
        entry = game_state->MapNumber;

    /* the table's integer coordinates become 16.16 fixed point */
    pos = G(Rec_byte_808FC24, A_byte_808FC24 + entry * MAP_CAMERA_POS_SIZE);
    x = (u32)pos->unk_00 << 16;
    y = (u32)pos->unk_02 << 16;
    call_SetCameraXYZ_camera_loadMapCameraPos(x, y, 0);

    return 0;
}

/* camera_loadMapCameraPos(r1) -> r0 = 0; r1-r3 are left as the callees leave them */
Next camera_loadMapCameraPos(void) {
    R0 = load_map_camera_pos(R1);
    /* result 0 (N clear, Z set); C and V are clear from the table offset arithmetic */
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── ow_setPlayerStateEventFlag_808FC34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlag_result_sub_808FC34;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result_sub_808FC34 call_SetEventFlag_sub_808FC34(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result_sub_808FC34){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offset in the overworld player state of the byte that selects which event flag to set */
#define PLAYER_STATE_FLAG_INDEX 0xC

/* Set the event flag that corresponds to the player state's current index,
 * looked up in a table of 16-bit flag IDs.
 * Returns 0, the value the original leaves in r0 (callers see it in the N/Z flags). */
static u32 set_event_flag_for_player_state(void) {
    Rec_set_event_flag_for_player_state_playerState *playerState = G(Rec_set_event_flag_for_player_state_playerState, owPlayerStatePtr_808F5D4);
    u32 index = playerState->unk_0C;
    u32 eventFlag = byte_808FC50[index];

    call_SetEventFlag_sub_808FC34(eventFlag);
    return 0;
}

/* ow_setPlayerStateEventFlag_808FC34() -> nz; r1 and r3 are left as SetEventFlag leaves them */
Next ow_setPlayerStateEventFlag_808FC34(void) {
    u32 result = set_event_flag_for_player_state();
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── clearActiveEventFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlag_result;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result call_ClearEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offset in the overworld player state of the index of the active event flag. */
#define PLAYER_STATE_ACTIVE_FLAG_INDEX 0xC

/* Clear the event flag selected by the overworld player's current index
 * (looked up in a table of halfword flag IDs). Always returns 0. */
static u32 clear_active_event_flag(void) {
    Rec_clear_active_event_flag_player_state *player_state = G(Rec_clear_active_event_flag_player_state, owPlayerStatePtr_808F5D4);
    u32 flag_index = player_state->unk_0C;
    u32 flag_id = byte_808FC74[flag_index];

    call_ClearEventFlag(flag_id);
    return 0;
}

/* clearActiveEventFlag(r10) -> nz; r1 and r3 are left as ClearEventFlag set them */
Next clearActiveEventFlag(void) {
    u32 result = clear_active_event_flag();
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── clearScenarioEventFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flag_word, flag_mask; bool carry, overflow; } call_ClearEventFlag_result_clearScenarioEventFlag;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result_clearScenarioEventFlag call_ClearEventFlag_clearScenarioEventFlag(u32 flag_id) {
    R0 = flag_id;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result_clearScenarioEventFlag){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    SPECIAL_MAP_GROUP_clearScenarioEventFlag = 0x85,  /* this group ignores the map number */
    SPECIAL_MAP_GROUP_SLOT = 3                        /* and always uses this table entry */
};

/* Clear the scenario event flag belonging to the current map.
 * The flag id comes from a halfword table, normally indexed by map number.
 * Field names (Toolkit.GameStatePtr, GameState.MapGroup, GameState.MapNumber)
 * are assumed from bn6f_structs.h; check them against the header. */
static void clear_scenario_event_flag(void) {
    GameState *state = eToolkit.GameStatePtr;
    u32 slot;

    if (state->MapGroup == SPECIAL_MAP_GROUP_clearScenarioEventFlag)
        slot = SPECIAL_MAP_GROUP_SLOT;
    else
        slot = state->MapNumber;

    call_ClearEventFlag_clearScenarioEventFlag(byte_808FCA8[slot]);
}

/* clearScenarioEventFlag(r10 = toolkit) -> Z set; r1/r3 are left by ClearEventFlag */
Next clearScenarioEventFlag(void) {
    clear_scenario_event_flag();
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_setEventFlagForCurrentChapter ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result_first, result_second; bool carry, overflow; } call_SetEventFlag_result;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result call_SetEventFlag_ow_setEventFlagForCurrentChapter(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Table index used for the overworld map group */
enum {
    FIXED_ENTRY_INDEX = 3
};

/* Set the event flag that the table assigns to the current map.
 * The table is indexed by map number, except in the overworld map group, which always uses entry 3. */
static void set_event_flag_for_current_chapter(void) {
    GameState *state = eToolkit.GameStatePtr;
    u32 index;

    if (state->MapGroup == MAP_GROUP_OVERWORLD)
        index = FIXED_ENTRY_INDEX;
    else
        index = state->MapNumber;

    /* byte_808FCD8 holds one 16-bit event flag number per entry */
    call_SetEventFlag_ow_setEventFlagForCurrentChapter(byte_808FCD8[index]);
}

/* ow_setEventFlagForCurrentChapter(); the result registers are left as SetEventFlag leaves them */
Next ow_setEventFlagForCurrentChapter(void) {
    set_event_flag_for_current_chapter();
    SET_FLAGS_NZ(0); /* the original sets its return value to 0 */
    RETURN_TO_CALLER();
}

/* ── cutscene_endScenarioEffect_808FCE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 out_a, out_b, out_c, out_d, out_e, out_f, out_g, out_h, out_i, out_j, out_k; } call_endScenarioEffectMaybe_8003940_result;
/* register form: generated wrapper: endScenarioEffectMaybe_8003940 has no typed C interface yet */
static inline call_endScenarioEffectMaybe_8003940_result call_endScenarioEffectMaybe_8003940(u32 arg_a, u32 arg_b, u32 arg_c, u32 arg_d, u32 arg_e, u32 arg_f, u32 arg_g, u32 arg_h) {
    R2 = arg_a;
    R3 = arg_b;
    R4 = arg_c;
    R6 = arg_d;
    R8 = arg_e;
    R9 = arg_f;
    R11 = arg_g;
    R12 = arg_h;
    GUEST_CALL(endScenarioEffectMaybe_8003940);
    return (call_endScenarioEffectMaybe_8003940_result){ R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12 };
}

/* Run endScenarioEffectMaybe_8003940, then report zero (Z set, N clear) to the caller.
 * The original also sets a value of 1 before the call, but the callee does not read it.
 * The values the callee leaves behind stay where it put them. */
u32 end_scenario_effect(u32 arg_a, u32 arg_b, u32 arg_c, u32 arg_d, u32 arg_e, u32 arg_f, u32 arg_g, u32 arg_h) {
    call_endScenarioEffectMaybe_8003940(arg_a, arg_b, arg_c, arg_d, arg_e, arg_f, arg_g, arg_h);
    return 0;
}

Next cutscene_endScenarioEffect_808FCE4(void) {
    u32 result = end_scenario_effect(R2, R3, R4, R6, R8, R9, R11, R12);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── ow_startBeastOutHit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ow_startBeastOutHit(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* ow_startBeastOutHit -- overworld "Beast Out seized by a hit" kickoff.
 *
 * Writes two bytes into the overworld player object (the pointer at
 * owPlayerStatePtr_808F5D4, object base 0x2000310): the hit direction, looked up from the
 * direction the player is facing, and a 15-frame timer.  Then plays the hit
 * sound effect.  r2 is untouched by the original before the sound call, so it
 * goes straight through as PlaySoundEffect's second argument; r5 is saved and
 * restored, so it leaves as it entered. */

/* Field offsets in the overworld player object. */
#define PLAYER_HIT_DIR     0x18   /* byte_2000328: direction/pose for the hit */
#define PLAYER_HIT_TIMER   0x17   /* dword_2000324+3: countdown, 15 frames */

static u32 start_beast_out_hit(u32 soundArg2, u32 savedR5) {
    Rec_start_beast_out_hit_player *player = G(Rec_start_beast_out_hit_player, owPlayerStatePtr_808F5D4);

    /* byte_808FD14 maps facing direction -> hit direction (5,5,7,7,1,1,3,3). */
    u32 facing = call_GetOWPlayerFacingDirection();
    u32 hitDir = byte_808FD14[facing];

    player->unk_18 = hitDir;
    player->unk_17 = 0xF;

    call_PlaySoundEffect_ow_startBeastOutHit(SOUND_HIT_6B, soundArg2);

    return savedR5;   /* r5 is only scratch here; the original pops it back */
}

Next ow_startBeastOutHit(void) {
    R1 = A_byte_808FD14;      /* the original leaves the table address in r1 going into the sound call */
    R5 = start_beast_out_hit(R2, R5);
    SET_FLAGS_NZ(0);          /* movs r0, #0 before the return */
    RETURN_TO_CALLER();
}

/* ── owPlayer_stepOnce_808FD1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_ReadOWPlayerObjectCoords_result_sub_808FD1C;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_808FD1C call_ReadOWPlayerObjectCoords_sub_808FD1C(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_808FD1C){ R0, R1 };
}

typedef struct { u32 r3, r7; } call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_sub_808FD1C;
/* register form: generated wrapper: owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 has no typed C interface yet */
static inline call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_sub_808FD1C call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_sub_808FD1C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188);
    return (call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_sub_808FD1C){ R3, R7 };
}

/* owPlayer_stepOnce_808FD1C: Advance the overworld player one step.
 * Decrements a per-move counter; if it reaches zero the player stops.
 * Otherwise reads the player's current (x,y), shifts them by the step
 * distance in the facing direction, and commits the new position via
 * the copyCoords routine.
 *
 * Outputs: nz (moved 0/1), r2 (copy flag), r3/r7 (from callee).
 * r4/r5 are scratch in the original (restored by pop → preserved). */

#define OW_STEP_DISTANCE   (8u << 16)    /* 0x00080000 coordinate shift */
#define OW_COPY_FLAG       (0x40u << 16) /* 0x00400000 passed as r2 to callee */
#define OW_COUNTER_OFF     0x17          /* move-remaining byte in state block */
#define OW_DIRECTION_OFF   0x18          /* facing-direction byte in state block */

struct OWMoveResult {
    u32 moved;   /* 0 = stopped (nz → Z set), 1 = stepped */
    u32 r2;      /* OW_COPY_FLAG on move, else entry value */
    u32 r3;      /* from callee on move, else entry value */
    u32 r7;      /* from callee on move, else entry value */
};

static struct OWMoveResult ow_player_step(u32 r2_in, u32 r3_in, u32 r7_in) {
    struct OWMoveResult res = { 0, r2_in, r3_in, r7_in };

    /* Load the state-block pointer from the global indirection. */
    Rec_ow_player_step_state *state = G(Rec_ow_player_step_state, owPlayerStatePtr_808F5D4);

    /* Decrement the remaining-move counter; stop when it hits zero. */
    u8 counter = state->unk_17;
    counter -= 1;
    state->unk_17 = counter;
    if (counter == 0)
        return res;

    /* Read current world coordinates (r10 is the implicit player context). */
    call_ReadOWPlayerObjectCoords_result_sub_808FD1C coords = call_ReadOWPlayerObjectCoords_sub_808FD1C();
    u32 x = coords.r0;
    u32 y = coords.r1;

    /* Offset by step distance in the facing direction:
     * 1 → +x,  3 → +y,  5 → −x,  other → −y */
    u8 dir = state->unk_18;
    if (dir == 1)      x += OW_STEP_DISTANCE;
    else if (dir == 3) y += OW_STEP_DISTANCE;
    else if (dir == 5) x -= OW_STEP_DISTANCE;
    else               y -= OW_STEP_DISTANCE;

    res.moved = 1;
    res.r2 = OW_COPY_FLAG;

    /* Commit the new position (returns r3, r7 used as status). */
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result_sub_808FD1C out =
        call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_sub_808FD1C(x, y, res.r2);

    res.r3 = out.r3;
    res.r7 = out.r7;
    return res;
}

/* owPlayer_stepOnce_808FD1C(r10, lr) → nz, r2, r3, r7 */
Next owPlayer_stepOnce_808FD1C(void) {
    struct OWMoveResult res = ow_player_step(R2, R3, R7);
    R2 = res.r2;
    R3 = res.r3;
    R7 = res.r7;
    SET_FLAGS_NZ(res.moved);
    RETURN_TO_CALLER();
}

/* ── weather_requestMapParams_808FD64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: req_setFourParams has no typed C interface yet */
static inline void call_req_setFourParams(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(req_setFourParams);
}

/* Per-map parameter table: three 8-byte entries of four halfwords each, read from
 * byte_808FD98. The selected entry's halfwords are passed to req_setFourParams in
 * the high halves of r0-r3 (the "lsl #16" packing the original uses). */
#define MAP_PARAM_TABLE   A_byte_808FD98
#define MAP_PARAM_STRIDE  8
#define UNDERGROUND_MAP_INDEX 3

/* Load the four halfwords for the current map and hand them to req_setFourParams.
 * r2/r3 afterwards are whatever req_setFourParams leaves there (they are this
 * function's outputs, produced by the callee itself). */
void request_map_params(Toolkit *toolkit)
{
    GameState *gameState = toolkit->GameStatePtr;

    u32 index;
    if (gameState->MapGroup == MAP_GROUP_OVERWORLD)
        index = UNDERGROUND_MAP_INDEX;
    else
        index = gameState->MapNumber;

    Rec_byte_808FD98 *entry = G(Rec_byte_808FD98, MAP_PARAM_TABLE + index * MAP_PARAM_STRIDE);
    call_req_setFourParams((u32)entry->unk_00     << 16,
                           (u32)entry->unk_02 << 16,
                           (u32)entry->unk_04 << 16,
                           (u32)entry->unk_06 << 16);
}

/* weather_requestMapParams_808FD64(r10 = toolkit) -> r2 r3 left by req_setFourParams */
Next weather_requestMapParams_808FD64(void) {
    request_map_params(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── weatherComp_init_808FDC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n; } call_TestEventFlagFromImmediate_result_weatherComp_init_808FDC0;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_weatherComp_init_808FDC0 call_TestEventFlagFromImmediate_weatherComp_init_808FDC0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_weatherComp_init_808FDC0){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord_weatherComp_init_808FDC0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R2, R3 };
}

void clear_work_area_clearWorkArea_808FE64(void);
/* generated wrapper: clearWorkArea_808FE64 calls its typed function clear_work_area_clearWorkArea_808FE64 directly (C values, no guest registers) */
static inline void call_clearWorkArea_808FE64(void) {
    clear_work_area_clearWorkArea_808FE64();
}

typedef struct { u32 r2, r4, r5; } call_ClearEventFlagRangeFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagRangeFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagRangeFromImmediate_result call_ClearEventFlagRangeFromImmediate(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(ClearEventFlagRangeFromImmediate);
    return (call_ClearEventFlagRangeFromImmediate_result){ R2, R4, R5 };
}

/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_weatherComp_init_808FDC0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r3; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R3 };
}

typedef struct { u32 r5, r7; } call_spawnOverworldMapObjects1aLoop_result;
/* register form: generated wrapper: spawnOverworldMapObjects1aLoop has no typed C interface yet */
static inline call_spawnOverworldMapObjects1aLoop_result call_spawnOverworldMapObjects1aLoop(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(spawnOverworldMapObjects1aLoop);
    return (call_spawnOverworldMapObjects1aLoop_result){ R5, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_ow_spawnMapObject1b_result_weatherComp_init_808FDC0;
/* register form: generated wrapper: ow_spawnMapObject1b has no typed C interface yet */
static inline call_ow_spawnMapObject1b_result_weatherComp_init_808FDC0 call_ow_spawnMapObject1b_weatherComp_init_808FDC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_spawnMapObject1b);
    return (call_ow_spawnMapObject1b_result_weatherComp_init_808FDC0){ R2, R3, R4, R5, R6, R7 };
}

void init_ai_chip_queue_slot(void);
/* generated wrapper: battle_initAIChipQueueSlot calls its typed function init_ai_chip_queue_slot directly (C values, no guest registers) */
static inline void call_battle_initAIChipQueueSlot(void) {
    init_ai_chip_queue_slot();
}

typedef struct { u32 r2; } call_spawnSevenOverworldMapObjects_result;
/* register form: generated wrapper: spawnSevenOverworldMapObjects has no typed C interface yet */
static inline call_spawnSevenOverworldMapObjects_result call_spawnSevenOverworldMapObjects(void) {
    GUEST_CALL(spawnSevenOverworldMapObjects);
    return (call_spawnSevenOverworldMapObjects_result){ R2 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_initScenarioEffect_8003914_result;
/* register form: generated wrapper: initScenarioEffect_8003914 has no typed C interface yet */
static inline call_initScenarioEffect_8003914_result call_initScenarioEffect_8003914(u32 r0) {
    R0 = r0;
    GUEST_CALL(initScenarioEffect_8003914);
    return (call_initScenarioEffect_8003914_result){ R2, R4, R5, R6, R7 };
}

void bbs_request_scene(void);
/* generated wrapper: bbs_requestOnEventBE4_809003C calls its typed function bbs_request_scene directly (C values, no guest registers) */
static inline void call_bbs_requestOnEventBE4_809003C_weatherComp_init_808FDC0(void) {
    bbs_request_scene();
}

/* Event flags, as (group, index) pairs for the *EventFlagFromImmediate functions */
#define WEATHER_FLAG_GROUP        0x0B
#define FLAG_BE0                  0xE0
#define FLAG_BE9                  0xE9    /* first of 6 flags cleared on reset */
#define FLAG_BF2                  0xF2
#define FLAG_BF4                  0xF4    /* first of 7 flags cleared on reset */
#define FLAG_STATE_INITIALIZED    0xFB    /* when set, the saved state is kept */

/* Fields of the 0x60-byte work area pointed to by off_808FDB8 */
#define WORK_SIZE                 0x60
#define oWork_Byte04              (A_byte_2000314 - 0x2000310)
#define oWork_Byte08              (A_byte_2000318 - 0x2000310)
#define oWork_Byte16              (A_dword_2000324 + 2 - 0x2000310)
#define oWork_Word20              (A_dword_2000330 - 0x2000310)

/* Put the persistent work area and its event flags back to their starting values */
static void reset_weather_state(u32 work) {
    call_ZeroFillByWord_weatherComp_init_808FDC0(off_808FDB8[0], WORK_SIZE);
    call_clearWorkArea_808FE64();

    ST8(work + oWork_Byte04, 0xFF);
    ST32(work + oWork_Word20, 0xFF);
    ST8(work + oWork_Byte08, 1);
    ST8(work + oWork_Byte16, 3);

    call_ClearEventFlagRangeFromImmediate(WEATHER_FLAG_GROUP, FLAG_BF4, 7);
    call_ClearEventFlagRangeFromImmediate(WEATHER_FLAG_GROUP, FLAG_BE9, 6);
    call_ClearEventFlagFromImmediate_weatherComp_init_808FDC0(WEATHER_FLAG_GROUP, FLAG_BF2);
    call_SetEventFlagFromImmediate(WEATHER_FLAG_GROUP, FLAG_BE0);
}

/* Initialize the weather component: reset its state if needed, then spawn its
 * overworld objects and effects. r4 is handed on to the first spawn loop. */
static void init_weather_comp(u32 r4) {
    u32 work = off_808FDB8[0];

    /* Z clear means the flag is set */
    if (call_TestEventFlagFromImmediate_weatherComp_init_808FDC0(WEATHER_FLAG_GROUP, FLAG_STATE_INITIALIZED).z)
        reset_weather_state(work);

    call_clearWorkArea_808FE64();
    u32 spawn_r5 = call_spawnOverworldMapObjects1aLoop(r4, work).r5;
    call_ow_spawnMapObject1b_weatherComp_init_808FDC0(spawn_r5);
    call_battle_initAIChipQueueSlot();
    call_spawnSevenOverworldMapObjects();
    call_initScenarioEffect_8003914(1);
    call_bbs_requestOnEventBE4_809003C_weatherComp_init_808FDC0();
}

/* weatherComp_init_808FDC0(r4) -> r1 r2 r3 r7 as left by the callees; r5 is kept */
Next weatherComp_init_808FDC0(void) {
    u32 caller_r5 = R5;
    init_weather_comp(R4);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── ow_initBus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_ow_spawnMapObject1b_result_ow_initBus;
/* register form: generated wrapper: ow_spawnMapObject1b has no typed C interface yet */
static inline call_ow_spawnMapObject1b_result_ow_initBus call_ow_spawnMapObject1b_ow_initBus(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_spawnMapObject1b);
    return (call_ow_spawnMapObject1b_result_ow_initBus){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4; } call_bbs_requestOnEventBE4_809003C_result;
/* register form: generated wrapper: bbs_requestOnEventBE4_809003C has no typed C interface yet */
static inline call_bbs_requestOnEventBE4_809003C_result call_bbs_requestOnEventBE4_809003C(void) {
    GUEST_CALL(bbs_requestOnEventBE4_809003C);
    return (call_bbs_requestOnEventBE4_809003C_result){ R3, R4 };
}

typedef struct { u32 r1, r2, r3, r7, r8, r9, r10, r11, r12; } call_sub_809032C_result;
/* register form: generated wrapper: ow_endScenarioEffect1IfActive_809032C has no typed C interface yet */
static inline call_sub_809032C_result call_sub_809032C(u32 r2, u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ow_endScenarioEffect1IfActive_809032C);
    return (call_sub_809032C_result){ R1, R2, R3, R7, R8, R9, R10, R11, R12 };
}

#define BUS_STATE_SIZE 0x60                                   /* bytes cleared on a fresh start */
#define oBusState_SpawnParam (A_dword_2000330 - 0x2000310)    /* word at +0x20 */

/* Set up the overworld bus state and spawn its map objects.
 * The state block is cleared first unless event flag BFB is set.
 * r8, r9, r11 and r12 are only handed on to ow_endScenarioEffect1IfActive_809032C.
 * Returns caller_r5 unchanged: the original saves and restores r5 around the work. */
static u32 init_overworld_bus(u32 caller_r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    Rec_read_map_entry_objPtr *bus_state = G(Rec_read_map_entry_objPtr, off_808FDB8[0]);

    if (call_TestEventFlagFromImmediate(EVENT_BFB >> 8, EVENT_BFB & 0xFF).z)    /* flag clear */
        call_ZeroFillByWord(off_808FDB8[0], BUS_STATE_SIZE);

    ST32((u32)(uintptr_t)bus_state + oBusState_SpawnParam, 0xFF);

    call_ow_spawnMapObject1b_result_ow_initBus spawned = call_ow_spawnMapObject1b_ow_initBus((u32)(uintptr_t)bus_state);
    call_bbs_requestOnEventBE4_809003C_result requested = call_bbs_requestOnEventBE4_809003C();
    call_sub_809032C(spawned.r2, requested.r3, requested.r4, spawned.r6, r8, r9, r11, r12);

    return caller_r5;
}

/* ow_initBus(r8, r9, r11, r12 passed through) -> r5 preserved; other outputs come from ow_endScenarioEffect1IfActive_809032C */
Next ow_initBus(void) {
    R5 = init_overworld_bus(R5, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── clearWorkArea_808FE64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_808FE64(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum { WORK_AREA_SIZE = 0x80 };

/* Clear the work area whose address is stored in dword_808FDBC. */
void clear_work_area_clearWorkArea_808FE64(void) {
    u32 area = dword_808FDBC;
    call_ZeroFillByWord_sub_808FE64(area, WORK_AREA_SIZE);
}

Next clearWorkArea_808FE64(void) {
    clear_work_area_clearWorkArea_808FE64();
    RETURN_TO_CALLER();
}

/* ── cutsceneWeather_update_808FE74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 fade_slot_active, fade_slot_arg1, fade_slot_arg2; bool z, n, c, v; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 check_ring_capture(u32 weather_comp_ptr, u32 event_flag_base);
typedef struct { Rec_spawn_object_near_player_weather *weather_component; bool z; } call_weatherComp_checkRingCapture_809019C_result;
/* generated wrapper: weatherComp_checkRingCapture_809019C calls its typed function check_ring_capture directly (C values, no guest registers) */
static inline call_weatherComp_checkRingCapture_809019C_result call_weatherComp_checkRingCapture_809019C(Rec_spawn_object_near_player_weather *weather_comp_ptr) {
    u32 result = check_ring_capture((u32)(uintptr_t)weather_comp_ptr, A_eToolkit);
    return (call_weatherComp_checkRingCapture_809019C_result){ weather_comp_ptr, result == 0 };
}

typedef struct { bool z, n; } call_weatherComp_layOrbTrail_809005C_result;
/* register form: generated wrapper: weatherComp_layOrbTrail_809005C has no typed C interface yet */
static inline call_weatherComp_layOrbTrail_809005C_result call_weatherComp_layOrbTrail_809005C(u32 r5) {
    R5 = r5;
    GUEST_CALL(weatherComp_layOrbTrail_809005C);
    return (call_weatherComp_layOrbTrail_809005C_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void spawn_object_near_player(Rec_spawn_object_near_player_weather *weather);
/* generated wrapper: weatherComp_spawnObject1DNearPlayer_80900C8 calls its typed function spawn_object_near_player directly (C values, no guest registers) */
static inline Rec_spawn_object_near_player_weather *call_weatherComp_spawnObject1DNearPlayer_80900C8(Rec_spawn_object_near_player_weather *weather) {
    spawn_object_near_player(weather);
    return weather;
}

typedef struct { u32 script_id, script_param, script_extra_a, script_extra_b, state_a, state_b, state_c, state_d, state_e; } call_weatherComp_pickScript_8090104_result;
/* register form: generated wrapper: weatherComp_pickScript_8090104 has no typed C interface yet */
static inline call_weatherComp_pickScript_8090104_result call_weatherComp_pickScript_8090104(Rec_spawn_object_near_player_weather *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(weatherComp_pickScript_8090104);
    return (call_weatherComp_pickScript_8090104_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12 };
}

typedef struct { u32 script_slot_a, script_slot_b, script_slot_c; bool z, n; } call_StartCutscene_result;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result call_StartCutscene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result){ R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Per-frame update of the cutscene weather controller.
 * Once the screen fade has finished, it checks whether a ring was captured.
 * If none was, it lays the orb trail and, when the trail asks for it, spawns
 * object 0x1D near the player. Then it picks a cutscene script and starts it
 * if one was chosen. */
static void update_cutscene_weather(void) {
    Rec_spawn_object_near_player_weather *weather_component = G(Rec_spawn_object_near_player_weather, off_808FDB8[0]);    /* weather component state */

    /* IsScreenFadeActive: Z set while the fade is still running */
    if (call_IsScreenFadeActive().z)
        return;

    call_weatherComp_checkRingCapture_809019C_result capture =
        call_weatherComp_checkRingCapture_809019C(weather_component);
    weather_component = capture.weather_component;

    if (capture.z) {
        /* No ring captured: lay the trail, then maybe spawn the object */
        if (!call_weatherComp_layOrbTrail_809005C((u32)(uintptr_t)weather_component).z)
            weather_component = call_weatherComp_spawnObject1DNearPlayer_80900C8(weather_component);
    }

    call_weatherComp_pickScript_8090104_result pick =
        call_weatherComp_pickScript_8090104(weather_component);
    if (pick.script_id != 0)
        call_StartCutscene(pick.script_id, pick.script_param);
}

/* cutsceneWeather_update_808FE74(toolkit) -> (callee results left in the
 * output registers)
 * The original saves and restores its callee-saved registers, so the two
 * values changed by the callees' wrappers are restored before returning. */
Next cutsceneWeather_update_808FE74(void) {
    u32 saved_preserved_a = R4;
    u32 saved_preserved_b = R5;
    update_cutscene_weather();
    R4 = saved_preserved_a;
    R5 = saved_preserved_b;
    RETURN_TO_CALLER();
}

/* ── battle_runBattleFrameForCyberWorld_808FEA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_battleObject_togglePlayerAllyLockout_object *battleObject_togglePlayerAllyLockout(Rec_battleObject_togglePlayerAllyLockout_object *object);
/* generated wrapper: battleObject_togglePlayerAllyLockout_808FF44 calls its typed function battleObject_togglePlayerAllyLockout directly (C values, no guest registers) */
static inline Rec_battleObject_togglePlayerAllyLockout_object *call_battleObject_togglePlayerAllyLockout_808FF44(Rec_battleObject_togglePlayerAllyLockout_object *object) {
    return battleObject_togglePlayerAllyLockout(object);
}

void run_ai_dispatch(void);
/* generated wrapper: battle_callAIDispatch_8046818 calls its typed function run_ai_dispatch directly (C values, no guest registers) */
static inline void call_battle_callAIDispatch_8046818(void) {
    run_ai_dispatch();
}

typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; } call_battleObject_updateSpriteGfxForAll_8046854_result;
/* register form: generated wrapper: battleObject_updateSpriteGfxForAll_8046854 has no typed C interface yet */
static inline call_battleObject_updateSpriteGfxForAll_8046854_result call_battleObject_updateSpriteGfxForAll_8046854(void) {
    GUEST_CALL(battleObject_updateSpriteGfxForAll_8046854);
    return (call_battleObject_updateSpriteGfxForAll_8046854_result){ R2, R3, R8, R9, R10, R11, R12 };
}

/* One battle frame of the Cyber World overlay.
 *
 * The frame logic only applies in the Cyber World maps (map group 0x83,
 * or group 0x85 map 2).  There it re-applies the player-ally lockout,
 * dispatches enemy AI, and refreshes every object's sprite graphics.
 *
 * The callees trash r4-r7 (and r5 in particular is repointed by
 * togglePlayerAllyLockout), which is why the original pushes them; the
 * adapter saves and restores them around the typed call.  r8-r12 are
 * outputs: on the early-exit paths the original leaves them untouched,
 * on the full path they are whatever updateSpriteGfxForAll leaves. */
struct CyberFrameRegs {
    u32 r8, r9, r10, r11, r12;
};

static struct CyberFrameRegs runCyberWorldFrame(Toolkit *toolkit, u32 r8, u32 r9,
                                                u32 r10, u32 r11, u32 r12)
{
    struct CyberFrameRegs out;
    out.r8 = r8;
    out.r9 = r9;
    out.r10 = r10;
    out.r11 = r11;
    out.r12 = r12;

    GameState *gameState = toolkit->GameStatePtr;
    u32 mapGroup  = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;

    /* Only run in the Cyber World maps. */
    if (mapGroup != 0x83 && (mapGroup != MAP_GROUP_OVERWORLD || mapNumber != 2))
        return out;

    /* Cyber World state handle from the pointer table. */
    Rec_battleObject_togglePlayerAllyLockout_object *stateHandle = G(Rec_battleObject_togglePlayerAllyLockout_object, off_808FDB8[0]);

    /* Re-apply the ally lockout; the callee repoints r5 to the state
     * struct it worked on, and that value is what the byte below reads. */
    Rec_battleObject_togglePlayerAllyLockout_object *state = call_battleObject_togglePlayerAllyLockout_808FF44(stateHandle);

    /* byte_2000315 (state+5): when set, skip AI dispatch this frame. */
    if (state->unk_05 != 0)
        return out;

    call_battle_callAIDispatch_8046818();

    call_battleObject_updateSpriteGfxForAll_8046854_result gfx =
        call_battleObject_updateSpriteGfxForAll_8046854();
    out.r8  = gfx.r8;
    out.r9  = gfx.r9;
    out.r10 = gfx.r10;
    out.r11 = gfx.r11;
    out.r12 = gfx.r12;
    return out;
}

Next battle_runBattleFrameForCyberWorld_808FEA4(void) {
    /* Save r4-r7: the callees clobber them, the original push/pop keeps
     * them intact for the caller. */
    u32 saveR4 = R4, saveR5 = R5, saveR6 = R6, saveR7 = R7;

    struct CyberFrameRegs out =
        runCyberWorldFrame(G(Toolkit, R10), R8, R9, R10, R11, R12);

    R4 = saveR4, R5 = saveR5, R6 = saveR6, R7 = saveR7;

    R8 = out.r8, R9 = out.r9, R10 = out.r10, R11 = out.r11, R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── spawnOverworldMapObjects1aLoop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_spawn_getEncounterTableByte_result;
/* register form: generated wrapper: spawn_getEncounterTableByte has no typed C interface yet */
static inline call_spawn_getEncounterTableByte_result call_spawn_getEncounterTableByte(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(spawn_getEncounterTableByte);
    return (call_spawn_getEncounterTableByte_result){ R0 };
}

typedef struct { u32 r6; } call_SpawnOverworldMapObject_result_spawnOverworldMapObjects1aLoop;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_spawnOverworldMapObjects1aLoop call_SpawnOverworldMapObject_spawnOverworldMapObjects1aLoop(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_spawnOverworldMapObjects1aLoop){ R6 };
}

/* Spawn at least one type 0x1A object, even if the encounter count is zero. */
static void spawn_overworld_map_objects_1a(u32 encounter, u32 context) {
    u32 count = call_spawn_getEncounterTableByte(encounter, context).r0;
    u32 index = 0;

    do {
        call_SpawnOverworldMapObject_spawnOverworldMapObjects1aLoop(0x1A, 0, 0, 0x40u << 16, index);
        ++index;
    } while ((s32)index < (s32)count);
}

Next spawnOverworldMapObjects1aLoop(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    spawn_overworld_map_objects_1a(R4, R5);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── spawn_getEncounterTableByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlagFromImmediate_result_spawn_getEncounterTableByte;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_spawn_getEncounterTableByte call_TestEventFlagFromImmediate_spawn_getEncounterTableByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_spawn_getEncounterTableByte){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Encounter table: the spawn byte is read from one of four rows of dword_808FF2C.
 * Map group 0x85 always uses row 3; other maps use their map number as the row.
 * The byte is stored at spawn+0xA. If the EVENT_BFB flag is not set, it is also
 * stored at spawn+0xB. Returns the byte. */
static u32 spawn_encounter_table_byte(Rec_spawn_encounter_table_byte_spawn_ptr *spawn_ptr) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 row;
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD)
        row = 3;
    else
        row = game_state->MapNumber;

    u32 table_byte = dword_808FF2C[row];
    spawn_ptr->unk_0A = table_byte;

    /* TestEventFlagFromImmediate(EVENT_BFB): Z set means the flag is not set */
    if (call_TestEventFlagFromImmediate_spawn_getEncounterTableByte(0xB, 0xFB).z)
        spawn_ptr->unk_0B = table_byte;
    return table_byte;
}

/* Entry from the game's call: r5 = spawn entry. Returns the table byte in r0.
 * r4 is never written here, so it keeps its entry value as the original's pop does. */
Next spawn_getEncounterTableByte(void) {
    R0 = spawn_encounter_table_byte(G(Rec_spawn_encounter_table_byte_spawn_ptr, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* Shared tail: the callers already pushed {r4,lr}. r0 passes through unchanged and
 * the flags are left alone, so nothing here sets them. */
static u32 spawn_tail_keep_r0(u32 table_byte) {
    return table_byte;
}

/* Jumped to from the shared body: pop {r4,lr} and return with r0 and the flags unchanged. */
Next locret_808FF26(void) {
    R0 = spawn_tail_keep_r0(R0);
    RETURN_POP_FRAME(1u << 4);
}

/* ── battle_initAIChipQueueSlot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
work_area_init_result do_work_area_init(void);
/* generated wrapper: initWorkArea5_80468BA calls its typed function do_work_area_init directly (C values, no guest registers) */
static inline void call_initWorkArea5_80468BA(void) {
    do_work_area_init();
}

AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
/* generated wrapper: battleObject_initAIChipQueueSlot_80468C6 calls its typed function init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6 directly (C values, no guest registers) */
static inline void call_battleObject_initAIChipQueueSlot_80468C6_battle_initAIChipQueueSlot(u32 owner, u32 index, u32 data) {
    init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(owner, index, data);
}

/* battle_initAIChipQueueSlot: 0808FF30-0808FF44 THUMB, bn6f asm25.s:1026
 * Initializes the work area, then clears the AI chip queue slot with zero arguments.
 * r7 is left as the callee left it. */
void init_ai_chip_queue_slot(void) {
    call_initWorkArea5_80468BA();
    call_battleObject_initAIChipQueueSlot_80468C6_battle_initAIChipQueueSlot(0, 0, 0);
}

/* Thin entry point: no arguments are read, and r7 comes from the callee. */
Next battle_initAIChipQueueSlot(void) {
    init_ai_chip_queue_slot();
    RETURN_TO_CALLER();
}

/* ── battleObject_togglePlayerAllyLockout_808FF44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PetMenuFlagTest test_pet_menu_flag(u32 mask);
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline bool call_TestPETMenuDataFlag(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return result.result == 0;
}

work_area_init_result do_work_area_init(void);
/* generated wrapper: initWorkArea5_80468BA calls its typed function do_work_area_init directly (C values, no guest registers) */
static inline void call_sub_80468BA(void) {
    do_work_area_init();
}

AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
/* generated wrapper: battleObject_initAIChipQueueSlot_80468C6 calls its typed function init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6 directly (C values, no guest registers) */
static inline void call_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data) {
    init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(owner, index, data);
}

/* Toggle the ally lockout state of the player's battle object (byte at +5).
 * If the PET menu data flag is set, lock the ally out (store 1).
 * Otherwise, if the ally was locked out, clear its AI chip queue and
 * unlock it (store 0); if it was already unlocked, do nothing. */
Rec_battleObject_togglePlayerAllyLockout_object *battleObject_togglePlayerAllyLockout(Rec_battleObject_togglePlayerAllyLockout_object *object) {
    /* TestPETMenuDataFlag: Z clear when the flag is set */
    if (!call_TestPETMenuDataFlag(1)) {
        ST8((u32)(uintptr_t)object + 5, 1);
    } else if (LD8((u32)(uintptr_t)object + 5) != 0) {
        call_sub_80468BA();
        call_battleObject_initAIChipQueueSlot_80468C6(0, 0, 0);
        ST8((u32)(uintptr_t)object + 5, 0);
    }
    return object;
}

/* battleObject_togglePlayerAllyLockout_808FF44(r5 = battle object) -> r5
 * The object pointer is passed through unchanged; only the flag byte is written. */
Next battleObject_togglePlayerAllyLockout_808FF44(void) {
    R5 = (u32)(uintptr_t)battleObject_togglePlayerAllyLockout(G(Rec_battleObject_togglePlayerAllyLockout_object, R5));
    RETURN_TO_CALLER();
}

/* ── spawnSevenOverworldMapObjects ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r6; } call_SpawnOverworldMapObject_result_spawnSevenOverworldMapObjects;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_spawnSevenOverworldMapObjects call_SpawnOverworldMapObject_spawnSevenOverworldMapObjects(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_spawnSevenOverworldMapObjects){ R2, R3, R4, R6 };
}

/* Spawn seven overworld map objects of type 0x1C, all at position (0, 0, 0).
 *
 * The loop counter lives in guest r4, which is also the fifth argument to
 * SpawnOverworldMapObject; whatever that call leaves in r4 is what the
 * original's "add r4, #1" increments, so the next count is taken from the
 * call's r4 result. SpawnOverworldMapObject trashes r5, which is why the
 * original wraps every call in push/pop {r5}, and the whole routine saves
 * r4 (and its return address) with push {r4,lr}. Both saves go through the
 * guest stack so the caller's r4/r5 survive and the memory writes match. */
static u32 spawn_seven_overworld_map_objects(void) {
    /* register form: guest r4/r5 must keep their caller's values across
     * call_SpawnOverworldMapObject_spawnSevenOverworldMapObjects, whose callee leaves its own r4/r5 behind;
     * the original keeps them on the guest stack (push {r4,lr}, push {r5}),
     * so the saves and restores have to touch the guest registers/SP directly. */
    SP -= 8;
    ST32(SP, R4);
    ST32(SP + 4, LR);

    u32 lastSpawnR2 = 0;
    u32 count = 0;

    do {
        SP -= 4;
        ST32(SP, R5);

        call_SpawnOverworldMapObject_result_spawnSevenOverworldMapObjects spawn =
            call_SpawnOverworldMapObject_spawnSevenOverworldMapObjects(0x1C, 0, 0, 0, count);

        R5 = LD32(SP);              /* pop {r5} */
        SP += 4;

        lastSpawnR2 = spawn.r2;
        count = spawn.r4 + 1;       /* add r4, #1 on the r4 the callee left */
    } while ((s32)count < 7);       /* cmp r4, #7; blt */

    R4 = LD32(SP);                  /* pop {r4} (the return address is not
                                     * needed: lr is a clobber and the
                                     * framework returns to the caller
                                     * itself) */
    SP += 8;

    return lastSpawnR2;
}

/* spawnSevenOverworldMapObjects: inputs lr, outputs r2; r4/r5/r6 preserved. */
Next spawnSevenOverworldMapObjects(void) {
    R2 = spawn_seven_overworld_map_objects();
    RETURN_TO_CALLER();
}

/* ── checkObjectField20Zero_808FF8C ── */
/* Tests whether the object's timer field (oBattleObject_Timer) is zero.
 * Returns true when it is zero, so the adapter sets Z clear in that case. */
bool field_is_zero(BattleObject *object_ptr) {
    return object_ptr->TimerAndTimer2 == 0;
}

/* checkObjectField20Zero_808FF8C(object pointer in the R5 register) -> nz */
Next checkObjectField20Zero_808FF8C(void) {
    bool empty = field_is_zero(G(BattleObject, R5));
    SET_FLAGS_NZ(empty);
    RETURN_TO_CALLER();
}

/* ── ow_spawnMapObject1b ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_getAreaTableEntry_808FFC0_result;
/* register form: generated wrapper: getAreaTableEntry_808FFC0 has no typed C interface yet */
static inline call_getAreaTableEntry_808FFC0_result call_getAreaTableEntry_808FFC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(getAreaTableEntry_808FFC0);
    return (call_getAreaTableEntry_808FFC0_result){ R0, R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r5, r6; bool c, v; } call_SpawnOverworldMapObject_result;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result call_SpawnOverworldMapObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result){ R1, R2, R3, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_spawnMapObject1b: spawns overworld map object 0x1B for the area table entry
 * at r5, then writes the entry's fourth byte (r3) into the new object's +5 field.
 * The original restores r4, r5 and r6 from the stack and sets r0 = 0; the spawn
 * call's C and V flags are left as they are. */
typedef struct {
    u32 r0;
    u32 r4;
    u32 r5;
    u32 r6;
} SpawnMapObject1bResult;

static SpawnMapObject1bResult spawn_map_object_1b(u32 entry, u32 savedR4, u32 savedR6) {
    call_getAreaTableEntry_808FFC0_result area = call_getAreaTableEntry_808FFC0(entry);

    /* Spawn object 0x1B at the entry's position; r3 = 0x40 << 16 as in the original. */
    call_SpawnOverworldMapObject_result spawned =
        call_SpawnOverworldMapObject(0x1B, area.r0, area.r1, 0x40u << 16, area.r2);

    /* The spawn returns the new object in r5; store the entry's r3 byte at +5. */
    ST8(spawned.r5 + 5, area.r3);

    /* The original restores r4, r5 and r6 to their values on entry. */
    SpawnMapObject1bResult result;
    result.r0 = 0;
    result.r4 = savedR4;
    result.r5 = entry;
    result.r6 = savedR6;
    return result;
}

/* 0808FF9C: r5 -> r0 = 0, r4/r5/r6 unchanged; N/Z from r0 = 0, C/V from the spawn call. */
Next ow_spawnMapObject1b(void) {
    SpawnMapObject1bResult res = spawn_map_object_1b(R5, R4, R6);
    R0 = res.r0;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── getAreaTableEntry_808FFC0 ── */
/* Map-entry lookup: pick one of four per-area tables based on the current map
 * group (map group 0x85 always uses the last slot), index it by the byte at
 * [r5,#0xE] (entries are 8 bytes), and return the entry's two halfwords
 * (already shifted so the caller can sign-extend with ASR #16) and two bytes.
 * Inputs:  r5 = object whose +0xE field selects the entry, r10 = toolkit
 * Outputs: r0 = entry+0 (halfword<<16), r1 = entry+2 (halfword<<16),
 *          r2 = entry+4 (byte), r3 = entry+6 (byte) */

typedef struct {
    u32 half0;   /* entry+0, halfword shifted left 16 */
    u32 half1;   /* entry+2, halfword shifted left 16 */
    u32 byte0;   /* entry+4 */
    u32 byte1;   /* entry+6 */
} MapEntryValues;

static MapEntryValues read_map_entry(Rec_read_map_entry_objPtr *objPtr, Toolkit *toolkit)
{
    GameState *gameState = toolkit->GameStatePtr;
    u32 index;

    if (gameState->MapGroup == MAP_GROUP_OVERWORLD)
        index = 3;                          /* fixed table slot for this map group */
    else
        index = gameState->MapNumber;         /* otherwise the game state byte selects the table */

    u32 entry = off_808FFF4[index];
    entry += objPtr->unk_0E * 8;         /* entries are 8 bytes apart */

    MapEntryValues v;
    v.half0 = LD16(entry) << 16;
    v.half1 = LD16(entry + 2) << 16;
    v.byte0 = LD8(entry + 4);
    v.byte1 = LD8(entry + 6);
    return v;
}

Next getAreaTableEntry_808FFC0(void) {
    MapEntryValues v = read_map_entry(G(Rec_read_map_entry_objPtr, R5), G(Toolkit, R10));
    R0 = v.half0;
    R1 = v.half1;
    R2 = v.byte0;
    R3 = v.byte1;
    RETURN_TO_CALLER();
}

/* ── weatherComp_checkTrigger70_8090004 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_player_script_trigger_reqBBS_81409E4(Toolkit *toolkit);
/* generated wrapper: reqBBS_81409E4 calls its typed function check_player_script_trigger_reqBBS_81409E4 directly (C values, no guest registers) */
static inline u32 call_reqBBS_81409E4_weatherComp_checkTrigger70_8090004(void) {
    return check_player_script_trigger_reqBBS_81409E4(&eToolkit);
}

/* BBS request IDs of the ten weather requests; request ID minus the first one is the weather index (0..9). */
#define WEATHER_REQUEST_FIRST 0x70
#define WEATHER_REQUEST_LAST  0x79

/* Weather component trigger check (0x08090004).
 * Asks the BBS request helper for the current request ID (returned in r0;
 * the call is fed r10 and leaves r1-r3, r10, r11 set for the caller, with
 * r4-r9/r12 preserved). Request IDs WEATHER_REQUEST_FIRST..WEATHER_REQUEST_LAST
 * pick weather 0..9, which is written to the object at [r5+0xE]; anything else
 * selects nothing.
 * Returns whether a weather was selected (the caller tests the Z flag). */
static bool weatherComp_checkTrigger70(Rec_weatherComp_checkTrigger70_weatherObj *weatherObj)
{
    s32 requestId = call_reqBBS_81409E4_weatherComp_checkTrigger70_8090004();

    if (requestId < WEATHER_REQUEST_FIRST || requestId > WEATHER_REQUEST_LAST)
        return false;

    weatherObj->unk_0E = requestId - WEATHER_REQUEST_FIRST;
    return true;
}

Next weatherComp_checkTrigger70_8090004(void)
{
    bool triggered = weatherComp_checkTrigger70(G(Rec_weatherComp_checkTrigger70_weatherObj, R5));
    SET_FLAGS_NZ(triggered);
    RETURN_TO_CALLER();
}

/* ── weatherComp_checkTrigger60_8090020 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_player_script_trigger_reqBBS_81409E4(Toolkit *toolkit);
/* generated wrapper: reqBBS_81409E4 calls its typed function check_player_script_trigger_reqBBS_81409E4 directly (C values, no guest registers) */
static inline u32 call_reqBBS_81409E4_weatherComp_checkTrigger60_8090020(void) {
    return check_player_script_trigger_reqBBS_81409E4(&eToolkit);
}

/* Result codes 0x60..0x69 are touch-trigger hits; the hit's offset within the range
 * becomes the weather component's new state. */
enum {
    TRIGGER_CODE_FIRST = 0x60,
    TRIGGER_CODE_LAST = 0x69,
};

/* Weather component "trigger 60" check.
 *
 * Queries reqBBS_81409E4 for a result code. When the code falls in the
 * TRIGGER_CODE_FIRST..TRIGGER_CODE_LAST range, it is a trigger hit: store
 * code - TRIGGER_CODE_FIRST as the component's new state byte and report a hit.
 * Otherwise the incoming flag is returned unchanged ("not triggered"). */
static u32 weatherComp_checkTrigger60_impl(u32 flag, Rec_weatherComp_checkTrigger60_impl_state_obj *state_obj) {
    u32 code = call_reqBBS_81409E4_weatherComp_checkTrigger60_8090020();

    if (code >= TRIGGER_CODE_FIRST && code <= TRIGGER_CODE_LAST) {
        state_obj->unk_0E = code - TRIGGER_CODE_FIRST;
        flag = 1;
    }
    return flag;
}

/* r4 = result flag seed, r5 = component state object -> r0 and nz = result, r4 preserved
 * (r1/r2/r3/r9/r10/r11/r12 pass through from reqBBS_81409E4's call) */
Next weatherComp_checkTrigger60_8090020(void) {
    R0 = weatherComp_checkTrigger60_impl(R4, G(Rec_weatherComp_checkTrigger60_impl_state_obj, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── bbs_requestOnEventBE4_809003C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flag_bit_mask, flag_byte_address; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_sub_809003C;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_809003C call_TestEventFlagFromImmediate_sub_809003C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_809003C){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: gameState_setUnk09_8001172 has no typed C interface yet */
static inline void call_gameState_setUnk09_8001172(u32 r0) {
    R0 = r0;
    GUEST_CALL(gameState_setUnk09_8001172);
}

/* Typed function for the BBS request flag (event byte 0x17, flag 0x7). */
void set_event_flag_e17_b0_f7(void);

/* The "play sound effect" helper at loc_809E306 lives inside another function,
 * so the tool provides neither a typed wrapper nor an A_ label macro for it.
 * Call it through its code address instead (THUMB destination, bit 0 set). */
#define LOC_809E306_ADDR 0x0809E307u

/* bl loc_809E306 with the sound id as its argument. */
static void play_sound_loc_809E306(u32 sound_id) {
    R0 = sound_id;
    /* register form: bl through a code address (local label, no wrapper) */
    GUEST_CALL_ADDR(LOC_809E306_ADDR);
}

/* Story event BE4: bank 0x0B, flag 0xE4. */
#define EVENT_BE4_BANK_bbs_requestOnEventBE4_809003C 0x0B
#define EVENT_BE4_FLAG 0xE4

/* Sound effect played when the BBS mailbox request is raised. */
#define SOUND_MAILBOX 4
/* Game state substate entered when the BBS request is raised. */
#define GAME_STATE_SUBSTATE_BBS 3

/* BBS request hook: once the BE4 story event flag is set, play the mailbox
 * sound, put the game state into the BBS substate and raise the BBS request flag.
 * Nothing happens while the event flag is still clear. */
void bbs_request_scene(void) {
    /* TestEventFlagFromImmediate leaves Z set when the flag is clear. */
    if (call_TestEventFlagFromImmediate_sub_809003C(EVENT_BE4_BANK_bbs_requestOnEventBE4_809003C, EVENT_BE4_FLAG).z)
        return;

    play_sound_loc_809E306(SOUND_MAILBOX);
    call_gameState_setUnk09_8001172(GAME_STATE_SUBSTATE_BBS);
    set_event_flag_e17_b0_f7();         /* raise BBS request e17b0f7 */
}

/* bbs_requestOnEventBE4_809003C: sets no registers itself; the callees leave
 * their own results and flags are clobbered only. */
Next bbs_requestOnEventBE4_809003C(void) {
    bbs_request_scene();
    RETURN_TO_CALLER();
}

/* ── weatherComp_layOrbTrail_809005C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_weatherComp_layOrbTrail_809005C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

bool field_is_zero(BattleObject *object_ptr);
/* generated wrapper: checkObjectField20Zero_808FF8C calls its typed function field_is_zero directly (C values, no guest registers) */
static inline bool call_sub_808FF8C(BattleObject *object_ptr) {
    bool result = field_is_zero(object_ptr);
    return result == 0;
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_weatherComp_layOrbTrail_809005C(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

void clear_work_area_clearWorkArea_808FE64(void);
/* generated wrapper: clearWorkArea_808FE64 calls its typed function clear_work_area_clearWorkArea_808FE64 directly (C values, no guest registers) */
static inline void call_sub_808FE64(void) {
    clear_work_area_clearWorkArea_808FE64();
}

PlayerCoordsCheck check_player_coords_differ(void);
/* generated wrapper: ow_checkPlayerPosChanged_8090308 calls its typed function check_player_coords_differ directly (C values, no guest registers) */
static inline bool call_sub_8090308(void) {
    PlayerCoordsCheck result = check_player_coords_differ();
    return result.differs == 0;
}

/* Event flag bank/offset pairs (from movflag expansions) */
#define EVENT_BE4_BANK  0xB
#define EVENT_BE4_OFF   0xE4
#define EVENT_BE5_BANK  0xB
#define EVENT_BE5_OFF   0xE5
#define EVENT_PET_DISABLED_BANK  0x17
#define EVENT_PET_DISABLED_OFF   7
#define EVENT_1739_BANK  0x17
#define EVENT_1739_OFF   0x39

/*
 * Orb trail component logic.
 * Returns the value that becomes the caller's r0 / sets nz on return:
 *   0  = trail not completed (various early-exit conditions)
 *   1  = trail fully completed (all decrements used up)
 *   other = value returned by ow_checkPlayerPosChanged_8090308 on partial completion
 */
static u32 orb_trail_logic(BattleObject *battle_ptr, Toolkit *toolkit) {
    /* Must have the BE4 "trail ready" event flag set */
    if (call_TestEventFlagFromImmediate_weatherComp_layOrbTrail_809005C(EVENT_BE4_BANK, EVENT_BE4_OFF))
        return 0;

    /* Additional per-battle gate check */
    if (call_sub_808FF8C(battle_ptr))
        return 0;

    u16 timer = LD16((uintptr_t)battle_ptr + 6);

    /*
     * If the timer has expired (>= 250) or the B/A button (bit 0) is not
     * pressed, take the "reset / start trail" path.
     */
    if (timer >= 0xFA ||
        !(toolkit->JoypadPtr->Held & 1)) {
        battle_ptr->CurState = 1;          /* trail active */

        if (LD16((uintptr_t)battle_ptr + 6) == 0)   /* nothing to reset */
            return 0;

        ST16((uintptr_t)battle_ptr + 6, 0);         /* clear the countdown timer */
        call_ClearEventFlagFromImmediate_weatherComp_layOrbTrail_809005C(EVENT_BE5_BANK, EVENT_BE5_OFF);
        call_ClearEventFlagFromImmediate_weatherComp_layOrbTrail_809005C(EVENT_PET_DISABLED_BANK, EVENT_PET_DISABLED_OFF);
        call_ClearEventFlagFromImmediate_weatherComp_layOrbTrail_809005C(EVENT_1739_BANK, EVENT_1739_OFF);
        call_sub_808FE64();              /* commit state */
        return 0;
    }

    /* Button pressed while timer active → decrement the trail counter */
    bool sub_res = call_sub_8090308();
    if (sub_res)
        return 0;                        /* ow_checkPlayerPosChanged_8090308 signalled failure */

    /* r4 is the original's result register (mov r4, #0 at entry, mov r4, #1 on completion);
     * ow_checkPlayerPosChanged_8090308 restores it, so sub_res.r4 would be the caller's stale R4. */
    u32 result = 0;

    u32 decremented = battle_ptr->CurState - 1;
    battle_ptr->CurState = decremented;

    if (decremented != 0)
        return result;                   /* more trail frames remaining */

    /* All frames used up – reset counter and signal completion */
    battle_ptr->CurState = 5;
    return 1;
}

/* weatherComp_layOrbTrail_809005C(r5 = battle ptr, r10 = toolkit) -> nz */
Next weatherComp_layOrbTrail_809005C(void) {
    R0 = orb_trail_logic(G(BattleObject, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── weatherComp_spawnObject1DNearPlayer_80900C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; u32 z; } call_ReadOWPlayerObjectCoords_result_weatherComp_spawnObject1DNearPlayer_80900C8;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_weatherComp_spawnObject1DNearPlayer_80900C8 call_ReadOWPlayerObjectCoords_weatherComp_spawnObject1DNearPlayer_80900C8(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_weatherComp_spawnObject1DNearPlayer_80900C8){ result.x, result.y, result.z };
}

typedef struct { u32 r2, r4, r6; } call_SpawnOverworldMapObject_result_weatherComp_spawnObject1DNearPlayer_80900C8;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_weatherComp_spawnObject1DNearPlayer_80900C8 call_SpawnOverworldMapObject_weatherComp_spawnObject1DNearPlayer_80900C8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_weatherComp_spawnObject1DNearPlayer_80900C8){ R2, R4, R6 };
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_weatherComp_spawnObject1DNearPlayer_80900C8(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

enum {
    NEARBY_OBJECT_TYPE = 0x1D,     /* overworld map object spawned by this routine */
    NEARBY_OBJECT_OFFSET = 0x20,   /* distance from the player on each axis */
    OFFSET_SPAWN_COUNT = 6         /* u16 in the weather component: objects spawned so far */
};

static void set_event_flag(u32 flag) {
    call_SetEventFlagFromImmediate_weatherComp_spawnObject1DNearPlayer_80900C8(flag >> 8, flag & 0xFF);
}

/* Spawn one map object next to the player, count it in the weather component,
 * then set the three related event flags (including "PET disabled"). */
void spawn_object_near_player(Rec_spawn_object_near_player_weather *weather) {
    call_ReadOWPlayerObjectCoords_result_weatherComp_spawnObject1DNearPlayer_80900C8 player = call_ReadOWPlayerObjectCoords_weatherComp_spawnObject1DNearPlayer_80900C8();
    u32 x = player.x + NEARBY_OBJECT_OFFSET;
    u32 y = player.y - NEARBY_OBJECT_OFFSET;
    u32 z = player.z - NEARBY_OBJECT_OFFSET;
    u32 spawn_count = weather->unk_06;

    /* The count is passed in r4, and the increment applies to the r4 handed back. */
    call_SpawnOverworldMapObject_result_weatherComp_spawnObject1DNearPlayer_80900C8 spawned =
        call_SpawnOverworldMapObject_weatherComp_spawnObject1DNearPlayer_80900C8(NEARBY_OBJECT_TYPE, x, y, z, spawn_count);
    weather->unk_06 = spawned.r4 + 1;

    set_event_flag(EVENT_BE5);
    set_event_flag(EVENT_PET_DISABLED);
    set_event_flag(EVENT_1739);
}

/* weatherComp_spawnObject1DNearPlayer_80900C8(r5 = weather component) -> r5 (unchanged) */
Next weatherComp_spawnObject1DNearPlayer_80900C8(void) {
    u32 weather = R5;
    spawn_object_near_player(G(Rec_spawn_object_near_player_weather, weather));
    R5 = weather;
    RETURN_TO_CALLER();
}

/* ── weatherComp_pickScript_8090104 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r8, r9, r10, r11, r12; bool z, n; } call_weatherComp_checkTrigger70_8090004_result;
/* register form: generated wrapper: weatherComp_checkTrigger70_8090004 has no typed C interface yet */
static inline call_weatherComp_checkTrigger70_8090004_result call_weatherComp_checkTrigger70_8090004(u32 r5) {
    R5 = r5;
    GUEST_CALL(weatherComp_checkTrigger70_8090004);
    return (call_weatherComp_checkTrigger70_8090004_result){ R1, R2, R3, R4, R5, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r8, r9, r10, r11, r12; bool z, n; } call_weatherComp_checkTrigger60_8090020_result;
/* register form: generated wrapper: weatherComp_checkTrigger60_8090020 has no typed C interface yet */
static inline call_weatherComp_checkTrigger60_8090020_result call_weatherComp_checkTrigger60_8090020(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(weatherComp_checkTrigger60_8090020);
    return (call_weatherComp_checkTrigger60_8090020_result){ R1, R2, R3, R4, R5, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r3, r4, r5; bool z, n; } call_checkCurrentMapEventFlag_80902DC_result;
/* register form: generated wrapper: checkCurrentMapEventFlag_80902DC has no typed C interface yet */
static inline call_checkCurrentMapEventFlag_80902DC_result call_checkCurrentMapEventFlag_80902DC(void) {
    GUEST_CALL(checkCurrentMapEventFlag_80902DC);
    return (call_checkCurrentMapEventFlag_80902DC_result){ R1, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

bool field_is_zero(BattleObject *object_ptr);
/* generated wrapper: checkObjectField20Zero_808FF8C calls its typed function field_is_zero directly (C values, no guest registers) */
static inline bool call_checkObjectField20Zero_808FF8C(BattleObject *object_ptr) {
    bool result = field_is_zero(object_ptr);
    return result == 0;
}

typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlagFromImmediate_result_weatherComp_pickScript_8090104;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_weatherComp_pickScript_8090104 call_TestEventFlagFromImmediate_weatherComp_pickScript_8090104(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_weatherComp_pickScript_8090104){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; } call_SetOWPlayerNaviPaletteIndex_result;
/* register form: generated wrapper: SetOWPlayerNaviPaletteIndex has no typed C interface yet */
static inline call_SetOWPlayerNaviPaletteIndex_result call_SetOWPlayerNaviPaletteIndex(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerNaviPaletteIndex);
    return (call_SetOWPlayerNaviPaletteIndex_result){ R3 };
}

typedef struct { u32 r1, r3, r4; bool z, n; } call_weatherComp_findRingCapture_80901EC_result;
/* register form: generated wrapper: weatherComp_findRingCapture_80901EC has no typed C interface yet */
static inline call_weatherComp_findRingCapture_80901EC_result call_weatherComp_findRingCapture_80901EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(weatherComp_findRingCapture_80901EC);
    return (call_weatherComp_findRingCapture_80901EC_result){ R1, R3, R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* weatherComp_pickScript_8090104: choose the weather-component script for the object in r5.
 * Returns the script address in r0. Each callee's returned r4/r5 is carried forward,
 * as the original does through those registers. */

static u32 pick_script(u32 obj) {
    /* Gate 1: trigger 70. Z set means "go on to trigger 60". */
    call_weatherComp_checkTrigger70_8090004_result t70 = call_weatherComp_checkTrigger70_8090004(obj);
    u32 r4 = t70.r4;
    obj = t70.r5;
    if (!t70.z)
        return A_byte_808F668;

    /* Gate 2: trigger 60. */
    call_weatherComp_checkTrigger60_8090020_result t60 = call_weatherComp_checkTrigger60_8090020(r4, obj);
    r4 = t60.r4;
    obj = t60.r5;
    if (!t60.z)
        return A_byte_808F67C;

    /* Gate 3: a set map event flag ends the pick with the current r4. */
    call_checkCurrentMapEventFlag_80902DC_result map = call_checkCurrentMapEventFlag_80902DC();
    r4 = map.r4;
    obj = map.r5;
    if (!map.z)
        return r4;

    /* Object field 0x20 non-zero: EVENT_BF2 must be set, else use the BF2 script. */
    bool field = call_checkObjectField20Zero_808FF8C(G(BattleObject, obj));
    if (!field) {
        /* movflag EVENT_BF2 -> r0 = 0x0B, r1 = 0xF2 */
        call_TestEventFlagFromImmediate_result_weatherComp_pickScript_8090104 bf2 = call_TestEventFlagFromImmediate_weatherComp_pickScript_8090104(0x0B, 0xF2);
        if (bf2.z)
            return A_byte_808F728;
    }

    /* EVENT_BE6 set: count down the navi-palette timer at obj+0x16. */
    /* movflag EVENT_BE6 -> r0 = 0x0B, r1 = 0xE6 */
    call_TestEventFlagFromImmediate_result_weatherComp_pickScript_8090104 be6 = call_TestEventFlagFromImmediate_weatherComp_pickScript_8090104(0x0B, 0xE6);
    if (!be6.z) {
        u32 timer = LD8(obj + 0x16) - 1;
        ST8(obj + 0x16, timer);
        if (timer == 0) {
            /* Timer finished: reset the state byte at +0x0E and reload the timer. */
            ST8(obj + 0x0E, 0);
            ST8(obj + 0x16, 3);
            return A_byte_808F690;
        }
        /* Palette index counts down from 3 as the timer runs down. */
        u32 palette = 3 - timer;
        ST8(obj + 0x1C, palette);
        call_SetOWPlayerNaviPaletteIndex(palette);
        return A_weatherCompBeastOutScript_808F6EC;
    }

    /* Ring capture check. */
    call_weatherComp_findRingCapture_80901EC_result ring = call_weatherComp_findRingCapture_80901EC(obj);
    r4 = ring.r4;
    if (!ring.z)
        return A_byte_808F748;

    /* Mark the ring as pending (0xFF at +0x0B) only if it is currently clear. */
    if (LD8(obj + 0x0B) != 0)
        return r4;
    ST8(obj + 0x0B, 0xFF);
    return A_byte_808F788;
}

/* sub_8090104 entry: r5 = object pointer -> r0 = script address.
 * The original starts with r4 = 0 and restores r4/r5 on return (push/pop),
 * so r4 is zeroed for the first callee and both are restored afterwards. */
Next weatherComp_pickScript_8090104(void) {
    u32 saved_r4 = R4;
    Rec_spawn_object_near_player_weather *saved_r5 = G(Rec_spawn_object_near_player_weather, R5);
    R4 = 0;
    R0 = pick_script((u32)(uintptr_t)saved_r5);
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)saved_r5;
    RETURN_TO_CALLER();
}

/* ── weatherComp_checkRingCapture_809019C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_weatherComp_checkRingCapture_809019C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

bool is_position_in_tornado_ring(u32 object, u32 slot);
/* generated wrapper: weatherComp_isTornadoInRing_809022C calls its typed function is_position_in_tornado_ring directly (C values, no guest registers) */
static inline bool call_weatherComp_isTornadoInRing_809022C(u32 slot, Rec_spawn_object_near_player_weather *object) {
    bool result = is_position_in_tornado_ring((u32)(uintptr_t)object, slot);
    return ((u32)result) == 0;
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_weatherComp_checkRingCapture_809019C(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

/* Check if any tornado in a ring has not yet been captured.
 * For each ring with a tornado whose "processed" flag is clear, set its
 * "captured" flag and decrement the remaining-capture counter.
 * Returns 1 if a capture occurred, 0 otherwise. */
u32 check_ring_capture(u32 weather_comp_ptr, u32 event_flag_base) {
    /* Gate: only act when event flag 0xBE8 is set. */
    bool gate = call_TestEventFlagFromImmediate_weatherComp_checkRingCapture_809019C(0xB, 0xE8);
    if (gate)
        return 0;

    u32 found = 0;
    u32 ring = 0;
    /* The ring count is only checked after each pass, so ring 0 is always examined. */
    do {
        /* Skip rings with no tornado. */
        bool t = call_weatherComp_isTornadoInRing_809022C(ring, G(Rec_spawn_object_near_player_weather, weather_comp_ptr));
        if (t)
            continue;

        /* Skip rings whose "processed" event flag is already set. */
        u32 processed_flag = byte_8090226[ring];
        bool pf = call_TestEventFlag_weatherComp_checkRingCapture_809019C(processed_flag);
        if (!pf)
            continue;

        /* Capture this ring: set its "captured" event flag. */
        u32 captured_flag = byte_8090220[ring];
        call_SetEventFlag(captured_flag);
        found = 1;

        /* Decrement remaining captures; stop when exhausted. */
        u32 remaining = LD8(weather_comp_ptr + 0xB) - 1;
        ST8(weather_comp_ptr + 0xB, remaining);
        if (remaining == 0)
            break;
    } while ((s32)++ring < (s32)LD8(weather_comp_ptr + 0xA));

    return found;
}

/* weatherComp_checkRingCapture_809019C(r5 = weather comp ptr, r10) -> r5, nz */
Next weatherComp_checkRingCapture_809019C(void) {
    u32 found = check_ring_capture(R5, R10);
    R5 = R5;
    SET_FLAGS_NZ(found);
    RETURN_TO_CALLER();
}

/* ── weatherComp_findRingCapture_80901EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
typedef struct { u32 mask; u32 address; bool z; } call_TestEventFlag_result;
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline call_TestEventFlag_result call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (call_TestEventFlag_result){ result.mask, result.address, (result.value & result.mask) == 0 };
}

/* Weather computer ring-capture check.
 *
 * Scans the three "ring captured" event flags stored as halfwords in the table
 * at byte_8090220. The first flag that is set has its index (0..2) written to
 * state->unk_0C and the function reports "found"; if none is set, unk_0C
 * stays 0 and the function reports "not found".
 *
 * The original leaves the mask and address values from its last TestEventFlag
 * call behind, so the last call's values are returned for the adapter to restore.
 */
typedef struct {
    u32 found;            /* 1 if a ring-capture flag was set (drives the N/Z output) */
    u32 last_mask;        /* mask and address as the last TestEventFlag call left them */
    u32 last_address;
    u32 unchanged_input;  /* the input value the original saves and restores with push/pop */
} find_ring_capture_result;

#define RING_CAPTURE_FLAG_COUNT 3

static find_ring_capture_result find_ring_capture(Rec_find_ring_capture_state *state, u32 unchanged_input) {
    find_ring_capture_result res;

    state->unk_0C = 0;
    res.found = 0;
    res.last_mask = 0;
    res.last_address = 0;

    for (u32 i = 0; i < RING_CAPTURE_FLAG_COUNT; i++) {
        u16 flag = byte_8090220[i];
        call_TestEventFlag_result f = call_TestEventFlag(flag);
        res.last_mask = f.mask;
        res.last_address = f.address;
        if (!f.z) {                 /* Z clear: this flag is set */
            res.found = 1;
            state->unk_0C = i;
            break;
        }
    }

    res.unchanged_input = unchanged_input;
    return res;
}

/* Adapter: reads the state pointer and the saved input, writes back the results and flags. */
Next weatherComp_findRingCapture_80901EC(void) {
    find_ring_capture_result res = find_ring_capture(G(Rec_find_ring_capture_state, R5), R4);
    R4 = res.unchanged_input;
    R1 = res.last_mask;
    R3 = res.last_address;
    SET_FLAGS_NZ(res.found);
    RETURN_TO_CALLER();
}

/* ── weatherComp_isTornadoInRing_809022C ── */
#define TORNADO_RING_MAX_POINTS 0x19
#define TORNADO_RING_Y_TABLE    0x3C  /* offset of the y coordinates after the x coordinates */

/* Is tracked position `slot` of the weather object inside the tornado ring?
 * Ray cast towards +x: count the ring edges that cross the position's y, using each
 * edge's start point for the x test. An odd count means inside.
 * The object holds the ring's point count at +6, the crossing counter at +9,
 * x positions at +0x40 and y positions at +0x46. All coordinates are signed. */
bool is_position_in_tornado_ring(u32 object, u32 slot) {
    s16 *ring = G(s16, off_808FDB8[((A_dword_808FDBC - 0x808FDB8)) / sizeof(*off_808FDB8)]);
    s32 i = 0;
    s32 point_count;

    ST8(object + 9, 0);

    do {
        s32 x = LDS16(object + (slot << 1) + 0x40) - 0x14;
        s32 start_x = ring[i];

        if (x <= start_x) {
            s32 y = LDS16(object + (slot << 1) + 0x46);
            s32 start_y = ring[i + 30];
            bool above_start = y > start_y;

            /* The edge ends at the next point, wrapping back to the first one. */
            s32 next = i + 1;
            s32 last = TORNADO_RING_MAX_POINTS - 1;
            s32 count = LD16(object + 6);
            if (count < TORNADO_RING_MAX_POINTS)
                last = count - 1;
            if (i >= last)
                next = 0;

            s32 end_y = ring[next + 30];
            bool above_end = y > end_y;

            if (above_start != above_end)
                ST8(object + 9, LD8(object + 9) + 1);
        }

        point_count = LD16(object + 6);
        if (point_count >= TORNADO_RING_MAX_POINTS)
            point_count = TORNADO_RING_MAX_POINTS;
        i++;
    } while (i < point_count);

    return (LD8(object + 9) & 1) != 0;
}

/* weatherComp_isTornadoInRing_809022C(r0 = position slot, r5 = weather object) -> Z clear if inside */
Next weatherComp_isTornadoInRing_809022C(void) {
    bool inside = is_position_in_tornado_ring(R5, R0);
    SET_FLAGS_NZ((u32)inside);
    RETURN_TO_CALLER();
}

/* ── checkCurrentMapEventFlag_80902DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlag_result_sub_80902DC;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_sub_80902DC call_TestEventFlag_sub_80902DC(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_sub_80902DC){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Flag-ID lookup table for the current map: one u16 flag id per map number,
 * indexed after doubling (each entry is a halfword). */
#define MAP_FLAG_TABLE byte_8090300
/* Map group 0x85 ignores the map number and always uses table entry 3. */
#define SPECIAL_MAP_ENTRY 3

typedef struct {
    u32 r4;        /* passthrough: the original pops r4-r7 untouched */
    u32 r5;
    bool flag_set; /* TestEventFlag result: Z clear when the flag is set */
} MapFlagResult;

/* Test the event flag selected for the map the player is currently on.
 * Returns the r4/r5 the original leaves unchanged plus the flag test result. */
static MapFlagResult check_current_map_event_flag(Toolkit *toolkit, u32 r4, u32 r5) {
    MapFlagResult out;
    out.r4 = r4;
    out.r5 = r5;

    GameState *game_state = toolkit->GameStatePtr;
    u32 group = game_state->MapGroup;
    u32 entry = (group == MAP_GROUP_OVERWORLD)
        ? SPECIAL_MAP_ENTRY
        : game_state->MapNumber;

    u16 flag_id = MAP_FLAG_TABLE[entry];
    out.flag_set = !call_TestEventFlag_sub_80902DC(flag_id).z; /* Z clear when the flag is set */
    return out;
}

/* checkCurrentMapEventFlag_80902DC() -> nz r1 r3 (from TestEventFlag), r4/r5 pass through unchanged */
Next checkCurrentMapEventFlag_80902DC(void) {
    MapFlagResult res = check_current_map_event_flag(G(Toolkit, R10), R4, R5);
    R4 = res.r4;
    R5 = res.r5;
    /* TestEventFlag tested a single low bit of the flag byte, so its N flag is
     * clear and Z reflects the bit; expressing the result as 0/1 reproduces both. */
    SET_FLAGS_NZ(res.flag_set);
    RETURN_TO_CALLER();
}

/* ── ow_checkPlayerPosChanged_8090308 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 currentX, currentY; } call_ReadOWPlayerObjectCoords_result_sub_8090308;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_8090308 call_ReadOWPlayerObjectCoords_sub_8090308(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_8090308){ R0, R1 };
}


/* Compare the overworld player's coordinates with the pair stored in the player object. */
PlayerCoordsCheck check_player_coords_differ(void) {
    call_ReadOWPlayerObjectCoords_result_sub_8090308 coords = call_ReadOWPlayerObjectCoords_sub_8090308();
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    PlayerCoordsCheck check;

    check.storedX = player->NextX;
    check.storedY = player->NextY;
    check.differs = coords.currentX != check.storedX || coords.currentY != check.storedY;
    return check;
}

/* ow_checkPlayerPosChanged_8090308(r10 = toolkit) -> r0 = differs (also in NZ; C and V clear), r2/r3 = stored coords */
Next ow_checkPlayerPosChanged_8090308(void) {
    PlayerCoordsCheck check = check_player_coords_differ();
    R0 = check.differs;
    R2 = check.storedX;
    R3 = check.storedY;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── ow_endScenarioEffect1IfActive_809032C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4, r6, r7; bool z, n; } call_e_scenarioEffectStateIdIs_result;
/* register form: generated wrapper: e_scenarioEffectStateIdIs has no typed C interface yet */
static inline call_e_scenarioEffectStateIdIs_result call_e_scenarioEffectStateIdIs(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_scenarioEffectStateIdIs);
    return (call_e_scenarioEffectStateIdIs_result){ R1, R4, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r7, r8, r9, r10, r11, r12; } call_endScenarioEffectMaybe_8003940_result_sub_809032C;
/* register form: generated wrapper: endScenarioEffectMaybe_8003940 has no typed C interface yet */
static inline call_endScenarioEffectMaybe_8003940_result_sub_809032C call_endScenarioEffectMaybe_8003940_sub_809032C(u32 r2, u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(endScenarioEffectMaybe_8003940);
    return (call_endScenarioEffectMaybe_8003940_result_sub_809032C){ R1, R2, R3, R4, R7, R8, R9, R10, R11, R12 };
}

/* If scenario effect state 1 is the current one, end it. The r* parameters are register values that
 * the end routine takes over from the caller; its r4 and r6 are whatever the state check left in them. */
static void end_scenario_effect_1_if_current(u32 r2, u32 r3, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_e_scenarioEffectStateIdIs_result state = call_e_scenarioEffectStateIdIs(1);

    if (!state.z)
        call_endScenarioEffectMaybe_8003940_sub_809032C(r2, r3, state.r4, state.r6, r8, r9, r11, r12);
}

/* ow_endScenarioEffect1IfActive_809032C() -> registers as left by the callees */
Next ow_endScenarioEffect1IfActive_809032C(void) {
    end_scenario_effect_1_if_current(R2, R3, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}
