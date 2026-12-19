/*
 * asm00_0.c: readable functions of bn6f asm00_0.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── call_m4aSoundMain ── */
/* Address just after the original's `bl m4aSoundMain` (Thumb bit set). */
#define SOUND_MAIN_RETURN_ADDR 0x080005B3u

/* register form: the typed wrapper for m4aSoundMain would be named call_m4aSoundMain, the same as
 * this entry point, so it cannot be used. The sound driver's registers and flags pass straight back
 * to the caller. m4aSoundMain returns through r0, so it leaves this function's return address
 * there, which has to be reproduced. */
Next call_m4aSoundMain(void) {
    /* Keep the return address on the stack while the sound driver runs. */
    SP -= 4;
    ST32(SP, LR);
    GUEST_CALL(m4aSoundMain);   /* per-frame sound update */
    SP += 4;
    R0 = SOUND_MAIN_RETURN_ADDR;
    RETURN_TO_CALLER();
}

/* ── call_m4aSoundVSync ── */
/* What r0 holds after m4aSoundVSync in the original: the Thumb return address
 * of the `bl` at 0x080005C6. */
#define VSYNC_CALL_RETURN_ADDR 0x080005CBu

/* Sound driver VSync update: a veneer that just runs m4aSoundVSync.
 * r1-r3 and the flags are left exactly as m4aSoundVSync leaves them. */

/* register form: the generated wrapper for m4aSoundVSync would have the same name as this
 * entry point, so the callee is called directly, and r0 must then be set to the value
 * that depends on the original call site's return address */
Next call_m4aSoundVSync(void) {
    GUEST_CALL(m4aSoundVSync);
    R0 = VSYNC_CALL_RETURN_ADDR;
    RETURN_TO_CALLER();
}

/* ── PlaySoundEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 driver_state; bool z, n, c, v; } call_m4a_800061E_result_PlaySoundEffect;
/* register form: generated wrapper: m4a_800061E has no typed C interface yet */
static inline call_m4a_800061E_result_PlaySoundEffect call_m4a_800061E_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(m4a_800061E);
    return (call_m4a_800061E_result_PlaySoundEffect){ R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* PlaySoundEffect: forwards the sound ID and its parameter to the sound routine
 * m4a_800061E. The caller's saved values and return address are restored
 * unchanged after the call; the driver state and the flags are left as the
 * sound routine sets them. */
typedef struct {
    u32 preserved_1, sound_param, preserved_3, preserved_4, preserved_5,
        preserved_6, preserved_7, return_address, driver_state;
} PlaySoundEffectResult;

static PlaySoundEffectResult play_sound_effect(u32 sound_id,
                                               u32 preserved_1, u32 sound_param,
                                               u32 preserved_3, u32 preserved_4,
                                               u32 preserved_5, u32 preserved_6,
                                               u32 preserved_7, u32 return_address) {
    call_m4a_800061E_result_PlaySoundEffect sound = call_m4a_800061E_PlaySoundEffect(sound_id, sound_param);

    /* The saved values are restored unchanged; only the driver state comes from the callee. */
    PlaySoundEffectResult out = {
        preserved_1, sound_param, preserved_3, preserved_4, preserved_5,
        preserved_6, preserved_7, return_address, sound.driver_state
    };
    return out;
}

/* PlaySoundEffect: starts the sound effect or music track given by the first
 * argument; the caller's saved values and return address come back unchanged. */
Next PlaySoundEffect(void) {
    PlaySoundEffectResult out = play_sound_effect(R0, R1, R2, R3, R4, R5, R6, R7, LR);
    R1 = out.preserved_1, R2 = out.sound_param, R3 = out.preserved_3, R4 = out.preserved_4, R5 = out.preserved_5,
    R6 = out.preserved_6, R7 = out.preserved_7, LR = out.return_address, R10 = out.driver_state;
    RETURN_TO_CALLER();
}

/* ── PlayMusic ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 result;   /* value the callee leaves in the first argument register */
    u32 toolkit;  /* toolkit pointer after the call (passed through unchanged) */
    bool z, n, c, v;
} call_sound_dispatchTask_8000630_result;
/* register form: generated wrapper: sound_dispatchTask_8000630 has no typed C interface yet */
static inline call_sound_dispatchTask_8000630_result call_sound_dispatchTask_8000630(u32 song, u32 callee_arg) {
    R0 = song;
    R2 = callee_arg;
    GUEST_CALL(sound_dispatchTask_8000630);
    return (call_sound_dispatchTask_8000630_result){ R0, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 result;   /* value the callee leaves in the first argument register */
    u32 toolkit;  /* toolkit pointer after the call (passed through unchanged) */
    bool z, n, c, v;
} call_m4a_800061E_result;
/* register form: generated wrapper: m4a_800061E has no typed C interface yet */
static inline call_m4a_800061E_result call_m4a_800061E(u32 song, u32 callee_arg) {
    R0 = song;
    R2 = callee_arg;
    GUEST_CALL(m4a_800061E);
    return (call_m4a_800061E_result){ R0, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum { BGM_TRACK_DISPATCH = 0x63 };

/* The original leaves C and V from its last flag-setting operation, and the
 * callees overwrite the passthrough values, so the adapter writes them back. */
typedef struct {
    u32 result;              /* song value returned to the caller */
    u32 preserved_1;         /* entry value of the first passthrough value */
    u32 preserved_2;         /* entry value of the second passthrough value */
    u32 preserved_3;         /* entry value of the third passthrough value */
    u32 flag_lhs, flag_rhs;  /* operands for SET_FLAGS_CMP that give the wanted C and V */
} play_music_result;

/* Finds CMP operands whose subtraction sets C (no borrow) and V (signed overflow)
 * as requested. Lets the adapter set the flags without branching. */
void cmp_operands_for_cv(bool c, bool v, u32 *lhs, u32 *rhs) {
    if (c) {
        *lhs = v ? 0x80000000u : 0u;
        *rhs = v ? 1u : 0u;
    } else {
        *lhs = v ? 0x7FFFFFFFu : 0u;
        *rhs = v ? 0xFFFFFFFFu : 1u;
    }
}

/* Starts a track only when it differs from the current one. Track 0x63 goes
 * through the sound dispatch task; every other track goes through m4a. */
static play_music_result play_music(u32 song, u32 callee_arg, u32 preserved_1,
                                    u32 preserved_2, u32 preserved_3) {
    play_music_result out;
    GameState *game_state = eToolkit.GameStatePtr;
    u32 current = game_state->BGMusicIndicator;
    bool carry, overflow;

    out.preserved_1 = preserved_1;
    out.preserved_2 = preserved_2;
    out.preserved_3 = preserved_3;

    if (song == current) {
        /* Unchanged track: song is returned and flags are those of CMP(song, current). */
        out.result = song;
        out.flag_lhs = song;
        out.flag_rhs = current;
        return out;
    }

    game_state->BGMusicIndicator = song;
    if (song == BGM_TRACK_DISPATCH) {
        call_sound_dispatchTask_8000630_result d =
            call_sound_dispatchTask_8000630(song, callee_arg);
        out.result = d.result;
        carry = d.c;
        overflow = d.v;
    } else {
        call_m4a_800061E_result m = call_m4a_800061E(song, callee_arg);
        out.result = m.result;
        carry = m.c;
        overflow = m.v;
    }

    /* Flags are whatever the callee left. */
    cmp_operands_for_cv(carry, overflow, &out.flag_lhs, &out.flag_rhs);
    return out;
}

/* Thin adapter. Reads song (R0), callee argument (R2) and the passthrough values
 * (R1, R2, R3); writes the song value to R0, restores the passthrough values and sets C and V. */
Next PlayMusic(void) {
    play_music_result res = play_music(R0, R2, R1, R2, R3);
    R0 = res.result;
    R1 = res.preserved_1;
    R2 = res.preserved_2;
    R3 = res.preserved_3;
    SET_FLAGS_CMP(res.flag_lhs, res.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── sound_queueSfxWithVolume ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool c, v; } call_sound_8000808_result_sound_queueSfxWithVolume;
/* register form: generated wrapper: sound_8000808 has no typed C interface yet */
static inline call_sound_8000808_result_sound_queueSfxWithVolume call_sound_8000808_sound_queueSfxWithVolume(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sound_8000808);
    return (call_sound_8000808_result_sound_queueSfxWithVolume){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sound_queueSfxWithVolume: 0800060A-0800061E THUMB, bn6f asm00_0.s:94
 *
 * Queues a sound effect request with the stored sound effect volume, or the
 * default volume when none is stored. */

enum { SFX_VOLUME_DEFAULT = 0xFF };

/* Volume for the request: the stored byte, or the default if it is zero. */
static u32 sfx_volume_arg(void) {
    u32 volume = byte_2010B90; /* Stored sound effect volume */
    if (volume != 0)
        return volume;
    return SFX_VOLUME_DEFAULT;
}

/* Queues the sound effect; the callback argument is the Thumb address of sound_8000822. */
static void queue_sfx_with_volume(u32 sfx_id, u32 request_arg) {
    u32 volume = sfx_volume_arg();
    u32 callback = A_sound_8000822 + 1;
    call_sound_8000808_sound_queueSfxWithVolume(sfx_id, volume, request_arg, callback);
}

/* Thin adapter: keeps r1 and r3 across the call, as the original's pop does. */
Next sound_queueSfxWithVolume(void) {
    u32 saved_r1 = R1;
    u32 saved_r3 = R3;
    queue_sfx_with_volume(R0, R2);
    R1 = saved_r1;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── m4a_800061E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_sound_8000808_result_m4a_800061E;
/* register form: generated wrapper: sound_8000808 has no typed C interface yet */
static inline call_sound_8000808_result_m4a_800061E call_sound_8000808_m4a_800061E(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sound_8000808);
    return (call_sound_8000808_result_m4a_800061E){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Queues a sound request for the m4a driver. The request carries the caller's
 * two words, the toolkit (always eToolkit) and the song-table callback
 * (m4a_SongNumStart + 1). The callee's result flags are what the caller sees. */
static void m4a_forward_to_sound(u32 request_word0, u32 request_word2) {
    call_sound_8000808_m4a_800061E(request_word0, A_eToolkit, request_word2, A_m4a_SongNumStart + 1);
}

/* m4a_800061E: thin adapter; the callee's result and flags are left in place */
Next m4a_800061E(void) {
    m4a_forward_to_sound(R0, R2);
    RETURN_TO_CALLER();
}

/* ── sound_dispatchTask_8000630 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_sound_8000808_result_sound_dispatchTask_8000630;
/* register form: generated wrapper: sound_8000808 has no typed C interface yet */
static inline call_sound_8000808_result_sound_dispatchTask_8000630 call_sound_8000808_sound_dispatchTask_8000630(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sound_8000808);
    return (call_sound_8000808_result_sound_dispatchTask_8000630){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sound_dispatchTask_8000630: forwards to sound_8000808 with the music tick routine as its
 * last argument. arg0 and arg2 pass through unchanged, saved_r10 goes in as r1, and the
 * address of sound_tickAllMusicPlayers_814EA58 (+1 for Thumb) goes in as r3. The flags are
 * the ones sound_8000808 leaves behind, and r10 is preserved. */
static void sound_dispatchTask(u32 arg0, u32 arg2, u32 saved_r10) {
    call_sound_8000808_sound_dispatchTask_8000630(arg0, saved_r10, arg2, A_sound_tickAllMusicPlayers_814EA58 + 1);
}

/* sound_dispatchTask_8000630(r0 = arg0, r2 = arg2, r10 = saved_r10) -> nz c v (from callee) */
Next sound_dispatchTask_8000630(void) {
    sound_dispatchTask(R0, R2, R10);
    RETURN_TO_CALLER();
}

/* ── sound_dispatchSoundRequest_8000642 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool c, v; } call_sound_8000808_result_sound_dispatchSoundRequest_8000642;
/* register form: generated wrapper: sound_8000808 has no typed C interface yet */
static inline call_sound_8000808_result_sound_dispatchSoundRequest_8000642 call_sound_8000808_sound_dispatchSoundRequest_8000642(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sound_8000808);
    return (call_sound_8000808_result_sound_dispatchSoundRequest_8000642){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Dispatch sound request `request_idx` through the handler table at
 * A_off_8000704. Each entry is a 32-bit handler pointer; the handler is
 * run by sound_8000808 with the battle_smashApplyState+1 callback. */
static void sound_dispatch_request(u32 request_idx, u32 arg1, u32 arg2) {
    u32 handler = LD32(A_off_8000704 + (request_idx << 2));
    call_sound_8000808_sound_dispatchSoundRequest_8000642(handler, arg1, arg2, A_battle_smashApplyState + 1);
}

/* sound_dispatchSoundRequest_8000642(r0 = request index, r1, r2) -> r3 = r10 (unchanged).
 * r4-r7 and r10 are preserved. The original loads the table base into r7 only
 * as scratch and pops the caller's r7 back, so r7 is not written here. */
Next sound_dispatchSoundRequest_8000642(void) {
    u32 saved_r10 = R10;
    sound_dispatch_request(R0, R1, R2);
    R3 = saved_r10;
    RETURN_TO_CALLER();
}

/* ── sound_dispatchSmashHandler_8000672 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_sound_8000808_result_sound_8000672;
/* register form: generated wrapper: sound_8000808 has no typed C interface yet */
static inline call_sound_8000808_result_sound_8000672 call_sound_8000808_sound_8000672(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sound_8000808);
    return (call_sound_8000808_result_sound_8000672){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Dispatch a sound-effect parameter: use r0 as an index into the
 * sound-table at off_8000704, then call sound_8000808 with the
 * looked-up value (r0), the caller's r1/r2, and the SmashFactor
 * handler (r3).  The callee's C/V flags propagate to the return
 * because the subsequent pop/mov leave no flag-setting instruction. */

static void sound_8000672_impl(u32 r0, u32 r1, u32 r2) {
    u32 table_entry = LD32(A_off_8000704 + (r0 << 2));
    call_sound_8000808_sound_8000672(table_entry, r1, r2, A_object_setSmashFactor + 1);
    /* c and v are set by the wrapper's guest execution; pop {r3} and
     * mov r10,r3 in the original do not update flags. */
}

/* sound_dispatchSmashHandler_8000672(r0 = sound-table index, r1 = param1, r2 = param2)
 * -> c, v, r3 (= entry r10), r4-r7/r10/lr preserved */
Next sound_dispatchSmashHandler_8000672(void) {
    sound_8000672_impl(R0, R1, R2);
    R3 = R10;
    RETURN_TO_CALLER();
}

/* ── sound_dispatchCueHandler_800068A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_sound_8000808_result_sound_dispatchCueHandler_800068A;
/* register form: generated wrapper: sound_8000808 has no typed C interface yet */
static inline call_sound_8000808_result_sound_dispatchCueHandler_800068A call_sound_8000808_sound_dispatchCueHandler_800068A(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sound_8000808);
    return (call_sound_8000808_result_sound_dispatchCueHandler_800068A){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sound_dispatchCueHandler_800068A: look up a cue's handler pointer in the table at
 * off_8000704 and pass it to sound_8000808 with the fixed battle_smashFx parameter block.
 * r1 and the saved r10 are forwarded as arguments. The original restores r10 through a
 * push/pop, so the result is r10 itself, which the adapter writes to r2. */
#define SOUND_CUE_HANDLER_TABLE A_off_8000704
#define SOUND_CUE_HANDLER_ARG   (A_battle_smashFx_SetParams_814E87C + 1)

static u32 dispatch_cue(u32 cueIndex, u32 r1Arg, u32 r10Value) {
    /* Table of u32 handler pointers, indexed by cue index * 4. */
    u32 handler = LD32(SOUND_CUE_HANDLER_TABLE + (cueIndex << 2));
    call_sound_8000808_sound_dispatchCueHandler_800068A(handler, r1Arg, r10Value, SOUND_CUE_HANDLER_ARG);
    return r10Value;
}

Next sound_dispatchCueHandler_800068A(void) {
    R2 = dispatch_cue(R0, R1, R10);
    RETURN_TO_CALLER();
}

/* ── sound_80006A2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_sound_8000808_result;
/* register form: generated wrapper: sound_8000808 has no typed C interface yet */
static inline call_sound_8000808_result call_sound_8000808(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sound_8000808);
    return (call_sound_8000808_result){ R4, R5, R6, R7 };
}

/* Play a BGM track on one MML channel slot.
 * Sets the in-game indicator byte, then drives the MML sound engine through
 * five setup calls (start, attach buffer, reset, commit song, set channel arg). */
static void play_bgm(u32 song_id, u32 arg1, u32 ch_index, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    /* Only remember in-range song ids: signed cmp vs 0x25 -> skip when r0 > 0x25. */
    if ((s32)song_id <= 0x25) {
        GameState *game_state = G(GameState, toolkit->GameStatePtr);
        game_state->BGMusicIndicator = song_id;
    }

    /* Resolve this channel slot's data buffer from the ROM address table.
     * Each slot is a u32 entry selected by ch_index * 4. */
    u32 ch_offset = ch_index << 2;
    u32 channel_buf = LD32(A_off_8000704 + ch_offset);

    /* Five MML driver calls; r4-r7 inside the original are just scratch locals for
     * song_id/arg1/channel_buf, which we keep as C locals so they survive across calls. */
    call_sound_8000808(song_id,     arg1,    ch_offset, (A_m4a_SongNumStart | 1));
    call_sound_8000808(channel_buf, arg1,    ch_offset, (A_sound_mplayStop | 1));
    call_sound_8000808(channel_buf, 0xFF,    0,         (A_battle_smashApplyState | 1));
    call_sound_8000808(song_id,     0xFF,    0,         (A_sub_814E9F0 | 1));
    call_sound_8000808(channel_buf, arg1,    0,         (A_sub_814EAF0 | 1));
}

/* sound_80006A2(r0 = song id, r1 = channel arg, r2 = channel index, r10 = toolkit) */
Next sound_80006A2(void) {
    play_bgm(R0, R1, R2, R10);
    RETURN_TO_CALLER();
}

/* ── musicGameState_8000784 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; bool c, v; } call_sound_8000808_result_musicGameState_8000784;
/* register form: generated wrapper: sound_8000808 has no typed C interface yet */
static inline call_sound_8000808_result_musicGameState_8000784 call_sound_8000808_musicGameState_8000784(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sound_8000808);
    return (call_sound_8000808_result_musicGameState_8000784){ R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Music tick for the game-state update: hand the tick to the sound driver, then
 * clear the background-music indicator to 0xFF (no track). The driver call
 * leaves the carry and overflow flags set; the caller's NZ update does not touch them.
 * Returns the toolkit pointer, which the original leaves in r1. */
static u32 music_game_state_tick(u32 r0_in, u32 r2_in, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    call_sound_8000808_musicGameState_8000784(r0_in, toolkit_addr, r2_in, A_sound_tickAllMusicPlayers_814EA58 + 1);
    GameState *game_state = G(GameState, toolkit->GameStatePtr);
    game_state->BGMusicIndicator = 0xFF;
    return toolkit_addr;
}

/* musicGameState_8000784(r0, r2) -> r0 = 0xFF, r1 = r10 (restored), NZ from 0xFF */
Next musicGameState_8000784(void) {
    R1 = music_game_state_tick(R0, R2, R10);
    R0 = 0xFF;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── zeroFill_80007B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool c, v; } call_ZeroFillByWord_result_zeroFill_80007B2;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_zeroFill_80007B2 call_ZeroFillByWord_zeroFill_80007B2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_zeroFill_80007B2){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size of the shared work block at dword_200A490, in the units ZeroFillByWord takes. */
enum { SHARED_BLOCK_SIZE = 0x20C };

/* Clear the shared work block at dword_200A490. Not static: other files call it. */
void clear_shared_block(void) {
    call_ZeroFillByWord_zeroFill_80007B2(A_dword_200A490, SHARED_BLOCK_SIZE);
}

/* zeroFill_80007B2: inputs lr; outputs none; clobbers nz c v r0 r1 lr; preserves r2 r3 */
Next zeroFill_80007B2(void) {
    clear_shared_block();
    RETURN_TO_CALLER();
}

/* ── sound_8000808 ── */
/* sound_8000808: appends one 16-byte entry (four entry words) to the sound queue
 * at A_dword_200A490. The first word is the entry count, entries start at +0x0C,
 * and the queue holds at most 0x20 entries (checked as a signed value).
 *
 * The flags follow the original's last flag-setting instruction, which differs
 * by path. Both paths are expressed as ADDS(lhs, rhs):
 *   full queue: CMP count, #0x20 equals ADDS count, -0x20 (same NZCV)
 *   queued:     the final ADDS of (count << 4) + 0x0C and the queue base
 */
#define SOUND_QUEUE_CAPACITY    0x20
/* Byte offset of the first entry from the queue base. No named field has this
 * offset: the queue header is the entry count, followed by the entries. */
#define SOUND_QUEUE_HEADER      0x0C
#define SOUND_ENTRY_WORDS       4

typedef struct {
    u32 lhs;
    u32 rhs;
} FlagOperands;

static FlagOperands sound_queue_push(u32 entry_word0, u32 entry_word1,
                                     u32 entry_word2, u32 entry_word3) {
    u32 queue = A_dword_200A490;
    u32 pending_count = LD32(queue);
    FlagOperands flags;

    if ((s32)pending_count >= SOUND_QUEUE_CAPACITY) {
        /* Queue full: nothing is written. */
        flags.lhs = pending_count;
        flags.rhs = -SOUND_QUEUE_CAPACITY;   /* 0xFFFFFFE0 */
        return flags;
    }

    /* Bump the count, then write the entry after the header. */
    ST32(queue, pending_count + 1);
    u32 entry_offset = (pending_count << 4) + SOUND_QUEUE_HEADER;
    flags.lhs = entry_offset;
    flags.rhs = queue;

    u32 new_entry = entry_offset + queue;
    u32 words[SOUND_ENTRY_WORDS] = {entry_word0, entry_word1,
                                    entry_word2, entry_word3};
    for (u32 i = 0; i < SOUND_ENTRY_WORDS; i++)
        ST32(new_entry + i * 4, words[i]);
    return flags;
}

/* sound_8000808: the four entry words arrive in R0..R3; only flags are produced,
 * and R4..R7 are preserved. */
Next sound_8000808(void) {
    FlagOperands flags = sound_queue_push(R0, R1, R2, R3);
    SET_FLAGS_ADD(flags.lhs, flags.rhs);
    RETURN_TO_CALLER();
}

/* ── ZeroFillByByte ── */
/* Zero num_bytes bytes starting at dst, filling from the end backwards.
 * Leaves r0-r2 as they came in; the final decrement leaves Z set, N clear, C set, V clear. */
static void zero_fill_bytes(u32 dst, u32 num_bytes) {
    u32 offset = num_bytes;
    do {
        offset -= 1;
        ST8(dst + offset, 0);
    } while (offset != 0);
}

/* ZeroFillByByte(r0 = dst, r1 = num_bytes); r0-r2 preserved, flags as after SUBS 1, 1 */
Next ZeroFillByByte(void) {
    zero_fill_bytes(R0, R1);
    SET_FLAGS_CMP(1u, 1u);
    RETURN_TO_CALLER();
}

/* ── ZeroFillByHalfword ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet_ZeroFillByHalfword(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

#define CPUSET_FILL_FIXED_SOURCE 0x1000000  /* CpuSet mode bit: repeat one source value (16-bit units) */

/* register form: CpuSet takes the guest address of its fill value, so the zero must live on the
 * guest stack; the original also hands r0-r3 back to its caller unchanged across the call. */
static void zero_fill_halfwords(u32 dest, u32 byte_count) {
    u32 saved_r0 = R0, saved_r1 = R1, saved_r2 = R2, saved_r3 = R3;

    SP -= 4;
    ST32(SP, 0);
    call_SWI_CpuSet_ZeroFillByHalfword(SP, dest, CPUSET_FILL_FIXED_SOURCE | (byte_count >> 1));
    SP += 4;

    R0 = saved_r0;
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
}

/* ZeroFillByHalfword(r0 = destination, r1 = size in bytes): clear memory 16 bits at a time */
Next ZeroFillByHalfword(void) {
    zero_fill_halfwords(R0, R1);
    SET_FLAGS_ADD(0, 0);  /* the original returns with Z set and N, C, V clear */
    RETURN_TO_CALLER();
}

/* ── ZeroFillByWord ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet_ZeroFillByWord(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

/* Zero-fill num_bytes at dest with BIOS CpuSet (fixed source, 32-bit units).
 * The source is one zero word on the guest stack. */
static void zero_fill_by_word(u32 dest, u32 num_bytes) {
    u32 word_count = num_bytes >> 2;
    u32 control = 0x5000000u | word_count;   /* bit 24: fixed source, bit 26: 32-bit */

    /* register form: the CpuSet source word lives in the guest stack frame,
     * so its guest address is the stack pointer itself. */
    SP -= 4;
    ST32(SP, 0);
    call_SWI_CpuSet_ZeroFillByWord(SP, dest, control);
    SP += 4;
}

/* ZeroFillByWord(r0 = dest, r1 = num_bytes) -> nothing.
 * The original pushes and pops r0-r3 and lr around the BIOS call, so they
 * come back to their entry values. The wrapper call clobbers them, so the
 * entry values are saved in locals and restored after the call.
 * Flags end as Z=1 N=0 C=0 V=0 (as in the previous version). */
Next ZeroFillByWord(void) {
    u32 entry_r0 = R0, entry_r1 = R1, entry_r2 = R2, entry_r3 = R3, entry_lr = LR;
    zero_fill_by_word(entry_r0, entry_r1);
    R0 = entry_r0, R1 = entry_r1, R2 = entry_r2, R3 = entry_r3, LR = entry_lr;
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}

/* ── ZeroFillByEightWords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SWI_CpuFastSet has no typed C interface yet */
static inline void call_SWI_CpuFastSet_ZeroFillByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuFastSet);
}

/* CpuFastSet mode bit: keep reading the same source word (fill instead of copy). */
#define CPUFASTSET_FILL_MODE 0x1000000

/* The original's frame: r0-r3 and lr (20 bytes) plus the zero word below them. */
#define ZERO_FILL_FRAME_SIZE 24

/* Zero `size` bytes at `dest` with the BIOS fast fill, which works in blocks of
 * eight words. All of r0-r3 are left as the caller had them. */
/* register form: the BIOS reads the fill value through the guest address of a
 * stack word, and the caller's r0-r3 must survive the call */
static void zero_fill(u32 dest, u32 size) {
    u32 caller_r2 = R2;
    u32 caller_r3 = R3;

    SP -= ZERO_FILL_FRAME_SIZE;
    ST32(SP, 0);
    call_SWI_CpuFastSet_ZeroFillByEightWords(SP, dest, CPUFASTSET_FILL_MODE | (size >> 2));
    SP += ZERO_FILL_FRAME_SIZE;

    R0 = dest;
    R1 = size;
    R2 = caller_r2;
    R3 = caller_r3;
}

/* ZeroFillByEightWords(r0 = destination, r1 = size in bytes) */
Next ZeroFillByEightWords(void) {
    zero_fill(R0, R1);
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}

/* ── CopyBytes ── */
/* Copy `count` bytes from src to dst, walking from the last byte down to the first,
 * so dst may overlap src from above. Returns the last byte copied (the one at src[0]).
 * A count of 0 is not guarded: the index wraps around, as in the original loop. */
static u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count) {
    u8 last = 0;
    u32 index = count;
    do {
        index--;
        last = src[index];
        dst[index] = last;
    } while (index != 0);
    return last;
}

/* CopyBytes(r0 = src, r1 = dst, r2 = count) -> r2 = 0, r3 = last byte copied */
Next CopyBytes(void) {
    R3 = copy_bytes_backward(G(u8, R0), G(u8, R1), R2);
    R2 = 0;
    /* The final SUBS r2, #1 goes 1 -> 0: Z=1, N=0, C=1 (no borrow), V=0, which is CMP 1, 1. */
    SET_FLAGS_CMP(1, 1);
    RETURN_TO_CALLER();
}

/* ── CopyWords ── */
/* CpuSet control bit 26: treat the source as a single word to fill with. */
#define CPUSET_FIXED_SOURCE 0x4000000u

/* CopyWords(r0 = src, r1 = dest, r2 = size in bytes):
 * Word-copy memory via the BIOS CpuSet. The byte count is converted to a
 * word count and ORed with the fixed-source control word. r0-r3 and LR are
 * pushed around the call and popped afterwards; because the copy itself may
 * write over the stack area holding them, the popped values can differ from
 * the saved ones (they must be read back from the guest stack to match). */
Next CopyWords(void) {
    /* push {r0-r3,lr} */
    u32 saved = SP -= 20;
    ST32(saved + 0,  R0);
    ST32(saved + 4,  R1);
    ST32(saved + 8,  R2);
    ST32(saved + 12, R3);
    ST32(saved + 16, LR);

    /* lsr r2, r2, #2: CpuSet takes a unit count, not a byte count.
     * The shift sets C from bit 1 of the original size. */
    u32 word_count = R2 >> 2;
    cpu.c = (R2 >> 1) & 1;

    /* orr r2, r3 (r3 = 0x4000000 from the literal pool): sets N/Z, C kept */
    R2 = word_count | CPUSET_FIXED_SOURCE;
    R3 = CPUSET_FIXED_SOURCE;
    SET_FLAGS_NZ(R2);

    GUEST_CALL(SWI_CpuSet);   /* swi 5: CpuSet(src, dest, word_count | 0x4000000) */

    /* pop {r0-r3,pc}: read back whatever now sits in the save area, since
     * the copy may have overwritten it when dest overlaps the stack. */
    R0 = LD32(saved + 0);
    R1 = LD32(saved + 4);
    R2 = LD32(saved + 8);
    R3 = LD32(saved + 12);
    SP = saved + 20;
    RETURN_TO_CALLER();
}

/* ── CopyByEightWords ── */
/* CopyByEightWords(r0 = src, r1 = dest, r2 = size in bytes):
 * Block-copy memory through the BIOS CpuFastSet call in copy mode (mask 0),
 * which transfers the data in eight-word bursts -- hence the name.
 *
 * The original saves r0-r3 and its return address with a real push, and
 * restores them with a real pop {r0-r3,pc}. The pop reads the values back
 * from the stack, so a copy whose destination overlaps this stack frame
 * changes what the caller sees afterwards -- including the return target.
 * The push/pop must therefore go through guest memory, not local copies.
 *
 * Flags are left as the original's shift/ORR sequence leaves them:
 * NZ from the word count, C from the bit shifted out of "lsr r2, r2, #2". */
Next CopyByEightWords(void) {
    /* push {r0-r3,lr} */
    u32 frame = SP - 20;
    SP = frame;
    ST32(frame,      R0);
    ST32(frame +  4, R1);
    ST32(frame +  8, R2);
    ST32(frame + 12, R3);
    ST32(frame + 16, LR);

    /* CpuFastSet takes the transfer length in words: size / 4.
     * Mode = word count OR copy mask (0): copy words, not fill. */
    u32 words = R2 >> 2;
    SET_FLAGS_NZ(words);      /* ORRS r2, r3 with r3 = 0 */
    cpu.c = (R2 >> 1) & 1;    /* carry-out of the LSR by 2 */

    R2 = words;
    R3 = 0;                   /* .CopyFastCpuSetMask = 0 */
    GUEST_CALL(SWI_CpuFastSet);

    /* pop {r0-r3,pc} -- whatever the stack holds now. */
    R0 = LD32(frame);
    R1 = LD32(frame + 4);
    R2 = LD32(frame + 8);
    R3 = LD32(frame + 12);
    LR = LD32(frame + 16);
    SP = frame + 20;

    /* The original returns through the popped PC, so LR carries the
     * (possibly clobbered) return address into RETURN_TO_CALLER(). */
    RETURN_TO_CALLER();
}

/* ── ByteFill ── */
/* Fill `count` bytes of the buffer with `value`, counting down.
 * The count is decremented before each store, so the bytes written are
 * buffer[count - 1] down to buffer[0]. A count of 0 wraps around, as the original does. */
static void fill_bytes_down(u8 *buffer, u32 count, u8 value) {
    u32 index = count;
    do {
        index -= 1;
        buffer[index] = value;
    } while (index != 0);
}

/* ByteFill(r0 = base, r1 = byteCount, r2 = value); clobbers r1 and the flags. */
Next ByteFill(void) {
    fill_bytes_down(G(u8, R0), R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── HalfwordFill ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet_HalfwordFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

/* HalfwordFill(r0 = dest, r1 = halfword count, r2 = fill value) -> r2
 * Fills dest with halfword_count halfwords of fill_value using BIOS CpuSet in fill mode.
 * The fill word is staged in a stack slot because CpuSet reads its source from memory. */
static u32 fill_halfwords(u32 dest, u32 halfword_count, u32 fill_value) {
    /* register form: the fill word lives in a stack slot whose guest address is passed to CpuSet.
     * The original's 20-byte register save area is not reproduced; the slot sits at the same address. */
    SP -= 24;
    ST32(SP, fill_value);
    /* CpuSet counts words; bit 24 selects fill mode */
    call_SWI_CpuSet_HalfwordFill(SP, dest, 0x1000000 | (halfword_count >> 1));
    SP += 24;
    return fill_value;
}

Next HalfwordFill(void) {
    /* The BIOS call clobbers r0, r1 and r3; the original restores them on return, so keep copies */
    u32 dest = R0;
    u32 halfword_count = R1;
    u32 saved_r3 = R3;
    R2 = fill_halfwords(dest, halfword_count, R2);
    R0 = dest;
    R1 = halfword_count;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── WordFill ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet_WordFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

#define CPUSET_FILL_32BIT 0x05000000u   /* CpuSet mode: fixed source, 32-bit units */

/* Fill `size` bytes at `dest` with the 32-bit `value` using the BIOS CpuSet call. */
/* register form: CpuSet reads the fill value through a pointer, so it needs a stack
 * slot whose guest address is passed to the callee */
static void word_fill(u32 dest, u32 size, u32 value) {
    SP -= 4;
    ST32(SP, value);
    call_SWI_CpuSet_WordFill(SP, dest, CPUSET_FILL_32BIT | (size >> 2));
    SP += 4;
}

/* WordFill(r0 = dest, r1 = size in bytes, r2 = fill word); r0-r3 are preserved */
Next WordFill(void) {
    u32 dest = R0, size = R1, value = R2, saved_r3 = R3;
    word_fill(dest, size, value);
    R0 = dest;
    R1 = size;
    R2 = value;
    R3 = saved_r3;
    SET_FLAGS_ADD(dest, 0);   /* flags left by `mov r1, r0`: N/Z of dest, C = V = 0 */
    RETURN_TO_CALLER();
}

/* ── FillByEightWords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SWI_CpuFastSet has no typed C interface yet */
static inline void call_SWI_CpuFastSet_FillByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuFastSet);
}

enum {
    CPU_FAST_SET_FILL_MODE = 0x01000000u,
    FILL_SOURCE_WORD = 0,
    FILL_SAVED_DEST,
    FILL_SAVED_BYTE_COUNT,
    FILL_SAVED_VALUE,
    FILL_SAVED_CALLER_WORD,
    FILL_RETURN_ADDRESS,
    FILL_FRAME_WORDS
};

/* Stage the fill value on the guest stack for CpuFastSet's fixed-source mode. */
static void fill_by_eight_words(u32 dest, u32 byte_count, u32 value,
                                u32 caller_word, u32 return_addr,
                                volatile u32 *frame, u32 source_addr) {
    /* Preserve the caller's stack image before staging the source word. */
    frame[FILL_SAVED_DEST] = dest;
    frame[FILL_SAVED_BYTE_COUNT] = byte_count;
    frame[FILL_SAVED_VALUE] = value;
    frame[FILL_SAVED_CALLER_WORD] = caller_word;
    frame[FILL_RETURN_ADDRESS] = return_addr;
    frame[FILL_SOURCE_WORD] = value;

    call_SWI_CpuFastSet_FillByEightWords(source_addr, dest,
                                        CPU_FAST_SET_FILL_MODE | (byte_count >> 2));
}

/* FillByEightWords(r0 = dest, r1 = byte count, r2 = fill value) preserves r0-r3. */
Next FillByEightWords(void) {
    u32 dest = R0, byte_count = R1, value = R2, caller_word = R3;
    u32 source_addr = SP - FILL_FRAME_WORDS * sizeof(u32);
    fill_by_eight_words(dest, byte_count, value, caller_word, LR,
                        G(u32, source_addr), source_addr);
    R0 = dest;
    R1 = byte_count;
    R2 = value;
    R3 = caller_word;
    RETURN_TO_CALLER();
}

/* ── clearWord_e200AC1C ── */
/* Zero the GFX transfer queue counter. */
void clear_gfx_transfer_queue_count(void) {
    /* GFX transfer queue counter word */
    eGfxTransferQueueCount = 0;
}

/* clearWord_e200AC1C: 08000A3C-08000A44 THUMB, bn6f asm00_0.s:918
 * inputs: lr; outputs: none; clobbers: nz r0 r1 */
Next clearWord_e200AC1C(void) {
    clear_gfx_transfer_queue_count();
    RETURN_TO_CALLER();
}

/* ── ProcessGFXTransferQueue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; } call_memory_80009CC_result;
/* register form: generated wrapper: memory_80009CC has no typed C interface yet */
static inline call_memory_80009CC_result call_memory_80009CC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(memory_80009CC);
    return (call_memory_80009CC_result){ R4 };
}

typedef struct { u32 r3, r4; } call_memory_80009FC_result;
/* register form: generated wrapper: memory_80009FC has no typed C interface yet */
static inline call_memory_80009FC_result call_memory_80009FC(u32 r0, u32 r4) {
    R0 = r0;
    R4 = r4;
    GUEST_CALL(memory_80009FC);
    return (call_memory_80009FC_result){ R3, R4 };
}

void clear_gfx_transfer_queue_count(void);
/* generated wrapper: clearWord_e200AC1C calls its typed function clear_gfx_transfer_queue_count directly (C values, no guest registers) */
static inline void call_clearWord_e200AC1C(void) {
    clear_gfx_transfer_queue_count();
}

/* One queued graphics transfer: 5 words, 0x14 bytes each */
#define GFX_XFER_SRC        0x00
#define GFX_XFER_DEST       0x04
#define GFX_XFER_SIZE       0x08    /* in bytes */
#define GFX_XFER_DMA_ARG    0x0C    /* extra argument for the DMA copy */
#define GFX_XFER_MODE       0x10    /* < 1: DMA; 1..4: CopyBytes/Halfwords/Words/ByEightWords */
#define GFX_XFER_ENTRY_SIZE 0x14

/* register form: calls a copy routine through CopyJumpTable8000AA8 (an address, not a name) */
static void call_copy_routine(u32 routine, u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    R3 = routine;
    GUEST_CALL_ADDR(routine);
}

/* Run every queued graphics transfer, then clear the queue. */
static void process_gfx_transfer_queue(void) {
    s32 remaining = eGfxTransferQueueCount;
    u32 entry = A_fiveWordArr200B4B0;

    while (--remaining >= 0) {
        u32 src  = LD32(entry + GFX_XFER_SRC);
        u32 dest = LD32(entry + GFX_XFER_DEST);
        u32 size = LD32(entry + GFX_XFER_SIZE);
        s32 mode = LD32(entry + GFX_XFER_MODE);

        if (mode < 1) {
            /* DMA transfer by words */
            u32 dma_arg = LD32(entry + GFX_XFER_DMA_ARG);
            call_memory_80009CC_result dma = call_memory_80009CC(src, dest, size >> 2, 3, dma_arg);
            call_memory_80009FC(8, dma.r4);
        } else {
            /* CPU copy using the routine chosen by mode */
            u32 routine = CopyJumpTable8000AA8[(mode - 1)];
            call_copy_routine(routine, src, dest, size);
        }
        entry += GFX_XFER_ENTRY_SIZE;
    }

    call_clearWord_e200AC1C();
}

/* ProcessGFXTransferQueue(void) -> (no results; r4/r8/r9 end as on entry) */
Next ProcessGFXTransferQueue(void) {
    u32 saved_r4 = R4;   /* the original pushes/pops r4; the DMA wrapper changes it */
    process_gfx_transfer_queue();
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── QueueWordAlignedGFXTransfer ── */
/* Queue one word-aligned GFX transfer. eGfxTransferQueueCount is the number of used
 * entries; each entry is 0x14 bytes in fiveWordArr200B4B0. The queue holds at most 0x60.
 * r0-r2 are not modified. r4-r7 are never touched, so they keep their values. */
#define GFX_QUEUE_CAPACITY    0x60
#define GFX_QUEUE_ENTRY_SIZE_QueueWordAlignedGFXTransfer  0x14
#define GFX_COPY_WORD_ALIGNED 3

/* Values the adapter needs: the value for r3, and the operands of the compare whose
 * result sets the flags (flags come from lhs - rhs). */
typedef struct {
    u32 r3;
    u32 flags_lhs;
    u32 flags_rhs;
} GfxQueueResult;

static GfxQueueResult queue_gfx_transfer(u32 src, u32 dest, u32 size, u32 copy_type) {
    GfxQueueResult result;
    u32 count = eGfxTransferQueueCount;

    if ((s32)count >= GFX_QUEUE_CAPACITY) {
        /* Queue full: write nothing. r3 is the counter's address. The last flag setter
         * is the compare against the capacity. */
        result.r3 = A_eGfxTransferQueueCount;
        result.flags_lhs = count;
        result.flags_rhs = GFX_QUEUE_CAPACITY;
        return result;
    }

    /* Claim the next free entry, then bump the count. */
    u32 entry = A_fiveWordArr200B4B0 + count * GFX_QUEUE_ENTRY_SIZE_QueueWordAlignedGFXTransfer;
    u32 fill_word = dword_8000AFC[copy_type];
    eGfxTransferQueueCount = count + 1;
    ST32(entry + 0x0, src);
    ST32(entry + 0x4, dest);
    ST32(entry + 0x8, size);
    ST32(entry + 0xC, fill_word);
    ST32(entry + 0x10, copy_type);

    result.r3 = fill_word;

    /* The last flag setter here is the LSLS of copy_type by 2. It sets N/Z from
     * R = copy_type << 2, clears C (bit 30 of copy_type is 0 for the presets), and
     * leaves V clear (the address add cannot overflow). The compare 0 - (-R) gives
     * exactly those flags for any R that is nonzero and below 2^31. */
    result.flags_lhs = 0;
    result.flags_rhs = 0u - (copy_type << 2);
    return result;
}

/* sub_8000AC4(r0 = src, r1 = dest, r2 = size) -> r3, flags */
Next QueueWordAlignedGFXTransfer(void) {
    GfxQueueResult result = queue_gfx_transfer(R0, R1, R2, GFX_COPY_WORD_ALIGNED);
    R3 = result.r3;
    SET_FLAGS_CMP(result.flags_lhs, result.flags_rhs);
    RETURN_TO_CALLER();
}

/* ── decompAndCopyData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_SWI_LZ77UnCompReadNormalWrite8bit_result;
/* register form: generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit has no typed C interface yet */
static inline call_SWI_LZ77UnCompReadNormalWrite8bit_result call_SWI_LZ77UnCompReadNormalWrite8bit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
    return (call_SWI_LZ77UnCompReadNormalWrite8bit_result){ R2, R3 };
}

typedef struct { u32 r2, r3; } call_CopyBytes_result;
/* register form: generated wrapper: CopyBytes has no typed C interface yet */
static inline call_CopyBytes_result call_CopyBytes(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyBytes);
    return (call_CopyBytes_result){ R2, R3 };
}

typedef struct { u32 r1, r2, r3; } call_CopyHalfwords_result;
/* register form: generated wrapper: CopyHalfwords has no typed C interface yet */
static inline call_CopyHalfwords_result call_CopyHalfwords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyHalfwords);
    return (call_CopyHalfwords_result){ R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3; } call_CopyByEightWords_result_decompAndCopyData;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_decompAndCopyData call_CopyByEightWords_decompAndCopyData(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_decompAndCopyData){ R1, R2, R3 };
}

enum {
    COPY_ENTRY_STRIDE = 12,     /* three words per entry */
    COPY_ENTRY_SOURCE = 0,
    COPY_ENTRY_DEST = 4,
    COPY_ENTRY_SIZE_OR_BUFFER = 8
};

#define COPY_SOURCE_COMPRESSED 0x80000000u  /* source word flag: LZ77 data */

typedef struct {
    u32 r1;          /* left in r1 by the last entry */
    u32 r3;          /* left in r3 by the last entry */
    u32 flag_lhs;    /* operands of the last addition, which decides C and V */
    u32 flag_rhs;
} CopyListResult;

/* Copy `size` bytes with the widest routine that the size's alignment allows,
 * recording what is left in r1 and r3. */
static void copy_block(u32 source, u32 dest, u32 size, CopyListResult *result) {
    result->r1 = dest;

    if (size & 1) {
        result->r3 = call_CopyBytes(source, dest, size).r3;
    } else if (size & 3) {
        result->r1 = call_CopyHalfwords(source, dest, size).r1;
        result->r3 = 3;       /* the alignment mask stays in r3 */
    } else if (size & 0x1F) {
        result->r1 = call_CopyWords(source, dest, size).r1;
        result->r3 = 0x1F;
    } else {
        result->r1 = call_CopyByEightWords_decompAndCopyData(source, dest, size).r1;
        result->r3 = 0x1F;
    }
}

/* Walk a zero-terminated list of graphics/data load entries.
 *  - Plain entry:      { source, dest, byte count } is copied directly.
 *  - Compressed entry: { source | bit 31, dest, buffer } is LZ77-decompressed into
 *    the buffer; if dest is non-null, the buffer's contents after its first word
 *    are then copied to dest.
 * `r1` and `r3` are returned unchanged if the list is empty. */
static CopyListResult process_copy_list(u32 entry, u32 r1, u32 r3) {
    CopyListResult result;
    u32 source_word;

    result.r1 = r1;
    result.r3 = r3;
    result.flag_lhs = entry;
    result.flag_rhs = 0;

    while ((source_word = LD32(entry + COPY_ENTRY_SOURCE)) != 0) {
        u32 source = source_word & ~COPY_SOURCE_COMPRESSED;

        if (source_word & COPY_SOURCE_COMPRESSED) {
            u32 buffer = LD32(entry + COPY_ENTRY_SIZE_OR_BUFFER);
            u32 swi_r3 = call_SWI_LZ77UnCompReadNormalWrite8bit(source, buffer).r3;
            u32 dest = LD32(entry + COPY_ENTRY_DEST);

            if (dest != 0) {
                /* decompressed size is in bits 8-31 of the word at the buffer start */
                u32 size = (LD32(buffer) >> 8) - 4;
                copy_block(buffer + 4, dest, size, &result);
            } else {
                result.r1 = 0;
                result.r3 = swi_r3;
            }
        } else {
            u32 dest = LD32(entry + COPY_ENTRY_DEST);
            u32 size = LD32(entry + COPY_ENTRY_SIZE_OR_BUFFER);
            copy_block(source, dest, size, &result);
        }

        result.flag_lhs = entry;
        result.flag_rhs = COPY_ENTRY_STRIDE;
        entry += COPY_ENTRY_STRIDE;
    }

    return result;
}

/* decompAndCopyData(r0 = copy list) -> r1, r3, C, V (r2 is left by the callees) */
Next decompAndCopyData(void) {
    CopyListResult result = process_copy_list(R0, R1, R3);
    R1 = result.r1;
    R3 = result.r3;
    SET_FLAGS_ADD(result.flag_lhs, result.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── QueueGFXTransfersInList ── */
/* Bit 31 of a transfer's source address: the source is LZ77-packed data that
 * gets unpacked into the entry's buffer before queueing. */
#define GFX_SOURCE_PACKED 0x80000000u

/* Size of one entry in the transfer list handled below. */
#define GFX_TRANSFER_ENTRY_SIZE 12

/* register form: calls SWI_LZ77UnCompReadNormalWrite8bit outside this file, which has no typed C interface yet */
static void lz77_unpack_to_buffer(u32 src, u32 dest) {
    R0 = src;
    R1 = dest;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
}

/* register form: calls QueueByteAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_byte_aligned_transfer(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueByteAlignedGFXTransfer);
}

/* register form: calls QueueHwordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_hword_aligned_transfer(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueHwordAlignedGFXTransfer);
}

/* register form: calls QueueWordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_word_aligned_transfer(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueWordAlignedGFXTransfer);
}

/* register form: calls QueueEightWordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_eight_word_aligned_transfer(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* Walk a list of 12-byte graphics transfer requests, ended by an entry whose
 * source word is 0, and queue each one as a copy to its destination.
 *
 * Each entry:
 *   +0  source data; if GFX_SOURCE_PACKED is set, the low 31 bits point at
 *       LZ77 data that is unpacked into the entry's buffer (+8) first
 *   +4  destination of the queued transfer (0 with a packed source:
 *       unpack only, queue nothing)
 *   +8  plain source: byte count to transfer;
 *       packed source: scratch buffer the data is unpacked into
 *
 * Unpacked data begins with a word whose top 24 bits give its total size in
 * bytes, counting that header word itself.
 */
static void queue_gfx_transfers_in_list(u32 list) {
    for (u32 entry = list; ; entry += GFX_TRANSFER_ENTRY_SIZE) {
        u32 source = LD32(entry);
        if (source == 0)
            break; /* end of the list */

        u32 src, dest, size;

        if (source & GFX_SOURCE_PACKED) {
            /* Unpack the compressed graphics into the scratch buffer. */
            u32 buffer = LD32(entry + 8);
            lz77_unpack_to_buffer(source & ~GFX_SOURCE_PACKED, buffer);

            dest = LD32(entry + 4);
            if (dest == 0)
                continue; /* unpacked only; nothing to queue */

            src = buffer + 4;                 /* skip the size header, */
            size = (LD32(buffer) >> 8) - 4;   /* which counts itself */
        } else {
            src = source;
            dest = LD32(entry + 4);
            size = LD32(entry + 8);
        }

        /* Queue the copy at the widest alignment its size permits: 32-byte
         * bursts when the size is a multiple of 32, else word, halfword or byte. */
        if (size & 1)
            queue_byte_aligned_transfer(src, dest, size);
        else if (size & 3)
            queue_hword_aligned_transfer(src, dest, size);
        else if (size & 0x1F)
            queue_word_aligned_transfer(src, dest, size);
        else
            queue_eight_word_aligned_transfer(src, dest, size);
    }
}

/* QueueGFXTransfersInList(r0 = transfer list) */
/* r1-r3 keep whatever the last queued transfer left in them and r4-r7 are
 * popped back unchanged, so this adapter writes no output registers. */
Next QueueGFXTransfersInList(void) {
    queue_gfx_transfers_in_list(R0);
    RETURN_TO_CALLER();
}

/* ── memory_bcdConvert ── */
/* memory_bcdConvert: packs the value into 8 BCD nibbles, saturating at 99999999.
 * Input: the value to convert. The two extra inputs are passed through unchanged
 * on the saturated path; the loop path leaves them as the final digits and 0.
 * Flags: the original's last flag-setting op is either CMP value, 99999999 (saturated path)
 * or ADDS digits, 0 (conversion path). Both are returned as ADDS operands, since
 * ADDS value, -99999999 yields the same NZCV as CMP value, 99999999. */

typedef struct {
    u32 packed_digits;        /* first result: the packed BCD value */
    u32 limit_or_divisor;     /* second result: the limit, or the last divisor used */
    u32 digits_or_passthrough_a;  /* third result: the digits, or the first extra input */
    u32 counter_or_passthrough_b; /* fourth result: 0, or the second extra input */
    u32 flag_a, flag_b;       /* operands for SET_FLAGS_ADD in the adapter */
} BcdResult;

static BcdResult bcd_convert(u32 value, u32 passthrough_a, u32 passthrough_b) {
    BcdResult res;

    /* Saturate when value - 99999999 is non-negative (signed N flag clear). */
    if ((s32)(value - 99999999u) >= 0) {
        res.packed_digits = 0x99999999;
        res.limit_or_divisor = 99999999u;
        res.digits_or_passthrough_a = passthrough_a;
        res.counter_or_passthrough_b = passthrough_b;
        res.flag_a = value;
        res.flag_b = 0u - 99999999u;   /* -99999999: same NZCV as CMP value, 99999999 */
        return res;
    }

    /* Convert: for each decimal place (10^7 down to 1), count how many times
     * it fits by repeated subtraction, and pack the count into one nibble. */
    u32 digits = 0;
    u32 remainder = value;
    u32 divisor = 0;
    for (u32 i = 0; i < 8; i++) {
        digits <<= 4;
        divisor = off_8000C34[i];
        u32 count = 0;
        while ((s32)(remainder - divisor) >= 0) {
            remainder -= divisor;
            count++;
        }
        digits |= count;
    }

    res.packed_digits = digits;
    res.limit_or_divisor = divisor;        /* last table entry (1) */
    res.digits_or_passthrough_a = digits;
    res.counter_or_passthrough_b = 0;      /* loop counter ends at zero */
    res.flag_a = digits;
    res.flag_b = 0;                        /* ADDS digits, 0: N/Z from digits, C = V = 0 */
    return res;
}

Next memory_bcdConvert(void) {
    BcdResult res = bcd_convert(R0, R2, R3);
    R0 = res.packed_digits;
    R1 = res.limit_or_divisor;
    R2 = res.digits_or_passthrough_a;
    R3 = res.counter_or_passthrough_b;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── countHexDigits_8000C5C ── */
/* Number of hex digits in value, with 0 counting as one digit.
 * Each loop pass drops the lowest nibble, so the loop runs once per digit. */
static u32 count_hex_digits(u32 value) {
    u32 digits;

    if (value == 0)
        return 1;

    digits = 0;
    while (value != 0) {
        digits++;
        value >>= 4;
    }
    return digits;
}

/* countHexDigits_8000C5C(r0 = value) -> r0 = r1 = digit count.
 * The original ends with `mov r0, r1`, which is assembled as `adds r0, r1, #0`,
 * so the flags come from an add of zero: C and V clear, N and Z from the count. */
Next countHexDigits_8000C5C(void) {
    u32 count = count_hex_digits(R0);
    R0 = count;
    R1 = count;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── ShuffleByteList_PrimaryRNG ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, leftover_a, leftover_b, leftover_c; } call_GetPositiveSignedRNG_result;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result call_GetPositiveSignedRNG(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result){ R0, R2, R3, R7 };
}

/* BIOS Div (svc 6): signed r0 / r1. Returns the quotient in r0. The BIOS also
 * leaves the remainder in r1, so callers must restore r1 themselves. */
static u32 bios_div_ShuffleByteList_PrimaryRNG(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Index in [0, modulus) for one RNG draw: value % modulus, computed from the
 * BIOS quotient so the result matches the BIOS remainder. */
static u32 rng_index(u32 rng_value, u32 modulus) {
    u32 quotient = bios_div_ShuffleByteList_PrimaryRNG(rng_value, modulus);
    return rng_value - quotient * modulus;
}

/* What the shuffle hands back to its caller. */
typedef struct {
    u32 modulus;      /* list length used for the draws, unchanged */
    u32 count;        /* swaps left: 0 after the final pass */
    u32 last_index;   /* first index of the final swap */
} ShuffleState;

/* Swap random pairs of bytes in the list, count times. Each pass draws two
 * indices in [0, modulus) and swaps the bytes at those indices. */
static ShuffleState shuffle_byte_list(u8 *list, u32 modulus, u32 count) {
    ShuffleState state;
    u32 index_a, index_b;
    u8 byte_a, byte_b;

    do {
        index_a = rng_index(call_GetPositiveSignedRNG().value, modulus);
        index_b = rng_index(call_GetPositiveSignedRNG().value, modulus);

        byte_a = list[index_a];
        byte_b = list[index_b];
        list[index_a] = byte_b;
        list[index_b] = byte_a;

        count--;
    } while (count != 0);

    state.modulus = modulus;
    state.count = count;
    state.last_index = index_a;
    return state;
}

/* ShuffleByteList_PrimaryRNG(r0 = list, r1 = modulus, r2 = count) */
Next ShuffleByteList_PrimaryRNG(void) {
    u32 list_address = R0;
    ShuffleState state = shuffle_byte_list(G(u8, list_address), R1, R2);
    R0 = list_address;
    R1 = state.modulus;
    R2 = state.count;
    R3 = state.last_index;
    SET_FLAGS_CMP(1, 1);   /* final SUBS r2, #1 took r2 from 1 to 0 */
    RETURN_TO_CALLER();
}

/* ── ShuffleHwordList_SecondaryRNG ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 advance_secondary_rng(void);
/* generated wrapper: GetPositiveSignedRNGSecondary calls its typed function advance_secondary_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNGSecondary(void) {
    return advance_secondary_rng();
}

/* Secondary-RNG draw reduced to a list index in [0, divisor).
 * Same as the BIOS Div (svc 6) remainder: the draw is positive, so the
 * remainder is non-negative and needs no BIOS call. The divisor must be
 * nonzero; the BIOS behaviour for a zero divisor is not reproduced. */
static s32 random_list_index(u32 divisor) {
    u32 draw = call_GetPositiveSignedRNGSecondary();
    return (s32)draw % (s32)divisor;
}

/* Swap the halfword entries at two random indices, `count` times.
 * count is a u32, so 0 wraps and runs 2^32 times, as the original's
 * sub/bne loop does. Returns the remaining count (0). */
u32 shuffle_hword_list(u32 list, u32 count, u32 divisor) {
    u16 *entries = G(u16, list);

    do {
        /* The first draw is taken before the second, as in the original. */
        u32 index_a = random_list_index(divisor);
        u32 index_b = random_list_index(divisor);

        u16 value_a = entries[index_a];
        u16 value_b = entries[index_b];
        entries[index_a] = value_b;
        entries[index_b] = value_a;

        count--;
    } while (count != 0);

    return count;
}

/* ShuffleHwordList_SecondaryRNG: 08000D12-08000D4A THUMB, bn6f asm00_0.s:1471
 * inputs:  r0 = list base, r1 = divisor, r2 = halfword count
 * outputs: r2 = remaining count (0)
 * r0, r1, r4, r5 and r6 are restored to their entry values, as the original's
 * pop does, since the RNG calls may have changed them. r7 is left by the
 * RNG wrapper call. */
Next ShuffleHwordList_SecondaryRNG(void) {
    u32 list = R0, divisor = R1, saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R2 = shuffle_hword_list(list, R2, divisor);
    R0 = list;
    R1 = divisor;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── memory_bcd_8000D84 ── */
/* BCD digits of a broken-down time, packed into one word:
 * byte 3 = hours, byte 2 = minutes, byte 1 = seconds, byte 0 = hundredths. */
struct PackedBcd {
    u32 packed;
    u32 r2_out;   /* value the original leaves in r2 (minutes << 16) */
    u32 r3_out;   /* value the original leaves in r3 (seconds << 8)  */
};

struct Hmsf {
    u32 hours;
    u32 minutes;
    u32 seconds;
    u32 frames;
};

/* Largest play-time frame count shown normally; anything above renders as 99:59:59.99. */
#define MAX_PLAYTIME_FRAMES 0x1499727u

/* register form: calls clock_breakPlayTimeIntoHMSF_8000DE0 outside this file, which has no typed C interface yet */
static struct Hmsf clock_break_playtime_into_hmsf(u32 frames) {
    R0 = frames;
    GUEST_CALL(clock_breakPlayTimeIntoHMSF_8000DE0);
    struct Hmsf t = { R0, R1, R2, R3 };
    return t;
}

/* register form: calls memory_bcdConvert outside this file, which has no typed C interface yet */
static u32 memory_bcd_convert(u32 value) {
    R0 = value;
    GUEST_CALL(memory_bcdConvert);
    return R0;
}

/* register form: BIOS division (swi 6 Div, signed; quotient in r0) */
static s32 bios_div(s32 numerator, s32 denominator) {
    R0 = (u32)numerator;
    R1 = (u32)denominator;
    swi_call(6);
    return (s32)R0;
}

/* Play-time frames -> packed BCD for the save screen's time display.
 * Anything past the cap (~100h of frames) renders as the sentinel 99:59:59.99. */
static struct PackedBcd playtime_to_bcd(u32 frames, u32 r2_in, u32 r3_in) {
    struct PackedBcd out;

    if ((s32)frames > (s32)MAX_PLAYTIME_FRAMES) {
        out.packed = 0x99595999u;   /* BCD 99:59:59.99 */
        out.r2_out = r2_in;
        out.r3_out = r3_in;
        return out;
    }

    struct Hmsf t = clock_break_playtime_into_hmsf(frames);

    u32 hours_bcd   = memory_bcd_convert(t.hours);
    u32 minutes_bcd = memory_bcd_convert(t.minutes);
    u32 seconds_bcd = memory_bcd_convert(t.seconds);
    /* frames (1/60s) -> hundredths of a second */
    u32 centis_bcd  = memory_bcd_convert(bios_div(t.frames * 100u, 60));

    out.packed = centis_bcd
               + (hours_bcd << 24)
               + (minutes_bcd << 16)
               + (seconds_bcd << 8);
    out.r2_out = minutes_bcd << 16;
    out.r3_out = seconds_bcd << 8;
    return out;
}

/* memory_bcd_8000D84(r0 = play time in frames) -> r0 packed BCD; r2/r3 carry
 * shifted BCD minutes/seconds on the normal path and are untouched on overflow. */
Next memory_bcd_8000D84(void) {
    struct PackedBcd res = playtime_to_bcd(R0, R2, R3);
    R0 = res.packed;
    R2 = res.r2_out;
    R3 = res.r3_out;
    RETURN_TO_CALLER();
}

/* ── clock_breakPlayTimeIntoHMSF_8000DE0 ── */
/* Ticks per unit of play time: 60 frames/s, so an hour is 60*60*60 frames. */
#define PLAY_TICKS_PER_HOUR    0x34BC0  /* 216000 */
#define PLAY_TICKS_PER_MINUTE  0xE10    /* 3600 */
#define PLAY_TICKS_PER_SECOND  0x3C     /* 60 */

typedef struct {
    u32 hours;
    u32 minutes;
    u32 seconds;
    u32 frames;
} PlayTimeHMSF;

/* Split a play-time tick count into hours, minutes, seconds and leftover frames.
 * Signed division and remainder match the BIOS Div (SWI 6) the original uses. */
static PlayTimeHMSF break_play_time(u32 play_ticks) {
    s32 remaining = play_ticks;
    PlayTimeHMSF t;

    t.hours = remaining / PLAY_TICKS_PER_HOUR;
    remaining %= PLAY_TICKS_PER_HOUR;

    t.minutes = remaining / PLAY_TICKS_PER_MINUTE;
    remaining %= PLAY_TICKS_PER_MINUTE;

    t.seconds = remaining / PLAY_TICKS_PER_SECOND;
    t.frames = remaining % PLAY_TICKS_PER_SECOND;
    return t;
}

/* clock_breakPlayTimeIntoHMSF_8000DE0(r0 = play ticks) -> r0 = hours, r1 = minutes, r2 = seconds, r3 = frames */
Next clock_breakPlayTimeIntoHMSF_8000DE0(void) {
    PlayTimeHMSF t = break_play_time(R0);
    R0 = t.hours;
    R1 = t.minutes;
    R2 = t.seconds;
    R3 = t.frames;
    RETURN_TO_CALLER();
}

/* ── sub_8000E28 ── */
/* The meaning of the field at +0x18 of the S2001c04 struct isn't shown by this function. */
#define S2001C04_FIELD_18 0x18

typedef struct {
    u32 value;      /* word at +0x18 of the struct */
    u32 structPtr;  /* address of the S2001c04 struct */
} S2001c04Read;

/* Read the word at +0x18 of the struct the toolkit's S2001c04 pointer refers to. */
static S2001c04Read read_s2001c04_field_18(void) {
    S2001c04Read result;

    result.structPtr = (uintptr_t)eToolkit.S2001c04_Ptr;
    result.value = LD32(result.structPtr + S2001C04_FIELD_18);
    return result;
}

/* sub_8000E28(toolkit = A_eToolkit) -> r0 = field value, r3 = struct address */
Next sub_8000E28(void) {
    S2001c04Read result = read_s2001c04_field_18();
    R0 = result.value;
    R3 = result.structPtr;
    RETURN_TO_CALLER();
}

/* ── stub_returnZero_8000E30 ── */
/* stub_returnZero_8000E30 (08000E30): does nothing and returns 0 in r0.
 * The original saves r4-r7 and lr, clears r4, copies it to r0, sets flags
 * from r0 and restores the saved registers, so r6 and the rest of the
 * register state come back unchanged. */
static u32 stub_return_zero(void) {
    return 0;
}

/* stub_returnZero_8000E30: outputs r0 = 0. r6 is restored to its entry value, so it is not written here. */
Next stub_returnZero_8000E30(void) {
    R0 = stub_return_zero();
    RETURN_TO_CALLER();
}

/* ── pickWeightedIndex_8000E3A ── */
/* Weighted random pick from a table of u8 weights.
 *
 * Entry registers: r0 = weight table, r1 = entry count, r10 = toolkit.
 * The routine first draws the RNG once to size a "stir" (high two bits of
 * that draw plus the low two bits of the current frame counter), burns that
 * many more draws, and keeps the last draw (masked to 16 bits) as the roll.
 * It then sums the whole table, takes the roll modulo the total via BIOS
 * Div, adds one to get a target in [1, total], and walks the table from
 * index 0 until the running weight reaches the target. If the walk runs
 * past the end of the table it falls back to index 0.
 *
 * r0 and r2 both receive the chosen index. r3 receives the last table byte
 * the walk loaded (on the fallback path that is the final entry, not the
 * returned index's byte). r4-r7 and lr are left as the caller set them.
 */
typedef struct {
    u32 index;        /* chosen entry -> r0 and r2 */
    u32 last_weight;  /* last table byte the walk loaded -> r3 */
} weighted_pick;

/* register form: calls GetRNG outside this file, which has no typed C interface yet */
static u32 draw_rng(void) {
    GUEST_CALL(GetRNG);
    return R0;
}

/* register form: BIOS Div (swi 6) — must run with the raw guest registers so
 * the hardware/BIOS side effects match; only the remainder (r1) is used here */
static s32 bios_div_remainder(u32 numerator, u32 denominator) {
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return (s32)R1;
}

static weighted_pick pick_weighted_index(u32 table, s32 count, u32 toolkit_addr)
{
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    /* Stir the RNG: one draw to size the stir, then that many more. */
    u32 rng = draw_rng();
    u32 frame = LD16(toolkit->CurFramePtr);
    s32 extra_draws = (rng >> 30) + (frame & 3);

    do {
        rng = draw_rng();
    } while (--extra_draws >= 0);
    rng &= 0xFFFF;

    /* Total weight over all entries. The original sums back to front and
     * reads one entry even for a zero-count table (table[-1]), so a
     * do-while keeps that exact behaviour. */
    s32 total = 0;
    s32 i = count - 1;
    do {
        total += LD8(table + i);
    } while (--i >= 0);

    /* Target point in [1, total]; BIOS Div leaves the remainder in r1. */
    s32 target = bios_div_remainder(rng, total) + 1;

    /* First index whose running weight reaches the target; if the walk
     * passes the end of the table, fall back to index 0. The last byte
     * loaded is kept because the original leaves it behind in r3. */
    weighted_pick res;
    s32 run = 0;
    s32 picked = 0;
    for (;;) {
        res.last_weight = LD8(table + picked);
        run += res.last_weight;
        if (run >= target)
            break;
        picked++;
        if (picked >= count) {
            picked = 0;
            break;
        }
    }
    res.index = picked;
    return res;
}

/* pickWeightedIndex_8000E3A(r0 = weight table, r1 = entry count, r10 = toolkit)
 * -> r0 = chosen index, r2 = chosen index, r3 = last weight byte read */
Next pickWeightedIndex_8000E3A(void) {
    weighted_pick pick = pick_weighted_index(R0, (s32)R1, R10);
    R0 = pick.index;
    R2 = pick.index;
    R3 = pick.last_weight;
    RETURN_TO_CALLER();
}

/* ── GetTitleScreenIconCount ── */
/* Title-screen icon bitmask thresholds */
#define TITLE_ICON_E00  0x0E00
#define TITLE_ICON_370  0x0370
#define TITLE_ICON_340  0x0340
#define TITLE_ICON_3BD  0x03BD

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_set(u16 flag) {
    R0 = flag >> 8;
    R1 = flag & 0xFF;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();
}

/* register form: calls countEventFlagChips_81207F8 outside this file, which has no typed C interface yet */
static u32 get_progress_stat(u32 index) {
    R0 = index;
    GUEST_CALL(countEventFlagChips_81207F8);
    return R0;
}

/* register form: calls TestEventFlagRangeFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_range_set(u16 flag, u32 count) {
    R0 = flag >> 8;
    R1 = flag & 0xFF;
    R2 = count;
    GUEST_CALL(TestEventFlagRangeFromImmediate);
    return !ZERO_FLAG();
}

typedef struct { u32 count; u32 bitmask; } TitleScreenIcons;

/* Tally the icons the player has earned for the title screen.
 * Returns the count and a bitmask indicating which of 9 possible slots are filled. */
static TitleScreenIcons count_title_screen_icons(void) {
    u32 count = 0;
    u32 mask = 0;

    /* Flag E00: special side-story event */
    if (event_flag_set(TITLE_ICON_E00)) { count++; mask |= 0x80; }

    /* Nav progress stat 0 >= 200 (full map explored) */
    if (get_progress_stat(0) >= 200) { count++; mask |= 0x40; }

    /* Nav progress stat 1 >= 39 (PET level threshold) */
    if (get_progress_stat(1) >= 39) { count++; mask |= 0x20; }

    /* Nav progress stat 2 >= 5 (chip count threshold) */
    if (get_progress_stat(2) >= 5) { count++; mask |= 0x10; }

    /* Nav progress stat 5 >= 15 (CP count threshold) */
    if (get_progress_stat(5) >= 15) { count++; mask |= 0x08; }

    /* Nav progress stat 4 >= 29 (PET level threshold) */
    if (get_progress_stat(4) >= 29) { count++; mask |= 0x04; }

    /* Flag 370: completed event (icon bit 1) */
    if (event_flag_set(TITLE_ICON_370)) { count++; mask |= 0x02; }

    /* Flag 340: completed event (icon bit 8) */
    if (event_flag_set(TITLE_ICON_340)) { count++; mask |= 0x100; }

    /* Flag range 3BD, 5 events: all story flags cleared (icon bit 9) */
    if (event_flag_range_set(TITLE_ICON_3BD, 5)) { count++; mask |= 0x200; }

    TitleScreenIcons result = { count, mask };
    return result;
}

/* GetTitleScreenIconCount() -> r0 = icon count, r1 = icon bitmask */
Next GetTitleScreenIconCount(void) {
    TitleScreenIcons icons = count_title_screen_icons();
    R0 = icons.count;
    R1 = icons.bitmask;
    RETURN_TO_CALLER();
}

/* ── init_saveFresh ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_toolkit_initAndVerifyWorkArea_0803F838_result;
/* register form: generated wrapper: toolkit_initAndVerifyWorkArea_0803F838 has no typed C interface yet */
static inline call_toolkit_initAndVerifyWorkArea_0803F838_result call_toolkit_initAndVerifyWorkArea_0803F838(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(toolkit_initAndVerifyWorkArea_0803F838);
    return (call_toolkit_initAndVerifyWorkArea_0803F838_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r3; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R1, R3 };
}

typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_save_writeAndVerifyEWRAMToSRAM_803F79E_result;
/* register form: generated wrapper: save_writeAndVerifyEWRAMToSRAM_803F79E has no typed C interface yet */
static inline call_save_writeAndVerifyEWRAMToSRAM_803F79E_result call_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_writeAndVerifyEWRAMToSRAM_803F79E);
    return (call_save_writeAndVerifyEWRAMToSRAM_803F79E_result){ R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set up a fresh save: initialise and verify the work area and, if that succeeds
 * (Z set), set the two new-game event flags, record `saveValue` in the S2001c04
 * struct and write the save from EWRAM to SRAM.
 * r7, r8, r9, r11 and r12 are only handed on to the callees. */
static void init_fresh_save(u32 saveValue, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_toolkit_initAndVerifyWorkArea_0803F838_result work =
        call_toolkit_initAndVerifyWorkArea_0803F838(r7, r8, r9, r11, r12);
    if (!work.z)
        return;

    call_SetEventFlagFromImmediate(EVENT_E00 >> 8, EVENT_E00 & 0xFF);
    call_SetEventFlagFromImmediate_result flag =
        call_SetEventFlagFromImmediate(EVENT_1001 >> 8, EVENT_1001 & 0xFF);

    u32 saveState = LD32(work.r10 + oToolkit_S2001c04_Ptr);
    ST32(saveState + 0x18, saveValue);

    call_save_writeAndVerifyEWRAMToSRAM_803F79E(
        flag.r1, work.r2, flag.r3, saveValue, work.r5, work.r6, work.r7,
        work.r8, work.r9, work.r11, work.r12);
}

/* init_saveFresh(r0 = value stored at S2001c04 + 0x18); r4-r7 are preserved */
Next init_saveFresh(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    init_fresh_save(R0, R7, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* movflag EVENT_170C sets r0 = 0x17 and r1 = 0x0C for both event-flag calls. */
#define EVENT_170C_R0 0x17u
#define EVENT_170C_R1 0x0Cu

/* Reset the battle state pointers if the battle event flag is set or the map changed,
 * then always clear the battle event flag. */
static void reset_battle_state_if_map_changed(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);

    /* TestEventFlag: Z clear when the flag is set */
    bool event_flag_set_battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC = !call_TestEventFlagFromImmediate(EVENT_170C_R0, EVENT_170C_R1).z;

    bool map_changed =
        LD8(game_state + oGameState_MapGroup) != LD8(game_state + oGameState_LastMapGroup) ||
        LD8(game_state + oGameState_MapNumber) != LD8(game_state + oGameState_LastMapNumber);

    if (event_flag_set_battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC || map_changed) {
        ST32(game_state + oGameState_CurBattleDataPtr, 0);

        u32 battle_data = LD32(toolkit + oToolkit_S2001c04_Ptr);
        ST32(battle_data + 0x1C, 0);
        ST32(battle_data + 0x2C, 0);
        ST32(battle_data + 0x28, 0);
    }

    call_ClearEventFlagFromImmediate(EVENT_170C_R0, EVENT_170C_R1);
}

/* battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC: r10 = toolkit; no results
 * in registers. r4-r7 are restored by the original's pop, so they are left untouched. */
Next battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC(void) {
    reset_battle_state_if_map_changed(R10);
    RETURN_TO_CALLER();
}

/* ── updatePlayerGameState_800107A ── */
/* Copy the overworld player's position and facing from its object into the
 * game state. Position fields are 32-bit fixed-point values. The toolkit is
 * always A_eToolkit. The offsets of X (0x1C) and the facing byte (0x10) on the
 * overworld player object are written as oOWPlayerObject_X and
 * oOWPlayerObject_FacingDirection, following the naming of oOWPlayerObject_Y
 * and oOWPlayerObject_Z. Neither name is in the offset list supplied for this
 * part, so both must exist in the bn6f struct headers for this to compile. */
void copy_overworld_player_to_game_state(void) {
    GameState *game_state = G(GameState, eToolkit.GameStatePtr);
    OWPlayerObject *player_object = G(OWPlayerObject, game_state->OverworldPlayerObjectPtr);

    game_state->PlayerX = player_object->X;
    game_state->PlayerY = player_object->Y;
    game_state->PlayerZ = player_object->Z;
    game_state->FacingDirectionAfterWarp = player_object->FacingDirection;
}

/* Adapter: copies the overworld player's position and facing into the game
 * state. No arguments and no results. */
Next updatePlayerGameState_800107A(void) {
    copy_overworld_player_to_game_state();
    RETURN_TO_CALLER();
}

/* ── saveRealWorldPos_8001092 ── */
/* Store the real-world position, facing and map id into the game state.
 * The game state pointer is reached through the toolkit at r10. */
void save_real_world_position(u32 x, u32 y, u32 z, u32 facing, u32 map_id, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    GameState *game_state = G(GameState, toolkit->GameStatePtr);
    game_state->SavedRealWorldX = x;
    game_state->SavedRealWorldY = y;
    game_state->SavedRealWorldZ = z;
    game_state->SavedRealWorldFacingDirection = facing;
    game_state->SavedRealWorldMapId = map_id;
}

/* saveRealWorldPos_8001092(r0 = x, r1 = y, r2 = z, r3 = facing, r4 = map id, r10 = toolkit) */
Next saveRealWorldPos_8001092(void) {
    save_real_world_position(R0, R1, R2, R3, R4, R10);
    RETURN_TO_CALLER();
}

/* ── GetCurPETNavi ── */
/* GetCurPETNavi: returns the currently equipped PET navi (u8) and the
 * game-state pointer that the caller uses next. */
typedef struct {
    u8 navi;
    u32 game_state;
} CurPETNaviInfo;

/* Reads the equipped navi from the game state, which the toolkit points to. */
static CurPETNaviInfo read_cur_pet_navi(void) {
    CurPETNaviInfo info;
    GameState *state = eToolkit.GameStatePtr;
    info.navi = state->CurPETNavi;
    info.game_state = (uintptr_t)state;
    return info;
}

/* GetCurPETNavi() -> navi and game-state pointer, delivered in the output registers */
Next GetCurPETNavi(void) {
    CurPETNaviInfo info = read_cur_pet_navi();
    R0 = info.navi;
    R3 = info.game_state;
    RETURN_TO_CALLER();
}

/* ── SetCurPETNavi ── */
/* Store the current PET Navi index in the game state.
 * The toolkit is always at A_eToolkit, and the game state pointer is read from it.
 * Returns the game state pointer (the original leaves it in r3). */
static u32 set_cur_pet_navi(u8 navi) {
    u32 game_state = LD32(A_eToolkit + oToolkit_GameStatePtr);
    ST8(game_state + oGameState_CurPETNavi, navi);
    return game_state;
}

/* SetCurPETNavi: r0 = navi index -> r3 = game state pointer */
Next SetCurPETNavi(void) {
    R3 = set_cur_pet_navi((u8)R0);
    RETURN_TO_CALLER();
}

/* ── writeCurPETNaviToS2001c04_Unk07_80010c6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0 };
}

/* Store the current PET navi id into the S2001c04 block of the toolkit.
 * The toolkit pointer is passed in r10; GetCurPETNavi leaves r10 unchanged. */
static void write_cur_pet_navi_to_s2001c04(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    u8 navi_id = call_GetCurPETNavi().r0;
    S2001c04 *s2001c04 = G(S2001c04, toolkit->S2001c04_Ptr);
    s2001c04->CurPETNaviId = navi_id;
}

/* writeCurPETNaviToS2001c04_Unk07_80010c6(r10 = toolkit) -> no results */
Next writeCurPETNaviToS2001c04_Unk07_80010c6(void) {
    write_cur_pet_navi_to_s2001c04(R10);
    RETURN_TO_CALLER();
}

/* ── GetMaxAndCurHPForCurPETNavi_80010D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsHword_result_GetMaxAndCurHPForCurPETNavi_80010D4;
/* register form: generated wrapper: GetCurPETNaviStatsHword has no typed C interface yet */
static inline call_GetCurPETNaviStatsHword_result_GetMaxAndCurHPForCurPETNavi_80010D4 call_GetCurPETNaviStatsHword_GetMaxAndCurHPForCurPETNavi_80010D4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsHword);
    return (call_GetCurPETNaviStatsHword_result_GetMaxAndCurHPForCurPETNavi_80010D4){ R0, R3 };
}

/* GetMaxAndCurHPForCurPETNavi: returns the Navi's current HP (r0) and max HP (r1).
 * Flags and r3 are left as the second stat read left them. */
typedef struct {
    u32 cur_hp;
    u32 max_hp;
} NaviHp;

static NaviHp get_max_and_cur_hp(u32 which_navi) {
    NaviHp hp;
    hp.max_hp = call_GetCurPETNaviStatsHword_GetMaxAndCurHPForCurPETNavi_80010D4(which_navi, oNaviStats_MaxHP).r0;
    hp.cur_hp = call_GetCurPETNaviStatsHword_GetMaxAndCurHPForCurPETNavi_80010D4(which_navi, oNaviStats_CurHP).r0;
    return hp;
}

/* GetMaxAndCurHPForCurPETNavi_80010D4(r0 = which_navi) -> r0 = CurHP, r1 = MaxHP */
Next GetMaxAndCurHPForCurPETNavi_80010D4(void) {
    NaviHp hp = get_max_and_cur_hp(R0);
    R0 = hp.cur_hp;
    R1 = hp.max_hp;
    RETURN_TO_CALLER();
}

/* ── pet_clampNaviStatToCap_80010EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 stat_value, extra_output; } call_GetCurPETNaviStatsHword_result;
/* register form: generated wrapper: GetCurPETNaviStatsHword has no typed C interface yet */
static inline call_GetCurPETNaviStatsHword_result call_GetCurPETNaviStatsHword(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsHword);
    return (call_GetCurPETNaviStatsHword_result){ R0, R3 };
}

typedef struct { u32 result_a, result_b, result_c; bool carry, overflow; } call_SetCurPETNaviStatsHword_result;
/* register form: generated wrapper: SetCurPETNaviStatsHword has no typed C interface yet */
static inline call_SetCurPETNaviStatsHword_result call_SetCurPETNaviStatsHword(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsHword);
    return (call_SetCurPETNaviStatsHword_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Navi stat IDs: the clamped stat is written, and its cap is read from the stat beside it. */
enum {
    NAVI_STAT_CLAMPED = 0x40,   /* stat: value being clamped and stored */
    NAVI_STAT_CAP     = 0x42,   /* stat: cap for NAVI_STAT_CLAMPED */
};

/* Caps the requested value at the navi's cap stat (signed compare), then
 * stores the result as the clamped stat. Nothing is returned. */
void cap_navi_stat_and_store(u32 navi, u32 value) {
    u32 limit = call_GetCurPETNaviStatsHword(navi, NAVI_STAT_CAP).stat_value;
    if ((s32)value > (s32)limit)
        value = limit;
    call_SetCurPETNaviStatsHword(navi, NAVI_STAT_CLAMPED, value);
}

/* pet_clampNaviStatToCap_80010EC(r0 = navi, r1 = value) */
Next pet_clampNaviStatToCap_80010EC(void) {
    cap_navi_stat_and_store(R0, R1);
    RETURN_TO_CALLER();
}

/* ── scriptListRun_8001158 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result_a, result_b, result_c, result_d; } call_sprite_queueOamEntryThunk_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result){ R4, R5, R6, R7 };
}

enum {
    SPRITE_ENTRY_WORDS = 2,                                   /* words per list entry */
    SPRITE_ENTRY_BYTES = SPRITE_ENTRY_WORDS * sizeof(u32)
};

/* Walks a list of two-word sprite entries, ending at the first entry whose
 * first word is zero. Each entry queues one sprite OAM entry with its two
 * words as the first two arguments and zero for the last two. Returns the
 * index of the last entry queued, or 0 if the list is empty. */
static u32 run_script_list(const u32 *list) {
    u32 queued_count = 0;
    for (const u32 *entry = list; entry[0] != 0; entry += SPRITE_ENTRY_WORDS) {
        call_sprite_queueOamEntryThunk_802FE28(entry[0], entry[1], 0, 0);
        queued_count++;
    }
    return queued_count != 0 ? queued_count - 1 : 0;
}

/* scriptListRun_8001158(r0 = list pointer) -> C, V, r1, r2, r3, r5 */
Next scriptListRun_8001158(void) {
    u32 list_address = R0;
    u32 last_index = run_script_list(G(u32, list_address));
    /* C and V come from the original's last pointer advance past the final
     * entry; the terminator test after it only sets N and Z. */
    SET_FLAGS_ADD(list_address + last_index * SPRITE_ENTRY_BYTES, SPRITE_ENTRY_BYTES);
    RETURN_TO_CALLER();
}

/* ── gameState_setUnk09_8001172 ── */
/* Store the jack-out lock state in the game state that the toolkit points to.
 * Returns the game state pointer. */
static u32 set_jack_out_lock_state(u8 lock_state) {
    u32 game_state = LD32(A_eToolkit + oToolkit_GameStatePtr);
    ST8(game_state + oGameState_JackOutLockState, lock_state);
    return game_state;
}

/* gameState_setUnk09_8001172: lock state in R0, toolkit is A_eToolkit; game state returned in R3 */
Next gameState_setUnk09_8001172(void) {
    R3 = set_jack_out_lock_state((u8)R0);
    RETURN_TO_CALLER();
}

/* ── calcAngle_800117C ── */
/* calcAngle_800117C: angle from two packed fixed-point vectors.
 * Takes the high halfword of each argument, runs the BIOS ArcTan2 (SWI 0x0A),
 * and returns the angle shifted down to 8 bits. r2 gets the first argument's
 * sign-extended high halfword. */

/* BIOS ArcTan2 (SWI 0x0A): R0 = x, R1 = y, result in R0 (16-bit angle). */
static u32 bios_arctan2(u32 x, u32 y) { /* register form: a BIOS call (svc 0xA) (noted by the tool) */
    R0 = x;
    R1 = y;
    swi_call(0xA);
    return R0;
}

typedef struct {
    u32 angle;   /* r0: 8-bit angle */
    u32 first_hi; /* r2: sign-extended high halfword of the first argument */
} AngleResult;

static AngleResult calc_angle(u32 first, u32 second) {
    s32 first_hi = (s32)first >> 16;
    s32 second_hi = (s32)second >> 16;
    u32 raw = bios_arctan2(second_hi, first_hi);

    AngleResult result;
    result.angle = raw >> 8;
    result.first_hi = first_hi;
    return result;
}

/* calcAngle_800117C(r0 = first, r1 = second) -> r0 = angle, r2 = first high halfword */
Next calcAngle_800117C(void) {
    AngleResult res = calc_angle(R0, R1);
    R0 = res.angle;
    R2 = res.first_hi;
    RETURN_TO_CALLER();
}

/* ── battle_calcAngleOctant_800118A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 angle, unused; } call_calcAngle_800117C_result;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result call_calcAngle_800117C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result){ R0, R2 };
}

enum {
    ANGLE_EIGHTH_TURN = 0x20,
    DIRECTION_MASK = 3
};

/* Round the vector's angle to the nearest cardinal direction (1..4).
 * A zero vector has no direction. */
u32 angle_octant(u32 dx, u32 dy) {
    if ((dx | dy) == 0)
        return 0;

    u32 angle = call_calcAngle_800117C(dx, dy).angle;
    return (((angle + ANGLE_EIGHTH_TURN) >> 6) & DIRECTION_MASK) + 1;
}

/* battle_calcAngleOctant_800118A(r0 = dx, r1 = dy) -> r0 */
Next battle_calcAngleOctant_800118A(void) {
    R0 = angle_octant(R0, R1);
    RETURN_TO_CALLER();
}

/* ── math_getPolarVector ── */
/* Converts an angle index and a magnitude into a 2D vector using the
 * cos/sin tables (halfword entries, indexed by 2 * angle). Each component
 * is the product shifted right by 8. The raw 32-bit products are also
 * returned, because the original leaves them in the last two output registers. */
typedef struct {
    u32 cosOut;        /* (cos * scale) >> 8 */
    u32 negSinOut;     /* (-sin * scale) >> 8 */
    u32 negSinProduct; /* -sin * scale, unshifted */
    u32 cosProduct;    /* cos * scale, unshifted */
} PolarVector;

static PolarVector polar_vector(u32 angleIndex, u32 scale) {
    /* Table entries are halfwords, so the byte offset is angle * 2. */
    u32 offset = angleIndex << 1;
    /* Cosine table in ROM (signed halfwords); bn6f_structs.h has no typed table for it */
    s32 cosValue = math_cosTable[offset / sizeof(*math_cosTable)];
    /* Sine table in ROM (signed halfwords); bn6f_structs.h has no typed table for it */
    s32 sinValue = byte_80066E0[offset / sizeof(*byte_80066E0)];

    PolarVector v;
    v.cosProduct = cosValue * scale;
    v.negSinProduct = (0u - sinValue) * scale;
    v.cosOut = (s32)v.cosProduct >> 8;
    v.negSinOut = (s32)v.negSinProduct >> 8;
    return v;
}

/* math_getPolarVector(r0 = angle index, r1 = scale) -> r0, r1, r2, r3 */
Next math_getPolarVector(void) {
    PolarVector v = polar_vector(R0, R1);
    R0 = v.cosOut;
    R1 = v.negSinOut;
    R2 = v.negSinProduct;
    R3 = v.cosProduct;
    RETURN_TO_CALLER();
}

/* ── overworldObject_withinBoxCheck_signed_80011D6 ── */
/* Result of the box test: r0 gets 'inside', r2 gets the doubled size. */
typedef struct {
    u32 inside;   /* 1 if the object lies in the box, else 0 */
    u32 extent;   /* size << 1 (the original leaves this in r2) */
} BoxCheckResult;

/* Tests whether (x, y) falls within a box of width and height 2*size centred
 * on (box_x, box_y). Each offset is computed as (coord - box + size) and
 * compared as an unsigned value, so anything below the box wraps to a large
 * number and fails the test. */
static BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
    BoxCheckResult result;
    u32 extent = size << 1;
    u32 offset_x = x - box_x + size;
    u32 offset_y;

    result.extent = extent;
    result.inside = 0;

    if (offset_x >= extent)
        return result;

    offset_y = y - box_y + size;
    if (offset_y >= extent)
        return result;

    result.inside = 1;
    return result;
}

/* overworldObject_withinBoxCheck_signed_80011D6(r0 = x, r1 = y, r2 = box_x, r3 = box_y, r4 = size)
 *   -> r0 = 1 if inside the box, else 0; r2 = size << 1 */
Next overworldObject_withinBoxCheck_signed_80011D6(void) {
    BoxCheckResult box = overworld_box_check(R0, R1, R2, R3, R4);
    R0 = box.inside;
    R2 = box.extent;
    RETURN_TO_CALLER();
}

/* ── battle_calcTargetApproach ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_SWI_Div_result;
/* register form: generated wrapper: SWI_Div has no typed C interface yet */
static inline call_SWI_Div_result call_SWI_Div(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_Div);
    return (call_SWI_Div_result){ R0, R1, R2, R3 };
}

/* register form: generated wrapper: SWI_Sqrt has no typed C interface yet */
static inline u32 call_SWI_Sqrt(u32 r0) {
    R0 = r0;
    GUEST_CALL(SWI_Sqrt);
    return R0;
}

typedef struct {
    u32 zVelocity;   /* r0 */
    u32 frames;      /* r1 */
    u32 speed;       /* r4: halved when a horizontal speed was given */
    u32 currentY;    /* r7: only loaded when a horizontal speed was given */
} TargetApproach;

/* No horizontal travel: if the target height is below the current one, return
 * the time taken to cover the height difference with zero initial Z velocity.
 * Otherwise return zero frames, with `speed` as the velocity. */
static void calc_vertical_approach(u32 position, u32 targetZ, u32 speed, u32 accel,
                                   TargetApproach *result) {
    u32 height = targetZ - LD32(position + 8);

    if ((s32)height >= 0) {
        result->zVelocity = speed;
        result->frames = 0;
        return;
    }

    u32 timeSquared = call_SWI_Div(height, accel >> 8).r0;
    u32 time = call_SWI_Sqrt(timeSquared);
    u32 roundUp = (time & 0xFF) != 0 ? 1 : 0;

    result->frames = (time >> 8) + roundUp;
    result->zVelocity = 0;
}

/* Work out how to get from the X/Y/Z position at `position` to the target,
 * moving at horizontal speed `speed` under Z acceleration `accel`. */
static TargetApproach calc_target_approach(u32 position, u32 targetX, u32 targetY, u32 targetZ,
                                           u32 speed, u32 accel, u32 currentY) {
    TargetApproach result;
    result.speed = speed;
    result.currentY = currentY;

    if (speed == 0) {
        calc_vertical_approach(position, targetZ, speed, accel, &result);
        return result;
    }

    u32 x = LD32(position);
    u32 y = LD32(position + 4);
    result.currentY = y;

    /* horizontal distance to the target */
    u32 dx = (s32)(targetX - x) >> 8;
    u32 dy = (s32)(targetY - y) >> 8;
    u32 distance = call_SWI_Sqrt(dx * dx + dy * dy) << 8;

    /* travel time = distance / speed, rounded to the nearest frame */
    call_SWI_Div_result travel = call_SWI_Div(distance, speed);
    u32 halfSpeed = speed >> 1;
    u32 frames = travel.r0;
    if ((s32)(travel.r1 - halfSpeed) >= 0)
        frames++;
    result.speed = halfSpeed;

    if (frames == 0) {
        /* the original passes the pointer already advanced past X and Y */
        calc_vertical_approach(position + 8, targetZ, halfSpeed, accel, &result);
        return result;
    }

    /* initial Z velocity that lands on the target height after `frames` */
    u32 height = targetZ - LD32(position + 8);
    u32 climbVelocity = call_SWI_Div(height, frames).r0;
    u32 accelCompensation = ((0 - accel) * frames) >> 1;

    result.zVelocity = climbVelocity + accelCompensation;
    result.frames = frames;
    return result;
}

/* battle_calcTargetApproach(r0 = position, r1/r2/r3 = target X/Y/Z, r4 = speed,
 * r6 = Z acceleration) -> r0 = Z velocity, r1 = frames, r4, r7 */
Next battle_calcTargetApproach(void) {
    TargetApproach result = calc_target_approach(R0, R1, R2, R3, R4, R6, R7);
    R0 = result.zVelocity;
    R1 = result.frames;
    R4 = result.speed;
    R7 = result.currentY;
    RETURN_TO_CALLER();
}

/* ── math_getThrowSpeeds ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_calcAngle_800117C_result_math_getThrowSpeeds;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result_math_getThrowSpeeds call_calcAngle_800117C_math_getThrowSpeeds(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result_math_getThrowSpeeds){ R0 };
}

typedef struct { u32 r0, r1, r2; } call_math_getPolarVector_result;
/* register form: generated wrapper: math_getPolarVector has no typed C interface yet */
static inline call_math_getPolarVector_result call_math_getPolarVector(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(math_getPolarVector);
    return (call_math_getPolarVector_result){ R0, R1, R2 };
}

/* BIOS Div: signed num / den. It also leaves |quotient| in r3, which callers of
 * math_getThrowSpeeds see from the last division. */
static s32 bios_div_math_getThrowSpeeds(s32 num, s32 den) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = (u32)num;
    R1 = (u32)den;
    swi_call(6);
    return (s32)R0;
}

/* BIOS Sqrt: integer square root. */
static u32 bios_sqrt(u32 value) { /* register form: a BIOS call (svc 8) (noted by the tool) */
    R0 = value;
    swi_call(8);
    return R0;
}

typedef struct {
    u32 x, y, z;
} ThrowSpeeds;

/* Launch speeds that carry a thrown object from the position at start_ptr
 * (three words: x, y, z) to the target in `duration` frames under `gravity`. */
static ThrowSpeeds get_throw_speeds(u32 start_ptr, u32 target_x, u32 target_y,
                                    u32 target_z, u32 duration, u32 gravity) {
    u32 start_x = LD32(start_ptr);
    u32 start_y = LD32(start_ptr + 4);
    u32 start_z = LD32(start_ptr + 8);
    u32 dx = target_x - start_x;
    u32 dy = target_y - start_y;

    /* Heading and distance on the ground plane */
    u32 angle = call_calcAngle_800117C_math_getThrowSpeeds(dy, dx).r0;
    s32 dx_whole = (s32)dx >> 8;
    s32 dy_whole = (s32)dy >> 8;
    u32 distance = bios_sqrt(dy_whole * (u32)dy_whole
                             + dx_whole * (u32)dx_whole) << 8;

    /* Cover that distance evenly over the flight */
    u32 ground_speed = bios_div_math_getThrowSpeeds(distance, duration);
    call_math_getPolarVector_result ground = call_math_getPolarVector(angle, ground_speed);

    /* Vertical launch speed: (height change - gravity * t^2 / 2) / t */
    s32 gravity_drop = (s32)(duration * duration * gravity) >> 1;
    u32 height_change = target_z - start_z;
    u32 rise_speed = bios_div_math_getThrowSpeeds(height_change - gravity_drop, duration);

    ThrowSpeeds speeds = { ground.r0, ground.r1, rise_speed };
    return speeds;
}

/* math_getThrowSpeeds(r0 = start position, r1/r2/r3 = target x/y/z,
 * r4 = duration, r6 = gravity) -> r0/r1/r2 = x/y/z speeds */
Next math_getThrowSpeeds(void) {
    ThrowSpeeds speeds = get_throw_speeds(R0, R1, R2, R3, R4, R6);
    R0 = speeds.x;
    R1 = speeds.y;
    R2 = speeds.z;
    SET_FLAGS_ADD(R2, 0);
    RETURN_TO_CALLER();
}

/* ── battle_orStateFlags5c_8001382 ── */
/* Set bits in the battle state's alliance permission flags.
 * bits: flag bits to OR in. */
void or_alliance_permission_flags(u32 bits) {
    BattleState *battle_state = G(BattleState, eToolkit.BattleStatePtr);
    u32 flags_addr = (uintptr_t)battle_state + oBattleState_AlliancePermissionFlags;
    u32 flags = LD32(flags_addr);
    ST32(flags_addr, flags | bits);
}

/* battle_orStateFlags5c_8001382(r0 = bits); no outputs */
Next battle_orStateFlags5c_8001382(void) {
    or_alliance_permission_flags(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getStateUnk5c_800139A ── */
/* Returns the alliance permission flags of the current battle state, found through the toolkit.
 * The argument is ignored (the toolkit is always A_eToolkit). It remains only because other
 * files still pass it; drop it once those callers are updated. */
u32 read_alliance_permission_flags(u32 unused_arg) {
    (void)unused_arg;
    BattleState *battle_state = G(BattleState, eToolkit.BattleStatePtr);
    return battle_state->AlliancePermissionFlags;
}

/* battle_getStateUnk5c_800139A() -> r0 = alliance permission flags */
Next battle_getStateUnk5c_800139A(void) {
    R0 = read_alliance_permission_flags(A_eToolkit);
    RETURN_TO_CALLER();
}

/* ── battle_SetStateUnk5c_80013A2 ── */
/* Store the alliance permission flags into the current battle state.
 * Returns the battle state pointer. */
u32 set_alliance_permission_flags(u32 flags) {
    BattleState *battle_state = G(BattleState, eToolkit.BattleStatePtr);
    battle_state->AlliancePermissionFlags = flags;
    return (uintptr_t)battle_state;
}

/* Adapter: the flags come in the first argument register and the battle state pointer goes back in the second. */
Next battle_SetStateUnk5c_80013A2(void) {
    R1 = set_alliance_permission_flags(R0);
    RETURN_TO_CALLER();
}

/* ── calc_hypotFixed12 ── */
/* Hypotenuse of a 12-bit fixed-point vector (x, y), returned in 12-bit fixed point.
 * Squares the integer parts, takes the BIOS square root of the sum, and shifts back. */

/* BIOS Sqrt (SWI 8): r0 = unsigned value in, integer square root out.
 * The original also leaves r1 = y*y and r2 = y (integer parts) set before the call,
 * and the BIOS call does not reset them, so they are set here as well. */
/* register form: the BIOS reads its argument from r0, and r1/r2 must hold the
 * values the original had in them when it issued the call. */
static u32 bios_Sqrt(u32 value, u32 r1_value, u32 r2_value) {
    R0 = value;
    R1 = r1_value;
    R2 = r2_value;
    swi_call(8);
    return R0;
}

static u32 hypot_fixed12(s32 x, s32 y) {
    s32 x_int = x >> 12;
    s32 y_int = y >> 12;
    u32 x_sq = x_int * x_int;
    u32 y_sq = y_int * y_int;
    u32 root = bios_Sqrt(x_sq + y_sq, y_sq, y_int);
    return root << 12;
}

/* calc_hypotFixed12(r0 = x, r1 = y) -> r0
 * r1, r2 and r3 are left as the original code leaves them (see bios_Sqrt). */
Next calc_hypotFixed12(void) {
    R0 = hypot_fixed12((s32)R0, (s32)R1);
    RETURN_TO_CALLER();
}

/* ── copyWords_80014EC ── */
/* Copy `size` bytes (a multiple of 4) of words from src to dst, one word at a time,
 * for a non-overlapping or forward-safe copy. Returns the count before the final decrement,
 * which is what the original's last SUBS compared against 4. */
static u32 copy_words_forward(u32 src, u32 dst, u32 size) {
    u32 before;
    do {
        ST32(dst, LD32(src));
        src += 4;
        dst += 4;
        before = size;
        size -= 4;
    } while ((s32)before > 4);   /* bgt: continue while old size > 4 */
    return before;
}

/* Copy words from the end backwards, for when dst is above src and the ranges overlap.
 * Returns the count before the final decrement, as above. */
static u32 copy_words_backward(u32 src, u32 dst, u32 size) {
    u32 before;
    size -= 4;
    src += size;
    dst += size;
    do {
        ST32(dst, LD32(src));
        src -= 4;
        dst -= 4;
        before = size;
        size -= 4;
    } while ((s32)before >= 4);  /* bge: continue while old size >= 4 */
    return before;
}

/* Copy `size` bytes of words from src to dst, choosing the direction the original picks
 * (signed src < dst means copy backwards). Returns the count before the final decrement. */
static u32 copy_words_copyWords_80014EC(u32 src, u32 dst, u32 size) {
    if ((s32)src < (s32)dst)
        return copy_words_backward(src, dst, size);
    return copy_words_forward(src, dst, size);
}

/* copyWords_80014EC(r0 = src, r1 = dst, r2 = size) -> r0..r7 unchanged, flags from the last size - 4 */
Next copyWords_80014EC(void) {
    u32 before = copy_words_copyWords_80014EC(R0, R1, R2);
    SET_FLAGS_CMP(before, 4);
    RETURN_TO_CALLER();
}

/* ── SeedRNG ── */
/* Initial value the primary RNG seed is reset to. */
#define PRIMARY_RNG_INITIAL_SEED 0xA338244Fu

/* Seed the primary RNG with its fixed initial value.
 * Writes only the seed; no registers are returned. */
static void seed_primary_rng(void) {
    /* The header declares no global for the primary RNG seed */
    ePrimaryRngSeed = PRIMARY_RNG_INITIAL_SEED;
}

/* SeedRNG: () -> () */
Next SeedRNG(void) {
    seed_primary_rng();
    RETURN_TO_CALLER();
}

/* ── GetRNG ── */
/* GetRNG: advance the primary RNG seed (one step of a xorshift-style LCG).
 * Returns the new seed. Also leaves the old seed doubled, the old top bit,
 * and the carry/overflow flags from the final add of (doubled + top bit) + 1
 * for callers that look at them. */

#define RNG_SCRAMBLE 0x873CA9E5u

typedef struct {
    u32 result;   /* new seed */
    u32 shifted;  /* old seed << 1 */
    u32 signBit;  /* old seed >> 31 */
    u32 sum;      /* shifted + signBit, the input to the final flag-setting add */
} RngStep;

static RngStep advance_rng(void) {
    RngStep step;
    u32 seed = ePrimaryRngSeed;   /* Primary RNG seed (the header has no global for it) */

    step.shifted = seed << 1;
    step.signBit = seed >> 31;
    step.sum = step.shifted + step.signBit;

    /* Add 1 and scramble; the stored seed is the result. */
    step.result = (step.sum + 1u) ^ RNG_SCRAMBLE;
    ePrimaryRngSeed = step.result;  /* Primary RNG seed */
    return step;
}

/* GetRNG(): () -> new seed in R0; flags C/V from (R2 + R3) + 1 */
Next GetRNG(void) {
    RngStep step = advance_rng();
    R0 = step.result;
    R2 = step.shifted;
    R3 = step.signBit;
    SET_FLAGS_ADD(step.sum, 1);
    RETURN_TO_CALLER();
}

/* ── GetPositiveSignedRNG ── */
/* GetPositiveSignedRNG: 08001532-0800154C THUMB, bn6f asm00_0.s:2891
 *
 * Advances the primary RNG seed: rotate left by one, add one, XOR with a
 * fixed constant, store back. Returns the new seed with its top bit cleared.
 *
 * The original's last flag-setting ADDS (add r0, #1) overflows only when its
 * operand is 0x7FFFFFFF, and the following LSL/LSR pair leaves C clear. The
 * adapter reproduces that with SET_FLAGS_ADD(sum, overflow_probe), where the
 * probe is 1 only when sum == 0x7FFFFFFF, so the carry stays clear and the
 * overflow flag matches.
 *
 *   inputs:  lr
 *   outputs: c v r0 r2 r3 r7
 *   clobbers (unused by callers): nz r1
 *   preserved: r7 */

#define RNG_XOR_CONSTANT 0x873CA9E5u
#define RNG_SIGN_CLEAR_MASK 0x7FFFFFFFu   /* keeps everything but the top bit */
#define RNG_SIGNED_MAX 0x7FFFFFFFu        /* largest positive s32: +1 overflows */

typedef struct {
    u32 value;          /* new seed with the top bit cleared */
    u32 seed_shl1;      /* old seed << 1 */
    u32 seed_sign;      /* old seed >> 31 */
    u32 flag_lhs;       /* SET_FLAGS_ADD left operand (C/V source) */
    u32 flag_rhs;       /* SET_FLAGS_ADD right operand (C/V source) */
} PositiveRngResult;

static PositiveRngResult step_positive_rng(void) {
    PositiveRngResult out;
    u32 seed = ePrimaryRngSeed;

    /* Rotate left by one: the old top bit lands in bit 0. */
    out.seed_shl1 = seed << 1;
    out.seed_sign = seed >> 31;
    u32 sum = out.seed_shl1 + out.seed_sign;

    /* Advance the seed and store it. */
    u32 next_seed = (sum + 1) ^ RNG_XOR_CONSTANT;
    /* Primary RNG seed */
    ePrimaryRngSeed = next_seed;

    /* Return the seed with its top bit cleared. */
    out.value = next_seed & RNG_SIGN_CLEAR_MASK;

    /* Flag operands: carry always clear, overflow only when sum == INT_MAX. */
    out.flag_lhs = sum;
    out.flag_rhs = (sum == RNG_SIGNED_MAX) ? 1u : 0u;
    return out;
}

/* GetPositiveSignedRNG(lr) -> r0, r2, r3, flags c/v */
Next GetPositiveSignedRNG(void) {
    PositiveRngResult res = step_positive_rng();
    R0 = res.value;
    R2 = res.seed_shl1;
    R3 = res.seed_sign;
    SET_FLAGS_ADD(res.flag_lhs, res.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── GetRNGSecondary ── */
/* Constant XORed into the secondary RNG seed on every step (the original's rng_80015A0). */
#define RNG_SECONDARY_XOR 0x873CA9E5u

/* Results of one RNG step: the new seed, the XOR constant, and the
 * old seed's top bit. */
typedef struct {
    u32 new_seed;
    u32 xor_constant;
    u32 old_sign_bit;
} RngStepResult;

/* Advance the secondary RNG seed: shift left by one, add the old top bit back
 * in as the low bit, add one, then XOR with the constant. Stores the new seed. */
static RngStepResult advance_secondary_rng_GetRNGSecondary(void) {
    u32 old_seed = eSecondaryRngSeed;
    u32 old_sign_bit = old_seed >> 31;
    u32 shifted = old_seed << 1;
    u32 new_seed = ((shifted + old_sign_bit) + 1) ^ RNG_SECONDARY_XOR;

    eSecondaryRngSeed = new_seed;

    RngStepResult result;
    result.new_seed = new_seed;
    result.xor_constant = RNG_SECONDARY_XOR;
    result.old_sign_bit = old_sign_bit;
    return result;
}

/* GetRNGSecondary: 0800154C-08001562 THUMB
 *   inputs:  lr
 *   outputs: r0 r1 r3 r7 (r7 is restored by the original, so it is not written here)
 *   clobbers: nz c v r2
 *   preserved: r7 */
Next GetRNGSecondary(void) {
    RngStepResult result = advance_secondary_rng_GetRNGSecondary();
    R0 = result.new_seed;
    R1 = result.xor_constant;
    R3 = result.old_sign_bit;
    RETURN_TO_CALLER();
}

/* ── GetPositiveSignedRNGSecondary ── */
/* Advance the secondary RNG: rotate the seed left by one bit, add one, then XOR
 * with the feedback constant. The new seed is stored back. The value returned is
 * the new seed with bit 31 cleared, so it is never negative. */
#define SECONDARY_RNG_FEEDBACK 0x873CA9E5u
#define SECONDARY_RNG_POSITIVE_MASK 0x7FFFFFFFu

u32 advance_secondary_rng(void) {
    u32 seed = eSecondaryRngSeed;       /* Secondary RNG seed */
    u32 rotated = (seed << 1) + (seed >> 31);   /* rotate left by 1 */
    u32 next_seed = (rotated + 1) ^ SECONDARY_RNG_FEEDBACK;
    eSecondaryRngSeed = next_seed;       /* Secondary RNG seed */
    return next_seed & SECONDARY_RNG_POSITIVE_MASK;   /* clear the sign bit */
}

/* GetPositiveSignedRNGSecondary(): r0 = positive random value.
 * r7 is saved and restored by the original, so it is not touched here. */
Next GetPositiveSignedRNGSecondary(void) {
    R0 = advance_secondary_rng();
    RETURN_TO_CALLER();
}

/* ── bg_ClearTilesAndReloadGraphics_80015B4 ── */
/* BG tile ID area of VRAM, and the number of bytes cleared there. */
enum {
    BG_TILE_ID_VRAM_ADDR = 0x0600E000,
    BG_TILE_ID_CLEAR_BYTES = 0x2000,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 fill_control, fill_value; } call_ZeroFillByEightWords_result;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result call_ZeroFillByEightWords(u32 dest_addr, u32 byte_count) {
    R0 = dest_addr;
    R1 = byte_count;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result){ R2, R3 };
}

void zero_fill_bg_tile_id_blocks(u32 toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks(A_eToolkit);
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850(void) {
    copy_init_data_blocks();
}

/* Clear the BG tile ID area of VRAM, then reload the graphics that depend on it. */
static void clear_bg_tiles_and_reload_graphics(void) {
    call_ZeroFillByEightWords(BG_TILE_ID_VRAM_ADDR, BG_TILE_ID_CLEAR_BYTES);
    call_ZeroFillGFX30025c0();
    call_copyMemory_8001850();
}

/* bg_ClearTilesAndReloadGraphics_80015B4(): no arguments, no results, flags untouched. */
Next bg_ClearTilesAndReloadGraphics_80015B4(void) {
    clear_bg_tiles_and_reload_graphics();
    RETURN_TO_CALLER();
}

/* ── copyToVRAMAndClear_iBGTileIdBlocks_Ptr ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 copy_result; } call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){ R3 };
}

/* register form: generated wrapper: FillByEightWords has no typed C interface yet */
static inline void call_FillByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(FillByEightWords);
}

/* Tile-ID block copy: CopyByEightWords(blocks, 0x600E000, 0x2000) into BG VRAM,
 * then FillByEightWords(blocks, 0x800, 0x02FF02FF) on the same buffer. */
#define BG_TILE_ID_VRAM_DEST  0x600E000u
#define BG_TILE_ID_COPY_SIZE  0x2000u
#define BG_TILE_ID_FILL_SIZE  0x800u
#define BG_TILE_ID_FILL_VALUE 0x02FF02FFu

static void copy_and_clear_bg_tile_blocks(void) {
    /* The buffer pointer is read from the toolkit before each call, as the original does. */
    u32 blocks = eToolkit.iBGTileIdBlocks_Ptr;
    call_CopyByEightWords(blocks, BG_TILE_ID_VRAM_DEST, BG_TILE_ID_COPY_SIZE);

    blocks = eToolkit.iBGTileIdBlocks_Ptr;
    call_FillByEightWords(blocks, BG_TILE_ID_FILL_SIZE, BG_TILE_ID_FILL_VALUE);
}

/* copyToVRAMAndClear_iBGTileIdBlocks_Ptr: uses the global toolkit. No outputs. */
Next copyToVRAMAndClear_iBGTileIdBlocks_Ptr(void) {
    copy_and_clear_bg_tile_blocks();
    RETURN_TO_CALLER();
}

/* ── toolkit_applyOverlayPalette_80015FC ── */
/* Copies the 8-byte palette entry entry_index from the ROM table at byte_8001618
 * into the toolkit's render-info write area (the block at +4 of the render-info
 * pointer). Returns the address of that write area. */
static u32 apply_overlay_palette(u32 entry_index) {
    u32 entry_addr = A_byte_8001618 + (entry_index << 3);
    u32 write_area = (uintptr_t)eToolkit.RenderInfoPtr + 4;
    u32 word;

    /* copy the two words of the entry, in order */
    for (word = 0; word < 2; word++)
        ST32(write_area + word * 4, LD32(entry_addr + word * 4));
    return write_area;
}

Next toolkit_applyOverlayPalette_80015FC(void) {
    u32 write_area = apply_overlay_palette(R0);
    R2 = write_area;
    R3 = A_eToolkit;
    SET_FLAGS_ADD(write_area - 4, 4);
    RETURN_TO_CALLER();
}

/* ── map_lookupMapIdByGroupAndNumber_8001708 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool c, v; } call_toolkit_applyOverlayPalette_80015FC_result;
/* register form: generated wrapper: toolkit_applyOverlayPalette_80015FC has no typed C interface yet */
static inline call_toolkit_applyOverlayPalette_80015FC_result call_toolkit_applyOverlayPalette_80015FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
    return (call_toolkit_applyOverlayPalette_80015FC_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Look up the map ID for a (group, number) pair and pass it to the overlay palette routine.
 * Groups below INTERNET_MAP_GROUP_START index the real-world table. Higher groups index the
 * internet table, with the start subtracted first. Parameters are full 32-bit register values
 * because the original compares and indexes with all of them. */
static void map_lookupMapIdByGroupAndNumber(u32 map_group, u32 map_number) {
    u32 table;
    u32 index;
    u32 group_row;
    u32 map_id;

    if ((s32)map_group >= (s32)INTERNET_MAP_GROUP_START) {
        table = A_off_8033878;
        index = map_group - INTERNET_MAP_GROUP_START;
    } else {
        table = A_off_803385C;
        index = map_group;
    }

    /* Each table entry is a pointer to that group's array of map IDs. */
    group_row = LD32(table + (index << 2));
    map_id = LD8(group_row + map_number);

    call_toolkit_applyOverlayPalette_80015FC(map_id);
}

/* map_lookupMapIdByGroupAndNumber_8001708(r0 = map group, r1 = map number) -> (none)
 * The outputs r3, c and v are left by the applyOverlayPalette call. */
Next map_lookupMapIdByGroupAndNumber_8001708(void) {
    map_lookupMapIdByGroupAndNumber(R0, R1);
    RETURN_TO_CALLER();
}

/* ── render_flushDisplayRegisters_800172C ── */
/* register form: calls CopyWords outside this file, which has no typed C interface yet */
static void call_copy_words(u32 src, u32 dest, u32 count) {
    R0 = src;
    R1 = dest;
    R2 = count;
    GUEST_CALL(CopyWords);
}

/* register form: calls CopyHalfwords outside this file, which has no typed C interface yet */
static void call_copy_halfwords(u32 src, u32 dest, u32 count) {
    R0 = src;
    R1 = dest;
    R2 = count;
    GUEST_CALL(CopyHalfwords);
}

/* Copy display-registers data from the toolkit's cached tables into hardware I/O.
 * Returns the render_info pointer so the adapter can reproduce the ADDS flag. */
static u32 render_display_registers(u32 tk_addr) {
    Toolkit *tk = G(Toolkit, tk_addr);
    /* RenderInfo holds the cached DISPCNT, BG0CTL, mosaic, etc. */
    RenderInfo *ri = G(RenderInfo, tk->RenderInfoPtr);

    /* Mosaic size (halfword at RenderInfo+2) -> MOSAIC register */
    REG_MOSAIC = ri->MosaicSize;

    /* BG0 control block: 0x38 bytes starting at RenderInfo+4 */
    call_copy_words((uintptr_t)ri + 4, A_BG0Control, 0x38);

    /* Window0 horizontal dimensions: 12 halfwords from toolkit's window table */
    call_copy_halfwords(tk->Unk200f3a0_Ptr,
                        A_Window0HorizontalDimensions, 0xc);

    /* Color-special-effects selection: word + halfword fade coefficient */
    S2009740 *fx = G(S2009740, tk->Unk2009740_Ptr);
    ST32(A_ColorSpecialEffectsSelection,     LD32(fx));
    REG_BLDY = LD16((uintptr_t)fx + 4);

    /* DISPCNT low halfword from the render-info header */
    REG_DISPCNT = ri->LCDControl;

    return (uintptr_t)ri;
}

/* render_flushDisplayRegisters_800172C(r10 = Toolkit) -> v from (render_info + 4) */
Next render_flushDisplayRegisters_800172C(void) {
    u32 ri = render_display_registers(R10);
    SET_FLAGS_ADD(ri, 4);
    RETURN_TO_CALLER();
}

/* ── SetRenderInfoLCDControl ── */
/* SetRenderInfoLCDControl: stores the LCD control value into the render info
 * block that the toolkit points to. Returns that render info pointer. */
static u32 set_render_info_lcd_control(u16 lcd_control) {
    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);
    render_info->LCDControl = lcd_control;
    return (uintptr_t)render_info;
}

/* SetRenderInfoLCDControl(r0 = LCD control) -> r1 = render info */
Next SetRenderInfoLCDControl(void) {
    R1 = set_render_info_lcd_control((u16)R0);
    RETURN_TO_CALLER();
}

/* ── GetRenderInfoLCDControl ── */
/* Read the LCD control value (DISPCNT) from the current frame's render info
 * block, which the toolkit points to.
 *
 * The parameter is unused, because the toolkit is the global A_eToolkit. It is
 * still here because other files call this function with this signature.
 * That conflicts with the "no toolkit parameter" rule, so the idiomatic check
 * may still flag it. Removing it requires updating those callers too. */
u16 get_render_info_lcd_control(u32 unused_toolkit) {
    (void)unused_toolkit;

    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);
    return render_info->LCDControl;
}

/* GetRenderInfoLCDControl() -> r0 = LCD control. Clobbers r1 only. */
Next GetRenderInfoLCDControl(void) {
    R0 = get_render_info_lcd_control(A_eToolkit);
    RETURN_TO_CALLER();
}

/* ── renderInfo_8001788 ── */
/* renderInfo_8001788: zero the render-entry counts and BG scroll registers
 * in the toolkit's RenderInfo block, so the frame starts from a clean state.
 *
 * Signature conflict: files outside this part call clear_render_info(u32), so
 * the parameter has to stay until those callers change with it. It is unused;
 * the toolkit is read from its fixed address. */
void clear_render_info(u32 unused_toolkit) {
    (void)unused_toolkit;

    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);

    render_info->RenderEntryCountA = 0;
    render_info->RenderEntryCountB = 0;
    render_info->BGScrollXOffset = 0;
    render_info->BGScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG3ScrollY = 0;
    render_info->BG2ScrollX = 0;
}

/* renderInfo_8001788() -> () */
Next renderInfo_8001788(void) {
    clear_render_info(A_eToolkit);
    RETURN_TO_CALLER();
}

/* ── renderInfo_80017A0 ── */
/* Clear the mosaic size in the render info block that the toolkit points to.
 * Leaves the rest of the render info untouched. */
void clear_render_mosaic_size(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    RenderInfo *render_info = G(RenderInfo, toolkit->RenderInfoPtr);
    render_info->MosaicSize = 0;
}

/* renderInfo_80017A0(r10 = toolkit) -> () */
Next renderInfo_80017A0(void) {
    clear_render_mosaic_size(R10);
    RETURN_TO_CALLER();
}

/* ── zeroFillVRAM ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_ZeroFillByEightWords_result_zeroFillVRAM;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result_zeroFillVRAM call_ZeroFillByEightWords_zeroFillVRAM(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result_zeroFillVRAM){ R1, R2, R3 };
}

/* Zero the four VRAM regions, using the word counts the original passes (8-word units). */
#define VRAM_REGION_0  0x06000000u
#define VRAM_REGION_1  0x06004000u
#define VRAM_REGION_2  0x06008000u
#define VRAM_REGION_3  0x0600C000u

#define VRAM_REGION_0_UNITS  0x40
#define VRAM_REGION_1_UNITS  0x40
#define VRAM_REGION_2_UNITS  0x40
#define VRAM_REGION_3_UNITS  0x20

static void zero_fill_vram(void) {
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_0, VRAM_REGION_0_UNITS);
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_1, VRAM_REGION_1_UNITS);
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_2, VRAM_REGION_2_UNITS);
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_3, VRAM_REGION_3_UNITS);
}

/* zeroFillVRAM: () -> (); r2/r3 are left as the last ZeroFillByEightWords call returned them. */
Next zeroFillVRAM(void) {
    zero_fill_vram();
    RETURN_TO_CALLER();
}

/* ── ZeroFill_byte_3001960 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 dest_end, count_left, spare_word; bool carry, overflow; } call_ZeroFillByHalfword_result;
/* register form: generated wrapper: ZeroFillByHalfword has no typed C interface yet */
static inline call_ZeroFillByHalfword_result call_ZeroFillByHalfword(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByHalfword);
    return (call_ZeroFillByHalfword_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* The palette_3001960 buffer is 4 bytes: 2 halfwords. */
enum { PALETTE_3001960_HALFWORDS = 2 };

/* Zero the 2-unit palette_3001960 buffer by calling ZeroFillByHalfword with count 2. */
void zero_fill_palette_3001960(void) {
    call_ZeroFillByHalfword(A_palette_3001960, PALETTE_3001960_HALFWORDS);
}

/* ZeroFill_byte_3001960: no inputs or outputs; returns to the caller via lr. */
Next ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
    RETURN_TO_CALLER();
}

/* ── main_zeroFill_80017EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Halfwords cleared at each palette target: the two first colors. */
enum { PALETTE_CLEAR_HALFWORDS = 2 };
/* BG palette RAM; its first halfword is the backdrop color. */
enum { BG_PALETTE_RAM_ADDR = 0x5000000 };

typedef struct { u32 remaining_halfwords; u32 end_address; } call_ZeroFillByHalfword_result_main_zeroFill_80017EC;
/* register form: generated wrapper: ZeroFillByHalfword has no typed C interface yet */
static inline call_ZeroFillByHalfword_result_main_zeroFill_80017EC call_ZeroFillByHalfword_main_zeroFill_80017EC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByHalfword);
    return (call_ZeroFillByHalfword_result_main_zeroFill_80017EC){ R2, R3 };
}

