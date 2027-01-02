/*
 * engine/memory_and_numbers.c
 * Memory fills and copies, the graphics transfer queue, number conversions, shuffles and the play-time clock.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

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
void start_song_by_number(u16 song_num);
void change_bg_music(u32 new_music, u32 waiting_song, SoundRequest *request);
void silence_all_music_players(void);
u32 smash_apply(Rec_smash_apply_state_ptr *player, u32 track_mask, u32 volume, u32 change_bits_in);
u32 apply_value_to_masked_entries(PitchMusicPlayer *player, u32 mask_in, u32 value_in);
u32 object_setSmashFactor_typed(Rec_object_setSmashFactor_typed_object *object, u32 value);
SmashFxSetParamsResult battle_smashFx_SetParams(Rec_battle_smashFx_SetParams_object *object, u32 value_arg);
void mplay_stop(Rec_mplay_stop_player *player);
void stop_track_if_matched(u32 song);
u32 reset_tagged_sequence_step(BattleObject *object, u32 value);
SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3);

enum { DRAIN_COUNT_LIMIT = 26 };

/* Hand one request to the sound driver's function that it names. The first word is a music player for some of
 * them, and a song number for others. */
static void run_queued_request(SoundRequest *request) {
    switch (request->Word3) {
    case A_sound_8000822 + 1:
        change_bg_music(request->Word0, request->Word1, request);
        break;
    case A_m4a_SongNumStart + 1:
        start_song_by_number(request->Word0);
        break;
    case A_sound_tickAllMusicPlayers_814EA58 + 1:
        silence_all_music_players();
        break;
    case A_battle_smashApplyState + 1:
        smash_apply((Rec_smash_apply_state_ptr *)(uintptr_t)request->Word0, request->Word1, request->Word2, 0);
        break;
    case A_sound_setTrackBytesByMask_814FA14 + 1:
        apply_value_to_masked_entries((PitchMusicPlayer *)(uintptr_t)request->Word0, request->Word1, request->Word2);
        break;
    case A_object_setSmashFactor + 1:
        object_setSmashFactor_typed((Rec_object_setSmashFactor_typed_object *)(uintptr_t)request->Word0,
                                    request->Word1);
        break;
    case A_battle_smashFx_SetParams_814E87C + 1:
        battle_smashFx_SetParams((Rec_battle_smashFx_SetParams_object *)(uintptr_t)request->Word0, request->Word1);
        break;
    case A_sound_mplayStop + 1:
        mplay_stop((Rec_mplay_stop_player *)(uintptr_t)request->Word0);
        break;
    case A_sub_814E9F0 + 1:
        stop_track_if_matched(request->Word0);
        break;
    case A_sub_814EAF0 + 1:
        reset_tagged_sequence_step((BattleObject *)(uintptr_t)request->Word0, request->Word1);
        break;
    default: /* nothing else is ever queued */
        break;
    }
}

/* Run every request of the sound queue and empty it, then queue the one that has to wait again. */
static void drain_pending_requests(void) {
    SoundQueue *queue = &eSoundQueue;
    u32 count = queue->Count;

    if (count != 0) {
        u32 drains = queue->DrainCount + 1;
        queue->DrainCount = drains < DRAIN_COUNT_LIMIT ? drains : 0;
        queue->Deferred = NULL; /* the requests may set a new one */

        for (u32 i = 0; i < count; i++) {
            run_queued_request(&queue->Entries[i]);
        }
    }
    queue->Count = 0;

    const SoundRequest *deferred = queue->Deferred;
    if (deferred != NULL) {
        sound_queue_push(deferred->Word0, deferred->Word1, deferred->Word2, deferred->Word3);
    }
}

Next main_drainPendingRequestQueueAndForwardSoundReq_80007BE(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    drain_pending_requests();
    R0 = 0, R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sound_8000808 ── */
/* sound_8000808: appends one 16-byte entry (four words) to the pending sound
 * request queue at dword_200A490. The queue starts with the entry count, the
 * entries start at +0x0C, and at most 0x20 entries fit (checked as a signed
 * value).
 *
 * The flags follow the original's last flag-setting instruction, which differs
 * by path. Both paths are expressed as ADDS(lhs, rhs):
 *   full queue: CMP count, #0x20 equals ADDS count, -0x20 (same NZCV)
 *   queued:     the final ADDS of the entry's offset and the queue base
 */
enum {
    SOUND_QUEUE_HEADER = 0x0C /* offset of the first entry from the queue base */
};

SoundQueueFlags sound_queue_push(u32 entry_word0, u32 entry_word1, u32 entry_word2, u32 entry_word3) {
    SoundQueue *queue = (SoundQueue *)&dword_200A490;
    u32 pending_count = queue->Count;
    SoundQueueFlags flags;

    if ((s32)pending_count >= SOUND_QUEUE_CAPACITY) {
        /* Queue full: nothing is written. */
        flags.lhs = pending_count;
        flags.rhs = -SOUND_QUEUE_CAPACITY;
        return flags;
    }

    /* Bump the count, then fill in the new entry. */
    queue->Count = pending_count + 1;
    flags.lhs = pending_count * sizeof(SoundRequest) + SOUND_QUEUE_HEADER;
    flags.rhs = A_dword_200A490;

    SoundRequest *new_entry = &queue->Entries[pending_count];
    new_entry->Word0 = entry_word0;
    new_entry->Word1 = entry_word1;
    new_entry->Word2 = entry_word2;
    new_entry->Word3 = entry_word3;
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
void start_song_by_number(u16 song_num);
void silence_all_music_players(void);

enum { NO_BG_MUSIC = 0x63 };

/* Change the background music. byte_2010B90 is the memory that the songs' scripts write (the music players' MemAccArea):
 * while it still holds WAITING_SONG, the request is only put aside, and the next frame tries it again. */
void change_bg_music(u32 new_music, u32 waiting_song, SoundRequest *request) {
    if (waiting_song == byte_2010B90) {
        eSoundQueue.Deferred = request;
        return;
    }
    byte_2010B90 = 0;

    GameState *game = eToolkit.GameStatePtr;
    if (new_music == game->BGMusicIndicator) {
        return;
    }
    game->BGMusicIndicator = new_music;

    if (new_music == NO_BG_MUSIC) {
        silence_all_music_players();
    } else {
        start_song_by_number(new_music);
    }
}

/* sound_8000822(r0 = music, r1 = song that has to end first, r6 = the request after this one) */
Next sound_8000822(void) {
    change_bg_music(R0, R1, G(SoundRequest, R6) - 1);
    RETURN_TO_CALLER();
}

/* ── ZeroFillByByte ── */
/* Zero num_bytes bytes starting at dst, filling from the end backwards.
 * Leaves r0-r2 as they came in; the final decrement leaves Z set, N clear, C set, V clear. */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes) {
    u32 offset = num_bytes;
    do {
        offset -= 1;
        dst[offset] = 0;
    } while (offset != 0);
}

/* ZeroFillByByte(r0 = dst, r1 = num_bytes); r0-r2 preserved, flags as after SUBS 1, 1 */
Next ZeroFillByByte(void) {
    zero_fill_bytes_ZeroFillByByte(G(u8, R0), R1);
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
/* Copy `size` bytes from src to dest in halfword units with the BIOS CpuSet.
 * A CpuSet mode of just the unit count means: 16-bit copy, incrementing source.
 * Returns that mode word. An odd trailing byte is not copied. */
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size) {
    u32 halfwordCount = size >> 1;

    bios_cpu_set((const void *)(uintptr_t)src, dest, halfwordCount);
    return halfwordCount;
}

/* CopyHalfwords(r0 = src, r1 = dest, r2 = size in bytes); r0-r3 are preserved */
Next CopyHalfwords(void) {
    u32 src = R0, dest = R1, size = R2, savedR3 = R3;
    u32 count = copy_halfwords_CopyHalfwords(src, dest, size);
    R0 = src, R1 = dest;
    R2 = size;
    R3 = savedR3;
    cpu.c = size & 1; /* carry = the bit shifted out of size; V is untouched */
    RETURN_TO_CALLER();
}

/* ── CopyWords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* CpuSet control bit 26: copy in 32-bit units. */
#define CPUSET_32BIT 0x4000000u

/* Copy `size` bytes (whole words only) from src to dest with the BIOS CpuSet. */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size) {
    CopyWordsFlags flags;
    flags.control = (size >> 2) | CPUSET_32BIT;
    flags.carry = ((size >> 1) & 1) != 0;
    bios_cpu_set((const void *)(uintptr_t)src, dest, flags.control);
    return flags;
}

