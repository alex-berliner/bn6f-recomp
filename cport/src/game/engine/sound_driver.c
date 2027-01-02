/*
 * engine/sound_driver.c
 * The music player: mixer start, track commands and tone channels.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── SoundMain ── */
/* Sound driver work area (SoundInfo), pointed to by byte_3007FF0 */
#define SOUND_ID_NUMBER            0x68736D53u /* "Smsh": driver is initialised and idle */
#define oSoundInfo_Ident           0x00
#define oSoundInfo_PcmDmaCounter   0x04
#define oSoundInfo_PcmDmaPeriod    0x0B
#define oSoundInfo_MaxLines        0x0C
#define oSoundInfo_SamplesPerFrame 0x10
#define oSoundInfo_MPlayMainHead   0x20
#define oSoundInfo_MusicPlayerHead 0x24
#define oSoundInfo_CgbSound        0x28

#define PCM_BUFFER_OFFSET 0x350
#define PCM_BUFFER_SIZE   0x630

/* Stack frame shared with SoundMainRAM */
#define FRAME_SIZE              0x18
#define FRAME_PCM_POSITION      0x08
#define FRAME_SCANLINE_DEADLINE 0x14
#define FRAME_SOUND_INFO        0x18 /* first of the saved registers above the frame */

/* register form: builds the stack frame that SoundMainRAM reads and unwinds (it restores the
 * saved registers and returns to our caller), and hands it its working values in r0-r8. */
Next SoundMain(void) {
    R0 = LD32(A_byte_3007FF0); /* r0 = SoundInfo */
    R2 = SOUND_ID_NUMBER;
    R3 = LD32(R0 + oSoundInfo_Ident);
    if (R2 != R3) { /* driver busy or not set up: do nothing */
        SET_FLAGS_CMP(R2, R3);
        RETURN_TO_CALLER();
    }
    ST32(R0 + oSoundInfo_Ident, R3 + 1); /* lock the driver while it runs */

    /* save r4-r7 and lr, then SoundInfo and r8-r11 */
    SP -= 20;
    ST32(SP + 0, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);
    R1 = R8;
    R2 = R9;
    R3 = R10;
    R4 = R11;
    SP -= 20;
    ST32(SP + 0, R0);
    ST32(SP + 4, R1);
    ST32(SP + 8, R2);
    ST32(SP + 12, R3);
    ST32(SP + 16, R4);
    SP -= FRAME_SIZE;

    /* scanline by which mixing must stop (0 = no limit) */
    R1 = LD8(R0 + oSoundInfo_MaxLines);
    if (R1 != 0) {
        R2 = LD8(A_VerticalCounter_LY_);
        if (R2 < 160) {
            R2 += 228; /* count lines on from the last VBlank */
        }
        R1 += R2;
    }
    ST32(SP + FRAME_SCANLINE_DEADLINE, R1);

    /* advance the music players, if any are registered */
    R3 = LD32(R0 + oSoundInfo_MPlayMainHead);
    SET_FLAGS_CMP(R3, 0); /* flags the callbacks are entered with */
    if (R3 != 0) {
        R0 = LD32(R0 + oSoundInfo_MusicPlayerHead);
        GUEST_CALL_ADDR(R3);
        R0 = LD32(SP + FRAME_SOUND_INFO);
    }

    /* update the Game Boy sound channels */
    R3 = LD32(R0 + oSoundInfo_CgbSound);
    GUEST_CALL_ADDR(R3);
    R0 = LD32(SP + FRAME_SOUND_INFO);

    /* find this frame's slice of the PCM buffer (flags stay as the callback left them) */
    R3 = LD32(R0 + oSoundInfo_SamplesPerFrame);
    R8 = R3;
    R5 = R0 + PCM_BUFFER_OFFSET;
    R4 = LD8(R0 + oSoundInfo_PcmDmaCounter);
    R7 = R4 - 1;
    if (R4 > 1) {
        R1 = LD8(R0 + oSoundInfo_PcmDmaPeriod) - R7;
        R2 = R8 * R1;
        R5 += R2;
    }
    ST32(SP + FRAME_PCM_POSITION, R5);
    R6 = PCM_BUFFER_SIZE;

    /* continue in the mixer, which was copied to IWRAM */
    R3 = A_byte_3005700 + 1;
    GUEST_CALL(SoundMainRAM_iwram_03005700);
    RETURN_TO_CALLER();
}

/* ── SoundMainBTM ── */
/* Size of the sound engine's work/state block, in 32-bit words (64 bytes). */
enum { SOUND_BLOCK_WORDS = 16 };

/* Zero the sound work/state block, one word at a time in ascending order. */
static void clear_sound_block(u32 *block) {
    u32 word;
    for (word = 0; word < SOUND_BLOCK_WORDS; word++) {
        block[word] = 0;
    }
}

/* SoundMainBTM(r0 = dest, r4 = preserved) -> r3 = 0, r4 = r12 = original r4 */
Next SoundMainBTM(void) {
    u32 original_r4 = R4; /* the original saves r4 in r12 and restores it */
    clear_sound_block(G(u32, R0));
    R3 = 0;
    R12 = original_r4;
    R4 = original_r4;
    RETURN_TO_CALLER();
}

/* ── RealClearChain ── */
/* RealClearChain: 0814E044-0814E064 THUMB, bn6f libs.s:21675 */
/*   inputs:  r0 (node)
 *   outputs: -
 *   clobbers: nz c v r1 r2 r3
 *   preserved: r0 */

/* Unlink a node from its chain and mark it as not in any chain. */
void clear_chain_link(Rec_clear_chain_link_node *node) {
    Rec_clear_chain_link_owner *owner = node->unk_2C;
    if (owner == 0) {
        return; /* not in a chain, nothing to do */
    }

    Rec_clear_chain_link_next *next = node->unk_34;
    Rec_clear_chain_link_prev *prev = node->unk_30;

    /* Splice the node out: the previous node, or the owner's head if this was first. */
    if (prev != 0) {
        prev->unk_34 = (uintptr_t)next;
    } else {
        owner->unk_20 = (uintptr_t)next;
    }

    /* Point the next node back at the previous one. */
    if (next != 0) {
        next->unk_30 = (uintptr_t)prev;
    }

    node->unk_2C = 0;
}

/* RealClearChain(r0 = node) */
Next RealClearChain(void) {
    clear_chain_link(G(Rec_clear_chain_link_node, R0));
    RETURN_TO_CALLER();
}

/* ── ply_fine ── */
/* Sound track and voice layouts as this function uses them. */
typedef struct SoundVoice {
    u8 status;
    u8 pad_01[0x33];
    struct SoundVoice *next;
} SoundVoice;

typedef struct SoundTrackLayout {
    u8 flags;
    u8 pad_01[0x1F];
    SoundVoice *voices;
} SoundTrackLayout;

