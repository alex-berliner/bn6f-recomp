/*
 * engine/sound_requests.c
 * Plays music and sound effects: the calls into the sound driver and the queue of sound requests.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── call_m4aSoundMain ── */
/* Address just after the original's `bl m4aSoundMain`, with the Thumb bit set. */
#define SOUND_MAIN_RETURN_ADDR 0x080005B3u

SoundFrameResult run_sound_frame(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12, u32 return_address);

/* Per-frame sound update: run one frame of the m4a sound driver. The values held by the
 * interrupted code are handed on to the driver unchanged. */
static SoundFrameResult update_sound(u32 interrupted_value_1, u32 interrupted_value_2, u32 interrupted_value_3,
                                     u32 interrupted_value_4, u32 interrupted_value_5, u32 interrupted_value_6,
                                     u32 interrupted_value_7, u32 interrupted_value_8) {
    return run_sound_frame(interrupted_value_1, interrupted_value_2, interrupted_value_3, interrupted_value_4,
                           interrupted_value_5, interrupted_value_6, interrupted_value_7, interrupted_value_8,
                           SOUND_MAIN_RETURN_ADDR);
}

Next call_m4aSoundMain(void) {
    u32 return_target = LR;
    SoundFrameResult result = update_sound(R4, R5, R6, R7, R8, R9, R11, R12);
    R0 = result.r0;
    R3 = result.r3;
    LR = return_target;
    RETURN_TO_CALLER();
}

/* ── call_m4aSoundVSync ── */
/* What r0 holds after m4aSoundVSync in the original: the Thumb return address
 * of the `bl` at 0x080005C6. */
#define VSYNC_CALL_RETURN_ADDR 0x080005CBu

/* Run the sound driver's VSync update and return the value it leaves in r0.
 * r1-r3 and the flags stay exactly as m4aSoundVSync leaves them. */
/* register form: the generated wrapper for m4aSoundVSync would have the same name as
 * this function's entry point, so the callee is called directly */
static u32 run_sound_vsync(void) {
    GUEST_CALL(m4aSoundVSync);
    return VSYNC_CALL_RETURN_ADDR;
}

/* call_m4aSoundVSync() -> r0 (r1-r3, nz, c, v as left by m4aSoundVSync) */
Next call_m4aSoundVSync(void) {
    R0 = run_sound_vsync();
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
SoundQueueFlags sound_dispatchTask(u32 song, u32 request_arg);
SoundQueueFlags m4a_forward_to_sound(u32 song, u32 parameter);

enum { BGM_TRACK_DISPATCH = 0x63 };

/* Largest and smallest signed 32-bit values, as bit patterns. */
enum { SIGNED_MAX_BITS = 0x7FFFFFFF };
#define SIGNED_MIN_BITS (1u << 31)

/* Lets the adapter set the flags without branching. */
void cmp_operands_for_cv(bool c, bool v, u32 *lhs, u32 *rhs) {
    if (c) {
        *lhs = v ? SIGNED_MIN_BITS : 0u;
        *rhs = v ? 1u : 0u;
    } else {
        *lhs = v ? SIGNED_MAX_BITS : 0u;
        *rhs = v ? -1 : 1;
    }
}

/* Starts a track only when it differs from the current one. Track 0x63 goes
 * through the sound dispatch task; every other track goes through m4a. */
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3) {
    play_music_result out;
    GameState *game_state = eToolkit.GameStatePtr;
    u32 current = game_state->BGMusicIndicator;
    SoundQueueFlags queued;
    u32 sum;
    bool carry, overflow;

    out.result = song;
    out.preserved_1 = preserved_1;
    out.preserved_2 = preserved_2;
    out.preserved_3 = preserved_3;

    if (song == current) {
        /* Unchanged track: flags are those of comparing song with current. */
        out.flag_lhs = song;
        out.flag_rhs = current;
        return out;
    }

    game_state->BGMusicIndicator = song;
    if (song == BGM_TRACK_DISPATCH) {
        queued = sound_dispatchTask(song, callee_arg);
    } else {
        queued = m4a_forward_to_sound(song, callee_arg);
    }

    sum = queued.lhs + queued.rhs;
    carry = sum < queued.lhs;
    overflow = ((~(queued.lhs ^ queued.rhs) & (queued.lhs ^ sum)) >> 31) != 0;
    cmp_operands_for_cv(carry, overflow, &out.flag_lhs, &out.flag_rhs);
    return out;
}