/* Zero two halfwords of the work palette buffer, then two halfwords at palette RAM
 * (0x05000000, the backdrop color). Each ZeroFillByHalfword call takes (address, count). */
static void zero_fill_palette_buffers(void) {
    call_ZeroFillByHalfword_main_zeroFill_80017EC(A_palette_3001960, PALETTE_CLEAR_HALFWORDS);
    call_ZeroFillByHalfword_main_zeroFill_80017EC(BG_PALETTE_RAM_ADDR, PALETTE_CLEAR_HALFWORDS);
}

/* main_zeroFill_80017EC: no inputs used, no outputs, returns to caller. */
Next main_zeroFill_80017EC(void) {
    zero_fill_palette_buffers();
    RETURN_TO_CALLER();
}

/* ── copyPalletesToIWRAM_8001808 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_CopyByEightWords_result_copyPalletesToIWRAM_8001808;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_copyPalletesToIWRAM_8001808 call_CopyByEightWords_copyPalletesToIWRAM_8001808(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_copyPalletesToIWRAM_8001808){ R3 };
}

/* copyPalletesToIWRAM_8001808 copies a 0x200-byte palette buffer into palette RAM at 0x05000000.
 * The name says IWRAM, but the destination is the GBA palette RAM. */
#define PALETTE_RAM_ADDR     0x5000000u
#define PALETTE_COPY_BYTES   (0x20u << 4)   /* 0x200 bytes: 16 palettes of 16 colours? (32 bytes * 16) */