enum {
    VOICE_ACTIVE_MASK = 0xC7, /* any of these status bits: the voice is sounding */
    VOICE_STOP_FLAG = 0x40    /* asks the voice to stop */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_chain_link(Rec_clear_chain_link_node *node);
/* generated wrapper: RealClearChain calls its typed function clear_chain_link directly (C values, no guest registers) */
static inline void call_RealClearChain(Rec_clear_chain_link_node *node) {
    clear_chain_link(node);
}

/* Release the track's active sound channels and stop playback. */
void finish_track(FinishTrackRecord *track) {
    SoundTrackLayout *music_track = (SoundTrackLayout *)track;
    SoundVoice *voice = music_track->voices;

    while (voice != NULL) {
        u8 status = voice->status;
        if (status & VOICE_ACTIVE_MASK) {
            voice->status = status | VOICE_STOP_FLAG;
        }

        call_RealClearChain((Rec_clear_chain_link_node *)voice);

        SoundVoice *next = voice->next;
        if (next == voice) {
            /* Break a self-link at the end of the chain. */
            voice->next = NULL;
            break;
        }
        voice = next;
    }

    music_track->flags = 0;
}

Next ply_fine(void) {
    finish_track(G(FinishTrackRecord, R1));
    RETURN_TO_CALLER();
}

/* ── sound_copyJumpTable_814E09C ── */
ScriptPointerCheck validate_script_pointer(u32 address, u32 script, bool overflow);

#define SCRIPT_TABLE_WORDS 0x24

/* Copy the 36-word table at battleObjectScriptOpcodeTable_81C0418 to dest, running each word through the
 * script pointer check on the way. */
void copy_script_pointer_table(u32 *dest) {
    const u32 *source = battleObjectScriptOpcodeTable_81C0418;

    for (s32 i = 0; i < SCRIPT_TABLE_WORDS; i++) {
        u32 word = *source;

        /* Only the checked word is used, so the check's incoming overflow state does not matter. */
        *dest = validate_script_pointer((uintptr_t)source, word, false).script;
        dest++;
        source++;
    }
}

/* sound_copyJumpTable_814E09C(r0 = destination table); leaves the return address in r12 */
Next sound_copyJumpTable_814E09C(void) {
    R12 = LR;
    copy_script_pointer_table(G(u32, R0));
    RETURN_TO_CALLER();
}

/* ── sub_814E0B4 ── */
ScriptPointerCheck validate_script_pointer(u32 address, u32 script, bool overflow);

/* Fetch the byte at the script pointer, then validate the pointer: the byte is
 * rejected (becomes 0) if the address is outside the allowed script range.
 * The validation takes the pointer as a game address, so both forms are passed in. */
ScriptPointerCheck read_and_validate_script_byte(const u8 *script_cursor, u32 script_addr, bool overflow) {
    u8 script_byte = *script_cursor;

    return validate_script_pointer(script_addr, script_byte, overflow);
}

/* sub_814E0B4(r2 = script pointer) -> r3, C, V (from the validation routine) */
Next sub_814E0B4(void) {
    ScriptPointerCheck check = read_and_validate_script_byte(G(u8, R2), R2, OVERFLOW_FLAG());
    R3 = check.script;
    SET_FLAGS_CMP(check.cmpLhs, check.cmpRhs);
    RETURN_TO_CALLER();
}

/* ── battleObject_validateScriptPointer_814E0B6 ── */
/* The script pointer's address shifted by this is zero below 0x02000000 (below RAM). */
#define SCRIPT_POINTER_REGION_SHIFT 25

/* Clear `script` if the script pointer `address` points below RAM.
 * The original also compares such addresses against battleObjectScriptOpcodeTable_81C0418, but none
 * of them can reach it, so all of them are rejected. */
ScriptPointerCheck validate_script_pointer(u32 address, u32 script, bool overflow) {
    /* operands {a, b} such that CMP a, b gives the wanted [carry][overflow] */
    static const u32 flagOperands[2][2][2] = {
        {{0, 1}, {0x7FFFFFFF, 0xFFFFFFFF}},
        {{0, 0}, {0x80000000, 1}},
    };
    ScriptPointerCheck result;
    u32 region = address >> SCRIPT_POINTER_REGION_SHIFT;
    bool carry = false;

    if (region != 0) {
        /* accepted: carry is the last bit shifted out, overflow is left as it was */
        result.script = script;
        carry = (address >> (SCRIPT_POINTER_REGION_SHIFT - 1)) & 1;
    } else {
        /* rejected: carry and overflow end up clear */
        result.script = 0;
        overflow = false;
    }

    result.region = region;
    result.cmpLhs = flagOperands[carry][overflow][0];
    result.cmpRhs = flagOperands[carry][overflow][1];
    return result;
}

/* battleObject_validateScriptPointer_814E0B6(r2 = address, r3 = script) -> r3, flags; r0 preserved */
Next battleObject_validateScriptPointer_814E0B6(void) {
    ScriptPointerCheck check = validate_script_pointer(R2, R3, OVERFLOW_FLAG());
    R3 = check.script;
    SET_FLAGS_CMP(check.cmpLhs, check.cmpRhs);
    SET_FLAGS_NZ(check.region);
    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateRoutineAndAdvancePC_814E0D0 ── */
ScriptPointerCheck validate_script_pointer(u32 address, u32 script, bool overflow);

typedef struct {
    u32 cursor;               /* address the script byte was read from */
    ScriptPointerCheck check; /* the byte after validating that address */
} ScriptByteRead;

/* Advance the object's script PC past `cursor`, fetch the script byte at
 * `cursor`, then validate the pointer it was read from. */
static ScriptByteRead fetch_script_byte(BattleObject *object, const u8 *cursor) {
    u32 address = (uintptr_t)cursor;
    u32 next = address + 1;
    object->XVelocity = next; /* the script PC is kept in this field */
    u8 command = *cursor;
    /* signed overflow of the PC increment, which the validator takes over */
    bool overflow = (s32)address >= 0 && (s32)next < 0;
    return (ScriptByteRead){address, validate_script_pointer(address, command, overflow)};
}

/* Fetch the next byte of the object's script, starting from its saved PC. */
static ScriptByteRead fetch_saved_script_byte(BattleObject *object) {
    return fetch_script_byte(object, (const u8 *)object->XVelocity);
}

/* Step the object's script past its next byte and return that byte (0 if the address is rejected). */
ScriptPointerCheck read_next_script_byte(BattleObject *object) {
    return fetch_saved_script_byte(object).check;
}

/* battleObject_runUpdateRoutineAndAdvancePC_814E0D0(r1 = object) -> r2, r3, flags */
Next battleObject_runUpdateRoutineAndAdvancePC_814E0D0(void) {
    ScriptByteRead read = fetch_saved_script_byte(G(BattleObject, R1));
    R2 = read.cursor;
    R3 = read.check.script;
    SET_FLAGS_CMP(read.check.cmpLhs, read.check.cmpRhs);
    SET_FLAGS_NZ(read.check.region);
    RETURN_TO_CALLER();
}

/* loc_814E0D2(r1 = object, r2 = script cursor) -> r2, r3, flags */
Next loc_814E0D2(void) {
    ScriptByteRead read = fetch_script_byte(G(BattleObject, R1), G(u8, R2));
    R2 = read.cursor;
    R3 = read.check.script;
    SET_FLAGS_CMP(read.check.cmpLhs, read.check.cmpRhs);
    SET_FLAGS_NZ(read.check.region);
    RETURN_TO_CALLER();
}

/* ── ply_goto ── */
enum { TRACK_COMMAND_PTR_OFFSET = 0x40, ADDRESS_BYTE_1 = 1, ADDRESS_BYTE_2 = 2, ADDRESS_BYTE_3 = 3 };

/* Music track, layout as this function uses it: the pointer to the next sequence
 * command, which a "goto" overwrites with the address assembled from the stream. */
typedef struct {
    u8 pad_00[TRACK_COMMAND_PTR_OFFSET];
    u32 next_command; /* address of the next command */
} GotoTrack;

ScriptPointerCheck read_and_validate_script_byte(const u8 *script_cursor, u32 script_addr, bool overflow);

typedef struct {
    u32 target;        /* new command pointer */
    const u8 *operand; /* where the address was read from */
    u32 low_byte;      /* lowest address byte, or 0 if the read was rejected */
    u32 compare_left;  /* operands of the read's last range check */
    u32 compare_right;
} TrackGoto;

typedef struct {
    TrackGoto jump;
    u32 return_address;
} PushedGoto;

/* Sequence "goto" command: the 4 bytes at the command pointer are the
 * little-endian address to continue playing from. */
static TrackGoto follow_goto(GotoTrack *track, bool overflow) {
    const u8 *operand = (const u8 *)track->next_command;

    u32 upper = operand[ADDRESS_BYTE_3];
    upper = (upper << 8) | operand[ADDRESS_BYTE_2];
    upper = (upper << 8) | operand[ADDRESS_BYTE_1];
    upper <<= 8;

    /* the lowest byte goes through the checked stream read */
    ScriptPointerCheck check = read_and_validate_script_byte(operand, (uintptr_t)operand, overflow);
    u32 target = upper | check.script;

    track->next_command = target;
    return (TrackGoto){target, operand, check.script, check.cmpLhs, check.cmpRhs};
}

/* The same for C callers: only the new command pointer is wanted, so the incoming overflow state does not matter. */
u32 goto_target(FinishTrackRecord *track) {
    return follow_goto((GotoTrack *)track, false).target;
}

/* Entry after the push: the return address is already on the guest stack. */
static PushedGoto goto_with_pushed_return(GotoTrack *track, const u32 *stack_top, bool overflow) {
    PushedGoto result;
    result.return_address = *stack_top;
    result.jump = follow_goto(track, overflow);
    return result;
}

/* ply_goto(r1 = track) -> r0 = return address, N/Z from the new command pointer */
Next ply_goto(void) {
    u32 return_address = LR;
    TrackGoto jump = follow_goto(G(GotoTrack, R1), OVERFLOW_FLAG());
    SET_FLAGS_CMP(jump.compare_left, jump.compare_right);
    SET_FLAGS_NZ(jump.target);
    R0 = return_address;
    R2 = (uintptr_t)jump.operand;
    R3 = jump.low_byte;
    RETURN_TO_CALLER();
}

/* loc_814E0DE(r1 = track), with the return address already pushed */
Next loc_814E0DE(void) {
    PushedGoto result = goto_with_pushed_return(G(GotoTrack, R1), G(u32, SP), OVERFLOW_FLAG());
    SET_FLAGS_CMP(result.jump.compare_left, result.jump.compare_right);
    SET_FLAGS_NZ(result.jump.target);
    R0 = result.return_address;
    R2 = (uintptr_t)result.jump.operand;
    R3 = result.jump.low_byte;
    RETURN_POP_FRAME(0);
}

/* ── ply_patt ── */
u32 goto_target(FinishTrackRecord *track);
/* generated wrapper: ply_goto calls its typed function goto_target directly (C values, no guest registers) */
static inline void call_ply_goto(FinishTrackRecord *patt) {
    goto_target(patt);
}

void finish_track(FinishTrackRecord *track);
/* generated wrapper: ply_fine calls its typed function finish_track directly (C values, no guest registers) */
static inline void call_ply_fine(FinishTrackRecord *patt) {
    finish_track(patt);
}

enum {
    PATTERN_STACK_DEPTH = 3,  /* nested pattern calls a track can hold */
    PATTERN_ADDRESS_BYTES = 4 /* size of the target address in the command stream */
};

/* Music track, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 patternLevel; /* number of pattern calls in progress */
    u8 pad_03[0x3D];
    u32 cmdPtr;                            /* read pointer into the command stream */
    u32 patternStack[PATTERN_STACK_DEPTH]; /* where to resume after each pattern */
} MusicTrack;

/* Call a pattern: save the address following the target address as the resume
 * point, go one level deeper, then jump to the target with ply_goto.
 * If all levels are already in use, stop the track with ply_fine. */
static void ply_patt_step(MusicTrack *track, FinishTrackRecord *track_addr) {
    u32 level = track->patternLevel;
    if (level >= PATTERN_STACK_DEPTH) {
        call_ply_fine(track_addr);
        return;
    }
    track->patternStack[level] = track->cmdPtr + PATTERN_ADDRESS_BYTES;
    track->patternLevel++;
    call_ply_goto(track_addr);
}

/* ply_patt: 0814E0FC – enter a music pattern, or end the track if nested too deeply. */
Next ply_patt(void) {
    ply_patt_step(G(MusicTrack, R1), G(FinishTrackRecord, R1));
    RETURN_TO_CALLER();
}

/* ── ply_pend ── */
/* Music player track, layout as this function uses it: PATT saves a return
 * position on the pattern stack and PEND pops it back into the command pointer. */
typedef struct {
    u8 unk_00[2];
    u8 PatternLevel; /* 0x02: number of saved return positions */
    u8 pad_03[0x3D];
    u32 CmdPtr;         /* 0x40: address of the next track command */
    u32 PatternStack[]; /* 0x44: saved return positions */
} PatternTrack;

/* Return from the current pattern, if the track is inside one. */
static void ply_pend_pop(PatternTrack *track) {
    u8 level = track->PatternLevel;
    if (level == 0) {
        return;
    }

    level--;
    track->PatternLevel = level;
    track->CmdPtr = track->PatternStack[level];
}

/* ply_pend: r1 = music player track. Clobbers r2, r3, flags only. */
Next ply_pend(void) {
    ply_pend_pop(G(PatternTrack, R1));
    RETURN_TO_CALLER();
}

/* ── sound_repeatCommand_814E12C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3;
} call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sub_814E12C;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sub_814E12C
call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_sub_814E12C(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sub_814E12C){R2, R3};
}

enum { OBJECT_STEP_TIMER = 0x03, OBJECT_SCRIPT_PTR = 0x40, SCRIPT_STEP_SIZE = 5 };

/* register form: the early paths continue into loc_814E0DE, which pops the return address
 * this function pushed on the guest stack and leaves its own registers and flags behind. */
static void continue_at_814E0DE(void) {
    u32 lr = LR;
    GUEST_CALL(loc_814E0DE);
    LR = lr;
}

/* register form: shares its guest stack frame and live registers with loc_814E0DE.
 * Timed step of a battle object's script (script pointer at +0x40, frame timer at +3).
 * A zero duration byte is skipped. Otherwise the step's update routine runs each frame,
 * and the script moves to the next 5-byte step once the timer reaches the duration. */
static void run_timed_script_step(BattleObject *object) {
    SP -= 4;
    ST32(SP, LR);

    u8 *script = G(u8, LD32((u32)(uintptr_t)object + OBJECT_SCRIPT_PTR));
    u32 duration = LD8((u32)(uintptr_t)script);

    if (duration == 0) {
        ST32((u32)(uintptr_t)object + OBJECT_SCRIPT_PTR, (u32)(uintptr_t)script + 1);
        R2 = (u32)(uintptr_t)script + 1;
        R3 = duration;
        SET_FLAGS_ADD((u32)(uintptr_t)script, 1);
        continue_at_814E0DE();
        return;
    }

    u32 timer = LD8((u32)(uintptr_t)object + OBJECT_STEP_TIMER) + 1;
    ST8((u32)(uintptr_t)object + OBJECT_STEP_TIMER, timer);
    R3 = timer;
    R12 = timer;

    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sub_814E12C step =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_sub_814E12C((u32)(uintptr_t)object);

    R2 = step.r2;
    R3 = step.r3;
    SET_FLAGS_CMP(timer, step.r3);

    if (timer < step.r3) {
        continue_at_814E0DE();
        return;
    }

    /* step finished: reset the timer and advance to the next step */
    ST8((u32)(uintptr_t)object + OBJECT_STEP_TIMER, 0);
    ST32((u32)(uintptr_t)object + OBJECT_SCRIPT_PTR, step.r2 + SCRIPT_STEP_SIZE);
    R2 = step.r2 + SCRIPT_STEP_SIZE;
    R3 = 0;
    SET_FLAGS_ADD(step.r2, SCRIPT_STEP_SIZE);

    R0 = LD32(SP);
    SP += 4;
}

/* sound_repeatCommand_814E12C(r1 = battle object) */
Next sound_repeatCommand_814E12C(void) {
    run_timed_script_step(G(BattleObject, R1));
    RETURN_TO_CALLER();
}

/* ── battle_setScriptByteToObj1D ── */
ScriptPointerCheck read_next_script_byte(BattleObject *object);

/* Store the byte fetched from the object's script into the object. */
static void store_script_byte(BattleObject *object, u8 script_byte) {
    object->ContactOffsetY = script_byte;
}

/* battle_setScriptByteToObj1D(r1 = object) -> returns to the caller in r12. */
Next battle_setScriptByteToObj1D(void) {
    u32 return_addr = LR;
    R2 = G(BattleObject, R1)->XVelocity; /* address of the script byte */
    ScriptPointerCheck byte = read_next_script_byte(G(BattleObject, R1));
    store_script_byte(G(BattleObject, R1), byte.script);
    SET_FLAGS_CMP(byte.cmpLhs, byte.cmpRhs);
    SET_FLAGS_NZ(byte.region);
    R3 = byte.script, R12 = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateChipCharge_814E168 ── */
ScriptPointerCheck read_next_script_byte(BattleObject *object);

/* Music-track tempo command: takes the next byte of the track's command stream
 * and sets the player's tempo to twice that value, then recomputes the player's
 * scaled tempo (tempo * rate / 256). */
static void update_chip_charge(Rec_update_chip_charge_battle_object *player, OverworldNPCObject *track) {
    /* the byte that the call below steps the stream past */
    u8 command_byte = *track->DeltaXBytes;
    read_next_script_byte((BattleObject *)track);

    u32 tempo = command_byte << 1;
    player->unk_1C = tempo;
    player->unk_20 = (tempo * player->unk_1E) >> 8;
}

/* battleObject_updateChipCharge_814E168(r0 = player, r1 = track)
 * The original returns through r12, which holds the caller's entry lr;
 * r12 is captured before the update call and restored just before returning. */
Next battleObject_updateChipCharge_814E168(void) {
    u32 return_address = LR;
    update_chip_charge(G(Rec_update_chip_charge_battle_object, R0), G(OverworldNPCObject, R1));
    R12 = return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C ── */
/* battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C: 0814E17C-0814E190 THUMB, bn6f libs.s:21926 */

ScriptPointerCheck read_next_script_byte(BattleObject *object);

/* Run the update script, record the command byte as the next step and mark the object ready. */
static void battleObject_applyUpdateStepAndAdvance(OverworldNPCObject *object) {
    read_next_script_byte((BattleObject *)object);

    /* DeltaX holds the script cursor here; it has moved past the command byte that was just read */
    object->ActionStep = *(object->DeltaXBytes - 1);
    object->Flags |= (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_STOP_SPRITE_UPDATE);
}

Next battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C(void) {
    R12 = LR;
    battleObject_applyUpdateStepAndAdvance(G(OverworldNPCObject, R1));
    RETURN_TO_CALLER();
}

/* ── loadNextQueuedParams_814E190 ── */
ScriptPointerCheck validate_script_pointer(u32 address, u32 script, bool overflow);

enum {
    PARAMS_PER_SET = 3 /* words in one queued parameter set */
};

/* Take the next set number off the object's queue and copy that set's three words
 * into the object's current parameters, passing each through the script pointer check. */
static void load_next_queued_params(Rec_load_next_queued_params_source *source, OverworldNPCObject *object) {
    /* DeltaX holds the queue cursor here: one byte per queued set number */
    u32 set_index = *object->DeltaXBytes;
    object->DeltaX++;

    const u32 *set = (const u32 *)source->unk_30 + set_index * PARAMS_PER_SET;
    /* the three current parameter words start at the coordinates */
    u32 *params = (u32 *)&object->Coords;

    for (u32 i = 0; i < PARAMS_PER_SET; i++) {
        /* the check is given the address of the set; only the checked word is used */
        params[i] = validate_script_pointer((uintptr_t)set, set[i], false).script;
    }
}

/* loadNextQueuedParams_814E190(r0 = source of the parameter table, r1 = object)
 * Also leaves the return address in r12, as the original does. */
Next loadNextQueuedParams_814E190(void) {
    R12 = LR;
    load_next_queued_params(G(Rec_load_next_queued_params_source, R0), G(OverworldNPCObject, R1));
    RETURN_TO_CALLER();
}

/* ── battleObj_runUpdateAndSetActive_814E1C0 ── */
ScriptPointerCheck read_next_script_byte(BattleObject *object);

/* Take the next byte of the object's update script (advancing the script),
 * store it in the object, then mark the object active and visible. */
static void battleObj_runUpdateAndSetActive(BattleObject *obj) {
    /* read before the call, which moves the script pointer past this byte */
    u8 scriptByte = *obj->XVelocityBytes;

    read_next_script_byte(obj);
    obj->PanelX = scriptByte;
    obj->Flags |= OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
}

/* battleObj_runUpdateAndSetActive_814E1C0: r1 = battle object. Returns to the caller in r12. */
Next battleObj_runUpdateAndSetActive_814E1C0(void) {
    R12 = LR;
    battleObj_runUpdateAndSetActive(G(BattleObject, R1));
    RETURN_TO_CALLER();
}

/* ── sprite_moveYUp64AndMarkDirty_814E1D4 ── */
ScriptPointerCheck read_next_script_byte(BattleObject *object);

enum {
    SCRIPT_COORDINATE_BIAS = 0x40 /* the script stores the coordinate with this added */
};

/* Script command: reads the next script byte, removes its bias and stores it as
 * the object's new coordinate, then marks the object active and visible. */
static void sprite_moveYUp64AndMarkDirty(BattleObject *object) {
    const u8 *scriptCursor;
    u8 argument;

    read_next_script_byte(object);
    /* In these objects the XVelocity slot holds the script cursor, which now
     * points just past the byte that was read. */
    scriptCursor = object->XVelocityBytes;
    argument = scriptCursor[-1];

    object->FuturePanelX = argument - SCRIPT_COORDINATE_BIAS;
    object->Flags |= OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
}

/* sprite_moveYUp64AndMarkDirty_814E1D4(r1 = battle object) -> none.
 * Returns to the caller's return address, which is kept in r12 as in the original. */
Next sprite_moveYUp64AndMarkDirty_814E1D4(void) {
    u32 returnAddress = LR;
    sprite_moveYUp64AndMarkDirty(G(BattleObject, R1));
    R12 = returnAddress;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8 ── */
ScriptPointerCheck read_next_script_byte(BattleObject *object);

enum {
    ELEMENT_COMMAND_BASE = 0x40,
};

/* Decode the element from the next script command and finish the update. */
static u32 battleObject_clearElementAndSetFlags(BattleObject *object, u32 return_addr) {
    /* the command byte at the update script cursor, taken before the cursor advances */
    u8 command = *object->XVelocityBytes;

    read_next_script_byte(object);

    object->Element = command - ELEMENT_COMMAND_BASE;
    object->Flags |= (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_STOP_SPRITE_UPDATE);
    return return_addr;
}

Next battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8(void) {
    u32 return_addr = battleObject_clearElementAndSetFlags(G(BattleObject, R1), LR);
    R12 = return_addr;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateRoutine_814E1FC ── */
ScriptPointerCheck read_next_script_byte(BattleObject *object);

/* Take the next byte of the update script, record it, then pause the object's update and sprite update.
 * The object is passed both as the record updated here and as the script reader's object. */
static void battleObject_runUpdateRoutine(OverworldNPCObject *npc, BattleObject *scriptOwner) {
    u8 scriptByte = *npc->DeltaXBytes;

    read_next_script_byte(scriptOwner); /* advances the script cursor */

    npc->MovementDirectionPrev = scriptByte;
    npc->Flags |= (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_STOP_SPRITE_UPDATE);
}

Next battleObject_runUpdateRoutine_814E1FC(void) {
    u32 returnAddress = LR;
    battleObject_runUpdateRoutine(G(OverworldNPCObject, R1), G(BattleObject, R1));
    R12 = returnAddress;
    RETURN_TO_CALLER();
}

/* ── battleObject_runChargeTickAndStoreChargeTime_814E210 ── */
ScriptPointerCheck read_next_script_byte(BattleObject *object);

/* Consume the next byte of the object's update script and store it as the
 * current power-attack charge time. The byte is taken at the cursor before the
 * callee advances it. */
static void run_charge_tick_and_store_charge_time(BattleObject *object, AIData *ai_data) {
    /* this routine and its callee use the target object slot as the script cursor */
    const u8 *script_cursor = (const u8 *)ai_data->TargetObjectPtr;
    u8 charge_time = *script_cursor;

    read_next_script_byte(object);
    ai_data->PwrAtkCurChargeTime = charge_time;
}

/* battleObject_runChargeTickAndStoreChargeTime_814E210: 0814E210-0814E21C THUMB
 * The original keeps the caller's return address in r12 across the call and
 * returns through it, so the adapter leaves it there. */
Next battleObject_runChargeTickAndStoreChargeTime_814E210(void) {
    u32 caller_return_address = LR;
    run_charge_tick_and_store_charge_time(G(BattleObject, R1), G(AIData, R1));
    R12 = caller_return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_markAIDataUnk18AndMarkDirty_814E21C ── */
ScriptPointerCheck read_next_script_byte(BattleObject *object);

/* Reads the next script byte and stores it in the object's byte at +0x18.
 * When that changes the value, sets the low four bits of the object's Flags. */
static void mark_ai_data_unk18_and_dirty(BattleObject *battle_object) {
    read_next_script_byte(battle_object);
    /* The script cursor now points just past the byte that was read. */
    const u8 *script_cursor = battle_object->XVelocityBytes;
    u8 new_ai_data = script_cursor[-1];

    /* Only write and mark dirty when the stored value actually changes. */
    if (battle_object->PreventAnim != new_ai_data) {
        battle_object->PreventAnim = new_ai_data;
        battle_object->Flags |=
            (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_STOP_SPRITE_UPDATE);
    }
}

/* battleObject_markAIDataUnk18AndMarkDirty_814E21C: r1 = battle object.
 * Original ends with bx r12, so the caller's return address is saved in r12. */
Next battleObject_markAIDataUnk18AndMarkDirty_814E21C(void) {
    R12 = LR;
    mark_ai_data_unk18_and_dirty(G(BattleObject, R1));
    RETURN_TO_CALLER();
}

/* ── chatbox_PrintBuffer_WriteNextGlyph_814E234 ── */
ScriptPointerCheck read_next_script_byte(BattleObject *object);

enum {
    GLYPH_CODE_BASE = 0x40, /* subtracted from the text stream byte before it is stored */
};

/* Fetch the next glyph code from the text stream (advancing the stream),
 * store it relative to the glyph base and flag the record as holding a glyph.
 * The print buffer record shares the battle object layout. */
static void chatbox_writeNextGlyph(BattleObject *printBuffer) {
    /* The text stream cursor lives in the XVelocity slot. */
    u8 code = *printBuffer->XVelocityBytes;
    read_next_script_byte(printBuffer);

    printBuffer->DirectionAngle = code - GLYPH_CODE_BASE;
    printBuffer->Flags |= (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_STOP_SPRITE_UPDATE);
}

/* chatbox_PrintBuffer_WriteNextGlyph_814E234: r1 = print buffer record.
 * The original keeps the return address in r12 and returns with bx r12. */
Next chatbox_PrintBuffer_WriteNextGlyph_814E234(void) {
    R12 = LR; /* mov r12, lr */
    chatbox_writeNextGlyph(G(BattleObject, R1));
    RETURN_TO_CALLER();
}

/* ── battleObject_writeSoundRegisterFromScript ── */
/* Result of the "write sound register" script command. */
typedef struct {
    u32 soundRegister; /* address of the sound register written */
    u32 scriptPtr;     /* script position after the register offset byte */
    u32 value;         /* byte written to the register */
} SoundRegisterWrite;

/* register form: loc_814E0D2 has no wrapper. It takes the track in r1 and the script
 * position in r2, and returns the next script byte in r3. r12 holds this command's
 * return address across the call, and the flags are those of the address addition
 * unless the callee changes them. */
static u32 read_sound_script_byte(u32 soundRegister, u32 track, u32 scriptPtr, u32 registerOffset, u32 returnAddress) {
    R0 = soundRegister;
    R1 = track;
    R2 = scriptPtr;
    R12 = returnAddress;
    SET_FLAGS_ADD(A_Channel1Sweepregister_NR10_, registerOffset);
    GUEST_CALL(loc_814E0D2);
    return R3;
}

/* Sound script command: the first byte is an offset from the channel 1 sweep register
 * (NR10), and the next byte is the value to write to that sound register. */
static SoundRegisterWrite write_sound_register_from_script(u32 track, u32 returnAddress) {
    SoundRegisterWrite write;
    u8 *scriptPtr = G(u8, LD32(track + 0x40));
    u32 registerOffset = *scriptPtr;

    write.scriptPtr = (u32)(uintptr_t)scriptPtr + 1;
    write.soundRegister = A_Channel1Sweepregister_NR10_ + registerOffset;
    write.value = read_sound_script_byte(write.soundRegister, track, write.scriptPtr, registerOffset, returnAddress);
    ST8(write.soundRegister, write.value);
    return write;
}

/* battleObject_writeSoundRegisterFromScript(r1 = sound track) */
Next battleObject_writeSoundRegisterFromScript(void) {
    SoundRegisterWrite write = write_sound_register_from_script(R1, LR);
    R0 = write.soundRegister;
    R2 = write.scriptPtr;
    R3 = write.value;
    RETURN_TO_CALLER();
}

/* ── m4a_mplay_trackEndJumpStub_814E4CC ── */
/* register form: a bare `bx r3`, the target of the compiler's calls through a pointer: the callee gets every register
 * and the return address of the caller as they are, and returns to it, so there is no C call to write. */
Next m4a_mplay_trackEndJumpStub_814E4CC(void) {
    return jump_to(R3);
}

/* ── sound_stopAllChannelsInBank_814E4DC ── */
struct SoundChanResult configure_channel(u32 channel);

enum {
    TRACK_FLAG_EXISTS = 0x80,
    CHANNEL_TYPE_CGB = 7 /* nonzero: a Game Boy (PSG) channel */
};

/* m4a TrackStop: silence every sound channel that a music track still owns, and give it up. */
void stop_track_channels(Rec_stop_track_channels_track *track) {
    if (!(track->unk_00 & TRACK_FLAG_EXISTS)) {
        return;
    }

    Rec_stop_track_channels_channel *channel = track->unk_20;
    while (channel != NULL) {
        if (channel->unk_00 != 0) {
            u32 cgb_type = channel->unk_01 & CHANNEL_TYPE_CGB;
            /* the driver's hook that turns a PSG oscillator off: an empty function until the PSG channels are set up */
            if (cgb_type != 0 && cgb_sound_state->unk_2C == A_soundStartChannel_814F44C + 1) {
                configure_channel(cgb_type);
            }
            channel->unk_00 = 0;
        }
        channel->unk_2C = 0;

        if (channel->unk_34 == channel) { /* a channel that is linked to itself ends the list */
            channel->unk_34 = NULL;
        }
        channel = channel->unk_34;
    }
    track->unk_20 = NULL;
}

/* sound_stopAllChannelsInBank_814E4DC(r1 = music player track) */
Next sound_stopAllChannelsInBank_814E4DC(void) {
    stop_track_channels(G(Rec_stop_track_channels_track, R1));
    RETURN_TO_CALLER();
}

/* ── sprite_crossfadeColorChannels_814E528 ── */
/* Fade colour constants: bias values are centred on these, and channels saturate at the maximum. */
#define COLOR_CHANNEL_MAX     0xFF
#define FADE_RISE_BIAS_CENTER 0x80
#define FADE_FALL_BIAS_CENTER 0x7F

/* Scale one colour channel by a weight, using Q14 fixed point, clamped to COLOR_CHANNEL_MAX.
 * The product is taken modulo 2^32 and shifted right arithmetically by 14.
 * Weights and channels are non-negative here, so this matches the original exactly. */
static u8 scale_color_channel(u32 channel, u32 weight) {
    u32 scaled = (s32)(channel * weight) >> 14;
    if (scaled > COLOR_CHANNEL_MAX) {
        scaled = COLOR_CHANNEL_MAX;
    }
    return scaled;
}

/* Cross-fade two colour channels of a sprite toward a source colour.
 * sprite+0x12: fade intensity (unsigned), sprite+0x14: signed bias (-128..127).
 * palette+0x10 / +0x11: source channels. Results go to sprite+2 and sprite+3. */
void crossfade_color_channels(Rec_crossfade_color_channels_sprite *sprite,
                              Rec_crossfade_color_channels_palette *palette) {
    u32 intensity = sprite->unk_12;
    s32 bias = sprite->unk_14;

    /* First channel: weight rises with the bias, centred on FADE_RISE_BIAS_CENTER. */
    u32 weightUp = (FADE_RISE_BIAS_CENTER + bias) * intensity;
    sprite->unk_02 = scale_color_channel(palette->unk_10, weightUp);

    /* Second channel: weight falls with the bias, centred on FADE_FALL_BIAS_CENTER. */
    u32 weightDown = (FADE_FALL_BIAS_CENTER - bias) * intensity;
    sprite->unk_03 = scale_color_channel(palette->unk_11, weightDown);
}

/* sprite_crossfadeColorChannels_814E528(r4 = sprite, r5 = palette) */
Next sprite_crossfadeColorChannels_814E528(void) {
    crossfade_color_channels(G(Rec_crossfade_color_channels_sprite, R4), G(Rec_crossfade_color_channels_palette, R5));
    RETURN_TO_CALLER();
}

/* ── ply_note ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_m4a_ply_trampoline_814ECA0_result;
/* register form: generated wrapper: m4a_ply_trampoline_814ECA0 has no typed C interface yet */
static inline call_m4a_ply_trampoline_814ECA0_result call_m4a_ply_trampoline_814ECA0(u32 r0, u32 r4) {
    R0 = r0;
    R4 = r4;
    GUEST_CALL(m4a_ply_trampoline_814ECA0);
    return (call_m4a_ply_trampoline_814ECA0_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

AiFlagsResult reset_version_and_charge_flags(Rec_reset_version_and_charge_flags_aiData *aiData);
/* generated wrapper: battle_aiData_resetVersionAndChargeFlags_814E7A4 calls its typed function reset_version_and_charge_flags directly (C values, no guest registers) */
static inline void call_battle_aiData_resetVersionAndChargeFlags_814E7A4_ply_note(
    Rec_reset_version_and_charge_flags_aiData *aiData) {
    reset_version_and_charge_flags(aiData);
}

typedef struct {
    u32 r4;
} call_m4a_plyNote_applyPitchAndVolume_814F2F0_result;
/* register form: generated wrapper: m4a_plyNote_applyPitchAndVolume_814F2F0 has no typed C interface yet */
static inline call_m4a_plyNote_applyPitchAndVolume_814F2F0_result call_m4a_plyNote_applyPitchAndVolume_814F2F0(u32 r1) {
    R1 = r1;
    GUEST_CALL(m4a_plyNote_applyPitchAndVolume_814F2F0);
    return (call_m4a_plyNote_applyPitchAndVolume_814F2F0_result){R4};
}

void crossfade_color_channels(Rec_crossfade_color_channels_sprite *sprite,
                              Rec_crossfade_color_channels_palette *palette);
/* generated wrapper: sprite_crossfadeColorChannels_814E528 calls its typed function crossfade_color_channels directly (C values, no guest registers) */
static inline void call_sprite_crossfadeColorChannels_814E528(Rec_crossfade_color_channels_sprite *sprite,
                                                              Rec_crossfade_color_channels_palette *palette) {
    crossfade_color_channels(sprite, palette);
}

typedef struct {
    u32 r0, r4, r5;
} call_m4a_mplay_trackEndJumpStub_814E4CC_result_ply_note;
/* register form: generated wrapper: m4a_mplay_trackEndJumpStub_814E4CC has no typed C interface yet */
static inline call_m4a_mplay_trackEndJumpStub_814E4CC_result_ply_note call_m4a_mplay_trackEndJumpStub_814E4CC_ply_note(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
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
    GUEST_CALL(m4a_mplay_trackEndJumpStub_814E4CC);
    return (call_m4a_mplay_trackEndJumpStub_814E4CC_result_ply_note){R0, R4, R5};
}

typedef struct {
    u32 r0, r4, r5, r12;
} call_sub_814E7F4_result;
/* register form: generated wrapper: audio_interpSample_814E7F4 has no typed C interface yet */
static inline call_sub_814E7F4_result call_sub_814E7F4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(audio_interpSample_814E7F4);
    return (call_sub_814E7F4_result){R0, R4, R5, R12};
}

enum {
    CHANNEL_SIZE = 0x40,
    TONE_SIZE = 12,

    TONE_TYPE_CGB_MASK = 0x07,
    TONE_TYPE_SPLIT = 0x40,  /* key split: a table maps the key to a sub-instrument */
    TONE_TYPE_RHYTHM = 0x80, /* drum kit: one sub-instrument per key */

    CHANNEL_ON = 0xC7, /* any of these status bits: the channel is sounding */
    CHANNEL_STOPPING = 0x40,
    CHANNEL_START = 0x80
};

/* Read the note's optional key, velocity and extra gate time from the track's command stream.
 * Each is present only while the next byte is below 0x80. */
static void read_note_args(Rec_read_note_args_track *track) {
    u32 cmd = track->unk_40;
    u32 value = LD8(cmd);

    if (value >= 0x80) {
        return;
    }
    track->unk_05 = value; /* key */
    cmd++;

    value = LD8(cmd);
    if (value < 0x80) {
        track->unk_06 = value; /* velocity */
        cmd++;

        value = LD8(cmd);
        if (value < 0x80) {
            track->unk_04 = (u32)track->unk_04 + value; /* extra gate time */
            cmd++;
        }
    }
    track->unk_40 = cmd;
}

/* The CGB channel for this sound type, if the new note may take it; otherwise 0. */
static u32 find_cgb_channel(Rec_find_cgb_channel_soundInfo *soundInfo, u32 cgbType, u32 priority, u32 track) {
    u32 channels = soundInfo->unk_1C;
    u32 channel, status, channelPriority;

    if (channels == 0) {
        return 0;
    }
    channel = channels + (cgbType - 1) * CHANNEL_SIZE;

    status = LD8(channel);
    if (!(status & CHANNEL_ON) || (status & CHANNEL_STOPPING)) {
        return channel;
    }

    channelPriority = LD8(channel + 0x13);
    if (channelPriority < priority) {
        return channel;
    }
    if (channelPriority == priority && LD32(channel + 0x2C) >= track) {
        return channel;
    }
    return 0;
}

/* A free DirectSound channel, else the best one to steal (stopping channels first, then the
 * lowest priority, then the highest track address); 0 if none may be taken. */
static u32 find_direct_sound_channel(Rec_find_direct_sound_channel_soundInfo *soundInfo, u32 priority, u32 track) {
    u32 bestPriority = priority;
    u32 bestTrack = track;
    u32 bestChannel = 0;
    bool foundStopping = false;
    s32 remaining = soundInfo->unk_06;
    u32 channel = (u32)(uintptr_t)soundInfo + 0x50;

    do {
        u32 status = LD8(channel);
        bool candidate;

        if (!(status & CHANNEL_ON)) {
            return channel;
        }

        if ((status & CHANNEL_STOPPING) && !foundStopping) {
            /* the first stopping channel beats every sounding one */
            foundStopping = true;
            bestPriority = LD8(channel + 0x13);
            bestTrack = LD32(channel + 0x2C);
            bestChannel = channel;
            candidate = false;
        } else {
            /* once a stopping channel is found, only other stopping ones compete */
            candidate = (status & CHANNEL_STOPPING) || !foundStopping;
        }

        if (candidate) {
            u32 channelPriority = LD8(channel + 0x13);

            if (channelPriority < bestPriority) {
                bestPriority = channelPriority;
                bestTrack = LD32(channel + 0x2C);
                bestChannel = channel;
            } else if (channelPriority == bestPriority) {
                u32 channelTrack = LD32(channel + 0x2C);

                if (channelTrack >= bestTrack) {
                    bestTrack = channelTrack;
                    bestChannel = channel;
                }
            }
        }

        channel += CHANNEL_SIZE;
    } while (--remaining > 0);

    return bestChannel;
}

/* Start a note on a track of a music player. */
static void play_note(u32 clockIndex, Rec_play_note_mplay *mplay, u32 track, u32 r8) {
    u32 soundInfo = LD32(A_byte_3007FF0);
    u32 rhythmPan = 0;
    Rec_play_note_tone *tone;
    u32 toneType, key, priority, cgbType, channel;
    Rec_play_note_head *head;
    u32 modType, wave, frequency;
    s32 midiKey;
    call_m4a_ply_trampoline_814ECA0_result cleared;

    ST8(track + 4, mplayGateTimeTable[clockIndex]); /* gate time */
    read_note_args(G(Rec_read_note_args_track, track));

    /* pick the instrument */
    toneType = LD8(track + 0x24);
    if (toneType & (TONE_TYPE_RHYTHM | TONE_TYPE_SPLIT)) {
        u32 index;

        key = LD8(track + 5);
        index = (toneType & TONE_TYPE_SPLIT) ? LD8(LD32(track + 0x2C) + key) : key;
        tone = G(Rec_play_note_tone, LD32(track + 0x28) + index * TONE_SIZE);
        if (tone->unk_00 & (TONE_TYPE_RHYTHM | TONE_TYPE_SPLIT)) {
            return; /* no nested instrument tables */
        }

        if (toneType & TONE_TYPE_RHYTHM) {
            u32 panSweep = tone->unk_03;

            if (panSweep & 0x80) {
                rhythmPan = (panSweep - 0xC0) << 1;
            }
            key = tone->unk_01; /* drums play at their own key */
        }
    } else {
        tone = G(Rec_play_note_tone, track + 0x24);
        key = LD8(track + 5);
    }

    priority = LD8(track + 0x1D) + (u32)mplay->unk_09;
    if (priority > 0xFF) {
        priority = 0xFF;
    }

    cgbType = tone->unk_00 & TONE_TYPE_CGB_MASK;
    if (cgbType != 0) {
        channel = find_cgb_channel(G(Rec_find_cgb_channel_soundInfo, soundInfo), cgbType, priority, track);
    } else {
        channel = find_direct_sound_channel(G(Rec_find_direct_sound_channel_soundInfo, soundInfo), priority, track);
    }
    if (channel == 0) {
        return;
    }

    /* detach the channel from its old track and put it at the head of this one's list */
    cleared = call_m4a_ply_trampoline_814ECA0(channel, channel);
    channel = cleared.r4;
    ST32(channel + 0x30, 0);
    head = G(Rec_play_note_head, LD32(track + 0x20));
    ST32(channel + 0x34, (u32)(uintptr_t)head);
    if (head != 0) {
        head->unk_30 = channel;
    }
    ST32(track + 0x20, channel);
    ST32(channel + 0x2C, track);

    modType = LD8(track + 0x1B);
    ST8(track + 0x1C, modType); /* restart the LFO delay */
    if (modType != 0) {
        call_battle_aiData_resetVersionAndChargeFlags_814E7A4_ply_note(
            G(Rec_reset_version_and_charge_flags_aiData, track));
    }
    channel = call_m4a_plyNote_applyPitchAndVolume_814F2F0(track).r4;

    /* set up the channel from the track and instrument */
    ST32(channel + 0x10, LD32(track + 4)); /* gate time, key, velocity */
    ST8(channel + 0x13, priority);
    ST8(channel + 8, key);
    ST8(channel + 0x14, rhythmPan);
    ST8(channel + 1, tone->unk_00);
    wave = tone->unk_04;
    ST32(channel + 0x24, wave);
    ST32(channel + 4, tone->unk_08);         /* envelope */
    ST16(channel + 0xC, LD16(track + 0x1E)); /* echo volume and length */
    call_sprite_crossfadeColorChannels_814E528(G(Rec_crossfade_color_channels_sprite, channel),
                                               G(Rec_crossfade_color_channels_palette, track)); /* set channel volume */

    midiKey = LD8(channel + 8) + LDS8(track + 8); /* apply the track's key shift */
    if (midiKey < 0) {
        midiKey = 0;
    }

    if (cgbType != 0) {
        u32 sweep;
        call_m4a_mplay_trackEndJumpStub_814E4CC_result_ply_note result;

        ST8(channel + 0x1E, tone->unk_02); /* length */
        sweep = tone->unk_03;
        if ((sweep & 0x80) || !(sweep & 0x70)) {
            sweep = 8;
        }
        ST8(channel + 0x1F, sweep);

        /* CGB pitch routine, through the sound info's function pointer */
        result = call_m4a_mplay_trackEndJumpStub_814E4CC_ply_note(
            cgbType, midiKey, LD8(track + 9), LD32(soundInfo + 0x30), channel, track, (u32)(uintptr_t)tone, wave, r8,
            (u32)(uintptr_t)tone, cleared.r11, cleared.r12);
        frequency = result.r0;
        channel = result.r4;
        track = result.r5;
    } else {
        call_sub_814E7F4_result result = call_sub_814E7F4(wave, midiKey, LD8(track + 9)); /* sample pitch */

        frequency = result.r0; /* r4 and r5 (channel, track) come back unchanged: the routine preserves them */
    }

    ST32(channel + 0x20, frequency);
    ST8(channel, CHANNEL_START);
    ST8(track, LD8(track) & 0xF0); /* clear pending volume/pitch flags */
}

/* ply_note(r0 = clock index, r1 = music player, r2 = track); r4-r11 are preserved */
Next ply_note(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, r9 = R9, r10 = R10, r11 = R11;
    play_note(R0, G(Rec_play_note_mplay, R1), R2, r8);
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    R8 = r8, R9 = r9, R10 = r10, R11 = r11;
    RETURN_TO_CALLER();
}

/* ── snd_dispatchChannelNote_814E758 ── */
/* Bit masks for the note flag byte (offset 0 in a note entry). */
#define NOTE_QUAL_MASK 0x83 /* at least one of these bits must be set */
#define NOTE_PLAYED    0x40 /* bit 6 – note has been dispatched */

/* Stream-control constant: a script byte >= 0x80 means "use stored pitch". */
#define STREAM_HALT 0x80

/* Read the next pitch from the channel's script stream.
 * If the byte is < 0x80, consume it (advance the pointer) and save it at
 * chan+5; otherwise the stream is halted and we return the previously
 * stored pitch from chan+5. */
static u8 read_target_key(Rec_dispatch_channel_note_chan *chan) {
    u8 *ptr = chan->unk_40;
    u8 byte = *ptr;

    if (byte < STREAM_HALT) {
        chan->unk_05 = byte;
        chan->unk_40 = &ptr[1];
        return byte;
    }
    return chan->unk_05;
}

/* Walk the active-note list from `head`.  Look for the first entry whose
 * flag byte has at least one NOTE_QUAL_MASK bit set, NOTE_PLAYED clear,
 * and whose key byte equals `key`.  On a match set NOTE_PLAYED and stop.
 * A node whose next pointer references itself is treated as a terminator
 * (the field is zeroed). */
static bool match_and_flag_note(Rec_match_and_flag_note_node *head, u8 key) {
    Rec_match_and_flag_note_node *node = head;
    while (node) {
        u8 flags = node->unk_00;

        if ((flags & NOTE_QUAL_MASK) != 0 && !(flags & NOTE_PLAYED) && node->unk_11 == key) {
            node->unk_00 = flags | NOTE_PLAYED;
            return true;
        }

        Rec_match_and_flag_note_node *next = node->unk_34;
        if (next == node) {
            next = 0;
            node->unk_34 = 0;
        }
        node = next;
    }
    return false;
}

/* The original saves and restores r4/r5, leaving them unchanged. */
struct preserved_pair {
    u32 r4, r5;
};

/* Channel note-dispatch (snd_dispatchChannelNote_814E758).  Advances the script stream,
 * reads the target pitch, then scans the note list to flag a matching
 * unplayed entry.  r4 and r5 pass through untouched. */
static struct preserved_pair dispatch_channel_note(Rec_dispatch_channel_note_chan *chan, u32 in_r4, u32 in_r5) {
    u8 key = read_target_key(chan);
    Rec_match_and_flag_note_node *head = chan->unk_20;

    if (head) {
        match_and_flag_note(head, key);
    }

    struct preserved_pair ret = {in_r4, in_r5};
    return ret;
}

/* snd_dispatchChannelNote_814E758(r1 = channel ptr) -> r4, r5 preserved */
Next snd_dispatchChannelNote_814E758(void) {
    struct preserved_pair saved = dispatch_channel_note(G(Rec_dispatch_channel_note_chan, R1), R4, R5);
    R4 = saved.r4;
    R5 = saved.r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiData_resetVersionAndChargeFlags_814E7A4 ── */
/* Flag bits set in the AI data's first byte, chosen by the charge state. */
enum { CHARGED_STATE_FLAGS = 0x3, UNCHARGED_STATE_FLAGS = 0xC };

/* Clear the two AI flag bytes at +0x16 and +0x1A, then set the low flag
 * bits in the byte at +0x00 from the charge state at +0x18: 0x3 if the
 * charge state is nonzero, else 0xC.
 * The result holds, in order: the bits that were set, the new flags byte and
 * the charge state that chose them. */
AiFlagsResult reset_version_and_charge_flags(Rec_reset_version_and_charge_flags_aiData *aiData) {
    aiData->unk_16 = 0;
    aiData->unk_1A = 0;

    u8 chargeState = aiData->unk_18;
    u32 stateFlags = chargeState != 0 ? CHARGED_STATE_FLAGS : UNCHARGED_STATE_FLAGS;

    u32 newFlags = aiData->unk_00 | stateFlags;
    aiData->unk_00 = newFlags;

    AiFlagsResult result = {stateFlags, newFlags, chargeState};
    return result;
}

/* battle_aiData_resetVersionAndChargeFlags_814E7A4(r1 = aiData) -> r2, r3
 * The original's CMP r2, #0 sets C = 1 and V = 0 (no borrow, no overflow),
 * and the final ORR only changes N and Z. So C ends as 1 and V as 0,
 * and N/Z come from the ORR result. */
Next battle_aiData_resetVersionAndChargeFlags_814E7A4(void) {
    AiFlagsResult result = reset_version_and_charge_flags(G(Rec_reset_version_and_charge_flags_aiData, R1));
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_CMP(result.chargeState, 0);
    SET_FLAGS_NZ(R3);
    RETURN_TO_CALLER();
}

/* ── streamReadNextByte_814E7C0 ── */
/* The cursor before the read, and the byte read at that cursor. */

/* Read the byte at the stream's cursor and advance the cursor by one.
 * The cursor is written back before the byte is loaded; the returned cursor points at the byte read. */
StreamByte stream_read_next_byte(Rec_reset_version_and_charge_flags_aiData *stream) {
    StreamByte result;
    result.cursor = stream->unk_40;
    stream->unk_40++;
    result.byte = *result.cursor;
    return result;
}

/* streamReadNextByte_814E7C0(r1 = stream) -> r2 = old cursor, r3 = byte */
Next streamReadNextByte_814E7C0(void) {
    StreamByte result = stream_read_next_byte(G(Rec_reset_version_and_charge_flags_aiData, R1));
    R2 = (u32)(uintptr_t)result.cursor;
    R3 = result.byte;
    RETURN_TO_CALLER();
}

/* ── battle_aiData_processStreamByte_814E7CC ── */
StreamByte stream_read_next_byte(Rec_reset_version_and_charge_flags_aiData *stream);
/* generated wrapper: streamReadNextByte_814E7C0 calls its typed function stream_read_next_byte directly (C values, no guest registers) */
static inline u32 call_streamReadNextByte_814E7C0(Rec_reset_version_and_charge_flags_aiData *stream) {
    return stream_read_next_byte(stream).byte;
}

AiFlagsResult reset_version_and_charge_flags(Rec_reset_version_and_charge_flags_aiData *aiData);
/* generated wrapper: battle_aiData_resetVersionAndChargeFlags_814E7A4 calls its typed function reset_version_and_charge_flags directly (C values, no guest registers) */
static inline void call_battle_aiData_resetVersionAndChargeFlags_814E7A4(
    Rec_reset_version_and_charge_flags_aiData *aiData) {
    reset_version_and_charge_flags(aiData);
}

/* Read the chip lockout timer and reset version and charge flags if it is zero. */
static void battle_aiData_processStreamByte(AIData *aiData, Rec_reset_version_and_charge_flags_aiData *aiDataAddress) {
    u32 lockoutTimer = call_streamReadNextByte_814E7C0(aiDataAddress);
    aiData->ChipLockoutTimer = lockoutTimer;
    if (lockoutTimer == 0) {
        call_battle_aiData_resetVersionAndChargeFlags_814E7A4(aiDataAddress);
    }
}

Next battle_aiData_processStreamByte_814E7CC(void) {
    u32 returnAddress = LR;
    battle_aiData_processStreamByte(G(AIData, R1), G(Rec_reset_version_and_charge_flags_aiData, R1));
    R12 = returnAddress;
    RETURN_TO_CALLER();
}

/* ── battle_aiData_readNextByteIntoVersion_814E7E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StreamByte stream_read_next_byte(Rec_reset_version_and_charge_flags_aiData *stream);
/* generated wrapper: streamReadNextByte_814E7C0 calls its typed function stream_read_next_byte directly (C values, no guest registers) */
static inline u32 call_streamReadNextByte_814E7C0_battle_aiData_readNextByteIntoVersion_814E7E0(
    Rec_reset_version_and_charge_flags_aiData *stream) {
    return stream_read_next_byte(stream).byte;
}

AiFlagsResult reset_version_and_charge_flags(Rec_reset_version_and_charge_flags_aiData *aiData);
/* generated wrapper: battle_aiData_resetVersionAndChargeFlags_814E7A4 calls its typed function reset_version_and_charge_flags directly (C values, no guest registers) */
static inline void call_battle_aiData_resetVersionAndChargeFlags_814E7A4_battle_aiData_readNextByteIntoVersion_814E7E0(
    Rec_reset_version_and_charge_flags_aiData *aiData) {
    reset_version_and_charge_flags(aiData);
}

/* Read the AI version from the stream. A zero version also resets charge flags. */
static u32 read_next_byte_into_version(AIData *ai_data, Rec_reset_version_and_charge_flags_aiData *ai_data_addr,
                                       u32 return_addr) {
    u32 version = call_streamReadNextByte_814E7C0_battle_aiData_readNextByteIntoVersion_814E7E0(ai_data_addr);

    ai_data->AppliedVersion = version;
    if (version == 0) {
        call_battle_aiData_resetVersionAndChargeFlags_814E7A4_battle_aiData_readNextByteIntoVersion_814E7E0(
            ai_data_addr);
    }

    return return_addr;
}

/* battle_aiData_readNextByteIntoVersion_814E7E0(r1 = ai_data, lr = return address) -> r12 */
Next battle_aiData_readNextByteIntoVersion_814E7E0(void) {
    R12 = read_next_byte_into_version(G(AIData, R1), G(Rec_reset_version_and_charge_flags_aiData, R1), LR);
    RETURN_TO_CALLER();
}

/* ── audio_interpSample_814E7F4 ── */
u32 umul3232_high(u32 a, u32 b);

/* Interpolate between two adjacent audio samples from the sample-decoding
 * tables, blend by an 8-bit fraction, and scale by the sound's amplitude. */

#define SAMPLE_SLOT_MASK  0xFu
#define LAST_SAMPLE_INDEX 0xB2u
#define MAX_BLEND_WORD    0xFF000000u

/* layout as this function uses it: only the amplitude is read */

/* A packed sample byte holds a table slot (low nibble) and a right shift
 * (high nibble). */
static u32 decode_sample(u8 packed) {
    const u32 *base_values = byte_81C055C;
    u32 slot = packed & SAMPLE_SLOT_MASK;
    u32 shift = packed >> 4;
    return base_values[slot] >> shift;
}

u32 interp_blend(const InterpSampleSound *sound, u32 raw_index, u32 raw_blend) {
    const u8 *packed_samples = audioInterpSampleTable_81C04A8;
    u32 sample_index = raw_index & 0xFFu;
    u32 blend_word = raw_blend << 24; /* fraction in the top byte */

    /* Clamp past the end of the sample table */
    if (sample_index > LAST_SAMPLE_INDEX) {
        sample_index = LAST_SAMPLE_INDEX;
        blend_word = MAX_BLEND_WORD;
    }

    /* Decode the two adjacent samples */
    u8 packed_sample = packed_samples[sample_index];
    u32 base_value = decode_sample(packed_sample);

    u32 next_index = sample_index + 1;
    u8 packed_next = packed_samples[next_index];
    u32 next_value = decode_sample(packed_next);

    /* Scale factor of this sound */
    u32 amplitude = sound->Amplitude;

    /* Linear interpolation: base + high word of (next - base) * blend */
    u32 delta = next_value - base_value;
    u32 blended_value = base_value + umul3232_high(delta, blend_word);

    return umul3232_high(amplitude, blended_value);
}

/* audio_interpSample_814E7F4(r0 = sample struct ptr, r1 = sample index byte, r2 = blend factor byte)
 * -> r0 = scaled interpolated value; r12 = struct ptr */
Next audio_interpSample_814E7F4(void) {
    u32 sound_addr = R0;
    R0 = interp_blend(G(InterpSampleSound, sound_addr), R1, R2);
    R12 = sound_addr;
    RETURN_TO_CALLER();
}

/* ── sound_m4aMPlayContinue ── */
/* Sound-driver helper: lets an m4a music player resume. The player struct is
 * recognized by the magic "Smsh" at +0x34; when it matches, bit 31 of the word
 * at +0x04 is cleared. Nothing is returned, and the caller's return address is
 * left to RETURN_TO_CALLER. */
#define MPLAY_MAGIC        0x68736D53 /* "Smsh" */
#define MPLAY_TOP_BIT_MASK 0x7FFFFFFF

void mplay_continue(Rec_mplay_continue_player *player) {
    if (player->unk_34 != MPLAY_MAGIC) {
        return;
    }
    player->unk_04 = player->unk_04 & MPLAY_TOP_BIT_MASK;
}

/* sound_m4aMPlayContinue(r0 = player) -> returns to lr */
Next sound_m4aMPlayContinue(void) {
    mplay_continue(G(Rec_mplay_continue_player, R0));
    RETURN_TO_CALLER();
}

/* ── battle_smashFx_SetParams_814E87C ── */
/* Tag word that marks a smash effect object ("Smsh" as bytes 53 6D 73 68). */
#define SMASHFX_TAG 0x68736D53u

enum {
    /* Fixed value stored at +0x28 with the parameters (1.0 in 8.8 fixed point). */
    SMASHFX_UNK_28_ONE = 0x100
};

/* The result hands back the truncated value, the object's address and its tag word. */

/* If the object at `object` carries the smash tag, store `value` (truncated to 16 bits)
 * at +0x24 and +0x26, and set +0x28 to one. Otherwise leave the object untouched. */
SmashFxSetParamsResult battle_smashFx_SetParams(Rec_battle_smashFx_SetParams_object *object, u32 value_arg) {
    u16 value = value_arg;
    u32 tag = object->unk_34;
    SmashFxSetParamsResult result;

    if (tag == SMASHFX_TAG) {
        object->unk_26 = value;
        object->unk_24 = value;
        object->unk_28 = SMASHFX_UNK_28_ONE;
    }

    result.value = value;
    result.object = (uintptr_t)object;
    result.tag = tag;
    return result;
}

Next battle_smashFx_SetParams_814E87C(void) {
    SmashFxSetParamsResult res = battle_smashFx_SetParams(G(Rec_battle_smashFx_SetParams_object, R0), R1);
    R3 = res.tag;
    RETURN_TO_CALLER();
}

/* ── m4aSoundInit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: soundInit has no typed C interface yet */
static inline void call_soundInit(u32 r0) {
    R0 = r0;
    GUEST_CALL(soundInit);
}

void init_cgb_sound(Rec_init_cgb_sound_sound_buf *sound_buf);
/* generated wrapper: cgbSoundInit_814EB84 calls its typed function init_cgb_sound directly (C values, no guest registers) */
static inline void call_cgbSoundInit_814EB84(Rec_init_cgb_sound_sound_buf *sound_buf) {
    init_cgb_sound(sound_buf);
}

M4AControlResult sound_setM4AControl_core(u32 control, u32 r2_in);
/* generated wrapper: sound_setM4AControl_814EE2C calls its typed function sound_setM4AControl_core directly (C values, no guest registers) */
static inline void call_sound_setM4AControl_814EE2C_m4aSoundInit(u32 control) {
    sound_setM4AControl_core(control, 0);
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_mplay_initPlayer_result;
/* register form: generated wrapper: mplay_initPlayer has no typed C interface yet */
static inline call_mplay_initPlayer_result call_mplay_initPlayer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(mplay_initPlayer);
    return (call_mplay_initPlayer_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

enum {
    SOUND_MODE_INIT = 0x93F400, /* initial m4aSoundMode setting */
    MPLAY_COUNT = 0x20,         /* number of music players */

    MPLAY_ENTRY_SIZE_m4aSoundInit = 0xC, /* one gMPlayTable entry */
    MPLAY_ENTRY_PLAYER = 0x0,
    MPLAY_ENTRY_TRACKS = 0x4,
    MPLAY_ENTRY_NTRACKS = 0x8,
    MPLAY_ENTRY_PRIORITY = 0xA,

    MPLAY_PLAYER_PRIORITY = 0x0B, /* music player fields */
    MPLAY_PLAYER_MEMACC = 0x18
};

/* Set up the m4a sound engine: initialise the sound and
 * CGB channel state, set the sound mode and open every music player.
 * The original first copies its mixer (SoundMainRAM, 0x400 bytes) to IWRAM at byte_3005700. The port does not: a call to
 * that address reaches the mixer's C, and the port's own IWRAM code, the interrupt entry among it, lies there.
 * The r6..r11 values are only handed through to soundInit. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void m4a_sound_init(u32 r6) {
    u32 kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R6 = r6;
    call_soundInit(A_iSoundInfo);
    call_cgbSoundInit_814EB84(G(Rec_init_cgb_sound_sound_buf, A_iCgbChannels));
    call_sound_setM4AControl_814EE2C_m4aSoundInit(SOUND_MODE_INIT);

    for (u32 i = 0; i < MPLAY_COUNT; i++) {
        u32 entry = A_gMPlayTable + i * MPLAY_ENTRY_SIZE_m4aSoundInit;
        u32 player = LD32(entry + MPLAY_ENTRY_PLAYER);

        call_mplay_initPlayer(player, LD32(entry + MPLAY_ENTRY_TRACKS), LD8(entry + MPLAY_ENTRY_NTRACKS));
        ST8(player + MPLAY_PLAYER_PRIORITY, LD16(entry + MPLAY_ENTRY_PRIORITY));
        ST32(player + MPLAY_PLAYER_MEMACC, A_byte_2010B90);
    }
    R6 = kept_r6;
}

Next m4aSoundInit(void) {
    m4a_sound_init(R6);
    RETURN_TO_CALLER();
}

/* ── m4aSoundMain ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r10;
    bool z, n, c, v;
} call_SoundMain_result;
/* register form: generated wrapper: SoundMain has no typed C interface yet */
static inline call_SoundMain_result call_SoundMain(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(SoundMain);
    return (call_SoundMain_result){R1, R2, R3, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

#define M4A_SOUND_INFO_PTR   0x03007FF0u /* holds the address of the m4a SoundInfo */
#define M4A_IDENT_READY      0x68736D53u /* "Smsh": engine initialised and idle */
#define M4A_SOUNDMAIN_RETURN 0x0814E91Fu /* Thumb return address of the call to SoundMain */

/* Run the m4a sound engine's per-frame update.
 * r0 ends up holding this function's return address. After a full update, r3 holds
 * SoundMain's return address; if the engine was not ready, SoundMain exits early
 * and r3 is the ident word it read. */
SoundFrameResult run_sound_frame(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12, u32 return_address) {
    /* SoundInfo.ident is the first word; read it before SoundMain runs */
    bool engine_ready = LD32(LD32(M4A_SOUND_INFO_PTR)) == M4A_IDENT_READY;
    call_SoundMain_result sound = call_SoundMain(r4, r5, r6, r7, r8, r9, r11, r12);
    SoundFrameResult result;

    result.r0 = return_address;
    result.r3 = engine_ready ? M4A_SOUNDMAIN_RETURN : sound.r3;
    return result;
}

/* m4aSoundMain() -> r0 = return address, r3 as left by SoundMain */
Next m4aSoundMain(void) {
    SoundFrameResult result = run_sound_frame(R4, R5, R6, R7, R8, R9, R11, R12, LR);
    R0 = result.r0;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── m4a_SongNumStart ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sound_814F104 has no typed C interface yet */
static inline void call_sound_814F104(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sound_814F104);
}

#define PLAYER_ENTRY_SIZE 12 /* gMPlayTable: first word is the player's info struct */

/* register form: sound_814F104 can return early without writing r2/r3, and both are outputs
 * of m4a_SongNumStart, so they must hold the player and gMPlayTable at the call; the
 * generated wrapper does not set them. */
static void start_player(u32 player, u32 song_header) {
    R3 = A_gMPlayTable;
    call_sound_814F104(player, song_header);
}

/* Start song number `song_num` on the music player that the song table assigns to it. */
void start_song_by_number(u16 song_num) {
    const Rec_sound_MusicTable *song = &sound_MusicTable[song_num];
    u32 player_index = song->MusicTable_Tup_Unk_04;
    u32 player = LD32(A_gMPlayTable + player_index * PLAYER_ENTRY_SIZE);
    u32 song_header = (u32)(uintptr_t)song->MusicTable_Tup_Ptr_00;

    start_player(player, song_header);
}

/* m4a_SongNumStart(r0 = song number)
 * r0 ends up holding the return address (the original returns with `pop {r0}; bx r0`);
 * the other outputs and the flags are left as sound_814F104 leaves them. */
Next m4a_SongNumStart(void) {
    u32 return_address = LR;
    start_song_by_number((u16)R0);
    R0 = return_address;
    RETURN_TO_CALLER();
}

/* ── sound_startOrContinueSong ── */
SoundSetupResult sound_814F104_body(Rec_channel_is_busy_ch *ch, SongStartHeader *rom, u32 entry_r2, u32 entry_r7,
                                    u32 entry_r8, u32 r9, u32 r11, u32 r12);

/* One 12-byte entry of gMPlayTable; layout as this function uses it. */
typedef struct MPlayTableEntry_sound_startOrContinueSong {
    Rec_channel_is_busy_ch *player; /* 0x00: the song's music player */
    u8 pad_04[8];
} MPlayTableEntry_sound_startOrContinueSong;

/* sound_startOrContinueSong (0814E950): start or continue the music track of
 * the given sound-table entry (low 16 bits of the index).
 *
 * The entry holds the song header and the number of the music player (an entry
 * of gMPlayTable) that plays it. If the player holds another song, the entry's
 * song is started on it. If it already holds this song, the song is started
 * again only when the player's status halfword is zero or its status word is
 * negative (the track has stopped or is not running).
 *
 * The carried values are only handed on to the song start routine. */
static void start_or_continue_song(u32 entry_index, u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d,
                                   u32 carried_e) {
    const Rec_sound_MusicTable *entry = &sound_MusicTable[entry_index & 0xFFFF];
    const MPlayTableEntry_sound_startOrContinueSong *players =
        (const MPlayTableEntry_sound_startOrContinueSong *)gMPlayTable;
    Rec_channel_is_busy_ch *player = players[entry->MusicTable_Tup_Unk_04].player;
    u32 playing_song = player->unk_00;
    SongStartHeader *song_header = entry->MusicTable_Tup_Ptr_00;
    u32 requested_song = (uintptr_t)song_header;

    if (playing_song != requested_song) {
        sound_814F104_body(player, song_header, requested_song, carried_a, carried_b, carried_c, carried_d, carried_e);
        return;
    }

    /* Same song: restart only if the track is stopped or not running. */
    {
        u16 status = player->unk_04_u16;
        u32 status_word = player->unk_04;

        if (status == 0 || (s32)status_word < 0) {
            sound_814F104_body(player, song_header, status_word, carried_a, carried_b, carried_c, carried_d, carried_e);
        }
    }
}

/* sound_startOrContinueSong(r0 = sound-table entry index) */
Next sound_startOrContinueSong(void) {
    u32 kept_r7 = R7, saved_r9 = R9, saved_r11 = R11;
    u32 kept_r8 = R8;
    start_or_continue_song(R0, kept_r7, kept_r8, R9, R11, R12);
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── sound_playMusicId ── */
SoundSetupResult sound_814F104_body(Rec_channel_is_busy_ch *ch, SongStartHeader *rom, u32 entry_r2, u32 entry_r7,
                                    u32 entry_r8, u32 r9, u32 r11, u32 r12);
void mplay_continue(Rec_mplay_continue_player *player);

/* Music player info, layout as this function uses it: the loaded song header and the status word
 * (its low half is zero when the player is idle; bit 31 is the stop flag). */
typedef struct {
    SongStartHeader *song_header;
    union {
        u32 status;
        u16 playing_tracks;
    };
} MusicPlayer;

/* One 12-byte entry of gMPlayTable, layout as this function uses it. */
typedef struct {
    MusicPlayer *player;
    u8 pad_04[8];
} MusicPlayerTableEntry;

/* One record of sound_MusicTable, indexed by music id:
 *   +0  u32  song header that the player should have loaded
 *   +4  u16  player index into gMPlayTable (12-byte entries) */

/* sound_playMusicId body: play, restart or resume the player for a music id.
 * The carried values are the caller's, which the song start routine takes along. */
static void play_music_id(u32 music_id, u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d, u32 carried_e) {
    const Rec_sound_MusicTable *entry = &sound_MusicTable[(music_id & 0xFFFF)];
    u16 player_index = entry->MusicTable_Tup_Unk_04;
    const MusicPlayerTableEntry *players = (const MusicPlayerTableEntry *)gMPlayTable;
    MusicPlayer *player = players[player_index].player;

    SongStartHeader *loaded_song = player->song_header;
    SongStartHeader *wanted_song = entry->MusicTable_Tup_Ptr_00;

    /* A different song is loaded: start the wanted one. */
    if (loaded_song != wanted_song) {
        sound_814F104_body((Rec_channel_is_busy_ch *)player, wanted_song, (uintptr_t)wanted_song, carried_a, carried_b,
                           carried_c, carried_d, carried_e);
        return;
    }

    /* Same song: restart it if the player is idle, else resume it if it is stopped. */
    s32 status = player->status;
    if (player->playing_tracks == 0) {
        sound_814F104_body((Rec_channel_is_busy_ch *)player, loaded_song, status, carried_a, carried_b, carried_c,
                           carried_d, carried_e);
    } else if (status < 0) {
        mplay_continue((Rec_mplay_continue_player *)player);
    }
}

/* sound_playMusicId(r0 = music id) */
Next sound_playMusicId(void) {
    u32 saved_r7 = R7, saved_r9 = R9, saved_r11 = R11;
    u32 saved_r8 = R8;
    play_music_id(R0, saved_r7, saved_r8, R9, R11, R12);
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── sub_814E9F0 ── */
/* sub_814E9F0: 0814E9F0-0814EA24 THUMB, bn6f libs.s:23292.
 *
 * Looks up the music table entry for a song number. If the music player that
 * entry uses is currently on this song (its first word is the song's header),
 * the player is stopped through sound_musicPlayerSetStopFlag_814F1E8. */

void stop_music_player(Rec_stop_music_player_player *player);

/* layout as this function uses it: one 12-byte entry of gMPlayTable */
typedef struct {
    Rec_stop_music_player_player *Player;
    u8 pad_04[8];
} MusicPlayerTableEntry_sub_814E9F0;

/* layout as this function uses it: the start of a music player */
typedef struct {
    u32 SongHeader;
} MusicPlayerStart;

void stop_track_if_matched(u32 song) {
    /* the song number is a halfword */
    const Rec_sound_MusicTable *entry = &sound_MusicTable[(u16)song];
    const MusicPlayerTableEntry_sub_814E9F0 *players = (const MusicPlayerTableEntry_sub_814E9F0 *)gMPlayTable;
    Rec_stop_music_player_player *player = players[entry->MusicTable_Tup_Unk_04].Player;

    if (((const MusicPlayerStart *)player)->SongHeader == entry->MusicTable_Tup_Ptr_00) {
        stop_music_player(player);
    }
}

/* LR is left alone: RETURN_TO_CALLER returns to the caller's address as the
 * original's pop/bx does. */
Next sub_814E9F0(void) {
    stop_track_if_matched(R0);
    R3 = A_gMPlayTable;
    RETURN_TO_CALLER();
}

/* ── sound_continueSongIfCurrent_814EA24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void mplay_continue(Rec_mplay_continue_player *player);
/* generated wrapper: sound_m4aMPlayContinue calls its typed function mplay_continue directly (C values, no guest registers) */
static inline void call_sound_m4aMPlayContinue_sub_814EA24(Rec_mplay_continue_player *player) {
    mplay_continue(player);
}

/* One entry of gMPlayTable, layout as this function uses it: it starts with the music player it describes. */
typedef struct {
    Rec_mplay_continue_player *player;
    u8 pad_04[8];
} MPlayTableRecord;

/* Resume a music track's player if that player's current song header (its first word)
 * is still the one the track's sound_MusicTable entry names. */
static void resume_music_track(u16 trackId) {
    const Rec_sound_MusicTable *track = &sound_MusicTable[trackId];
    const MPlayTableRecord *players = (const MPlayTableRecord *)gMPlayTable;
    Rec_mplay_continue_player *player = players[track->MusicTable_Tup_Unk_04].player;
    u32 currentSongHeader = *(const u32 *)player;

    if (currentSongHeader == track->MusicTable_Tup_Ptr_00) {
        call_sound_m4aMPlayContinue_sub_814EA24(player);
    }
}

/* sound_continueSongIfCurrent_814EA24(r0 = track id) -> - */
Next sound_continueSongIfCurrent_814EA24(void) {
    resume_music_track((u16)R0);
    RETURN_TO_CALLER();
}

/* ── sound_tickAllMusicPlayers_814EA58 ── */
void stop_music_player(Rec_stop_music_player_player *player);

/* sound_tickAllMusicPlayers_814EA58: 0814EA58-0814EA84 THUMB, bn6f libs.s:23356
 *
 * Calls the music player stop routine once for each of the 32 entries of
 * gMPlayTable, passing the player that the entry points to.
 */

enum { MUSIC_PLAYER_COUNT = 32 };

/* One gMPlayTable entry (12 bytes), layout as this function uses it. */
typedef struct {
    Rec_stop_music_player_player *Player;
    u8 pad_04[8];
} MusicPlayerTableEntry_sound_tickAllMusicPlayers_814EA58;

/* Visit every music player. The other arguments are values from the caller that the stop routine takes
 * along. */
void silence_all_music_players(void) {
    const MusicPlayerTableEntry_sound_tickAllMusicPlayers_814EA58 *entry =
        (const MusicPlayerTableEntry_sound_tickAllMusicPlayers_814EA58 *)gMPlayTable;

    for (u32 remaining = MUSIC_PLAYER_COUNT; remaining != 0; remaining--) {
        stop_music_player(entry->Player);
        entry++;
    }
}

/* sound_tickAllMusicPlayers_814EA58: stops all players. */
Next sound_tickAllMusicPlayers_814EA58(void) {
    silence_all_music_players();
    RETURN_TO_CALLER();
}

/* ── sound_m4aMPlayResume ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void mplay_continue(Rec_mplay_continue_player *player);
/* generated wrapper: sound_m4aMPlayContinue calls its typed function mplay_continue directly (C values, no guest registers) */
static inline void call_sound_m4aMPlayContinue(Rec_mplay_continue_player *player) {
    mplay_continue(player);
}

/* Resume music playback. The original tail-calls sound_m4aMPlayContinue with r0 unchanged,
 * then returns to the caller whose return address was saved on entry (push lr / pop r0 / bx r0).
 * The continue call overwrites LR, so the entry LR is passed in and handed back for the return. */
static u32 resume_playback_and_get_return(Rec_mplay_continue_player *sound_arg, u32 caller_return_addr) {
    call_sound_m4aMPlayContinue(sound_arg);
    return caller_return_addr;
}

/* sound_m4aMPlayResume(r0 = sound arg, lr = return address) -> - */
Next sound_m4aMPlayResume(void) {
    LR = resume_playback_and_get_return(G(Rec_mplay_continue_player, R0), LR);
    RETURN_TO_CALLER();
}

/* ── sound_stopAllMusicPlayers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void mplay_continue(Rec_mplay_continue_player *player);
/* generated wrapper: sound_m4aMPlayContinue calls its typed function mplay_continue directly (C values, no guest registers) */
static inline void call_sound_m4aMPlayContinue_sound_stopAllMusicPlayers(Rec_mplay_continue_player *player) {
    mplay_continue(player);
}

/* Number of music player slots in gMPlayTable. */
#define MPLAY_TABLE_COUNT 0x20

/* One slot of gMPlayTable, layout as this function uses it: the player
 * handed to sound_m4aMPlayContinue, then data not touched here. */
typedef struct {
    Rec_mplay_continue_player *Player;
    u8 pad_04[8];
} MPlayTableEntry;

/* Continue every music player in gMPlayTable. */
static void stop_all_music_players(void) {
    const MPlayTableEntry *table = (const MPlayTableEntry *)gMPlayTable;
    for (u32 i = 0; i < MPLAY_TABLE_COUNT; i++) {
        call_sound_m4aMPlayContinue_sound_stopAllMusicPlayers(table[i].Player);
    }
}

/* sound_stopAllMusicPlayers(lr = return address), no results */
Next sound_stopAllMusicPlayers(void) {
    stop_all_music_players();
    RETURN_TO_CALLER();
}

/* ── audio_setSmshParamsU16_814EABC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SmashFxSetParamsResult battle_smashFx_SetParams(Rec_battle_smashFx_SetParams_object *object, u32 value_arg);
/* generated wrapper: battle_smashFx_SetParams_814E87C calls its typed function battle_smashFx_SetParams directly (C values, no guest registers) */
static inline void call_battle_smashFx_SetParams_814E87C(Rec_battle_smashFx_SetParams_object *object, u32 value_arg) {
    battle_smashFx_SetParams(object, value_arg);
}

/* audio_setSmshParamsU16_814EABC(r0 = pass-through, r1 = parameter). Forwards r0 unchanged and
 * truncates r1 to its low halfword (lsl/lsr #16) before calling the SetParams routine. */
static void forward_smash_fx_params(Rec_battle_smashFx_SetParams_object *arg0, u32 param) {
    call_battle_smashFx_SetParams_814E87C(arg0, (u16)param);
}

Next audio_setSmshParamsU16_814EABC(void) {
    forward_smash_fx_params(G(Rec_battle_smashFx_SetParams_object, R0), R1);
    RETURN_TO_CALLER();
}

/* ── sub_814EACC ── */
/* Magic tag "Shms" (little-endian bytes 'S','m','s','h') marking objects that carry position fields. */
#define OBJECT_TAG_SHMS 0x68736D53u

/* Fade volume word of a temporary music fade-out: full volume (64, above two flag bits)
 * with the "temporary" flag set. */
enum { TEMPORARY_FADE_OUT_VOLUME = (64 << 2) | 1 };

/* Starts a temporary fade-out on a tagged music player: the fade interval and its countdown
 * (+0x24, +0x26) get the speed, the fade volume (+0x28) starts at full.
 * Players without the tag are left untouched. */
static void set_tagged_object_position(Rec_set_tagged_object_position_object *player, u16 speed) {
    if (player->unk_34 != OBJECT_TAG_SHMS) {
        return;
    }
    player->unk_26 = speed;
    player->unk_24 = speed;
    player->unk_28 = TEMPORARY_FADE_OUT_VOLUME;
}

/* sub_814EACC(r0 = music player, r1 = fade speed) -> nothing */
Next sub_814EACC(void) {
    set_tagged_object_position(G(Rec_set_tagged_object_position_object, R0), (u16)R1);
    RETURN_TO_CALLER();
}

/* ── sub_814EAF0 ── */
/* Tag word in the object's Coords slot (+0x34) that identifies the object type this routine patches. */
#define SHADOW_OBJECT_TAG 0x68736D53u

/* Active state written to NameID when the object is patched. */
#define TAGGED_SEQUENCE_ACTIVE_NAME_ID 2

/* Mask that clears bit 31; also the value reported on the tagged path. */
#define CLEAR_SIGN_BIT_MASK 0x7FFFFFFFu

/* Values the typed routine hands back to the adapter: the value to report,
 * the object address, and the tag word read from the object. */

/* If the object carries the expected tag, store the 16-bit value into its MaxHP and HP fields,
 * set its NameID field to the active state, and clear bit 31 of its Params word. Otherwise leave the object untouched.
 * On the tagged path the reported value is the CLEAR_SIGN_BIT_MASK value.
 * The tag is the whole word of the X coordinate. */
u32 reset_tagged_sequence_step(BattleObject *object, u32 value) {
    u32 result;
    u32 tag = object->XCoord; /* object type tag */
    u16 value16 = value;

    result = tag;

    if (tag == SHADOW_OBJECT_TAG) {
        object->MaxHP = value16;                               /* new max value */
        object->HP = value16;                                  /* new current value */
        object->NameID = TAGGED_SEQUENCE_ACTIVE_NAME_ID;       /* active state */
        object->Params = object->Params & CLEAR_SIGN_BIT_MASK; /* clear bit 31 */
    }
    return result;
}

Next sub_814EAF0(void) {
    u32 result = reset_tagged_sequence_step(G(BattleObject, R0), R1);
    R3 = result;
    RETURN_TO_CALLER();
}

/* ── sound_mplayStop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_track_handler(u32 arg0, u32 arg4);
/* generated wrapper: mplay_trackHandler_814ECB4 calls its typed function run_track_handler directly (C values, no guest registers) */
static inline void call_mplay_trackHandler_814ECB4_sound_mplayStop(u32 arg0, u32 arg4) {
    run_track_handler(arg0, arg4);
}

enum {
    MPLAY_IDENT = 0x68736D53, /* "Smsh": the music player is valid and unlocked */

    TRACK_FLAG_EXIST = 0x80,
    TRACK_FLAG_START_PENDING = 0x40,

    DEFAULT_BEND_RANGE = 2,
    DEFAULT_VOLUME_SCALE = 0x40,
    DEFAULT_LFO_SPEED = 0x16,
    DEFAULT_TONE_TYPE = 1
};

/* One music player track: layout as this function uses it */
typedef struct {
    u8 flags; /* 0x00 */
    u8 pad_01[14];
    u8 bendRange; /* 0x0F */
    u8 pad_10[3];
    u8 volumeScale; /* 0x13 */
    u8 pad_14[5];
    u8 lfoSpeed; /* 0x19 */
    u8 pad_1A[10];
    u8 toneType; /* 0x24 */
    u8 pad_25[43];
} MPlayTrackSettings;

/* Values the original leaves behind for its caller */

/* Walk the player's tracks and, for each one that exists and has its start flag set,
 * run the track handler and reset the track to its default settings.
 * Does nothing if the player's ident is not the unlocked value. */
void mplay_stop(Rec_mplay_stop_player *player) {
    u32 ident = player->unk_34;

    if (ident != MPLAY_IDENT) {
        return;
    }

    /* lock the player while its tracks are being changed */
    player->unk_34 = ident + 1;

    s32 remaining = player->unk_08;
    MPlayTrackSettings *track = (MPlayTrackSettings *)player->unk_2C;

    for (; remaining != 0; remaining--, track++) {
        u8 flags = track->flags;

        if (!(flags & TRACK_FLAG_EXIST) || !(flags & TRACK_FLAG_START_PENDING)) {
            continue;
        }

        u32 trackAddress = (uintptr_t)track;
        call_mplay_trackHandler_814ECB4_sound_mplayStop(trackAddress, trackAddress);

        track->flags = TRACK_FLAG_EXIST;
        track->bendRange = DEFAULT_BEND_RANGE;
        track->volumeScale = DEFAULT_VOLUME_SCALE;
        track->lfoSpeed = DEFAULT_LFO_SPEED;
        track->toneType = DEFAULT_TONE_TYPE;
    }

    player->unk_34 = MPLAY_IDENT;
}

Next sound_mplayStop(void) {
    u32 saved_r4 = R4; /* the track handler call takes the track pointer in r4 */
    mplay_stop(G(Rec_mplay_stop_player, R0));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── cgbSoundInit_814EB84 ── */
enum {
    SOUND_MASTER_ENABLE = 0x8F,    /* NR52: sound on */
    MASTER_VOLUME_FULL = 0x77,     /* NR50: both sides at full volume */
    ENVELOPE_INCREASE = 0x08,      /* NR12/NR22/NR42: silent, rising envelope */
    CHANNEL_TRIGGER = 0x80,        /* NR14/NR24/NR44: restart the channel */
    SOUND_DRIVER_TAG = 0x68736D53, /* ID number of a valid, unlocked sound state */
    CGB_CHANNELS_WORDS = 0x40,     /* four channels of 0x40 bytes, in words */
    CHANNEL_TYPE_SQUARE1 = 1,
    CHANNEL_TYPE_SQUARE2 = 2,
    CHANNEL_TYPE_WAVE = 3,
    CHANNEL_TYPE_NOISE = 4,
    PAN_MASK_SQUARE1 = 0x11,
    PAN_MASK_SQUARE2 = 0x22,
    PAN_MASK_WAVE = 0x44,
    PAN_MASK_NOISE = 0x88
};

/* Reset the GBA sound hardware and, if the sound state carries its tag, install
 * the game's sound handlers, clear the four CGB channels in sound_buf and give
 * each its channel type and panning mask. */
void init_cgb_sound(Rec_init_cgb_sound_sound_buf *sound_buf) {
    /* Master sound enable */
    REG_SOUNDCNT_X = SOUND_MASTER_ENABLE;

    /* Clear the stereo/volume pair (NR50, NR51) */
    REG_SOUNDCNT_L = 0;

    /* NR12, NR22, NR42 */
    ((volatile u8 *)&REG_SOUND1CNT_H)[1] = ENVELOPE_INCREASE;
    ((volatile u8 *)&REG_SOUND2CNT_L)[1] = ENVELOPE_INCREASE;
    ((volatile u8 *)&REG_SOUND4CNT_L)[1] = ENVELOPE_INCREASE;

    /* NR14, NR24, NR44 */
    ((volatile u8 *)&REG_SOUND1CNT_X)[1] = CHANNEL_TRIGGER;
    ((volatile u8 *)&REG_SOUND2CNT_H)[1] = CHANNEL_TRIGGER;
    ((volatile u8 *)&REG_SOUND4CNT_H)[1] = CHANNEL_TRIGGER;

    /* NR30: wave channel off */
    *(volatile u8 *)&REG_SOUND3CNT_L = 0;

    /* NR50 master volume */
    *(volatile u8 *)&REG_SOUNDCNT_L = MASTER_VOLUME_FULL;

    /* Check the tag of the sound state */

    Rec_init_cgb_sound_state_ptr *state_ptr = cgb_sound_state;
    u32 tag = state_ptr->unk_00;
    if (tag != SOUND_DRIVER_TAG) {
        return;
    }

    /* Change the tag to guard against re-entry while patching */
    state_ptr->unk_00 = tag + 1;

    /* Install the game's sound handlers in the driver's function table */
    Rec_iSoundDriverFunctionTable *fp = &iSoundDriverFunctionTable;
    fp->unk_20 = (A_t3_condScriptVmStep | 1);
    fp->unk_44 = (A_battle_aiData_processStreamByte_814E7CC | 1);
    fp->unk_4C = (A_battle_aiData_readNextByteIntoVersion_814E7E0 | 1);
    fp->unk_70 = (A_m4a_plyXcmdDispatch_814FD54 | 1);
    fp->unk_74 = (A_snd_dispatchChannelNote_814E758 | 1);
    fp->unk_78 = (A_SampleFreqSet_814EDC0 | 1);
    fp->unk_7C = (A_sound_stopAllChannelsInBank_814E4DC | 1);
    fp->unk_80 = (A_sound_main_tickFadesAndStopBank_814F228 | 1);
    fp->unk_84 = (A_m4a_plyNote_applyPitchAndVolume_814F2F0 | 1);

    /* Wire the sound state to the handlers and the channel buffer */
    state_ptr->unk_1C = (uintptr_t)sound_buf;
    state_ptr->unk_28 = (A_CgbSound | 1);
    state_ptr->unk_2C = (A_soundStartChannel_814F44C | 1);
    state_ptr->unk_30 = (A_battle_calcPanelScreenCoord_814F3A4 | 1);
    state_ptr->unk_0C = 0;

    /* Zero-fill the channel buffer (fixed source) */
    const u32 zero = 0;
    bios_cpu_set(&zero, (uintptr_t)sound_buf, BIOS_FIXED_SOURCE | BIOS_WORDS | CGB_CHANNELS_WORDS);

    /* Type and panning mask of each channel */
    sound_buf->unk_01 = CHANNEL_TYPE_SQUARE1;
    sound_buf->unk_1C = PAN_MASK_SQUARE1;
    sound_buf->unk_41 = CHANNEL_TYPE_SQUARE2;
    sound_buf->unk_5C = PAN_MASK_SQUARE2;
    sound_buf->unk_81 = CHANNEL_TYPE_WAVE;
    sound_buf->unk_9C = PAN_MASK_WAVE;
    sound_buf->unk_C1 = CHANNEL_TYPE_NOISE;
    sound_buf->unk_DC = PAN_MASK_NOISE;

    /* Restore the tag */
    state_ptr->unk_00 = tag;
}

/* cgbSoundInit_814EB84(r0 = CGB sound buffer) -> r2, r3 (r4/r5/r6 preserved by push/pop).
 * Mismatch path: r2=0, r3=NR50 address (set by adapter before the call).
 * Match path:    r2/r3 left behind by SWI_CpuSet inside the typed function. */
Next cgbSoundInit_814EB84(void) {
    R2 = 0;
    R3 = A_ControlStereo_Volume_Enable_NR50_NR51_;
    init_cgb_sound(G(Rec_init_cgb_sound_sound_buf, R0));
    RETURN_TO_CALLER();
}

/* ── m4a_ply_trampoline_814ECA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfufunc_tailCallStub_814DA64 has no typed C interface yet */
static inline void call_rfufunc_tailCallStub_814DA64(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfufunc_tailCallStub_814DA64);
}

/* m4a command trampoline: run the stub on the music player's currently active track.
 * r4-r12 and lr are left as the callee leaves them. */
void run_command_on_active_track(u32 music_player) {
    u32 active_track = iActiveMPlayTrack;

    call_rfufunc_tailCallStub_814DA64(music_player, active_track);
}

/* m4a_ply_trampoline_814ECA0(r0 = music player, r4 = passed through to the stub) */
Next m4a_ply_trampoline_814ECA0(void) {
    run_command_on_active_track(R0);
    RETURN_TO_CALLER();
}

/* ── mplay_trackHandler_814ECB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfufunc_tailCallStub_814DA64 has no typed C interface yet */
static inline void call_rfufunc_tailCallStub_814DA64_mplay_trackHandler_814ECB4(u32 r0, u32 r1, u32 r4) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    GUEST_CALL(rfufunc_tailCallStub_814DA64);
}

/* Run the sound engine's track handler whose address is held in off_30055FC.
 * r0 and r4 are the handler's arguments, passed through untouched; the stub
 * branches to the address given in r1.  Everything the handler leaves in the
 * output registers goes straight back to our caller. */
void run_track_handler(u32 arg0, u32 arg4) {
    u32 handler = off_30055FC;

    call_rfufunc_tailCallStub_814DA64_mplay_trackHandler_814ECB4(arg0, handler, arg4);
}

/* mplay_trackHandler_814ECB4(r0, r4) */
Next mplay_trackHandler_814ECB4(void) {
    run_track_handler(R0, R4);
    RETURN_TO_CALLER();
}

/* ── soundInit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4;
    Rec_sub_814E09C_result_r5 *r5;
    u32 r7, r8, r9, r10, r11, r12;
} call_sub_814E09C_result;
/* register form: generated wrapper: sound_copyJumpTable_814E09C has no typed C interface yet */
static inline call_sub_814E09C_result call_sub_814E09C(Rec_iSoundDriverFunctionTable *r0, u32 r4, u32 r5, u32 r7,
                                                       u32 r8, u32 r9, u32 r11) {
    R0 = (u32)(uintptr_t)r0;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    GUEST_CALL(sound_copyJumpTable_814E09C);
    return (call_sub_814E09C_result){R4, G(Rec_sub_814E09C_result_r5, R5), R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 *r5;
    u32 r12;
} call_SampleFreqSet_814EDC0_result_soundInit;
/* register form: generated wrapper: SampleFreqSet_814EDC0 has no typed C interface yet */
static inline call_SampleFreqSet_814EDC0_result_soundInit call_SampleFreqSet_814EDC0_soundInit(u32 r0) {
    R0 = r0;
    GUEST_CALL(SampleFreqSet_814EDC0);
    return (call_SampleFreqSet_814EDC0_result_soundInit){G(u32, R5), R12};
}

/* Note on the last check: it reported no difference and no compile error. The only captured call
 * was "out of domain", so nothing was compared and this code is still unverified by test.
 * A possible cause (not confirmed) is that the harness cannot run the sound hardware accesses or
 * SampleFreqSet. Checking it needs a capture or harness that can run soundInit.
 * The code is unchanged apart from this note: I found no mismatch against the assembly. */

#define DMA_REPEAT_BIT    0x02000000u /* repeat flag in the 32-bit DMA count/control word */
#define DMA_STOP_FIFO     0x84400004u /* enabled 32-bit, 4-word transfer with repeat off */
#define DMA_CONTROL_32BIT 0x400       /* 32-bit transfer, channel disabled */
#define SOUND_MASTER_ON   0x8F
#define SOUND_MIX_CONTROL 0xA90E /* Direct Sound A/B routing, volume and FIFO reset */

#define SOUND_AREA_CLEAR 0x050003ECu /* CpuSet mode: 32-bit fill, 0x3EC words */
#define SOUND_AREA_READY 0x68736D53u /* ID that marks the sound area as initialised */

/* Fields of the sound driver's work area */
#define oSoundArea_Ident         0x00
#define oSoundArea_MaxChans      0x06
#define oSoundArea_MasterVolume  0x07
#define oSoundArea_CgbSoundFunc  0x28
#define oSoundArea_CgbOscOffFunc 0x2C
#define oSoundArea_MidiKeyFunc   0x30
#define oSoundArea_JumpTable     0x34
#define oSoundArea_PlyNoteFunc   0x38
#define oSoundArea_ExtVolPitFunc 0x3C
#define oSoundArea_PcmBufferA    0x350
#define oSoundArea_PcmBufferB    0x980

/* Stop a sound DMA channel that is still set to repeat. */
static void stop_repeating_dma(u32 *count_reg) {
    if (*count_reg & DMA_REPEAT_BIT) {
        *count_reg = DMA_STOP_FIFO;
    }
}

/* Set up the sound hardware and the driver's work area at `area`.
 * r6-r11 are only handed on to the jump table copy (sound_copyJumpTable_814E09C). */
void init_sound_driver(Rec_init_sound_driver_area *area, u32 r7, u32 r8, u32 r9, u32 r11) {
    const u32 zero = 0;
    ST32((u32)(uintptr_t)area + oSoundArea_Ident, 0);

    stop_repeating_dma(G(u32, A_DMA1WordCount));
    stop_repeating_dma(G(u32, A_DMA2WordCount));
    ST16(A_DMA1Control, DMA_CONTROL_32BIT);
    ST16(A_DMA1Control + 0xC, DMA_CONTROL_32BIT); /* DMA2 control */

    ST16(A_ControlSoundon_off_NR52_, SOUND_MASTER_ON);
    ST16(A_ControlSoundon_off_NR52_ - 2, SOUND_MIX_CONTROL);
    u32 pwm = LD8(A_SoundPWMControl + 1);
    ST8(A_SoundPWMControl + 1, (pwm & 0x3F) | 0x40);

    /* DMA1 feeds FIFO A and DMA2 feeds FIFO B from the two PCM buffers */
    ST32(A_DMA1SourceAddress, (u32)(uintptr_t)area + oSoundArea_PcmBufferA);
    ST32(A_DMA1SourceAddress + 0x4, A_ChannelAFIFO_Data0_3);
    ST32(A_DMA1SourceAddress + 0xC, (u32)(uintptr_t)area + oSoundArea_PcmBufferB);
    ST32(A_DMA1SourceAddress + 0x10, A_ChannelBFIFO_Data0_3);

    ST32(A_byte_3007FF0, (u32)(uintptr_t)area);

    bios_cpu_set(&zero, (u32)(uintptr_t)area, SOUND_AREA_CLEAR);

    ST8((u32)(uintptr_t)area + oSoundArea_MaxChans, 8);
    ST8((u32)(uintptr_t)area + oSoundArea_MasterVolume, 0xF);
    ST32((u32)(uintptr_t)area + oSoundArea_PlyNoteFunc, A_ply_note + 1);
    ST32((u32)(uintptr_t)area + oSoundArea_CgbSoundFunc, A_nullsub_23 + 1);
    ST32((u32)(uintptr_t)area + oSoundArea_CgbOscOffFunc, A_nullsub_23 + 1);
    ST32((u32)(uintptr_t)area + oSoundArea_MidiKeyFunc, A_nullsub_23 + 1);
    ST32((u32)(uintptr_t)area + oSoundArea_ExtVolPitFunc, A_nullsub_23 + 1);

    call_sub_814E09C_result table =
        call_sub_814E09C(G(Rec_iSoundDriverFunctionTable, A_iSoundDriverFunctionTable), A_iSoundDriverFunctionTable,
                         (u32)(uintptr_t)area, r7, r8, r9, r11);
    ST32((u32)(uintptr_t)table.r5 + oSoundArea_JumpTable, table.r4);

    call_SampleFreqSet_814EDC0_result_soundInit freq = call_SampleFreqSet_814EDC0_soundInit(0x80 << 11);
    ST32((u32)(uintptr_t)freq.r5 + oSoundArea_Ident, SOUND_AREA_READY);
}

/* soundInit(r0 = sound work area); r4 and r5 are preserved */
Next soundInit(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    init_sound_driver(G(Rec_init_sound_driver_area, R0), R7, R8, R9, R11);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── SampleFreqSet_814EDC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: m4aSoundVSyncOff_814EF14 has no typed C interface yet */
static inline void call_m4aSoundVSyncOff_814EF14(void) {
    GUEST_CALL(m4aSoundVSyncOff_814EF14);
}

typedef struct {
    u32 r0, r2, r3, r4, r12;
} call_divsi3_814DA9C_result;
/* register form: generated wrapper: divsi3_814DA9C has no typed C interface yet */
static inline call_divsi3_814DA9C_result call_divsi3_814DA9C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(divsi3_814DA9C);
    return (call_divsi3_814DA9C_result){R0, R2, R3, R4, R12};
}

typedef struct {
    u32 r1, r2, r3, r12;
    bool z, n, c, v;
} call_m4aSoundVSyncOn_814EF94_result;
/* register form: generated wrapper: m4aSoundVSyncOn_814EF94 has no typed C interface yet */
static inline call_m4aSoundVSyncOn_814EF94_result call_m4aSoundVSyncOn_814EF94(void) {
    GUEST_CALL(m4aSoundVSyncOn_814EF94);
    return (call_m4aSoundVSyncOn_814EF94_result){
        R1, R2, R3, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Fields of the sound driver's SoundInfo block */
#define SOUND_INFO_FREQ               0x08
#define SOUND_INFO_PCM_DMA_PERIOD     0x0B
#define SOUND_INFO_SAMPLES_PER_VBLANK 0x10
#define SOUND_INFO_PCM_FREQ           0x14
#define SOUND_INFO_DIV_FREQ           0x18

#define SOUND_MODE_FREQ_MASK      0xF0000
#define SOUND_MODE_FREQ_SHIFT     16
#define PCM_DMA_BUFFER_SIZE       0x630
#define VBLANKS_PER_SECOND_X10000 0x91D1B /* 59.7275 Hz */

/* Change the sound mixer's sample rate to the one selected in the sound mode word,
 * updating the values derived from it. DMA sound is paused while they change. */
void set_sample_frequency(u32 sound_mode) {
    call_m4aSoundVSyncOff_814EF14();

    u32 sound_info = LD32(A_byte_3007FF0);

    u32 freq_index = (sound_mode & SOUND_MODE_FREQ_MASK) >> SOUND_MODE_FREQ_SHIFT;
    ST8(sound_info + SOUND_INFO_FREQ, freq_index);

    /* the frequency index is 1-based */
    u32 samples_per_vblank = LD16(A_pcmSamplesPerVBlankTable + (freq_index - 1) * 2);
    ST32(sound_info + SOUND_INFO_SAMPLES_PER_VBLANK, samples_per_vblank);

    /* number of VBlanks one pass through the PCM DMA buffer lasts */
    u32 dma_period = call_divsi3_814DA9C(PCM_DMA_BUFFER_SIZE, samples_per_vblank).r0;
    ST8(sound_info + SOUND_INFO_PCM_DMA_PERIOD, dma_period);

    /* samples per second, rounded to the nearest integer */
    u32 pcm_freq = call_divsi3_814DA9C(samples_per_vblank * VBLANKS_PER_SECOND_X10000 + 5000, 10000).r0;
    ST32(sound_info + SOUND_INFO_PCM_FREQ, pcm_freq);

    /* 2^23 / pcm_freq, rounded to the nearest integer */
    u32 twice_div_freq = call_divsi3_814DA9C(0x1000000, pcm_freq).r0;
    ST32(sound_info + SOUND_INFO_DIV_FREQ, (s32)(twice_div_freq + 1) >> 1);

    /* r1-r3, r12 and the flags this leaves are also this function's outputs */
    call_m4aSoundVSyncOn_814EF94();
}

/* SampleFreqSet_814EDC0(r0 = sound mode) -> r0 = return address */
Next SampleFreqSet_814EDC0(void) {
    u32 return_address = LR; /* the original pops it into r0 to return */
    set_sample_frequency(R0);
    R0 = return_address;
    RETURN_TO_CALLER();
}

/* ── sound_setM4AControl_814EE2C ── */
/* sound_setM4AControl_814EE2C: bn6f 0814EE2C-0814EEC0.
 * Applies an M4A sound mode word to the sound state block, then, if its frequency bits are set,
 * forwards them to the sample frequency setup. The state is only touched when its magic word is intact.
 * The second value is passed in because it is returned unchanged unless the bias register is written.
 * set_sample_frequency reports no leftover values or flags: after it, this function returns its own
 * values and the flags of an equal compare. */

#define SOUND_STATE_MAGIC 0x68736D53u /* "Smsh": the sound state block is initialised */

enum {
    MODE_REVERB_FIELD = 0xFF, /* reverb setting; zero leaves it alone */
    MODE_REVERB_VALUE = 0x7F,
    MODE_MAX_CHANNELS_FIELD = 0xF00,
    MODE_MAX_CHANNELS_SHIFT = 8,
    MODE_VOLUME_FIELD = 0xF000,
    MODE_VOLUME_SHIFT = 12,
    MODE_BIAS_SELECT = 0xB00000, /* any of these bits: rewrite the PWM resolution */
    MODE_BIAS_VALUE = 0x300000,
    MODE_BIAS_SHIFT = 14, /* brings the value to bits 6-7 of the bias high byte */
    MODE_FREQUENCY_FIELD = 0xF0000,
    BIAS_KEPT_BITS = 0x3F,
    SOUND_CHANNEL_COUNT = 12,
};

/* One sound channel; layout as this function uses it. */
typedef struct {
    u8 Status;
    u8 pad_01[0x3F];
} M4AChannel;

/* The M4A sound state block; layout as this function uses it. */
typedef struct {
    u32 Magic;
    u8 pad_04[1];
    u8 Reverb;
    u8 MaxChannels;
    u8 MasterVolume;
    u8 pad_08[0x48];
    M4AChannel Channels[12];
} M4ASoundState;

void set_sample_frequency(u32 sound_mode);

M4AControlResult sound_setM4AControl_core(u32 control, u32 passthrough) {
    M4ASoundState *state = (M4ASoundState *)sound_info_block;
    u32 magic = state->Magic;

    if (magic != SOUND_STATE_MAGIC) {
        /* Not initialised: nothing is written. Flags are those of comparing with the magic word. */
        return (M4AControlResult){magic, passthrough, magic, SOUND_STATE_MAGIC, magic - SOUND_STATE_MAGIC};
    }

    /* Mark the block busy (magic + 1) while it is being updated. */
    state->Magic = SOUND_STATE_MAGIC + 1;

    u32 scratch = magic;
    u32 address_left = passthrough;

    if (control & MODE_REVERB_FIELD) {
        state->Reverb = control & MODE_REVERB_VALUE;
    }

    /* A new channel count also silences every channel. */
    if (control & MODE_MAX_CHANNELS_FIELD) {
        state->MaxChannels = (control & MODE_MAX_CHANNELS_FIELD) >> MODE_MAX_CHANNELS_SHIFT;
        for (u32 i = 0; i < SOUND_CHANNEL_COUNT; i++) {
            state->Channels[i].Status = 0;
        }
        scratch = 0;
    }

    if (control & MODE_VOLUME_FIELD) {
        state->MasterVolume = (control & MODE_VOLUME_FIELD) >> MODE_VOLUME_SHIFT;
    }

    if (control & MODE_BIAS_SELECT) {
        volatile u8 *bias_high = (volatile u8 *)&REG_SOUNDBIAS + 1;
        scratch = *bias_high;
        *bias_high = (scratch & BIAS_KEPT_BITS) | ((control & MODE_BIAS_VALUE) >> MODE_BIAS_SHIFT);
        address_left = (uintptr_t)bias_high;
    }

    if (control & MODE_FREQUENCY_FIELD) {
        set_sample_frequency(control & MODE_FREQUENCY_FIELD);
    }

    state->Magic = SOUND_STATE_MAGIC;

    /* Flags of an equal compare. */
    return (M4AControlResult){scratch, address_left, 0, 0, 0};
}

/* sound_setM4AControl_814EE2C: r0 = control word, r2 = passed through when unchanged. */
Next sound_setM4AControl_814EE2C(void) {
    M4AControlResult res = sound_setM4AControl_core(R0, R2);
    R1 = res.state_or_control_value;
    R2 = res.passed_or_control_address;
    SET_FLAGS_CMP(res.flag_cmp_a, res.flag_cmp_b);
    SET_FLAGS_NZ(res.flag_nz);
    RETURN_TO_CALLER();
}