/* Thin adapter. Passes in the song, the callee argument and the passthrough values. */
Next PlayMusic(void) {
    play_music_result res = play_music_PlayMusic(R0, R2, R1, R2, R3);
    R0 = res.result;
    R1 = res.preserved_1;
    R2 = res.preserved_2;
    R3 = res.preserved_3;
    RETURN_TO_CALLER();
}

/* ── music_80005F2 ── */
SoundQueueFlags sound_dispatchTask(u32 song, u32 request_arg);
SoundQueueFlags m4a_forward_to_sound(u32 song, u32 parameter);

enum {
    /* the one background music id that is started through the sound task dispatcher */
    BG_MUSIC_SOUND_TASK = 0x63
};

/* Record the background music indicator in the game state, then start the matching track: one id goes
 * through the sound task dispatcher, any other through the m4a driver. */
SoundQueueFlags set_bg_music(u32 indicator, u32 request_arg) {
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->BGMusicIndicator = indicator;

    if (indicator == BG_MUSIC_SOUND_TASK) {
        return sound_dispatchTask(indicator, request_arg);
    }
    return m4a_forward_to_sound(indicator, request_arg);
}

Next music_80005F2(void) {
    u32 saved_r1 = R1;
    u32 saved_r3 = R3;
    SoundQueueFlags flags = set_bg_music(R0, R2);
    R1 = saved_r1;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── sound_queueSfxWithVolume ── */
/* sound_queueSfxWithVolume: 0800060A-0800061E THUMB, bn6f asm00_0.s:94
 *
 * Queues a sound effect request with the stored sound effect volume, or the
 * default volume when none is stored. */

SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);

enum { SFX_VOLUME_DEFAULT = 0xFF };

/* Volume for the request: the stored byte, or the default if it is zero. */
static u32 sfx_volume_arg(void) {
    u32 volume = byte_2010B90; /* Stored sound effect volume */
    if (volume != 0) {
        return volume;
    }
    return SFX_VOLUME_DEFAULT;
}

/* Appends the request to the sound queue and returns the push's flag operands;
 * the callback argument is the Thumb address of sound_8000822. */
SoundQueueFlags push_sfx_request(u32 sfx_id, u32 request_arg) {
    u32 volume = sfx_volume_arg();
    u32 callback = A_sound_8000822 + 1;
    return sound_queue_push(sfx_id, volume, request_arg, callback);
}

/* Queues the sound effect. */
void queue_sfx_with_volume(u32 sfx_id, u32 request_arg) {
    push_sfx_request(sfx_id, request_arg);
}

/* sound_queueSfxWithVolume(r0 = sound effect id, r2 = request argument) */
Next sound_queueSfxWithVolume(void) {
    SoundQueueFlags flags = push_sfx_request(R0, R2);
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
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);

/* Queue a sound request for a song, to be handled by the music players' tick routine.
 * The request holds the song, the toolkit address, the caller's extra argument and the
 * tick routine (+1 for Thumb). Returns the queue push's flag operands. */
SoundQueueFlags sound_dispatchTask(u32 song, u32 request_arg) {
    return sound_queue_push(song, A_eToolkit, request_arg, A_sound_tickAllMusicPlayers_814EA58 + 1);
}

/* sound_dispatchTask_8000630(r0 = song, r2 = request_arg) */
Next sound_dispatchTask_8000630(void) {
    SoundQueueFlags flags = sound_dispatchTask(R0, R2);
    RETURN_TO_CALLER();
}

/* ── sound_dispatchSoundRequest_8000642 ── */
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);