static void copy_palettes_to_palette_ram(void) {
    call_CopyByEightWords_copyPalletesToIWRAM_8001808(A_iPalette3001B60, PALETTE_RAM_ADDR, PALETTE_COPY_BYTES);
}

Next copyPalletesToIWRAM_8001808(void) {
    copy_palettes_to_palette_ram();
    RETURN_TO_CALLER();
}

/* ── zeroFill_e2009740 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_ZeroFillByWord_result_zeroFill_e2009740;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_zeroFill_e2009740 call_ZeroFillByWord_zeroFill_e2009740(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_zeroFill_e2009740){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* zeroFill_e2009740: clears the 8-byte buffer at toolkit->Unk2009740_Ptr.
 * Calls ZeroFillByWord(buffer, 8 bytes). The original leaves r2 holding the
 * toolkit pointer it copied from r10, so the adapter restores that value after the call. */
u32 zero_fill_toolkit_buffer(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S2009740 *buffer = G(S2009740, toolkit->Unk2009740_Ptr);
    call_ZeroFillByWord_zeroFill_e2009740((uintptr_t)buffer, 8);
    return toolkit_addr;
}

/* zeroFill_e2009740(r10 = toolkit) -> returns to lr; r2 = toolkit */
Next zeroFill_e2009740(void) {
    R2 = zero_fill_toolkit_buffer(R10);
    RETURN_TO_CALLER();
}