/* CopyWords(r0 = src, r1 = dest, r2 = size in bytes); r0-r3 are preserved */
Next CopyWords(void) {
    u32 src = R0, dest = R1, size = R2, saved_r3 = R3;
    CopyWordsFlags flags = copy_words_CopyWords(src, dest, size);
    R0 = src, R1 = dest, R2 = size, R3 = saved_r3; /* the original pops these back */
    SET_FLAGS_NZ(flags.control);
    cpu.c = flags.carry;
    RETURN_TO_CALLER();
}

/* ── CopyByEightWords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
#define COPY_FAST_CPU_SET_MASK 0x0 /* CpuFastSet mode bits: plain copy, not fill */

/* Copy `size` bytes from src to dest with the BIOS CpuFastSet call, which moves the data in bursts of
 * eight words. The caller's r0-r3 are handed back unchanged. */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3) {
    u32 num_words = size >> 2;
    bool carry = (size >> 1) & 1; /* last bit shifted out by the divide */

    bios_cpu_fast_set((const void *)(uintptr_t)src, dest, num_words | COPY_FAST_CPU_SET_MASK);

    return (CopyByEightWordsResult){src, dest, size, saved_r3, num_words, carry};
}

/* CopyByEightWords(r0 = src, r1 = dest, r2 = size in bytes); r0-r3 are preserved */
Next CopyByEightWords(void) {
    CopyByEightWordsResult r = copy_by_eight_words_CopyByEightWords(R0, R1, R2, R3);
    R0 = r.src;
    R1 = r.dest;
    R2 = r.size;
    R3 = r.carried_word;
    cpu.c = r.carry;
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
/* HalfwordFill(r0 = dest, r1 = size in bytes, r2 = fill value)
 * Fills the first halfword_count bytes at dest with the halfword fill_value; r0-r3 are preserved. */
u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value) {
    bios_cpu_set(&fill_value, dest, BIOS_FIXED_SOURCE | (halfword_count >> 1));
    return fill_value;
}

