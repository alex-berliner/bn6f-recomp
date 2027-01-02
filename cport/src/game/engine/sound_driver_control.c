/*
 * engine/sound_driver_control.c
 * The music player: start, stop, fade and volume of songs, and the noise and square channels.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── rfu_disconnectAllSlots ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfufunc_tailCallStub_814DA64_result_rfu_disconnectAllSlots;
/* register form: generated wrapper: rfufunc_tailCallStub_814DA64 has no typed C interface yet */
static inline call_rfufunc_tailCallStub_814DA64_result_rfu_disconnectAllSlots
call_rfufunc_tailCallStub_814DA64_rfu_disconnectAllSlots(u32 r0, u32 r1, u32 r4) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    GUEST_CALL(rfufunc_tailCallStub_814DA64);
    return (call_rfufunc_tailCallStub_814DA64_result_rfu_disconnectAllSlots){R2, R3, R4,  R5,  R6, R7,
                                                                             R8, R9, R10, R11, R12};
}

/* This is the m4a engine's SoundClear, despite the rfu_ label. */
#define SOUND_INFO_ID      0x68736D53 /* "Smsh": sound info is valid and unlocked */
#define SOUND_DIRECT_CHANS 0x50       /* direct-sound channel array */
#define SOUND_CHANNEL_SIZE 0x40

enum { DIRECT_CHANNEL_COUNT = 12, CGB_CHANNEL_COUNT = 4 };

/* Silence every sound channel, unless the sound engine is locked or not set up. */
static void sound_clear_all_channels(void) {
    Rec_sound_clear_all_channels_soundInfo *soundInfo = G(Rec_sound_clear_all_channels_soundInfo, LD32(A_byte_3007FF0));
    u32 ident = soundInfo->unk_00;
    u32 channel;
    u32 cgbChannel;
    s32 i;

    if (ident != SOUND_INFO_ID) {
        return;
    }
    soundInfo->unk_00 = ident + 1; /* lock */

    /* A status byte of 0 stops a channel. */
    channel = (u32)(uintptr_t)soundInfo + SOUND_DIRECT_CHANS;
    for (i = 0; i < DIRECT_CHANNEL_COUNT; i++) {
        ST8(channel, 0);
        channel += SOUND_CHANNEL_SIZE;
    }

    cgbChannel = soundInfo->unk_1C;
    if (cgbChannel != 0) {
        u32 number; /* CGB channels are numbered 1 to 4 */

        for (number = 1; number <= CGB_CHANNEL_COUNT; number++) {
            u32 oscOff = soundInfo->unk_2C;

            cgbChannel = call_rfufunc_tailCallStub_814DA64_rfu_disconnectAllSlots((u8)number, oscOff, cgbChannel).r4;
            ST8(cgbChannel, 0);
            cgbChannel += SOUND_CHANNEL_SIZE;
        }
    }

    soundInfo->unk_00 = SOUND_INFO_ID; /* unlock */
}

/* rfu_disconnectAllSlots() */
Next rfu_disconnectAllSlots(void) {
    u32 savedR4 = R4; /* the callee wrapper uses r4; the caller expects it back */
    sound_clear_all_channels();
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── m4aSoundVSyncOn_814EF94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r3, r4, r12;
} call_divsi3_814DA9C_result_m4aSoundVSyncOn_814EF94;
/* register form: generated wrapper: divsi3_814DA9C has no typed C interface yet */
static inline call_divsi3_814DA9C_result_m4aSoundVSyncOn_814EF94 call_divsi3_814DA9C_m4aSoundVSyncOn_814EF94(u32 r0,
                                                                                                             u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(divsi3_814DA9C);
    return (call_divsi3_814DA9C_result_m4aSoundVSyncOn_814EF94){R0, R2, R3, R4, R12};
}

#define SOUND_INFO_ID_m4aSoundVSyncOn_814EF94 0x68736D53u /* "Smsh" */
#define SOUND_INFO_DMA_COUNT                  4           /* u8 field of the sound info */
#define SOUND_INFO_SAMPLES                    0x10        /* PCM samples per V-blank */
#define SOUND_DMA_RESTART                     0xB600      /* enable, FIFO timing, 32-bit, repeat */
#define CYCLES_PER_FRAME                      0x44940
#define VSYNC_LINE                            0x9F /* last visible scanline */
#define TIMER_ENABLE                          0x80

/* Restart PCM sound output, timed to the V-blank, unless the driver ID is already "Smsh".
 * r1 is returned unchanged on that early path. */
SoundVSyncOnResult sound_vsync_on_m4aSoundVSyncOn_814EF94(u32 r1) {
    u32 sound_info = LD32(A_byte_3007FF0);
    u32 id = LD32(sound_info);

    if (id == SOUND_INFO_ID_m4aSoundVSyncOn_814EF94) {
        /* flags of the equal compare: Z and C set, V clear */
        return (SoundVSyncOnResult){r1, sound_info, id, 0, true, false};
    }

    /* restart the two sound DMA channels (DMA2 control is 0xC past DMA1) */
    ST16(A_DMA1Control, SOUND_DMA_RESTART);
    ST16(A_DMA1Control + 0xC, SOUND_DMA_RESTART);

    ST8(sound_info + SOUND_INFO_DMA_COUNT, 0);
    ST32(sound_info, id - 10);

    u32 samples_per_vblank = LD32(sound_info + SOUND_INFO_SAMPLES);

    /* wait for the start of the next scanline 159 */
    if (LD8(A_VerticalCounter_LY_) == VSYNC_LINE) {
        while (LD8(A_VerticalCounter_LY_) == VSYNC_LINE) {
        }
    }
    while (LD8(A_VerticalCounter_LY_) != VSYNC_LINE) {
    }

    /* Timer 0 overflows once per PCM sample */
    call_divsi3_814DA9C_result_m4aSoundVSyncOn_814EF94 period =
        call_divsi3_814DA9C_m4aSoundVSyncOn_814EF94(CYCLES_PER_FRAME, samples_per_vblank);
    ST16(A_Timer0Counter_Reload, 0u - period.r0);
    ST16(A_Timer0Control, TIMER_ENABLE);

    /* N/Z come from loading TIMER_ENABLE; C/V from negating the period */
    return (SoundVSyncOnResult){A_Timer0Control, period.r2,      period.r3,
                                TIMER_ENABLE,    period.r0 == 0, period.r0 == 0x80000000u};
}