/* ── zeroFill_e200F3A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_ZeroFillByWord_result_zeroFill_e200F3A0;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_zeroFill_e200F3A0 call_ZeroFillByWord_zeroFill_e200F3A0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_zeroFill_e200F3A0){ R2, R3 };
}

/* Zero the 12-byte block whose pointer is stored in the toolkit's
 * Unk200f3a0 slot. The caller passes the toolkit pointer in r10. */
void zero_fill_unk200f3a0_block(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S200F3A0 *block = G(S200F3A0, toolkit->Unk200f3a0_Ptr);
    call_ZeroFillByWord_zeroFill_e200F3A0((uintptr_t)block, 0xC);
}

/* zeroFill_e200F3A0(r10 = toolkit). r2 and r3 are left as ZeroFillByWord returns them. */
Next zeroFill_e200F3A0(void) {
    zero_fill_unk200f3a0_block(R10);
    RETURN_TO_CALLER();
}

/* ── ZeroFillGFX30025c0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool z, n, c, v; } call_ZeroFillByEightWords_result_ZeroFillGFX30025c0;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result_ZeroFillGFX30025c0 call_ZeroFillByEightWords_ZeroFillGFX30025c0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result_ZeroFillGFX30025c0){ R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the BG tile ID block table of the toolkit with 0x2000 words of zeros.
 * Takes the toolkit pointer (the original's r10). */