/* Dispatch sound request `request_idx`: look up its handler in the table at
 * off_8000704 and queue it with its two arguments and the
 * battle_smashApplyState Thumb callback. */
void sound_dispatch_request(u32 request_idx, u32 arg1, u32 arg2) {
    u32 handler = off_8000704[request_idx];
    sound_queue_push(handler, arg1, arg2, A_battle_smashApplyState + 1);
}

/* sound_dispatchSoundRequest_8000642(r0 = request index, r1, r2) -> r3 = toolkit address.
 * The original carries the toolkit pointer across the call and leaves it in r3. */
Next sound_dispatchSoundRequest_8000642(void) {
    sound_dispatch_request(R0, R1, R2);
    R3 = A_eToolkit;
    RETURN_TO_CALLER();
}

/* ── sound_800065A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);
/* generated wrapper: sound_8000808 calls its typed function sound_queue_push directly (C values, no guest registers) */
static inline void call_sound_8000808_sound_800065A(u32 entry_word0, u32 entry_word1, u32 entry_word2,
                                                    u32 entry_word3) {
    sound_queue_push(entry_word0, entry_word1, entry_word2, entry_word3);
}

/* Look up entry `index` in the sound table at off_8000704 and pass it to
 * sound_8000808, along with the shared callback sound_setTrackBytesByMask_814FA14 (Thumb bit set).
 * arg1 and arg2 are forwarded unchanged. */
void play_sound_table_entry(u32 index, u32 arg1, u32 arg2) {
    u32 entry = off_8000704[index];
    call_sound_8000808_sound_800065A(entry, arg1, arg2, A_sound_setTrackBytesByMask_814FA14 + 1);
}

/* sound_800065A(r0 = table index, r1, r2) -> nothing. r4-r6 and r10 are
 * left as they were on entry, since the callee's changes are undone. */
Next sound_800065A(void) {
    play_sound_table_entry(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── sound_dispatchSmashHandler_8000672 ── */
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);

/* Look up a sound-table entry by index and queue it as a sound request, with the two caller parameters
 * and object_setSmashFactor as the request's last word. */
SoundQueueFlags sound_8000672_impl(u32 sound_index, u32 param1, u32 param2) {
    u32 sound_entry = off_8000704[sound_index];
    return sound_queue_push(sound_entry, param1, param2, A_object_setSmashFactor + 1);
}

/* sound_dispatchSmashHandler_8000672(sound-table index, param1, param2)
 * -> the queue push's C/V flags; the toolkit address is left behind as well */
Next sound_dispatchSmashHandler_8000672(void) {
    SoundQueueFlags flags = sound_8000672_impl(R0, R1, R2);
    R3 = A_eToolkit;
    RETURN_TO_CALLER();
}

/* ── sound_dispatchCueHandler_800068A ── */
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);

/* sound_dispatchCueHandler_800068A: look up a cue's handler word in the table at
 * off_8000704 and queue a sound request made of that word, the caller's argument,
 * the caller's context word and the fixed battle_smashFx callback.
 * Returns the context word it was given. */
#define SOUND_CUE_HANDLER_TABLE off_8000704
#define SOUND_CUE_HANDLER_ARG   (A_battle_smashFx_SetParams_814E87C + 1)

u32 dispatch_cue(u32 cueIndex, u32 cueArg, u32 callerContext) {
    /* Table of u32 handler words, indexed by cue index. */
    u32 handler = SOUND_CUE_HANDLER_TABLE[cueIndex];
    sound_queue_push(handler, cueArg, callerContext, SOUND_CUE_HANDLER_ARG);
    return callerContext;
}

Next sound_dispatchCueHandler_800068A(void) {
    R2 = dispatch_cue(R0, R1, A_eToolkit);
    R3 = SOUND_CUE_HANDLER_ARG;
    RETURN_TO_CALLER();
}

/* ── sound_80006A2 ── */
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);

