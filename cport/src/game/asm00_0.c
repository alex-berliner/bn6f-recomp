/*
 * asm00_0.c: readable functions of bn6f asm00_0.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── PlaySoundEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r10; bool z, n, c, v; } call_m4a_800061E_result_PlaySoundEffect;
/* register form: generated wrapper: m4a_800061E has no typed C interface yet */
static inline call_m4a_800061E_result_PlaySoundEffect call_m4a_800061E_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(m4a_800061E);
    return (call_m4a_800061E_result_PlaySoundEffect){ R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* PlaySoundEffect (080005CC): forwards r0/r2 to the sound routine m4a_800061E.
 * The original pushes r1-r7 and lr before the call and pops them after it, so
 * those registers come back with the values they had on entry. r10 and the
 * flags are left as the sound routine sets them. */
typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, lr, r10;
} PlaySoundEffectResult;

static PlaySoundEffectResult play_sound_effect(u32 arg_r0,
                                               u32 entry_r1, u32 entry_r2,
                                               u32 entry_r3, u32 entry_r4,
                                               u32 entry_r5, u32 entry_r6,
                                               u32 entry_r7, u32 entry_lr) {
    call_m4a_800061E_result_PlaySoundEffect sound = call_m4a_800061E_PlaySoundEffect(arg_r0, entry_r2);

    /* The saved registers are restored unchanged; only r10 comes from the callee. */
    PlaySoundEffectResult out = {
        entry_r1, entry_r2, entry_r3, entry_r4, entry_r5,
        entry_r6, entry_r7, entry_lr, sound.r10
    };
    return out;
}

/* PlaySoundEffect(r0, r2) -> r10, with r1-r7 and lr restored to their entry values */
Next PlaySoundEffect(void) {
    PlaySoundEffectResult out = play_sound_effect(R0, R1, R2, R3, R4, R5, R6, R7, LR);
    R1 = out.r1, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = out.r5,
    R6 = out.r6, R7 = out.r7, LR = out.lr, R10 = out.r10;
    RETURN_TO_CALLER();
}