void zero_fill_bg_tile_id_blocks(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    u32 blocks = toolkit->iBGTileIdBlocks_Ptr;
    call_ZeroFillByEightWords_ZeroFillGFX30025c0(blocks, 0x2000);
}

/* ZeroFillGFX30025c0: r10 = toolkit -> clears the BG tile ID blocks.
 * The callee leaves r1-r3 as they are, so nothing is written here. */
Next ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks(R10);
    RETURN_TO_CALLER();
}

/* ── copyMemory_8001850 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 dst_end; u32 ctrl_after; u32 aux_after; bool z, n, c; } call_CopyByEightWords_result_copyMemory_8001850;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_copyMemory_8001850 call_CopyByEightWords_copyMemory_8001850(u32 src, u32 dst, u32 size_bytes) {
    R0 = src;
    R1 = dst;
    R2 = size_bytes;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_copyMemory_8001850){ R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

/* Load sizes and destinations for the init data blocks. */
enum {
    COMMON_BG_TILES_VRAM = 0x0600D400,   /* VRAM address for the common BG tile graphics */
    COMMON_BG_TILES_BYTES = 0x800,       /* size of the common BG tile graphics block */
    CHATBOX_PALETTE_BYTES = 0x20         /* size of the chatbox palette: 16 colors of 2 bytes */
};

/* copyMemory_8001850: copies two data blocks during init.
 * First, a large block from ROM (initCommonBgTileGfx_86A5520) into VRAM at COMMON_BG_TILES_VRAM.
 * Second, a small block from ROM (chatboxPalette_86BEC80) into IWRAM buffer unk_3001B40. */
void copy_init_data_blocks(void) {
    call_CopyByEightWords_copyMemory_8001850(A_initCommonBgTileGfx_86A5520, COMMON_BG_TILES_VRAM, COMMON_BG_TILES_BYTES);
    call_CopyByEightWords_copyMemory_8001850(A_chatboxPalette_86BEC80, A_unk_3001B40, CHATBOX_PALETTE_BYTES);
}

/* copyMemory_8001850(): no register arguments, no results of its own.
 * The callee wrappers leave r2/r3 as the original does. */
Next copyMemory_8001850(void) {
    copy_init_data_blocks();
    RETURN_TO_CALLER();
}

/* ── bgmap_WriteTileIdAtBlock_800187C ── */
/* Results of bgmap_WriteTileIdAtBlock_800187C, returned to the adapter. */
typedef struct {
    u32 offset;          /* byte offset of the block inside the tile-ID map */
    u32 address;         /* guest address the tile ID was written to */
    u32 screen_offset;   /* screen << 11, returned as the screen offset */
    u32 map_base;        /* tile-ID block table pointer; used for the flags */
} TileIdWriteResult;

/* Write a tile ID into the BG tile-ID map at (column, row, screen).
 * Each entry is 16 bits: 2 bytes per column, 64 bytes per row, 2048 bytes per screen. */
static TileIdWriteResult write_tile_id_at_block(u32 column, u32 row,
                                                u32 screen, u32 tile_id) {
    TileIdWriteResult result;

    result.screen_offset = screen << 11;
    result.offset = (column << 1) + (row << 6) + result.screen_offset;
    result.map_base = eToolkit.iBGTileIdBlocks_Ptr;
    result.address = result.map_base + result.offset;
    ST16(result.address, tile_id);
    return result;
}

/* bgmap_WriteTileIdAtBlock_800187C(column, row, screen, tile ID) with the toolkit at A_eToolkit
 * -> offset, address, screen offset; flags from the final address add. */
Next bgmap_WriteTileIdAtBlock_800187C(void) {
    TileIdWriteResult result = write_tile_id_at_block(R0, R1, R2, R3);
    R0 = result.offset;
    R1 = result.address;
    R2 = result.screen_offset;
    SET_FLAGS_ADD(result.map_base, result.offset);
    RETURN_TO_CALLER();
}

/* ── bgTileIdBlit_8001890 ── */
/* Copies a block of 16-bit tile IDs from a source buffer into the BG tile-ID map.
 *
 * tileX, tileY and layer select the top-left destination: the map base for the
 * layer, plus tileX * 2 bytes, plus tileY * 64 bytes (one 32-tile row per tileY).
 * Each row copies `width` halfwords (at least one) from `src`, then the
 * destination moves down one 64-byte row. The loop runs `rows` times
 * (at least once). */
typedef struct {
    u32 tile_x2;     /* tileX * 2, the byte offset of the first column */
    u32 row_dst;     /* destination of the row after the last copied row */
    u32 col_reset;   /* always 0 after the row loop */
    u32 src_end;     /* source pointer after the last copy */
    u32 rows_left;   /* rows count after the last decrement, used for the flags */
} BgCopyResult;

static BgCopyResult copy_tile_block(u32 tileX, u32 tileY, u32 layer, u32 src,
                                    u32 width, u32 rows) {
    BgCopyResult res;
    u32 row_start = eToolkit.iBGTileIdBlocks_Ptr;
    row_start += layer << 11;
    row_start += tileX << 1;
    row_start += tileY << 6;

    u32 rows_left = rows;
    do {
        u32 dst = row_start;
        s32 col = 0;
        /* Copy one row: do-while, so at least one halfword is always copied. */
        do {
            ST16(dst, LD16(src));
            src += 2;
            dst += 2;
            col++;
        } while (col < (s32)width);

        row_start += 0x40;
        rows_left--;
    } while ((s32)rows_left > 0);

    res.tile_x2 = tileX << 1;
    res.row_dst = row_start;
    res.col_reset = 0;
    res.src_end = src;
    res.rows_left = rows_left;
    return res;
}

/* bgTileIdBlit_8001890(r0 = tileX, r1 = tileY, r2 = layer, r3 = src, r4 = width,
 *             r5 = rows, r10 = toolkit) -> r0..r3, flags from (rows_left - 0) */
Next bgTileIdBlit_8001890(void) {
    BgCopyResult res = copy_tile_block(R0, R1, R2, R3, R4, R5);
    R0 = res.tile_x2;
    R1 = res.row_dst;
    R2 = res.col_reset;
    R3 = res.src_end;
    SET_FLAGS_CMP(res.rows_left, 0);
    RETURN_TO_CALLER();
}

/* ── CopyBackgroundTiles ── */
/* Calls iCopyBackgroundTiles through its code address (Thumb entry, +1).
 * The routine takes its arguments in r0-r5 and r10, which are left untouched here.
 * register form: a call through a code address has no typed wrapper, so the
 * guest registers carry the arguments and results. */
static void run_tile_copy_routine(void) {
    GUEST_CALL_ADDR(A_iCopyBackgroundTiles + 1);
}

/* CopyBackgroundTiles(j, i, which_tile_block_32x32, tile_ids, j_size, i_size) -> ()
 * Copies a block of background tiles. The arguments stay in r0-r5 and r10 for
 * the routine. The original pops r6, r7 and lr after the call, so the adapter
 * restores them, since the routine may change them. */
Next CopyBackgroundTiles(void) {
    u32 saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    run_tile_copy_routine();
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── call_sub_3005EBA ── */
/* call_sub_3005EBA: 080018D0-080018E0 THUMB, bn6f asm00_0.s:3462.
 * Pure call-through: saves r6, r7 and the return address on the guest stack, calls
 * sub_3005EBA with the caller's registers untouched, then restores r6/r7 and returns
 * to the saved return address. */

/* register form: the saved frame lives on the guest stack, and the callee reads and
 * writes the guest registers directly (its results are whatever it leaves in r0-r5,
 * lr and the flags). Nothing here can be expressed as typed values without changing
 * behaviour. */
static void call_sub_3005EBA_with_frame(void) {
    u32 frame = SP - 12;
    SP = frame;
    ST32(frame, R6);
    ST32(frame + 4, R7);
    ST32(frame + 8, LR);

    GUEST_CALL_ADDR(A_sub_3005EBA + 1);   /* mov lr, pc; bx r7 */

    R6 = LD32(frame);
    R7 = LD32(frame + 4);
    LR = LD32(frame + 8);                 /* pop {pc}: return address to the caller */
    SP = frame + 12;
}

/* Thin adapter: the caller's registers pass straight through to sub_3005EBA. */
Next call_sub_3005EBA(void) {
    call_sub_3005EBA_with_frame();
    RETURN_TO_CALLER();
}

/* ── bg_writeTileIdRow_80018E0 ── */
/* Result of the tile-row copy: the values the original leaves in its working
 * registers. The saved registers need no handling here. */
typedef struct {
    u32 endColumn;   /* column just past the last tile written, wrapped to the row */
    u32 columnMask;  /* always 0x1F, the column mask used by the loop */
    u32 layerOffset; /* layer << 11, byte offset of the selected tile-id block */
    u32 srcEnd;      /* source pointer advanced past the copied halfwords */
    s32 remaining;   /* loop counter after the run; the adapter sets the flags from it */
} BgRowWrite;

/* Copy a horizontal run of tile ids into one of the game's 32x32 BG tile-id
 * maps (the toolkit's iBGTileIdBlocks array). `layer` picks the 0x800-byte
 * block (32x32 u16 entries), `row` the row (64 bytes per row), `startColumn`
 * the starting column. Columns wrap at 32 (mask 0x1F), so a run longer than a
 * row continues on the same row from its left edge. Always writes at least one
 * tile, matching the original's do-while (a non-positive count decrements once
 * and stops). */
static BgRowWrite bg_write_tile_row(u32 startColumn, u32 row, u32 layer, u32 src, s32 count)
{
    u32 blocks = eToolkit.iBGTileIdBlocks_Ptr;
    u32 dst = blocks + (layer << 11) + (row << 6);

    u32 column = startColumn & 0x1F;
    do {
        ST16(dst + (column << 1), LD16(src));
        column = (column + 1) & 0x1F;
        src += 2;
        count--;
    } while (count > 0);

    BgRowWrite out;
    out.endColumn = column;
    out.columnMask = 0x1F;
    out.layerOffset = layer << 11;
    out.srcEnd = src;
    out.remaining = count;
    return out;
}

/* Thin adapter: reads the guest inputs (start column, row, tile-id block,
 * source tile ids, count), makes one typed call, and writes back the results.
 * The flags are those of the final compare of the count against zero. */
Next bg_writeTileIdRow_80018E0(void) {
    BgRowWrite out = bg_write_tile_row(R0, R1, R2, R3, (s32)R4);
    R0 = out.endColumn;
    R1 = out.columnMask;
    R2 = out.layerOffset;
    R3 = out.srcEnd;
    R4 = out.remaining;
    SET_FLAGS_CMP(out.remaining, 0);
    RETURN_TO_CALLER();
}

/* ── fillOamTileStripes_8001930 ── */
/* Writes two rows of OAM tile-pair halfwords. The top row starts at dest and the
 * bottom row sits stride bytes below it. Tile numbers count up from
 * tile | palette << 12 and wrap at 16 bits. The column counter is not reset
 * between row passes (as in the original), so after the first row each extra
 * pass writes only one group. The row loop repeats while the pre-decrement
 * row count is < 1 (signed), so a zero or negative count keeps writing. */
static void fill_oam_tile_stripes(u32 dest, u32 tile, u32 palette, u32 pairs, u32 rows) {
    u16 value = tile | (palette << 12);
    s32 stride = pairs << 2;   /* byte offset from top row to bottom row */
    u32 covered = 0;                  /* bytes written so far; not reset between row passes */
    bool more_rows;

    do {
        do {
            /* Plain OAM memory, no struct: each pair is two halfwords, 2 bytes apart. */
            u32 top_left = dest;
            u32 top_right = dest + 2;
            u32 bottom_left = dest + stride;
            u32 bottom_right = bottom_left + 2;

            ST16(top_left, value);
            ST16(top_right, value + 1);
            ST16(bottom_left, value + 2);
            ST16(bottom_right, value + 3);
            value = value + 4;
            dest += 4;
            covered += 4;
        } while ((s32)covered < stride);

        more_rows = ((s32)rows < 1);
        rows -= 1;
    } while (more_rows);
}

/* fillOamTileStripes_8001930(r0 = tile, r1 = palette, r2 = pairs, r3 = rows, r4 = dest).
 * The original restores r4 (and r5-r7) from the stack before returning, so r4 is
 * unchanged on return and is not written back. */
Next fillOamTileStripes_8001930(void) {
    fill_oam_tile_stripes(R4, R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── SetBGScrollCallbacks ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 previous_handler, extra_a, extra_b; } call_SetInterruptCallback_result;
/* register form: generated wrapper: SetInterruptCallback has no typed C interface yet */
static inline call_SetInterruptCallback_result call_SetInterruptCallback(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetInterruptCallback);
    return (call_SetInterruptCallback_result){ R2, R3, R4 };
}

/* Interrupt index of HBlank in the interrupt dispatch table. */
enum { IRQ_SLOT_HBLANK = 4 };

/* Registers the BG scroll callbacks and hooks the HBlank interrupt.
 * If callback0 is zero, nothing changes and the HBlank argument and the two extra
 * arguments come back unchanged. */
typedef struct {
    u32 previous_handler;   /* previous HBlank handler, or the HBlank argument when nothing is installed */
    u32 extra_a;            /* unchanged input, or the interrupt call's second result */
    u32 extra_b;            /* unchanged input, or the interrupt call's third result */
} BGScrollResult;

static BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1,
                                              u32 hblank_callback, u32 extra_in_a, u32 extra_in_b) {
    BGScrollResult result = { hblank_callback, extra_in_a, extra_in_b };
    call_SetInterruptCallback_result installed;

    if (callback0 == 0)
        return result;

    eBGScrollCallbacks.Callback0 = callback0;
    eBGScrollCallbacks.Callback1 = callback1;
    eBGScrollCallbacks.HBlankCallback = hblank_callback;

    installed = call_SetInterruptCallback(IRQ_SLOT_HBLANK, hblank_callback);
    result.previous_handler = installed.previous_handler;
    result.extra_a = installed.extra_a;
    result.extra_b = installed.extra_b;
    return result;
}

Next SetBGScrollCallbacks(void) {
    BGScrollResult regs = set_bg_scroll_callbacks(R0, R1, R2, R3, R4);
    R2 = regs.previous_handler;
    R3 = regs.extra_a;
    R4 = regs.extra_b;
    RETURN_TO_CALLER();
}

/* ── SetDummyBGScrollCallbacks ── */
void set_interrupt_callback(u32 interrupt_idx, u32 callback) __attribute__((weak));

enum { HBLANK_INTERRUPT_SLOT = 4 };

/* register form: the standalone build may lack the typed interrupt setter */
static void install_hblank_interrupt(u32 interrupt_idx, u32 callback) {
    R0 = interrupt_idx;
    R1 = callback;
    GUEST_CALL(SetInterruptCallback);
}

/* Disable BG scrolling and install the dummy HBlank handler. */
u32 install_dummy_bg_scroll_callbacks(void) {
    u32 empty_scroll_handler = A_nullsub_39 + 1;
    u32 empty_hblank_handler = A_nullsub_38 + 1;

    eBGScrollCallbacks.Callback0 = empty_scroll_handler;
    eBGScrollCallbacks.Callback1 = empty_scroll_handler;
    eBGScrollCallbacks.HBlankCallback = empty_hblank_handler;

    if (set_interrupt_callback)
        set_interrupt_callback(HBLANK_INTERRUPT_SLOT, empty_hblank_handler);
    else
        install_hblank_interrupt(HBLANK_INTERRUPT_SLOT, empty_hblank_handler);

    return empty_hblank_handler;
}

Next SetDummyBGScrollCallbacks(void) {
    R1 = install_dummy_bg_scroll_callbacks();
    RETURN_TO_CALLER();
}

/* ── CallBGScrollCallback0 ── */
/* CallBGScrollCallback0 (0x08001994): trampoline for slot 0 of the BG scroll
 * callback table.  It reads the handler pointer out of the table, calls it
 * with r0 = the handler pointer itself and r1 = the table base (the two
 * values the original has live at its `bx r0`), and returns straight back to
 * its own caller.  Everything the handler leaves in r4-r12 is what the
 * caller of this stub sees, which is why those registers are listed as
 * outputs; r0-r3 and the flags are clobbered by the handler. */