/* m4aSoundVSyncOn() -> nz c v r1 r2 r3 (r12 and lr are as the divide call leaves them) */
Next m4aSoundVSyncOn_814EF94(void) {
    u32 return_address = LR; /* the original pops it into r0 to return */
    SoundVSyncOnResult r = sound_vsync_on_m4aSoundVSyncOn_814EF94(R1);
    R0 = return_address;
    R1 = r.r1, R2 = r.r2, R3 = r.r3;
    SET_FLAGS_NZ(r.flag_value);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── m4aSoundVSync ── */
/* Offsets within the M4A driver state block (byte_3007FF0 holds a pointer to it). */
#define SOUNDINFO_MAGIC       0   /* u32: driver stamp, checked against the seed */
#define SOUNDINFO_FRAMES_LEFT 4   /* u8: VSyncs left before the DMA rekick */
#define SOUNDINFO_PERIOD      0xB /* u8: value the frame counter reloads to */

/* The guard passes while (stamp + seed) wraps to 0 or 1, i.e. while the
 * driver has stamped the state block with its magic value. */
#define VSYNC_MAGIC_SEED 0x978C92ADu

#define DMA_WCOUNT_ENABLE 0x2000000u  /* 0x80 << 18: channel still armed */
#define DMA_WCOUNT_RELOAD 0x84400004u /* full-word reload written to an armed channel */
#define DMA_CTRL_DISABLE  0x0400u     /* 0x80 << 3: 32-bit transfer, channel off */
#define DMA_CTRL_RESTART  0xB600u     /* 0xB6 << 8: repeat + 32-bit + enable */

/* Everything the adapter must write back.  The original returns through its
 * saved return address, and each exit leaves the flags behind from a
 * different instruction:
 *   magic-guard exit:  CMP  magic, #1   == ADDS magic, 0xFFFFFFFF
 *   countdown exit:    CMP  count, #0   == ADDS 0xFFFFFFFF, count + 1
 *   DMA rekick exit:   MOVS 0xB600      == ADDS 0xB600, 0
 * flag_lhs/flag_rhs hold the ADDS operand pair for whichever exit was taken, so
 * the branch-free adapter reproduces N/Z/C/V with a single SET_FLAGS_ADD. */
typedef struct {
    u32 aux_value;   /* secondary result slot */
    u32 aux_ptr;     /* pointer result slot */
    u32 passthrough; /* the incoming spare argument, or a rekick value */
    u32 flag_lhs;
    u32 flag_rhs;
} SoundVSyncExit;

/* Per-frame service routine for the M4A sound driver: counts down a frame
 * gate and, once it expires, reloads it and restarts the two sound DMA
 * channels so Direct Sound streaming continues. */
static SoundVSyncExit m4a_sound_vsync_body(u32 passthrough_arg) {
    SoundVSyncExit out;

    u32 state = LD32(A_byte_3007FF0); /* pointer to the sound state block */

    /* Without the driver's stamp in the state block there is nothing to do. */
    u32 magic = LD32(state + SOUNDINFO_MAGIC) + VSYNC_MAGIC_SEED;
    if (magic > 1) {
        out.aux_value = VSYNC_MAGIC_SEED; /* the seed constant is the last value in this slot */
        out.aux_ptr = state;
        out.passthrough = passthrough_arg; /* untouched on this path */
        out.flag_lhs = magic;              /* CMP magic, #1 */
        out.flag_rhs = 0xFFFFFFFFu;
        return out;
    }

    /* Count this VSync down; while the counter is still positive the DMA
     * channels keep running and nothing else happens this frame. */
    u32 old_count = LD8(state + SOUNDINFO_FRAMES_LEFT);
    ST8(state + SOUNDINFO_FRAMES_LEFT, old_count - 1);
    u32 count_test = LD8(state + SOUNDINFO_FRAMES_LEFT) << 24; /* tested as signed */
    if ((s32)count_test > 0) {
        out.aux_value = old_count; /* pre-decrement value */
        out.aux_ptr = state;
        out.passthrough = passthrough_arg; /* untouched on this path */
        out.flag_lhs = 0xFFFFFFFFu;        /* CMP count, #0 */
        out.flag_rhs = count_test + 1;
        return out;
    }

    /* Gate expired: restore the frame period and rekick both DMA channels. */
    ST8(state + SOUNDINFO_FRAMES_LEFT, LD8(state + SOUNDINFO_PERIOD));

    u32 dma1_wcount = A_DMA1WordCount;
    if ((LD32(dma1_wcount) & DMA_WCOUNT_ENABLE) != 0) {
        ST32(dma1_wcount, DMA_WCOUNT_RELOAD);
    }
    u32 dma2_wcount = A_DMA2WordCount;
    if ((LD32(dma2_wcount) & DMA_WCOUNT_ENABLE) != 0) {
        ST32(dma2_wcount, DMA_WCOUNT_RELOAD);
    }

    u32 dma1_ctrl = A_DMA1Control;
    u32 dma2_ctrl = A_DMA2Control;
    ST16(dma1_ctrl, DMA_CTRL_DISABLE);
    ST16(dma2_ctrl, DMA_CTRL_DISABLE);
    ST16(dma1_ctrl, DMA_CTRL_RESTART);
    ST16(dma2_ctrl, DMA_CTRL_RESTART);

    out.aux_value = dma2_ctrl; /* the rekick sequence leaves the channel 2 control word here */
    out.aux_ptr = dma1_ctrl;   /* and the channel 1 control word here */
    out.passthrough = DMA_CTRL_RESTART;
    out.flag_lhs = DMA_CTRL_RESTART; /* MOVS of the restart word */
    out.flag_rhs = 0;
    return out;
}

/* m4aSoundVSync() -- VSync hook of the M4A sound driver.
 * Inputs: the return address and the spare fourth argument.
 * Outputs: the flags and the result slots. */
Next m4aSoundVSync(void) {
    SoundVSyncExit out = m4a_sound_vsync_body(R3);
    R1 = out.aux_value;
    R2 = out.aux_ptr;
    R3 = out.passthrough;
    SET_FLAGS_ADD(out.flag_lhs, out.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── mplay_initPlayer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_track_handler(u32 arg0, u32 arg4);
/* generated wrapper: mplay_trackHandler_814ECB4 calls its typed function run_track_handler directly (C values, no guest registers) */
static inline void call_mplay_trackHandler_814ECB4(u32 arg0, u32 arg4) {
    run_track_handler(arg0, arg4);
}

/* mplay_initPlayer (0x0814F08C): link a music player into the m4a driver.
 *
 * Takes the player, its first track slot and the track count (a byte: 0
 * aborts, values above the maximum are clamped to it).
 *
 * The driver control block is reached through the pointer at byte_3007FF0.
 * Its first word is the "Shsm" structure tag: this routine increments it to
 * claim the driver while the player is being linked and restores it at the
 * end. If the tag does not match, or the count is 0, the driver is left
 * completely untouched.
 */
#define MPLAY_TAG          0x68736D53u /* "Shsm" structure tag */
#define MPLAY_STATUS_PAUSE 0x80000000u /* player status: not playing yet */

enum { MPLAY_MAX_TRACKS = 0x10, MPLAY_TRACK_SIZE = 0x50 };

/* One track slot, layout as this function uses it: only the first byte is cleared. */
typedef u8 MPlayTrack[MPLAY_TRACK_SIZE];

/* The word at byte_3007FF0, layout as this function uses it: the driver control block. */
typedef struct {
    Rec_mplay_link_player_driver *driver;
} MPlayDriverSlot;

/* Returns caller_value unchanged on every path. */
static u32 mplay_link_player(Rec_mplay_link_player_player *player, MPlayTrack *tracks, u8 count,
                             const MPlayDriverSlot *driver_slot, u32 caller_value) {
    Rec_mplay_link_player_driver *driver;
    MPlayTrack *track;
    u32 queued_player;

    if (count == 0) {
        return caller_value; /* nothing to link */
    }
    if (count > MPLAY_MAX_TRACKS) {
        count = MPLAY_MAX_TRACKS;
    }

    driver = driver_slot->driver;
    if (driver->unk_00 != MPLAY_TAG) {
        return caller_value; /* driver not initialised */
    }

    /* Claim the driver while linking (tag word + 1). */
    driver->unk_00++;

    /* Initialise the player's track structures. */
    call_mplay_trackHandler_814ECB4((uintptr_t)player, count);

    player->unk_2C = (uintptr_t)tracks;  /* track list base */
    player->unk_08 = count;              /* active track count */
    player->unk_04 = MPLAY_STATUS_PAUSE; /* player status word */

    /* Clear the first byte of every track slot. */
    for (track = tracks; count != 0; track++, count--) {
        (*track)[0] = 0;
    }

    /* If the driver still holds a queued player, hand its saved state to
     * the new player before dropping it. */
    queued_player = driver->unk_20;
    if (queued_player != 0) {
        player->unk_38 = queued_player;
        player->unk_3C = driver->unk_24;
        driver->unk_20 = 0;
    }

    /* Hook the player into the driver: it becomes the queued player,
     * MPlayMain takes over as the driver's tick routine, and the tag word
     * is restored both in the driver and in the player. */
    driver->unk_24 = (uintptr_t)player;
    driver->unk_20 = A_MPlayMain + 1;
    driver->unk_00 = MPLAY_TAG;
    player->unk_34 = MPLAY_TAG;

    return caller_value;
}

/* mplay_initPlayer(r0 = player, r1 = first track slot, r2 = track count) */
Next mplay_initPlayer(void) {
    R4 = mplay_link_player(G(Rec_mplay_link_player_player, R0), G(MPlayTrack, R1), R2,
                           G(MPlayDriverSlot, A_byte_3007FF0), R4);
    RETURN_TO_CALLER();
}

/* ── sound_814F104 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r9, r10, r11, r12;
} call_sound_stopAllChannelsInBank_814E4DC_result;
/* register form: generated wrapper: sound_stopAllChannelsInBank_814E4DC has no typed C interface yet */
static inline call_sound_stopAllChannelsInBank_814E4DC_result call_sound_stopAllChannelsInBank_814E4DC(u32 r1, u32 r2,
                                                                                                       u32 r7, u32 r8,
                                                                                                       u32 r9, u32 r11,
                                                                                                       u32 r12) {
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sound_stopAllChannelsInBank_814E4DC);
    return (call_sound_stopAllChannelsInBank_814E4DC_result){R2, R3, R4, R5, R6, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2, r5, r12;
    bool z, n, c, v;
} call_sound_setM4AControl_814EE2C_result;
/* register form: generated wrapper: sound_setM4AControl_814EE2C has no typed C interface yet */
static inline call_sound_setM4AControl_814EE2C_result call_sound_setM4AControl_814EE2C(u32 r0) {
    R0 = r0;
    GUEST_CALL(sound_setM4AControl_814EE2C);
    return (call_sound_setM4AControl_814EE2C_result){
        R1, R2, R5, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* sound_814F104: 0814F104-0814F1E8 THUMB, bn6f libs.s:24790 Sets up a sound channel from its rom
 * descriptor and stops its slots. Callers that branch on flags after this call must be checked for
 * that path. Assumes the callees preserve r4-r6 and r8, as the original's own loop relies on. */

#define SND_STATE_MAGIC        0x68736D53u /* channel is initialised; bumped while working */
#define SND_SLOT_STATUS        0x00        /* byte */
#define SND_SLOT_ARG           0x20        /* word */
#define SND_SLOT_DATA          0x40        /* word */
#define SND_SLOT_SIZE          0x50
#define SND_SLOT_STATUS_ACTIVE 0xC0

typedef struct {
    u32 r2, r9, r11, r12; /* registers the stop wrapper leaves for the next call */
} StopRegs;

/* Stops one slot. The wrapper's returned registers feed the next call. */
static void stop_slot(u32 slot, u32 rom, StopRegs *regs) {
    call_sound_stopAllChannelsInBank_814E4DC_result ret =
        call_sound_stopAllChannelsInBank_814E4DC(slot, regs->r2, rom, 0, regs->r9, regs->r11, regs->r12);
    regs->r2 = ret.r2;
    regs->r9 = ret.r9;
    regs->r11 = ret.r11;
    regs->r12 = ret.r12;
}

/* True when the channel's slot flags or hold timer say it is still playing. */
static bool channel_is_busy(Rec_channel_is_busy_ch *ch) {
    if (ch->unk_00 != 0 && (ch->unk_2C->unk_00 & 0x40) != 0) {
        return true;
    }
    return ch->unk_04_u16 != 0 && (s32)ch->unk_04 >= 0;
}

SoundSetupResult sound_814F104_body(Rec_channel_is_busy_ch *ch, SongStartHeader *rom, u32 entry_r2, u32 entry_r7,
                                    u32 entry_r8, u32 r9, u32 r11, u32 r12) {
    SoundSetupResult out;
    StopRegs regs;
    u32 romLimit, pri, count, channels, slot, index, gate;

    /* The original pops these back on every path. */
    out.r7 = entry_r7;
    out.r8 = entry_r8;

    /* Channel not set up: leave it alone. Flags compare the state word with the magic. */
    if (ch->unk_34 != SND_STATE_MAGIC) {
        out.r1 = ch->unk_34;
        out.r2 = entry_r2;
        out.flag_a = out.r1;
        out.flag_b = SND_STATE_MAGIC;
        return out;
    }

    /* Bump the state while working; the magic is stored back at the end. */
    ch->unk_34 = SND_STATE_MAGIC + 1;

    romLimit = LD8((u32)(uintptr_t)rom + oRomStructLike81B820C_Unk_02);
    pri = ch->unk_09;

    /* A busy channel keeps its current setup if its priority is above the rom limit. */
    if (ch->unk_0B != 0 && channel_is_busy(ch) && pri > romLimit) {
        ch->unk_34 = SND_STATE_MAGIC;
        out.r1 = pri;
        out.r2 = romLimit;
        out.flag_a = pri;
        out.flag_b = romLimit;
        return out;
    }

    /* Reset the channel from the rom descriptor. */
    ch->unk_04 = 0;
    ch->unk_00 = (u32)(uintptr_t)rom;
    ch->unk_30 = LD32((u32)(uintptr_t)rom + oRomStructLike81B820C_UnkPtr_04);
    ch->unk_09 = romLimit;
    ch->unk_0C = 0;
    ch->unk_1C = 0x96;
    ch->unk_20 = 0x96;
    ch->unk_1E = 0x96 + 0x6A;
    ch->unk_22 = 0;
    ch->unk_24 = 0;

    /* Stop each slot. The first pass also points it at the rom's table entry. */
    slot = (uintptr_t)ch->unk_2C;
    count = LD8((u32)(uintptr_t)rom + oRomStructLike81B820C_NumToProcess);
    channels = ch->unk_08;
    regs.r2 = romLimit;
    regs.r9 = r9;
    regs.r11 = r11;
    regs.r12 = r12;
    index = 0;

    while (index < count && index < channels) {
        stop_slot(slot, (u32)(uintptr_t)rom, &regs);
        ST8(slot + SND_SLOT_STATUS, SND_SLOT_STATUS_ACTIVE);
        ST32(slot + SND_SLOT_ARG, 0); /* r8 is 0 for this pass */
        ST32(slot + SND_SLOT_DATA, LD32((u32)(uintptr_t)rom + oRomStructLike81B820C_UnkPtrArr_08 + index * 4));
        index++;
        slot += SND_SLOT_SIZE;
    }

    /* Remaining slots: stop them and mark them idle. */
    while (index < channels) {
        stop_slot(slot, (u32)(uintptr_t)rom, &regs);
        ST8(slot + SND_SLOT_STATUS, 0);
        index++;
        slot += SND_SLOT_SIZE;
    }

    /* Gate byte: bit 7 asks for the M4A control update. */
    gate = LD8((u32)(uintptr_t)rom + oRomStructLike81B820C_Unk_03);
    if ((gate & 0x80) != 0) {
        call_sound_setM4AControl_814EE2C_result m4 = call_sound_setM4AControl_814EE2C(gate);
        out.r1 = m4.r1;
        regs.r2 = m4.r2;
        out.flag_a = 0; /* placeholder: the callee's flags are not reproduced (see note) */
        out.flag_b = 0;
    } else {
        out.r1 = gate;
        out.flag_a = 0;
        out.flag_b = 0;
    }

    ch->unk_34 = SND_STATE_MAGIC;
    out.r2 = regs.r2;
    return out;
}

Next sound_814F104(void) {
    SoundSetupResult res =
        sound_814F104_body(G(Rec_channel_is_busy_ch, R0), G(SongStartHeader, R1), R2, R7, R8, R9, R11, R12);
    R3 = res.r8; /* the original pops its saved r8 into r3 */
    R7 = res.r7;
    R8 = res.r8;
    RETURN_TO_CALLER();
}

/* ── sound_musicPlayerSetStopFlag_814F1E8 ── */
void stop_track_channels(Rec_stop_track_channels_track *track);

enum {
    MUSIC_PLAYER_ID = 0x68736D53, /* "Smsh": the player is valid and not locked */
    MUSIC_TRACK_BYTES = 0x50
};
#define MUSIC_PLAYER_STOPPED 0x80000000u

/* Stop a music player: flag it as stopped and silence the channels of every track. The player is
 * locked (ident + 1) while this runs; nothing happens if it is already locked or not initialised. */
void stop_music_player(Rec_stop_music_player_player *player) {
    if (player->unk_34 != MUSIC_PLAYER_ID) {
        return;
    }

    player->unk_34++;
    player->unk_04 |= MUSIC_PLAYER_STOPPED;

    u8 *track = (u8 *)player->Tracks;
    for (u32 left = player->unk_08; left != 0; left--) {
        stop_track_channels((Rec_stop_track_channels_track *)track);
        track += MUSIC_TRACK_BYTES;
    }

    player->unk_34 = MUSIC_PLAYER_ID;
}

/* sound_musicPlayerSetStopFlag_814F1E8(r0 = music player) */
Next sound_musicPlayerSetStopFlag_814F1E8(void) {
    stop_music_player(G(Rec_stop_music_player_player, R0));
    RETURN_TO_CALLER();
}

/* ── sound_main_tickFadesAndStopBank_814F228 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_sound_stopAllChannelsInBank_814E4DC_result_sound_main_tickFadesAndStopBank_814F228;
/* register form: generated wrapper: sound_stopAllChannelsInBank_814E4DC has no typed C interface yet */
static inline call_sound_stopAllChannelsInBank_814E4DC_result_sound_main_tickFadesAndStopBank_814F228
call_sound_stopAllChannelsInBank_814E4DC_sound_main_tickFadesAndStopBank_814F228(u32 r1, u32 r2, u32 r7, u32 r8, u32 r9,
                                                                                 u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sound_stopAllChannelsInBank_814E4DC);
    return (call_sound_stopAllChannelsInBank_814E4DC_result_sound_main_tickFadesAndStopBank_814F228){
        R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 returnAddress;
    u32 value;
    u32 mask;
    u32 counter;
    u32 ticksLeft;
    bool stopped;
} SoundFadeResult;

static SoundFadeResult tick_sound_fade(Rec_tick_sound_fade_player *player, u32 initialMask, u32 initialCounter,
                                       u32 arg7, u32 arg8, u32 arg9, u32 arg11, u32 arg12, u32 returnAddress) {
    enum {
        FADE_KEEP_BANKS = 1,
        FADE_IN = 2,
        FADE_STEP = 0x10,
        FADE_FULL = 0x100,
        BANK_ACTIVE = 0x80,
        BANK_UPDATE_VOLUME = 3,
        BANK_SIZE = 0x50
    };

    u16 interval = LD16((u32)(uintptr_t)player + 0x24);
    SoundFadeResult result = {returnAddress, interval, initialMask, initialCounter, 0, false};

    if (interval == 0) {
        return result;
    }

    u16 ticksLeft = LD16((u32)(uintptr_t)player + 0x26) - 1;
    ST16((u32)(uintptr_t)player + 0x26, ticksLeft);
    result.mask = 0xFFFF;
    result.counter = ticksLeft;
    result.ticksLeft = ticksLeft;
    if (ticksLeft != 0) {
        return result;
    }

    ST16((u32)(uintptr_t)player + 0x26, interval);
    u16 fade = LD16((u32)(uintptr_t)player + 0x28);
    result.value = fade;

    if (fade & FADE_IN) {
        fade += FADE_STEP;
        ST16((u32)(uintptr_t)player + 0x28, fade);

        /* End the fade-in at full volume. */
        if (fade >= FADE_FULL) {
            ST16((u32)(uintptr_t)player + 0x28, FADE_FULL);
            ST16((u32)(uintptr_t)player + 0x24, 0);
        }
    } else {
        fade -= FADE_STEP;
        ST16((u32)(uintptr_t)player + 0x28, fade);

        if ((s16)fade <= 0) {
            /* Stop every channel when the fade-out reaches silence. */
            u32 count = LD8((u32)(uintptr_t)player + 8);
            u32 bank = LD32((u32)(uintptr_t)player + 0x2C);

            /* register form: The bank wrapper can overwrite r4-r7.
             * Preserve their incoming guest values across all bank calls. */
            u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;

            for (; count != 0; --count, bank += BANK_SIZE) {
                call_sound_stopAllChannelsInBank_814E4DC_result_sound_main_tickFadesAndStopBank_814F228 stopped =
                    call_sound_stopAllChannelsInBank_814E4DC_sound_main_tickFadesAndStopBank_814F228(
                        bank, result.mask, arg7, arg8, arg9, arg11, arg12);

                result.mask = stopped.r2;
                result.counter = stopped.r3;
                arg7 = stopped.r7;
                arg8 = stopped.r8;
                arg9 = stopped.r9;
                arg11 = stopped.r11;
                arg12 = stopped.r12;

                if (!(LD16((u32)(uintptr_t)player + 0x28) & FADE_KEEP_BANKS)) {
                    ST8(bank, 0);
                }
            }

            R4 = saved4;
            R5 = saved5;
            R6 = saved6;
            R7 = saved7;

            /* A temporary fade preserves the player's active bank bits. */
            fade = LD16((u32)(uintptr_t)player + 0x28);
            if (fade & FADE_KEEP_BANKS) {
                result.value = 0x80000000u;
                ST32((u32)(uintptr_t)player + 4, LD32((u32)(uintptr_t)player + 4) | 0x80000000u);
            } else {
                result.value = fade;
                ST32((u32)(uintptr_t)player + 4, 0x80000000u);
            }

            ST16((u32)(uintptr_t)player + 0x24, 0);
            result.stopped = true;
            return result;
        }
    }

    /* Apply the new volume to each active bank. */
    u32 count = LD8((u32)(uintptr_t)player + 8);
    u32 bank = LD32((u32)(uintptr_t)player + 0x2C);

    if (count != 0) {
        result.mask = BANK_UPDATE_VOLUME;
        result.counter = BANK_ACTIVE;

        for (; count != 0; --count, bank += BANK_SIZE) {
            u8 status = LD8(bank);
            result.value = status;

            if (status & BANK_ACTIVE) {
                ST8(bank + 0x13, LD16((u32)(uintptr_t)player + 0x28) >> 2);
                ST8(bank, status | BANK_UPDATE_VOLUME);
            }
        }
    }

    return result;
}

Next sound_main_tickFadesAndStopBank_814F228(void) {
    SoundFadeResult result = tick_sound_fade(G(Rec_tick_sound_fade_player, R0), R2, R3, R7, R8, R9, R11, R12, LR);
    R0 = result.returnAddress;
    R1 = result.value;
    R2 = result.mask;
    R3 = result.counter;
    SET_FLAGS_CMP(result.ticksLeft, result.stopped);
    SET_FLAGS_NZ(result.ticksLeft);
    RETURN_TO_CALLER();
}

/* ── m4a_plyNote_applyPitchAndVolume_814F2F0 ── */
/* m4a_plyNote_applyPitchAndVolume_814F2F0: 0814F2F0-0814F3A4 THUMB, bn6f libs.s:24689.
 * Recomputes a note's stereo volume and pitch from its fields, as flagged in the
 * flag byte at +0x00, and clears those dirty flags. Field names are inferred from use.
 * Note: the list of bn6f oStruct_* names for these offsets was not supplied, so the
 * unk_* fields of Rec_apply_pitch_and_volume_track are used. */

#define TRACK_FLAG_VOLUME 0x01 /* volume dirty */
#define TRACK_FLAG_PITCH  0x04 /* pitch dirty */
#define TRACK_DIRTY_BITS  (TRACK_FLAG_VOLUME | TRACK_FLAG_PITCH)

#define TRACK_MODE_PAN_EXTRA 2 /* mode 2: unk_16 is added to the pan */

#define PAN_HALF_RANGE    0x80 /* pan runs -0x80..0x7F, centred on 0 */
#define PAN_MIN           (-PAN_HALF_RANGE)
#define PAN_MAX           0x7F
#define PAN_BASE_WEIGHT   2 /* unk_14 counts twice in the pan */
#define PITCH_BASE_SCALE  4
#define PITCH_OCTAVE_UNIT 0x100 /* one octave in pitch units (pitch >> 8 is the high byte) */
#define PITCH_EXTRA_SCALE 0x10  /* mode 0: unk_16 scaled into the pitch */
#define RAGE_VOLUME_BASE  0x80  /* Beast-Out rage offset base for the volume */

/* Values the caller reads back: the pitch (or the flag byte when pitch is not dirty),
 * the flag byte, and the carry flag. */

/* Pan from the pan fields, clamped to PAN_MIN..PAN_MAX. */
static s32 note_pan(Rec_apply_pitch_and_volume_track *track, u8 mode) {
    s32 pan = track->unk_14 * PAN_BASE_WEIGHT + track->unk_15;
    if (mode == TRACK_MODE_PAN_EXTRA) {
        pan += track->unk_16;
    }
    if (pan < PAN_MIN) {
        return PAN_MIN;
    }
    if (pan > PAN_MAX) {
        return PAN_MAX;
    }
    return pan;
}

/* Left and right volumes: the volume split by the pan position. */
static void store_stereo_volume(Rec_apply_pitch_and_volume_track *track, s32 pan, u32 volume) {
    track->unk_10 = ((pan + PAN_HALF_RANGE) * volume) >> 8;
    track->unk_11 = ((PAN_MAX - pan) * volume) >> 8;
}

/* Pitch from the base, the modulation term, the octave terms and the fine term. */
static s32 note_pitch(Rec_apply_pitch_and_volume_track *track, u8 mode) {
    s32 modulation = track->unk_0F * track->unk_0E;
    s32 pitch = (track->unk_0C + modulation) * PITCH_BASE_SCALE;
    pitch += track->unk_0A * PITCH_OCTAVE_UNIT;
    pitch += track->unk_0B * PITCH_OCTAVE_UNIT;
    pitch += track->unk_0D;
    if (mode == 0) {
        pitch += (u32)track->unk_16 * PITCH_EXTRA_SCALE;
    }
    return pitch;
}

NoteUpdate apply_pitch_and_volume(Rec_apply_pitch_and_volume_track *track) {
    NoteUpdate out;
    u8 flags = track->unk_00;
    u8 mode = track->unk_18;

    if (flags & TRACK_FLAG_VOLUME) {
        u32 volume = (track->unk_12 * (u32)track->unk_13) >> 5;
        if (mode == 1) {
            volume = ((track->unk_16 + RAGE_VOLUME_BASE) * volume) >> 7;
        }
        store_stereo_volume(track, note_pan(track, mode), volume);
    }

    if (flags & TRACK_FLAG_PITCH) {
        s32 pitch = note_pitch(track, mode);
        track->unk_08 = pitch >> 8;
        track->unk_09 = pitch;
        out.pitch_or_flags = pitch;
        out.carry = (pitch >> 7) & 1; /* asr #8 leaves bit 7 in C */
    } else {
        out.pitch_or_flags = flags;
        out.carry = 1; /* last compare was 0 vs 0 */
    }

    track->unk_00 = flags & ~TRACK_DIRTY_BITS; /* clear the dirty bits */
    out.flags = flags;
    return out;
}

Next m4a_plyNote_applyPitchAndVolume_814F2F0(void) {
    NoteUpdate res = apply_pitch_and_volume(G(Rec_apply_pitch_and_volume_track, R1));
    R2 = R1;
    R1 = res.pitch_or_flags;
    R3 = res.flags;
    R0 = LR;                                     /* the original pops its return address into r0 */
    SET_FLAGS_CMP(res.carry, 1);                 /* sets C (and V = 0) */
    SET_FLAGS_NZ(res.flags & ~TRACK_DIRTY_BITS); /* the last flag-setting op is the AND */
    RETURN_TO_CALLER();
}

/* ── battle_calcPanelScreenCoord_814F3A4 ── */
/* battle_calcPanelScreenCoord_814F3A4 – MIDI key to CGB (PSG) channel frequency value.
 *
 * The noise channel takes a byte straight from a per-key table.
 * The other channels decode two neighbouring keys from a packed scale table
 * (low nibble: entry of the s16 frequency pool, high nibble: octave shift)
 * and interpolate between them by the fine adjustment.
 */

enum {
    CGB_NOISE_CHANNEL = 4,
    NOISE_LOWEST_KEY = 21, /* keys below this use the first noise entry */
    NOISE_LAST_INDEX = 59,
    TONE_LOWEST_KEY = 36, /* keys below this use the first scale entry */
    TONE_LAST_INDEX = 130,
    FINE_ADJUST_MAX = 255,
    SCALE_PITCH_MASK = 0xF,
    SCALE_OCTAVE_SHIFT = 4,
    CGB_FREQUENCY_CENTER = 2048
};

typedef struct {
    u32 value;       /* frequency value, or the noise table byte */
    u32 fine_adjust; /* fine adjustment as used after clamping the key */
} CgbFreqResult;

static CgbFreqResult midi_key_to_cgb_freq(u8 channel, u8 key, u8 fine_adjust) {
    CgbFreqResult result;

    if (channel == CGB_NOISE_CHANNEL) {
        if (key < NOISE_LOWEST_KEY) {
            key = 0;
        } else {
            key -= NOISE_LOWEST_KEY;
            if (key > NOISE_LAST_INDEX) {
                key = NOISE_LAST_INDEX;
            }
        }

        result.value = mplayNoteSimpleVolumeTable_81C0640[key];
        result.fine_adjust = fine_adjust;
        return result;
    }

    if (key < TONE_LOWEST_KEY) {
        key = 0;
        fine_adjust = 0;
    } else {
        key -= TONE_LOWEST_KEY;
        if (key > TONE_LAST_INDEX) {
            key = TONE_LAST_INDEX;
            fine_adjust = FINE_ADJUST_MAX;
        }
    }

    u32 packed = byte_81C05A4[key];
    s32 freq = mplayNotePitchBendPool_81C0628[packed & SCALE_PITCH_MASK] >> (packed >> SCALE_OCTAVE_SHIFT);

    u32 next_packed = byte_81C05A4[key + 1];
    s32 next_freq =
        mplayNotePitchBendPool_81C0628[next_packed & SCALE_PITCH_MASK] >> (next_packed >> SCALE_OCTAVE_SHIFT);

    /* linear interpolation with an 8-bit fraction */
    s32 step = fine_adjust * (next_freq - freq);

    result.value = freq + (step >> 8) + CGB_FREQUENCY_CENTER;
    result.fine_adjust = fine_adjust;
    return result;
}

/* battle_calcPanelScreenCoord_814F3A4(r0 = channel, r1 = key, r2 = fine adjust) -> r0, r12 */
Next battle_calcPanelScreenCoord_814F3A4(void) {
    CgbFreqResult result = midi_key_to_cgb_freq((u8)R0, (u8)R1, (u8)R2);
    R0 = result.value;
    R12 = result.fine_adjust;
    RETURN_TO_CALLER();
}

/* ── soundStartChannel_814F44C ── */
/* Structured result of the APU channel-start helper. */

enum {
    CHANNEL_PULSE_SWEEP = 1,
    CHANNEL_PULSE = 2,
    CHANNEL_WAVE = 3,

    CHANNEL_START_ENVELOPE = 8, /* value written to the length/envelope byte */
    CHANNEL_RESTART = 0x80,     /* trigger bit of the frequency/control byte */

    /* distance in bytes from each envelope register to its trigger register */
    NR12_TO_NR14 = 2,
    NR22_TO_NR24 = 4,
    NR42_TO_NR44 = 4,

    /* guest addresses handed back to the caller */
    NR14_ADDRESS = A_Channel1Duty_Length_Envelope_NR11_NR12_ + 1 + NR12_TO_NR14,
    NR24_ADDRESS = A_Channel2Duty_Length_Envelope_NR21_NR22_ + 1 + NR22_TO_NR24,
    NR30_ADDRESS = A_Channel3Stop_WaveRAMselect_NR30_,
    NR44_ADDRESS = A_Channel4Length_Envelope_NR41_NR42_ + 1 + NR42_TO_NR44
};

/* Start one APU sound channel: set its length/envelope byte, then trigger it.
 * Only the low byte of channel counts. Channel 3 (wave) is just switched off,
 * and any number other than 1 to 3 starts channel 4 (noise).
 * Returns the last register's address and the addition that yields the exit flags.
 * The byte registers are reached through the 16-bit REG_SOUND* halves (index 1 = high byte). */
struct SoundChanResult configure_channel(u32 channel) {
    struct SoundChanResult result;

    channel &= 0xFF;

    if (channel == CHANNEL_PULSE_SWEEP) {
        ((volatile u8 *)&REG_SOUND1CNT_H)[1] = CHANNEL_START_ENVELOPE; /* NR12 */
        ((volatile u8 *)&REG_SOUND1CNT_X)[1] = CHANNEL_RESTART;        /* NR14 */
        result.trigger_addr = NR14_ADDRESS;
        result.add_a = NR14_ADDRESS - NR12_TO_NR14;
        result.add_b = NR12_TO_NR14;
    } else if (channel == CHANNEL_PULSE) {
        ((volatile u8 *)&REG_SOUND2CNT_L)[1] = CHANNEL_START_ENVELOPE; /* NR22 */
        ((volatile u8 *)&REG_SOUND2CNT_H)[1] = CHANNEL_RESTART;        /* NR24 */
        result.trigger_addr = NR24_ADDRESS;
        result.add_a = NR24_ADDRESS - NR22_TO_NR24;
        result.add_b = NR22_TO_NR24;
    } else if (channel == CHANNEL_WAVE) {
        *(volatile u8 *)&REG_SOUND3CNT_L = 0; /* NR30: wave channel off */
        result.trigger_addr = NR30_ADDRESS;
        /* Exit flags come from the equal comparison with the wave channel number
         * (Z and C set, N and V clear), which adding 1 to -1 reproduces. */
        result.add_a = -1;
        result.add_b = 1;
    } else {
        ((volatile u8 *)&REG_SOUND4CNT_L)[1] = CHANNEL_START_ENVELOPE; /* NR42 */
        ((volatile u8 *)&REG_SOUND4CNT_H)[1] = CHANNEL_RESTART;        /* NR44 */
        result.trigger_addr = NR44_ADDRESS;
        result.add_a = NR44_ADDRESS - NR42_TO_NR44;
        result.add_b = NR42_TO_NR44;
    }

    return result;
}

/* soundStartChannel_814F44C(R0 = channel number, LR = return address) → R0 = LR, R1 = trigger addr, flags */
Next soundStartChannel_814F44C(void) {
    struct SoundChanResult result = configure_channel(R0);
    R0 = LR; /* pop {r0} restores the caller's return address */
    R1 = result.trigger_addr;
    SET_FLAGS_ADD(result.add_a, result.add_b);
    RETURN_TO_CALLER();
}

/* ── soundChannel_tickPanVolume_814F4A0 ── */
/* Mute-byte masks written to +0x1B (AND-ed later with the channel mute mask at +0x1C).
 * Each one keeps one nibble of the channel's volume byte, or all of it. */
enum {
    PAN_MUTE_KEEP_HIGH_NIBBLE = 0xF0,
    PAN_MUTE_KEEP_LOW_NIBBLE = 0x0F,
    PAN_MUTE_KEEP_ALL = 0xFF,
    PAN_AVG_LEVEL_MAX = 0xF,       /* the pan average is a 4-bit level */
    VOLUME_SCALE_ROUND_BIAS = 0xF, /* added before >> 4 so the product rounds up */
};

/* soundChannel_tickPanVolume_814F4A0: per-tick update of one sound channel's pan / volume / mute bytes.
 *
 * Reads the two pan bytes at +2 and +3, picks a mute mask, stores it at +0x1B,
 * computes the pan average (a + b) >> 4 and stores it at +0xA (clamped to 0xF only
 * on the two nibble-mask paths), then writes the scaled volume at +0x19 and ANDs
 * the mute byte with the channel mute mask at +0x1C. */
void sub_814F4A0_impl(Rec_sub_814F4A0_impl_channel *channel) {
    u8 pan_a = channel->unk_02;
    u8 pan_b = channel->unk_03;

    u8 mute_mask;
    u32 pan_avg;

    if (pan_b > pan_a) {
        /* b is the louder pan byte: compare (b >> 1) against a */
        if ((pan_b >> 1) >= pan_a) {
            mute_mask = PAN_MUTE_KEEP_HIGH_NIBBLE;
            channel->unk_1B = mute_mask;
            /* clamp the average to the 4-bit level */
            pan_avg = (channel->unk_02 + (u32)channel->unk_03) >> 4;
            channel->unk_0A = pan_avg;
            if (pan_avg > PAN_AVG_LEVEL_MAX) {
                pan_avg = PAN_AVG_LEVEL_MAX;
                channel->unk_0A = pan_avg;
            }
        } else {
            /* no clamp on this path: store the mute and the average as they are */
            mute_mask = PAN_MUTE_KEEP_ALL;
            channel->unk_1B = mute_mask;
            pan_avg = (pan_a + pan_b) >> 4;
            channel->unk_0A = pan_avg;
        }
    } else {
        /* a is the louder pan byte: compare (a >> 1) against b */
        if ((pan_a >> 1) >= pan_b) {
            mute_mask = PAN_MUTE_KEEP_LOW_NIBBLE;
            channel->unk_1B = mute_mask;
            /* clamp the average to the 4-bit level */
            pan_avg = (channel->unk_02 + (u32)channel->unk_03) >> 4;
            channel->unk_0A = pan_avg;
            if (pan_avg > PAN_AVG_LEVEL_MAX) {
                pan_avg = PAN_AVG_LEVEL_MAX;
                channel->unk_0A = pan_avg;
            }
        } else {
            /* no clamp on this path */
            mute_mask = PAN_MUTE_KEEP_ALL;
            channel->unk_1B = mute_mask;
            pan_avg = (pan_a + pan_b) >> 4;
            channel->unk_0A = pan_avg;
        }
    }

    /* Scale the volume by the stored average: store ((volume * avg) + bias) >> 4 at +0x19,
     * then AND the mute byte with the channel mute mask at +0x1C. */
    u32 stored_avg = channel->unk_0A;
    u32 volume = channel->unk_06;
    u32 scaled_volume = ((volume * stored_avg) + VOLUME_SCALE_ROUND_BIAS) >> 4;
    channel->unk_19 = scaled_volume;

    u32 current_mute = channel->unk_1B;
    u32 channel_mute_mask = channel->unk_1C;
    channel->unk_1B = channel_mute_mask & current_mute;
}

/* Thin adapter: the typed function does all the work; the original returns no
 * flags or scalar value, so the adapter only falls through to the return. */
Next soundChannel_tickPanVolume_814F4A0(void) {
    sub_814F4A0_impl(G(Rec_sub_814F4A0_impl_channel, R0));
    RETURN_TO_CALLER();
}

/* ── CgbSound ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void sub_814F4A0_impl(Rec_sub_814F4A0_impl_channel *channel);
/* generated wrapper: soundChannel_tickPanVolume_814F4A0 calls its typed function sub_814F4A0_impl directly (C values, no guest registers) */
static inline void call_soundChannel_tickPanVolume_814F4A0(Rec_sub_814F4A0_impl_channel *channel) {
    sub_814F4A0_impl(channel);
}

struct SoundChanResult configure_channel(u32 channel);
/* generated wrapper: soundStartChannel_814F44C calls its typed function configure_channel directly (C values, no guest registers) */
static inline void call_soundStartChannel_814F44C(u32 channel) {
    configure_channel(channel);
}

/* GB sound APU frame sequencer tick: advances the 14-step sequencer, then
 * for each of 4 channels processes halt/trigger, length, envelope, timer,
 * wave-RAM, and writes the emulated hardware registers. */

/* Channel state offsets (r4-relative; channels are 0x40 apart) */
#define CH_STEP_FLAGS  0x01 /* step 1/2 flags (bit3 = env enable for ch1-3) */
#define CH_LENGTH      0x04 /* length counter */
#define CH_LEN_RELOAD  0x05 /* length reload value */
#define CH_ENV_DIR     0x06 /* envelope direction (0=down, 1=up) */
#define CH_ENV_RELOAD  0x07 /* envelope reload */
#define CH_ENV_VOL     0x09 /* current envelope volume */
#define CH_ENV_PERIOD  0x0A /* envelope period */
#define CH_TIMER       0x0B /* timer / envelope counter */
#define CH_ENV_DIV     0x0C /* envelope divisor */
#define CH_FRAME_STEP  0x0D /* frame sequencer step counter */
#define CH_ENV_STEP    0x19 /* envelope step value (mode 1/2 target) */
#define CH_VOLUME      0x1A /* volume / DAC enable shadow */
#define CH_LEFT_VOL    0x1B /* left channel volume (NR51) */
#define CH_RIGHT_VOL   0x1C /* right channel volume (NR51) */
#define CH_FLAGS       0x1D /* internal flags: bit0=stereo, bit1=freq, bit2=? */
#define CH_WAVE_ACTIVE 0x1E /* wave active / trigger byte */
#define CH_SWEEP_PER   0x1F /* sweep period (ch1) */
#define CH_FREQ_SHADOW 0x20 /* frequency shadow */
#define CH_WAVE_PTR    0x24 /* wave/RAM source pointer */
#define CH_LAST_WAVE   0x28 /* last copied wave bank pointer */
#define CH_BLOCK       0x40 /* channel array stride */

#define FRAME_RESET 0x0E /* sequencer wraps to 14 */

/* The original is a deeply interleaved state machine (BGB CGB core) whose
 * forward and backward jumps into shared tails cannot be expressed as pure
 * structured C without massive duplication.  Gotos below are justified: */
/* register form: state-machine gotos into shared tails across if-branches */

static void cgb_sound_tick(void) {
    Rec_cgb_sound_tick_state *state = G(Rec_cgb_sound_tick_state, LD32(A_byte_3007FF0));
    u32 ftick = LD8((u32)(uintptr_t)state + 0x0A);

    ftick = (ftick == 0) ? FRAME_RESET : ftick - 1;
    ST8((u32)(uintptr_t)state + 0x0A, ftick);

    u32 ch_base = LD32((u32)(uintptr_t)state + 0x1C);

    for (u32 ch = 1; ch <= 4; ch++) {
        u32 ptr = ch_base + (ch - 1) * CH_BLOCK;

        u32 ctrl = LD8(ptr);
        if ((ctrl & 0xC7) == 0) {
            continue;
        }

        /* Hardware register addresses for this channel */
        u32 nr_a, nr_b, nr_c, nr_d, nr_extra;
        u32 ch_idx = ch - 1;
        if (ch == 1) {
            nr_a = A_Channel1Sweepregister_NR10_;
            nr_b = (A_Channel1Duty_Length_Envelope_NR11_NR12_ + 1);
            nr_c = A_Channel1Frequency_Control_NR13_NR14_;
            nr_d = nr_b + 2;
            nr_extra = nr_a + 2;
        } else if (ch == 2) {
            nr_a = (A_Channel1Sweepregister_NR10_ + 1);
            nr_b = (A_Channel2Duty_Length_Envelope_NR21_NR22_ + 1);
            nr_c = A_Channel2Frequency_Control_NR23_NR24_;
            nr_d = nr_b + 4;
            nr_extra = nr_a + 7;
        } else if (ch == 3) {
            nr_a = A_Channel3Stop_WaveRAMselect_NR30_;
            nr_b = (A_Channel3Length_Volume_NR31_NR32_ + 1);
            nr_c = A_Channel3Frequency_Control_NR33_NR34_;
            nr_d = nr_b + 2;
            nr_extra = nr_a + 2;
        } else {
            nr_a = (A_Channel3Stop_WaveRAMselect_NR30_ + 1);
            nr_b = (A_Channel4Length_Envelope_NR41_NR42_ + 1);
            nr_c = A_Channel4Frequency_Control_NR43_NR44_;
            nr_d = nr_b + 4;
            nr_extra = nr_a + 7;
        }

        /* Reload mutable locals from state (original uses SP slots) */
        ftick = LD8((u32)(uintptr_t)state + 0x0A);
        u32 r8 = LD8(nr_b);

        ctrl = LD8(ptr);

        /* ===================== BIT 7 SET: halt/trigger path ===================== */
        if (ctrl & 0x80) {
            u32 r7 = 0x40;
            u32 r5 = ctrl & 0x40; /* trigger bit within halt */

            if (r5 != 0) {
                call_soundStartChannel_814F44C(ch);
                ST8(ptr, 0);
                goto flags_clear;
            }

            /* Initialize halted channel */
            ST8(ptr, 3);
            ST8(ptr + CH_FLAGS, 3);
            call_soundChannel_tickPanVolume_814F4A0(G(Rec_sub_814F4A0_impl_channel, ptr));

            if (ch == 1) {
                ST8(nr_a, LD8(ptr + CH_SWEEP_PER));
                ST8(nr_extra, (LD32(ptr + CH_WAVE_PTR) << 6) + LD8(ptr + CH_WAVE_ACTIVE));
            } else if (ch == 2) {
                ST8(nr_extra, (LD32(ptr + CH_WAVE_PTR) << 6) + LD8(ptr + CH_WAVE_ACTIVE));
            } else if (ch == 3) {
                u32 wptr = LD32(ptr + CH_WAVE_PTR);
                if (wptr != LD32(ptr + CH_LAST_WAVE)) {
                    ST8(nr_a, r7);
                    u32 ram = A_Channel3WavePatternRAM_2banks___;
                    for (u32 i = 0; i < 16; i += 4) {
                        ST32(ram + i, LD32(wptr + i));
                    }
                    ST32(ptr + CH_LAST_WAVE, wptr);
                }
                ST8(nr_a, 0); /* stop: r5==0 */
                ST8(nr_extra, LD8(ptr + CH_WAVE_ACTIVE));
                if (LD8(ptr + CH_WAVE_ACTIVE) != 0) {
                    ST8(ptr + CH_VOLUME, 0xC0);
                } else {
                    ST8(ptr + CH_VOLUME, 0x80);
                }
                goto timer_check;
            } else {
                /* ch4 */
                ST8(nr_extra, LD8(ptr + CH_WAVE_ACTIVE));
                ST8(nr_c, LD32(ptr + CH_WAVE_PTR) << 3);
            }

            /* Common post for ch1, ch2 and ch4 */
            r8 = LD8(ptr + CH_LENGTH) + 8;
            ST8(ptr + CH_VOLUME, LD8(ptr + CH_WAVE_ACTIVE) ? 0x40 : 0);

        timer_check:
            ST8(ptr + CH_TIMER, LD8(ptr + CH_LENGTH));
            if (LD8(ptr + CH_LENGTH) != 0) {
                ST8(ptr + CH_ENV_VOL, 0);
                goto post;
            }
            goto length_expired;
        }

        /* ===================== BIT 7 CLEAR: running path ===================== */

        /* NR52 global-enable check (only when length-enable bit2 is clear) */
        if ((ctrl & 0x04) == 0) {
            u32 nr52 = (s32)LD8(A_ControlSoundon_off_NR52_);
            if ((nr52 >> ch_idx) & 1) {
                goto frame_step_do;
            }
        }

        /* Decrement frame-step counter; on expiry, disable channel */
        {
            u32 fs = LD8(ptr + CH_FRAME_STEP) - 1;
            ST8(ptr + CH_FRAME_STEP, fs);
            if ((s32)((fs & 0xFF) << 24) <= 0) {
                call_soundStartChannel_814F44C(ch);
                ST8(ptr, 0);
                goto flags_clear;
            }
            goto freq_write;
        }

    frame_step_do:
        /* Trigger bit processing (NR52 enabled but bit2 clear) */
        ctrl = LD8(ptr);
        if ((ctrl & 0x40) && (ctrl & 3) != 0) {
            /* Trigger set: reload envelope */
            ST8(ptr, ctrl & 0xFC);
            ST8(ptr + CH_TIMER, LD8(ptr + CH_ENV_RELOAD));
            if (LD8(ptr + CH_TIMER) == 0) {
                goto envelope_calc;
            }
            ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
            if (ch != 3) {
                r8 = LD8(ptr + CH_ENV_RELOAD);
            }
            goto post;
        }

    timer_tick:
        /* Skip if timer still running */
        if (LD8(ptr + CH_TIMER) != 0) {
            goto post;
        }
        if (ch == 3) {
            ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
        }

        /* ----- Envelope / length tick ----- */
        call_soundChannel_tickPanVolume_814F4A0(G(Rec_sub_814F4A0_impl_channel, ptr));
        ctrl = LD8(ptr);
        u32 mode = ctrl & 3;

        if (mode == 0) {
            u32 vol = LD8(ptr + CH_ENV_VOL) - 1;
            ST8(ptr + CH_ENV_VOL, vol);
            if ((s32)((vol & 0xFF) << 24) > 0) {
                ST8(ptr + CH_TIMER, LD8(ptr + CH_ENV_RELOAD));
                goto post;
            }
            goto envelope_calc;
        }
        if (mode == 1) {
        hold_level:
            ST8(ptr + CH_ENV_VOL, LD8(ptr + CH_ENV_STEP));
            ST8(ptr + CH_TIMER, 7);
            goto post;
        }
        if (mode == 2) {
            u32 vol = LD8(ptr + CH_ENV_VOL) - 1;
            ST8(ptr + CH_ENV_VOL, vol);
            if ((s8)vol > LDS8(ptr + CH_ENV_STEP)) {
                ST8(ptr + CH_TIMER, LD8(ptr + CH_LEN_RELOAD));
                goto post;
            }
        sustain_start:
            if (LD8(ptr + CH_ENV_DIR) == 0) {
                ST8(ptr, LD8(ptr) & 0xFC);
                goto envelope_calc;
            }
            ST8(ptr, LD8(ptr) - 1);
            ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
            if (ch != 3) {
                r8 = 8;
            }
            goto hold_level;
        }
        /* mode 3: increment */
        {
            u32 vol = LD8(ptr + CH_ENV_VOL) + 1;
            ST8(ptr + CH_ENV_VOL, vol);
            if ((vol & 0xFF) >= LD8(ptr + CH_ENV_PERIOD)) {
                goto length_expired;
            }
            ST8(ptr + CH_TIMER, LD8(ptr + CH_LENGTH));
            goto post;
        }

        /* ----- Envelope calculation (shared tail) ----- */
    envelope_calc: {
        u32 level = (LD8(ptr + CH_ENV_DIV) * LD8(ptr + CH_ENV_PERIOD) + 0xFF) >> 8;
        ST8(ptr + CH_ENV_VOL, level);
        if ((level & 0xFF) == 0) {
            call_soundStartChannel_814F44C(ch);
            ST8(ptr, 0);
            goto flags_clear;
        }
    }
        ST8(ptr, LD8(ptr) | 4);
        ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
        if (ch != 3) {
            r8 = 8;
        }
        goto freq_write;

        /* ----- Length expired (shared tail) ----- */
    length_expired:
        ST8(ptr, LD8(ptr) - 1);
        {
            u32 reload = LD8(ptr + CH_LEN_RELOAD);
            ST8(ptr + CH_TIMER, reload);
            if (reload == 0) {
                goto sustain_start;
            }
        }
        ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
        ST8(ptr + CH_ENV_VOL, LD8(ptr + CH_ENV_PERIOD));
        if (ch != 3) {
            r8 = LD8(ptr + CH_LEN_RELOAD);
        }
        goto post;

        /* ----- Post: decrement timer, frame-sequencer interlock ----- */
    post:
        ST8(ptr + CH_TIMER, LD8(ptr + CH_TIMER) - 1);
        if (ftick != 0) {
            goto freq_write;
        }
        /* sequencer wrapped: run one extra tick */
        ftick = (u32)-1;
        goto timer_tick;

        /* ----- Hardware register writes (frequency/PWM) ----- */
    freq_write:
        if (LD8(ptr + CH_FLAGS) & 2) {
            u32 freq = LD32(ptr + CH_FREQ_SHADOW);
            if (ch != 4 && (LD8(ptr + CH_STEP_FLAGS) & 0x08)) {
                if ((LD8(ptr + CH_FLAGS) & 2) != 0) {
                    u32 pwm = LD8(A_SoundPWMControl + 1);
                    if ((s32)pwm <= (s32)0x3F) {
                        freq = (freq + 2) & 0x7FC;
                        ST32(ptr + CH_FREQ_SHADOW, freq);
                    } else if ((s32)pwm <= (s32)0x7F) {
                        freq = (freq + 1) & 0x7FE;
                        ST32(ptr + CH_FREQ_SHADOW, freq);
                    }
                }
            }
            if (ch == 4) {
                u32 nr_c_val = LD8(nr_c) & 0x08;
                freq = LD32(ptr + CH_FREQ_SHADOW) | nr_c_val;
            }
            ST8(nr_c, freq);

            u32 vol = (LD8(ptr + CH_VOLUME) & 0xC0) + ((LD32(ptr + CH_FREQ_SHADOW) & 0x3F00) >> 8);
            ST8(ptr + CH_VOLUME, vol);
            ST8(nr_d, vol & 0xFF);
        }

        /* ----- Stereo / volume register writes ----- */
        if (LD8(ptr + CH_FLAGS) & 1) {
            u32 stereo_addr = A_ControlStereo_Volume_Enable_NR50_NR51_ + 1;
            u32 vol_en = LD8(stereo_addr);
            vol_en = (vol_en & ~LD8(ptr + CH_RIGHT_VOL)) | LD8(ptr + CH_LEFT_VOL);
            ST8(stereo_addr, vol_en);

            if (ch == 3) {
                ST8(nr_b, LD8(A_gbWaveVolumeCodeTable_81C067C + LD8(ptr + CH_ENV_VOL)));
                if (LD8(ptr + CH_VOLUME) & 0x80) {
                    ST8(nr_a, 0x80);
                    ST8(nr_d, LD8(ptr + CH_VOLUME));
                    ST8(ptr + CH_VOLUME, LD8(ptr + CH_VOLUME) & 0x7F);
                }
                goto flags_clear;
            }

            r8 &= 0x0F;
            u32 out = (LD8(ptr + CH_ENV_VOL) << 4) + r8;
            ST8(nr_b, out);
            ST8(nr_d, LD8(ptr + CH_VOLUME) | 0x80);

            if (ch == 1) {
                if ((LD8(nr_a) & 0x08) == 0) {
                    ST8(nr_d, LD8(ptr + CH_VOLUME) | 0x80);
                }
            }
        }

    flags_clear:
        ST8(ptr + CH_FLAGS, 0);
    }
}

/* GBA sound tick: frame sequencer + channel processing for the emulated GB APU.
 * Takes no meaningful arguments; produces no register outputs (lr is identity). */
Next CgbSound(void) {
    cgb_sound_tick();
    RETURN_TO_CALLER();
}

/* ── object_setSmashFactor ── */
/* object_setSmashFactor: applies a "smash factor" to a battle object.
 *
 * object = object pointer, value = 16-bit input value.
 * Only objects whose kind word at +0x34 is the magic "Smsh" (0x68736D53)
 * are affected: the value is stored at +0x1E and the product of that value
 * with the rate at +0x1C, shifted right by 8, is stored at +0x20.
 *
 * Values the caller reads afterwards:
 *   object_ptr    = the object pointer,
 *   kind_word     = the kind word read from +0x34,
 *   leftover_value = the masked 16-bit input on the "not smash" path, or the
 *                   rate read from +0x1C on the smash path (the last value
 *                   loaded there). The other outputs are clobbered.
 */

/* Kind word 'Smsh' marking smash-sensitive objects. */
#define SMASH_MAGIC 0x68736D53u

u32 object_setSmashFactor_typed(Rec_object_setSmashFactor_typed_object *object, u32 value) {
    u32 out;
    u16 amount = value;

    u32 kind = object->unk_34;
    out = kind;

    if (kind != SMASH_MAGIC) {
        /* Not a smash object: nothing is written, the masked value is left for the caller. */
        return out;
    }

    object->unk_1E = amount;

    u16 rate = object->unk_1C;

    u32 product = amount * rate;
    s32 scaled = (s32)product >> 8; /* arithmetic shift, as in the original */
    object->unk_20 = scaled;

    return out;
}

Next object_setSmashFactor(void) {
    u32 out = object_setSmashFactor_typed(G(Rec_object_setSmashFactor_typed_object, R0), R1);
    R3 = out;
    RETURN_TO_CALLER();
}

/* ── battle_smashApplyState ── */

enum {
    PLAYER_IDENT = 0x68736d53, /* value of the player's ident word while it is not locked */
    TRACK_EXISTS_battle_smashApplyState = 0x80,
    TRACK_VOLUME_CHANGED = 0x03 /* track flag bits that request a volume update */
};

/* The working values the routine leaves behind for its caller. */

/*
 * Set the volume scale of every existing track of the player whose bit is set in
 * track_mask, and flag it for a volume update. The player's ident word is bumped
 * during the pass to lock out re-entry; nothing happens if it is already locked.
 */
u32 smash_apply(Rec_smash_apply_state_ptr *player, u32 track_mask, u32 volume, u32 change_bits_in) {
    u32 result;
    u32 ident = player->unk_34;

    if (ident != PLAYER_IDENT) {
        result = change_bits_in;
        return result;
    }

    player->unk_34 = ident + 1;

    u32 track_count = player->unk_08;
    SmashSoundTrack *tracks_addr = player->unk_2C;

    result = change_bits_in;

    if (track_count != 0) {
        u32 selected = track_mask & 0xFFFF;
        u32 volume_scale = (u16)volume >> 2;
        u32 bit = 1;
        SmashSoundTrack *track = tracks_addr;

        for (u32 left = track_count; left != 0; left--) {
            if (selected & bit) {
                u8 flags = track->flags;
                if (flags & TRACK_EXISTS_battle_smashApplyState) {
                    track->volX = volume_scale;
                    track->flags = flags | TRACK_VOLUME_CHANGED;
                }
            }
            track++;
            bit <<= 1;
        }
        result = TRACK_VOLUME_CHANGED;
    }

    player->unk_34 = PLAYER_IDENT;

    return result;
}

/* battle_smashApplyState (0x0814F9AC). r3 at return equals the caller's r8 because the original's
 * epilogue loads the saved r8 into r3 before moving it back to r8. */
Next battle_smashApplyState(void) {
    u32 res = smash_apply(G(Rec_smash_apply_state_ptr, R0), R1, R2, R12);
    R3 = R8;
    R12 = res;
    RETURN_TO_CALLER();
}

/* ── sound_setTrackBytesByMask_814FA14 ── */
/* sound_setTrackBytesByMask_814FA14: 0814FA14-0814FA88 THUMB, bn6f libs.s:26165
 *
 * Sets the pitch offset of the music player's tracks that are selected by a bit mask.
 * Bit i of the mask selects track i. A selected track is changed only if it is
 * active. Then the high byte of the pitch value becomes its key shift, the low byte
 * its fine pitch, and its pitch-changed flags are set.
 *
 * The player's ident word is a re-entrancy guard. It must hold the driver's magic
 * number or nothing is done. While the walk runs it holds magic + 1, and it is
 * restored to the magic number afterwards.
 */

#define MUSIC_PLAYER_IDENT_sub_814FA14 0x68736D53u /* 'Smsh' */

enum {
    TRACK_ACTIVE = 0x80,       /* track flag: the track exists */
    TRACK_PITCH_CHANGED = 0x0C /* track flags: pitch must be recalculated */
};

u32 apply_value_to_masked_entries(PitchMusicPlayer *player, u32 mask_in, u32 value_in) {
    u32 res;
    u32 mask = mask_in & 0xFFFF;
    u32 value = value_in & 0xFFFF;
    u32 ident = player->ident;
    u32 count, bit, last_read, i;
    PitchTrack *track;

    /* Values when the guard is not set (the early-out path). */
    res = mask;

    if (ident != MUSIC_PLAYER_IDENT_sub_814FA14) {
        return res;
    }

    /* Mark the walk as in progress. */
    player->ident = MUSIC_PLAYER_IDENT_sub_814FA14 + 1;

    count = player->trackCount;
    track = player->tracks;
    last_read = mask; /* stays the mask unless a flags byte is read */
    bit = 1;

    for (i = 0; i < count; i++) {
        if (mask & bit) {
            last_read = track->flags;
            if (last_read & TRACK_ACTIVE) {
                track->keyShift = value >> 8;
                track->finePitch = value;
                track->flags = last_read | TRACK_PITCH_CHANGED;
            }
        }
        bit <<= 1; /* 32-bit shift: becomes 0 after 32 steps */
        track++;
    }

    /* Restore the guard. The last compare was 0 with 0 (also when there are no tracks). */
    player->ident = MUSIC_PLAYER_IDENT_sub_814FA14;
    return res;
}

/* sound_setTrackBytesByMask_814FA14(r0 = music player, r1 = track mask, r2 = pitch value) */
Next sound_setTrackBytesByMask_814FA14(void) {
    u32 res = apply_value_to_masked_entries(G(PitchMusicPlayer, R0), R1, R2);
    R12 = res;
    R3 = R8; /* pop {r3-r5} restores the caller's r8 into r3, then mov r8, r3 */
    RETURN_TO_CALLER();
}

/* ── sub_814FA88 ── */
/* Sound player and track layouts as this function uses them. */
typedef struct {
    u8 Flags; /* 0x00 */
    u8 pad_01[0x14];
    u8 unk_15; /* 0x15 */
    u8 pad_16[0x3A];
} SoundTrack_sub_814FA88;

typedef struct {
    u8 pad_00[8];
    u8 TrackCount; /* 0x08 */
    u8 pad_09[0x23];
    SoundTrack_sub_814FA88 *Tracks; /* 0x2C */
    u8 pad_30[4];
    u32 Guard; /* 0x34 */
} SoundPlayer;

/* The routine only runs while the player's guard field holds this word,
 * and it sets the field to word+1 while working so the update cannot re-enter. */
#define PLAYER_GUARD_WORD 0x68736D53u

enum {
    TRACK_IN_USE = 0x80,                /* flag: track is in use */
    TRACK_DIRTY_BITS_sub_814FA88 = 0x03 /* flags set on every track that gets updated */
};

/* For each in-use track picked by track_mask, store value and mark the track dirty. */
static void set_masked_tracks_value(SoundPlayer *player, u16 track_mask, u8 value) {
    const u32 guard = PLAYER_GUARD_WORD;
    if (player->Guard != guard) {
        return;
    }

    player->Guard = guard + 1;

    s32 remaining = player->TrackCount;
    SoundTrack_sub_814FA88 *track = player->Tracks;
    u32 track_bit = 1;

    for (; remaining != 0; remaining--) {
        if (track_mask & track_bit) {
            u8 flags = track->Flags;
            if (flags & TRACK_IN_USE) {
                track->unk_15 = value;
                track->Flags = flags | TRACK_DIRTY_BITS_sub_814FA88;
            }
        }
        track++;
        track_bit <<= 1;
    }

    player->Guard = guard;
}

Next sub_814FA88(void) {
    set_masked_tracks_value(G(SoundPlayer, R0), (u16)R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── setEntryStateFromFlag ── */

#define MODE_MASK_FLAG_CLEAR 0x0C
#define MODE_MASK_FLAG_SET   0x03

/* Reset the entry's two counters, then merge the mode mask into its state byte. */
void set_entry_state_from_flag(Rec_set_entry_state_from_flag_entry *entry) {
    u8 mode_mask;

    entry->unk_1A = 0;
    entry->unk_16 = 0;

    if (entry->unk_18 == 0) {
        mode_mask = MODE_MASK_FLAG_CLEAR;
    } else {
        mode_mask = MODE_MASK_FLAG_SET;
    }

    entry->unk_00 = entry->unk_00 | mode_mask;
}

/* setEntryStateFromFlag(r0 = entry object) -> no results */
Next setEntryStateFromFlag(void) {
    set_entry_state_from_flag(G(Rec_set_entry_state_from_flag_entry, R0));
    RETURN_TO_CALLER();
}

/* ── sound_setTrackByte17ByMask_814FB14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_entry_state_from_flag(Rec_set_entry_state_from_flag_entry *entry);
/* generated wrapper: setEntryStateFromFlag calls its typed function set_entry_state_from_flag directly (C values, no guest registers) */
static inline void call_setEntryStateFromFlag(Rec_set_entry_state_from_flag_entry *entry) {
    set_entry_state_from_flag(entry);
}

enum {
    PLAYER_LOCK_IDLE = 0x68736D53, /* sound driver ID word; one higher while the tracks are being walked */
    TRACK_FLAG_ACTIVE = 0x80       /* bit of a track's flag byte: the track is in use */
};

/* One 0x50-byte track entry, layout as this function uses it. */
typedef struct {
    u8 Flags;
    u8 pad_01[22];
    u8 unk_17;
    u8 pad_18[56];
} SoundTrack_sound_setTrackByte17ByMask_814FB14;

/* Store `value` in byte 0x17 of every active track picked by slot_mask (bit 0 is the first track).
 * A value of 0 also refreshes the track's state. The player's lock word is held during the walk;
 * nothing happens if it is not idle on entry. */
static void update_flagged_entries(Rec_update_flagged_entries_table *player, u16 slot_mask, u8 value) {
    if (player->unk_34 != PLAYER_LOCK_IDLE) {
        return;
    }

    player->unk_34 = PLAYER_LOCK_IDLE + 1;

    u32 track_count = player->unk_08;
    SoundTrack_sound_setTrackByte17ByMask_814FB14 *track =
        (SoundTrack_sound_setTrackByte17ByMask_814FB14 *)player->unk_2C;
    u32 slot_bit = 1;

    for (u32 i = 0; i < track_count; i++) {
        if ((slot_mask & slot_bit) != 0 && (track->Flags & TRACK_FLAG_ACTIVE) != 0) {
            track->unk_17 = value;
            if (value == 0) {
                call_setEntryStateFromFlag((Rec_set_entry_state_from_flag_entry *)track);
            }
        }

        track++;
        slot_bit <<= 1;
    }

    player->unk_34 = PLAYER_LOCK_IDLE;
}

/* sound_setTrackByte17ByMask_814FB14(r0 = table, r1 = slot mask (16-bit), r2 = value (8-bit)) */
Next sound_setTrackByte17ByMask_814FB14(void) {
    update_flagged_entries(G(Rec_update_flagged_entries_table, R0), (u16)R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── sound_setTrackByte19ByMask_814FB88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_entry_state_from_flag(Rec_set_entry_state_from_flag_entry *entry);
/* generated wrapper: setEntryStateFromFlag calls its typed function set_entry_state_from_flag directly (C values, no guest registers) */
static inline void call_setEntryStateFromFlag_sub_814FB88(Rec_set_entry_state_from_flag_entry *entry) {
    set_entry_state_from_flag(entry);
}

enum {
    MUSIC_PLAYER_IDENT_sub_814FB88 = 0x68736D53, /* ident of a music player that is idle */
    TRACK_EXISTS = 0x80                          /* set in a track's flags while it is active */
};

/* One 0x50-byte sound track, layout as this function and setEntryStateFromFlag use it. */
typedef union {
    Rec_set_entry_state_from_flag_entry modulation; /* the view setEntryStateFromFlag takes */
    struct {
        u8 Flags;
        u8 pad_01[24];
        u8 LfoSpeed; /* 0x19 */
        u8 pad_1A[54];
    };
} Sub814FB88Track;

/* Music player, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u8 TrackCount; /* 0x08 */
    u8 pad_09[35];
    Sub814FB88Track *Tracks; /* 0x2C */
    u8 pad_30[4];
    u32 Ident; /* 0x34 */
} Sub814FB88Player;

/* Set the LFO speed of each active track selected by track_mask (bit i = track i).
 * A speed of 0 also has setEntryStateFromFlag reset the track's modulation.
 * Does nothing unless the player is idle (ident present); the ident is changed during the walk. */
static void update_flagged_entries_sub_814FB88(Sub814FB88Player *player, u16 track_mask, u8 lfo_speed) {
    if (player->Ident != MUSIC_PLAYER_IDENT_sub_814FB88) {
        return;
    }

    player->Ident = MUSIC_PLAYER_IDENT_sub_814FB88 + 1; /* lock the player while walking its tracks */

    s32 track_count = player->TrackCount;
    Sub814FB88Track *track = player->Tracks;
    u32 track_bit = 1;

    for (s32 i = 0; i < track_count; i++) {
        if ((track_mask & track_bit) && (track->Flags & TRACK_EXISTS)) {
            track->LfoSpeed = lfo_speed;
            if (lfo_speed == 0) {
                call_setEntryStateFromFlag_sub_814FB88(&track->modulation);
            }
        }
        track++;
        track_bit <<= 1;
    }

    player->Ident = MUSIC_PLAYER_IDENT_sub_814FB88; /* release the player */
}

/* sound_setTrackByte19ByMask_814FB88(r0 = music player, r1 = track mask (16-bit), r2 = LFO speed (8-bit)) */
Next sound_setTrackByte19ByMask_814FB88(void) {
    update_flagged_entries_sub_814FB88(G(Sub814FB88Player, R0), (u16)R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── m4a_plyXcmdDispatch_814FD54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline void call_rfu_callFuncByPtr_814DA68(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
}

/* m4a_plyXcmdDispatch_814FD54: 0814FD54-0814FD74 THUMB, bn6f libs.s:26213
 *
 * Reads the next command byte from the player's command script, advances the
 * script pointer, and calls the handler from the command table with the
 * object pointer. The original pops the entry return address and branches
 * to it, so that address is returned unchanged for the adapter to use.
 *
 * Object offset 0x40 holds the script read pointer.
 * Table entries are 4-byte function pointers indexed by command byte.
 */
static u32 dispatch_ply_xcmd(Rec_dispatch_ply_xcmd_object *object, u32 return_lr) {
    u8 *script_ptr = object->unk_40;
    u32 command = *script_ptr;

    /* Advance the script pointer past the command byte. */
    object->unk_40 = &script_ptr[1];

    /* Look up the handler for this command. */
    const u32 *table_entry = &mplayCommandHandlerTable_81C06C0[command];
    u32 handler = *table_entry;

    /* Run the handler with the object as its argument. */
    call_rfu_callFuncByPtr_814DA68((uintptr_t)object, handler);

    return return_lr;
}

/* m4a_plyXcmdDispatch_814FD54(r1 = object, lr = return address) */
Next m4a_plyXcmdDispatch_814FD54(void) {
    LR = dispatch_ply_xcmd(G(Rec_dispatch_ply_xcmd_object, R1), LR);
    RETURN_TO_CALLER();
}

/* ── sound_callDriverTableEntry0_814FD74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline void call_rfu_callFuncByPtr_814DA68_sub_814FD74(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
}

/* Run the first routine in the sound driver's function table, forwarding arg.
 * The original pops its saved return address into r0 to return, so that address
 * is also what callers find in r0. All other registers and flags are whatever
 * the table routine left behind. */
static u32 call_first_sound_driver_func(u32 arg, u32 returnAddress) {
    u32 func = LD32(A_iSoundDriverFunctionTable);

    call_rfu_callFuncByPtr_814DA68_sub_814FD74(arg, func);
    return returnAddress;
}

/* sound_callDriverTableEntry0_814FD74(r1 = argument for the table routine) -> r0 = entry lr */
Next sound_callDriverTableEntry0_814FD74(void) {
    R0 = call_first_sound_driver_func(R1, LR);
    RETURN_TO_CALLER();
}

/* ── sound_trackCmdReadWordTo28_814FD88 ── */
/* Music track command: reads the next four stream bytes as one little-endian
 * word, stores it in the track object and moves the stream pointer past them.
 * Returns the stream pointer as it was before advancing. */
static Rec_read_stream_word_stream *read_stream_word(Rec_read_stream_word_object *object) {
    Rec_read_stream_word_stream *stream = object->unk_40;
    u32 word = stream->unk_00 | (stream->unk_01 << 8) | (stream->unk_02 << 16) | (stream->unk_03 << 24);
    object->unk_28 = word;
    object->unk_40 = stream + 1;
    return stream;
}

/* sound_trackCmdReadWordTo28_814FD88(r1 = object) -> r0 = return address (LR), r2 = 0xFFFFFF,
 * r3 = advanced stream pointer, flags from ADDS r3, #4. r4 is preserved. */
Next sound_trackCmdReadWordTo28_814FD88(void) {
    u32 old_stream = (u32)(uintptr_t)read_stream_word(G(Rec_read_stream_word_object, R1));
    SET_FLAGS_ADD(old_stream, 4);
    R0 = LR;
    R2 = 0xFFFFFF;
    R3 = old_stream + 4;
    RETURN_TO_CALLER();
}

/* ── sound_copyCommandByteToOffset24_814FDD0 ── */
/* Reads the byte at the object's stream cursor (+0x40), saves it to +0x24,
 * and advances the cursor by one byte. */
typedef struct {
    u32 cursor_before; /* cursor value before advancing */
    u32 value;         /* byte that was read and saved */
} CursorStep;

static CursorStep read_and_advance_cursor(Rec_read_and_advance_cursor_obj *obj) {
    CursorStep step;
    u8 *cursor = obj->unk_40;

    step.cursor_before = (uintptr_t)cursor;
    step.value = *cursor;

    /* Save the byte to the object's latch field */
    obj->unk_24 = step.value;

    /* Advance the stream cursor by one byte */
    obj->unk_40 = &cursor[1];
    return step;
}

/* sound_copyCommandByteToOffset24_814FDD0(r1 = object) -> r0 = advanced cursor, r2 = byte read.
 * Flags are those of the cursor + 1 addition. */
Next sound_copyCommandByteToOffset24_814FDD0(void) {
    CursorStep step = read_and_advance_cursor(G(Rec_read_and_advance_cursor_obj, R1));
    R0 = step.cursor_before + 1;
    R2 = step.value;
    SET_FLAGS_ADD(step.cursor_before, 1);
    RETURN_TO_CALLER();
}

/* ── sound_trackCmdReadByteTo2C_814FDE4 ── */
/* Result of stepping a byte cursor: the byte read, and the cursor before and after the increment. */
typedef struct {
    u8 byte_value;
    u32 cursor_before;
    u8 *cursor_after;
} CursorStep_sub_814FDE4;

/* Copies the byte at the cursor stored at obj+0x40 into obj+0x2C, then advances the cursor by one. */
static CursorStep_sub_814FDE4 read_byte_and_advance(Rec_read_byte_and_advance_obj *obj) {
    CursorStep_sub_814FDE4 step;
    u8 *cursor = obj->unk_40;

    step.byte_value = *cursor;
    obj->unk_2C = step.byte_value;

    step.cursor_before = (uintptr_t)cursor;
    step.cursor_after = &cursor[1];
    obj->unk_40 = step.cursor_after;
    return step;
}

/* r1 = object. Returns r0 = advanced cursor, r2 = byte read; flags as from ADDS cursor, #1. */
Next sound_trackCmdReadByteTo2C_814FDE4(void) {
    CursorStep_sub_814FDE4 step = read_byte_and_advance(G(Rec_read_byte_and_advance_obj, R1));
    R0 = (u32)(uintptr_t)step.cursor_after;
    R2 = step.byte_value;
    SET_FLAGS_ADD(step.cursor_before, 1);
    RETURN_TO_CALLER();
}

/* ── sound_trackCmdSetByte2D_814FDF8 ── */
/* Music track of the sound driver: layout as this function uses it. */
typedef struct {
    u8 pad_00[0x2D];
    u8 ToneDecay; /* 0x2D: decay of the track's instrument envelope */
    u8 pad_2E[0x12];
    u8 *CmdPtr; /* 0x40: next byte of the track's script */
} MusicTrack_sub_814FDF8;

/* Result of the command: the script position of the argument byte, and the
 * track field that received it. */
typedef struct {
    u8 *arg;
    u8 *field;
} SetDecayResult;

/* Track command: set the instrument's decay from the script's argument byte,
 * then step past that byte. */
static SetDecayResult track_cmd_set_decay(MusicTrack_sub_814FDF8 *track) {
    SetDecayResult result;
    result.arg = track->CmdPtr;
    result.field = &track->ToneDecay;
    *result.field = *result.arg;
    track->CmdPtr = result.arg + 1;
    return result;
}

/* sound_trackCmdSetByte2D_814FDF8(r1 = track) -> r0 = advanced script pointer, r2 = decay field address */
Next sound_trackCmdSetByte2D_814FDF8(void) {
    SetDecayResult result = track_cmd_set_decay(G(MusicTrack_sub_814FDF8, R1));
    SET_FLAGS_ADD((u32)(uintptr_t)result.arg, 1);
    R0 = (u32)(uintptr_t)result.arg + 1;
    R2 = (u32)(uintptr_t)result.field;
    RETURN_TO_CALLER();
}

/* ── sound_trackCmdSetByte2E_814FE0C ── */
/* Music track command: copy the byte at the track's script cursor into the track's
 * byte at +0x2E, then advance the cursor by one byte. */

/* Layout of the music track as this function uses it. */
typedef struct {
    u8 pad_00[46];    /* 0x00 */
    u8 unk_2E;        /* 0x2E: set from the script byte */
    u8 pad_2F[17];    /* 0x2F */
    u8 *ScriptCursor; /* 0x40: next byte of the track's script */
} Sub814FE0CTrack;

/* Returns the cursor from before the advance. */
static u8 *copy_cursor_byte_and_advance(Sub814FE0CTrack *track) {
    u8 *cursor = track->ScriptCursor;
    track->unk_2E = *cursor;
    track->ScriptCursor = cursor + 1;
    return cursor;
}

/* sound_trackCmdSetByte2E_814FE0C(r1 = track) -> r0 = advanced cursor, r2 = &track->unk_2E.
 * Flags are those of ADDS r0, #1 (cursor + 1). */
Next sound_trackCmdSetByte2E_814FE0C(void) {
    Sub814FE0CTrack *track = G(Sub814FE0CTrack, R1);
    u8 *cursor = copy_cursor_byte_and_advance(track);
    R0 = (u32)(uintptr_t)(cursor + 1);
    R2 = (u32)(uintptr_t)&track->unk_2E;
    SET_FLAGS_ADD((u32)(uintptr_t)cursor, 1);
    RETURN_TO_CALLER();
}

/* ── sound_cmdReadByteTo2F_814FE20 ── */
/* Offset of the track byte that the command sets; the entry point also leaves its address behind. */
enum { TRACK_BYTE_2F_OFFSET = 0x2F };

/* Music track, layout as this function uses it. */
typedef struct {
    u8 pad_00[TRACK_BYTE_2F_OFFSET];
    u8 unk_2F; /* receives the command's argument byte */
    u8 pad_30[16];
    u8 *ScriptPtr; /* next byte of the track script */
} SoundTrack;

/* Track command: copy the next script byte into the track, then advance the script pointer.
 * Returns the script pointer from before the advance. */
static u8 *read_cursor_byte(SoundTrack *track) {
    u8 *cursor = track->ScriptPtr;
    track->unk_2F = *cursor;
    track->ScriptPtr = cursor + 1;
    return cursor;
}

/* sound_cmdReadByteTo2F_814FE20(r1 = track) -> r0 = new script pointer, r2 = byte slot address, flags from pointer + 1 */
Next sound_cmdReadByteTo2F_814FE20(void) {
    u32 old_cursor = (u32)(uintptr_t)read_cursor_byte(G(SoundTrack, R1));
    R0 = old_cursor + 1;
    R2 = R1 + TRACK_BYTE_2F_OFFSET;
    SET_FLAGS_ADD(old_cursor, 1);
    RETURN_TO_CALLER();
}

/* ── text_ReadNextChar_814FE34 ── */
/* Read the next byte of the text script into the current-character field,
 * then advance the script pointer by one byte.
 * unk_1E is the current character, unk_40 the address of the next script byte. */
static void text_read_next_char(Rec_text_read_next_char_obj *obj) {
    obj->unk_1E = *obj->unk_40;
    obj->unk_40++;
}

/* text_ReadNextChar_814FE34(r1 = text state) -> no results; r0, r2 and flags are clobbered */
Next text_ReadNextChar_814FE34(void) {
    text_read_next_char(G(Rec_text_read_next_char_obj, R1));
    RETURN_TO_CALLER();
}

/* ── readNextStreamByte_814FE40 ── */
/* Read the byte at the stream cursor into the object's last-byte field,
 * then advance the cursor by one. */
static void read_next_stream_byte(Rec_read_next_stream_byte_obj *obj) {
    obj->unk_1F = *obj->unk_40;
    obj->unk_40++;
}

/* readNextStreamByte_814FE40(r1 = object) -> no results; clobbers r0, r2 and flags */
Next readNextStreamByte_814FE40(void) {
    read_next_stream_byte(G(Rec_read_next_stream_byte_obj, R1));
    RETURN_TO_CALLER();
}

/* ── sound_mplayCmdReadByteToTrack26_814FE4C ── */
/* Music track, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x26];
    u8 LatchedByte; /* 0x26: receives the byte read from the command stream */
    u8 pad_27[0x19];
    u8 *CmdPtr; /* 0x40: next byte of the track's command stream */
} Sub814FE4CTrack;

typedef struct {
    u8 *latch_addr; /* address of the latched-byte field */
    u8 *old_ptr;    /* stream pointer before advancing (used for the flags) */
    u8 *new_ptr;    /* stream pointer after advancing */
} StreamLatch;

/* Music track command: copy the byte at the track's stream pointer into the
 * latch field, then advance the stream pointer by one byte. */
static StreamLatch latch_stream_byte(Sub814FE4CTrack *track) {
    StreamLatch result;
    u8 *stream_ptr = track->CmdPtr;

    result.latch_addr = &track->LatchedByte;
    *result.latch_addr = *stream_ptr;

    result.old_ptr = stream_ptr;
    result.new_ptr = stream_ptr + 1;
    track->CmdPtr = result.new_ptr;
    return result;
}

/* sound_mplayCmdReadByteToTrack26_814FE4C(r1 = track) -> r0 = new stream pointer, r2 = latch address; flags from ADDS old_ptr, 1 */
Next sound_mplayCmdReadByteToTrack26_814FE4C(void) {
    StreamLatch latch = latch_stream_byte(G(Sub814FE4CTrack, R1));
    R0 = (u32)(uintptr_t)latch.new_ptr;
    R2 = (u32)(uintptr_t)latch.latch_addr;
    SET_FLAGS_ADD((u32)(uintptr_t)latch.old_ptr, 1);
    RETURN_TO_CALLER();
}

/* ── mplay_readCmdByteToTrack27_814FE60 ── */
/* Read the byte at the object's cursor pointer (obj+0x40), store it to obj+0x27,
 * then advance the cursor by one byte. Returns the cursor value before the advance. */
#define OBJ_LAST_BYTE_OFS 0x27

static u32 read_byte_and_advance_cursor(Rec_read_byte_and_advance_cursor_obj *obj) {
    u8 *cursor = obj->unk_40;
    u8 value = *cursor;
    obj->unk_27 = value;
    obj->unk_40 = &cursor[1];
    return (uintptr_t)cursor;
}

/* mplay_readCmdByteToTrack27_814FE60(r1 = obj) -> r0 = advanced cursor, r2 = &obj->last_byte; flags from r0 = cursor + 1 */
Next mplay_readCmdByteToTrack27_814FE60(void) {
    u32 old_cursor = read_byte_and_advance_cursor(G(Rec_read_byte_and_advance_cursor_obj, R1));
    R2 = R1 + OBJ_LAST_BYTE_OFS;
    R0 = old_cursor + 1;
    SET_FLAGS_ADD(old_cursor, 1);
    RETURN_TO_CALLER();
}

/* ── nullsub_23 ── */
/* Empty stub: does nothing in the game. */
static void do_nothing_23(void) {
}

/* nullsub_23() */
Next nullsub_23(void) {
    do_nothing_23();
    RETURN_TO_CALLER();
}