Next HalfwordFill(void) {
    fill_halfwords_HalfwordFill(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── WordFill ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
#define CPUSET_FILL_32BIT 0x05000000u /* CpuSet mode: fixed source, 32-bit units */

/* Fill `size` bytes at `dest` with the 32-bit `value` using the BIOS CpuSet call. */
void word_fill_WordFill(u32 dest, u32 size, u32 value) {
    bios_cpu_set(&value, dest, CPUSET_FILL_32BIT | (size >> 2));
}

/* WordFill(r0 = dest, r1 = size in bytes, r2 = fill word); r0-r3 are preserved */
Next WordFill(void) {
    word_fill_WordFill(R0, R1, R2);
    SET_FLAGS_ADD(R0, 0); /* flags left by `mov r1, r0`: N/Z of dest, C = V = 0 */
    RETURN_TO_CALLER();
}

/* ── FillByEightWords ── */
/* FillByEightWords (asm00_0.s): fills SIZE bytes at DEST with a word, in blocks of eight words.
 * The BIOS reads the word from memory all through the fill. It is a C local, so it lies above the
 * stack pointer: below it an interrupt overwrites it (route battles2, frame 18331: a column of
 * pixels in the name screen). */
void fill_by_eight_words(u32 dest, u32 size, u32 value) {
    bios_cpu_fast_set(&value, dest, BIOS_FIXED_SOURCE | size >> 2);
}

/* Every register comes back as it went in. */
Next FillByEightWords(void) {
    fill_by_eight_words(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── memory_80009CC ── */
/* DMA channel register block offsets (DMAxSAD, DMAxDAD, DMAxCNT) */
#define DMA_CNT_ENABLE 0x80000000u

/* Program DMA channel `channel` (0..3) with a source, destination, and count/control word.
 * First waits for any transfer still running on that channel to finish. */
void dma_program_channel(u32 channel, u32 src, u32 dst, u32 count, u32 control) {
    /* The channel's register block base comes from the DMA source-address table. */
    volatile Rec_dma_program_channel_regs *regs = off_80009EC[channel];

    /* Wait until the channel's enable bit clears. */
    while (regs->unk_08 & DMA_CNT_ENABLE) {
        /* spin */
    }

    regs->unk_00 = src;
    regs->unk_04 = dst;
    regs->unk_08 = count | control;
}

/* memory_80009CC(r0 = src, r1 = dst, r2 = control, r3 = channel, r4 = count) */
Next memory_80009CC(void) {
    dma_program_channel(R3, R0, R1, R4, R2);
    RETURN_TO_CALLER();
}

/* ── memory_80009FC ── */
enum {
    DMA_CHANNEL_COUNT = 4,
    DMA_ENABLE_BIT = 31 /* in the 32-bit control word; set while the channel is busy */
};

/* Wait until every DMA channel selected by the low four bits of channel_mask has finished.
 * A channel is busy while the enable bit of its control word is set. */
void wait_for_selected_dma_channels(u32 channel_mask) {
    /* The 32-bit control register of each channel: word count (low half) and control bits (high half). */
    volatile u32 *const dma_channel_controls[DMA_CHANNEL_COUNT] = {
        (volatile u32 *)&REG_DMA0CNT_L,
        (volatile u32 *)&REG_DMA1CNT_L,
        (volatile u32 *)&REG_DMA2CNT_L,
        (volatile u32 *)&REG_DMA3CNT_L,
    };
    u32 busy;
    do {
        busy = 0;
        for (u32 channel = 0; channel < DMA_CHANNEL_COUNT; channel++) {
            if (channel_mask & (1u << channel)) {
                busy |= *dma_channel_controls[channel];
            }
        }
    } while (busy & (1u << DMA_ENABLE_BIT));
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
void dma_program_channel(u32 channel, u32 src, u32 dst, u32 count, u32 control);
void wait_for_selected_dma_channels(u32 channel_mask);
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

void clear_gfx_transfer_queue_count(void);
/* generated wrapper: clearWord_e200AC1C calls its typed function clear_gfx_transfer_queue_count directly (C values, no guest registers) */
static inline void call_clearWord_e200AC1C(void) {
    clear_gfx_transfer_queue_count();
}

/* How a queued transfer is carried out: below 1 is DMA, the others pick a CPU copy routine */
enum {
    GFX_XFER_COPY_BYTES = 1,
    GFX_XFER_COPY_HALFWORDS = 2,
    GFX_XFER_COPY_WORDS = 3,
    GFX_XFER_COPY_EIGHT_WORDS = 4,
    GFX_XFER_DMA_CHANNEL = 3
};

/* Run every queued graphics transfer, then clear the queue. */
static void process_gfx_transfer_queue(void) {
    s32 remaining = eGfxTransferQueueCount;
    Rec_fiveWordArr200B4B0 *entry = fiveWordArr200B4B0;

    while (--remaining >= 0) {
        u32 src = entry->unk_00;
        u32 dest = entry->unk_04;
        u32 size = entry->unk_08; /* in bytes */
        s32 mode = entry->unk_10;

        if (mode < GFX_XFER_COPY_BYTES) {
            /* DMA transfer by words: the entry's control bits are combined with the word count */
            u32 control_bits = entry->unk_0C;
            dma_program_channel(GFX_XFER_DMA_CHANNEL, src, dest, control_bits, size >> 2);
            wait_for_selected_dma_channels(1 << GFX_XFER_DMA_CHANNEL);
        } else {
            /* CPU copy using the routine chosen by mode */
            switch (mode) {
            case GFX_XFER_COPY_BYTES:
                copy_bytes_backward(entry->SourceBytes, entry->DestBytes, size);
                break;
            case GFX_XFER_COPY_HALFWORDS:
                copy_halfwords_CopyHalfwords(src, dest, size);
                break;
            case GFX_XFER_COPY_WORDS:
                copy_words_CopyWords(src, dest, size);
                break;
            case GFX_XFER_COPY_EIGHT_WORDS:
                /* the last argument is the routine's own address, as taken from the table */
                copy_by_eight_words_CopyByEightWords(src, dest, size, CopyJumpTable8000AA8[mode - 1]);
                break;
            default:
                /* past the end of the copy routine table: never queued */
                break;
            }
        }
        entry += 1;
    }

    call_clearWord_e200AC1C();
}

/* ProcessGFXTransferQueue(void) -> (no results) */
Next ProcessGFXTransferQueue(void) {
    process_gfx_transfer_queue();
    RETURN_TO_CALLER();
}

/* ── QueueUnk00GFXTransfer ── */
#define GFX_QUEUE_CAPACITY_QueueUnk00GFXTransfer 0x60 /* max pending GFX DMA requests */

/* Append one GFX DMA request to the global transfer ring.
 * The request is dropped when the queue is full (count >= 0x60, signed).
 * The last word of the entry comes from the table at dword_8000AFC,
 * indexed by copy_type. The original keeps r7 (copy_type) intact, so the
 * adapter does not write R7. */
void queue_gfx_transfer_QueueUnk00GFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type) {
    s32 count = eGfxTransferQueueCount;
    if (count >= GFX_QUEUE_CAPACITY_QueueUnk00GFXTransfer) {
        return;
    }

    /* Claim the next slot. */
    Rec_fiveWordArr200B4B0 *entry = &fiveWordArr200B4B0[count];
    eGfxTransferQueueCount = count + 1;

    entry->unk_00 = src;
    entry->unk_04 = dest;
    entry->unk_08 = size;
    entry->unk_10 = copy_type;
    entry->unk_0C = dword_8000AFC[copy_type];
}

/* QueueUnk00GFXTransfer(r0 = src, r1 = dest, r2 = size); copy type 0.
 * Outputs: none. r3 is clobbered; r4-r7 are preserved. */
Next QueueUnk00GFXTransfer(void) {
    queue_gfx_transfer_QueueUnk00GFXTransfer(R0, R1, R2, 0);
    RETURN_TO_CALLER();
}

/* ── QueueByteAlignedGFXTransfer ── */
#define GFX_QUEUE_CAPACITY_QueueByteAlignedGFXTransfer 0x60 /* max pending GFX transfers (signed compare in original) */
#define GFX_COPY_TYPE_BYTE                             1    /* byte-aligned copy type, preset by the entry stub */

/* Queue a GFX DMA copy (src, dest, size, copy type) into the global GFX transfer ring.
 * Returns the value the original leaves in r3: the table entry for copy_type when the
 * transfer was queued, or the address of the queue counter when the queue was full. */
u32 queue_gfx_transfer_QueueByteAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type) {
    u32 count = eGfxTransferQueueCount;

    if ((s32)count >= GFX_QUEUE_CAPACITY_QueueByteAlignedGFXTransfer) {
        return A_eGfxTransferQueueCount;
    }

    /* Claim the next free slot and bump the counter. */
    eGfxTransferQueueCount = count + 1;

    Rec_fiveWordArr200B4B0 *entry = &fiveWordArr200B4B0[count];
    entry->unk_00 = src;
    entry->unk_04 = dest;
    entry->unk_08 = size;
    entry->unk_10 = copy_type;

    /* Per-copy-type value from the constant table (dword_8000AFC). */
    u32 type_value = dword_8000AFC[copy_type];
    entry->unk_0C = type_value;
    return type_value;
}

/* QueueByteAlignedGFXTransfer(r0 = src, r1 = dest, r2 = size) -> r3 */
Next QueueByteAlignedGFXTransfer(void) {
    R3 = queue_gfx_transfer_QueueByteAlignedGFXTransfer(R0, R1, R2, GFX_COPY_TYPE_BYTE);
    RETURN_TO_CALLER();
}

/* ── QueueHwordAlignedGFXTransfer ── */
/* Pending GFX DMA transfer ring buffer, shared by the copy-type queue helpers. */
#define GFX_QUEUE_MAX 0x60

#define GFX_COPY_TYPE_HWORD 2

/* Appends one transfer to the GFX queue unless the queue is full.
 * Returns the value the original leaves in r3: the DMA control word for the
 * copy type when queued, otherwise the address of the queue counter. */
u32 queue_gfx_transfer_QueueHwordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type) {
    u32 count = eGfxTransferQueueCount;

    /* Queue is full: drop the request. */
    if ((s32)count >= GFX_QUEUE_MAX) {
        return A_eGfxTransferQueueCount;
    }

    /* Claim the next slot. */
    eGfxTransferQueueCount = count + 1;
    Rec_fiveWordArr200B4B0 *entry = &fiveWordArr200B4B0[count];

    entry->unk_00 = src;
    entry->unk_04 = dest;
    entry->unk_08 = size;
    entry->unk_10 = copy_type;

    /* Look up the DMA control word for this copy type. */
    u32 dma_ctrl = dword_8000AFC[copy_type];
    entry->unk_0C = dma_ctrl;
    return dma_ctrl;
}

/* QueueHwordAlignedGFXTransfer(r0 = src, r1 = dest, r2 = size) -> r3 */
Next QueueHwordAlignedGFXTransfer(void) {
    R3 = queue_gfx_transfer_QueueHwordAlignedGFXTransfer(R0, R1, R2, GFX_COPY_TYPE_HWORD);
    RETURN_TO_CALLER();
}

/* ── QueueWordAlignedGFXTransfer ── */
#define GFX_QUEUE_CAPACITY    0x60
#define GFX_COPY_WORD_ALIGNED 3

/* Queue a GFX transfer unless all transfer slots are occupied. */
GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type) {
    u32 count = eGfxTransferQueueCount;

    if ((s32)count >= GFX_QUEUE_CAPACITY) {
        return (GfxQueueResult){A_eGfxTransferQueueCount, count, GFX_QUEUE_CAPACITY};
    }

    Rec_fiveWordArr200B4B0 *entry = &fiveWordArr200B4B0[count];
    u32 fill_word = dword_8000AFC[copy_type];

    eGfxTransferQueueCount = count + 1;
    entry->unk_00 = src;
    entry->unk_04 = dest;
    entry->unk_08 = size;
    entry->unk_0C = fill_word;
    entry->unk_10 = copy_type;

    /* Reproduce the flags from scaling the copy type into a table offset. */
    return (GfxQueueResult){fill_word, 0, 0u - (copy_type << 2)};
}

Next QueueWordAlignedGFXTransfer(void) {
    GfxQueueResult result = queue_gfx_transfer_QueueWordAlignedGFXTransfer(R0, R1, R2, GFX_COPY_WORD_ALIGNED);
    R3 = result.count_address_or_queue_word;
    RETURN_TO_CALLER();
}

/* ── QueueEightWordAlignedGFXTransfer ── */
/* QueueEightWordAlignedGFXTransfer (08000AC8) and its shared body at loc_8000ACA.
 * Appends one transfer request to the GFX transfer queue (capacity 0x60 entries).
 * Each entry is 0x14 bytes: src, dest, size, a table word, and the copy type.
 * The copy type is multiplied by 4 to index the 5-word table dword_8000AFC.
 * The original leaves r3 as the table word when queued, or as the count address when full. */

#define GFX_QUEUE_CAPACITY_QueueEightWordAlignedGFXTransfer 0x60
#define GFX_COPY_TYPE_EIGHT_WORD                            4

/* Operands for ADDS(a, b) that give the flags the original leaves:
 * N and Z from the result, C = carry, V = 0. */
typedef struct {
    u32 a;
    u32 b;
} AddOperands;

/* Flags for a result that is a multiple of 4 (copy_type << 2), with the given carry.
 * Each case yields exactly the requested N, Z, C and V = 0. */
#define SIGN_BIT 0x80000000u
#define ALL_ONES 0xFFFFFFFFu
static AddOperands operands_for_flags(u32 result, u32 carry) {
    AddOperands ops;
    if (carry == 0) {
        ops.a = result;
        ops.b = 0;
    } else if (result < SIGN_BIT) {
        ops.a = SIGN_BIT + 1 + result;
        ops.b = SIGN_BIT - 1;
    } else {
        ops.a = ALL_ONES;
        ops.b = result + 1;
    }
    return ops;
}

/* Shared body. Queues the transfer unless the queue is full. */
static GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_gfx_transfer_QueueEightWordAlignedGFXTransfer(
    u32 src, u32 dest, u32 size, u32 copy_type) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer res;
    u32 count = eGfxTransferQueueCount;

    if ((s32)count >= GFX_QUEUE_CAPACITY_QueueEightWordAlignedGFXTransfer) {
        /* Queue full: nothing is written. CMP count, #0x60 sets the flags,
         * and ADDS(count, -0x60) sets the same ones. */
        res.count_address_or_queue_word = A_eGfxTransferQueueCount;
        res.flag_a = count;
        res.flag_b = -GFX_QUEUE_CAPACITY_QueueEightWordAlignedGFXTransfer;
        return res;
    }

    /* Claim the next free entry and bump the count. */
    Rec_fiveWordArr200B4B0 *entry = &fiveWordArr200B4B0[count];
    eGfxTransferQueueCount = count + 1;

    entry->unk_00 = src;
    entry->unk_04 = dest;
    entry->unk_08 = size;
    entry->unk_10 = copy_type;

    /* The table word is looked up by copy_type * 4. The LSL sets N/Z from the
     * shifted value and C from bit 30 of copy_type. The following ADDS (entry
     * address plus a small offset) never overflows, so V = 0. */
    u32 copy_offset = copy_type << 2;
    u32 table_word = dword_8000AFC[copy_offset / sizeof(*dword_8000AFC)];
    entry->unk_0C = table_word;

    AddOperands flags = operands_for_flags(copy_offset, (copy_type >> 30) & 1);
    res.count_address_or_queue_word = table_word;
    res.flag_a = flags.a;
    res.flag_b = flags.b;
    return res;
}