/* Helper for the original's `mov lr, pc; bx r0`: transfer control to guest
 * code at an address that is only known at run time (it was read from the
 * callback table), with the argument registers the original leaves behind. */
static u32 call_bg_scroll_handler(u32 handler, u32 tableBase) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = tableBase;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Typed body: load the slot-0 handler from eBGScrollCallbacks and invoke it. */
static void invoke_bg_scroll_callback0(void) {
    u32 handler = eBGScrollCallbacks.Callback0;
    call_bg_scroll_handler(handler, A_eBGScrollCallbacks);
}

Next CallBGScrollCallback0(void) {
    invoke_bg_scroll_callback0();
    RETURN_TO_CALLER();
}

/* ── CallBGScrollCallback1 ── */
/* Offset of the Callback1 slot within the eBGScrollCallbacks table.
 * Mirrors `ldr r0, [r1, #oBGScrollCallbacks_Callback1_CallBGScrollCallback1]` (off_200A888 - 0x200a880). */
#define oBGScrollCallbacks_Callback1_CallBGScrollCallback1 8

/* register form: loads Callback1's function pointer from eBGScrollCallbacks and
 * calls it. The target is a function living outside this file with no typed C
 * interface yet; it is reached via an indirect call (original `bx r0`). */
static void call_bg_scroll_callback1(void) {
    R0 = LD32((u32)A_eBGScrollCallbacks_Callback0 + oBGScrollCallbacks_Callback1_CallBGScrollCallback1);
    GUEST_CALL_ADDR(R0);
}

Next CallBGScrollCallback1(void) {
    /* push {lr} / pop {pc} in the original just trampoline through to the callback,
     * which returns directly to the caller of CallBGScrollCallback1. No locals survive. */
    call_bg_scroll_callback1();
    RETURN_TO_CALLER();
}

/* ── nullsub_35 ── */
/* Empty stub: does nothing. */
static void do_nothing_nullsub_35(void) {
}

/* nullsub_35() */
Next nullsub_35(void) {
    do_nothing_nullsub_35();
    RETURN_TO_CALLER();
}

/* ── nullsub_36 ── */
/* nullsub_36 is an empty stub: the original just returns to the caller without
 * touching any register or memory. It is kept so call sites still link. */
static void nullsub_36_body(void) {
}

Next nullsub_36(void) {
    nullsub_36_body();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1Diagonal3to2Scroll ── */
/* Step the BG1 diagonal scroll: X offset and Y scroll each move by one step
 * per frame, and both shared counters are stored back to the counter block.
 * Pixel offsets are the counters divided by 16. The toolkit is always the
 * global A_eToolkit. */
static void bg1_diagonal_3to2_scroll_step(void) {

    u32 x_counter = eBGScrollCBCounters.Counter0 - 8;
    eBGScrollCBCounters.Counter0 = x_counter;

    u32 y_counter = eBGScrollCBCounters.Counter1 - 4;
    eBGScrollCBCounters.Counter1 = y_counter;

    /* Push the new scroll offsets into the render info block. */
    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);
    render_info->BGScrollXOffset = x_counter >> 4;
    render_info->BGScrollY = y_counter >> 4;
}

/* BGScrollCB_BG1Diagonal3to2Scroll: no inputs or outputs. */
Next BGScrollCB_BG1Diagonal3to2Scroll(void) {
    bg1_diagonal_3to2_scroll_step();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3Diagonal3to2Scroll ── */
/* Advance the BG3 diagonal scroll counters by one step: counter 0 moves 8 units
 * per frame (BG2 X) and counter 1 moves 4 units (BG3 Y). Both scroll values are
 * the counters divided by 16 and written to the render info block. */
static void scroll_bg3_diagonal_3to2(void) {

    u32 scroll_x = eBGScrollCBCounters.Counter0 - 8;
    eBGScrollCBCounters.Counter0 = scroll_x;

    u32 scroll_y = eBGScrollCBCounters.Counter1 - 4;
    eBGScrollCBCounters.Counter1 = scroll_y;

    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);
    render_info->BG2ScrollX = scroll_x >> 4;
    render_info->BG3ScrollY = scroll_y >> 4;
}

/* BGScrollCB_BG3Diagonal3to2Scroll: works on the toolkit at A_eToolkit, no outputs */
Next BGScrollCB_BG3Diagonal3to2Scroll(void) {
    scroll_bg3_diagonal_3to2();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1UpScroll ── */
/* Scroll BG1 upward by one step: decrement the scroll counter by 4 and
 * publish the counter divided by 16 as the BG1 vertical scroll.
 * Reads the render info pointer from the global Toolkit. */
static void scroll_bg1_up(void) {
    u32 counter = eBGScrollCBCounters.Counter0 - 4;
    eBGScrollCBCounters.Counter0 = counter;

    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);
    render_info->BGScrollY = counter >> 4;
}

/* BGScrollCB_BG1UpScroll: inputs r10 (Toolkit), lr; no outputs. */
Next BGScrollCB_BG1UpScroll(void) {
    scroll_bg1_up();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3UpScroll ── */
/* Step the BG3 scroll counter down by 4, then publish counter / 16 as the
 * BG3 vertical scroll in the render info of the toolkit. */
static void scroll_bg3_up(void) {
    u32 counter_addr = A_eBGScrollCBCounters + oBGScrollCBCounters_Counter0;
    u32 counter = LD32(counter_addr) - 4;
    ST32(counter_addr, counter);

    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);
    render_info->BG3ScrollY = counter >> 4;
}

/* BGScrollCB_BG3UpScroll(r10 = toolkit) -> no register outputs */
Next BGScrollCB_BG3UpScroll(void) {
    scroll_bg3_up();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1DownScroll ── */
/* Scroll BG1 downwards: advance the callback's counter by 4 each call and use
 * the counter divided by 16 as the background's Y scroll (1 pixel every 4 calls). */
static void scroll_bg1_down(void) {
    u32 counter = eBGScrollCBCounters.Counter0 + 4;
    eBGScrollCBCounters.Counter0 = counter;

    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);
    render_info->BGScrollY = counter >> 4;
}

/* BGScrollCB_BG1DownScroll(r10 = toolkit) */
Next BGScrollCB_BG1DownScroll(void) {
    scroll_bg1_down();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3DownScroll ── */
/* Advance the BG3 scroll counter (4 per frame) and use it, divided by 16,
 * as BG3's vertical scroll: the background drifts one pixel every 4 frames. */
static void scroll_bg3_down(void) {
    u32 counter_addr = A_eBGScrollCBCounters + oBGScrollCBCounters_Counter0;
    u32 counter = LD32(counter_addr) + 4;
    ST32(counter_addr, counter);

    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);
    render_info->BG3ScrollY = counter >> 4;
}

/* BGScrollCB_BG3DownScroll: the toolkit is the global A_eToolkit */
Next BGScrollCB_BG3DownScroll(void) {
    scroll_bg3_down();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1SlowRightScroll ── */
/* Scroll BG1 slowly: bump the frame counter and set the BG1 X offset to 1/16 of it,
 * so the background moves one pixel every 16 frames. */
static void scroll_bg1_slow_right(void) {
    u32 counter = eBGScrollCBCounters.Counter0 + 1;
    eBGScrollCBCounters.Counter0 = counter;

    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);
    render_info->BGScrollXOffset = counter >> 4;
}

/* BGScrollCB_BG1SlowRightScroll(): the toolkit is always A_eToolkit */
Next BGScrollCB_BG1SlowRightScroll(void) {
    scroll_bg1_slow_right();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3SlowRightScroll ── */
/* Per-frame background scroll callback: advance the scroll counter and set the
 * horizontal scroll to 1/16 of it (one pixel every 16 frames).
 * Despite the "BG3" in its name, it writes the BG2 X scroll. */
static void scroll_background_slowly_right(void) {
    u32 counterAddr = A_eBGScrollCBCounters + oBGScrollCBCounters_Counter0;
    u32 counter = LD32(counterAddr) + 1;
    RenderInfo *renderInfo;

    ST32(counterAddr, counter);

    renderInfo = G(RenderInfo, eToolkit.RenderInfoPtr);
    renderInfo->BG2ScrollX = counter >> 4;
}

/* BGScrollCB_BG3SlowRightScroll(r10 = toolkit) */
Next BGScrollCB_BG3SlowRightScroll(void) {
    scroll_background_slowly_right();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1FastLeftScroll ── */
/* BGScrollCB_BG1FastLeftScroll: fast leftward scroll of BG1.
 * Steps the BG1 scroll counter left by 8 units, then writes the new
 * counter divided by 16 into the render info's BG1 X scroll offset.
 * Nothing is returned and no flags are passed back. */
static void scroll_bg1_fast_left(void) {
    u32 counter = eBGScrollCBCounters.Counter0 - 8;
    eBGScrollCBCounters.Counter0 = counter;

    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);
    render_info->BGScrollXOffset = counter >> 4;
}

/* Entry point: the toolkit is the global A_eToolkit, so nothing is read from registers. */
Next BGScrollCB_BG1FastLeftScroll(void) {
    scroll_bg1_fast_left();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3FastLeftScroll ── */
/* BG3 fast left-scroll callback: advance the shared BG scroll counter by 8 and
 * feed the top 16 bits of it into RenderInfo.Unk_18 for the BG3 layer. */
static void bg3_fast_left_scroll(void) {
    u32 counter = eBGScrollCBCounters.Counter0;
    counter -= 8;
    eBGScrollCBCounters.Counter0 = counter;

    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);
    render_info->BG2ScrollX = counter >> 4;
}

Next BGScrollCB_BG3FastLeftScroll(void) {
    bg3_fast_left_scroll();
    RETURN_TO_CALLER();
}

/* ── nullsub_39 ── */
/* nullsub_39 does nothing and just returns to the caller. */
static void nullsub_39_impl(void) {
}

Next nullsub_39(void) {
    nullsub_39_impl();
    RETURN_TO_CALLER();
}

/* ── zeroFill_e20094C0 ── */
/* Size of the eGFX animation state table in bytes (0x1B0). */
enum { EGFX_ANIM_STATES_BYTES = 0x1B0 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover_control, leftover_source; } call_ZeroFillByWord_result_zeroFill_e20094C0;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_zeroFill_e20094C0 call_ZeroFillByWord_zeroFill_e20094C0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_zeroFill_e20094C0){ R2, R3 };
}

/* Clear the eGFX animation state table by zero-filling it word by word. */
void clear_egfx_anim_states(void) {
    call_ZeroFillByWord_zeroFill_e20094C0(A_eGFXAnimStates, EGFX_ANIM_STATES_BYTES);
}

/* zeroFill_e20094C0: no inputs or outputs; clears the eGFX animation state table. */
Next zeroFill_e20094C0(void) {
    clear_egfx_anim_states();
    RETURN_TO_CALLER();
}

/* ── LoadGFXAnim ── */
/* Entry values of the registers the original pops back on return. */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r12, lr;
} GfxAnimSavedRegs;

/* Calls the command handler through its code address, with the argument
 * registers set as the original does before `mov lr, pc; bx r6`. */
static void call_gfx_anim_handler(u32 handler, u32 next, u32 command_byte,
                                  u32 param1, u32 command_word, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = next;
    R1 = command_byte;
    R2 = param1;
    R3 = command_word;
    R6 = handler;
    R7 = state;
    GUEST_CALL_ADDR(handler);
}

/* Starts one GFX animation script: fills its state slot, then runs the
 * command handler. Returns the entry registers, which the original restores. */
static GfxAnimSavedRegs load_gfx_anim(u32 script, GfxAnimSavedRegs entry) {
    u8 index = LD8(script + oGFXAnimData_Index);
    GFXAnimState *state = G(GFXAnimState, A_eGFXAnimStates + index * sizeof(GFXAnimState));

    state->Index = index;

    u32 param0 = LD32(script + oGFXAnimData_Param0);
    state->Param0 = param0;

    u32 param1 = LD32(script + oGFXAnimData_Param1);
    state->Param1 = param1;

    u32 command = LD32(script + oGFXAnimData_Command);
    state->Command_Param2to3 = command;

    /* The next script entry follows this one; command 8 has no delay. */
    u32 next = script + oGFXAnimData_ParamNext;
    u32 timer = 1;
    if (command != 8)
        timer = LD32(script + oGFXAnimData_Delay);

    state->Timer = timer;
    state->IsActive = 1;
    state->LoopAddress = next;
    state->CommandPos = next;

    /* The handler table is indexed by the stored command byte, unscaled. */
    u8 command_byte = state->Command;
    u32 handler = LD32(A_off_8001C24 + command_byte);
    call_gfx_anim_handler(handler, next, command_byte, param1, command, (uintptr_t)state);

    return entry;
}

/* LoadGFXAnim(r0 = script) -> nothing. Restores r4-r9, r12 and lr, and
 * leaves r1-r3 holding the entry values of r8, r9 and r12, as the original does. */
Next LoadGFXAnim(void) {
    GfxAnimSavedRegs kept = load_gfx_anim(R0, (GfxAnimSavedRegs){R4, R5, R6, R7, R8, R9, R12, LR});
    R1 = kept.r8, R2 = kept.r9, R3 = kept.r12;
    R4 = kept.r4, R5 = kept.r5, R6 = kept.r6, R7 = kept.r7;
    R8 = kept.r8, R9 = kept.r9, R12 = kept.r12;
    LR = kept.lr;
    RETURN_TO_CALLER();
}

/* ── TerminateGFXAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_Terminate_ePalette20097a0_Transform_result;
/* register form: generated wrapper: Terminate_ePalette20097a0_Transform has no typed C interface yet */
static inline call_Terminate_ePalette20097a0_Transform_result call_Terminate_ePalette20097a0_Transform(u32 r0) {
    R0 = r0;
    GUEST_CALL(Terminate_ePalette20097a0_Transform);
    return (call_Terminate_ePalette20097a0_Transform_result){ R1, R2 };
}

/* Clear the animation state's active byte, then hand the original index to the
 * palette-terminate routine, which returns its results in r1/r2. */
static call_Terminate_ePalette20097a0_Transform_result terminate_gfx_anim(u32 anim_index) {
    u32 state = A_eGFXAnimStates + anim_index * sizeof(GFXAnimState);
    ST8(state, 0);
    return call_Terminate_ePalette20097a0_Transform(anim_index);
}