enum {
    LAST_INDICATED_SONG_ID = 0x25, /* higher song ids are not recorded in the game state */
    BGM_ALL_TRACKS = 0xFF          /* track mask selecting every track of a music player */
};

/* What the last queued sound request was built from; callers can still see these values. */

/* Play a BGM track on one MML channel slot.
 * Records the song id in the game state, then queues five sound engine requests
 * (start the song, stop the player, two calls on all tracks, one with the channel argument). */
PlayBgmResult play_bgm(u32 song_id, u32 channel_arg, u32 channel_index) {
    /* Signed compare: only song ids up to the limit are remembered. */
    if ((s32)song_id <= LAST_INDICATED_SONG_ID) {
        GameState *game_state = eToolkit.GameStatePtr;
        game_state->BGMusicIndicator = song_id;
    }

    /* Look up this channel slot's music player in the ROM address table. */
    u32 channel_offset = channel_index << 2;
    u32 channel_player = off_8000704[channel_offset / sizeof(*off_8000704)];

    sound_queue_push(song_id, channel_arg, channel_offset, (A_m4a_SongNumStart | 1));
    sound_queue_push(channel_player, channel_arg, channel_offset, (A_sound_mplayStop | 1));
    sound_queue_push(channel_player, BGM_ALL_TRACKS, 0, (A_battle_smashApplyState | 1));
    sound_queue_push(song_id, BGM_ALL_TRACKS, 0, (A_sub_814E9F0 | 1));
    sound_queue_push(channel_player, channel_arg, 0, (A_sub_814EAF0 | 1));

    return (PlayBgmResult){channel_arg, 0, (A_sub_814EAF0 | 1)};
}

/* sound_80006A2(r0 = song id, r1 = channel arg, r2 = channel index) */
Next sound_80006A2(void) {
    PlayBgmResult result = play_bgm(R0, R1, R2);
    R1 = result.channel_arg;
    R2 = result.request_word2;
    R3 = result.request_function;
    RETURN_TO_CALLER();
}

/* ── musicGameState_8000784 ── */
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);

enum {
    BG_MUSIC_NONE = 0xFF /* background-music indicator: no track */
};

/* Music tick for the game-state update: queue a sound request that carries the
 * tick-all-music-players callback, then mark the background music as off.
 * Returns the toolkit address. */
u32 music_game_state_tick(u32 entry_word0, u32 entry_word2) {
    sound_queue_push(entry_word0, (uintptr_t)&eToolkit, entry_word2, A_sound_tickAllMusicPlayers_814EA58 + 1);
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->BGMusicIndicator = BG_MUSIC_NONE;
    return (uintptr_t)&eToolkit;
}

Next musicGameState_8000784(void) {
    R1 = music_game_state_tick(R0, R2);
    R3 = A_sound_tickAllMusicPlayers_814EA58 + 1; /* the queued callback stays behind as an output */
    RETURN_TO_CALLER();
}

/* ── sound_queueCall814E9F0_80007A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);
/* generated wrapper: sound_8000808 calls its typed function sound_queue_push directly (C values, no guest registers) */
static inline void call_sound_8000808_sub_80007A0(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3) {
    sound_queue_push(entry_word0, entry_word1, entry_word2, entry_word3);
}

/* Start a sound with a completion callback (sub_814E9F0, Thumb bit set).
 * The toolkit pointer is passed as the second argument, as the original does via r10. */
static void start_sound_with_callback(u32 sound_data, u32 sound_arg) {
    call_sound_8000808_sub_80007A0(sound_data, A_eToolkit, sound_arg, A_sub_814E9F0 + 1);
}

/* sound_queueCall814E9F0_80007A0(r0 = sound data, r2 = sound argument) -> nothing.
 * The original pushes and pops r1 and r3, so their entry values are restored after the call. */
Next sound_queueCall814E9F0_80007A0(void) {
    u32 entry_r1 = R1;
    u32 entry_r3 = R3;
    start_sound_with_callback(R0, R2);
    R1 = entry_r1;
    R3 = entry_r3;
    RETURN_TO_CALLER();
}