/* Typed head of QueueEightWordAlignedGFXTransfer: the original's `mov r3, #4`. */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size) {
    return queue_gfx_transfer_QueueEightWordAlignedGFXTransfer(src, dest, size, GFX_COPY_TYPE_EIGHT_WORD);
}

/* QueueEightWordAlignedGFXTransfer: r0 = src, r1 = dest, r2 = size. */
Next QueueEightWordAlignedGFXTransfer(void) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer res = queue_eight_word_transfer(R0, R1, R2);
    R3 = res.count_address_or_queue_word;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* loc_8000ACA: r0 = src, r1 = dest, r2 = size, r3 = copy type. */
Next loc_8000ACA(void) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer res =
        queue_gfx_transfer_QueueEightWordAlignedGFXTransfer(R0, R1, R2, R3);
    R3 = res.count_address_or_queue_word;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── unused_8000B18 ── */
/* Columns of one row of a GFX transfer list. */
enum { GFX_RECORD_SRC, GFX_RECORD_DEST, GFX_RECORD_SIZE, GFX_RECORD_WORDS };

/* One row of a GFX transfer list: source, destination and size words. */
typedef u32 GfxTransferRecord[GFX_RECORD_WORDS];

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_gfx_transfer_QueueUnk00GFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);
/* generated wrapper: QueueUnk00GFXTransfer calls its typed function queue_gfx_transfer_QueueUnk00GFXTransfer directly (C values, no guest registers) */
static inline void call_QueueUnk00GFXTransfer(u32 src, u32 dest, u32 size) {
    queue_gfx_transfer_QueueUnk00GFXTransfer(src, dest, size, 0);
}

/* unused_8000B18: walks a list of GFX transfer records and queues each one,
 * until a record whose source word is zero ends the list. */
static void queue_gfx_transfer_list(GfxTransferRecord *record) {
    for (; (*record)[GFX_RECORD_SRC] != 0; record++) {
        call_QueueUnk00GFXTransfer((*record)[GFX_RECORD_SRC], (*record)[GFX_RECORD_DEST], (*record)[GFX_RECORD_SIZE]);
    }
}

/* unused_8000B18(r0 = list pointer) */
Next unused_8000B18(void) {
    queue_gfx_transfer_list(G(GfxTransferRecord, R0));
    RETURN_TO_CALLER();
}

/* ── decompAndCopyData ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

enum {
    COPY_ENTRY_STRIDE = 12,  /* three words per entry */
    WORD_ALIGN_MASK = 3,     /* size bits that rule out a word copy */
    BURST_ALIGN_MASK = 0x1F, /* size bits that rule out an eight-word burst copy */
    UNPACKED_PREFIX_SIZE = 4 /* leading bytes of unpacked data that are not copied on */
};

#define COPY_SOURCE_COMPRESSED 0x80000000u /* source word flag: LZ77 data */