/* ── PlayMusic ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r10; bool z, n, c, v; } call_sound_dispatchTask_8000630_result;
/* register form: generated wrapper: sound_dispatchTask_8000630 has no typed C interface yet */
static inline call_sound_dispatchTask_8000630_result call_sound_dispatchTask_8000630(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(sound_dispatchTask_8000630);
    return (call_sound_dispatchTask_8000630_result){ R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r10; bool z, n, c, v; } call_m4a_800061E_result;
/* register form: generated wrapper: m4a_800061E has no typed C interface yet */
static inline call_m4a_800061E_result call_m4a_800061E(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(m4a_800061E);
    return (call_m4a_800061E_result){ R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum { BGM_TRACK_DISPATCH = 0x63 };

/* The original leaves C and V from its last flag-setting instruction, and the
 * callees clobber r1-r3 (AAPCS scratch registers), so the adapter restores them. */
typedef struct {
    u32 r1, r2, r3;          /* entry values of r1-r3, written back by the adapter */
    u32 flag_lhs, flag_rhs;  /* operands for SET_FLAGS_CMP that give the wanted C and V */
} play_music_result;

/* Finds CMP operands whose subtraction sets C (no borrow) and V (signed overflow)
 * as requested. Lets the adapter set the flags without branching. */
static void cmp_operands_for_cv(bool c, bool v, u32 *lhs, u32 *rhs) {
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
static play_music_result play_music(u32 toolkit, u32 song, u32 entry_r1,
                                    u32 entry_r2, u32 entry_r3) {
    play_music_result out;
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 current = LD8(game_state + oGameState_BGMusicIndicator);
    bool carry, overflow;

    out.r1 = entry_r1;
    out.r2 = entry_r2;
    out.r3 = entry_r3;

    if (song == current) {
        /* Unchanged track: flags are those of CMP(song, current). */
        out.flag_lhs = song;
        out.flag_rhs = current;
        return out;
    }

    ST8(game_state + oGameState_BGMusicIndicator, song);
    if (song == BGM_TRACK_DISPATCH) {
        call_sound_dispatchTask_8000630_result d =
            call_sound_dispatchTask_8000630(song, entry_r2);
        carry = d.c;
        overflow = d.v;
    } else {
        call_m4a_800061E_result m = call_m4a_800061E(song, entry_r2);
        carry = m.c;
        overflow = m.v;
    }

    /* Flags are whatever the callee left. */
    cmp_operands_for_cv(carry, overflow, &out.flag_lhs, &out.flag_rhs);
    return out;
}

/* Thin adapter. Inputs: r0 = song, r2 = callee argument, r10 = toolkit pointer.
 * Outputs: C and V (see above), with r1-r3 restored to their entry values. */
Next PlayMusic(void) {
    play_music_result res = play_music(R10, R0, R1, R2, R3);
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.flag_lhs, res.flag_rhs);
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

/* m4a_800061E: forwards to sound_8000808 with r1 = the caller's r10 and
 * r3 = the song-table callback address (m4a_SongNumStart + 1).
 * r10 is restored to its entry value, so the callee's flags and r0 are what
 * the caller sees. */
static void m4a_forward_to_sound(u32 r0, u32 r2, u32 saved_r10) {
    call_sound_8000808_m4a_800061E(r0, saved_r10, r2, A_m4a_SongNumStart + 1);
}

/* m4a_800061E(r0, r2, lr) -> the callee's r0 and flags are left in place */
Next m4a_800061E(void) {
    m4a_forward_to_sound(R0, R2, R10);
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
/* sound_dispatchSoundRequest_8000642(r0 = sound id, r1/r2 = parameters):
 * Dispatch a sound request. The handler routine for the given sound id is
 * looked up in the table at off_8000704 and passed, together with the shared
 * sound callback battle_smashApplyState, to the dispatcher sound_8000808.
 *
 * On return: r3 = the incoming r10 (the original stashes r10 across the call
 * and hands it back in r3), r4-r7 and r10 are preserved, and c/v are whatever
 * sound_8000808 last left them as. */
Next sound_dispatchSoundRequest_8000642(void) {
    /* The original pushes r4-r7/r10 around the call; sound_8000808 may
     * clobber r7 and r10, so keep caller values in locals to restore them. */
    u32 caller_r4  = R4;
    u32 caller_r5  = R5;
    u32 caller_r6  = R6;
    u32 caller_r7  = R7;
    u32 caller_r10 = R10;

    /* Fetch the handler pointer for this sound id. */
    R7 = A_off_8000704;                 /* handler table base */
    R0 = LD32(R7 + (R0 << 2));          /* handler for sound id in r0 */

    /* sound_8000808 receives the handler in r0, the raw parameters in r1/r2,
     * the shared callback in r3, and keeps the table pointer in r7. */
    R3 = A_battle_smashApplyState | 1;             /* Thumb entry of the callback */
    GUEST_CALL(sound_8000808);

    /* Hand the saved r10 back in r3 and restore everything the dispatcher
     * may have disturbed. These moves do not touch the flags, so c/v from
     * the call pass straight through to the caller. */
    R3  = caller_r10;
    R10 = caller_r10;
    R7  = caller_r7;
    R6  = caller_r6;
    R5  = caller_r5;
    R4  = caller_r4;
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
/* sound_dispatchCueHandler_800068A(r0 = sound cue index, r1 = argument, r10 = context):
 * Look up the handler word for a sound cue in the cue table at off_8000704
 * and dispatch it through sound_8000808 together with the caller's context
 * (r10) and the shared sound callback battle_smashFx_SetParams_814E87C. sound_8000808 uses r10
 * as scratch, so this wrapper saves it around the call; the restored value
 * is handed back to the caller in both r10 and r2. */
Next sound_dispatchCueHandler_800068A(void) {
    u32 cueIndex = R0;
    u32 savedContext = R10;

    R0 = LD32(A_off_8000704 + cueIndex * 4);   /* handler for this cue */
    R2 = savedContext;                         /* context passed as a2  */
    R3 = A_battle_smashFx_SetParams_814E87C | 1;                    /* shared callback       */

    GUEST_CALL(sound_8000808);

    /* sound_8000808 clobbers r10; the original pops its saved copy back
     * and leaves the restored value in r2 as well. */
    R10 = savedContext;
    R2 = savedContext;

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
static void play_bgm(u32 song_id, u32 arg1, u32 ch_index, u32 toolkit) {
    /* Only remember in-range song ids: signed cmp vs 0x25 -> skip when r0 > 0x25. */
    if ((s32)song_id <= 0x25) {
        u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
        ST8(game_state + oGameState_BGMusicIndicator, (u8)song_id);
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
/* musicGameState_8000784(r0, r2 = sound-driver args, r10 = Toolkit):
 * Forward a music-state request to the sound driver (sound_8000808) with the
 * callback sound_tickAllMusicPlayers_814EA58 in r3, keeping r10 safe across the call. Afterwards,
 * flag the game state so the engine treats background music as switched off
 * (bgMusicIndicator = 0xFF).
 * r0 ends as 0xFF (NZ set by the "mov r0,#0xFF"), r1 = incoming r10,
 * r3 = callback address; r4/r5/r6/r7/r10 pass through untouched. */
Next musicGameState_8000784(void) {
    u32 toolkit = R10;

    R1 = toolkit;                    /* saved r10, passed as arg to the driver */
    R3 = A_sound_tickAllMusicPlayers_814EA58 | 1;          /* music-state handler callback (thumb) */
    GUEST_CALL(sound_8000808);       /* r0 and r2 pass through unchanged */

    /* restore the values the original keeps across the call */
    R10 = toolkit;
    R1 = toolkit;

    /* original loads the gamestate pointer into r7 here, but r7 is then
     * restored from the stack by "pop {r7,pc}" -- it must stay unchanged. */
    u32 gamestate = LD32(toolkit + oToolkit_GameStatePtr);

    R0 = 0xFF;                       /* Thumb "mov r0,#0xFF" sets NZ */
    SET_FLAGS_NZ(R0);
    ST8(gamestate + oGameState_BGMusicIndicator, R0);

    RETURN_TO_CALLER();
}

/* ── zeroFill_80007B2 ── */
/* zeroFill_80007B2: zero-fill the work memBlock (whose address is held at
 * dword_200A490) with 0x20C bytes of zeroes. Preserves r2/r3; the c and v
 * flags are whatever ZeroFillByWord leaves behind. */
Next zeroFill_80007B2(void) {
    R0 = A_dword_200A490;
    R1 = 0x20C; /* numWords */
    GUEST_CALL(ZeroFillByWord);
    RETURN_TO_CALLER();
}

/* ── sound_8000808 ── */
/* sound_8000808(r0-r3 = sound request):
 * Append a 16-byte sound request (the four words in r0-r3) to the request
 * queue whose address is stored at dword_200A490. The queue header word
 * (offset 0) is the number of pending requests; request slots are 16 bytes
 * each, starting at offset 0xC. If the queue already holds 0x20 requests,
 * the new request is silently dropped.
 *
 * Flag behaviour matches the original: when the queue is full the caller
 * sees the flags of "CMP count, #0x20"; otherwise those of the ADDS that
 * forms the slot address. r4-r7 are preserved. */
Next sound_8000808(void) {
    u32 queue = A_dword_200A490;
    u32 count = LD32(queue);

    if ((s32)count >= 0x20) {
        /* Queue full: drop the request. */
        SET_FLAGS_CMP(count, 0x20);
        RETURN_TO_CALLER();
    }

    /* Claim the next slot. */
    ST32(queue, count + 1);

    /* Slot address: queue base + count * 16 + 0xC (flags come from the
     * final add, as in the original's `adds r7, r7, r5`). */
    u32 slot = (count << 4) + 0xC;
    SET_FLAGS_ADD(slot, queue);
    u32 entry = queue + slot;

    ST32(entry + 0,  R0);
    ST32(entry + 4,  R1);
    ST32(entry + 8,  R2);
    ST32(entry + 12, R3);

    RETURN_TO_CALLER();
}

/* ── ZeroFillByByte ── */
/* ZeroFillByByte(r0 = destination, r1 = byte count): fill the given range
 * with zero bytes, one byte per iteration, walking backwards from the end.
 * r0-r2 and LR are preserved; the flags left behind are those of the final
 * loop-counter decrement (SUBS r1, #1), which callers may branch on. */
Next ZeroFillByByte(void) {
    u32 dest = R0;
    u32 count = R1;

    do {
        /* SUBS count, #1: decrement first, and leave the flags from this
         * subtraction behind (they are what the caller sees on exit). */
        SET_FLAGS_CMP(count, 1);
        count -= 1;
        ST8(dest + count, 0);
    } while (count != 0);

    RETURN_TO_CALLER();
}

/* ── ZeroFillByWord ── */
/* ZeroFillByWord(r0 = dest, r1 = size in bytes):
 * Clears `size` bytes at `dest` to zero, a word at a time, via BIOS CpuSet.
 * The zero source word is kept in a stack slot and passed with the "fixed
 * source" mode bit so only the destination is written.
 * Preserves r0-r3 and LR; flags are left by the `adds r1, r0, #0` (the
 * encoding of `mov r1, r0`) followed by `movs r0, #0`:
 * N=0, Z=1, C=0 (dest + 0 never carries), V=0 (no overflow possible). */

/* CpuSet control word: 32-bit transfer with fixed (non-incrementing) source;
 * the low bits hold the transfer length in words. */
#define CPUSET_MODE_FIXED_SRC_32BIT 0x5000000u

Next ZeroFillByWord(void) {
    u32 dest = R0;
    u32 size_bytes = R1;
    u32 saved_r2 = R2;
    u32 saved_r3 = R3;

    /* mov r1, r0 is encoded as adds r1, r0, #0: copy dest into r1 while
     * setting the flags (C and V are cleared, since dest + 0 can neither
     * carry out of bit 31 nor overflow). */
    SET_FLAGS_ADD(dest, 0);

    /* Reserve one word of stack to hold the fill value. */
    u32 zero_word = SP -= 4;
    ST32(zero_word, 0);
    SET_FLAGS_NZ(0);            /* movs r0,#0: Z set, N clear; C/V unchanged */

    R0 = zero_word;             /* src  = the zero word on the stack */
    R1 = dest;                  /* dest = caller's buffer */
    R2 = CPUSET_MODE_FIXED_SRC_32BIT | (size_bytes >> 2); /* word count */
    GUEST_CALL(SWI_CpuSet);

    SP += 4;

    /* pop {r0-r3,pc}: the argument registers survive the call unchanged. */
    R0 = dest;
    R1 = size_bytes;
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── ZeroFillByEightWords ── */
/* CpuFastSet mode bit 24: fill the destination with the single source word
 * instead of copying. */
#define CPUFILL_MODE 0x1000000u

/* ZeroFillByEightWords(r0 = destination, r1 = length in bytes):
 * Zero a buffer through the BIOS CpuFastSet in fill mode (the BIOS copies
 * eight words per burst, hence the name). A single zero word kept briefly
 * on the stack serves as the fill source. r0-r3 and LR are preserved for
 * the caller.
 *
 * Flag behaviour: the last flag-setting instruction before the BIOS call is
 * `mov r0, #0` (encoded MOVS), so the call is entered with N=0, Z=1; C/V are
 * whatever the preceding `mov r1, r0` (encoded ADDS r1, r0, #0) left, i.e.
 * clear for any pointer. The BIOS call itself leaves the flags untouched, so
 * the caller sees N=0, Z=1, C=0, V=0. */
Next ZeroFillByEightWords(void) {
    u32 dest = R0;
    u32 savedR0 = R0, savedR1 = R1, savedR2 = R2, savedR3 = R3;

    /* r2 = fill mode | length in words (the original computed this from
     * `lsr r1, r1, #2` + `orr r2, r1`; its flag side effects are dead). */
    R2 = CPUFILL_MODE | (R1 >> 2);
    R1 = dest;                      /* BIOS destination pointer */

    /* Flags as left by `mov r1, r0` (ADDS r1, r0, #0): C/V clear for any
     * address; N/Z are immediately overwritten below but modelled anyway. */
    SET_FLAGS_ADD(dest, 0);

    /* One zero word on the stack is the fill source. */
    SP -= 4;
    ST32(SP, 0);

    /* `mov r0, #0` (MOVS) is the final flag-setting instruction: N=0, Z=1. */
    SET_FLAGS_NZ(0);
    R0 = SP;                        /* BIOS source pointer */
    GUEST_CALL(SWI_CpuFastSet);

    SP += 4;

    /* The BIOS call clobbers r0-r3; the original pushed them and pops them
     * back, so hand the caller's values through untouched. */
    R0 = savedR0;
    R1 = savedR1;
    R2 = savedR2;
    R3 = savedR3;
    RETURN_TO_CALLER();
}

/* ── CopyBytes ── */
/* CopyBytes(r0 = source end, r1 = destination end, r2 = byte count):
 * Copies r2 bytes backwards, from src[count-1] down to src[0]. Copying in
 * decreasing address order makes this safe for overlapping regions where
 * dst > src (e.g. shifting a buffer's contents towards higher addresses).
 *
 * Outputs: r2 = 0, r3 = the last byte copied (i.e. src[0]).
 * Flags come from the final "subs r2, #1", which is the decrement that
 * produced the 0 that ended the loop — that decrement always started from
 * r2 == 1, so: Z=1, C=1 (no borrow), V=0. */
Next CopyBytes(void) {
    do {
        R2 = R2 - 1;
        R3 = LD8(R0 + R2);
        ST8(R1 + R2, R3);
    } while (R2 != 0);

    /* Equivalent to the last "subs r2, #1" (1 - 1 == 0). */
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

/* ── HalfwordFill ── */
/* HalfwordFill(r0 = dest, r1 = byte count, r2 = halfword value):
 * fill r1 bytes at dest with the halfword in r2 by handing CpuSet a
 * halfword-mode fill (0x1000000 | count/2). CpuSet reads the fill value
 * through a source pointer, so the value is parked on the stack for the
 * duration of the call.
 * r0-r3 are restored to their incoming values (the original pushes/pops
 * them); the returned flags are those of the Thumb "mov r1, r0" (LSLS
 * r1, r0, #0), i.e. the same NZCV as computing dest + 0. */

Next HalfwordFill(void) {
    u32 dest = R0;
    u32 byteCount = R1;
    u32 value = R2;
    u32 savedR3 = R3;

    u32 mode = 0x1000000u | (byteCount >> 1); /* halfword transfer, unit count = bytes/2 */

    u32 slot = SP -= 4;
    ST32(slot, value);

    R0 = slot;   /* src: pointer to the fill value */
    R1 = dest;
    R2 = mode;
    R3 = value;
    GUEST_CALL(SWI_CpuSet);

    SP = slot + 4;

    /* pop {r0-r3}: everything back as it arrived */
    R0 = dest;
    R1 = byteCount;
    R2 = value;
    R3 = savedR3;

    SET_FLAGS_ADD(dest, 0); /* flags of "mov r1, r0": n/z from dest, c/v cleared */

    RETURN_TO_CALLER();
}

/* ── FillByEightWords ── */
/* FillByEightWords(r0 = destination address, r1 = length in bytes, r2 = fill word):
 * Fills memory via the BIOS CpuFastSet in fixed-source (fill) mode: the word in r2
 * is written to r0 for r1/4 words. The fill word is passed through a slot on the
 * guest stack because CpuFastSet takes its source by pointer. r0-r3 are preserved. */
Next FillByEightWords(void) {
    u32 dest = R0;
    u32 length = R1;
    u32 fill = R2;
    u32 savedR3 = R3;

    u32 fillOnStack = SP -= 4;
    ST32(fillOnStack, fill);

    R0 = fillOnStack;                    /* src: pointer to the fill word */
    R1 = dest;                           /* dst: address to fill */
    R2 = 0x1000000 | (length >> 2);      /* fixed-source mode, count in words */
    GUEST_CALL(SWI_CpuFastSet);

    SP += 4;

    R0 = dest;
    R1 = length;
    R2 = fill;
    R3 = savedR3;
    RETURN_TO_CALLER();
}

/* ── clearWord_e200AC1C ── */
/* clearWord_e200AC1C: clear the word at eGfxTransferQueueCount (set it to 0). */
Next clearWord_e200AC1C(void) {
    ST32(A_eGfxTransferQueueCount, 0);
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
/* memory_bcdConvert: convert the value in r0 to packed BCD (8 decimal digits,
 * 4 bits each, most significant digit in the top nibble).
 * If the CMP against 99999999 says the value is not below the limit (N clear),
 * the sentinel 0x99999999 is returned instead and r2/r3 are left untouched.
 * On success r2 holds the packed BCD result, r1 the last divisor used (1) and
 * r3 the wound-down loop counter (0). Flags report on the returned value.
 * r4/r7 are saved and restored. */
#define BCD_MAX_VALUE 99999999u   /* = 0x05F5E0FF, largest convertible value */
#define BCD_SENTINEL  0x99999999u /* "out of range" marker, all BCD 9s */

Next memory_bcdConvert(void) {
    u32 value = R0;

    /* The original branches on the N flag of value - limit, so replicate the
     * subtraction (with wraparound) rather than doing a plain signed compare. */
    u32 diff = value - BCD_MAX_VALUE;
    SET_FLAGS_CMP(value, BCD_MAX_VALUE);

    if ((s32)diff >= 0) {
        /* Out of range: return the sentinel, leave r2/r3 as the caller set them. */
        R0 = BCD_SENTINEL;
        R1 = BCD_MAX_VALUE;
        RETURN_TO_CALLER();
    }

    u32 result = 0;
    u32 table = A_off_8000C34; /* {10000000, 1000000, ..., 10, 1} */
    u32 divisor = 0;

    R3 = 8;
    do {
        result <<= 4;
        divisor = LD32(table);
        table += 4;

        u32 digit = 0;
        while ((s32)value >= (s32)divisor) {
            value -= divisor;
            digit++;
        }
        result |= digit;
    } while (--R3 != 0);

    R0 = result;
    R1 = divisor; /* always 1 after the last pass */
    R2 = result;
    /* mov r0, r2 is encoded as ADDS r0, r2, #0 in Thumb, so it sets N/Z from
     * the result and clears C/V. */
    SET_FLAGS_ADD(result, 0);
    RETURN_TO_CALLER();
}

/* ── countHexDigits_8000C5C ── */
/* countHexDigits_8000C5C(r0 = value):
 * Count how many hexadecimal digits (4-bit nibbles) the value needs,
 * where 0 counts as one digit. Returns the count in r0 (and r1);
 * flags are set from the result, as the original's final
 * "mov r0, r1" (encoded as adds r0, r1, #0) does. */
Next countHexDigits_8000C5C(void) {
    u32 value = R0;

    u32 digits;
    if (value == 0) {
        digits = 1;
    } else {
        digits = 0;
        while (value != 0) {
            digits++;
            value >>= 4;
        }
    }

    R1 = digits;
    R0 = digits;
    SET_FLAGS_ADD(digits, 0);
    RETURN_TO_CALLER();
}

/* ── ShuffleByteList_PrimaryRNG ── */
/* ShuffleByteList_PrimaryRNG(r0 = byte array, r1 = array length, r2 = swap count):
 * Shuffle the byte list by performing r2 random swaps. Each swap draws two
 * independent random numbers and reduces each to an array index with the BIOS
 * Div call (rand % length, remainder left in r1). r0-r2 come back unchanged,
 * r3 holds the first index of the last swap, and r4-r7 are preserved. */
Next ShuffleByteList_PrimaryRNG(void) {
    u32 array = R0;
    u32 count = R1;
    u32 swapsLeft = R2;

    do {
        /* First index: draw a random number, then divide it by the array
         * length with BIOS Div (svc 6); the remainder in r1 is the index. */
        R0 = array;
        R1 = count;
        R2 = swapsLeft;
        GUEST_CALL(GetPositiveSignedRNG);
        R1 = count;                 /* Div divisor (the RNG call may clobber r1) */
        swi_call(6);                /* Div: R0 = quotient, R1 = remainder */
        u32 first = R1;
        R3 = first;

        /* Second index, drawn the same way. R0 still holds the first
         * division's quotient here, exactly as in the original. */
        R2 = swapsLeft;
        GUEST_CALL(GetPositiveSignedRNG);
        R1 = count;
        swi_call(6);
        u32 second = R1;

        /* Swap the two selected bytes. */
        u8 firstByte = LD8(array + first);
        u8 secondByte = LD8(array + second);
        ST8(array + first, secondByte);
        ST8(array + second, firstByte);

        /* The original pops r0-r3 back from its stack around here; r1/r3 are
         * already correct, so restore the remaining two. */
        R0 = array;
        R2 = swapsLeft;
        R3 = first;

        /* Count this swap down. The flags come from this decrement (the
         * original's SUBS r2, #1); the loop ends once it reaches zero. */
        SET_FLAGS_CMP(swapsLeft, 1);
        swapsLeft--;
    } while (swapsLeft != 0);

    R0 = array;
    R1 = count;
    R2 = 0;                         /* the final decrement left r2 at zero */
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
    u32 centis_bcd  = memory_bcd_convert((u32)bios_div((s32)(t.frames * 100u), 60));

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
/* Frame counts used by the in-game clock: the play-time counter is measured
 * in frames at 60 fps, so one second is 60 frames, one minute 3600 and
 * one hour 216000. */
#define FRAMES_PER_SECOND   0x3Cu     /*  60 frames */
#define FRAMES_PER_MINUTE   0xE10u    /*  60 * 60 frames */
#define FRAMES_PER_HOUR     0x34BC0u  /*  60 * 60 * 60 frames */

/* clock_breakPlayTimeIntoHMSF_8000DE0(r0 = frame counter):
 * Breaks the play-time frame counter down into clock units with three
 * chained divisions (BIOS Div, svc 6, quotient in r0 / remainder in r1):
 *   counter / 216000                -> hours
 *   (counter % 216000) / 3600       -> minutes
 *   (counter % 216000) % 3600 / 60  -> seconds
 *   ... % 60                        -> leftover frames
 * The r2/r3 values the caller passes in are irrelevant; Div only reads
 * r0/r1 and the function overwrites r2/r3 with the last division's
 * quotient and remainder. */
Next clock_breakPlayTimeIntoHMSF_8000DE0(void) {
    u32 totalFrames = R0;

    R0 = totalFrames;
    R1 = FRAMES_PER_HOUR;
    swi_call(6);
    u32 hours = R0;
    u32 rem   = R1;

    R0 = rem;
    R1 = FRAMES_PER_MINUTE;
    swi_call(6);
    u32 minutes = R0;
    rem = R1;

    R0 = rem;
    R1 = FRAMES_PER_SECOND;
    swi_call(6);
    u32 seconds = R0;
    u32 frames  = R1;

    R0 = hours;
    R1 = minutes;
    R2 = seconds;
    R3 = frames;
    RETURN_TO_CALLER();
}

/* ── stub_returnZero_8000E30 ── */
/* stub_returnZero_8000E30: a stub that simply returns 0 in r0.
 * The original saves r4-r7, clears r4, moves it to r0, and immediately
 * restores r4-r7, so the only observable effect is R0 = 0. */
Next stub_returnZero_8000E30(void) {
    R0 = 0;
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

static weighted_pick pick_weighted_index(u32 table, s32 count, u32 toolkit)
{
    /* Stir the RNG: one draw to size the stir, then that many more. */
    u32 rng = draw_rng();
    u32 frame = LD16(LD32(toolkit + oToolkit_CurFramePtr));
    s32 extra_draws = (s32)(rng >> 30) + (s32)(frame & 3);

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
    s32 target = bios_div_remainder(rng, (u32)total) + 1;

    /* First index whose running weight reaches the target; if the walk
     * passes the end of the table, fall back to index 0. The last byte
     * loaded is kept because the original leaves it behind in r3. */
    weighted_pick res;
    s32 run = 0;
    s32 picked = 0;
    for (;;) {
        res.last_weight = LD8(table + picked);
        run += (s32)res.last_weight;
        if (run >= target)
            break;
        picked++;
        if (picked >= count) {
            picked = 0;
            break;
        }
    }
    res.index = (u32)picked;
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

/* ── updatePlayerGameState_800107A ── */
/* updatePlayerGameState_800107A: copy the overworld player object's position
 * (and facing direction) into the game state, e.g. to record where the player
 * stands before a warp. r10 = toolkit; returns r3 = game state pointer. */
Next updatePlayerGameState_800107A(void) {
    u32 gameState = LD32(R10 + oToolkit_GameStatePtr);
    u32 player = LD32(gameState + oGameState_OverworldPlayerObjectPtr);

    ST32(gameState + oGameState_PlayerX, LD32(player + 0x1C));
    ST32(gameState + oGameState_PlayerY, LD32(player + 0x20));
    ST32(gameState + oGameState_PlayerZ, LD32(player + 0x24));
    ST32(gameState + oGameState_FacingDirectionAfterWarp, LD8(player + 0x10));

    R3 = gameState;
    RETURN_TO_CALLER();
}

/* ── sub_8001092 ── */
/* Store the real-world position, facing and map id into the game state.
 * The game state pointer is reached through the toolkit at r10. */
static void save_real_world_position(u32 x, u32 y, u32 z, u32 facing, u32 map_id, u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    ST32(game_state + oGameState_SavedRealWorldX, x);
    ST32(game_state + oGameState_SavedRealWorldY, y);
    ST32(game_state + oGameState_SavedRealWorldZ, z);
    ST32(game_state + oGameState_SavedRealWorldFacingDirection, facing);
    ST32(game_state + oGameState_SavedRealWorldMapId, map_id);
}

/* sub_8001092(r0 = x, r1 = y, r2 = z, r3 = facing, r4 = map id, r10 = toolkit) */
Next sub_8001092(void) {
    save_real_world_position(R0, R1, R2, R3, R4, R10);
    RETURN_TO_CALLER();
}

/* ── GetCurPETNavi ── */
/* GetCurPETNavi: () -> u8
 * Returns the navi currently active on the PET. As a side effect, r3 is
 * left holding the game state pointer, which some callers make use of. */
Next GetCurPETNavi(void) {
    u32 *gameState = (u32 *)LD32(R10 + oToolkit_GameStatePtr);

    R3 = (u32)gameState;
    R0 = LD8((u32)gameState + 1); /* + oGameState_CurPETNavi */

    RETURN_TO_CALLER();
}

/* ── SetCurPETNavi ── */
/* SetCurPETNavi(r0 = navi index): store the selected PET navi in the game
 * state. r3 returns the game state pointer (the last value r3 held). */
Next SetCurPETNavi(void) {
    u32 gameState = LD32(R10 + oToolkit_GameStatePtr);

    /* oGameState_CurPETNavi is at offset 1 */
    ST8(gameState + 1, R0);

    R3 = gameState;
    RETURN_TO_CALLER();
}

/* ── writeCurPETNaviToS2001c04_Unk07_80010c6 ── */
/* writeCurPETNaviToS2001c04_Unk07_80010c6:
 * Store the current PET navi ID into the S2001c04 struct's Unk_07 byte.
 * Outputs: r0 = navi ID (as returned by GetCurPETNavi), r3 = S2001c04 pointer. */
Next writeCurPETNaviToS2001c04_Unk07_80010c6(void) {
    GUEST_CALL(GetCurPETNavi); /* -> r0 = current PET navi ID */

    u32 s2001c04 = LD32(R10 + oToolkit_S2001c04_Ptr);
    R3 = s2001c04;
    ST8(s2001c04 + 7 /* oS2001c04_CurPETNaviId */, R0);

    RETURN_TO_CALLER();
}

/* ── GetMaxAndCurHPForCurPETNavi_80010D4 ── */
/* GetMaxAndCurHPForCurPETNavi_80010D4(r0 = which_navi) -> r0 = current HP,
 * r1 = max HP of the navi currently equipped in the PET.
 * Flags (c, v) come from the final "mov r1, r6" (encoded as ADDS r1, r6, #0),
 * so c = v = 0 and nz reflect max HP. */
Next GetMaxAndCurHPForCurPETNavi_80010D4(void) {
    u32 which_navi = R0;

    R0 = which_navi;
    R1 = oNaviStats_MaxHP;
    GUEST_CALL(GetCurPETNaviStatsHword);   /* r0 = max HP */
    u32 maxHP = R0;

    R0 = which_navi;
    R1 = oNaviStats_CurHP;
    GUEST_CALL(GetCurPETNaviStatsHword);   /* r0 = current HP */

    R1 = maxHP;
    SET_FLAGS_ADD(maxHP, 0);               /* flags of "adds r1, r6, #0" */
    RETURN_TO_CALLER();
}

/* ── sub_80010EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsHword_result;
/* register form: generated wrapper: GetCurPETNaviStatsHword has no typed C interface yet */
static inline call_GetCurPETNaviStatsHword_result call_GetCurPETNaviStatsHword(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsHword);
    return (call_GetCurPETNaviStatsHword_result){ R0, R3 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_SetCurPETNaviStatsHword_result;
/* register form: generated wrapper: SetCurPETNaviStatsHword has no typed C interface yet */
static inline call_SetCurPETNaviStatsHword_result call_SetCurPETNaviStatsHword(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsHword);
    return (call_SetCurPETNaviStatsHword_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Caps stat 0x42 of the navi at the value passed in (signed compare), then
 * stores the result as stat 0x40. The saved registers r4-r7 are restored by the
 * original's pop, so nothing is returned. */
static void cap_navi_stat_and_store(u32 navi, u32 value) {
    u32 limit = call_GetCurPETNaviStatsHword(navi, 0x42).r0;
    if ((s32)value > (s32)limit)
        value = limit;
    call_SetCurPETNaviStatsHword(navi, 0x40, value);
}

/* sub_80010EC(r0 = navi, r1 = value) */
Next sub_80010EC(void) {
    cap_navi_stat_and_store(R0, R1);
    RETURN_TO_CALLER();
}

/* ── gameState_setUnk09_8001172 ── */
/* gameState_setUnk09_8001172(r0 = value, r10 = toolkit):
 * Store the byte value into the game state at offset 9 (field after
 * oGameState_SavedByte's group; no named macro exists for this offset),
 * with the game state pointer read from the toolkit struct.
 * Leaves the game state pointer in r3. */
Next gameState_setUnk09_8001172(void) {
    u32 gameState = LD32(R10 + oToolkit_GameStatePtr);

    ST8(gameState + 9, R0);

    R3 = gameState;
    RETURN_TO_CALLER();
}

/* ── calcAngle_800117C ── */
/* calcAngle_800117C(r0, r1 = vector components as fixed-point values whose
 * meaningful part is the upper 16 bits):
 * computes the angle of that vector via the BIOS ArcTan2 call (swi 0xA) and
 * returns it in r0 as a single byte (0..255 over a full turn). The two
 * components are swapped on the way into the BIOS call (r0 gets r1's upper
 * half, r1 gets r0's), and r2 ends up holding r0's upper half, exactly as
 * the original leaves it. r1 is scratch afterwards. */
Next calcAngle_800117C(void) {
    R2 = (u32)((s32)R0 >> 16);
    R0 = (u32)((s32)R1 >> 16);
    R1 = R2;

    swi_call(0xA);  /* BIOS ArcTan2 -> r0 = angle (0x8000 = half turn) */

    R0 >>= 8;       /* rescale the 16-bit angle to a 0..255 byte */
    RETURN_TO_CALLER();
}

/* ── battle_orStateFlags5c_8001382 ── */
/* battle_orStateFlags5c_8001382(r0 = flag bits): set the given bits in the current battle
 * state's word at oBattleState_AlliancePermissionFlags.
 * Leaves r1 = battle state pointer and r2 = updated word. */
Next battle_orStateFlags5c_8001382(void) {
    u32 battleState = LD32(R10 + oToolkit_BattleStatePtr);

    R1 = battleState;
    R2 = LD32(battleState + oBattleState_AlliancePermissionFlags) | R0;
    ST32(battleState + oBattleState_AlliancePermissionFlags, R2);

    RETURN_TO_CALLER();
}

/* ── battle_getStateUnk5c_800139A ── */
/* battle_getStateUnk5c_800139A: return the value of battleState->Unk_5c.
 * (r10 holds the toolkit pointer on entry.) */
Next battle_getStateUnk5c_800139A(void) {
    u32 battleState = LD32(R10 + oToolkit_BattleStatePtr);
    R0 = LD32(battleState + oBattleState_AlliancePermissionFlags);
    RETURN_TO_CALLER();
}

/* ── battle_SetStateUnk5c_80013A2 ── */
/* battle_SetStateUnk5c_80013A2(r0 = value, r10 = toolkit):
 * store a value into the current battle state (oBattleState_AlliancePermissionFlags).
 * Returns the battle state pointer in r1. */
Next battle_SetStateUnk5c_80013A2(void) {
    u32 battle = LD32(R10 + oToolkit_BattleStatePtr);
    ST32(battle + oBattleState_AlliancePermissionFlags, R0);
    R1 = battle;
    RETURN_TO_CALLER();
}

/* ── copyWords_80014EC ── */
/* copyWords_80014EC(r0 = source, r1 = destination, r2 = byte count):
 * word-aligned memmove. Copies forwards normally, or backwards when the
 * source sits below the destination (overlapping copy). r0-r7 and lr are
 * all preserved; the flags reflect the final loop-counter subtraction. */
Next copyWords_80014EC(void) {
    u32 src = R0;
    u32 dst = R1;
    u32 size = R2;

    if ((s32)src < (s32)dst) {
        /* Destination is above the source: start from the last word and
         * walk backwards so the overlap is copied correctly. */
        size -= 4;
        src += size;
        dst += size;
        do {
            ST32(dst, LD32(src));
            src -= 4;
            dst -= 4;
            SET_FLAGS_CMP(size, 4);
            size -= 4;
        } while ((s32)size >= 0);
    } else {
        /* Safe to copy from the first word upwards. */
        do {
            ST32(dst, LD32(src));
            src += 4;
            dst += 4;
            SET_FLAGS_CMP(size, 4);
            size -= 4;
        } while ((s32)size > 0);
    }

    RETURN_TO_CALLER();
}

/* ── SeedRNG ── */
/* SeedRNG: reset the primary RNG seed to its fixed initial value. */
Next SeedRNG(void) {
    ST32(A_ePrimaryRngSeed, 0xA338244F);
    RETURN_TO_CALLER();
}

/* ── GetRNG ── */
/* GetRNG (0x0800151C): advance the primary RNG seed.
 * new seed = ((seed << 1) + (seed >> 31) + 1) ^ 0x873CA9E5, written back to
 * ePrimaryRngSeed. Leaves r0 = new seed, r1 = XOR constant, r2 = seed << 1,
 * r3 = seed >> 31; r7 is preserved (the original only borrows it as the
 * seed pointer behind its push/pop). Flags: n/z from the final EOR,
 * c/v from the "+1" add (the EOR leaves them untouched). */
#define RNG_SEED_XOR 0x873CA9E5u

Next GetRNG(void) {
    u32 seedPtr = A_ePrimaryRngSeed;

    u32 seed = LD32(seedPtr);             /* ldr r0, [r7] */

    u32 doubled = seed << 1;              /* lsl r2, r0, #1 */
    u32 topBit  = seed >> 31;             /* lsr r3, r0, #31 */
    u32 sum     = doubled + topBit;       /* add r0, r2, r3 (flags overwritten below) */
    u32 bumped  = sum + 1;                /* add r0, #1 */
    SET_FLAGS_ADD(sum, 1);

    u32 next = bumped ^ RNG_SEED_XOR;     /* eor r0, r1 */
    SET_FLAGS_NZ(next);

    ST32(seedPtr, next);                  /* str r0, [r7] */

    R0 = next;
    R1 = RNG_SEED_XOR;
    R2 = doubled;
    R3 = topBit;
    RETURN_TO_CALLER();
}

#undef RNG_SEED_XOR

/* ── GetPositiveSignedRNG ── */
/* GetPositiveSignedRNG: advance the primary RNG seed (ePrimaryRngSeed).
 *
 * The seed is rotated left by one bit, incremented by one, XORed with a
 * fixed constant and stored back.  The returned value is the new seed with
 * its sign bit cleared, i.e. always non-negative (the LSL #1 / LSR #1 pair
 * simply clears bit 31 and drops the old bit 31 into the carry flag — which
 * is bit 0 of the shifted operand, hence always 0 here).
 *
 * Outputs: r0 = new seed with bit 31 cleared
 *          r2 = old seed << 1, r3 = old seed >> 31 (rotation temporaries)
 *          c  = 0 (bit shifted out of the final LSR #1 is bit 0 of seed<<1)
 *          v  = 0 (cleared by the final LSR #1)
 * Clobbers: nz, r1
 * Preserves: r7 (pushed/popped by the original) */
Next GetPositiveSignedRNG(void) {
    u32 seed = LD32(A_ePrimaryRngSeed);

    /* rotate the seed left by one bit, then increment it */
    u32 rotated = (seed << 1) | (seed >> 31);
    rotated = rotated + 1;

    u32 newSeed = rotated ^ 0x873CA9E5;
    ST32(A_ePrimaryRngSeed, newSeed);

    R2 = seed << 1;
    R3 = seed >> 31;

    /* LSL #1 followed by LSR #1: clear the sign bit (the LSR's shifted-out
     * bit — and therefore the carry flag — is bit 0 of seed<<1, i.e. 0) */
    u32 result = (newSeed << 1) >> 1;
    R0 = result;
    SET_FLAGS_NZ(result);
    cpu.c = 0;
    cpu.v = 0;

    RETURN_TO_CALLER();
}

/* ── GetRNGSecondary ── */
/* GetRNGSecondary: advance the secondary RNG seed (eSecondaryRngSeed) by one step:
 *   seed = ((seed << 1) + (seed >> 31) + 1) ^ 0x873CA9E5
 * The new seed is left in r0; r1-r3 hold intermediates from the original's
 * register allocation. r7 (and lr) are preserved. */
Next GetRNGSecondary(void) {
    u32 seed = LD32(A_eSecondaryRngSeed);
    u32 doubled = seed << 1;   /* lsl r2, r0, #1 */
    u32 carry   = seed >> 31;  /* lsr r3, r0, #31 */
    u32 next    = doubled + carry;

    SET_FLAGS_ADD(next, 1);    /* adds r0, #1 — sets c/v */
    next = next + 1;
    next ^= 0x873CA9E5;        /* eor r0, r1 — sets n/z, leaves c/v */
    SET_FLAGS_NZ(next);

    ST32(A_eSecondaryRngSeed, next);

    R0 = next;
    R1 = 0x873CA9E5;
    R2 = doubled;
    R3 = carry;
    RETURN_TO_CALLER();
}

/* ── GetPositiveSignedRNGSecondary ── */
/* GetPositiveSignedRNGSecondary: advance the secondary RNG seed and return it
 * with the sign bit cleared, so callers always get a non-negative value.
 *   r0 = new positive seed
 *   r2 = old seed << 1, r3 = old seed >> 31 (intermediates kept for callers)
 *   r1 is scratch; r7 is preserved (the original saves/restores it).
 */
Next GetPositiveSignedRNGSecondary(void) {
    u32 *seedPtr = (u32 *)A_eSecondaryRngSeed;
    u32 seed = *seedPtr;

    /* seed = ((seed * 2) + carry-out) + 1, then XOR the RNG constant */
    R2 = seed << 1;
    R3 = seed >> 31;
    seed = (R2 + R3) + 1;
    seed ^= 0x873CA9E5;
    *seedPtr = seed;

    /* Clear the top bit so the result is a positive signed value */
    R0 = (seed << 1) >> 1;

    RETURN_TO_CALLER();
}

/* ── bg_ClearTilesAndReloadGraphics_80015B4 ── */
/* bg_ClearTilesAndReloadGraphics_80015B4: clear the BG tile VRAM area (0x600E000..0x600FFFF) and rebuild it.
 * Takes no real arguments; r2/r3/r10 are untouched pass-through state. */
Next bg_ClearTilesAndReloadGraphics_80015B4(void) {
    /* Fill the BG tile IDs region in VRAM with zeros, 8 words at a time. */
    R0 = A_vBGTileIds;
    R1 = 0x2000;
    GUEST_CALL(ZeroFillByEightWords);

    /* Reset the palette/graphics block at 0x30025c0. */
    GUEST_CALL(ZeroFillGFX30025c0);

    /* Reload the BG tile graphics from ROM. */
    GUEST_CALL(copyMemory_8001850);

    RETURN_TO_CALLER();
}

/* ── copyToVRAMAndClear_iBGTileIdBlocks_Ptr ── */
/* copyToVRAMAndClear_iBGTileIdBlocks_Ptr: 080015D0-080015FC THUMB, bn6f asm00_0.s:2851
 * inputs:  r3 r10 lr   outputs: -   clobbers: nz c v r0 r1 r2 lr   preserved: r3
 *
 * Uploads the toolkit's iBG tile-id block table to the BG tile-id area of VRAM
 * (0x0600E000, 0x2000 bytes), then resets the in-memory table to 0x2FF
 * ("no tile" entries) so the next frame starts from a clean state.
 */
Next copyToVRAMAndClear_iBGTileIdBlocks_Ptr(void) {
    u32 *tileIdBlocks = (u32 *)LD32(R10 + oToolkit_iBGTileIdBlocks_Ptr);

    /* Copy the current tile-id block table into VRAM. */
    R0 = (u32)tileIdBlocks;
    R1 = A_vBGTileIds;      /* 0x0600E000 */
    R2 = 0x2000;
    GUEST_CALL(CopyByEightWords);

    /* Clear the in-memory table, marking every entry as 0x2FF. */
    R0 = (u32)tileIdBlocks;
    R1 = 0x800;
    R2 = 0x2FF02FF;
    GUEST_CALL(FillByEightWords);

    RETURN_TO_CALLER();
}

/* ── toolkit_applyOverlayPalette_80015FC ── */
/* toolkit_applyOverlayPalette_80015FC: copies an 8-byte palette entry from the ROM table at
 * byte_8001618 into the toolkit render-info slot (offset +4). The
 * entry index is r0; r10 holds the toolkit pointer (the output goes
 * into the render-info write area). */
static void apply_overlay_palette(u32 toolkit, u32 entry_index,
                                  u32 *out_render_info_post) {
    u32 entry_addr = A_byte_8001618 + (entry_index << 3);
    u32 render_info = LD32(toolkit + oToolkit_RenderInfoPtr) + 4;
    ST32(render_info,     LD32(entry_addr));
    ST32(render_info + 4, LD32(entry_addr + 4));
    *out_render_info_post = render_info;
}

Next toolkit_applyOverlayPalette_80015FC(void) {
    u32 render_info_post;
    apply_overlay_palette(R10, R0, &render_info_post);
    R2 = render_info_post;
    R3 = R10;
    SET_FLAGS_ADD(render_info_post - 4, 4);
    RETURN_TO_CALLER();
}

/* ── map_lookupMapIdByGroupAndNumber_8001708 ── */
/* map_lookupMapIdByGroupAndNumber_8001708(R0 = map group, R1 = map number):
 * Selects the real-world group table for groups below INTERNET_MAP_GROUP_START
 * and the internet table for the rest (subtracting the base so the index fits),
 * then loads the byte for (group, number) and hands it to toolkit_applyOverlayPalette_80015FC.
 * Flags and r2/r3 on return are whatever toolkit_applyOverlayPalette_80015FC leaves. */
Next map_lookupMapIdByGroupAndNumber_8001708(void) {
    u32 group = R0;
    u32 table;

    if ((s32)group >= INTERNET_MAP_GROUP_START) {
        table = A_off_8033878;              /* [const u8 *; REAL_WORLD_NUM_GROUPS] for internet groups */
        group -= INTERNET_MAP_GROUP_START;
    } else {
        table = A_off_803385C;              /* [const u8 *; REAL_WORLD_NUM_GROUPS] for real-world groups */
    }

    /* Each group entry is a pointer to a per-map-number byte. */
    R3 = LD32(table + group * 4) + R1;
    R0 = LD8(R3);

    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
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
static u32 render_display_registers(u32 tk) {
    /* RenderInfo holds the cached DISPCNT, BG0CTL, mosaic, etc. */
    u32 ri = LD32(tk + oToolkit_RenderInfoPtr);

    /* Mosaic size (halfword at RenderInfo+2) -> MOSAIC register */
    ST16(A_MosaicSize, LD16(ri + oRenderInfo_MosaicSize));

    /* BG0 control block: 0x38 bytes starting at RenderInfo+4 */
    call_copy_words(ri + 4, A_BG0Control, 0x38);

    /* Window0 horizontal dimensions: 12 halfwords from toolkit's window table */
    call_copy_halfwords(LD32(tk + oToolkit_Unk200f3a0_Ptr),
                        A_Window0HorizontalDimensions, 0xc);

    /* Color-special-effects selection: word + halfword fade coefficient */
    u32 fx = LD32(tk + oToolkit_Unk2009740_Ptr);
    ST32(A_ColorSpecialEffectsSelection,     LD32(fx));
    ST16(A_ColorSpecialEffectsSelection + 4, LD16(fx + 4));

    /* DISPCNT low halfword from the render-info header */
    ST16(A_LCDControl, LD16(ri));

    return ri;
}

/* render_flushDisplayRegisters_800172C(r10 = Toolkit) -> v from (render_info + 4) */
Next render_flushDisplayRegisters_800172C(void) {
    u32 ri = render_display_registers(R10);
    SET_FLAGS_ADD(ri, 4);
    RETURN_TO_CALLER();
}

/* ── SetRenderInfoLCDControl ── */
/* SetRenderInfoLCDControl(r0 = LCD control value, r10 = toolkit):
 * store the halfword into the render info's LCD control field.
 * Returns the render info pointer in r1. */

/* offset of the render-info pointer within the toolkit struct */
#define oToolkit_RenderInfoPtr 8

Next SetRenderInfoLCDControl(void) {
    u32 renderInfo = LD32(R10 + oToolkit_RenderInfoPtr);
    ST16(renderInfo, R0);
    R1 = renderInfo;
    RETURN_TO_CALLER();
}

/* ── GetRenderInfoLCDControl ── */
/* GetRenderInfoLCDControl: read the LCD control value (u16) that the render
 * info block tracks; the toolkit pointer comes in via r10.
 * (Offset 8 in the toolkit struct is its RenderInfo pointer; field 0x00 of
 * RenderInfo is the LCD control halfword.) */
Next GetRenderInfoLCDControl(void) {
    u32 renderInfo = LD32(R10 + 8 /* oToolkit_RenderInfoPtr */);

    R0 = LD16(renderInfo + 0 /* oRenderInfo_LCDControl */);
    RETURN_TO_CALLER();
}

/* ── renderInfo_8001788 ── */
/* renderInfo_8001788: zero out the sprite attribute fields of the toolkit's
 * RenderInfo block (r10 = toolkit pointer). The pointer sits at offset 8 in
 * the toolkit struct (the disassembly's RenderInfoPtr slot). Clears every
 * halfword counter/offset used when building the render list, so the next
 * frame starts clean. */
Next renderInfo_8001788(void) {
    u32 renderInfo = LD32(R10 + 8);

    ST16(renderInfo + oRenderInfo_RenderEntryCountA, 0);
    ST16(renderInfo + oRenderInfo_RenderEntryCountB, 0);
    ST16(renderInfo + oRenderInfo_BGScrollXOffset, 0);
    ST16(renderInfo + oRenderInfo_BGScrollY, 0);
    ST16(renderInfo + oRenderInfo_BG1ScrollXAlt, 0);
    ST16(renderInfo + oRenderInfo_BGScrollY2, 0);
    /* the original writes 0x1A before 0x18; the order has no visible effect */
    ST16(renderInfo + oRenderInfo_BG3ScrollY, 0);
    ST16(renderInfo + oRenderInfo_BG2ScrollX, 0);

    RETURN_TO_CALLER();
}

/* ── renderInfo_80017A0 ── */
/* renderInfo_80017A0: clear the halfword render-info counter (offset 2) of the
 * render info block pointed to by the current toolkit's field at offset 8.
 * Inputs: r10 = toolkit. Outputs: r1 = 0. */
Next renderInfo_80017A0(void) {
    u32 renderInfo = LD32(R10 + 8 /* oToolkit_RenderInfoPtr */);
    R1 = 0;
    ST16(renderInfo + 2 /* oRenderInfo_MosaicSize */, R1);
    RETURN_TO_CALLER();
}

/* ── zeroFillVRAM ── */
/* zeroFillVRAM: clear all of VRAM by zeroing it in four chunks.
 * BG modes use 0x6000000-0x600BFFF (0x40 units each), and the last
 * chunk 0x600C000-0x600DFFF (0x20 units). Leaves r1 = 0x20. */
Next zeroFillVRAM(void) {
    struct { u32 addr; u32 size; } chunks[4] = {
        { A_vram_6000000, 0x40 },
        { 0x6004000,      0x40 },
        { 0x6008000,      0x40 },
        { 0x600C000,      0x20 },
    };

    for (int i = 0; i < 4; i++) {
        R0 = chunks[i].addr;
        R1 = chunks[i].size;
        GUEST_CALL(ZeroFillByEightWords);
    }

    R0 = chunks[3].addr;
    R1 = chunks[3].size;
    RETURN_TO_CALLER();
}

/* ── ZeroFill_byte_3001960 ── */
/* ZeroFill_byte_3001960: clear the 4-byte palette buffer at palette_3001960
 * by filling 2 halfwords. r2/r3 pass through untouched; r1 and the carry/
 * overflow flags are left exactly as ZeroFillByHalfword leaves them. */
Next ZeroFill_byte_3001960(void) {
    R0 = A_palette_3001960;
    R1 = 2;
    GUEST_CALL(ZeroFillByHalfword);
    RETURN_TO_CALLER();
}

/* ── main_zeroFill_80017EC ── */
/* main_zeroFill_80017EC:
 * Clear the 2-halfword palette buffer at palette_3001960 and the 2-halfword
 * block at 0x5000000 (BG palette memory), halfword by halfword.
 * r2 and r3 are preserved; r3 is the output value. */
Next main_zeroFill_80017EC(void) {
    R0 = A_palette_3001960;
    R1 = 2;
    GUEST_CALL(ZeroFillByHalfword);

    R0 = 0x5000000;
    R1 = 2;
    GUEST_CALL(ZeroFillByHalfword);

    RETURN_TO_CALLER();
}

/* ── copyPalletesToIWRAM_8001808 ── */
/* copyPalletesToIWRAM_8001808:
 * Copy the game's palette table (iPalette3001B60, 0x200 bytes) to the BG
 * palette memory at 0x5000000. r3 is preserved; r0-r2 are scratch. */
Next copyPalletesToIWRAM_8001808(void) {
    R0 = A_iPalette3001B60;   /* source: palette data */
    R1 = 0x5000000;           /* dest: BG palette RAM */
    R2 = 0x20 << 4;           /* size: 0x200 bytes */
    GUEST_CALL(CopyByEightWords);
    RETURN_TO_CALLER();
}

/* ── zeroFill_e2009740 ── */
/* zeroFill_e2009740:
 * Clear the 8-byte scratch struct pointed to by the toolkit's Unk2009740 pointer.
 * Reads the toolkit pointer from the register the caller provides in r10. */
Next zeroFill_e2009740(void) {
    R2 = R10;
    R0 = LD32(R2 + oToolkit_Unk2009740_Ptr);
    R1 = 8;
    GUEST_CALL(ZeroFillByWord);
    RETURN_TO_CALLER();
}

/* ── zeroFill_e200F3A0 ── */
/* zeroFill_e200F3A0: zero-fill the 12-byte block pointed to by the toolkit's
 * oToolkit_Unk200f3a0_Ptr field. As a side effect r2 is left holding the
 * toolkit pointer (r10), r3 passes through unchanged. */
Next zeroFill_e200F3A0(void) {
    u32 block = LD32(R10 + oToolkit_Unk200f3a0_Ptr);

    R2 = R10;
    R0 = block;
    R1 = 12; /* bytes to clear */
    GUEST_CALL(ZeroFillByWord);

    RETURN_TO_CALLER();
}

/* ── ZeroFillGFX30025c0 ── */
/* ZeroFillGFX30025c0 (0800183C): zero out the BG tile ID block buffer.
 * R10 is the toolkit pointer; the buffer address comes from its
 * oToolkit_iBGTileIdBlocks_Ptr field and 0x2000 bytes are cleared.
 * R2/R3 pass through untouched; R1 ends as 0x2000 and the flags are
 * whatever ZeroFillByEightWords left behind. */
Next ZeroFillGFX30025c0(void) {
    R0 = LD32(R10 + oToolkit_iBGTileIdBlocks_Ptr);
    R1 = 0x2000;
    GUEST_CALL(ZeroFillByEightWords);
    RETURN_TO_CALLER();
}

/* ── copyMemory_8001850 ── */
/* copyMemory_8001850:
 * Loads two fixed data blocks with CopyByEightWords:
 *   - 0x800 bytes from dword_86A5520 into VRAM at 0x600D400
 *   - 0x20 bytes from byte_86BEC80 into IWRAM at unk_3001B40
 * Leaves R1/R2/flags as CopyByEightWords left them; R3 is untouched. */
Next copyMemory_8001850(void) {
    R0 = A_dword_86A5520;
    R1 = 0x600D400;
    R2 = 0x800;
    GUEST_CALL(CopyByEightWords);

    R0 = A_byte_86BEC80;
    R1 = A_unk_3001B40;
    R2 = 0x20;
    GUEST_CALL(CopyByEightWords);

    RETURN_TO_CALLER();
}

/* ── bgmap_WriteTileIdAtBlock_800187C ── */
/* bgmap_WriteTileIdAtBlock_800187C(r0 = tile x, r1 = tile y, r2 = 32x32-tile block index, r3 = tile id):
 * Store one tile id (16-bit) into the BG tile-id map at the given position.
 * Address = blocks_base + x*2 + y*64 + block*2048 (each block is a 32x32
 * halfword map, one map row is 32*2 = 64 bytes).
 * Leaves r0 = map offset, r1 = write address, r2 = block*2048, and the
 * nz/c/v flags from the address addition (as the original's ADDS does). */
Next bgmap_WriteTileIdAtBlock_800187C(void) {
    u32 xOff = R0 << 1;
    u32 yOff = R1 << 6;

    R2 = R2 << 11;              /* block offset; r2 is left shifted, like the original */
    R0 = xOff + yOff + R2;      /* total byte offset into the tile-id blocks */

    u32 base = LD32(R10 + oToolkit_iBGTileIdBlocks_Ptr);
    SET_FLAGS_ADD(base, R0);
    R1 = base + R0;

    ST16(R1, R3);
    RETURN_TO_CALLER();
}

/* ── sub_8001890 ── */
/* Copies a block of 16-bit tile IDs from a source buffer into the BG tile-ID map.
 *
 * tileX, tileY and layer select the top-left destination: the map base for the
 * layer, plus tileX * 2 bytes, plus tileY * 64 bytes (one 32-tile row per tileY).
 * Each row copies `width` halfwords (at least one) from `src`, then the
 * destination moves down one 64-byte row. The loop runs `rows` times
 * (at least once). */
typedef struct {
    u32 tile_x2;     /* tileX << 1 (the original's r0 after the shift) */
    u32 row_dst;     /* destination of the last row + 0x40 (the original's r1) */
    u32 col_reset;   /* 0 (the original's r2 after the loop) */
    u32 src_end;     /* source pointer after the last copy (the original's r3) */
    u32 rows_left;   /* rows count after the last decrement, used for the flags */
} BgCopyResult;

static BgCopyResult copy_tile_block(u32 tileX, u32 tileY, u32 layer, u32 src,
                                    u32 width, u32 rows, u32 toolkit) {
    BgCopyResult res;
    u32 row_start = LD32(toolkit + oToolkit_iBGTileIdBlocks_Ptr);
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

/* sub_8001890(r0 = tileX, r1 = tileY, r2 = layer, r3 = src, r4 = width,
 *             r5 = rows, r10 = toolkit) -> r0..r3, flags from (rows_left - 0) */
Next sub_8001890(void) {
    BgCopyResult res = copy_tile_block(R0, R1, R2, R3, R4, R5, R10);
    R0 = res.tile_x2;
    R1 = res.row_dst;
    R2 = res.col_reset;
    R3 = res.src_end;
    SET_FLAGS_CMP(res.rows_left, 0);
    RETURN_TO_CALLER();
}

/* ── bg_writeTileIdRow_80018E0 ── */
/* Result of bg_writeTileIdRow_80018E0: the values the original leaves in r0-r4.
 * r6/r7 are pushed/popped by the original, so they need no handling here. */
typedef struct {
    u32 x;        /* r0: column just past the last tile written, wrapped to the row */
    u32 mask;     /* r1: always 0x1F, the column mask used by the loop */
    u32 blockOff; /* r2: original r2 << 11, byte offset of the selected tile-id block */
    u32 src;      /* r3: source pointer advanced past the copied halfwords */
    s32 count;    /* r4: loop counter after the run; the final CMP r4,#0 sets the flags */
} BgRowWrite;

/* Copy a horizontal run of tile ids into one of the game's 32x32 BG tile-id
 * maps (r10 -> toolkit -> iBGTileIdBlocks array). `layer` picks the 0x800-byte
 * block (32x32 u16 entries), `y` the row (64 bytes per row), `x` the starting
 * column. Columns wrap at 32 (mask 0x1F), so a run longer than a row continues
 * on the same row from its left edge. Always writes at least one tile, matching
 * the original's do-while (a non-positive count decrements once and stops). */
static BgRowWrite bg_write_tile_row(u32 x, u32 y, u32 layer, u32 src, s32 count, u32 toolkit)
{
    u32 block = LD32(toolkit + oToolkit_iBGTileIdBlocks_Ptr);
    u32 dst = block + (layer << 11) + (y << 6);

    x &= 0x1F;
    do {
        ST16(dst + (x << 1), LD16(src));
        x = (x + 1) & 0x1F;
        src += 2;
        count--;
    } while (count > 0);

    BgRowWrite out;
    out.x = x;
    out.mask = 0x1F;
    out.blockOff = layer << 11;
    out.src = src;
    out.count = count;
    return out;
}

/* bg_writeTileIdRow_80018E0(r0 = start column, r1 = row, r2 = tile-id block, r3 = source tile
 * ids, r4 = count, r10 = toolkit) -> r0-r4, flags from the final CMP r4,#0 */
Next bg_writeTileIdRow_80018E0(void) {
    BgRowWrite out = bg_write_tile_row(R0, R1, R2, R3, (s32)R4, R10);
    R0 = out.x;
    R1 = out.mask;
    R2 = out.blockOff;
    R3 = out.src;
    R4 = out.count;
    SET_FLAGS_CMP(out.count, 0);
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
    u16 value = (u16)(tile | (palette << 12));
    s32 stride = (s32)(pairs << 2);   /* byte offset from top row to bottom row */
    u32 covered = 0;                  /* bytes written so far; not reset between row passes */
    bool more_rows;

    do {
        do {
            ST16(dest, value);
            ST16(dest + 2, (u16)(value + 1));
            ST16(dest + (u32)stride, (u16)(value + 2));
            ST16(dest + (u32)stride + 2, (u16)(value + 3));
            value = (u16)(value + 4);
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
/* SetBGScrollCallbacks(r0 = scroll callback 0, r1 = scroll callback 1,
 *                      r2 = hblank callback):
 * Installs a set of BG scroll callbacks into the eBGScrollCallbacks table
 * (Callback0 at +0, HBlankCallback at +4, Callback1 at +8) and registers the
 * hblank callback as the handler for IRQ 4 (hblank). If callback 0 is NULL,
 * nothing is stored and the interrupt is left alone. On return, r2 still
 * holds the hblank callback and r3 holds the callbacks table address (when
 * the callbacks were installed); c/v are left as the last flag-setting step
 * (the early-out `tst` leaves them untouched). */
Next SetBGScrollCallbacks(void) {
    SET_FLAGS_NZ(R0); /* tst r0, r0 */

    if (R0 != 0) {
        u32 callbacks = A_eBGScrollCallbacks;

        ST32(callbacks, R0);      /* oBGScrollCallbacks_Callback0     */
        ST32(callbacks + 8, R1);  /* oBGScrollCallbacks_Callback1     */
        ST32(callbacks + 4, R2);  /* oBGScrollCallbacks_HBlankCallback */
        R3 = callbacks;

        /* Re-hook interrupt 4 (hblank) to the hblank callback.
         * `mov r1, r2` decodes as adds r1, r2, #0, so it sets flags. */
        R0 = 4;
        R1 = R2;
        SET_FLAGS_ADD(R2, 0);

        GUEST_CALL(SetInterruptCallback);
    }
    RETURN_TO_CALLER();
}

/* ── SetDummyBGScrollCallbacks ── */
/* Field offsets within the BG scroll callback table (rooted at 0x200A880).
 * The lifter only exports the table's base symbol, so spell the strides out. */
#define oBGScrollCallbacks_Callback0      0
#define oBGScrollCallbacks_HBlankCallback 4
#define oBGScrollCallbacks_Callback1      8

/* SetDummyBGScrollCallbacks: install no-op handlers for the BG scroll engine
 * (both per-frame callbacks) and for HBlank, then point the HBlank interrupt
 * slot at the dummy handler. Used on screens that manage their own BG updates.
 * Outputs: r1 = HBlank dummy handler, r2 = callback table (as left by the
 * interrupt dispatcher), lr = return link of the SetInterruptCallback call. */
Next SetDummyBGScrollCallbacks(void) {
    u32 callbacks = A_eBGScrollCallbacks;
    u32 bgDummy = A_nullsub_39 | 1;      /* Thumb entry addresses, hence |1 */
    u32 hblankDummy = A_nullsub_38 | 1;

    ST32(callbacks + oBGScrollCallbacks_Callback0, bgDummy);
    ST32(callbacks + oBGScrollCallbacks_Callback1, bgDummy);
    ST32(callbacks + oBGScrollCallbacks_HBlankCallback, hblankDummy);

    R0 = 4; /* interrupt slot: HBlank */
    R1 = hblankDummy;
    R2 = callbacks;
    GUEST_CALL(SetInterruptCallback);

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
    u32 tableBase = A_eBGScrollCallbacks;
    u32 handler = LD32(tableBase + oBGScrollCallbacks_Callback0);
    call_bg_scroll_handler(handler, tableBase);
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
/* Field offsets used here (not present in game.h for this build). */
#define oBGScrollCBCounters_Counter0 0
#define oBGScrollCBCounters_Counter1 4
#define oToolkit_RenderInfoPtr       8

/* BGScrollCB_BG1Diagonal3to2Scroll (0x080019B4):
 * Scroll callback for BG1 on the "diagonal 3-to-2" pattern. Both scroll
 * counters are advanced (counter0 by 8, counter1 by 4), each is divided by
 * 16, and the results are written to the render info as the new BG1 scroll
 * offsets. Leaves r1 = render info pointer, r2/r3 = new scroll values and
 * the flags as the final LSR/SUBS of the original leave them. */
Next BGScrollCB_BG1Diagonal3to2Scroll(void) {
    u32 counters = A_eBGScrollCBCounters;

    /* Horizontal counter: -= 8 (no flag update), store, then /16. */
    u32 counter0 = LD32(counters + oBGScrollCBCounters_Counter0);
    counter0 -= 8;
    ST32(counters + oBGScrollCBCounters_Counter0, counter0);
    u32 scrollX = counter0 >> 4;

    /* Vertical counter: -= 4 (SUBS sets N/Z/C/V), store, then /16. */
    u32 counter1 = LD32(counters + oBGScrollCBCounters_Counter1);
    SET_FLAGS_CMP(counter1, 4); /* N/Z/C/V of the subtraction */
    counter1 -= 4;
    ST32(counters + oBGScrollCBCounters_Counter1, counter1);
    u32 scrollY = counter1 >> 4;

    /* The LSR #4 re-set C to the last bit shifted out (bit 3 of the
     * post-subtraction value) and updated N/Z from the result; V is left
     * as the SUBS left it. */
    cpu.c = (counter1 >> 3) & 1;
    SET_FLAGS_NZ(scrollY);

    /* r1 = toolkit render info pointer; store both scroll values there. */
    u32 renderInfo = LD32(R10 + oToolkit_RenderInfoPtr);
    ST16(renderInfo + oRenderInfo_BGScrollXOffset, scrollX);
    ST16(renderInfo + oRenderInfo_BGScrollY, scrollY);

    R1 = renderInfo;
    R2 = scrollX;
    R3 = scrollY;
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3Diagonal3to2Scroll ── */
/* BGScrollCB_BG3Diagonal3to2Scroll: per-frame scroll callback for the BG3 layer
 * during the "diagonal 3-to-2" scroll. Two fixed-point counters (4 fractional
 * bits) count down at different rates -- counter0 by 8, counter1 by 4 -- and
 * their whole-pixel parts (value >> 4) are stored as the BG3 scroll offsets.
 *
 * Flags out: N/Z from `counter1 >> 4`, C from bit 3 of counter1 (the bit shifted
 * out by the final `lsr r3, r3, #4`), V from the `subs r3, #4` subtraction.
 * r1-r3 out: r1 = render info pointer, r2 = X offset, r3 = Y offset. */
Next BGScrollCB_BG3Diagonal3to2Scroll(void) {
    u32 counters = A_eBGScrollCBCounters;

    /* Step both scroll counters down for this frame. */
    u32 counter0 = LD32(counters) - 8;
    ST32(counters, counter0);

    u32 counter1 = LD32(counters + 4) - 4;
    ST32(counters + 4, counter1);

    /* Fixed-point: take the upper 4 bits as the whole-pixel offsets. */
    u32 offsetX = counter0 >> 4;
    u32 offsetY = counter1 >> 4;

    u32 renderInfo = LD32(R10 + 8);
    ST16(renderInfo + oRenderInfo_BG2ScrollX, offsetX);
    ST16(renderInfo + oRenderInfo_BG3ScrollY, offsetY);

    R1 = renderInfo;
    R2 = offsetX;
    R3 = offsetY;

    /* Final flags are those of `lsr r3, r3, #4` (N/Z from the shifted value,
     * C = bit shifted out), with V carried over from `subs r3, #4`
     * (overflow only when counter1 is in [0x80000000, 0x80000003]). */
    SET_FLAGS_NZ(offsetY);
    cpu.c = (counter1 >> 3) & 1;
    cpu.v = (counter1 >= 0x80000000u && counter1 < 0x80000004u);

    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1UpScroll ── */
/* Scroll BG1 upward by one step: decrement the scroll counter by 4 and
 * publish the counter divided by 16 as the BG1 vertical scroll.
 * toolkit: the Toolkit pointer, which holds the render info pointer. */
static void scroll_bg1_up(u32 toolkit) {
    u32 counters = A_eBGScrollCBCounters;
    u32 counter = LD32(counters + oBGScrollCBCounters_Counter0) - 4;
    ST32(counters + oBGScrollCBCounters_Counter0, counter);

    u32 render_info = LD32(toolkit + oToolkit_RenderInfoPtr);
    ST16(render_info + oRenderInfo_BGScrollY, (u16)(counter >> 4));
}

/* BGScrollCB_BG1UpScroll: inputs r10 (Toolkit), lr; no outputs. */
Next BGScrollCB_BG1UpScroll(void) {
    scroll_bg1_up(R10);
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3UpScroll ── */
/* Step the BG3 scroll counter down by 4, then publish counter / 16 as the
 * BG3 vertical scroll in the render info of the toolkit. */
static void scroll_bg3_up(u32 toolkit) {
    u32 counter_addr = A_eBGScrollCBCounters + oBGScrollCBCounters_Counter0;
    u32 counter = LD32(counter_addr) - 4;
    ST32(counter_addr, counter);

    u32 render_info = LD32(toolkit + oToolkit_RenderInfoPtr);
    ST16(render_info + oRenderInfo_BG3ScrollY, (u16)(counter >> 4));
}

/* BGScrollCB_BG3UpScroll(r10 = toolkit) -> no register outputs */
Next BGScrollCB_BG3UpScroll(void) {
    scroll_bg3_up(R10);
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3FastLeftScroll ── */
/* BG3 fast left-scroll callback: advance the shared BG scroll counter by 8 and
 * feed the top 16 bits of it into RenderInfo.Unk_18 for the BG3 layer. */
static void bg3_fast_left_scroll(u32 toolkit) {
    u32 counter = LD32(A_eBGScrollCBCounters + oBGScrollCBCounters_Counter0);
    counter -= 8;
    ST32(A_eBGScrollCBCounters + oBGScrollCBCounters_Counter0, counter);

    u32 render_info = LD32(toolkit + oToolkit_RenderInfoPtr);
    ST16(render_info + oRenderInfo_BG2ScrollX, counter >> 4);
}

Next BGScrollCB_BG3FastLeftScroll(void) {
    bg3_fast_left_scroll(R10);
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
/* zeroFill_e20094C0: clear the eGFXAnimStates block (0x1B0 bytes) to zero.
 * Inputs/outputs r2/r3 pass through untouched. */
Next zeroFill_e20094C0(void) {
    R0 = A_eGFXAnimStates;
    R1 = 0x1B0;
    GUEST_CALL(ZeroFillByWord);
    RETURN_TO_CALLER();
}

/* ── TerminateGFXAnim ── */
/* TerminateGFXAnim(r0 = eGFXAnimState index):
 * Marks the given graphics-animation state as inactive (clears its state
 * byte) and tears down the palette transform associated with that slot.
 * The animation index is passed on unchanged to
 * Terminate_ePalette20097a0_Transform; its r1/r2 results and carry/overflow
 * flags are handed straight back to our caller. r4-r7 are preserved. */
Next TerminateGFXAnim(void) {
    u32 animIndex = R0;

    /* state entry for this animation = eGFXAnimStates[index] */
    u32 state = A_eGFXAnimStates + animIndex * oGFXAnimState_Size;
    ST8(state, 0); /* clear the state byte: animation no longer running */

    R0 = animIndex;
    GUEST_CALL(Terminate_ePalette20097a0_Transform);

    RETURN_TO_CALLER();
}

/* ── IsGFXAnimActive ── */
/* IsGFXAnimActive(r0 = animation slot index):
 * Test the state byte of the given graphics animation slot and set the
 * Z/N flags from it, so callers can branch on "animation active".
 * r4-r7 are preserved untouched; r0-r1 are scratch. */
Next IsGFXAnimActive(void) {
    u32 state = LD8(A_eGFXAnimStates + oGFXAnimState_Size * R0);
    SET_FLAGS_NZ(state);
    RETURN_TO_CALLER();
}

/* ── sprite_QueueAnimFrameGfxUpload_8001C44 ── */
/* sprite_QueueAnimFrameGfxUpload_8001C44(r0 = pointer to next anim data ptr, r7 = GFXAnimState):
 * Queue an 8-word-aligned VRAM transfer that uploads this animation frame's
 * graphics: source is (*r0) (GFXAnimData.ParamNext), destination and size
 * come from the anim state's Param0/Param1 slots. */
Next sprite_QueueAnimFrameGfxUpload_8001C44(void) {
    u32 gfxSrc = LD32(R0);                            /* GFXAnimData.ParamNext */
    u32 gfxDest = LD32(R7 + oGFXAnimState_Param0);    /* VRAM destination */
    u32 gfxSize = LD32(R7 + oGFXAnimState_Param1);    /* transfer size */

    R0 = gfxSrc;
    R1 = gfxDest;
    R2 = gfxSize;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);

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
static struct gfx_anim_result render_anim_tile_sheet(u32 anim_data, u32 state,
                                                     u32 entry_r4, u32 entry_r7) {
    /* u16 tile descriptors of the frame to draw */
    u32 entry_list = LD32(anim_data);

    /* EWRAM scratch buffer selected by the state's Param3 slot index */
    u32 slot = LD8(state + oGFXAnimState_Param3);
    u32 scratch = LD32(A_off_8001AB8 + (slot << 2));

    /* base address of this animation's tile graphics */
    u32 tile_base = LD32(state + oGFXAnimState_Param0);

    u32 entry_count = LD8(state + oGFXAnimState_Param2);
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
                          entry_list, state);

        scratch += 0x20;    /* one tile (32 bytes) of scratch per entry */
        byte_off += 2;
    } while ((s32)byte_off < (s32)list_bytes);

    /* Queue the copy of the finished scratch sheet. The original re-reads the
     * slot index here, so a handler may have updated the state in the meantime. */
    u32 copy_src = LD32(A_off_8001AB8 + (LD8(state + oGFXAnimState_Param3) << 2));
    u32 copy_dest = LD32(state + oGFXAnimState_Param1);
    u32 copy_size = LD8(state + oGFXAnimState_Param2) << 5;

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

/* ── sub_8001D64 ── */
/* sub_8001D64(r4 = source, r5 = destination):
 * copy a block of 8 words (0x20 bytes) from source to destination.
 * r0 = the last word copied (the value at source + 0x1C). */
Next sub_8001D64(void) {
    u32 src = R4;
    u32 dst = R5;

    for (u32 i = 0; i < 8; i++) {
        ST32(dst + i * 4, LD32(src + i * 4));
    }

    R0 = LD32(src + 7 * 4);
    RETURN_TO_CALLER();
}

/* ── copyStruct_64bytes_8002000 ── */
/* Copy 16 words (64 bytes) from src to dst. Returns the last word copied. */
static u32 copy_64_bytes(u32 dst, u32 src) {
    for (u32 off = 0; off < 0x40; off += 4)
        ST32(dst + off, LD32(src + off));
    return LD32(src + 0x3C);
}

Next copyStruct_64bytes_8002000(void) {
    R0 = copy_64_bytes(R5, R4);
    RETURN_TO_CALLER();
}

/* ── sprite_gfxAnimState_GotoNext_8002310 ── */
/* sprite_gfxAnimState_GotoNext_8002310(r0 = &GFXAnimData.ParamNext, r4/r5/r6 = scratch passed through,
 * r7 = GFXAnimState):
 * Advance an animation state to its "next" animation: read the linked
 * GFXAnimData slot (top bit cleared as a flag/mask), gather the state's
 * parameters, and hand everything to sub_8002378 to install the new
 * animation. All argument registers are consumed by the callee; r4-r7 are
 * preserved for our caller (the original saves/restores r4 and r7). */
Next sprite_gfxAnimState_GotoNext_8002310(void) {
    u32 animDataPtr = R0;
    u32 savedR4 = R4;
    u32 state = R7;

    /* GFXAnimData.ParamNext with the top bit stripped (<<1 >>1). */
    u32 nextState = (LD32(animDataPtr) << 1) >> 1;

    u32 param0 = LD8(state + oGFXAnimState_Param0);
    u32 param2 = LD8(state + oGFXAnimState_Param2);
    u32 index  = LD8(state + 1 /* oGFXAnimState_Index */);
    u32 param1 = LD32(state + oGFXAnimState_Param1);

    R0 = param0;
    R1 = nextState;
    R2 = param2;
    R3 = index;
    R4 = param1;
    GUEST_CALL(sub_8002378);

    /* The original pops r4/r7 back to their entry values before returning. */
    R4 = savedR4;
    R7 = state;
    RETURN_TO_CALLER();
}

/* ── LoadGFXAnims ── */
/* LoadGFXAnims(r0 = gfx_anim_data_arr: * FFStop32<[GFXAnimScript]>):
 * load every GFX animation script in the NULL-terminated (negative-terminated)
 * array; leaves r0 and the flags as the final CMP leaves them. */
Next LoadGFXAnims(void) {
    u32 list = R0;

    for (;;) {
        u32 script = LD32(list);
        R0 = script;
        SET_FLAGS_CMP(script, 0);
        if ((s32)script < 0)
            break;

        GUEST_CALL(LoadGFXAnim); /* (script: * GFXAnimScript) -> () */
        list += 4;
    }

    RETURN_TO_CALLER();
}

/* ── zeroFill_e20097A0 ── */
/* zeroFill_e20097A0: clear the 0x108-byte palette buffer at ePalette20097a0
 * with zeroes (one word at a time, via ZeroFillByWord).
 * Flags on return are whatever ZeroFillByWord leaves. */
Next zeroFill_e20097A0(void) {
    R0 = A_ePalette20097a0;
    R1 = 0x108;
    GUEST_CALL(ZeroFillByWord);
    RETURN_TO_CALLER();
}

/* ── sub_8002378 ── */
/* Field offsets within one entry of the software palette table
 * ePalette20097a0 (the header only exposes the table's base address,
 * so the per-field immediates used by the assembly are defined here). */
enum { PAL20097A0_00 = 0, PAL20097A0_01 = 1, PAL20097A0_02 = 2, PAL20097A0_04 = 4, PAL20097A0_08 = 8 };

/* sub_8002378(r0, r1 = palette data pointer, r2 = color count,
 *             r3 = palette slot index, r4):
 * Fill slot r3 of the software palette table at ePalette20097a0. The
 * slot is only populated when both the data pointer (r1) and the color
 * count (r2) are nonzero; in that case r0/r1/r2/r4 are stored verbatim
 * into the slot's fields. The slot's flag byte is set to 1 when it was
 * filled and 0 otherwise, and that same value is returned in r3.
 * r5-r7 are preserved. */
Next sub_8002378(void) {
    u32 base = A_ePalette20097a0;
    u32 offset = R3 * oPalette20097a0_Size;
    u32 filled = 0;

    /* `add r7, r7, r3` is the last instruction on either path that
     * touches c/v, so they come from this address computation. */
    SET_FLAGS_ADD(base, offset);
    u32 entry = base + offset;

    if (R1 != 0 && R2 != 0) {
        ST8(entry + PAL20097A0_01, R0);
        ST32(entry + PAL20097A0_04, R1);
        ST8(entry + PAL20097A0_02, R2);
        ST32(entry + PAL20097A0_08, R4);
        filled = 1;
    }

    ST8(entry + PAL20097A0_00, filled);

    /* Final n/z: from `mov r3,#1` when the slot was filled, otherwise
     * from the failing `tst r1,r1` / `tst r2,r2` (a zero operand gives
     * Z set, N clear) - identical to the flags of `filled`. */
    SET_FLAGS_NZ(filled);
    R3 = filled;
    RETURN_TO_CALLER();
}

/* ── Terminate_ePalette20097a0_Transform ── */
/* Terminate_ePalette20097a0_Transform(r0 = index into the ePalette20097a0 palette array):
 * zeroes the first byte (the live/active flag) of the selected palette entry.
 * Leaves r0 = 0, r1 = entry size, r2 = address of the cleared byte;
 * nz reflects the stored zero, c/v come from the address computation (ADDS). */
Next Terminate_ePalette20097a0_Transform(void) {
    u32 base = A_ePalette20097a0;
    u32 offset = R0 * oPalette20097a0_Size;

    u32 entry = base + offset;
    SET_FLAGS_ADD(base, offset);   /* flags of the ADDS that formed the address */

    ST8(entry, 0);                 /* terminate the palette entry */

    R0 = 0;
    R1 = oPalette20097a0_Size;
    R2 = entry;
    SET_FLAGS_NZ(R0);              /* flags of the final "mov r0, #0" */
    RETURN_TO_CALLER();
}

/* ── palette_clearEPalette20097a0_80023A8 ── */
/* palette_clearEPalette20097a0_80023A8: zero-fill the palette object at ePalette20097a0
 * (0xD8 bytes, cleared word by word).
 * r0/r1 are scratch; r2/r3 and LR are untouched. */
Next palette_clearEPalette20097a0_80023A8(void) {
    R0 = A_ePalette20097a0;
    R1 = 0xD8;
    GUEST_CALL(ZeroFillByWord);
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

    call_ZeroFillByWord(s, 0x50);           /* clear the whole struct first */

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
static void run_eStruct_callback_and_clear(void) {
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
/* zeroFill_80024A2:
 * Clear the 0x50-byte struct at eStruct200a6a0 by filling it with zero words.
 * R1 and the c/v flags on return are whatever ZeroFillByWord leaves behind. */
Next zeroFill_80024A2(void) {
    R0 = A_eStruct200a6a0;
    R1 = 0x50;
    GUEST_CALL(ZeroFillByWord);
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
static void copy_800260C_impl(void) {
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
/* copyPalletesToIWRAM_8002650: copy the 0x200-byte palette at iPallete3001750
 * to the BG palette memory at 0x05000200 via CopyByEightWords. */
Next copyPalletesToIWRAM_8002650(void) {
    R0 = A_iPallete3001750;
    R1 = 0x5000200;
    R2 = 0x20 << 4; /* 512 bytes = 32 words * 16 */
    GUEST_CALL(CopyByEightWords);
    RETURN_TO_CALLER();
}
