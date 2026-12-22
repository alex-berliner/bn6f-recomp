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
SoundQueueFlags m4a_forward_to_sound(u32 song, u32 parameter);

/* PlaySoundEffect: queues the sound effect or music track SOUND_ID. The flags are those of the queue's last
 * addition or comparison; every register comes back as it went in. */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param) {
    return m4a_forward_to_sound(sound_id, sound_param);
}

Next PlaySoundEffect(void) {
    SoundQueueFlags flags = play_sound_effect(R0, R2);
    SET_FLAGS_ADD(flags.lhs, flags.rhs);
    RETURN_TO_CALLER();
}

/* ── PlayMusic ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, toolkit; bool c, v; } call_sound_dispatchTask_8000630_result;
/* register form: generated wrapper: sound_dispatchTask_8000630 has no typed C interface yet */
static inline call_sound_dispatchTask_8000630_result call_sound_dispatchTask_8000630(u32 song, u32 callee_arg) {
    R0 = song;
    R2 = callee_arg;
    GUEST_CALL(sound_dispatchTask_8000630);
    return (call_sound_dispatchTask_8000630_result){ R0, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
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

/* ── music_80005F2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r10; bool c, v; } call_sound_dispatchTask_8000630_result_music_80005F2;
/* register form: generated wrapper: sound_dispatchTask_8000630 has no typed C interface yet */
static inline call_sound_dispatchTask_8000630_result_music_80005F2 call_sound_dispatchTask_8000630_music_80005F2(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(sound_dispatchTask_8000630);
    return (call_sound_dispatchTask_8000630_result_music_80005F2){ R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r10; bool z, n, c, v; } call_m4a_800061E_result_music_80005F2;
/* register form: generated wrapper: m4a_800061E has no typed C interface yet */
static inline call_m4a_800061E_result_music_80005F2 call_m4a_800061E_music_80005F2(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(m4a_800061E);
    return (call_m4a_800061E_result_music_80005F2){ R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for SET_FLAGS_ADD(lhs, rhs). ADDS sets C to the carry out and V to the
 * signed overflow, so a pair of operands can reproduce any (C, V) combination. */
typedef struct {
    u32 lhs;
    u32 rhs;
} AddFlagOperands;

/* Returns operands whose ADDS sets C = c and V = v. N and Z are clobbered by the
 * original's callee anyway, so they do not matter here. */
static AddFlagOperands flag_operands_for_cv(bool c, bool v) {
    AddFlagOperands ops;
    if (c && v) {
        ops.lhs = 0x80000000u;      /* carry out, signed overflow */
        ops.rhs = 0x80000000u;
    } else if (c) {
        ops.lhs = 0xFFFFFFFFu;      /* carry out, no overflow */
        ops.rhs = 1;
    } else if (v) {
        ops.lhs = 0x7FFFFFFFu;      /* no carry, signed overflow */
        ops.rhs = 1;
    } else {
        ops.lhs = 0;                /* no carry, no overflow */
        ops.rhs = 0;
    }
    return ops;
}

/* What the routine hands back to the adapter: the entry values of r1 and r3 (the
 * original's pop restores them after the callee runs) and the operands that
 * reproduce the callee's C and V flags. */
typedef struct {
    u32 r1;
    u32 r3;
    AddFlagOperands flags;
} MusicResult;

/* Record the background music indicator in the game state, then start the matching
 * track: indicator 0x63 uses the sound dispatch task, anything else uses the m4a driver.
 * r1 and r3 are passed in and returned unchanged, as the original restores them. */
static MusicResult set_bg_music(u32 indicator, u32 r2, u32 r1, u32 r3) {
    u32 gameState = LD32(A_eToolkit + oToolkit_GameStatePtr);
    ST8(gameState + oGameState_BGMusicIndicator, indicator);

    MusicResult result;
    result.r1 = r1;
    result.r3 = r3;

    if (indicator == 0x63) {
        call_sound_dispatchTask_8000630_result_music_80005F2 callee = call_sound_dispatchTask_8000630_music_80005F2(indicator, r2);
        result.flags = flag_operands_for_cv(callee.c, callee.v);
    } else {
        call_m4a_800061E_result_music_80005F2 callee = call_m4a_800061E_music_80005F2(indicator, r2);
        result.flags = flag_operands_for_cv(callee.c, callee.v);
    }
    return result;
}

/* music_80005F2(r0 = bg_music_indicator, r2) -> flags C, V; r1 and r3 restored */
Next music_80005F2(void) {
    MusicResult result = set_bg_music(R0, R2, R1, R3);
    R1 = result.r1;
    R3 = result.r3;
    SET_FLAGS_ADD(result.flags.lhs, result.flags.rhs);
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
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);

/* Queues a sound request for the m4a driver. The request carries the caller's
 * two words, the toolkit (always eToolkit) and the song-table callback
 * (m4a_SongNumStart + 1). The queue's flags are what the caller sees. */
SoundQueueFlags m4a_forward_to_sound(u32 song, u32 parameter) {
    return sound_queue_push(song, A_eToolkit, parameter, A_m4a_SongNumStart + 1);
}

Next m4a_800061E(void) {
    SoundQueueFlags flags = m4a_forward_to_sound(R0, R2);
    SET_FLAGS_ADD(flags.lhs, flags.rhs);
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
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);
/* generated wrapper: sound_8000808 calls its typed function sound_queue_push directly (C values, no guest registers) */
static inline void call_sound_8000808_sound_dispatchSoundRequest_8000642(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3) {
    sound_queue_push(entry_word0, entry_word1, entry_word2, entry_word3);
}

/* Dispatch sound request `request_idx` through the handler table at
 * A_off_8000704. Each entry is a 32-bit handler pointer; the handler is
 * run by sound_8000808 with the battle_smashApplyState+1 callback. */
static void sound_dispatch_request(u32 request_idx, u32 arg1, u32 arg2) {
    u32 handler = off_8000704[request_idx];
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

/* ── sound_800065A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);
/* generated wrapper: sound_8000808 calls its typed function sound_queue_push directly (C values, no guest registers) */
static inline void call_sound_8000808_sound_800065A(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3) {
    sound_queue_push(entry_word0, entry_word1, entry_word2, entry_word3);
}

/* Look up entry `index` in the sound table at off_8000704 and pass it to
 * sound_8000808, along with the shared callback sub_814FA14 (Thumb bit set).
 * arg1 and arg2 are forwarded unchanged. */
static void play_sound_table_entry(u32 index, u32 arg1, u32 arg2) {
    u32 entry = off_8000704[index];
    call_sound_8000808_sound_800065A(entry, arg1, arg2, A_sub_814FA14 + 1);
}

/* sound_800065A(r0 = table index, r1, r2) -> nothing. r4-r6 and r10 are
 * left as they were on entry, since the callee's changes are undone. */
Next sound_800065A(void) {
    play_sound_table_entry(R0, R1, R2);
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
    u32 table_entry = off_8000704[r0];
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

u32 dispatch_cue(u32 cueIndex, u32 r1Arg, u32 r10Value) {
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
static void play_bgm(u32 song_id, u32 arg1, u32 ch_index, Toolkit *toolkit) {
    /* Only remember in-range song ids: signed cmp vs 0x25 -> skip when r0 > 0x25. */
    if ((s32)song_id <= 0x25) {
        GameState *game_state = toolkit->GameStatePtr;
        game_state->BGMusicIndicator = song_id;
    }

    /* Resolve this channel slot's data buffer from the ROM address table.
     * Each slot is a u32 entry selected by ch_index * 4. */
    u32 ch_offset = ch_index << 2;
    u32 channel_buf = off_8000704[ch_offset / sizeof(*off_8000704)];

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
    play_bgm(R0, R1, R2, G(Toolkit, R10));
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
u32 music_game_state_tick(u32 r0_in, u32 r2_in, Toolkit *toolkit) {
    call_sound_8000808_musicGameState_8000784(r0_in, (uintptr_t)toolkit, r2_in, A_sound_tickAllMusicPlayers_814EA58 + 1);
    GameState *game_state = toolkit->GameStatePtr;
    game_state->BGMusicIndicator = 0xFF;
    return (uintptr_t)toolkit;
}

/* musicGameState_8000784(r0, r2) -> r0 = 0xFF, r1 = r10 (restored), NZ from 0xFF */
Next musicGameState_8000784(void) {
    R1 = music_game_state_tick(R0, R2, G(Toolkit, R10));
    R0 = 0xFF;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80007A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sound_8000808 has no typed C interface yet */
static inline void call_sound_8000808_sub_80007A0(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sound_8000808);
}

/* Start a sound with a completion callback (sub_814E9F0, Thumb bit set).
 * The toolkit pointer is passed as the second argument, as the original does via r10. */
static void start_sound_with_callback(u32 sound_data, u32 sound_arg) {
    call_sound_8000808_sub_80007A0(sound_data, A_eToolkit, sound_arg, A_sub_814E9F0 + 1);
}

/* sub_80007A0(r0 = sound data, r2 = sound argument) -> nothing.
 * The original pushes and pops r1 and r3, so their entry values are restored after the call. */
Next sub_80007A0(void) {
    u32 entry_r1 = R1;
    u32 entry_r3 = R3;
    start_sound_with_callback(R0, R2);
    R1 = entry_r1;
    R3 = entry_r3;
    RETURN_TO_CALLER();
}

/* ── zeroFill_80007B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_zeroFill_80007B2(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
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

/* ── main_drainPendingRequestQueueAndForwardSoundReq_80007BE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_sound_8000808_result_main_drainPendingRequestQueueAndForwardSoundReq_80007BE;
/* register form: generated wrapper: sound_8000808 has no typed C interface yet */
static inline call_sound_8000808_result_main_drainPendingRequestQueueAndForwardSoundReq_80007BE call_sound_8000808_main_drainPendingRequestQueueAndForwardSoundReq_80007BE(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sound_8000808);
    return (call_sound_8000808_result_main_drainPendingRequestQueueAndForwardSoundReq_80007BE){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define REQUEST_QUEUE_COUNT      A_dword_200A490            /* pending requests */
#define REQUEST_QUEUE_GENERATION A_byte_200A494             /* cycles 0..25, one step per drain */
#define REQUEST_QUEUE_SOUND      A_dword_200A498            /* pointer to a deferred sound request, or 0 */
#define REQUEST_QUEUE_ENTRIES    (A_dword_200A490 + 0xC)    /* { arg0, arg1, arg2, handler } */
#define REQUEST_ENTRY_SIZE       16
#define GENERATION_COUNT         26

/* register form: calls a queued handler through its code address; like the original,
 * keeps r10 (the toolkit) intact across the handler. Handlers can see the drain loop's
 * r4-r7 and flags, so those are set as the original has them at the call. */
static void run_queued_request(u32 arg0, u32 arg1, u32 arg2, u32 handler,
                               u32 next_entry, u32 remaining, bool first) {
    u32 toolkit = R10;
    R0 = arg0;
    R1 = arg1;
    R2 = arg2;
    R3 = handler;
    R4 = A_loc_80007E8 + 1;
    R5 = REQUEST_QUEUE_COUNT;
    R6 = next_entry;
    R7 = remaining;
    if (first)
        SET_FLAGS_ADD(REQUEST_QUEUE_ENTRIES - REQUEST_QUEUE_COUNT, REQUEST_QUEUE_COUNT);
    else
        SET_FLAGS_CMP(remaining + 1, 1);
    GUEST_CALL_ADDR(handler);
    R4 = toolkit;
    R10 = toolkit;
}

/* register form: the sound call can see the queue registers and the flags of
 * "cmp request, 0", so those are set as the original has them at the call. */
static void prepare_sound_request(u32 sound_request) {
    R5 = REQUEST_QUEUE_COUNT;
    R6 = sound_request + REQUEST_ENTRY_SIZE;
    R7 = 0;
    SET_FLAGS_CMP(sound_request, 0);
}

/* register form: only when there is no deferred sound request does this function set
 * r0 = 0 and the flags of "cmp 0, #0" itself. Otherwise r0-r3 and the flags must stay
 * exactly as the sound call left them, which a typed result cannot express. */
static void finish_without_sound_request(void) {
    R0 = 0;
    SET_FLAGS_CMP(0, 0);
}

/* Run every pending request, empty the queue, then forward the deferred sound request. */
static void drain_pending_requests(void) {
    u32 remaining = LD32(REQUEST_QUEUE_COUNT);
    u32 sound_request;

    if (remaining != 0) {
        u32 entry = REQUEST_QUEUE_ENTRIES;
        u32 generation = LD8(REQUEST_QUEUE_GENERATION) + 1;
        bool first = true;

        if (generation >= GENERATION_COUNT)
            generation = 0;
        ST8(REQUEST_QUEUE_GENERATION, generation);
        /* the handlers may post a new deferred sound request */
        ST32(REQUEST_QUEUE_SOUND, 0);

        do {
            u32 arg0 = LD32(entry);
            u32 arg1 = LD32(entry + 4);
            u32 arg2 = LD32(entry + 8);
            u32 handler = LD32(entry + 12);

            entry += REQUEST_ENTRY_SIZE;
            run_queued_request(arg0, arg1, arg2, handler, entry, remaining, first);
            first = false;
        } while (--remaining != 0);
    }

    ST32(REQUEST_QUEUE_COUNT, 0);

    sound_request = LD32(REQUEST_QUEUE_SOUND);
    if (sound_request != 0) {
        prepare_sound_request(sound_request);
        call_sound_8000808_main_drainPendingRequestQueueAndForwardSoundReq_80007BE(LD32(sound_request), LD32(sound_request + 4),
                           LD32(sound_request + 8), LD32(sound_request + 12));
    } else {
        finish_without_sound_request();
    }
}

Next main_drainPendingRequestQueueAndForwardSoundReq_80007BE(void) {
    /* the handlers and the sound call may change r4-r7; the caller gets its own back */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    drain_pending_requests();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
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

SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1,
                                     u32 entry_word2, u32 entry_word3) {
    u32 *queue = &dword_200A490;
    u32 pending_count = *queue;
    SoundQueueFlags flags;

    if ((s32)pending_count >= SOUND_QUEUE_CAPACITY) {
        /* Queue full: nothing is written. */
        flags.lhs = pending_count;
        flags.rhs = -SOUND_QUEUE_CAPACITY;   /* 0xFFFFFFE0 */
        return flags;
    }

    /* Bump the count, then write the entry after the header. */
    *queue = pending_count + 1;
    u32 entry_offset = (pending_count << 4) + SOUND_QUEUE_HEADER;
    flags.lhs = entry_offset;
    flags.rhs = (u32)(uintptr_t)queue;

    u32 new_entry = entry_offset + (u32)(uintptr_t)queue;
    u32 words[SOUND_ENTRY_WORDS] = {entry_word0, entry_word1,
                                    entry_word2, entry_word3};
    for (u32 i = 0; i < SOUND_ENTRY_WORDS; i++)
        ST32(new_entry + i * 4, words[i]);
    return flags;
}

/* sound_8000808: the four entry words arrive in R0..R3; only flags are produced,
 * and R4..R7 are preserved. */
Next sound_8000808(void) {
    SoundQueueFlags flags = sound_queue_push(R0, R1, R2, R3);
    SET_FLAGS_ADD(flags.lhs, flags.rhs);
    RETURN_TO_CALLER();
}

/* ── sound_8000822 ── */
/* sound_8000822: change the background music index, or store r6 - 16 into the caller's
 * struct when the song index already matches byte_2010B90.
 *
 * On the music-routine path, the flags are the ones the called sound routine leaves. */

/* The return address a routine sees when it is called through GUEST_CALL_ADDR. */
#define HOST_RETURN_ADDRESS 0xFFFFFFF1u

/* Condition flags as the original leaves them. */
typedef struct {
    bool n, z, c, v;
} SoundFlags;

/* Registers and flags the original leaves behind. r10 is the toolkit (A_eToolkit) except
 * on the music-routine path, where the original pops the saved r4 and copies it into r10. */
typedef struct {
    u32 r0, r1, r2, r3, r10;
    SoundFlags flags;
} SoundResult;

/* What the music routine leaves in r0-r3 and the flags. */
typedef struct {
    u32 r0, r1, r2, r3;
    SoundFlags flags;
} MusicRoutineRegs;

/* Calls the music routine at code address `target` the way the original does (bx r3, with
 * r4 holding the return address loc_800084E+1). The routine's r4-r7 are restored afterwards,
 * because the original's epilogue pops them back to their entry values. LR is restored too,
 * because the original returns to the address it pushed on entry.
 * register form: calls through a code address, which no generated wrapper covers. */
static MusicRoutineRegs call_music_routine(u32 target, u32 newBgIndex, u32 oldIndicator,
                                           u32 gameState) {
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    u32 entryLr = LR;

    R0 = newBgIndex;
    R1 = oldIndicator;
    R2 = 0;
    R3 = target;
    R4 = A_loc_800084E + 1;     /* return address the original sets in r4 */
    LR = R4;
    R7 = gameState;
    GUEST_CALL_ADDR(target);

    MusicRoutineRegs result;
    result.flags.n = NEGATIVE_FLAG();
    result.flags.z = ZERO_FLAG();
    result.flags.c = CARRY_FLAG();
    result.flags.v = OVERFLOW_FLAG();
    result.r0 = R0;
    /* A routine that returns with `pop {r0}; bx r0` leaves its return address in r0:
     * give back the one the original passes. */
    if (result.r0 == HOST_RETURN_ADDRESS) {
        result.r0 = A_loc_800084E + 1;
    }
    result.r1 = R1;
    result.r2 = R2;
    result.r3 = R3;
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    R7 = entryR7;
    LR = entryLr;
    return result;
}

static SoundResult change_bg_music(u32 newBgIndex, u32 songIndex, u32 savedR4,
                                   u32 structPtr, u32 r6) {
    SoundResult res;
    u32 storedSongIndex = LD8(A_byte_2010B90);

    /* Song index matches the stored one: store r6 - 16 into the caller's struct. */
    if (songIndex == storedSongIndex) {
        u32 value = r6 - 0x10;
        ST32(structPtr + 8, value);
        res.r0 = value;
        res.r1 = songIndex;
        res.r2 = storedSongIndex;
        res.r3 = A_byte_2010B90;
        res.r10 = A_eToolkit;
        /* flags of SUBS r0, r6, #0x10 */
        res.flags.n = (s32)value < 0;
        res.flags.z = value == 0;
        res.flags.c = r6 >= 0x10;
        res.flags.v = ((r6 ^ 0x10) & (r6 ^ value) & 0x80000000u) != 0;
        return res;
    }

    /* Song index changed: clear the stored index and read the old BG music index. */
    ST8(A_byte_2010B90, 0);
    u32 gameState = LD32(A_eToolkit + oToolkit_GameStatePtr);
    u32 oldIndicator = LD8(gameState + oGameState_BGMusicIndicator);
    res.r1 = oldIndicator;
    res.r2 = 0;
    res.r3 = A_byte_2010B90;
    res.r10 = A_eToolkit;

    /* Nothing to do if the BG music index is unchanged. */
    if (newBgIndex == oldIndicator) {
        res.r0 = newBgIndex;
        /* flags of CMP r0, r1 with equal values */
        res.flags.n = false;
        res.flags.z = true;
        res.flags.c = true;
        res.flags.v = false;
        return res;
    }

    /* Store the new index, then call the matching music routine. */
    ST8(gameState + oGameState_BGMusicIndicator, newBgIndex);
    u32 target;
    if (newBgIndex == 0x63) {
        target = A_sound_tickAllMusicPlayers_814EA58 + 1;
    } else {
        target = A_m4a_SongNumStart + 1;
    }

    MusicRoutineRegs left = call_music_routine(target, newBgIndex, oldIndicator, gameState);
    res.r0 = left.r0;
    res.r1 = left.r1;
    res.r2 = left.r2;
    res.r3 = left.r3;
    res.r10 = savedR4;              /* the original pops r4 and copies it into r10 */
    res.flags = left.flags;
    return res;
}

/* A value whose N and Z flags are the given ones. */
static u32 nz_value(SoundFlags flags) {
    if (flags.z) {
        return 0;
    }
    return flags.n ? 0x80000000u : 1;
}

/* Left operand of an addition that produces the given C and V flags. */
static u32 cv_add_lhs(SoundFlags flags) {
    if (flags.c) {
        return flags.v ? 0x80000000u : 0xFFFFFFFFu;
    }
    return flags.v ? 0x7FFFFFFFu : 0;
}

/* Right operand of that addition. */
static u32 cv_add_rhs(SoundFlags flags) {
    if (flags.c) {
        return flags.v ? 0x80000000u : 1;
    }
    return flags.v ? 1 : 0;
}

Next sound_8000822(void) {
    SoundResult res = change_bg_music(R0, R1, R4, R5, R6);
    R0 = res.r0, R1 = res.r1;
    R2 = res.r2, R3 = res.r3;
    R10 = res.r10;
    SET_FLAGS_ADD(cv_add_lhs(res.flags), cv_add_rhs(res.flags));   /* C and V */
    SET_FLAGS_NZ(nz_value(res.flags));                             /* N and Z */
    RETURN_TO_CALLER();
}

/* ── ZeroFillByByte ── */
/* Zero num_bytes bytes starting at dst, filling from the end backwards.
 * Leaves r0-r2 as they came in; the final decrement leaves Z set, N clear, C set, V clear. */
void zero_fill_bytes_ZeroFillByByte(u32 dst, u32 num_bytes) {
    u32 offset = num_bytes;
    do {
        offset -= 1;
        ST8(dst + offset, 0);
    } while (offset != 0);
}

/* ZeroFillByByte(r0 = dst, r1 = num_bytes); r0-r2 preserved, flags as after SUBS 1, 1 */
Next ZeroFillByByte(void) {
    zero_fill_bytes_ZeroFillByByte(R0, R1);
    SET_FLAGS_CMP(1u, 1u);
    RETURN_TO_CALLER();
}

/* ── ZeroFillByHalfword ── */
/* Clears SIZE bytes at DEST, 16 bits at a time. */
void zero_fill_halfwords(u32 dest, u32 size) {
    static const u32 zero = 0;
    bios_cpu_set(&zero, dest, BIOS_FIXED_SOURCE | size >> 1);
}

/* Every register comes back as it went in; Z is set, N, C and V are clear. */
Next ZeroFillByHalfword(void) {
    zero_fill_halfwords(R0, R1);
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}

/* ── ZeroFillByWord ── */
/* Clears SIZE bytes at DEST, 32 bits at a time. */
void zero_fill_by_word(u32 dest, u32 size) {
    static const u32 zero = 0;
    bios_cpu_set(&zero, dest, BIOS_FIXED_SOURCE | BIOS_WORDS | size >> 2);
}

/* Every register comes back as it went in; Z is set, N, C and V are clear. */
Next ZeroFillByWord(void) {
    zero_fill_by_word(R0, R1);
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}

/* ── ZeroFillByEightWords ── */
/* Clears SIZE bytes at DEST, in blocks of eight words. */
void zero_fill_by_eight_words(u32 dest, u32 size) {
    static const u32 zero = 0;
    bios_cpu_fast_set(&zero, dest, BIOS_FIXED_SOURCE | size >> 2);
}

/* Every register comes back as it went in; Z is set, N, C and V are clear. */
Next ZeroFillByEightWords(void) {
    zero_fill_by_eight_words(R0, R1);
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}

/* ── CopyBytes ── */
/* Copy `count` bytes from src to dst, walking from the last byte down to the first,
 * so dst may overlap src from above. Returns the last byte copied (the one at src[0]).
 * A count of 0 is not guarded: the index wraps around, as in the original loop. */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count) {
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

/* ── CopyHalfwords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

/* Copy `size` bytes from src to dest in halfword units with the BIOS CpuSet.
 * A CpuSet mode of just the unit count means: 16-bit copy, incrementing source.
 * Returns that mode word. An odd trailing byte is not copied. */
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size) {
    u32 halfwordCount = size >> 1;

    call_SWI_CpuSet(src, dest, halfwordCount);
    return halfwordCount;
}

/* CopyHalfwords(r0 = src, r1 = dest, r2 = size in bytes); r0-r3 are preserved */
Next CopyHalfwords(void) {
    u32 src = R0, dest = R1, size = R2, savedR3 = R3;
    u32 count = copy_halfwords_CopyHalfwords(src, dest, size);
    R0 = src, R1 = dest;
    R2 = size;
    R3 = savedR3;
    SET_FLAGS_NZ(count);   /* N/Z from the unit count */
    cpu.c = size & 1;      /* carry = the bit shifted out of size; V is untouched */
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
void fill_bytes_down(u8 *buffer, u32 count, u8 value) {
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

/* ── memory_80009CC ── */
/* DMA channel register block offsets (DMAxSAD, DMAxDAD, DMAxCNT) */
#define DMA_CNT_OFFSET   8u
#define DMA_CNT_ENABLE   0x80000000u

/* Program DMA channel `channel` (0..3) with a source, destination, and count/control word.
 * First waits for any transfer still running on that channel to finish. */
static void dma_program_channel(u32 channel, u32 src, u32 dst, u32 count, u32 control) {
    /* The channel's register block base comes from the DMA source-address table. */
    u32 regs = LD32(A_off_80009EC + (channel << 2));

    /* Wait until the channel's enable bit clears. */
    while (LD32(regs + DMA_CNT_OFFSET) & DMA_CNT_ENABLE) {
        /* spin */
    }

    ST32(regs, src);
    ST32(regs + 4, dst);
    ST32(regs + DMA_CNT_OFFSET, count | control);
}

/* memory_80009CC(r0 = src, r1 = dst, r2 = control, r3 = channel, r4 = count) */
Next memory_80009CC(void) {
    dma_program_channel(R3, R0, R1, R4, R2);
    RETURN_TO_CALLER();
}

/* ── memory_80009FC ── */
/* Each DMA channel's control registers are 0xC bytes apart, starting at DMA0WordCount. */
#define DMA_CHANNEL_STRIDE 0xC

/* Wait until every DMA channel selected by the low four bits of channel_mask has finished.
 * A channel is busy while bit 31 of its control word (the enable bit) is set. */
static void wait_for_selected_dma_channels(u32 channel_mask) {
    u32 busy;
    do {
        busy = 0;
        for (u32 channel = 0; channel < 4; channel++) {
            if (channel_mask & (1u << channel))
                busy |= LD32(A_DMA0WordCount + channel * DMA_CHANNEL_STRIDE);
        }
    } while (busy & 0x80000000);
}

/* memory_80009FC: 080009FC-08000A3C THUMB, bn6f asm00_0.s:894
 * inputs: r0 (channel mask), outputs: none, preserved: r4 */
Next memory_80009FC(void) {
    wait_for_selected_dma_channels(R0);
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

typedef struct { u32 r4; } call_memory_80009FC_result;
/* register form: generated wrapper: memory_80009FC has no typed C interface yet */
static inline call_memory_80009FC_result call_memory_80009FC(u32 r0, u32 r4) {
    R0 = r0;
    R4 = r4;
    GUEST_CALL(memory_80009FC);
    return (call_memory_80009FC_result){ R4 };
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
    Rec_fiveWordArr200B4B0 *entry = fiveWordArr200B4B0;

    while (--remaining >= 0) {
        u32 src  = entry->unk_00;
        u32 dest = entry->unk_04;
        u32 size = entry->unk_08;
        s32 mode = entry->unk_10;

        if (mode < 1) {
            /* DMA transfer by words */
            u32 dma_arg = entry->unk_0C;
            call_memory_80009CC_result dma = call_memory_80009CC(src, dest, size >> 2, 3, dma_arg);
            call_memory_80009FC(8, dma.r4);
        } else {
            /* CPU copy using the routine chosen by mode */
            u32 routine = CopyJumpTable8000AA8[(mode - 1)];
            call_copy_routine(routine, src, dest, size);
        }
        entry += 1;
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

/* ── QueueUnk00GFXTransfer ── */
#define GFX_QUEUE_CAPACITY_QueueUnk00GFXTransfer    0x60  /* max pending GFX DMA requests */
#define GFX_QUEUE_ENTRY_SIZE_QueueUnk00GFXTransfer  0x14  /* bytes per queued request (five words) */

/* Append one GFX DMA request to the global transfer ring.
 * The request is dropped when the queue is full (count >= 0x60, signed).
 * The last word of the entry comes from the table at dword_8000AFC,
 * indexed by copy_type. The original keeps r7 (copy_type) intact, so the
 * adapter does not write R7. */
void queue_gfx_transfer_QueueUnk00GFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type) {
    s32 count = (s32)LD32(A_eGfxTransferQueueCount);
    if (count >= GFX_QUEUE_CAPACITY_QueueUnk00GFXTransfer)
        return;

    /* Claim the next slot. */
    u32 entry = A_fiveWordArr200B4B0 + (u32)count * GFX_QUEUE_ENTRY_SIZE_QueueUnk00GFXTransfer;
    ST32(A_eGfxTransferQueueCount, (u32)count + 1);

    ST32(entry + 0x00, src);
    ST32(entry + 0x04, dest);
    ST32(entry + 0x08, size);
    ST32(entry + 0x10, copy_type);
    ST32(entry + 0x0c, LD32(A_dword_8000AFC + (copy_type << 2)));
}

/* QueueUnk00GFXTransfer(r0 = src, r1 = dest, r2 = size); copy type 0.
 * Outputs: none. r3 is clobbered; r4-r7 are preserved. */
Next QueueUnk00GFXTransfer(void) {
    queue_gfx_transfer_QueueUnk00GFXTransfer(R0, R1, R2, 0);
    RETURN_TO_CALLER();
}

/* ── QueueByteAlignedGFXTransfer ── */
#define GFX_QUEUE_CAPACITY_QueueByteAlignedGFXTransfer      0x60  /* max pending GFX transfers (signed compare in original) */
#define GFX_QUEUE_ENTRY_SIZE_QueueByteAlignedGFXTransfer    0x14  /* bytes per queue entry */
#define GFX_COPY_TYPE_BYTE      1     /* byte-aligned copy type, preset by the entry stub */

/* Queue a GFX DMA copy (src, dest, size, copy type) into the global GFX transfer ring.
 * Returns the value the original leaves in r3: the table entry for copy_type when the
 * transfer was queued, or the address of the queue counter when the queue was full. */
static u32 queue_gfx_transfer_QueueByteAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type) {
    u32 count = LD32(A_eGfxTransferQueueCount);

    if ((s32)count >= GFX_QUEUE_CAPACITY_QueueByteAlignedGFXTransfer)
        return A_eGfxTransferQueueCount;

    /* Claim the next free slot and bump the counter. */
    ST32(A_eGfxTransferQueueCount, count + 1);

    u32 entry = A_fiveWordArr200B4B0 + count * GFX_QUEUE_ENTRY_SIZE_QueueByteAlignedGFXTransfer;
    ST32(entry + 0x00, src);
    ST32(entry + 0x04, dest);
    ST32(entry + 0x08, size);
    ST32(entry + 0x10, copy_type);

    /* Per-copy-type value from the constant table (dword_8000AFC). */
    u32 type_value = LD32(A_dword_8000AFC + copy_type * 4);
    ST32(entry + 0x0c, type_value);
    return type_value;
}

/* QueueByteAlignedGFXTransfer(r0 = src, r1 = dest, r2 = size) -> r3 */
Next QueueByteAlignedGFXTransfer(void) {
    R3 = queue_gfx_transfer_QueueByteAlignedGFXTransfer(R0, R1, R2, GFX_COPY_TYPE_BYTE);
    RETURN_TO_CALLER();
}

/* ── QueueHwordAlignedGFXTransfer ── */
/* Pending GFX DMA transfer ring buffer, shared by the copy-type queue helpers. */
#define GFX_QUEUE_MAX           0x60
#define GFX_QUEUE_ENTRY_SIZE_QueueHwordAlignedGFXTransfer    0x14
#define GFX_QUEUE_OFF_SRC       0x00
#define GFX_QUEUE_OFF_DEST      0x04
#define GFX_QUEUE_OFF_SIZE      0x08
#define GFX_QUEUE_OFF_DMA_CTRL  0x0C
#define GFX_QUEUE_OFF_TYPE      0x10

#define GFX_COPY_TYPE_HWORD     2

/* Appends one transfer to the GFX queue unless the queue is full.
 * Returns the value the original leaves in r3: the DMA control word for the
 * copy type when queued, otherwise the address of the queue counter. */
static u32 queue_gfx_transfer_QueueHwordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type) {
    u32 count = LD32(A_eGfxTransferQueueCount);

    /* Queue is full: drop the request. */
    if ((s32)count >= GFX_QUEUE_MAX)
        return A_eGfxTransferQueueCount;

    /* Claim the next slot. */
    ST32(A_eGfxTransferQueueCount, count + 1);
    u32 entry = A_fiveWordArr200B4B0 + count * GFX_QUEUE_ENTRY_SIZE_QueueHwordAlignedGFXTransfer;

    ST32(entry + GFX_QUEUE_OFF_SRC, src);
    ST32(entry + GFX_QUEUE_OFF_DEST, dest);
    ST32(entry + GFX_QUEUE_OFF_SIZE, size);
    ST32(entry + GFX_QUEUE_OFF_TYPE, copy_type);

    /* Look up the DMA control word for this copy type. */
    u32 dma_ctrl = LD32(A_dword_8000AFC + copy_type * 4);
    ST32(entry + GFX_QUEUE_OFF_DMA_CTRL, dma_ctrl);
    return dma_ctrl;
}

/* QueueHwordAlignedGFXTransfer(r0 = src, r1 = dest, r2 = size) -> r3 */
Next QueueHwordAlignedGFXTransfer(void) {
    R3 = queue_gfx_transfer_QueueHwordAlignedGFXTransfer(R0, R1, R2, GFX_COPY_TYPE_HWORD);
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

GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type) {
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
    Rec_fiveWordArr200B4B0 *entry = &fiveWordArr200B4B0[count];
    u32 fill_word = dword_8000AFC[copy_type];
    eGfxTransferQueueCount = count + 1;
    entry->unk_00 = src;
    entry->unk_04 = dest;
    entry->unk_08 = size;
    entry->unk_0C = fill_word;
    entry->unk_10 = copy_type;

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
    GfxQueueResult result = queue_gfx_transfer_QueueWordAlignedGFXTransfer(R0, R1, R2, GFX_COPY_WORD_ALIGNED);
    R3 = result.r3;
    SET_FLAGS_CMP(result.flags_lhs, result.flags_rhs);
    RETURN_TO_CALLER();
}

/* ── QueueEightWordAlignedGFXTransfer ── */
/* QueueEightWordAlignedGFXTransfer (08000AC8) and its shared body at loc_8000ACA.
 * Appends one transfer request to the GFX transfer queue (capacity 0x60 entries).
 * Each entry is 0x14 bytes: src, dest, size, a table word, and the copy type.
 * The copy type is multiplied by 4 to index the 5-word table dword_8000AFC.
 * The original leaves r3 as the table word when queued, or as the count address when full. */

#define GFX_QUEUE_CAPACITY_QueueEightWordAlignedGFXTransfer        0x60
#define GFX_QUEUE_ENTRY_SIZE      0x14
#define GFX_ENTRY_SRC             0x00
#define GFX_ENTRY_DEST            0x04
#define GFX_ENTRY_SIZE            0x08
#define GFX_ENTRY_TABLE_WORD      0x0C
#define GFX_ENTRY_COPY_TYPE       0x10
#define GFX_COPY_TYPE_EIGHT_WORD  4

/* Operands for ADDS(a, b) that give the flags the original leaves:
 * N and Z from the result, C = carry, V = 0. */
typedef struct {
    u32 a;
    u32 b;
} AddOperands;

typedef struct {
    u32 r3;               /* r3 on return */
    AddOperands flags;    /* flag source for the adapter */
} GfxQueueResult_QueueEightWordAlignedGFXTransfer;

/* Flags for a result that is a multiple of 4 (copy_type << 2), with the given carry.
 * Each case yields exactly the requested N, Z, C and V = 0. */
static AddOperands operands_for_flags(u32 result, u32 carry) {
    AddOperands ops;
    if (carry == 0) {
        ops.a = result;
        ops.b = 0;
    } else if (result < 0x80000000u) {
        ops.a = 0x80000001u + result;
        ops.b = 0x7FFFFFFFu;
    } else {
        ops.a = 0xFFFFFFFFu;
        ops.b = result + 1;
    }
    return ops;
}

/* Shared body. Queues the transfer unless the queue is full. */
static GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_gfx_transfer_QueueEightWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer res;
    u32 count = LD32(A_eGfxTransferQueueCount);

    if ((s32)count >= GFX_QUEUE_CAPACITY_QueueEightWordAlignedGFXTransfer) {
        /* Queue full: nothing is written. CMP count, #0x60 sets the flags,
         * and ADDS(count, -0x60) sets the same ones. */
        res.r3 = A_eGfxTransferQueueCount;
        res.flags.a = count;
        res.flags.b = (u32)-GFX_QUEUE_CAPACITY_QueueEightWordAlignedGFXTransfer;
        return res;
    }

    /* Claim the next free entry and bump the count. */
    u32 entry = A_fiveWordArr200B4B0 + count * GFX_QUEUE_ENTRY_SIZE;
    ST32(A_eGfxTransferQueueCount, count + 1);

    ST32(entry + GFX_ENTRY_SRC, src);
    ST32(entry + GFX_ENTRY_DEST, dest);
    ST32(entry + GFX_ENTRY_SIZE, size);
    ST32(entry + GFX_ENTRY_COPY_TYPE, copy_type);

    /* The table word is looked up by copy_type * 4. The LSL sets N/Z from the
     * shifted value and C from bit 30 of copy_type. The following ADDS (entry
     * address plus a small offset) never overflows, so V = 0. */
    u32 copy_offset = copy_type << 2;
    u32 table_word = LD32(A_dword_8000AFC + copy_offset);
    ST32(entry + GFX_ENTRY_TABLE_WORD, table_word);

    res.r3 = table_word;
    res.flags = operands_for_flags(copy_offset, (copy_type >> 30) & 1);
    return res;
}

/* Typed head of QueueEightWordAlignedGFXTransfer: the original's `mov r3, #4`. */
static GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size) {
    return queue_gfx_transfer_QueueEightWordAlignedGFXTransfer(src, dest, size, GFX_COPY_TYPE_EIGHT_WORD);
}

/* QueueEightWordAlignedGFXTransfer: r0 = src, r1 = dest, r2 = size. */
Next QueueEightWordAlignedGFXTransfer(void) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer res = queue_eight_word_transfer(R0, R1, R2);
    R3 = res.r3;
    SET_FLAGS_ADD(res.flags.a, res.flags.b);
    RETURN_TO_CALLER();
}

/* loc_8000ACA: r0 = src, r1 = dest, r2 = size, r3 = copy type. */
Next loc_8000ACA(void) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer res = queue_gfx_transfer_QueueEightWordAlignedGFXTransfer(R0, R1, R2, R3);
    R3 = res.r3;
    SET_FLAGS_ADD(res.flags.a, res.flags.b);
    RETURN_TO_CALLER();
}

/* ── unused_8000B18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_QueueUnk00GFXTransfer_result;
/* register form: generated wrapper: QueueUnk00GFXTransfer has no typed C interface yet */
static inline call_QueueUnk00GFXTransfer_result call_QueueUnk00GFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueUnk00GFXTransfer);
    return (call_QueueUnk00GFXTransfer_result){ R7 };
}

/* unused_8000B18: walks a list of 12-byte GFX transfer records {src, dest, size}
 * and queues each one, until a record whose src word is zero ends the list. */
static void queue_gfx_transfer_list(u32 list) {
    u32 record = list;
    while (LD32(record) != 0) {
        u32 src = LD32(record);
        u32 dest = LD32(record + 4);
        u32 size = LD32(record + 8);
        /* QueueUnk00GFXTransfer hands r7 back unchanged, so the cursor
         * advances from this local record rather than the callee's r7. */
        call_QueueUnk00GFXTransfer(src, dest, size);
        record += 0xC;
    }
}

/* unused_8000B18(r0 = list pointer) */
Next unused_8000B18(void) {
    queue_gfx_transfer_list(R0);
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
void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 list) {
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
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(R0);
    RETURN_TO_CALLER();
}

/* ── unused_8000BEC ── */
/* Sum of the LCD vertical counter (VCOUNT, LY) and the 32-bit word at 0x02009CC0.
 * Not called by any code in the game. The result is left in r0. */
static u32 sum_vcount_and_counter(void) {
    u32 vcount = LD16(A_VerticalCounter_LY_);
    u32 counter = LD32(A_dword_2009CC0);
    return vcount + counter;
}

/* unused_8000BEC: no inputs; clobbers r0 and r1 */
Next unused_8000BEC(void) {
    (void)sum_vcount_and_counter();
    RETURN_TO_CALLER();
}

/* ── memory_bcdConvert ── */
/* memory_bcdConvert: packs the value into 8 BCD nibbles, saturating at BCD_MAX_VALUE.
 * Input: the value to convert. The two extra inputs are passed through unchanged
 * on the saturated path; the loop path leaves them as the final digits and 0.
 * Flags: the original's last flag-setting op is either CMP value, BCD_MAX_VALUE (saturated path)
 * or ADDS digits, 0 (conversion path). Both are returned as ADDS operands, since
 * ADDS value, -BCD_MAX_VALUE yields the same NZCV as CMP value, BCD_MAX_VALUE. */

#define BCD_MAX_VALUE          99999999u   /* largest convertible value (8 decimal digits) */
#define BCD_SATURATED_PACKED   0x99999999u /* packed result for values above BCD_MAX_VALUE */
#define BCD_DIGIT_COUNT        8           /* number of nibbles in the packed result */

typedef struct {
    u32 packed_digits;            /* first result: the packed BCD value */
    u32 limit_or_divisor;         /* second result: the limit, or the last divisor used */
    u32 digits_or_passthrough_a;  /* third result: the digits, or the first extra input */
    u32 counter_or_passthrough_b; /* fourth result: 0, or the second extra input */
    u32 flag_a, flag_b;           /* operands for SET_FLAGS_ADD in the adapter */
} BcdResult;

static BcdResult bcd_convert(u32 value, u32 passthrough_a, u32 passthrough_b) {
    BcdResult res;

    /* Saturate when value - BCD_MAX_VALUE is non-negative (signed N flag clear). */
    if ((s32)(value - BCD_MAX_VALUE) >= 0) {
        res.packed_digits = BCD_SATURATED_PACKED;
        res.limit_or_divisor = BCD_MAX_VALUE;
        res.digits_or_passthrough_a = passthrough_a;
        res.counter_or_passthrough_b = passthrough_b;
        res.flag_a = value;
        res.flag_b = 0u - BCD_MAX_VALUE; /* same NZCV as CMP value, BCD_MAX_VALUE */
        return res;
    }

    /* Convert: for each decimal place (10^7 down to 1), count how many times
     * it fits by repeated subtraction, and pack the count into one nibble. */
    u32 digits = 0;
    u32 remainder = value;
    u32 divisor = 0;
    for (u32 i = 0; i < BCD_DIGIT_COUNT; i++) {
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
    res.limit_or_divisor = divisor;   /* last table entry (1) */
    res.digits_or_passthrough_a = digits;
    res.counter_or_passthrough_b = 0; /* loop counter ends at zero */
    res.flag_a = digits;
    res.flag_b = 0;                   /* ADDS digits, 0: N/Z from digits, C = V = 0 */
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
u32 count_hex_digits_countHexDigits_8000C5C(u32 value) {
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
    u32 count = count_hex_digits_countHexDigits_8000C5C(R0);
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

/* ── ShuffleByteList_SecondaryRNG ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 advance_secondary_rng(void);
/* generated wrapper: GetPositiveSignedRNGSecondary calls its typed function advance_secondary_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNGSecondary_ShuffleByteList_SecondaryRNG(void) {
    return advance_secondary_rng();
}

/* GBA BIOS Div (SWI 6) remainder: signed, and the sign follows the dividend, as C's % does.
 * A zero divisor is undefined on the BIOS and never happens on real states; return 0. */
static s32 div_remainder(s32 numerator, s32 denominator) {
    if (denominator == 0 || denominator == -1)
        return 0;
    return numerator % denominator;
}

/* Swap bytes of a list at random positions, `count` times. Each swap draws two secondary-RNG
 * values and reduces each modulo `modulus`. Runs at least once; count == 0 wraps like the
 * original's sub/bne loop. */
static void shuffle_byte_list_ShuffleByteList_SecondaryRNG(u32 list, s32 modulus, u32 count) {
    do {
        s32 first_index = div_remainder((s32)call_GetPositiveSignedRNGSecondary_ShuffleByteList_SecondaryRNG(), modulus);
        s32 second_index = div_remainder((s32)call_GetPositiveSignedRNGSecondary_ShuffleByteList_SecondaryRNG(), modulus);

        u32 first_addr = list + (u32)first_index;
        u32 second_addr = list + (u32)second_index;

        u8 first_byte = LD8(first_addr);
        ST8(first_addr, LD8(second_addr));
        ST8(second_addr, first_byte);

        count--;
    } while (count != 0);
}

/* ShuffleByteList_SecondaryRNG(r0 = list, r1 = modulus, r2 = count).
 * The original pushes and pops r0 and r1 around its calls, so both are restored on return. */
Next ShuffleByteList_SecondaryRNG(void) {
    u32 list = R0;
    u32 modulus = R1;
    shuffle_byte_list_ShuffleByteList_SecondaryRNG(list, (s32)modulus, R2);
    R0 = list;
    R1 = modulus;
    RETURN_TO_CALLER();
}

/* ── ShuffleHwordList_PrimaryRNG ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_ShuffleHwordList_PrimaryRNG;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_ShuffleHwordList_PrimaryRNG call_GetPositiveSignedRNG_ShuffleHwordList_PrimaryRNG(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_ShuffleHwordList_PrimaryRNG){ R0, R2, R3, R7 };
}

/* Pick a random slot index in [0, divisor) using the primary RNG.
 * The BIOS Div (svc 6) remainder has the sign of the dividend, like C's %.
 * The RNG value is positive, so the signed modulo matches the original. */
static u32 random_slot_index(u32 divisor) {
    u32 rng = call_GetPositiveSignedRNG_ShuffleHwordList_PrimaryRNG().r0;
    return (u32)((s32)rng % (s32)divisor);
}

/* Swap two randomly chosen halfwords of a list, `count` times.
 * base = list address, divisor = slot count, count = number of swaps.
 * The loop is do-while on purpose: count == 0 wraps and loops, as the original's sub/bne does. */
void shuffle_hword_pair(u32 base, u32 divisor, u32 count) {
    do {
        u32 indexA = random_slot_index(divisor);
        u32 indexB = random_slot_index(divisor);

        u32 addrA = base + indexA * 2;   /* halfword slots */
        u32 addrB = base + indexB * 2;

        u16 valueA = LD16(addrA);
        u16 valueB = LD16(addrB);
        ST16(addrA, valueB);             /* swap the two halfwords */
        ST16(addrB, valueA);
    } while (--count != 0);
}

/* ShuffleHwordList_PrimaryRNG(r0 = list, r1 = slot count, r2 = swap count)
 * The RNG wrappers overwrite r0 and r1, so restore them as the original does. */
Next ShuffleHwordList_PrimaryRNG(void) {
    u32 base = R0;
    u32 divisor = R1;
    shuffle_hword_pair(base, divisor, R2);
    R0 = base;
    R1 = divisor;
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

/* ── unused_8000D4A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_GetPositiveSignedRNG_result_unused_8000D4A;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_unused_8000D4A call_GetPositiveSignedRNG_unused_8000D4A(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_unused_8000D4A){ R0, R2, R3 };
}

typedef struct { u32 r1; } call_SWI_Div_result_unused_8000D4A;
/* register form: generated wrapper: SWI_Div has no typed C interface yet */
static inline call_SWI_Div_result_unused_8000D4A call_SWI_Div_unused_8000D4A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_Div);
    return (call_SWI_Div_result_unused_8000D4A){ R1 };
}

/* Pick a byte from a table at a random index: roll the RNG (the value
 * advances the generator), take it modulo divisor, and read the byte at
 * table + index. Returns the byte, zero-extended. */
static u8 random_table_entry(u32 table, u32 divisor) {
    u32 roll = call_GetPositiveSignedRNG_unused_8000D4A().r0;
    u32 index = call_SWI_Div_unused_8000D4A(roll, divisor).r1;   /* remainder: roll % divisor */
    return LD8(table + index);
}

/* unused_8000D4A(r0 = table base, r1 = divisor) -> r0 = table byte */
Next unused_8000D4A(void) {
    R0 = random_table_entry(R0, R1);
    RETURN_TO_CALLER();
}

/* ── unused_8000D5E ── */
/* One pass of a byte-array sort that grows a sorted prefix. For each i from 1
 * to count-1, the byte at i is carried down into the prefix [0, i). Each prefix
 * byte at least as large as the carried value is replaced by it, and the byte
 * it displaces becomes the new carried value. The largest carried value ends up
 * at position i. Bytes are compared as unsigned. */
static void bubble_byte_prefixes(u32 base, s32 count) {
    if (count < 2)
        return;
    for (s32 i = 1; i < count; i++) {
        u8 carried = LD8(base + (u32)i);
        for (s32 j = 0; j < i; j++) {
            u8 existing = LD8(base + (u32)j);
            if (carried <= existing) {
                ST8(base + (u32)j, carried);
                carried = existing;
            }
        }
        ST8(base + (u32)i, carried);
    }
}

/* unused_8000D5E(r0 = base, r1 = count): no results, no flags. */
Next unused_8000D5E(void) {
    bubble_byte_prefixes(R0, (s32)R1);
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

/* ── CapIncrementGameTimeFrames ── */
/* Frame counter cap: the game-time counter stops at this value (0x14988F0 frames). */
#define GAME_TIME_FRAME_CAP 0x14988F0

/* Result of the head: the S2001c04 block pointer (r3), the capped frame count (r0), and the
 * uncapped count, which sets the flags as the original's compare does unless the cap applies. */
typedef struct {
    u32 state;
    u32 frames;
    u32 incremented;
} GameTimeTick;

/* Shared tail (loc_8000E20): store the frame count into the S2001c04 block and return it. */
static u32 store_game_time_frames(u32 frames, u32 state) {
    ST32(state + oS2001c04_GameTimeFrames, frames);
    return frames;
}

/* Head of CapIncrementGameTimeFrames: advance the game-time frame count by one, cap it at
 * GAME_TIME_FRAME_CAP (signed comparison), and store it. */
static GameTimeTick increment_and_cap_game_time(void) {
    GameTimeTick tick;

    tick.state = LD32(A_eToolkit + oToolkit_S2001c04_Ptr);
    tick.incremented = LD32(tick.state + oS2001c04_GameTimeFrames) + 1;
    tick.frames = tick.incremented;
    if ((s32)tick.incremented > (s32)GAME_TIME_FRAME_CAP)
        tick.frames = GAME_TIME_FRAME_CAP;
    store_game_time_frames(tick.frames, tick.state);
    return tick;
}

/* CapIncrementGameTimeFrames: 08000E10
 * Outputs: r0 = capped frame count, r1 = cap, r3 = S2001c04 block, flags from (incremented - cap), or from the cap when it applies. */
Next CapIncrementGameTimeFrames(void) {
    GameTimeTick tick = increment_and_cap_game_time();
    R0 = tick.frames;
    R1 = GAME_TIME_FRAME_CAP;
    R3 = tick.state;
    if (tick.frames == tick.incremented)
        SET_FLAGS_CMP(tick.incremented, GAME_TIME_FRAME_CAP);
    else
        SET_FLAGS_ADD(GAME_TIME_FRAME_CAP, 0);  /* the original moves the cap into r0 after the compare */
    RETURN_TO_CALLER();
}

/* loc_8000E20: entered with r0 = frame count and r3 = S2001c04 block; stores r0 and leaves
 * r1 and the flags as they were. */
Next loc_8000E20(void) {
    R0 = store_game_time_frames(R0, R3);
    RETURN_TO_CALLER();
}

/* ── sub_8000E28 ── */
/* The meaning of the field at +0x18 of the S2001c04 struct isn't shown by this function. */
#define S2001C04_FIELD_18 0x18


/* Read the word at +0x18 of the struct the toolkit's S2001c04 pointer refers to. */
S2001c04Read read_s2001c04_field_18(void) {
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
u32 stub_return_zero_stub_returnZero_8000E30(void) {
    return 0;
}

/* stub_returnZero_8000E30: outputs r0 = 0. r6 is restored to its entry value, so it is not written here. */
Next stub_returnZero_8000E30(void) {
    R0 = stub_return_zero_stub_returnZero_8000E30();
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

static weighted_pick pick_weighted_index(u32 table, s32 count, Toolkit *toolkit)
{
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
    weighted_pick pick = pick_weighted_index(R0, (s32)R1, G(Toolkit, R10));
    R0 = pick.index;
    R2 = pick.index;
    R3 = pick.last_weight;
    RETURN_TO_CALLER();
}

/* ── unused_8000E90 ── */
/* Compact a byte buffer in place: copy every byte that is not 0xFF down to the
 * start of the buffer, then fill the rest of the buffer (up to its original end)
 * with 0xFF. `len` is processed as a do-while count, so len == 0 runs the copy
 * loop once and wraps, as the original does. */
static void compact_and_fill_ff(u32 buf, u32 len) {
    u32 end = buf + len;
    u32 src = buf;
    u32 dst = buf;
    u32 remaining = len;

    do {
        u8 byte = LD8(src);
        if (byte != 0xFF) {
            ST8(dst, byte);
            dst++;
        }
        src++;
        remaining--;
    } while (remaining != 0);

    while (dst != end) {
        ST8(dst, 0xFF);
        dst++;
    }
}

/* unused_8000E90: r0 = buffer, r1 = length. No results. */
Next unused_8000E90(void) {
    compact_and_fill_ff(R0, R1);
    RETURN_TO_CALLER();
}

/* ── compactHalfwordArraySkipFFFF ── */
/* Compact a halfword array in place: copy every entry that is not 0xFFFF to the
 * front, preserving order, then fill the freed tail with 0xFFFF.
 * The loop runs at least once, as in the original do-while. */
#define EMPTY_HALFWORD 0xFFFF

void compact_halfword_array_skip_ffff(u32 array, u32 count) {
    u32 read = array;
    u32 write = array;
    u32 end = array + count * 2;

    do {
        u16 value = LD16(read);
        if (value != EMPTY_HALFWORD) {
            ST16(write, value);
            write += 2;
        }
        read += 2;
    } while (--count != 0);

    /* Fill the slots vacated by skipped entries with the empty marker. */
    while (write != end) {
        ST16(write, EMPTY_HALFWORD);
        write += 2;
    }
}

/* compactHalfwordArraySkipFFFF(r0 = array, r1 = count) */
Next compactHalfwordArraySkipFFFF(void) {
    compact_halfword_array_skip_ffff(R0, R1);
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


/* Tally the icons the player has earned for the title screen.
 * Returns the count and a bitmask indicating which of 9 possible slots are filled. */
TitleScreenIcons count_title_screen_icons(void) {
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

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
typedef struct { u32 mask; u32 address; } call_SetEventFlagFromImmediate_result;
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_set_from_immediate(high, low);
    return (call_SetEventFlagFromImmediate_result){ result.mask, result.address };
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
        flag.mask, work.r2, flag.address, saveValue, work.r5, work.r6, work.r7,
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
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* movflag EVENT_170C sets r0 = 0x17 and r1 = 0x0C for both event-flag calls. */
#define EVENT_170C_R0 0x17u
#define EVENT_170C_R1 0x0Cu

/* Reset the battle state pointers if the battle event flag is set or the map changed,
 * then always clear the battle event flag. */
static void reset_battle_state_if_map_changed(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;

    /* TestEventFlag: Z clear when the flag is set */
    bool event_flag_set_battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC = !call_TestEventFlagFromImmediate(EVENT_170C_R0, EVENT_170C_R1);

    bool map_changed =
        game_state->MapGroup != game_state->LastMapGroup ||
        game_state->MapNumber != game_state->LastMapNumber;

    if (event_flag_set_battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC || map_changed) {
        ST32((uintptr_t)game_state + oGameState_CurBattleDataPtr, 0);

        S2001c04 *battle_data = toolkit->S2001c04_Ptr;
        battle_data->Unk_1c = 0;
        battle_data->OptCurBattleDataPtr = 0;
        battle_data->EncounterGateFlag = 0;
    }

    call_ClearEventFlagFromImmediate(EVENT_170C_R0, EVENT_170C_R1);
}

/* battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC: r10 = toolkit; no results
 * in registers. r4-r7 are restored by the original's pop, so they are left untouched. */
Next battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC(void) {
    reset_battle_state_if_map_changed(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── reqBBS_addMissingMessagesForFlagRange ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n; } call_TestEventFlag_result_reqBBS_addMissingMessagesForFlagRange;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_reqBBS_addMissingMessagesForFlagRange call_TestEventFlag_reqBBS_addMissingMessagesForFlagRange(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_reqBBS_addMissingMessagesForFlagRange){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r7; } call_reqBBS_addBBSMessage_813e5dc_result;
/* register form: generated wrapper: reqBBS_addBBSMessage_813e5dc has no typed C interface yet */
static inline call_reqBBS_addBBSMessage_813e5dc_result call_reqBBS_addBBSMessage_813e5dc(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_addBBSMessage_813e5dc);
    return (call_reqBBS_addBBSMessage_813e5dc_result){ R2, R7 };
}

/* Walk `count` consecutive event flags starting at `first_flag`. The loop always runs at
 * least once, since the original tests the count only after decrementing it. For each flag
 * that is not yet set, queue its BBS message. */
void add_missing_messages_for_flag_range(u32 first_flag, s32 count) {
    u32 flag = first_flag;
    do {
        /* TestEventFlag: Z clear when the flag is set, so Z set means it is missing */
        if (call_TestEventFlag_reqBBS_addMissingMessagesForFlagRange(flag).z)
            call_reqBBS_addBBSMessage_813e5dc(flag);
        flag++;
        count--;
    } while (count > 0);
}

/* reqBBS_addMissingMessagesForFlagRange(r0 = first flag, r1 = count) -> no outputs */
Next reqBBS_addMissingMessagesForFlagRange(void) {
    add_missing_messages_for_flag_range(R0, (s32)R1);
    RETURN_TO_CALLER();
}

/* ── sub_8001002 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: reqBBS_addMissingMessagesForFlagRange has no typed C interface yet */
static inline void call_reqBBS_addMissingMessagesForFlagRange(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(reqBBS_addMissingMessagesForFlagRange);
}

/* Queue the BBS messages for flags 0x17A0 onward (count 10) that are still missing.
 * Stateless: the game's reqBBS helper does the work, and nothing is returned. */
#define BBS_MISSING_MSG_FLAG_BASE 0x17A0
#define BBS_MISSING_MSG_COUNT     10

static void add_missing_bbs_messages(void) {
    call_reqBBS_addMissingMessagesForFlagRange(BBS_MISSING_MSG_FLAG_BASE,
                                               BBS_MISSING_MSG_COUNT);
}

/* sub_8001002(r10 = A_eToolkit) -> none. Saved r4-r7 and lr are restored by the
 * wrapper's return, so nothing else is needed here. */
Next sub_8001002(void) {
    add_missing_bbs_messages();
    RETURN_TO_CALLER();
}

/* ── bbs_requestUnsetFlagRange_8001014 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r7; } call_reqBBS_addRequest_813F9A0_result;
/* register form: generated wrapper: reqBBS_addRequest_813F9A0 has no typed C interface yet */
static inline call_reqBBS_addRequest_813F9A0_result call_reqBBS_addRequest_813F9A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_addRequest_813F9A0);
    return (call_reqBBS_addRequest_813F9A0_result){ R0, R1, R2, R3, R7 };
}

/* Walks `count` consecutive event flags starting at `first_flag`. For each flag
 * that is not set, it queues a BBS request. The loop always runs at least once,
 * matching the original's do-while structure. Returns the counter value from the
 * final iteration, which is what the last subtraction compared against. */
static u32 request_unset_flag_range(u32 first_flag, s32 count) {
    u32 flag = first_flag;
    s32 remaining = count;
    u32 last_remaining = 0;

    do {
        /* Z set means the flag is clear, so request it. */
        if (call_TestEventFlag(flag).z)
            call_reqBBS_addRequest_813F9A0(flag);

        flag++;
        last_remaining = (u32)remaining;
        remaining--;
    } while (remaining > 0);

    return last_remaining;
}

/* bbs_requestUnsetFlagRange_8001014(r0 = first flag, r1 = count) */
Next bbs_requestUnsetFlagRange_8001014(void) {
    u32 last_remaining = request_unset_flag_range(R0, (s32)R1);
    SET_FLAGS_CMP(last_remaining, 1);   /* flags from the final SUBS r4, #1 */
    RETURN_TO_CALLER();
}

/* ── sub_8001040 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_sprite_queueOamEntryThunk_802FE28_result_sub_8001040;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_sub_8001040 call_sprite_queueOamEntryThunk_802FE28_sub_8001040(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_sub_8001040){ R4, R5, R6 };
}

typedef struct { u32 r2, r3, r10; } call_PlaySoundEffect_result_sub_8001040;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8001040 call_PlaySoundEffect_sub_8001040(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8001040){ R2, R3, R10 };
}

enum {
    BLINK_SOUND = 0x91,
    BLINK_FRAME_BIT = 0x10,      /* the tile swaps every 16 frames */
    BLINK_SOUND_PERIOD_MASK = 0xF
};

/* Queue a sprite that alternates between two tiles (4 apart) every 16 frames,
 * beeping every 16 frames while the flag left in r4 is set.
 * packedPosition: low byte = list position, upper halfword = the queue's r2 argument. */
static void draw_blinking_sprite(u32 x, u32 attrLow, u32 attrExtra, u32 baseTile,
                                 u32 packedPosition) {
    u32 frame = LD16(LD32(A_eToolkit + oToolkit_CurFramePtr));
    u32 attr01 = (x << 16) | attrLow | attrExtra;
    u32 tile = baseTile + ((frame & BLINK_FRAME_BIT) >> 2);
    u32 layer = packedPosition >> 16;

    u32 beep = call_sprite_queueOamEntryThunk_802FE28_sub_8001040(attr01, tile, layer,
                                                      packedPosition & 0xFF).r4;

    if (beep != 0 && (frame & BLINK_SOUND_PERIOD_MASK) == 0)
        call_PlaySoundEffect_sub_8001040(BLINK_SOUND, layer);
}

/* Entry with the default packed position: r2 argument 1, list position 0. */
static void draw_blinking_sprite_default(u32 x, u32 attrLow, u32 attrExtra, u32 baseTile) {
    draw_blinking_sprite(x, attrLow, attrExtra, baseTile, 1u << 16);
}

Next sub_8001040(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    draw_blinking_sprite_default(R0, R1, R2, R3);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* Entry where the caller supplies the packed position in r5. */
Next loc_8001048(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    draw_blinking_sprite(R0, R1, R2, R3, R5);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── updatePlayerGameState_800107A ── */
/* Copy the overworld player's position and facing from its object into the
 * game state, so the game remembers where the player stood before a warp.
 * Position fields are 32-bit fixed-point values. */
void copy_overworld_player_to_game_state(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player_object = game_state->OverworldPlayerObjectPtr;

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
void save_real_world_position(u32 x, u32 y, u32 z, u32 facing, u32 map_id, Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    game_state->SavedRealWorldX = x;
    game_state->SavedRealWorldY = y;
    game_state->SavedRealWorldZ = z;
    game_state->SavedRealWorldFacingDirection = facing;
    game_state->SavedRealWorldMapId = map_id;
}

/* saveRealWorldPos_8001092(r0 = x, r1 = y, r2 = z, r3 = facing, r4 = map id, r10 = toolkit) */
Next saveRealWorldPos_8001092(void) {
    save_real_world_position(R0, R1, R2, R3, R4, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── ow_saveInternetReturnPosition ── */
/* Save the player's Internet (overworld) return position into the game state:
 * X, Y, Z, facing direction and map id. Takes no return value. */
static void save_internet_return_position(u32 x, u32 y, u32 z, u32 facing_direction, u32 map_id) {
    u32 game_state = LD32(A_eToolkit + oToolkit_GameStatePtr);
    ST32(game_state + oGameState_SavedInternetX, x);
    ST32(game_state + oGameState_SavedInternetY, y);
    ST32(game_state + oGameState_SavedInternetZ, z);
    ST32(game_state + oGameState_SavedInternetFacingDirection, facing_direction);
    ST32(game_state + oGameState_SavedInternetMapId, map_id);
}

/* ow_saveInternetReturnPosition(r0 = x, r1 = y, r2 = z, r3 = facing direction, r4 = map id) -> - */
Next ow_saveInternetReturnPosition(void) {
    save_internet_return_position(R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── GetCurPETNavi ── */
/* GetCurPETNavi: returns the currently equipped PET navi (u8) and the
 * game-state pointer that the caller uses next. */

/* Reads the equipped navi from the game state, which the toolkit points to. */
CurPETNaviInfo read_cur_pet_navi(void) {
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
u32 set_cur_pet_navi_SetCurPETNavi(u8 navi) {
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->CurPETNavi = navi;
    return (u32)(uintptr_t)game_state;
}

/* SetCurPETNavi: r0 = navi index -> r3 = game state pointer */
Next SetCurPETNavi(void) {
    R3 = set_cur_pet_navi_SetCurPETNavi((u8)R0);
    RETURN_TO_CALLER();
}

/* ── writeCurPETNaviToS2001c04_Unk07_80010c6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

/* Store the current PET navi id into the S2001c04 block of the toolkit.
 * The toolkit pointer is passed in r10; GetCurPETNavi leaves r10 unchanged. */
void write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(Toolkit *toolkit) {
    u8 navi_id = call_GetCurPETNavi();
    S2001c04 *s2001c04 = toolkit->S2001c04_Ptr;
    s2001c04->CurPETNaviId = navi_id;
}

/* writeCurPETNaviToS2001c04_Unk07_80010c6(r10 = toolkit) -> no results */
Next writeCurPETNaviToS2001c04_Unk07_80010c6(void) {
    write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(G(Toolkit, R10));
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
 * r3 is left as the second stat read left it; C and V end up clear. */

NaviHp get_max_and_cur_hp(u32 which_navi) {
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
    SET_FLAGS_ADD(hp.max_hp, 0);    /* `mov r1, r6` is `adds r1, r6, #0` */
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

/* ── sub_800110A ── */
/* Remap one halfword's four nibbles through the 16-entry nibble table at
 * A_byte_8001144. Each nibble is replaced by its table entry and placed back
 * in the same nibble position. */
static u32 remap_halfword_nibbles(u32 table, u32 value) {
    u32 low = LD8(table + (value & 0xF));
    u32 second = LD8(table + ((value >> 4) & 0xF));
    u32 third = LD8(table + ((value >> 8) & 0xF));
    u32 high = LD8(table + ((value >> 12) & 0xF));
    return low | (second << 4) | (third << 8) | (high << 12);
}

/* Walk the halfwords of a buffer from the last one back to the first, remapping
 * each in place. byteLength is the buffer size in bytes, and the first halfword
 * processed is at byteLength - 2. */
static void remap_halfwords_backward(u32 base, u32 byteLength) {
    u32 table = A_byte_8001144;
    s32 offset = (s32)byteLength - 2;
    s32 previous;

    do {
        u32 addr = base + (u32)offset;
        ST16(addr, remap_halfword_nibbles(table, LD16(addr)));
        previous = offset;
        offset -= 2;
    } while (previous >= 2);
}

/* sub_800110A(r0 = buffer base, r1 = buffer length in bytes) */
Next sub_800110A(void) {
    remap_halfwords_backward(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sub_8001154 ── */
/* sub_8001154: push {r4-r7,lr} / pop {r4-r7,pc}. The routine saves r4-r7 and
 * restores them unchanged before returning, so there is no work to do here. */
static void return_keeping_saved_regs(void) {
}

/* sub_8001154(lr) -> r4-r7 unchanged, returns to caller */
Next sub_8001154(void) {
    return_keeping_saved_regs();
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
u32 set_jack_out_lock_state(u8 lock_state) {
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->JackOutLockState = lock_state;
    return (u32)(uintptr_t)game_state;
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

PolarVector polar_vector(u32 angleIndex, u32 scale) {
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

/* ── math_directionToVector ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: math_getPolarVector has no typed C interface yet */
static inline void call_math_getPolarVector_math_directionToVector(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(math_getPolarVector);
}

/* Converts a 1-based direction index into a polar vector. Direction 0 means
 * "no direction" and produces nothing. Otherwise the index is converted to a
 * 0-based angle in units of 64 and passed to math_getPolarVector, along with
 * the second argument forwarded unchanged. */
static void direction_to_vector(u32 direction, u32 forwarded_arg) {
    if (direction == 0)
        return;
    call_math_getPolarVector_math_directionToVector((direction - 1) << 6, forwarded_arg);
}

/* math_directionToVector(r0 = direction, r1 = forwarded arg) -> - */
Next math_directionToVector(void) {
    direction_to_vector(R0, R1);
    RETURN_TO_CALLER();
}

/* ── overworldObject_withinBoxCheck_signed_80011D6 ── */
/* Result of the box test: r0 gets 'inside', r2 gets the doubled size. */

/* Tests whether (x, y) falls within a box of width and height 2*size centred
 * on (box_x, box_y). Each offset is computed as (coord - box + size) and
 * compared as an unsigned value, so anything below the box wraps to a large
 * number and fails the test. */
BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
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

/* ── getPointInCircle ── */
/* Returns 1 if (x, y) lies inside the circle centred on (cx, cy) with the given
 * radius, else 0. The original squares the radius, squares each coordinate
 * offset, and tests the sign bit of (radius^2 - distance^2). */
static u32 point_in_circle(u32 x, u32 y, u32 cx, u32 cy, u32 radius) {
    u32 dx = x - cx;
    u32 dy = y - cy;
    u32 radius_sq = radius * radius;
    u32 dist_sq = dx * dx + dy * dy;
    u32 diff = radius_sq - dist_sq;

    /* Negative (sign bit set) means the point is outside the circle. */
    if (diff & 0x80000000u)
        return 0;
    return 1;
}

/* getPointInCircle(r0 = x, r1 = y, r2 = cx, r3 = cy, r4 = radius) -> r0 (1 inside, 0 outside) */
Next getPointInCircle(void) {
    R0 = point_in_circle(R0, R1, R2, R3, R4);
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

/* ── object_calcStepDeltas ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_SWI_Div_result_object_calcStepDeltas;
/* register form: generated wrapper: SWI_Div has no typed C interface yet */
static inline call_SWI_Div_result_object_calcStepDeltas call_SWI_Div_object_calcStepDeltas(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_Div);
    return (call_SWI_Div_result_object_calcStepDeltas){ R0, R1, R3 };
}

/* Per-frame movement steps for an object moving toward a target.
 * stepCount is the number of frames the move takes; stepX and stepY are the
 * per-frame deltas, in the same units as the original calculation. */
typedef struct {
    u32 stepCount;
    u32 stepX;
    u32 stepY;
} StepDeltas;

/* Computes the offset from the object's current position (first two words of
 * the object struct) to the target, then divides it by the step count. */
static StepDeltas calc_step_deltas(u32 obj, s32 targetX, s32 targetY,
                                   u32 speed, u32 frames) {
    u32 dx = (u32)targetX - LD32(obj);
    u32 dy = (u32)targetY - LD32(obj + 4);

    /* Frame count is speed * 2 / -frames, rounded up when the remainder
     * reaches half the divisor. */
    call_SWI_Div_result_object_calcStepDeltas d = call_SWI_Div_object_calcStepDeltas(speed << 1, 0u - frames);
    u32 stepCount = d.r0;
    u32 remainder = d.r1;
    u32 halfMagnitude = d.r3 >> 1;
    if ((s32)(remainder - halfMagnitude) >= 0)
        stepCount += 1;

    StepDeltas out;
    out.stepCount = stepCount;
    out.stepX = call_SWI_Div_object_calcStepDeltas(dx, stepCount).r0;
    out.stepY = call_SWI_Div_object_calcStepDeltas(dy, stepCount).r0;
    return out;
}

/* object_calcStepDeltas(r0 = object, r1 = target X, r2 = target Y,
 *                       r3 = speed, r4 = frames) -> no result registers used. */
Next object_calcStepDeltas(void) {
    (void)calc_step_deltas(R0, (s32)R1, (s32)R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── sub_80012C6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_calcAngle_800117C_result_sub_80012C6;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result_sub_80012C6 call_calcAngle_800117C_sub_80012C6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result_sub_80012C6){ R0 };
}

typedef struct { u32 r0, r1, r2, r3; } call_math_getPolarVector_result_sub_80012C6;
/* register form: generated wrapper: math_getPolarVector has no typed C interface yet */
static inline call_math_getPolarVector_result_sub_80012C6 call_math_getPolarVector_sub_80012C6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(math_getPolarVector);
    return (call_math_getPolarVector_result_sub_80012C6){ R0, R1, R2, R3 };
}

typedef struct { u32 r0; } call_SWI_Div_result_sub_80012C6;
/* register form: generated wrapper: SWI_Div has no typed C interface yet */
static inline call_SWI_Div_result_sub_80012C6 call_SWI_Div_sub_80012C6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_Div);
    return (call_SWI_Div_result_sub_80012C6){ R0 };
}

/* BIOS Sqrt (SWI 8): integer square root of r0. */
static u32 bios_sqrt_sub_80012C6(u32 value) { /* register form: a BIOS call (svc 8) (noted by the tool) */
    R0 = value;
    swi_call(8);
    return R0;
}

/* BIOS Div (SWI 6): signed numerator / denominator, quotient in r0. */
static u32 bios_div_sub_80012C6(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Turns toward the point (pos_x, pos_y) from the reference point stored at ref_pos,
 * then queues a polar step of length (distance / (2 * speed)) along that angle.
 * Only the calls are kept: the callers do not read the register results, and the
 * second divide is kept so its BIOS call (including divide-by-zero behavior) still happens. */
static void aim_step(u32 ref_pos, u32 pos_x, u32 pos_y, u32 scale_in, u32 speed) {
    u32 ref_x = LD32(ref_pos);
    u32 ref_y = LD32(ref_pos + 4);

    /* Offset from the reference point to the position, in 8.8 fixed point. */
    u32 dx = pos_x - ref_x;
    u32 dy = pos_y - ref_y;

    /* Direction of the offset. */
    u32 angle = call_calcAngle_800117C_sub_80012C6(dy, dx).r0;

    /* Whole-pixel distance from the offset. */
    u32 dx_px = (u32)((s32)dx >> 8);
    u32 dy_px = (u32)((s32)dy >> 8);
    u32 dist_px = bios_sqrt_sub_80012C6(dx_px * dx_px + dy_px * dy_px);

    /* Fixed-point distance divided by twice the speed. */
    u32 step = bios_div_sub_80012C6(dist_px << 8, speed << 1);

    call_math_getPolarVector_sub_80012C6(angle, step);

    /* Same divide the original performs; its result is not used by any caller. */
    call_SWI_Div_sub_80012C6(scale_in << 17, speed * speed);
}

/* sub_80012C6(r0 = ref_pos, r1 = pos_x, r2 = pos_y, r4 = scale_in, r6 = speed); r5, r8 preserved. */
Next sub_80012C6(void) {
    aim_step(R0, R1, R2, R4, R6);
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
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 flags_addr = (uintptr_t)battle_state + oBattleState_AlliancePermissionFlags;
    u32 flags = LD32(flags_addr);
    ST32(flags_addr, flags | bits);
}

/* battle_orStateFlags5c_8001382(r0 = bits); no outputs */
Next battle_orStateFlags5c_8001382(void) {
    or_alliance_permission_flags(R0);
    RETURN_TO_CALLER();
}

/* ── battle_clearAlliancePermissionFlags ── */
/* Clear the bits in `mask` from the battle state's alliance permission flags.
 * Reads the battle state through the toolkit; writes nothing to registers. */
static void clear_alliance_permission_flags(u32 mask) {
    u32 battleState = LD32(A_eToolkit + oToolkit_BattleStatePtr);
    u32 flags = LD32(battleState + oBattleState_AlliancePermissionFlags);
    ST32(battleState + oBattleState_AlliancePermissionFlags, flags & ~mask);
}

/* battle_clearAlliancePermissionFlags(r0 = mask) -> (none) */
Next battle_clearAlliancePermissionFlags(void) {
    clear_alliance_permission_flags(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getStateUnk5c_800139A ── */
/* Returns the alliance permission flags of the current battle state, found through the toolkit.
 * The argument is ignored (the toolkit is always A_eToolkit). It remains only because other
 * files still pass it; drop it once those callers are updated. */
u32 read_alliance_permission_flags(u32 unused_arg) {
    (void)unused_arg;
    BattleState *battle_state = eToolkit.BattleStatePtr;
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
    BattleState *battle_state = eToolkit.BattleStatePtr;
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
enum {
    WORD_BYTES = 4   /* the copy moves one 32-bit word per step; sizes count bytes */
};

/* Copy `size` bytes (a multiple of 4) of words from src to dst, one word at a time,
 * for a non-overlapping or forward-safe copy. Returns the count before the final decrement,
 * which is what the original's last SUBS compared against the word size. */
static u32 copy_words_forward(const u32 *src, u32 *dst, u32 size) {
    u32 before;
    do {
        *dst++ = *src++;
        before = size;
        size -= WORD_BYTES;
    } while ((s32)before > WORD_BYTES);   /* continue while more than one word was left */
    return before;
}

/* Copy words from the end backwards, for when dst is above src and the ranges overlap.
 * Returns the count before the final decrement, as above. */
static u32 copy_words_backward(const u32 *src, u32 *dst, u32 size) {
    u32 before;
    s32 last_word;

    size -= WORD_BYTES;
    last_word = (s32)size / WORD_BYTES;   /* signed: an empty size steps back one word */
    src += last_word;
    dst += last_word;
    do {
        *dst-- = *src--;
        before = size;
        size -= WORD_BYTES;
    } while ((s32)before >= WORD_BYTES);  /* continue while the old count held a word */
    return before;
}

/* Copy `size` bytes of words from src to dst, backwards if the destination is above the source.
 * Returns the count before the final decrement. */
u32 copy_words_copyWords_80014EC(const u32 *src, u32 *dst, u32 size, bool dst_above_src) {
    if (dst_above_src)
        return copy_words_backward(src, dst, size);
    return copy_words_forward(src, dst, size);
}

/* copyWords_80014EC(r0 = src, r1 = dst, r2 = size) -> r0..r7 unchanged, flags from the last size - 4 */
Next copyWords_80014EC(void) {
    u32 before = copy_words_copyWords_80014EC(G(u32, R0), G(u32, R1), R2, (s32)R0 < (s32)R1);
    SET_FLAGS_CMP(before, 4);
    RETURN_TO_CALLER();
}

/* ── SeedRNG ── */
/* Initial value the primary RNG seed is reset to. */
#define PRIMARY_RNG_INITIAL_SEED 0xA338244Fu

/* Seed the primary RNG with its fixed initial value.
 * Writes only the seed; no registers are returned. */
void seed_primary_rng(void) {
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


RngStep advance_rng_GetRNG(void) {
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
    RngStep step = advance_rng_GetRNG();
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


PositiveRngResult step_positive_rng(void) {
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

/* Advance the secondary RNG seed: shift left by one, add the old top bit back
 * in as the low bit, add one, then XOR with the constant. Stores the new seed. */
RngStepResult advance_secondary_rng_GetRNGSecondary(void) {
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

/* ── dead_rng_800157C ── */
/* Advance the RNG seed word at dword_20018E8 by one step:
 * rotate left by one, add 1, then xor with 0x873CA9E5. */
static void advance_rng_seed(void) {
    u32 seed = LD32(A_dword_20018E8);
    u32 shifted = (seed << 1) + (seed >> 31);   /* rotate left by one */
    ST32(A_dword_20018E8, (shifted + 1) ^ 0x873CA9E5);
}

/* dead_rng_800157C: 0800157C-080015B4 THUMB.
 * No inputs beyond lr, no outputs; r0-r3 are clobbered and r7 is preserved. */
Next dead_rng_800157C(void) {
    advance_rng_seed();
    RETURN_TO_CALLER();
}

/* ── bg_ClearTilesAndReloadGraphics_80015B4 ── */
/* BG tile ID area of VRAM, and the number of bytes cleared there. */
enum {
    BG_TILE_ID_VRAM_ADDR = 0x0600E000,
    BG_TILE_ID_CLEAR_BYTES = 0x2000,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850(void) {
    copy_init_data_blocks();
}

/* Clear the BG tile ID area of VRAM, then reload the graphics that depend on it. */
void clear_bg_tiles_and_reload_graphics(void) {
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
u32 apply_overlay_palette(u32 entry_index) {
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
void map_lookupMapIdByGroupAndNumber(u32 map_group, u32 map_number) {
    const u32 *table;
    u32 index;
    u32 group_row;
    u32 map_id;

    if ((s32)map_group >= (s32)INTERNET_MAP_GROUP_START) {
        table = off_8033878;
        index = map_group - INTERNET_MAP_GROUP_START;
    } else {
        table = off_803385C;
        index = map_group;
    }

    /* Each table entry is a pointer to that group's array of map IDs. */
    group_row = table[index];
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
static u32 render_display_registers(Toolkit *tk) {
    /* RenderInfo holds the cached DISPCNT, BG0CTL, mosaic, etc. */
    RenderInfo *ri = tk->RenderInfoPtr;

    /* Mosaic size (halfword at RenderInfo+2) -> MOSAIC register */
    REG_MOSAIC = ri->MosaicSize;

    /* BG0 control block: 0x38 bytes starting at RenderInfo+4 */
    call_copy_words((uintptr_t)ri + 4, A_BG0Control, 0x38);

    /* Window0 horizontal dimensions: 12 halfwords from toolkit's window table */
    call_copy_halfwords((uintptr_t)tk->Unk200f3a0_Ptr,
                        A_Window0HorizontalDimensions, 0xc);

    /* Color-special-effects selection: word + halfword fade coefficient */
    S2009740 *fx = tk->Unk2009740_Ptr;
    ST32(A_ColorSpecialEffectsSelection,     LD32(fx));
    REG_BLDY = LD16((uintptr_t)fx + 4);

    /* DISPCNT low halfword from the render-info header */
    REG_DISPCNT = ri->LCDControl;

    return (uintptr_t)ri;
}

/* render_flushDisplayRegisters_800172C(r10 = Toolkit) -> v from (render_info + 4) */
Next render_flushDisplayRegisters_800172C(void) {
    u32 ri = render_display_registers(G(Toolkit, R10));
    SET_FLAGS_ADD(ri, 4);
    RETURN_TO_CALLER();
}

/* ── SetRenderInfoLCDControl ── */
/* SetRenderInfoLCDControl: stores the LCD control value into the render info
 * block that the toolkit points to. Returns that render info pointer. */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = lcd_control;
    return (uintptr_t)render_info;
}

/* SetRenderInfoLCDControl(r0 = LCD control) -> r1 = render info */
Next SetRenderInfoLCDControl(void) {
    R1 = set_render_info_lcd_control_SetRenderInfoLCDControl((u16)R0);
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

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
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

    RenderInfo *render_info = eToolkit.RenderInfoPtr;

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
void clear_render_mosaic_size(Toolkit *toolkit) {
    RenderInfo *render_info = toolkit->RenderInfoPtr;
    render_info->MosaicSize = 0;
}

/* renderInfo_80017A0(r10 = toolkit) -> () */
Next renderInfo_80017A0(void) {
    clear_render_mosaic_size(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── zeroFillVRAM ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_zeroFillVRAM(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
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

void zero_fill_vram_zeroFillVRAM(void) {
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_0, VRAM_REGION_0_UNITS);
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_1, VRAM_REGION_1_UNITS);
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_2, VRAM_REGION_2_UNITS);
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_3, VRAM_REGION_3_UNITS);
}

/* zeroFillVRAM: () -> (); r2/r3 are left as the last ZeroFillByEightWords call returned them. */
Next zeroFillVRAM(void) {
    zero_fill_vram_zeroFillVRAM();
    RETURN_TO_CALLER();
}

/* ── ZeroFill_byte_3001960 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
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

void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_main_zeroFill_80017EC(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Zero two halfwords of the work palette buffer, then two halfwords at palette RAM
 * (0x05000000, the backdrop color). Each ZeroFillByHalfword call takes (address, count). */
void zero_fill_palette_buffers(void) {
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
u32 zero_fill_toolkit_buffer(Toolkit *toolkit) {
    S2009740 *buffer = toolkit->Unk2009740_Ptr;
    call_ZeroFillByWord_zeroFill_e2009740((uintptr_t)buffer, 8);
    return (u32)(uintptr_t)toolkit;
}

/* zeroFill_e2009740(r10 = toolkit) -> returns to lr; r2 = toolkit */
Next zeroFill_e2009740(void) {
    R2 = zero_fill_toolkit_buffer(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── zeroFill_e200F3A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord_zeroFill_e200F3A0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R2, R3 };
}

/* Zero the 12-byte block whose pointer is stored in the toolkit's
 * Unk200f3a0 slot. The caller passes the toolkit pointer in r10. */
void zero_fill_unk200f3a0_block(Toolkit *toolkit) {
    S200F3A0 *block = toolkit->Unk200f3a0_Ptr;
    call_ZeroFillByWord_zeroFill_e200F3A0((uintptr_t)block, 0xC);
}

/* zeroFill_e200F3A0(r10 = toolkit) -> r2 = toolkit (ZeroFillByWord keeps it). */
Next zeroFill_e200F3A0(void) {
    zero_fill_unk200f3a0_block(G(Toolkit, R10));
    R2 = R10;
    RETURN_TO_CALLER();
}

/* ── ZeroFillGFX30025c0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_ZeroFillGFX30025c0(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* Clear the BG tile ID block table of the toolkit with 0x2000 words of zeros.
 * Takes the toolkit pointer (the original's r10). */
void zero_fill_bg_tile_id_blocks(Toolkit *toolkit) {
    u32 blocks = toolkit->iBGTileIdBlocks_Ptr;
    call_ZeroFillByEightWords_ZeroFillGFX30025c0(blocks, 0x2000);
}

/* ZeroFillGFX30025c0: r10 = toolkit -> clears the BG tile ID blocks.
 * The callee leaves r1-r3 as they are, so nothing is written here. */
Next ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks(G(Toolkit, R10));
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
CopyTilesResult copy_background_tiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width, u32 height);

/* CopyBackgroundTiles(j, i, which_tile_block_32x32, tile_ids, j_size, i_size): copies a block of background tiles
 * (iCopyBackgroundTiles, in IWRAM in the original). r6 and r7 come back as they went in. */
Next CopyBackgroundTiles(void) {
    CopyTilesResult copy = copy_background_tiles(R0, R1, R2, R3, R4, R5);
    R1 = copy.row;
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    R4 = copy.end_col;
    R5 = copy.end_row;
    SET_FLAGS_CMP(copy.row, copy.end_row);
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
 * bottom row sits one row stride below it. Tile numbers count up from
 * tile | palette << 12 and wrap at 16 bits. The column counter is not reset
 * between row passes (as in the original), so after the first row each extra
 * pass writes only one group. The row loop repeats while the pre-decrement
 * row count is < 1 (signed), so a zero or negative count keeps writing. */
static void fill_oam_tile_stripes(u16 *dest, u32 tile, u32 palette, u32 pairs, u32 rows) {
    /* Each column is a 2x2 block of consecutive tiles: a pair on top, a pair below. */
    enum {
        TOP_LEFT,
        TOP_RIGHT,
        BOTTOM_LEFT,
        BOTTOM_RIGHT,
        TILES_PER_COLUMN,
        HALFWORDS_PER_COLUMN = 2,
        BYTES_PER_COLUMN = 4
    };
    u16 value = tile | (palette << 12);
    s32 stride = pairs << 2;          /* byte offset from top row to bottom row */
    u32 covered = 0;                  /* bytes written so far; not reset between row passes */
    bool more_rows;

    do {
        do {
            u16 *bottom = dest + (stride >> 1);   /* byte stride as a halfword count */

            dest[0] = value + TOP_LEFT;
            dest[1] = value + TOP_RIGHT;
            bottom[0] = value + BOTTOM_LEFT;
            bottom[1] = value + BOTTOM_RIGHT;
            value += TILES_PER_COLUMN;
            dest += HALFWORDS_PER_COLUMN;
            covered += BYTES_PER_COLUMN;
        } while ((s32)covered < stride);

        more_rows = ((s32)rows < 1);
        rows -= 1;
    } while (more_rows);
}

/* fillOamTileStripes_8001930(r0 = tile, r1 = palette, r2 = pairs, r3 = rows, r4 = dest).
 * The original restores r4 (and r5-r7) from the stack before returning, so r4 is
 * unchanged on return and is not written back. */
Next fillOamTileStripes_8001930(void) {
    fill_oam_tile_stripes(G(u16, R4), R0, R1, R2, R3);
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
/* Per-frame steps of the BG1 diagonal scroll: the X counter moves by
 * BG1_DIAGONAL_X_STEP and the Y counter by BG1_DIAGONAL_Y_STEP. */
enum {
    BG1_DIAGONAL_X_STEP = 8,
    BG1_DIAGONAL_Y_STEP = 4,
};

/* Step the BG1 diagonal scroll: X offset and Y scroll each move by one step
 * per frame, and both shared counters are stored back to the counter block.
 * Pixel offsets are the counters divided by 16. The toolkit is always the
 * global eToolkit. */
static void bg1_diagonal_3to2_scroll_step(void) {

    u32 x_counter = eBGScrollCBCounters.Counter0 - BG1_DIAGONAL_X_STEP;
    eBGScrollCBCounters.Counter0 = x_counter;

    u32 y_counter = eBGScrollCBCounters.Counter1 - BG1_DIAGONAL_Y_STEP;
    eBGScrollCBCounters.Counter1 = y_counter;

    /* Push the new scroll offsets into the render info block. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->BGScrollXOffset = x_counter >> 4;
    render_info->BGScrollY = y_counter >> 4;
}

/* BGScrollCB_BG1Diagonal3to2Scroll: no inputs or outputs. */
Next BGScrollCB_BG1Diagonal3to2Scroll(void) {
    bg1_diagonal_3to2_scroll_step();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3Diagonal3to2Scroll ── */
/* Per-frame step of the BG3 diagonal scroll counters, in subpixels:
 * counter 0 drives the BG2 X scroll and counter 1 drives the BG3 Y scroll. */
enum {
    BG3_DIAG_COUNTER0_STEP = 8,
    BG3_DIAG_COUNTER1_STEP = 4,
};

/* Advance the BG3 diagonal scroll counters by one step: counter 0 moves 8 units
 * per frame (BG2 X) and counter 1 moves 4 units (BG3 Y). Both scroll values are
 * the counters divided by 16 and written to the render info block. */
static void scroll_bg3_diagonal_3to2(void) {

    u32 scroll_x = eBGScrollCBCounters.Counter0 - BG3_DIAG_COUNTER0_STEP;
    eBGScrollCBCounters.Counter0 = scroll_x;

    u32 scroll_y = eBGScrollCBCounters.Counter1 - BG3_DIAG_COUNTER1_STEP;
    eBGScrollCBCounters.Counter1 = scroll_y;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->BG2ScrollX = scroll_x >> 4;
    render_info->BG3ScrollY = scroll_y >> 4;
}

/* BGScrollCB_BG3Diagonal3to2Scroll: works on the toolkit at A_eToolkit, no outputs */
Next BGScrollCB_BG3Diagonal3to2Scroll(void) {
    scroll_bg3_diagonal_3to2();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1UpScroll ── */
enum { BG1_UP_SCROLL_STEP = 4 };

/* Scroll BG1 upward by a quarter pixel per update. */
static void scroll_bg1_up(void) {
    u32 counter = (eBGScrollCBCounters.Counter0 -= BG1_UP_SCROLL_STEP);
    eToolkit.RenderInfoPtr->BGScrollY = counter >> 4;
}

Next BGScrollCB_BG1UpScroll(void) {
    scroll_bg1_up();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3UpScroll ── */
enum { BG3_UP_SCROLL_STEP = 4 };

/* Advance the BG3 scroll counter and apply the vertical scroll offset. */
static void scroll_bg3_up(void) {
    u32 counter = eBGScrollCBCounters.Counter0 - BG3_UP_SCROLL_STEP;
    eBGScrollCBCounters.Counter0 = counter;
    eToolkit.RenderInfoPtr->BG3ScrollY = counter >> 4;
}

/* BGScrollCB_BG3UpScroll(r10 = toolkit) -> no register outputs */
Next BGScrollCB_BG3UpScroll(void) {
    scroll_bg3_up();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1DownScroll ── */
enum {
    BG1_SCROLL_STEP = 4,
    BG1_SCROLL_FRACTION_BITS = 4
};

/* Scroll BG1 down one pixel every four calls. */
static void scroll_bg1_down(void) {
    u32 counter = (eBGScrollCBCounters.Counter0 += BG1_SCROLL_STEP);
    eToolkit.RenderInfoPtr->BGScrollY = counter >> BG1_SCROLL_FRACTION_BITS;
}

Next BGScrollCB_BG1DownScroll(void) {
    scroll_bg1_down();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3DownScroll ── */
enum { BG3_SCROLL_STEP = 4 };

/* Scroll BG3 downward one pixel every four frames. */
static void scroll_bg3_down(void) {
    u32 counter = (eBGScrollCBCounters.Counter0 += BG3_SCROLL_STEP);
    eToolkit.RenderInfoPtr->BG3ScrollY = counter >> 4;
}

Next BGScrollCB_BG3DownScroll(void) {
    scroll_bg3_down();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1SlowRightScroll ── */
/* Scroll BG1 to the right by one pixel every 16 frames. */
static void scroll_bg1_slow_right(void) {
    u32 frame_count = ++eBGScrollCBCounters.Counter0;
    eToolkit.RenderInfoPtr->BGScrollXOffset = frame_count >> 4;
}

Next BGScrollCB_BG1SlowRightScroll(void) {
    scroll_bg1_slow_right();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3SlowRightScroll ── */
/* Scroll BG2 to the right by one pixel every 16 frames. */
static void scroll_background_slowly_right(void) {
    u32 counter = ++eBGScrollCBCounters.Counter0;
    eToolkit.RenderInfoPtr->BG2ScrollX = counter >> 4;
}

Next BGScrollCB_BG3SlowRightScroll(void) {
    scroll_background_slowly_right();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1FastLeftScroll ── */
enum {
    BG1_FAST_LEFT_SCROLL_STEP = 8
};

/* Scroll BG1 left by half a pixel per frame. */
static void scroll_bg1_fast_left(void) {
    u32 counter = eBGScrollCBCounters.Counter0 -= BG1_FAST_LEFT_SCROLL_STEP;
    eToolkit.RenderInfoPtr->BGScrollXOffset = counter >> 4;
}

Next BGScrollCB_BG1FastLeftScroll(void) {
    scroll_bg1_fast_left();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3FastLeftScroll ── */
enum { BG3_FAST_LEFT_SCROLL_STEP = 8 };

/* Scroll left by half a pixel each frame. */
static void bg3_fast_left_scroll(void) {
    u32 counter = eBGScrollCBCounters.Counter0;
    counter -= BG3_FAST_LEFT_SCROLL_STEP;
    eBGScrollCBCounters.Counter0 = counter;

    eToolkit.RenderInfoPtr->BG2ScrollX = counter >> 4;
}

Next BGScrollCB_BG3FastLeftScroll(void) {
    bg3_fast_left_scroll();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1AccelToVeryFastDownScroll ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_getStateUnk5c_800139A has no typed C interface yet */
static inline u32 call_battle_getStateUnk5c_800139A(void) {
    GUEST_CALL(battle_getStateUnk5c_800139A);
    return R0;
}

/* BG1 accelerating scroll: while battle state bit 0x10 is set, the per-frame scroll
 * step (16.16 fixed point) drops by 1.0 px per frame, clamped at -4.0 px.
 * The step is subtracted from BG1's vertical scroll, so the background moves down faster. */
#define BG_SCROLL_ACCEL_STEP  (1 << 10)     /* 1/64 px added per frame */
#define BG_SCROLL_MAX_STEP    (-(4 << 16))  /* -4.0 px, the fastest allowed step */
#define BATTLE_STATE_BIT_SCROLL 0x10

static void bg1_accel_to_very_fast_down_scroll(void) {
    /* Only accelerate while the battle state has the scroll bit set. */
    if ((call_battle_getStateUnk5c_800139A() & BATTLE_STATE_BIT_SCROLL) == 0)
        return;

    /* Step the counter toward the fast-scroll limit. */
    s32 step = (s32)LD32(A_eBGScrollCBCounters + oBGScrollCBCounters_Counter0);
    step = (s32)((u32)step - BG_SCROLL_ACCEL_STEP);
    if (step < BG_SCROLL_MAX_STEP)
        step = BG_SCROLL_MAX_STEP;
    ST32(A_eBGScrollCBCounters + oBGScrollCBCounters_Counter0, (u32)step);

    /* Apply the integer part of the step to BG1's vertical scroll (16-bit wrap). */
    s32 pixels = step >> 16;
    u32 renderInfo = LD32(A_eToolkit + oToolkit_RenderInfoPtr);
    u16 scrollY = LD16(renderInfo + oRenderInfo_BGScrollY);
    ST16(renderInfo + oRenderInfo_BGScrollY, (u16)(scrollY - pixels));
}

Next BGScrollCB_BG1AccelToVeryFastDownScroll(void) {
    bg1_accel_to_very_fast_down_scroll();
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
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_zeroFill_e20094C0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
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

/* ── sub_8001B0C ── */
/* Table lookup: returns the word-sized entry at `index` in the table at off_8001AB8. */
static u32 lookup_table_entry(u32 index) {
    return LD32(A_off_8001AB8 + (index << 2));
}

/* sub_8001B0C(r0 = index) -> r0 = table[index] */
Next sub_8001B0C(void) {
    R0 = lookup_table_entry(R0);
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
    u32 handler = off_8001C24[command_byte / sizeof(*off_8001C24)];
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
/* register form: generated wrapper: Terminate_ePalette20097a0_Transform has no typed C interface yet */
static inline call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim call_Terminate_ePalette20097a0_Transform(u32 r0) {
    R0 = r0;
    GUEST_CALL(Terminate_ePalette20097a0_Transform);
    return (call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim){ R1, R2 };
}

/* Clear the animation state's active byte, then hand the original index to the
 * palette-terminate routine, which returns its results in r1/r2. */
call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anim(u32 anim_index) {
    u8 *state = &eGFXAnimStates[anim_index * sizeof(GFXAnimState)];
    *state = 0;
    return call_Terminate_ePalette20097a0_Transform(anim_index);
}

/* TerminateGFXAnim(r0 = anim index, lr = return address) -> r1 r2; r4-r7 preserved */
Next TerminateGFXAnim(void) {
    call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim res = terminate_gfx_anim(R0);
    R1 = res.r1;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── IsGFXAnimActive ── */
/* Read the state byte of GFX animation slot `anim_index`: eGFXAnimStates[anim_index].
 * IsGFXAnimActive returns this byte and sets the flags from it (TST r0, r0). */
static u32 read_gfx_anim_state(u32 anim_index) {
    u8 *state_addr = &eGFXAnimStates[anim_index * sizeof(GFXAnimState)];
    return *state_addr;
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
    /* signed test: a timer already at 0 goes to -1 and also counts as run out */
    s32 timer = (s32)state->Timer - 1;
    state->Timer = timer;
    if (timer > 0)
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
    u32 handler = off_8001C24[command / sizeof(*off_8001C24)];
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
static struct gfx_anim_result render_anim_tile_sheet(u32 anim_data, GFXAnimState *state,
                                                     u32 entry_r4, u32 entry_r7) {
    /* u16 tile descriptors of the frame to draw */
    u32 entry_list = LD32(anim_data);

    /* EWRAM scratch buffer selected by the state's Param3 slot index */
    u32 slot = state->Param3;
    u32 scratch = off_8001AB8[slot];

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

        call_tile_handler(off_8001CEC[type_x4 / sizeof(*off_8001CEC)], byte_off, type_x4,
                          tile_off, tile_base + tile_off, scratch,
                          entry_list, (u32)(uintptr_t)state);

        scratch += 0x20;    /* one tile (32 bytes) of scratch per entry */
        byte_off += 2;
    } while ((s32)byte_off < (s32)list_bytes);

    /* Queue the copy of the finished scratch sheet. The original re-reads the
     * slot index here, so a handler may have updated the state in the meantime. */
    u32 copy_src = off_8001AB8[state->Param3];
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
    struct gfx_anim_result res = render_anim_tile_sheet(R0, G(GFXAnimState, R7), R4, R7);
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
static u32 frame_buffer_slot(GFXAnimState *state) {
    u32 slot_index = state->Param3;
    return off_8001AB8[slot_index];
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
static void build_gfx_anim_frame(u32 anim_data, GFXAnimState *state) {
    u32 list = LD32(anim_data);
    u32 src_base = state->Param0;
    u32 dest = frame_buffer_slot(state);
    u32 list_offset = 0;

    /* The loop body always runs at least once. The limit is re-read each pass,
     * as the original does. */
    do {
        u32 entry = LD16(list + list_offset);
        u32 table_offset = (entry >> 10) << 2;
        u32 src_offset = (entry & 0x3FF) << 6;
        u32 handler = off_8001D54[table_offset / sizeof(*off_8001D54)];

        call_frame_handler(handler, list_offset, table_offset,
                           src_offset, src_base + src_offset, dest, list);
        dest += 0x40;
        list_offset += 2;
    } while ((s32)list_offset < (s32)((u32)state->Param2 << 1));

    /* Queue the built frame: source is the buffer slot (read again, as the original does),
     * dest is Param1, size is Param2 * 64. The wrapper leaves the N/Z/C/V flags of the
     * transfer in place, so the adapter sets no flags itself. */
    call_QueueEightWordAlignedGFXTransfer_buildGFXAnimFrame_8001CFC(
        frame_buffer_slot(state),
        state->Param1,
        (u32)state->Param2 << 6);
}

/* Thin adapter. The original restores r4, r7 and lr on return (pop {r4,r7,pc}),
 * so save them before the call and put them back after. */
Next buildGFXAnimFrame_8001CFC(void) {
    u32 entry_r4 = R4;
    u32 entry_r7 = R7;
    u32 entry_lr = LR;
    build_gfx_anim_frame(R0, G(GFXAnimState, entry_r7));
    R4 = entry_r4;
    R7 = entry_r7;
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── gfx_copy32ByteBlock_8001D64 ── */
enum {
    WORDS_PER_BLOCK = 8 /* one 0x20-byte graphics block */
};

/* Copy one 32-byte graphics block from src to dst, one word at a time.
 * Each word is read before it is written, as in the original, so overlapping
 * blocks behave the same. */
static void copy_words_8(const u32 *src, u32 *dst) {
    for (u32 i = 0; i < WORDS_PER_BLOCK; i++) {
        dst[i] = src[i];
    }
}

/* gfx_copy32ByteBlock_8001D64(r4 = src, r5 = dst); returns via lr */
Next gfx_copy32ByteBlock_8001D64(void) {
    copy_words_8(G(u32, R4), G(u32, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8001EAE ── */
/* Copy the eight words at src into dst in reverse order: dst[7] = src[0], ..., dst[0] = src[7].
 * Each word is loaded and then stored in turn, so overlapping buffers behave as in the original.
 * Returns the last value loaded (src[7]), which the original leaves in r0. */
static u32 copy_words_reversed(u32 src, u32 dst) {
    u32 value = 0;
    for (u32 i = 0; i < 8; i++) {
        value = LD32(src + i * 4);
        ST32(dst + 0x1C - i * 4, value);
    }
    return value;
}

/* sub_8001EAE(r4 = src, r5 = dst) -> r0 */
Next sub_8001EAE(void) {
    R0 = copy_words_reversed(R4, R5);
    RETURN_TO_CALLER();
}

/* ── sub_8001ED0 ── */
#define TILE_ROWS        8
#define HIGH_BYTES_MASK  0xFF00FF00u
#define HIGH_PIXELS_MASK 0xF0F0F0F0u

/* What the original leaves behind in registers after the last row. */
typedef struct {
    u32 lastRow;        /* last mirrored row written */
    u32 lastHighPixels; /* its odd-pixel half, before shifting into place */
    u32 lastLowPixels;  /* its even-pixel half, after shifting into place */
} RotateTileResult;

/* Copy a 4bpp 8x8 tile rotated by 180 degrees: rows go in bottom-to-top order
 * and the eight pixels of each row are mirrored. */
static RotateTileResult rotate_tile_180(u32 src, u32 dest) {
    RotateTileResult result;
    u32 i;

    for (i = 0; i < TILE_ROWS; i++) {
        u32 row = LD32(src + i * 4);

        /* reverse the four bytes: swap within halfwords, then swap halfwords */
        row = ((row & HIGH_BYTES_MASK) >> 8) | ((row & (HIGH_BYTES_MASK >> 8)) << 8);
        row = (row >> 16) | (row << 16);

        /* swap the two pixels inside each byte */
        result.lastHighPixels = row & HIGH_PIXELS_MASK;
        result.lastLowPixels = (row & (HIGH_PIXELS_MASK >> 4)) << 4;
        result.lastRow = (result.lastHighPixels >> 4) | result.lastLowPixels;

        ST32(dest + (TILE_ROWS - 1 - i) * 4, result.lastRow);
    }
    return result;
}

/* sub_8001ED0(r4 = source tile, r5 = destination tile) -> r0, r2, r3, r8, r9, nz, c */
/* register form: C must be cleared while V stays untouched, and SET_FLAGS_CMP and
 * SET_FLAGS_ADD both overwrite V, so C is written on its own. */
Next sub_8001ED0(void) {
    RotateTileResult result = rotate_tile_180(R4, R5);
    R2 = result.lastHighPixels;
    R3 = result.lastLowPixels;
    R8 = HIGH_BYTES_MASK;
    R9 = HIGH_PIXELS_MASK;
    cpu.c = 0; /* the last left shift only ever pushes out a masked-off (zero) bit */
    SET_FLAGS_NZ(R0 = result.lastRow);
    RETURN_TO_CALLER();
}

/* ── copyStruct_64bytes_8002000 ── */
enum { COPY_WORD_COUNT = 16 };          /* a 64-byte structure, in words */

/* Copy one 64-byte (16-word) structure from src to dst, word by word.
 * Returns the last word of the source, re-read after the copy. */
static u32 copy_64_bytes(u32 *dst, const u32 *src) {
    for (u32 word = 0; word < COPY_WORD_COUNT; word++) {
        dst[word] = src[word];
    }
    return src[COPY_WORD_COUNT - 1];    /* last word, re-read after the copy */
}

Next copyStruct_64bytes_8002000(void) {
    R0 = copy_64_bytes(G(u32, R5), G(u32, R4));
    RETURN_TO_CALLER();
}

/* ── sub_8002042 ── */
/* Swap the four bytes of one 32-bit word. The original's and/shift/orr/ror
 * sequence on each word amounts to this full byte reversal. */
static u32 byte_reverse32(u32 w) {
    return (w >> 24) | ((w >> 8) & 0x0000FF00u) |
           ((w << 8) & 0x00FF0000u) | (w << 24);
}

/* Result of the block copy: the last swapped word (left in r0), plus the two
 * operands the adapter passes to SET_FLAGS_ADD. The original's final ROR by 16
 * sets N and Z from the result and C to bit 31 of the result.
 * Limitation: SET_FLAGS_ADD also sets V, which the original leaves unchanged,
 * and it cannot produce C = 1 with Z = 0 for a result of 0xFFFFFFFF. */
typedef struct {
    u32 last;
    u32 flag_a;
    u32 flag_b;
} ByteSwapResult;

/* Copy 16 words from src to dst, byte-reversing each one. Words are loaded and
 * stored in the same order as the original. */
static ByteSwapResult byte_reverse_block(u32 src, u32 dst) {
    ByteSwapResult out = {0, 0, 0};
    for (u32 i = 0; i < 16; i++) {
        out.last = byte_reverse32(LD32(src + 4 * i));
        ST32(dst + 4 * i, out.last);
    }
    /* Operands whose sum is the result and whose carry-out equals bit 31. */
    if (out.last & 0x80000000u) {
        out.flag_a = 0xFFFFFFFFu;
        out.flag_b = out.last + 1u;
    } else {
        out.flag_a = out.last;
        out.flag_b = 0;
    }
    return out;
}

/* sub_8002042(r4 = src, r5 = dst) -> r0 = last swapped word,
 * r1 = 0x10, r2 = 0xFF00FF00, r3 = 0x00FF00FF. */
Next sub_8002042(void) {
    ByteSwapResult result = byte_reverse_block(R4, R5);
    R0 = result.last;
    R1 = 0x10;
    R2 = 0xFF00FF00u;
    R3 = 0x00FF00FFu;
    SET_FLAGS_ADD(result.flag_a, result.flag_b);
    RETURN_TO_CALLER();
}

/* ── sub_800218C ── */
/* Copies a 16-word block from src to dst, reversing each 8-word half:
 * dst[7-i] = src[i] and dst[15-i] = src[8+i] for i in 0..7.
 * Returns the last word loaded (the original leaves it in r0). */
static u32 copy_reversed_halves(u32 src, u32 dst) {
    u32 last = 0;
    for (u32 half = 0; half < 2; half++) {
        for (u32 i = 0; i < 8; i++) {
            u32 srcOffset = (half * 8 + i) * 4;
            u32 dstOffset = (half * 8 + (7 - i)) * 4;
            last = LD32(src + srcOffset);
            ST32(dst + dstOffset, last);
        }
    }
    return last;
}

/* sub_800218C(r4 = src, r5 = dst) -> r0 */
Next sub_800218C(void) {
    R0 = copy_reversed_halves(R4, R5);
    RETURN_TO_CALLER();
}

/* ── sub_80021CE ── */
/* Swap the two 16-bit halves of a word (what the original's ror #16 does). */
static u32 swap_half_words(u32 value) {
    return (value >> 16) | (value << 16);
}

/* Shift the bytes of one word: the bits selected by mask_a move down 8 bits,
 * the bits selected by mask_b move up 8 bits, then the halves are swapped. */
static u32 blend_bytes(u32 word, u32 mask_a, u32 mask_b) {
    u32 shifted_down = (word & mask_a) >> 8;
    u32 shifted_up = (word & mask_b) << 8;
    return swap_half_words(shifted_down | shifted_up);
}

/* What the adapter needs: the converted value (r0) and the operands for a flag setter.
 * The original's final "ror r0, #16" sets N and Z from the result and C = bit 31 of it.
 * N = C, so C is bit 31 of the result. SET_FLAGS_ADD(flag_a, flag_b) gives the sum
 * result and carry = bit 31 of result, as long as result != 0xFFFFFFFF. */
typedef struct {
    u32 result;
    u32 flag_a;
    u32 flag_b;
} BlendBlockResult;

/* Convert the 16 words at src and store them into the block at dst.
 * Source word i goes to dst offset (0x1C - 4*i) mod 0x40, i.e. 0x1C down to 0,
 * then 0x3C down to 0x20. Returns the last converted value and the flag operands. */
static BlendBlockResult convert_and_store_block(u32 mask_a, u32 mask_b, u32 src, u32 dst) {
    u32 result = 0;
    for (u32 i = 0; i < 16; i++) {
        u32 word = LD32(src + 4 * i);
        result = blend_bytes(word, mask_a, mask_b);
        ST32(dst + ((0x1C - 4 * i) & 0x3F), result);
    }

    BlendBlockResult out;
    out.result = result;
    if (result & 0x80000000u) {
        /* Bit 31 set: carry out of (0xFFFFFFFF + (result + 1)) is 1 and the sum is result. */
        out.flag_a = 0xFFFFFFFFu;
        out.flag_b = result + 1;
    } else {
        /* Bit 31 clear: no carry; the sum is result itself. */
        out.flag_a = result;
        out.flag_b = 0;
    }
    return out;
}

/* sub_80021CE(r2 = mask_a, r3 = mask_b, r4 = src, r5 = dst) -> r0, r1; flags N, Z, C.
 * r1 ends as the rotate amount 0x10. Known gaps: the flag setter also writes V
 * (the original keeps the input V), and result 0xFFFFFFFF gets C = 0 instead of 1.
 * An exact port needs a flag macro that sets only N, Z and C. */
Next sub_80021CE(void) {
    BlendBlockResult blend = convert_and_store_block(R2, R3, R4, R5);
    R0 = blend.result;
    R1 = 0x10;
    SET_FLAGS_ADD(blend.flag_a, blend.flag_b);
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

/* ── sprite_playFrameSound ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_playFrameSound: plays the sound attached to the current animation frame.
 * ParamNext (offset 0) holds a sound id; a negative value means this frame has no sound.
 * The original leaves r0 holding the loaded value on both paths, and its flags come from
 * "cmp r0, #0" when there is no sound, or from PlaySoundEffect when there is one. */

typedef struct {
    u32 sound_id;   /* value left in r0 */
    u32 cmp_a;      /* operands of a CMP that reproduces the N Z C V flags */
    u32 cmp_b;
} frame_sound_result;

typedef struct {
    u32 a;
    u32 b;
} cmp_operands;

/* Returns operands a, b such that CMP a, b (SUBS a - b) sets the given flags.
 * Only flag combinations a real SUBS can produce are needed. */
static cmp_operands cmp_operands_for_flags(bool n, bool z, bool c, bool v) {
    cmp_operands ops;

    if (z) {                        /* equal: N=0, C=1, V=0 */
        ops.a = 1; ops.b = 1;
    } else if (v) {                 /* signed overflow */
        if (n) {
            ops.a = 0x7FFFFFFFu; ops.b = 0xFFFFFFFFu;   /* N=1, C=0, V=1 */
        } else {
            ops.a = 0x80000000u; ops.b = 1u;            /* N=0, C=1, V=1 */
        }
    } else if (n && c) {
        ops.a = 0x80000001u; ops.b = 0u;                /* N=1, C=1 */
    } else if (n) {
        ops.a = 0u; ops.b = 1u;                         /* N=1, C=0 */
    } else if (c) {
        ops.a = 2u; ops.b = 1u;                         /* N=0, C=1 */
    } else {
        ops.a = 0u; ops.b = 0x80000001u;                /* N=0, C=0 */
    }
    return ops;
}

static frame_sound_result play_frame_sound(u32 param_next_addr, u32 r2) {
    s32 sound_id = (s32)LD32(param_next_addr);
    frame_sound_result out;

    out.sound_id = (u32)sound_id;

    if (sound_id < 0) {
        /* No sound this frame: flags are those of "cmp sound_id, #0". */
        out.cmp_a = (u32)sound_id;
        out.cmp_b = 0;
        return out;
    }

    /* Sound path: the flags are the ones PlaySoundEffect leaves behind. */
    call_PlaySoundEffect_result snd = call_PlaySoundEffect((u32)sound_id, r2);
    cmp_operands ops = cmp_operands_for_flags(snd.n, snd.z, snd.c, snd.v);
    out.cmp_a = ops.a;
    out.cmp_b = ops.b;
    return out;
}

/* sprite_playFrameSound: 0800232A-08002338 THUMB
 * inputs: r0 (pointer to ParamNext), r2
 * outputs: r0 (sound id), nz c v */
Next sprite_playFrameSound(void) {
    frame_sound_result res = play_frame_sound(R0, R2);
    R0 = res.sound_id;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── sprite_setOrClearEventFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_SetEventFlag_result;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result call_SetEventFlag_sprite_setOrClearEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_ClearEventFlag_result;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result call_ClearEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sets or clears the event flag named by the 32-bit entry word at flagWordAddr.
 * A negative word means clear: the sign bit is dropped and the low 31 bits name the flag.
 * Otherwise the word itself names the flag to set. The flag call leaves r0, r1, r3 and the flags as it returns them. */
static void apply_sprite_event_flag(u32 flagWordAddr) {
    s32 entryWord = (s32)LD32(flagWordAddr);
    if (entryWord >= 0) {
        call_SetEventFlag_sprite_setOrClearEventFlag((u32)entryWord);
    } else {
        call_ClearEventFlag(((u32)entryWord << 1) >> 1);
    }
}

/* sprite_setOrClearEventFlag(r0 = address of entry flag word) -> r0 r1 r3 nz c v, left by the flag call */
Next sprite_setOrClearEventFlag(void) {
    apply_sprite_event_flag(R0);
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
u32 load_gfx_anim_list(u32 *gfxAnimList) {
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
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_zeroFill_e20097A0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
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
u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr) {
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

/* Mark palette slot `slotIndex` inactive and report its location. */
PaletteSlot terminate_palette_slot(u32 slotIndex) {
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
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_palette_clearEPalette20097a0_80023A8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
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

/* ── sprite_isPaletteActive ── */
/* Returns the active flag of palette slot `index` (nonzero while the palette is in use). */
static u8 sprite_is_palette_active(u32 index) {
    u32 slot = A_ePalette20097a0 + index * oPalette20097a0_Size;
    return LD8(slot + oPalette20097a0_ActiveFlag);
}

/* sprite_isPaletteActive(r0 = palette index) */
Next sprite_isPaletteActive(void) {
    sprite_is_palette_active(R0);
    RETURN_TO_CALLER();
}

/* ── e_anyPaletteFlagSet ── */
/* Scan palette flag slots from ePalette20097a0 up to the 0x108 limit.
 * Returns the first nonzero flag byte found, or 0 if every slot is clear.
 * The slot is checked before the limit, so the first slot is always read. */
static u32 find_set_palette_flag(void) {
    u32 slot = A_ePalette20097a0;
    do {
        u8 flag = LD8(slot);
        if (flag != 0)
            return flag;
        slot += oPalette20097a0_Size;
    } while ((s32)slot < 0x108);
    return 0;
}

/* e_anyPaletteFlagSet: 080023C6-080023E0 THUMB, bn6f asm00_0.s:5361
 *   outputs: r0 (clobbered per contract; set to the flag byte or 0) */
Next e_anyPaletteFlagSet(void) {
    R0 = find_set_palette_flag();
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
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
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
    Rec_eStruct200a6a0 *s = &eStruct200a6a0;

    call_ZeroFillByWord((u32)(uintptr_t)s, ZERO_FILL_STATE_RECORD);           /* clear the whole struct first */

    s->unk_04 = first_word;              /* dword_200A6A4 */
    s->unk_08 = second_word;             /* dword_200A6A8 */
    s->unk_0C = third_word;              /* dword_200A6AC */
    s->unk_00 = 1;                              /* mark the struct as initialized */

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
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_zeroFill_80024A2(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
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

/* ── Is_eStruct200a6a0_Initialized ── */
/* Reads the init flag byte of eStruct200a6a0. Returns the byte;
 * the caller tests it for zero. */
static u32 read_eStruct200a6a0_init_flag(void) {
    return LD8(A_eStruct200a6a0);
}

/* Is_eStruct200a6a0_Initialized: 080024C0-080024CC THUMB, bn6f asm00_0.s:5538
 * inputs: lr; outputs: nz r1; clobbers: r0; preserved: - */
Next Is_eStruct200a6a0_Initialized(void) {
    u32 init_flag = read_eStruct200a6a0_init_flag();
    R0 = init_flag;
    R1 = A_eStruct200a6a0;
    SET_FLAGS_NZ(init_flag);
    RETURN_TO_CALLER();
}

/* ── bg_scrollToProjectedPos ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r4, r5, r6, r7, r8, r9; } call_cameraProjectObject_8003694_result;
/* register form: generated wrapper: cameraProjectObject_8003694 has no typed C interface yet */
static inline call_cameraProjectObject_8003694_result call_cameraProjectObject_8003694(u32 r0) {
    R0 = r0;
    GUEST_CALL(cameraProjectObject_8003694);
    return (call_cameraProjectObject_8003694_result){ R0, R1, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r6, r7; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R3, R6, R7 };
}

/* Clip an edge of the projected background to the visible screen. */
static u32 clip_background_edge(s32 center, u32 offset, u32 limit) {
    if (center < (s32)offset)
        return 0;
    if (center > (s32)(limit + offset))
        return limit;
    return (u32)center - offset;
}

static u32 scroll_to_projected_pos(u32 object, u32 tile_ids, u32 width,
                                   u32 height, u32 layer_offset) {
    const u32 layer = A_dword_80025C4 + layer_offset;
    const u32 half_width = (width + 1u) >> 1;
    const u32 half_height = (height + 1u) >> 1;

    call_cameraProjectObject_8003694_result projected =
        call_cameraProjectObject_8003694(object);
    s32 x = (s32)projected.r0;
    s32 y = (s32)projected.r1;

    /* Center the background on the object's projected position. */
    u32 scroll_x = 120u - (u32)x - ((240u - width) >> 1);
    u32 scroll_y = 80u - (u32)y - ((160u - height) >> 1);
    u32 render_info = LD32(A_eToolkit + oToolkit_RenderInfoPtr);
    ST16(render_info + LD8(layer), scroll_x);
    ST16(render_info + LD8(layer + 1), scroll_y);

    call_CopyBackgroundTiles(0, 0, LD8(layer + 2), tile_ids,
                             width >> 3, height >> 3);

    /* Set the visible window bounds, rounding half-sizes up. */
    u32 window = LD32(A_eToolkit + oToolkit_Unk200f3a0_Ptr);
    ST8(window + 3, clip_background_edge(x, half_width, 240));
    ST8(window + 2, clip_background_edge(x, 0u - half_width, 240));
    ST8(window + 7, clip_background_edge(y, half_height, 160));

    u32 bottom = clip_background_edge(y, 0u - half_height, 160);
    ST8(window + 6, bottom);
    return bottom;
}

Next bg_scrollToProjectedPos(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 saved8 = R8, saved9 = R9;
    R2 = scroll_to_projected_pos(R0, R1, R2, R3, 4);
    R4 = saved4, R5 = saved5;
    R6 = saved6, R7 = saved7;
    R8 = saved8, R9 = saved9;
    RETURN_TO_CALLER();
}

Next loc_80024D8(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 saved8 = R8, saved9 = R9;
    R2 = scroll_to_projected_pos(R0, R1, R2, R3, 0);
    R4 = saved4, R5 = saved5;
    R6 = saved6, R7 = saved7;
    R8 = saved8, R9 = saved9;
    RETURN_TO_CALLER();
}

/* ── resetOverworldScene_800260C ── */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_zero_fill_eight_words(u32 addr, u32 size) {
    zero_fill_by_eight_words(addr, size);
}

void zero_fill_bytes_ZeroFillByByte(u32 dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill_byte(u32 addr, u32 size) {
    zero_fill_bytes_ZeroFillByByte(addr, size);
}

/* register form: calls copy_8002668 outside this file, which has no typed C interface yet */
static void copy_8002668_(void) {
    GUEST_CALL(copy_8002668);
}

/* register form: calls InitializeOWPlayerObjectStruct outside this file, which has no typed C interface yet */
static void init_ow_player_obj(void) {
    GUEST_CALL(InitializeOWPlayerObjectStruct);
}

void init_overworld_npc_object_structs(void);
/* generated wrapper: InitializeOverworldNPCObjectStructs calls its typed function init_overworld_npc_object_structs directly (C values, no guest registers) */
static inline void call_init_ow_npc_objs(void) {
    init_overworld_npc_object_structs();
}

void initialize_overworld_map_object_structs_InitializeOverworldMapObjectStructs(void);
/* generated wrapper: InitializeOverworldMapObjectStructs calls its typed function initialize_overworld_map_object_structs_InitializeOverworldMapObjectStructs directly (C values, no guest registers) */
static inline void call_init_ow_map_objs(void) {
    initialize_overworld_map_object_structs_InitializeOverworldMapObjectStructs();
}

void reset_sprite_obj_vars(void);
/* generated wrapper: sprite_resetObjVars_800289C calls its typed function reset_sprite_obj_vars directly (C values, no guest registers) */
static inline void call_sprite_reset_obj_vars(void) {
    reset_sprite_obj_vars();
}

/* Typed core: reset overworld state on a new scene load.
 *   - Zeros OAM (0x07000000, 0x400 bytes) and sound RAM (0x06010000, 0x8000 bytes).
 *   - Runs copy_8002668 (loader/main copy hook).
 *   - Initializes player, NPC, and map object structs.
 *   - Resets sprite variables.
 *   - Clears the 7-byte unk_200F388 RAM buffer. */
void copy_800260C_impl(void) {
    call_zero_fill_eight_words(0x07000000u, 0x400u);
    call_zero_fill_eight_words(0x06010000u, 0x8000u);

    copy_8002668_();
    init_ow_player_obj();
    call_init_ow_npc_objs();
    call_init_ow_map_objs();
    call_sprite_reset_obj_vars();

    call_zero_fill_byte(A_unk_200F388, 7u);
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

/* ── copy_8002668 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c; } call_CopyByEightWords_result_copy_8002668;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_copy_8002668 call_CopyByEightWords_copy_8002668(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_copy_8002668){ R1, R2, R3, CARRY_FLAG() };
}

/* Copy the chatbox tile-row source into its scratch buffer (32 words). */
static void copy_chatbox_scratch(void) {
    call_CopyByEightWords_copy_8002668(A_dword_86A5500, A_chatboxTileRowScratchBuf, 0x20);
}

/* Copy the second source block into its work buffer (32 words). Shared by both entries. */
static void copy_chatbox_tiles(void) {
    call_CopyByEightWords_copy_8002668(A_byte_80025CC, A_byte_3001730, 0x20);
}

/* copy_8002668: copies both blocks, then returns to the caller through lr. */
/* inputs: lr; outputs: r2; preserved: r3 */
Next copy_8002668(void) {
    copy_chatbox_scratch();
    copy_chatbox_tiles();
    RETURN_TO_CALLER();
}

/* call_8002676: copies only the second block. Its own push {lr} is balanced by the
 * final pop {pc} in the original, so it returns to the entry lr and leaves sp unchanged. */
/* inputs: lr; outputs: r2; preserved: r3 */
Next call_8002676(void) {
    copy_chatbox_tiles();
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