/* Copy `size` bytes with the widest routine that the size's alignment allows. */
static void copy_block(const u8 *source, u8 *dest, u32 size) {
    if (size & 1) {
        copy_bytes_backward(source, dest, size);
    } else if (size & WORD_ALIGN_MASK) {
        copy_halfwords_CopyHalfwords((uintptr_t)source, (uintptr_t)dest, size);
    } else if (size & BURST_ALIGN_MASK) {
        copy_words_CopyWords((uintptr_t)source, (uintptr_t)dest, size);
    } else {
        copy_by_eight_words_CopyByEightWords((uintptr_t)source, (uintptr_t)dest, size, BURST_ALIGN_MASK);
    }
}

/* Walk a zero-terminated list of graphics/data load entries.
 *  - Plain entry:      { source, dest, byte count } is copied directly.
 *  - Compressed entry: { source | bit 31, dest, buffer } is LZ77-decompressed into
 *    the buffer; if dest is non-null, the buffer's contents after its first word
 *    are then copied to dest. */
CopyListResult process_copy_list(const CopyListEntry *entry) {
    CopyListResult result;

    result.flag_lhs = (uintptr_t)entry;
    result.flag_rhs = 0;

    for (;;) {
        const u8 *source = entry->source;
        u32 source_word = (uintptr_t)source;

        if (source_word == 0) {
            break;
        }

        if (source_word & COPY_SOURCE_COMPRESSED) {
            UnpackBuffer *buffer = entry->buffer;
            bios_lz77_unpack((const void *)(uintptr_t)(source_word & ~COPY_SOURCE_COMPRESSED), (uintptr_t)buffer);
            u8 *dest = entry->dest;

            if (dest != NULL) {
                u32 size = (buffer->header >> 8) - UNPACKED_PREFIX_SIZE;
                copy_block(buffer->data, dest, size);
            }
        } else {
            u8 *dest = entry->dest;
            u32 size = (uintptr_t)entry->buffer;
            copy_block(source, dest, size);
        }

        result.flag_lhs = (uintptr_t)entry;
        result.flag_rhs = COPY_ENTRY_STRIDE;
        entry++;
    }

    return result;
}

/* decompAndCopyData(r0 = copy list): sets the flags as the last advance to the next entry does */
Next decompAndCopyData(void) {
    CopyListResult result = process_copy_list(G(CopyListEntry, R0));
    SET_FLAGS_ADD(result.flag_lhs, result.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── QueueGFXTransfersInList ── */
/* Bit 31 of a transfer's source address: the source is LZ77-packed data that
 * gets unpacked into the entry's buffer before queueing. */
#define GFX_SOURCE_PACKED 0x80000000u

enum {
    UNPACK_HEADER_SIZE = 4,           /* the word in front of unpacked data */
    HWORD_SIZE_REMAINDER_MASK = 3,    /* clear: the size is a whole number of words */
    BURST_SIZE_REMAINDER_MASK = 0x1F, /* clear: the size is a whole number of 32-byte bursts */
    LIST_COPY_BYTE_ALIGNED = 1,
    LIST_COPY_HWORD_ALIGNED = 2,
    LIST_COPY_WORD_ALIGNED = 3
};

/* One request of a transfer list, layout as this function uses it. */
typedef struct {
    const u8 *Source; /* NULL ends the list; may carry GFX_SOURCE_PACKED */
    u32 Dest;
    u32 *Buffer; /* packed source: where the data is unpacked;
                         plain source: holds the byte count instead */
} GfxTransferEntry;

/* What the last handled entry leaves behind. */
typedef struct {
    u32 last_size;        /* byte count of the last queued transfer */
    u32 last_queue_value; /* result of the last queueing, or 0 after an unpack with nothing to queue */
} GfxListResult;

u32 queue_gfx_transfer_QueueByteAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);
u32 queue_gfx_transfer_QueueHwordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);
GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

/* Walk a list of graphics transfer requests, ended by an entry with no source,
 * and queue each one as a copy to its destination.
 *
 * A packed source is LZ77 data that is unpacked into the entry's buffer first;
 * with a destination of 0 it is only unpacked and nothing is queued.
 *
 * Unpacked data begins with a word whose top 24 bits give its total size in
 * bytes, counting that header word itself.
 *
 * last_size and last_queue_value are returned unchanged if no entry sets them.
 */
static GfxListResult queue_gfx_transfers_of_list(const GfxTransferEntry *entry, u32 last_size, u32 last_queue_value) {
    GfxListResult result = {last_size, last_queue_value};

    for (;; entry++) {
        const u8 *source = entry->Source;
        if (source == NULL) {
            break; /* end of the list */
        }

        u32 src, dest, size;

        if ((uintptr_t)source & GFX_SOURCE_PACKED) {
            /* Unpack the compressed graphics into the scratch buffer. */
            u32 *buffer = entry->Buffer;
            bios_lz77_unpack(source - GFX_SOURCE_PACKED, (uintptr_t)buffer);
            result.last_queue_value = 0;

            dest = entry->Dest;
            if (dest == 0) {
                continue; /* unpacked only; nothing to queue */
            }

            src = (uintptr_t)(buffer + 1);              /* skip the size header, */
            size = (*buffer >> 8) - UNPACK_HEADER_SIZE; /* which counts itself */
        } else {
            src = (uintptr_t)source;
            dest = entry->Dest;
            size = (uintptr_t)entry->Buffer; /* the byte count */
        }

        result.last_size = size;

        /* Queue the copy at the widest alignment its size permits: 32-byte
         * bursts when the size is a multiple of 32, else word, halfword or byte. */
        if (size & 1) {
            result.last_queue_value =
                queue_gfx_transfer_QueueByteAlignedGFXTransfer(src, dest, size, LIST_COPY_BYTE_ALIGNED);
        } else if (size & HWORD_SIZE_REMAINDER_MASK) {
            result.last_queue_value =
                queue_gfx_transfer_QueueHwordAlignedGFXTransfer(src, dest, size, LIST_COPY_HWORD_ALIGNED);
        } else if (size & BURST_SIZE_REMAINDER_MASK) {
            result.last_queue_value =
                queue_gfx_transfer_QueueWordAlignedGFXTransfer(src, dest, size, LIST_COPY_WORD_ALIGNED)
                    .count_address_or_queue_word;
        } else {
            result.last_queue_value = queue_eight_word_transfer(src, dest, size).count_address_or_queue_word;
        }
    }

    return result;
}

/* Queues a list and returns what the last queueing gave; entry_value if nothing was queued. */
u32 queue_gfx_list_returning_last(u32 *list, u32 entry_value) {
    return queue_gfx_transfers_of_list((const GfxTransferEntry *)list, 0, entry_value).last_queue_value;
}

/* The same for callers that need none of what the last entry leaves behind. */
void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list) {
    queue_gfx_transfers_of_list((const GfxTransferEntry *)list, 0, 0);
}

/* QueueGFXTransfersInList(r0 = transfer list) -> r2 = last queued size, r3 = last queueing result */
Next QueueGFXTransfersInList(void) {
    GfxListResult result = queue_gfx_transfers_of_list(G(GfxTransferEntry, R0), R2, R3);
    R2 = result.last_size;
    R3 = result.last_queue_value;
    RETURN_TO_CALLER();
}

/* ── unused_8000BEC ── */
/* Sum of the LCD vertical counter (VCOUNT, LY) and the 32-bit word at 0x02009CC0.
 * Not called by any code in the game. The result is left in r0. */
static u32 sum_vcount_and_counter(void) {
    u32 vcount = REG_VCOUNT;
    u32 counter = dword_2009CC0;
    return vcount + counter;
}