/* TerminateGFXAnim(r0 = anim index, lr = return address) -> r1 r2; r4-r7 preserved */
Next TerminateGFXAnim(void) {
    call_Terminate_ePalette20097a0_Transform_result res = terminate_gfx_anim(R0);
    R1 = res.r1;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── IsGFXAnimActive ── */
/* Read the state byte of GFX animation slot `anim_index`: eGFXAnimStates[anim_index].
 * IsGFXAnimActive returns this byte and sets the flags from it (TST r0, r0). */
static u32 read_gfx_anim_state(u32 anim_index) {
    u32 state_addr = A_eGFXAnimStates + anim_index * sizeof(GFXAnimState);
    return LD8(state_addr);
}

/* IsGFXAnimActive: 08001B84-08001B94 THUMB, bn6f asm00_0.s:3985
 *   inputs:  r0 = anim index
 *   outputs: r0 = slot state byte, flags N/Z from it
 *   clobbers: c v r0 r1
 *   preserved: r4 r5 r6 r7 */
Next IsGFXAnimActive(void) {
    R0 = read_gfx_anim_state(R0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ProcessGFXAnims ── */
/* Commands of a GFX animation script. Each entry starts with a control word:
 * 0 = end of script, 1 = jump back to the saved loop address,
 * 2 = save the address in the next word as the loop point and jump there,
 * anything else = keep going with this entry.
 * Word 1 of the resulting entry is the frame duration. */
enum {
    GFXANIM_CTRL_END       = 0,
    GFXANIM_CTRL_LOOP_BACK = 1,
    GFXANIM_CTRL_SET_LOOP  = 2,
};

/* Run one frame handler of the command table (off_8001C24) through its code address.
 * Handlers take the state in r7 and the script entry in r0. The original keeps the
 * loop counter in r4 and restores r4-r9/r12 on exit, so they are saved around the call.
 * register form: indirect call through a code-address table; the callee reads r0/r7. */
static void run_gfx_anim_handler(u32 handler, u32 entry, u32 command, u32 state, u32 index) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    R0 = entry;
    R1 = command;
    R2 = command;
    R4 = index;
    R6 = handler;
    R7 = state;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
    R8 = saved_r8; R9 = saved_r9; R12 = saved_r12;
}

/* Step one active GFX animation: count down its timer and, once it runs out,
 * advance its script to the next entry and run the command's frame handler. */
static void step_gfx_anim(u32 state_addr, u32 index) {
    GFXAnimState *state = G(GFXAnimState, state_addr);
    if (--state->Timer != 0)
        return;

    u32 command = state->Command;
    u32 entry = state->CommandPos + LD32(A_byte_8001C08 + command);
    u32 control = LD32(entry);

    if (control == GFXANIM_CTRL_END) {
        state->IsActive = 0;    /* script finished */
        return;
    }
    if (control == GFXANIM_CTRL_SET_LOOP) {
        entry = LD32(entry + 4);
        state->LoopAddress = entry;
    } else if (control == GFXANIM_CTRL_LOOP_BACK) {
        entry = state->LoopAddress;
    }

    state->CommandPos = entry;
    state->Timer = LD32(entry + 4);

    command = state->Command;
    u32 handler = LD32(A_off_8001C24 + command);
    run_gfx_anim_handler(handler, entry, command, state_addr, index);
}

/* Advance every active GFX animation (palette/tile animations, sounds, flags). */
static void process_gfx_anims(void) {
    u32 state = A_eGFXAnimStates;
    for (u32 i = 0; i < NUM_GFX_ANIMS; i++, state += sizeof(GFXAnimState)) {
        if (G(GFXAnimState, state)->IsActive != 0)
            step_gfx_anim(state, i);
    }
}

/* ProcessGFXAnims() -> nothing (r4-r12 preserved) */
Next ProcessGFXAnims(void) {
    process_gfx_anims();
    RETURN_TO_CALLER();
}

/* ── sprite_QueueAnimFrameGfxUpload_8001C44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch_out, kept_first, kept_second, kept_third, kept_fourth; bool z, n, c, v; } call_QueueEightWordAlignedGFXTransfer_result_sprite_QueueAnimFrameGfxUpload_8001C44;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_sprite_QueueAnimFrameGfxUpload_8001C44 call_QueueEightWordAlignedGFXTransfer_sprite_QueueAnimFrameGfxUpload_8001C44(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_sprite_QueueAnimFrameGfxUpload_8001C44){ R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Queue the graphics upload for one animation frame: the source is the first
 * word of the anim data (its next-params pointer), the destination and size
 * come from the anim state's first two params. The flags and saved values are
 * left as the transfer queueing set them, so nothing is returned. */
static void queue_anim_frame_gfx_upload(const u32 *anim_data, const GFXAnimState *anim_state) {
    u32 src_addr = anim_data[0];
    u32 dest_addr = anim_state->Param0;
    u32 transfer_size = anim_state->Param1;

    call_QueueEightWordAlignedGFXTransfer_sprite_QueueAnimFrameGfxUpload_8001C44(src_addr, dest_addr, transfer_size);
}

/* sprite_QueueAnimFrameGfxUpload_8001C44(r0 = anim data, r7 = anim state) */
Next sprite_QueueAnimFrameGfxUpload_8001C44(void) {
    queue_anim_frame_gfx_upload(G(u32, R0), G(GFXAnimState, R7));
    RETURN_TO_CALLER();
}

/* ── gfx_renderAnimTileSheet_8001C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; bool z, n, c, v; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of rendering one animation frame: the C/V flags left by the DMA
 * queue call, plus the entry values of r4/r7 (the original saves them on
 * the stack at entry and pops them back right before returning). */
struct gfx_anim_result {
    u32 saved_r4;
    u32 saved_r7;
    bool c;
    bool v;
};

/* register form: each tile's decoder is reached through a jump table with
 * mov lr, pc / bx r0, which no wrapper covers. The callee sees the handler's
 * own address in r0, the u16 entry's byte offset in r1, the type index *4 in
 * r2, the tile byte offset in r3, the source tile pointer in r4, the scratch
 * destination in r5, the entry list in r6 and the anim state in r7. */
static void call_tile_handler(u32 handler, u32 entry_byte_off, u32 type_x4,
                              u32 tile_off, u32 tile_src, u32 scratch_dest,
                              u32 entry_list, u32 state) {
    R0 = handler;
    R1 = entry_byte_off;
    R2 = type_x4;
    R3 = tile_off;
    R4 = tile_src;
    R5 = scratch_dest;
    R6 = entry_list;
    R7 = state;
    GUEST_CALL_ADDR(handler);
}

/* Render one frame of a GFX animation tile sheet: walk the frame's u16 tile
 * descriptor list, let the per-type handler decode each 32-byte tile into the
 * slot's EWRAM scratch buffer, then queue a word-aligned copy of the whole
 * scratch sheet to the state's destination region.
 * anim_data = *GFXAnimDataNext, state = *GFXAnimState. */
static struct gfx_anim_result render_anim_tile_sheet(u32 anim_data, u32 state_addr,
                                                     u32 entry_r4, u32 entry_r7) {
    GFXAnimState *state = G(GFXAnimState, state_addr);
    /* u16 tile descriptors of the frame to draw */
    u32 entry_list = LD32(anim_data);

    /* EWRAM scratch buffer selected by the state's Param3 slot index */
    u32 slot = state->Param3;
    u32 scratch = LD32(A_off_8001AB8 + (slot << 2));

    /* base address of this animation's tile graphics */
    u32 tile_base = state->Param0;

    u32 entry_count = state->Param2;
    u32 list_bytes = entry_count << 1;

    /* The original only tests the offset after the first pass, so the body
     * always runs once even when the entry list is empty. */
    u32 byte_off = 0;
    do {
        u32 entry = LD16(entry_list + byte_off);
        u32 tile_off = (entry & 0x3FF) << 5;    /* low 10 bits: tile, 32 bytes each */
        u32 type_x4 = (entry >> 10) << 2;       /* top 6 bits: decoder type */

        call_tile_handler(LD32(A_off_8001CEC + type_x4), byte_off, type_x4,
                          tile_off, tile_base + tile_off, scratch,
                          entry_list, state_addr);

        scratch += 0x20;    /* one tile (32 bytes) of scratch per entry */
        byte_off += 2;
    } while ((s32)byte_off < (s32)list_bytes);

    /* Queue the copy of the finished scratch sheet. The original re-reads the
     * slot index here, so a handler may have updated the state in the meantime. */
    u32 copy_src = LD32(A_off_8001AB8 + (state->Param3 << 2));
    u32 copy_dest = state->Param1;
    u32 copy_size = state->Param2 << 5;

    call_QueueEightWordAlignedGFXTransfer_result dma =
        call_QueueEightWordAlignedGFXTransfer(copy_src, copy_dest, copy_size);

    struct gfx_anim_result out;
    out.saved_r4 = entry_r4;
    out.saved_r7 = entry_r7;
    out.c = dma.c;
    out.v = dma.v;
    return out;
}

/* gfx_renderAnimTileSheet_8001C94(r0 = *GFXAnimDataNext, r7 = *GFXAnimState)
 * -> c, v from the queued DMA transfer; r4/r7 preserved. */
Next gfx_renderAnimTileSheet_8001C94(void) {
    struct gfx_anim_result res = render_anim_tile_sheet(R0, R7, R4, R7);
    R4 = res.saved_r4;
    R7 = res.saved_r7;
    cpu.c = res.c;
    cpu.v = res.v;
    RETURN_TO_CALLER();
}

/* ── buildGFXAnimFrame_8001CFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6; bool z, n, c, v; } call_QueueEightWordAlignedGFXTransfer_result_buildGFXAnimFrame_8001CFC;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_buildGFXAnimFrame_8001CFC call_QueueEightWordAlignedGFXTransfer_buildGFXAnimFrame_8001CFC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_buildGFXAnimFrame_8001CFC){ R3, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* buildGFXAnimFrame_8001CFC (08001CFC-08001D64, bn6f).
 * Each 16-bit entry in the anim data list picks a 64-byte source block (bits 0-9,
 * offset from Param0) and a copy handler (bits 10-15, jump table at off_8001D54).
 * The handler writes into the frame buffer slot, which advances by 64 bytes per entry.
 * Then the whole frame is queued as one GFX transfer. */

/* Frame buffer slot for this state, from the table indexed by Param3. */
static u32 frame_buffer_slot(u32 state_addr) {
    GFXAnimState *state = G(GFXAnimState, state_addr);
    u32 slot_index = state->Param3;
    return LD32(A_off_8001AB8 + (slot_index << 2));
}

/* Calls one copy handler through the jump table. The handler sees the registers the
 * original sets up: r0 = handler, r1 = list offset, r2 = table offset, r3 = source
 * offset, r4 = source pointer, r5 = frame destination, r6 = list pointer. */
static void call_frame_handler(u32 handler, u32 list_offset, u32 table_offset,
                               u32 src_offset, u32 src_ptr, u32 dest, u32 list) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = list_offset;
    R2 = table_offset;
    R3 = src_offset;
    R4 = src_ptr;
    R5 = dest;
    R6 = list;
    GUEST_CALL_ADDR(handler);
}

/* The typed body. anim_data is the pointer to the list pointer; state is GFXAnimState. */
static void build_gfx_anim_frame(u32 anim_data, u32 state_addr) {
    GFXAnimState *state = G(GFXAnimState, state_addr);
    u32 list = LD32(anim_data);
    u32 src_base = state->Param0;
    u32 dest = frame_buffer_slot(state_addr);
    u32 list_offset = 0;

    /* The loop body always runs at least once. The limit is re-read each pass,
     * as the original does. */
    do {
        u32 entry = LD16(list + list_offset);
        u32 table_offset = (entry >> 10) << 2;
        u32 src_offset = (entry & 0x3FF) << 6;
        u32 handler = LD32(A_off_8001D54 + table_offset);

        call_frame_handler(handler, list_offset, table_offset,
                           src_offset, src_base + src_offset, dest, list);
        dest += 0x40;
        list_offset += 2;
    } while ((s32)list_offset < (s32)((u32)state->Param2 << 1));

    /* Queue the built frame: source is the buffer slot (read again, as the original does),
     * dest is Param1, size is Param2 * 64. The wrapper leaves the N/Z/C/V flags of the
     * transfer in place, so the adapter sets no flags itself. */
    call_QueueEightWordAlignedGFXTransfer_buildGFXAnimFrame_8001CFC(
        frame_buffer_slot(state_addr),
        state->Param1,
        (u32)state->Param2 << 6);
}

/* Thin adapter. The original restores r4, r7 and lr on return (pop {r4,r7,pc}),
 * so save them before the call and put them back after. */
Next buildGFXAnimFrame_8001CFC(void) {
    u32 entry_r4 = R4;
    u32 entry_r7 = R7;
    u32 entry_lr = LR;
    build_gfx_anim_frame(R0, entry_r7);
    R4 = entry_r4;
    R7 = entry_r7;
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── gfx_copy32ByteBlock_8001D64 ── */
/* Copy eight consecutive 32-bit words from src to dst, one word at a time.
 * Each word is read before it is written, as in the original, so overlapping
 * blocks behave the same. Leaves r0 clobbered, which callers ignore. */
static void copy_words_8(u32 src, u32 dst) {
    for (u32 i = 0; i < 8; i++) {
        ST32(dst + i * 4, LD32(src + i * 4));
    }
}

/* gfx_copy32ByteBlock_8001D64(r4 = src, r5 = dst); returns via lr */
Next gfx_copy32ByteBlock_8001D64(void) {
    copy_words_8(R4, R5);
    RETURN_TO_CALLER();
}

/* ── copyStruct_64bytes_8002000 ── */
/* Copy one 64-byte (16-word) structure from src to dst, word by word.
 * Returns the last word of the source, re-read after the copy. */
static u32 copy_64_bytes(u32 dst, u32 src) {
    u32 last_word_offset = 0;
    for (u32 word = 0; word < 16; word++) {
        u32 offset = word * 4;          /* byte offset of this word */
        ST32(dst + offset, LD32(src + offset));
        last_word_offset = offset;
    }
    return LD32(src + last_word_offset); /* last word, re-read after the copy */
}

Next copyStruct_64bytes_8002000(void) {
    R0 = copy_64_bytes(R5, R4);
    RETURN_TO_CALLER();
}

/* ── sprite_gfxAnimState_GotoNext_8002310 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 slot, leftoverA, leftoverB; bool z, n, c, v; } call_sub_8002378_result;
/* register form: generated wrapper: palette_fillSoftwareSlot_8002378 has no typed C interface yet */
static inline call_sub_8002378_result call_sub_8002378(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(palette_fillSoftwareSlot_8002378);
    return (call_sub_8002378_result){ R3, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* The top bit of the next-step word is not part of the value handed to the palette fill. */
static const u32 NEXT_PARAM_VALUE_MASK = 0x7FFFFFFF;

/* Advance a GFX animation state to its next step: take the next-step value from the
 * first word of the next-animation data and fill the software palette slot chosen by
 * the state's index, using the state's parameters.
 * The caller's value is handed back unchanged, because the palette fill overwrites it
 * and it has to be restored. */
static u32 gfxAnimState_gotoNext(const u32 *animDataNext, const GFXAnimState *animState, u32 callerValue) {
    u32 nextParam = *animDataNext & NEXT_PARAM_VALUE_MASK;
    u32 param0 = (u8)animState->Param0;  /* only the low byte is used */
    u32 param2 = animState->Param2;
    u32 slot = animState->Index;
    u32 param1 = animState->Param1;

    call_sub_8002378(param0, nextParam, param2, slot, param1);
    return callerValue;
}

/* sprite_gfxAnimState_GotoNext_8002310 (r0 = GFXAnimDataNext, r7 = GFXAnimState; r4 preserved).
 * The callee's c/v flags are left as they are, so no flag setting is needed here. */
Next sprite_gfxAnimState_GotoNext_8002310(void) {
    R4 = gfxAnimState_gotoNext(G(u32, R0), G(GFXAnimState, R7), R4);
    RETURN_TO_CALLER();
}

/* ── LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch1, scratch2, scratch3, scratch4, scratch5, scratch6, scratch7, scratch8, scratch9, scratch10, scratch11, scratch12; } call_LoadGFXAnim_result;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result call_LoadGFXAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* LoadGFXAnims: walks a list of GFXAnimScript pointers, loading each one,
 * until it reaches a negative (terminator) entry. Returns that terminator
 * so the adapter can set the flags the original's final cmp leaves behind. */
static u32 load_gfx_anim_list(u32 *gfxAnimList) {
    u32 index = 0;
    u32 animScript = gfxAnimList[index];

    while ((s32)animScript >= 0) {
        call_LoadGFXAnim(animScript);
        index++;
        animScript = gfxAnimList[index];
    }
    return animScript;
}

/* LoadGFXAnims(r0 = gfx_anim_data_arr) */
Next LoadGFXAnims(void) {
    R0 = load_gfx_anim_list(G(u32, R0));
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── zeroFill_e20097A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_ZeroFillByWord_result_zeroFill_e20097A0;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_zeroFill_e20097A0 call_ZeroFillByWord_zeroFill_e20097A0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_zeroFill_e20097A0){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size of the palette buffer that zeroFill_e20097A0 clears. */
#define PALETTE_BUFFER_BYTES 0x108

/* Clear the ePalette20097a0 buffer to zero, one word at a time. */
void zero_fill_palette_buffer(void) {
    call_ZeroFillByWord_zeroFill_e20097A0(A_ePalette20097a0, PALETTE_BUFFER_BYTES);
}

/* zeroFill_e20097A0: no register inputs or outputs; returns to LR. */
Next zeroFill_e20097A0(void) {
    zero_fill_palette_buffer();
    RETURN_TO_CALLER();
}

/* ── palette_fillSoftwareSlot_8002378 ── */
/* palette_fillSoftwareSlot_8002378: set one palette slot of ePalette20097a0.
 * Writes priority, source, color count and palette pointer into the slot, and
 * activates it only when both source and color count are nonzero. Returns the new
 * ActiveFlag value (1 if activated, else 0). */
static u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr) {
    u32 active = 0;

    if (source != 0 && color_count != 0) {
        slot->Priority = priority;
        slot->SourceAddress = source;
        slot->ColorCountOrDepth = color_count;
        active = 1;
        slot->PalettePointerOrIndex = palette_ptr;
    }
    slot->ActiveFlag = active;
    return active;
}

/* palette_fillSoftwareSlot_8002378(r0 = priority, r1 = source, r2 = color count, r3 = slot, r4 = palette ptr) -> r3
 * The original's "add r7, r7, r3" is flag-setting, so C and V come from A_ePalette20097a0 +
 * slot * Size. The later tst/mov set N and Z: N is always 0, Z is set when the slot was not
 * activated. Set C/V first, then N/Z, so the final flags match the original. */
Next palette_fillSoftwareSlot_8002378(void) {
    SET_FLAGS_ADD(A_ePalette20097a0, R3 * oPalette20097a0_Size);
    R3 = set_palette_slot(G(Palette20097a0, A_ePalette20097a0 + R3 * oPalette20097a0_Size), R0, R1, R2, R4);
    SET_FLAGS_NZ(R3);
    RETURN_TO_CALLER();
}

/* ── Terminate_ePalette20097a0_Transform ── */
/* Palette slots are oPalette20097a0_Size bytes each, starting at ePalette20097a0.
 * Two results come back to the caller: the size of one slot and the address of the
 * slot that was terminated (the original leaves r1 = size and r2 = slot address). */
typedef struct {
    u32 size;
    u32 slotAddress;
} PaletteSlot;

/* Mark palette slot `slotIndex` inactive and report its location. */
static PaletteSlot terminate_palette_slot(u32 slotIndex) {
    PaletteSlot slot;
    slot.size = sizeof(Palette20097a0);
    slot.slotAddress = A_ePalette20097a0 + slotIndex * sizeof(Palette20097a0);
    ST8(slot.slotAddress + oPalette20097a0_ActiveFlag, 0);
    return slot;
}

/* Terminate_ePalette20097a0_Transform(r0 = slot index) -> r1 = slot size, r2 = slot address */
Next Terminate_ePalette20097a0_Transform(void) {
    PaletteSlot slot = terminate_palette_slot(R0);
    R1 = slot.size;
    R2 = slot.slotAddress;
    RETURN_TO_CALLER();
}

/* ── palette_clearEPalette20097a0_80023A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_ZeroFillByWord_result_palette_clearEPalette20097a0_80023A8;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_palette_clearEPalette20097a0_80023A8 call_ZeroFillByWord_palette_clearEPalette20097a0_80023A8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_palette_clearEPalette20097a0_80023A8){ R2, R3 };
}

/* Clear the 0xD8-byte ePalette20097a0 buffer. Its size is passed as
 * the number of bytes to ZeroFillByWord. */
#define EPALETTE20097A0_SIZE 0xD8

void clear_ePalette20097a0(void) {
    call_ZeroFillByWord_palette_clearEPalette20097a0_80023A8(A_ePalette20097a0, EPALETTE20097A0_SIZE);
}

/* palette_clearEPalette20097a0_80023A8: no inputs used, no outputs. */
Next palette_clearEPalette20097a0_80023A8(void) {
    clear_ePalette20097a0();
    RETURN_TO_CALLER();
}

/* ── getPalleteAndTransition_80023E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_CopyByEightWords_result_getPalleteAndTransition_80023E0;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_getPalleteAndTransition_80023E0 call_CopyByEightWords_getPalleteAndTransition_80023E0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_getPalleteAndTransition_80023E0){ R1, R3 };
}

/* Calls one palette effect routine through its code address, with the registers the
 * original sets up: r0 = source, r1, r2 = priority, r5 = slot, r6 = byte count, r7 = dest.
 * The routine may change r5-r7, so the caller's values are put back afterwards.
 * register form: the routine is reached by address and takes its inputs in r0-r7. */
static void call_palette_routine(u32 routine, u32 source, u32 r1_value, u32 priority,
                                 u32 slot, u32 byte_count, u32 dest) {
    u32 kept_r5 = R5, kept_r6 = R6, kept_r7 = R7;
    R0 = source;
    R1 = r1_value;
    R2 = priority;
    R5 = slot;
    R6 = byte_count;
    R7 = dest;
    GUEST_CALL_ADDR(routine);
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
}

#define PALETTE_COPY_BYTES_getPalleteAndTransition_80023E0   0x200
#define PALETTE_SLOTS_BYTES  0x108

/* Copy the two palette buffers, then run the effect routine of every active palette slot.
 * Each slot's routine is picked from a table by its Priority field. */
static void get_palette_and_transition(void) {
    call_CopyByEightWords_getPalleteAndTransition_80023E0(A_palette_3001960, A_iPalette3001B60, PALETTE_COPY_BYTES_getPalleteAndTransition_80023E0);
    call_CopyByEightWords_result_getPalleteAndTransition_80023E0 copy =
        call_CopyByEightWords_getPalleteAndTransition_80023E0(A_byte_3001550, A_iPallete3001750, PALETTE_COPY_BYTES_getPalleteAndTransition_80023E0);

    /* The copy leaves r1 behind, and it is passed on to the routines unless a slot sets it.
     * Note: the helper cannot return the r1 a routine leaves behind, so this value only
     * carries the copy's r1 and the table value forward. */
    u32 r1_value = copy.r1;

    u32 slot = A_ePalette20097a0;
    const u32 slots_end = A_ePalette20097a0 + PALETTE_SLOTS_BYTES;

    do {
        if (G(Palette20097a0, slot)->ActiveFlag != 0) {
            u32 source = G(Palette20097a0, slot)->SourceAddress;
            u32 priority = G(Palette20097a0, slot)->Priority;
            u32 palette_index = G(Palette20097a0, slot)->PalettePointerOrIndex;
            u32 dest;
            u32 byte_count;

            if ((s32)palette_index < 6) {
                /* Small indices select a row of a lookup table: first and last colour index. */
                u32 entry = A_unk_200F388 + palette_index;
                u32 first = LD8(entry);
                u32 last = LD8(entry + 1);
                r1_value = first << 5;
                dest = A_iPallete3001750 + r1_value;
                byte_count = last - first;
            } else {
                dest = palette_index;
                byte_count = G(Palette20097a0, slot)->ColorCountOrDepth;
            }
            byte_count <<= 5;

            u32 routine = LD32(A_byte_8002450 + priority);
            call_palette_routine(routine, source, r1_value, priority, slot, byte_count, dest);
        }
        slot += (u32)sizeof(Palette20097a0);
    } while (slot < slots_end);
}

Next getPalleteAndTransition_80023E0(void) {
    get_palette_and_transition();
    RETURN_TO_CALLER();
}

/* ── Initialize_eStruct200a6a0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool c, v; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Initialize_eStruct200a6a0 (08002468): zero the 0x50-byte eStruct, store the three
 * argument words after its first byte, and set the enable byte to 1.
 * r1 and r2 are restored to their entry values (the original pops them back from
 * the stack after the call). r5 is left as it was on entry (the original pops it back too). */
typedef struct {
    u32 r1;
    u32 r2;
} InitEStructResult;

static InitEStructResult init_eStruct200a6a0(u32 first_word, u32 second_word, u32 third_word) {
    u32 s = A_eStruct200a6a0;

    call_ZeroFillByWord(s, ZERO_FILL_STATE_RECORD);           /* clear the whole struct first */

    ST32(s + 0x4, first_word);              /* dword_200A6A4 */
    ST32(s + 0x8, second_word);             /* dword_200A6A8 */
    ST32(s + 0xC, third_word);              /* dword_200A6AC */
    ST8(s, 1);                              /* mark the struct as initialized */

    return (InitEStructResult){ second_word, third_word };
}

/* Initialize_eStruct200a6a0: r0, r1, r2 are the three words. */
Next Initialize_eStruct200a6a0(void) {
    InitEStructResult res = init_eStruct200a6a0(R0, R1, R2);
    R1 = res.r1;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── run_eStruct200a6a0_Callback_8002484 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_ZeroFillByWord_result_run_eStruct200a6a0_Callback_8002484;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_run_eStruct200a6a0_Callback_8002484 call_ZeroFillByWord_run_eStruct200a6a0_Callback_8002484(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_run_eStruct200a6a0_Callback_8002484){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* run_eStruct200a6a0_Callback_8002484: if the eStruct200a6a0 slot is active and
 * has a callback registered, run that callback. Then zero the 0x50-byte block. */

#define ESTRUCT_SIZE_BYTES        0x50
#define ESTRUCT_CALLBACK_OFFSET   (A_dword_200A6A8 - 0x200A6A0)

/* Calls the guest function at target. The callee receives target in r0,
 * matching the original's `bx r0`. */
static void run_guest_callback(u32 target) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(target);
}

/* Callback first (only if the slot is active and has one), then clear the block. */
void run_eStruct_callback_and_clear(void) {
    u32 estruct = A_eStruct200a6a0;

    bool slot_active = LD8(estruct) != 0;
    if (slot_active) {
        u32 callback = LD32(estruct + ESTRUCT_CALLBACK_OFFSET);
        if (callback != 0)
            run_guest_callback(callback);
    }

    call_ZeroFillByWord_run_eStruct200a6a0_Callback_8002484(estruct, ESTRUCT_SIZE_BYTES);
}

Next run_eStruct200a6a0_Callback_8002484(void) {
    run_eStruct_callback_and_clear();
    RETURN_TO_CALLER();
}

/* ── zeroFill_80024A2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_ZeroFillByWord_result_zeroFill_80024A2;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_zeroFill_80024A2 call_ZeroFillByWord_zeroFill_80024A2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_zeroFill_80024A2){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* zeroFill_80024A2: clears the 0x50-byte block at eStruct200a6a0.
 * ZeroFillByWord's result is not needed; the caller only relies on the
 * registers the wrapper leaves behind, which the adapter does not touch. */
#define ZERO_FILL_BLOCK_BYTES 0x50

void zero_fill_struct200a6a0(void) {
    call_ZeroFillByWord_zeroFill_80024A2(A_eStruct200a6a0, ZERO_FILL_BLOCK_BYTES);
}

/* zeroFill_80024A2: no register inputs; outputs and preserved registers are
 * left exactly as the callee and the push/pop pair leave them. */
Next zeroFill_80024A2(void) {
    zero_fill_struct200a6a0();
    RETURN_TO_CALLER();
}

/* ── event_runArmedCallback_80024AE ── */
/* event_runArmedCallback_80024AE: run the registered event callback, if one is armed.
 *
 * eStruct200a6a0 is a callback record: a byte "armed" flag followed by the
 * callback's address. If a callback is armed, it is invoked with its own
 * address in r0; otherwise this returns immediately. The caller's r4-r7
 * are preserved across the call (the original pushes/pops them around it). */
Next event_runArmedCallback_80024AE(void) {
    u32 record = A_eStruct200a6a0;
    u32 armed = LD8(record);

    SET_FLAGS_NZ(armed); /* tst r0, r0 */

    if (armed != 0) {
        u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;

        R5 = record;
        R0 = LD32(record + 4); /* the handler runs with its own address in r0 */
        dispatch(R0);

        /* The original returns through a pop {r4-r7,pc} after the callback,
         * so restore the caller's r4-r7 no matter what the callback left. */
        R4 = r4;
        R5 = r5;
        R6 = r6;
        R7 = r7;
    }

    RETURN_TO_CALLER();
}

/* ── resetOverworldScene_800260C ── */
/* register form: calls ZeroFillByEightWords outside this file, which has no typed C interface yet */
static void zero_fill_eight_words(u32 addr, u32 size) {
    R0 = addr;
    R1 = size;
    GUEST_CALL(ZeroFillByEightWords);
}

/* register form: calls ZeroFillByByte outside this file, which has no typed C interface yet */
static void zero_fill_byte(u32 addr, u32 size) {
    R0 = addr;
    R1 = size;
    GUEST_CALL(ZeroFillByByte);
}

/* register form: calls copy_8002668 outside this file, which has no typed C interface yet */
static void copy_8002668_(void) {
    GUEST_CALL(copy_8002668);
}

/* register form: calls InitializeOWPlayerObjectStruct outside this file, which has no typed C interface yet */
static void init_ow_player_obj(void) {
    GUEST_CALL(InitializeOWPlayerObjectStruct);
}

/* register form: calls InitializeOverworldNPCObjectStructs outside this file, which has no typed C interface yet */
static void init_ow_npc_objs(void) {
    GUEST_CALL(InitializeOverworldNPCObjectStructs);
}

/* register form: calls InitializeOverworldMapObjectStructs outside this file, which has no typed C interface yet */
static void init_ow_map_objs(void) {
    GUEST_CALL(InitializeOverworldMapObjectStructs);
}

/* register form: calls sprite_resetObjVars_800289C outside this file, which has no typed C interface yet */
static void sprite_reset_obj_vars(void) {
    GUEST_CALL(sprite_resetObjVars_800289C);
}

/* Typed core: reset overworld state on a new scene load.
 *   - Zeros OAM (0x07000000, 0x400 bytes) and sound RAM (0x06010000, 0x8000 bytes).
 *   - Runs copy_8002668 (loader/main copy hook).
 *   - Initializes player, NPC, and map object structs.
 *   - Resets sprite variables.
 *   - Clears the 7-byte unk_200F388 RAM buffer. */
void copy_800260C_impl(void) {
    zero_fill_eight_words(0x07000000u, 0x400u);
    zero_fill_eight_words(0x06010000u, 0x8000u);

    copy_8002668_();
    init_ow_player_obj();
    init_ow_npc_objs();
    init_ow_map_objs();
    sprite_reset_obj_vars();

    zero_fill_byte(A_unk_200F388, 7u);
}

/* Thin adapter: inputs r2/r3/r4/r7 are untouched by the typed function, so they pass through
 * automatically. The original function's only output (besides preserved inputs) is the
 * side effects above; no registers or flags need to be set. */
Next resetOverworldScene_800260C(void) {
    copy_800260C_impl();
    RETURN_TO_CALLER();
}

/* ── copyPalletesToIWRAM_8002650 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_CopyByEightWords_result_copyPalletesToIWRAM_8002650;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_copyPalletesToIWRAM_8002650 call_CopyByEightWords_copyPalletesToIWRAM_8002650(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_copyPalletesToIWRAM_8002650){ R3 };
}

/* copyPalletesToIWRAM_8002650: copies the 0x200-byte palette block at
 * iPallete3001750 into the OBJ palette area at 0x05000200.
 * The name says IWRAM, but the destination is palette RAM. */
#define OBJ_PALETTE_DEST  0x05000200u
#define OBJ_PALETTE_SIZE  (0x20u << 4)   /* 0x200 bytes */

static void copy_palettes_to_obj_ram(void) {
    call_CopyByEightWords_copyPalletesToIWRAM_8002650(A_iPallete3001750, OBJ_PALETTE_DEST, OBJ_PALETTE_SIZE);
}

Next copyPalletesToIWRAM_8002650(void) {
    copy_palettes_to_obj_ram();
    RETURN_TO_CALLER();
}

/* ── sprite_queueFramePiecesViaSub_8002694 ── */
/* Call sprite_queueFramePieces+1 (the Thumb entry, bit 0 set) through its code address.
 * Register form: the callee reads r0, r1 and r5 exactly as the caller left them. */
static void call_sprite_queueFramePieces_thumb(void) {
    GUEST_CALL_ADDR(A_sprite_queueFramePieces + 1);
}

/* sprite_queueFramePiecesViaSub_8002694: forward the current arguments to
 * sprite_queueFramePieces+1, then return to the saved return address.
 * The original's push {lr} / pop {pc} pair becomes a local copy of LR. */
Next sprite_queueFramePiecesViaSub_8002694(void) {
    u32 return_address = LR;
    call_sprite_queueFramePieces_thumb();
    LR = return_address;
    RETURN_TO_CALLER();
}
