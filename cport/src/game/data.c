/*
 * data.c: readable functions of bn6f data.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── ow_snapObjectToPlayerPos_806B828 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadOWPlayerObjectCoords_result_sub_806B828;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_806B828 call_ReadOWPlayerObjectCoords_sub_806B828(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_806B828){ R0, R1, R2, R3 };
}

typedef struct { u32 r0; bool z, n; } call_sub_809F904_result;
/* register form: generated wrapper: sub_809F904 has no typed C interface yet */
static inline call_sub_809F904_result call_sub_809F904(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_809F904);
    return (call_sub_809F904_result){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* World coordinate fields of the overworld object */
#define OW_OBJECT_X 0x24
#define OW_OBJECT_Y 0x28
#define OW_OBJECT_Z 0x2C

/* Move an overworld object to the player's position, then run sub_809F904 on it.
 * Returns the object pointer, which the original keeps in r5 across both calls. */
static u32 snap_object_to_player(u32 object) {
    call_ReadOWPlayerObjectCoords_result_sub_806B828 player = call_ReadOWPlayerObjectCoords_sub_806B828();

    ST32(object + OW_OBJECT_X, player.r0);
    ST32(object + OW_OBJECT_Y, player.r1);
    ST32(object + OW_OBJECT_Z, player.r2);

    call_sub_809F904(object);
    return object;
}

/* ow_snapObjectToPlayerPos_806B828(r5 = overworld object) */
Next ow_snapObjectToPlayerPos_806B828(void) {
    R5 = snap_object_to_player(R5);
    RETURN_TO_CALLER();
}

/* ── camera_tickRaiseTimer_8072B54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_camera_raiseYWithLimit_result;
/* register form: generated wrapper: camera_raiseYWithLimit has no typed C interface yet */
static inline call_camera_raiseYWithLimit_result call_camera_raiseYWithLimit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_raiseYWithLimit);
    return (call_camera_raiseYWithLimit_result){ R2, R3 };
}

#define CAMERA_RAISE_INTERVAL 10   /* frames between camera raises */
#define CAMERA_RAISE_ARG0     0
#define CAMERA_RAISE_ARG1     4

/* Count frames in the S2001c04 timer (offset 0x38); every CAMERA_RAISE_INTERVAL
 * frames raise the camera Y (within its limit) and restart the count. */
static void tick_camera_raise_timer(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S2001c04 *state = G(S2001c04, toolkit->S2001c04_Ptr);
    s32 timer = LD32((uintptr_t)state + 0x38) + 1;

    if (timer >= CAMERA_RAISE_INTERVAL) {
        call_camera_raiseYWithLimit(CAMERA_RAISE_ARG0, CAMERA_RAISE_ARG1);
        timer = 0;
    }
    ST32((uintptr_t)state + 0x38, timer);
}

/* camera_tickRaiseTimer_8072B54(r10 = toolkit); r1-r3 are whatever camera_raiseYWithLimit leaves */
Next camera_tickRaiseTimer_8072B54(void) {
    tick_camera_raise_timer(R10);
    RETURN_TO_CALLER();
}

/* ── ow_tickAdvanceSoundEffect_8072B70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r4, r5; bool z, n; } call_check_playerCanAdvanceForward_8034C36_result;
/* register form: generated wrapper: check_playerCanAdvanceForward_8034C36 has no typed C interface yet */
static inline call_check_playerCanAdvanceForward_8034C36_result call_check_playerCanAdvanceForward_8034C36(void) {
    GUEST_CALL(check_playerCanAdvanceForward_8034C36);
    return (call_check_playerCanAdvanceForward_8034C36_result){ R1, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetRNG_result;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result call_GetRNG(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result){ R0, R2, R3, R7 };
}

typedef struct { u32 r1, r2, r3, r10; bool z, n, c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Countdown field (in the S2001c04 struct) until the next sound effect, in frames */
#define SOUND_TIMER_OFFSET 0x3C
/* A new countdown is 0x258..0x457 frames */
#define SOUND_TIMER_MIN    0x258
#define SOUND_TIMER_SPREAD 0x1FF

/* While the player can advance forward, tick the sound timer down. Once it runs
 * out, restart it with a random delay and play entry `soundIndex` of the sound
 * effect table. */
static void tick_advance_sound(u32 soundIndex, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S2001c04 *state = G(S2001c04, toolkit->S2001c04_Ptr);

    if (call_check_playerCanAdvanceForward_8034C36().z)
        return;

    s32 timer = LD32((u32)(uintptr_t)state + SOUND_TIMER_OFFSET);
    if (timer > 0) {
        ST32((u32)(uintptr_t)state + SOUND_TIMER_OFFSET, timer - 1);
        return;
    }

    call_GetRNG_result rng = call_GetRNG();
    ST32((u32)(uintptr_t)state + SOUND_TIMER_OFFSET, (rng.r0 & SOUND_TIMER_SPREAD) + SOUND_TIMER_MIN);

    /* r2 is passed on to PlaySoundEffect as GetRNG left it */
    call_PlaySoundEffect(LD16(A_byte_8072BC0 + soundIndex * 2), rng.r2);
}

/* ow_tickAdvanceSoundEffect_8072B70(r0 = sound table index, r10 = toolkit) */
Next ow_tickAdvanceSoundEffect_8072B70(void) {
    /* the callees overwrite r4, r5 and r7, which the original saves and restores */
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    tick_advance_sound(R0, R10);
    R4 = savedR4;
    R5 = savedR5;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_8072BA4 ── */
/* Reset two fields of the S2001c04 work struct:
 * offset 0x3C = 0x10 and offset 0x38 = 0. */
static void reset_s2001c04_fields(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S2001c04 *s2001c04 = G(S2001c04, toolkit->S2001c04_Ptr);
    ST32((uintptr_t)s2001c04 + 0x3C, 0x10);
    ST32((uintptr_t)s2001c04 + 0x38, 0);
}

/* sub_8072BA4(r10 = toolkit); r5/r7 are restored by the original's pop, so unchanged */
Next sub_8072BA4(void) {
    reset_s2001c04_fields(R10);
    RETURN_TO_CALLER();
}