/* unused_8000BEC: no inputs; clobbers r0 and r1 */
Next unused_8000BEC(void) {
    (void)sum_vcount_and_counter();
    RETURN_TO_CALLER();
}

/* ── memory_bcdConvert ── */
/* memory_bcdConvert: packs the value into 8 BCD nibbles, saturating at BCD_MAX_VALUE. Input: the value
 * to convert. The two extra inputs are passed through unchanged on the saturated path; the loop path
 * leaves them as the final digits and 0. */

#define BCD_MAX_VALUE        99999999u   /* largest convertible value (8 decimal digits) */
#define BCD_SATURATED_PACKED 0x99999999u /* packed result for values above BCD_MAX_VALUE */
#define BCD_DIGIT_COUNT      8           /* number of nibbles in the packed result */

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b) {
    BcdResult res;

    /* Saturate when value - BCD_MAX_VALUE is non-negative (signed N flag clear). */
    if ((s32)(value - BCD_MAX_VALUE) >= 0) {
        res.packed_digits = BCD_SATURATED_PACKED;
        res.limit_or_divisor = BCD_MAX_VALUE;
        res.digits_or_passthrough_a = passthrough_a;
        res.counter_or_passthrough_b = passthrough_b;
        res.flag_a = value;
        res.flag_b = 0u - BCD_MAX_VALUE;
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
    res.limit_or_divisor = divisor; /* last table entry (1) */
    res.digits_or_passthrough_a = digits;
    res.counter_or_passthrough_b = 0; /* loop counter ends at zero */
    res.flag_a = digits;
    res.flag_b = 0;
    return res;
}

Next memory_bcdConvert(void) {
    BcdResult res = bcd_convert_memory_bcdConvert(R0, R2, R3);
    R0 = res.packed_digits;
    R2 = res.digits_or_passthrough_a;
    R3 = res.counter_or_passthrough_b;
    RETURN_TO_CALLER();
}

/* ── countHexDigits_8000C5C ── */
/* Number of hex digits in value, with 0 counting as one digit.
 * Each loop pass drops the lowest nibble, so the loop runs once per digit. */
u32 count_hex_digits_countHexDigits_8000C5C(u32 value) {
    u32 digits;

    if (value == 0) {
        return 1;
    }

    digits = 0;
    while (value != 0) {
        digits++;
        value >>= 4;
    }
    return digits;
}

Next countHexDigits_8000C5C(void) {
    u32 count = count_hex_digits_countHexDigits_8000C5C(R0);
    R0 = count;
    RETURN_TO_CALLER();
}

/* ── ShuffleByteList_PrimaryRNG ── */
PositiveRngResult step_positive_rng(void);

/* BIOS Div (svc 6): signed division. Returns the remainder the BIOS leaves
 * next to the quotient. */
static u32 bios_div_ShuffleByteList_PrimaryRNG(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).remainder;
}

/* What the shuffle hands back to its caller. */

/* Swap random pairs of bytes in the list, count times. Each pass draws two
 * indices in [0, modulus) and swaps the bytes at those indices. */
ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count) {
    ShuffleState state;
    u32 index_a, index_b;
    u8 byte_a, byte_b;

    do {
        index_a = bios_div_ShuffleByteList_PrimaryRNG(step_positive_rng().value, modulus);
        index_b = bios_div_ShuffleByteList_PrimaryRNG(step_positive_rng().value, modulus);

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
    ShuffleState state = shuffle_byte_list_ShuffleByteList_PrimaryRNG(G(u8, list_address), R1, R2);
    R0 = list_address;
    R1 = state.modulus;
    R3 = state.last_index;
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
    if (denominator == 0 || denominator == -1) {
        return 0;
    }
    return numerator % denominator;
}

/* Swap bytes of a list at random positions, `count` times. Each swap draws two secondary-RNG
 * values and reduces each modulo `modulus`. Runs at least once; a count of 0 wraps around. */
static void shuffle_byte_list_ShuffleByteList_SecondaryRNG(u8 *list, s32 modulus, u32 count) {
    do {
        s32 first_index = div_remainder(call_GetPositiveSignedRNGSecondary_ShuffleByteList_SecondaryRNG(), modulus);
        s32 second_index = div_remainder(call_GetPositiveSignedRNGSecondary_ShuffleByteList_SecondaryRNG(), modulus);

        u8 first_byte = list[first_index];
        list[first_index] = list[second_index];
        list[second_index] = first_byte;

        count--;
    } while (count != 0);
}

/* ShuffleByteList_SecondaryRNG(r0 = list, r1 = modulus, r2 = count).
 * The original pushes and pops r0 and r1 around its calls, so both are restored on return. */
Next ShuffleByteList_SecondaryRNG(void) {
    u32 list = R0;
    u32 modulus = R1;
    shuffle_byte_list_ShuffleByteList_SecondaryRNG(G(u8, list), (s32)modulus, R2);
    R0 = list;
    R1 = modulus;
    RETURN_TO_CALLER();
}

/* ── ShuffleHwordList_PrimaryRNG ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_ShuffleHwordList_PrimaryRNG(void) {
    return step_positive_rng().value;
}

/* Pick a random slot index in [0, divisor) using the primary RNG.
 * The BIOS Div (svc 6) remainder has the sign of the dividend, like C's %.
 * The RNG value is positive, so the signed modulo matches the original. */
static u32 random_slot_index(u32 divisor) {
    u32 rng = call_GetPositiveSignedRNG_ShuffleHwordList_PrimaryRNG();
    return (s32)rng % (s32)divisor;
}

/* Swap two randomly chosen halfwords of a list, `count` times.
 * base = list address, divisor = slot count, count = number of swaps.
 * The loop is do-while on purpose: count == 0 wraps and loops, as the original's sub/bne does. */
void shuffle_hword_pair(u16 *base, u32 divisor, u32 count) {
    /* the interface takes the list address as a number */
    u16 *list = base;

    do {
        u32 indexA = random_slot_index(divisor);
        u32 indexB = random_slot_index(divisor);

        u16 valueA = list[indexA];
        u16 valueB = list[indexB];
        list[indexA] = valueB; /* swap the two halfwords */
        list[indexB] = valueA;
    } while (--count != 0);
}

/* ShuffleHwordList_PrimaryRNG(r0 = list, r1 = slot count, r2 = swap count)
 * The RNG wrappers overwrite r0 and r1, so restore them as the original does. */
Next ShuffleHwordList_PrimaryRNG(void) {
    u32 base = R0;
    u32 divisor = R1;
    shuffle_hword_pair(G(u16, base), divisor, R2);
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
u32 shuffle_hword_list(u16 *entries, u32 count, u32 divisor) {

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
    R2 = shuffle_hword_list(G(u16, list), R2, divisor);
    R0 = list;
    R1 = divisor;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── unused_8000D4A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_unused_8000D4A(void) {
    return step_positive_rng().value;
}

/* Pick a byte from a table at a random index: roll the RNG (the value
 * advances the generator), take it modulo divisor, and read the byte at
 * table + index. Returns the byte, zero-extended. */
static u8 random_table_entry(u8 *table, u32 divisor) {
    u32 roll = call_GetPositiveSignedRNG_unused_8000D4A();
    return table[bios_divide(roll, divisor).remainder];
}

/* unused_8000D4A(r0 = table base, r1 = divisor) -> r0 = table byte */
Next unused_8000D4A(void) {
    R0 = random_table_entry(G(u8, R0), R1);
    RETURN_TO_CALLER();
}

/* ── unused_8000D5E ── */
/* Shortest array that has anything to sort. */
enum { MIN_SORT_LENGTH = 2 };

/* One pass of a byte-array sort that grows a sorted prefix. For each i from 1
 * to count-1, the byte at i is carried down into the prefix [0, i). Each prefix
 * byte at least as large as the carried value is replaced by it, and the byte
 * it displaces becomes the new carried value. The largest carried value ends up
 * at position i. Bytes are compared as unsigned. */
static void bubble_byte_prefixes(u8 *base, s32 count) {
    if (count < MIN_SORT_LENGTH) {
        return;
    }
    for (s32 i = 1; i < count; i++) {
        u8 carried = base[i];
        for (s32 j = 0; j < i; j++) {
            u8 existing = base[j];
            if (carried <= existing) {
                base[j] = carried;
                carried = existing;
            }
        }
        base[i] = carried;
    }
}

/* unused_8000D5E(r0 = base, r1 = count): no results, no flags. */
Next unused_8000D5E(void) {
    bubble_byte_prefixes(G(u8, R0), (s32)R1);
    RETURN_TO_CALLER();
}

/* ── memory_bcd_8000D84 ── */
/* BCD digits of a broken-down time, packed into one word:
 * byte 3 = hours, byte 2 = minutes, byte 1 = seconds, byte 0 = hundredths. */

PlayTimeHMSF break_play_time(u32 play_ticks);
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);

/* Largest play-time frame count shown normally; anything above renders as 99:59:59.99. */
#define MAX_PLAYTIME_FRAMES 0x1499727
/* BCD 99:59:59.99 */
#define CAPPED_PLAYTIME_BCD 0x99595999u

enum { PLAYTIME_FRAMES_PER_SECOND = 60, HUNDREDTHS_PER_SECOND = 100 };

static s32 bios_div(s32 numerator, s32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* Play-time frames -> packed BCD for the save screen's time display.
 * Anything past the cap (~100h of frames) renders as the sentinel 99:59:59.99. */
struct PackedBcd playtime_to_bcd(u32 frames, u32 r2_in, u32 r3_in) {
    struct PackedBcd out;

    if ((s32)frames > MAX_PLAYTIME_FRAMES) {
        out.packed = CAPPED_PLAYTIME_BCD;
        out.r2_out = r2_in;
        out.r3_out = r3_in;
        return out;
    }

    PlayTimeHMSF time = break_play_time(frames);

    u32 hours_bcd = bcd_convert_memory_bcdConvert(time.hours, 0, 0).packed_digits;
    u32 minutes_bcd = bcd_convert_memory_bcdConvert(time.minutes, 0, 0).packed_digits;
    u32 seconds_bcd = bcd_convert_memory_bcdConvert(time.seconds, 0, 0).packed_digits;
    /* leftover frames (1/60s) -> hundredths of a second */
    s32 hundredths = bios_div(time.frames * HUNDREDTHS_PER_SECOND, PLAYTIME_FRAMES_PER_SECOND);
    u32 centis_bcd = bcd_convert_memory_bcdConvert(hundredths, 0, 0).packed_digits;

    out.packed = centis_bcd + (hours_bcd << 24) + (minutes_bcd << 16) + (seconds_bcd << 8);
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
#define PLAY_TICKS_PER_HOUR   0x34BC0 /* 216000 */
#define PLAY_TICKS_PER_MINUTE 0xE10   /* 3600 */
#define PLAY_TICKS_PER_SECOND 0x3C    /* 60 */

/* Split a play-time tick count into hours, minutes, seconds and leftover frames.
 * Signed division and remainder match the BIOS Div (SWI 6) the original uses. */
PlayTimeHMSF break_play_time(u32 play_ticks) {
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
/* Upper limit of the game-time frame counter. */
#define GAME_TIME_FRAMES_MAX 0x14988F0

typedef struct {
    u32 frames;      /* the new, capped frame count */
    S2001c04 *state; /* the struct holding the counter */
    bool carry;
    bool overflow;
} GameTimeResult;

/* Shared tail (loc_8000E20): write the play-time frame count. */
static void store_game_time_frames(S2001c04 *state, u32 frames) {
    state->GameTimeFrames = frames;
}

/* Advance the play-time counter by one frame, stopping at the maximum. */
static GameTimeResult cap_increment_game_time_frames(void) {
    GameTimeResult result;
    u32 cap = GAME_TIME_FRAMES_MAX;
    u32 next;

    result.state = eToolkit.S2001c04_Ptr;
    next = result.state->GameTimeFrames + 1;

    if ((s32)next > (s32)cap) {
        result.frames = cap;
        result.carry = false;
        result.overflow = false;
    } else {
        /* In range: flags are those of comparing the count with the cap. */
        result.frames = next;
        result.carry = next >= cap;
        result.overflow = (((next ^ cap) & (next ^ (next - cap))) >> 31) != 0;
    }

    store_game_time_frames(result.state, result.frames);
    return result;
}

/* CapIncrementGameTimeFrames() -> r0 = frames, r1 = cap, r3 = state struct, nz c v */
Next CapIncrementGameTimeFrames(void) {
    GameTimeResult r = cap_increment_game_time_frames();
    R0 = r.frames;
    R1 = GAME_TIME_FRAMES_MAX;
    R3 = (u32)(uintptr_t)r.state;
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* loc_8000E20(r0 = frames, r3 = state struct): store only; flags and registers are unchanged. */
Next loc_8000E20(void) {
    store_game_time_frames(G(S2001c04, R3), R0);
    RETURN_TO_CALLER();
}

/* ── toolkit_getS2001c04Word18_8000E28 ── */

/* Read the word at +0x18 of the struct the toolkit's S2001c04 pointer refers to. */
S2001c04Read read_s2001c04_field_18(void) {
    S2001c04Read result;

    result.structPtr = eToolkit.S2001c04_Ptr;
    result.value = result.structPtr->GameTimeFrames;
    return result;
}

Next toolkit_getS2001c04Word18_8000E28(void) {
    S2001c04Read result = read_s2001c04_field_18();
    R0 = result.value;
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
 * The routine first draws the RNG once to size a "stir" (high two bits of
 * that draw plus the low two bits of the current frame counter), burns that
 * many more draws plus one, and keeps the last draw (masked to 16 bits) as
 * the roll. It then sums the whole table, takes the roll modulo the total via
 * BIOS Div, adds one to get a target in [1, total], and walks the table from
 * index 0 until the running weight reaches the target. If the walk runs past
 * the end of the table it falls back to index 0.
 *
 * The result holds the chosen index and the last table byte the walk loaded
 * (on the fallback path that is the final entry, not the returned index's
 * byte).
 */

enum {
    FRAME_STIR_MASK = 3 /* frame counter bits that add to the RNG stir */
};

RngStep advance_rng_GetRNG(void);

weighted_pick pick_weighted_index(u8 *table, s32 count) {
    /* Stir the RNG: one draw to size the stir, then that many more. */
    u32 rng = advance_rng_GetRNG().result;
    u32 frame = *eToolkit.CurFramePtr;
    s32 extra_draws = (rng >> 30) + (frame & FRAME_STIR_MASK);

    do {
        rng = advance_rng_GetRNG().result;
    } while (--extra_draws >= 0);
    rng &= 0xFFFF;

    /* Total weight over all entries. The original sums back to front and
     * reads one entry even for a zero-count table (table[-1]), so a
     * do-while keeps that exact behaviour. */
    s32 total = 0;
    s32 i = count - 1;
    do {
        total += table[i];
    } while (--i >= 0);

    /* Target point in [1, total]: the division remainder plus one. */
    s32 target = bios_divide(rng, total).remainder + 1;

    /* First index whose running weight reaches the target; if the walk
     * passes the end of the table, fall back to index 0. The last byte
     * loaded is part of the result. */
    weighted_pick res;
    s32 run = 0;
    s32 picked = 0;
    for (;;) {
        res.last_weight = table[picked];
        run += res.last_weight;
        if (run >= target) {
            break;
        }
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
    weighted_pick pick = pick_weighted_index(G(u8, R0), (s32)R1);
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
enum {
    EMPTY_BYTE = 0xFF /* marks a byte to be removed; also fills the freed tail */
};

static void compact_and_fill_ff(u8 *buf, u32 len) {
    u8 *end = buf + len;
    u8 *src = buf;
    u8 *dst = buf;
    u32 remaining = len;

    do {
        u8 byte = *src;
        if (byte != EMPTY_BYTE) {
            *dst = byte;
            dst++;
        }
        src++;
        remaining--;
    } while (remaining != 0);

    while (dst != end) {
        *dst = EMPTY_BYTE;
        dst++;
    }
}

/* unused_8000E90: r0 = buffer, r1 = length. No results. */
Next unused_8000E90(void) {
    compact_and_fill_ff(G(u8, R0), R1);
    RETURN_TO_CALLER();
}

/* ── compactHalfwordArraySkipFFFF ── */
/* Compact a halfword array in place: copy every entry that is not 0xFFFF to the
 * front, preserving order, then fill the freed tail with 0xFFFF.
 * The loop runs at least once, as in the original do-while. */
#define EMPTY_HALFWORD 0xFFFF

void compact_halfword_array_skip_ffff(u16 *array, u32 count) {

    u16 *read = array;
    u16 *write = read;
    u16 *end = read + count;

    do {
        u16 value = *read;
        if (value != EMPTY_HALFWORD) {
            *write = value;
            write++;
        }
        read++;
    } while (--count != 0);

    /* Fill the slots vacated by skipped entries with the empty marker. */
    while (write != end) {
        *write = EMPTY_HALFWORD;
        write++;
    }
}

/* compactHalfwordArraySkipFFFF(array, count) */
Next compactHalfwordArraySkipFFFF(void) {
    compact_halfword_array_skip_ffff(G(u16, R0), R1);
    RETURN_TO_CALLER();
}

/* ── GetTitleScreenIconCount ── */
/* Title-screen reward icons: the flags and chip counts that earn them, and their bits in the mask */
enum {
    /* story flags */
    SIDE_STORY_EVENT_FLAG = 0x0E00,
    COMPLETED_EVENT_A_FLAG = 0x0370,
    COMPLETED_EVENT_B_FLAG = 0x0340,
    STORY_CLEAR_FIRST_FLAG = 0x03BD,
    STORY_CLEAR_FLAG_COUNT = 5,

    /* chip categories passed to the chip counter */
    CHIP_CATEGORY_A = 0,
    CHIP_CATEGORY_B = 1,
    CHIP_CATEGORY_C = 2,
    CHIP_CATEGORY_D = 5,
    CHIP_CATEGORY_E = 4,

    /* chips needed in each category to earn its icon */
    CHIP_CATEGORY_A_GOAL = 200,
    CHIP_CATEGORY_B_GOAL = 39,
    CHIP_CATEGORY_C_GOAL = 5,
    CHIP_CATEGORY_D_GOAL = 15,
    CHIP_CATEGORY_E_GOAL = 29,

    /* bits of the earned-icon mask */
    ICON_SIDE_STORY = 0x80,
    ICON_CHIPS_A = 0x40,
    ICON_CHIPS_B = 0x20,
    ICON_CHIPS_C = 0x10,
    ICON_CHIPS_D = 0x08,
    ICON_CHIPS_E = 0x04,
    ICON_COMPLETED_EVENT_A = 0x02,
    ICON_COMPLETED_EVENT_B = 0x100,
    ICON_STORY_CLEAR = 0x200
};

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_set(u16 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return !((result.value & result.mask) == 0);
}

u32 count_event_chips(s32 chip_type);
/* generated wrapper: countEventFlagChips_81207F8 calls its typed function count_event_chips directly (C values, no guest registers) */
static inline u32 call_get_progress_stat(u32 index) {
    return count_event_chips((s32)index);
}

EventFlagRange test_event_flag_range_from_immediate(u32 flagHigh, u32 flagLow, u32 count);
/* generated wrapper: TestEventFlagRangeFromImmediate calls its typed function test_event_flag_range_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_range_set(u16 flag, u32 count) {
    EventFlagRange result = test_event_flag_range_from_immediate(flag >> 8, flag & 0xFF, count);
    return !(result.allSet == 0);
}

/* Tally the icons the player has earned for the title screen.
 * Returns the count and a bitmask indicating which of 9 possible slots are filled. */
TitleScreenIcons count_title_screen_icons(void) {
    u32 count = 0;
    u32 mask = 0;

    /* special side-story event */
    if (call_event_flag_set(SIDE_STORY_EVENT_FLAG)) {
        count++;
        mask |= ICON_SIDE_STORY;
    }

    /* one icon for each chip category that has reached its goal */
    if (call_get_progress_stat(CHIP_CATEGORY_A) >= CHIP_CATEGORY_A_GOAL) {
        count++;
        mask |= ICON_CHIPS_A;
    }

    if (call_get_progress_stat(CHIP_CATEGORY_B) >= CHIP_CATEGORY_B_GOAL) {
        count++;
        mask |= ICON_CHIPS_B;
    }

    if (call_get_progress_stat(CHIP_CATEGORY_C) >= CHIP_CATEGORY_C_GOAL) {
        count++;
        mask |= ICON_CHIPS_C;
    }

    if (call_get_progress_stat(CHIP_CATEGORY_D) >= CHIP_CATEGORY_D_GOAL) {
        count++;
        mask |= ICON_CHIPS_D;
    }

    if (call_get_progress_stat(CHIP_CATEGORY_E) >= CHIP_CATEGORY_E_GOAL) {
        count++;
        mask |= ICON_CHIPS_E;
    }

    /* completed events */
    if (call_event_flag_set(COMPLETED_EVENT_A_FLAG)) {
        count++;
        mask |= ICON_COMPLETED_EVENT_A;
    }

    if (call_event_flag_set(COMPLETED_EVENT_B_FLAG)) {
        count++;
        mask |= ICON_COMPLETED_EVENT_B;
    }

    /* the whole run of story-clear flags is set */
    if (call_event_flag_range_set(STORY_CLEAR_FIRST_FLAG, STORY_CLEAR_FLAG_COUNT)) {
        count++;
        mask |= ICON_STORY_CLEAR;
    }

    TitleScreenIcons result = {count, mask};
    return result;
}

/* GetTitleScreenIconCount() -> r0 = icon count, r1 = icon bitmask */
Next GetTitleScreenIconCount(void) {
    TitleScreenIcons icons = count_title_screen_icons();
    R0 = icons.count;
    R1 = icons.bitmask;
    RETURN_TO_CALLER();
}
